// Motor de texto de Face-Off, portado desde el código 68k original.
//
// El original dibuja cada glifo con el Blitter (FUN_00009146), un blit por plano:
//   A = datos del glifo (tf_CharData, módulo tf_Modulo)
//   B = máscara del ancho del glifo (buffer en 0x92EA, tablas 0x92AA/0x92CA)
//   C = D = pantalla
//   minterm 0xEA (D = A&B | C)   si el bit del color en ese plano es 1
//   minterm 0x2A (D = C & ~(A&B)) si es 0
// Es decir: donde el glifo tiene un 1 se escribe el color; el resto no se toca.
// Aquí se hace lo mismo píxel a píxel, con el mismo direccionamiento lineal
// (si un glifo se sale por la derecha, entra en la línea siguiente, como en el Amiga).
#include "texto.h"

// Desplazamientos dentro de la estructura de fuente (TextFont de AmigaOS en +0x5A)
#define F_YSIZE     0x6E  // tf_YSize
#define F_LOCHAR    0x7A  // tf_LoChar
#define F_HICHAR    0x7B  // tf_HiChar
#define F_CHARDATA  0x7C  // tf_CharData
#define F_MODULO    0x80  // tf_Modulo
#define F_CHARLOC   0x82  // tf_CharLoc   (pares offset de bit / ancho en bits)
#define F_CHARSPACE 0x86  // tf_CharSpace (avance)
#define F_CHARKERN  0x8A  // tf_CharKern  (desplazamiento antes del glifo)

#define PLANO_BYTES 0x1F40    // 320x200 / 8
#define LINEA_BYTES 40

typedef struct {
    uint32_t datos;   // DAT_00008fb8: tf_CharData + palabra donde empieza el glifo
    uint16_t bit0;    // DAT_00008fb4: bit inicial dentro de esa palabra (0-15)
    uint16_t ancho;   // DAT_00008fb6: ancho del glifo en bits
    int16_t  espacio; // *DAT_00008fbc
    int16_t  kern;    // *DAT_00008fc0
} Glifo;

// FUN_000090ce: busca el glifo de un carácter. 0 = fuera de rango (el original devuelve -1)
static int glifo_buscar(uint32_t f, uint8_t c, Glifo* g) {
    uint8_t lo = rd8(f + F_LOCHAR), hi = rd8(f + F_HICHAR);
    if (c < lo || c >= hi) return 0;
    uint16_t idx = (uint16_t)(c - lo);
    uint32_t loc = rd32(f + F_CHARLOC) + idx * 4u;
    uint16_t off = rd16(loc);
    g->ancho   = rd16(loc + 2);
    g->bit0    = off & 0xF;
    g->datos   = rd32(f + F_CHARDATA) + (off >> 4) * 2u;
    g->espacio = (int16_t)rd16(rd32(f + F_CHARSPACE) + idx * 2u);
    g->kern    = (int16_t)rd16(rd32(f + F_CHARKERN)  + idx * 2u);
    return 1;
}

// FUN_00009146: dibuja un glifo en (x + kern, y)
static void glifo_dibujar(uint32_t f, const Glifo* g, uint32_t pantalla,
                          uint16_t x, int16_t y, uint8_t color) {
    uint16_t alto   = rd16(f + F_YSIZE);
    uint16_t modulo = rd16(f + F_MODULO);
    uint16_t px     = (uint16_t)(x + g->kern);
    // y*40 en 16 bits (lsl.w #5 + lsl.w #3) y adda.w con extensión de signo
    int32_t fila0 = (int16_t)(uint16_t)(y * LINEA_BYTES);

    for (uint16_t r = 0; r < alto; r++) {
        uint32_t src = g->datos + (uint32_t)r * modulo;
        for (uint16_t i = 0; i < g->ancho; i++) {
            uint16_t sb = g->bit0 + i;
            if (!((rd8(src + (sb >> 3)) >> (7 - (sb & 7))) & 1)) continue;
            uint32_t bit = (uint32_t)px + i;
            uint32_t dst = pantalla + fila0 + r * LINEA_BYTES + (bit >> 3);
            uint8_t  m   = (uint8_t)(0x80 >> (bit & 7));
            for (int p = 0; p < 4; p++) {
                uint32_t a = dst + p * PLANO_BYTES;
                if (a >= CHIP_RAM_SIZE) continue;
                if (color & (1 << p)) chip_ram[a] |= m;    // minterm 0xEA
                else                  chip_ram[a] &= ~m;   // minterm 0x2A
            }
        }
    }
}

int texto_medir(uint32_t f, uint32_t t) {
    int16_t ancho = 0;
    for (;;) {
        uint8_t c = rd8(t++);
        if (c == 0) return ancho;
        if (c == ' ') {               // los espacios del final no cuentan
            uint32_t q = t;
            for (;;) {
                uint8_t n = rd8(q);
                if (n == 0 || n == 0xFF) return ancho;
                if (n != ' ') break;
                q++;
            }
        }
        Glifo g;
        if (!glifo_buscar(f, c, &g)) return ancho;
        ancho = (int16_t)(ancho + g.espacio + g.kern);
    }
}

void texto_dibujar(uint32_t t, uint32_t pantalla, uint32_t f,
                   int x, int y, uint16_t flags, int ancho_centrado) {
    uint16_t cx = (uint16_t)x;
    if (flags & TEXTO_CENTRAR) {      // FUN_0000905e (lsr.w: desplazamiento sin signo)
        uint16_t hueco = (uint16_t)(ancho_centrado - x - texto_medir(f, t));
        cx = (uint16_t)(cx + (hueco >> 1));
    }
    for (;;) {
        uint8_t c = rd8(t++);
        if (c == 0xFF) break;
        Glifo g;
        if (!glifo_buscar(f, c, &g)) break;   // el 0 también corta (está por debajo de tf_LoChar)
        glifo_dibujar(f, &g, pantalla, cx, (int16_t)y, (uint8_t)(flags & 0xFF));
        cx = (uint16_t)(cx + g.espacio + g.kern);
    }
}

uint32_t texto_relativo(uint32_t tabla) {
    return tabla + (uint32_t)(int16_t)rd16(tabla);
}
