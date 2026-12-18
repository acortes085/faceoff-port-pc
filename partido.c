// Motor del partido (trap #1). Es un programa aparte: el menú lo carga del disquete
// (0x3AC6E bytes del sector 0x102 a 0x1000, encima del propio menú) y salta a 0x1000
// (jmp 0xA550). Al acabar vuelve al menú con trap #2, que lo recarga del disco.
//
// Memoria del partido: dos pantallas de 640x400 a 4 planos (0x7D00 bytes por plano) en
// 0x3BC6E y 0x5B06E (dobles búfer, 0x1670/0x1674), copper list en [0x1692] = 0x13122,
// sprites en 0x133DA. Los datos de la liga (0x7C600-0x7E3B0) siguen donde los dejó el menú.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <setjmp.h>
#include "amiga.h"
#include "video.h"
#include "blitter.h"
#include "disco.h"
#include "audio.h"
#include "partido.h"

// Memoria lenta (0xC00000, 512 KB): el motor guarda ahí la repetición de la jugada
#define LENTA_BASE 0xC00000u
#define LENTA_TAM  0x80000u
static uint8_t lenta[LENTA_TAM];
static int es_lenta(uint32_t a) { return a - LENTA_BASE < LENTA_TAM; }

// ---------------------------------------------------------------------------
// Funciones aún no portadas: avisan una vez y no hacen nada
__attribute__((unused)) static void pendiente(uint32_t direccion, const char* nombre) {
    static uint32_t vistas[512];
    static int n;
    for (int i = 0; i < n; i++) if (vistas[i] == direccion) return;
    if (n < 512) vistas[n++] = direccion;
    printf("Partido: FUN_%08x (%s) aún no portada\n", direccion, nombre);
    fflush(stdout);
}

static int fin_partido;                  // trap #2: volver al menú

static void p_ec00_proyectar(uint16_t* x, uint16_t* y);
static void p_a724_frame(void);
static void m_e87c(void);
static uint32_t D[8], A[8];
static void m_fde2(void);
static void m_ffc4(void);
static void m_13056(void);

// ---------------------------------------------------------------------------
// Interrupciones del motor (vectores que pone 0xA550)

// FUN_00011f6e: lee los dos joysticks a 0x120DD (puerto 0) y 0x120DE (puerto 1).
// Bits de la tabla 0x11FC8: direcciones; bit 4 = fuego (0 = pulsado)
static void p_11f6e_joysticks(void) {
    uint16_t j = hw_joy0dat() & 0x303;
    uint8_t i = (uint8_t)((j >> 6) | j) & 0xF;
    wr8(0x120DD, rd8(0x11FC8 + i));
    if (!(hw_ciaa_pra() & 0x40)) wr8(0x120DD, rd8(0x120DD) & ~0x10);
    j = hw_joy1dat() & 0x303;
    i = (uint8_t)((j >> 6) | j) & 0xF;
    wr8(0x120DE, rd8(0x11FC8 + i));
    if (!(hw_ciaa_pra() & 0x80)) wr8(0x120DE, rd8(0x120DE) & ~0x10);
}

// Resta BCD de dos bytes: [a, a+1] -= [b, b+1] (como dos sbcd -(A1),-(A0))
static void restar_bcd2(uint32_t a, uint32_t b) {
    int x = 0;
    for (int k = 1; k >= 0; k--) {
        int d = rd8(a + k), s = rd8(b + k);
        int lo = (d & 0xF) - (s & 0xF) - x, hi = (d >> 4) - (s >> 4);
        if (lo < 0) { lo += 10; hi--; }
        x = 0;
        if (hi < 0) { hi += 10; x = 1; }
        wr8(a + k, (uint8_t)((hi << 4) | (lo & 0xF)));
    }
}

// FUN_00011e6e: interrupción de nivel 3 (vertical blank)
static void p_11e6e_vblank(void) {
    wr16(0x11F64, (uint16_t)(rd16(0x11F64) + 1));
    wr8(0x11F6D, 0xFF);
    wr16(0x11F62, (uint16_t)(rd16(0x11F62) + 1));
    // FUN_00012f12: el sonido pedido en 0x1309A se arranca (DMACON) en un frame y en el
    // siguiente se deja el canal apuntando a 0x1309C (silencio), para que suene una vez
    if (rd16(0x13096) == 0) {
        uint16_t d = rd16(0x13098);
        if (d) { audio_wr16(0x96, d); wr8(0x13096, 0xFF); }
        else if (rd16(0x1309A)) { wr16(0x13098, rd16(0x1309A)); wr16(0x1309A, 0); }
    } else {
        uint16_t d = rd16(0x13098);
        if (d) {
            for (int i = 0; i < 4; i++)
                if (d & (1 << i)) {
                    audio_wr16(0xA0 + i * 0x10, 0x0001); audio_wr16(0xA2 + i * 0x10, 0x309C);
                    audio_wr16(0xA4 + i * 0x10, 1);
                }
            wr16(0x13098, 0); wr8(0x13096, 0);
        }
    }
    // reloj del partido: cada [0x7C618] frames resta un segundo (BCD, mm:ss en 0x165E)
    if (!rd8(0x15F2) && (rd8(0x15FC) & 2) && rd16(0x11F64) >= rd16(0x7C618)) {
        wr8(0x1648, 0xFF);
        wr16(0x11F64, 0);
        restar_bcd2(0x165E, 0x1658);
        if (rd8(0x165F) == 0x99) {
            wr8(0x165F, 0x59);
            if (rd8(0x165E) == 0x99) { wr8(0x165E, 0); wr8(0x165F, 0); wr16(0x15F4, 0x0B); }
        }
    }
    p_11f6e_joysticks();
    // 0x12139 bit 0: cambio PAL/NTSC (BEAMCON0); no hace falta en el port
    if (rd8(0x12139) & 1) { wr8(0x12139, rd8(0x12139) & ~1); wr16(0x11F60, (uint16_t)~rd16(0x11F60)); }
}

// FUN_00011fd8 / FUN_0001202e: interrupción del teclado (nivel 2)
static void p_teclado(int raw, int pulsada) {
    if (pulsada) {
        wr8(0x120DF, (uint8_t)raw);
        wr8(0x120E0 + raw, 0xFF);
        wr8(0x120DB, rd8(0x1206A + raw));
    } else {
        wr8(0x120E0 + raw, 0);
        wr8(0x120DF, 0);
    }
}

// ---------------------------------------------------------------------------
// Utilidades

// FUN_0000edda: generador aleatorio del partido (semilla en 0xEDF2)
static uint32_t p_edda_aleatorio(void) {
    uint32_t s = rd32(0xEDF2);
    uint32_t c = s & 0x80000000u;
    s <<= 1;
    if (!c) s ^= 0x1B8D53E9u;
    wr32(0xEDF2, s);
    return s;
}

// FUN_0000ec32: pone a cero d7+1 bytes
static void p_ec32_borrar(uint32_t a0, uint16_t d7) {
    for (int i = 0; i <= d7; i++) wr8(a0 + i, 0);
}

// FUN_000115ea: punteros de los 4 planos (0x7D00 bytes cada uno) y del sprite de
// 0x3B5DE en la copper list A2
static void p_115ea_planos(uint32_t a2, uint32_t d0) {
    for (int p = 0; p < 4; p++, d0 += 0x7D00) {
        wr16(a2 + 0xAE + p * 8, (uint16_t)d0);
        wr16(a2 + 0xB2 + p * 8, (uint16_t)(d0 >> 16));
    }
    wr16(a2 + 0x12A, (uint16_t)0x3B5DE);
    wr16(a2 + 0x12E, (uint16_t)(0x3B5DEu >> 16));
    video_cop1lc(a2);
}

// FUN_000113fa: los 8 sprites apuntan al sprite vacío de 0x133DA
static void p_113fa_sprites(void) {
    uint32_t a0 = rd32(0x1692) + 0x1A;
    for (int i = 0; i < 8; i++, a0 += 8) {
        wr16(a0, (uint16_t)0x133DA);
        wr16(a0 + 4, (uint16_t)(0x133DAu >> 16));
    }
}

// FUN_000115a8: 16 colores (A0) a COLOR00-15 de la copper list (0x13190)
static void p_115a8_paleta(uint32_t a0) {
    for (int i = 0; i < 16; i++) wr16(0x13190 + i * 4, rd16(a0 + i * 2));
}

// FUN_000115ba: 16 colores a COLOR16-31 (0x13344)
static void p_115ba_paleta_sprites(uint32_t a0) {
    for (int i = 0; i < 16; i++) wr16(0x13344 + i * 4, rd16(a0 + i * 2));
}

// FUN_000115ce: colores de las equipaciones: 4 de A1 a 0x132A4 y 4 de A0 a 0x132B4
static void p_115ce_equipaciones(uint32_t a0, uint32_t a1) {
    for (int i = 0; i < 4; i++) {
        wr16(0x132A4 + i * 4, rd16(a1 + i * 2));
        wr16(0x132B4 + i * 4, rd16(a0 + i * 2));
    }
}

// FUN_00011a9a: reubica los punteros de un bloque de datos (cabecera de 0x20 bytes)
static void p_11a9a_reubicar(uint32_t a0) {
    static const uint8_t campos[6] = { 0x2E, 0x64, 0x7C, 0x82, 0x86, 0x8A };
    wr32(0x11A0C, a0);
    for (int i = 0; i < 6; i++)
        wr32(a0 + campos[i], a0 + 0x20 + rd32(a0 + campos[i]));
}

// FUN_0001143a: copia 6 bloques de datos (marcador) a los punteros de 0x16F0
static void p_1143a_marcador(void) {
    uint32_t a0 = rd32(0x11420);
    wr8(0x1141C, 0);
    uint32_t a1 = 0x1708 + rd16(0x1141E) * 4u, a2 = 0x16F0;
    uint16_t d0 = rd16(a1); uint8_t d1 = rd8(a1 + 2);
    for (int k = 0; k < 3; k++, d0 += 8)
        for (int j = 0; j < 2; j++, a2 += 4) {
            uint32_t a3 = rd32(a2) - 4;
            wr16(a3, d0); wr8(a3 + 2, d1);
        }
    int largos = rd16(0x1141E) == 9 ? 0x30 : 0x40;
    for (int b = 0; b < 6; b++) {
        uint32_t d = rd32(0x16F0 + b * 4);
        for (int i = 0; i < largos; i++, a0 += 4, d += 4) wr32(d, rd32(a0));
    }
}

// FUN_00011644: posición de la cámara a partir del objeto seguido ([0x1668]): calcula el
// rectángulo visible (0x1680-0x1686), la dirección del primer plano en la pantalla de
// dibujo (0x167C) y el scroll fino (0x1690, tabla 0x116FC)
static void p_11644_camara(void) {
    uint32_t a0 = rd32(0x1668);
    uint16_t px = rd16(a0), py = rd16(a0 + 2);
    p_ec00_proyectar(&px, &py);
    int16_t x = (int16_t)(px - 0xA0), y = (int16_t)(py - 0x64);
    if (x < 0) x = 0;
    if (x > 0x13F) x = 0x13F;
    if (y < 0) y = 0;
    if (y > 0xC7) y = 0xC7;
    uint16_t d2 = (uint16_t)x, d3 = (uint16_t)y;
    wr16(0x1680, d2 >= 0x20 ? (uint16_t)(d2 - 0x20) : 0);
    wr16(0x1682, d3 >= 0x28 ? (uint16_t)(d3 - 0x20) : 0);
    wr16(0x1684, (uint16_t)(x + 0x140));
    wr16(0x1686, (uint16_t)(y + 0xC8));
    wr32(0x167C, rd32(0x1670) + (uint32_t)((x & 0xFFF0) >> 3));
    wr16(0x1690, rd8(0x116FC + (x & 0xF)));
    wr32(0x167C, rd32(0x167C) + (uint32_t)y * 80u);
}

// FUN_0000ec00: proyección en perspectiva de una posición de la pista (x, y) a la pantalla
// de 640x400 (lo lejano se junta hacia el centro)
static void p_ec00_proyectar(uint16_t* x, uint16_t* y) {
    uint16_t d0 = (uint16_t)(*x - 0x4000);
    uint16_t d2 = (uint16_t)(((uint16_t)(*y >> 1) + 0x3E80) >> 7);
    uint32_t p = ((uint32_t)d0 * d2) << 2;
    d0 = (uint16_t)(p >> 16);
    d0 = (uint16_t)(d0 - d2 + 0x140);
    *y = (uint16_t)((*y >> 6) - 0x1AE);
    if ((int16_t)d0 < 0) d0 = 0;
    *x = d0;
}

// ---------------------------------------------------------------------------
// Descompresor (FUN_000104f4): flujo de bits leído hacia atrás desde el final del bloque,
// con literales y copias de lo ya escrito. A0 = datos (long inicial: longitud), A1 = destino.
// Devuelve 0 si la suma de control cuadra.
static uint32_t dz_a0, dz_d0, dz_d5;
static int dz_bit(void) {
    int c = dz_d0 & 1;
    dz_d0 >>= 1;
    if (!dz_d0) {
        dz_a0 -= 4; dz_d0 = rd32(dz_a0); dz_d5 ^= dz_d0;
        c = dz_d0 & 1;
        dz_d0 = (dz_d0 >> 1) | 0x80000000u;
    }
    return c;
}
static uint16_t dz_bits(int n) {
    uint16_t v = 0;
    while (n--) v = (uint16_t)((v << 1) | dz_bit());
    return v;
}
static int p_104f4_descomprimir(uint32_t a0, uint32_t a1) {
    uint32_t largo = rd32(a0);
    a0 += 4 + largo;
    a0 -= 4; uint32_t a2 = rd32(a0) + a1;
    a0 -= 4; dz_d5 = rd32(a0);
    a0 -= 4; dz_d0 = rd32(a0);
    dz_d5 ^= dz_d0;
    dz_a0 = a0;
    do {
        uint16_t d1, d2, d3, d4 = 0;
        if (!dz_bit()) {
            d1 = 8; d3 = 1;
            if (!dz_bit()) {
                d1 = 3; d4 = 0;
            literales:
                d2 = dz_bits(d1);
                d3 = (uint16_t)(d2 + d4);
                for (int k = 0; k <= d3; k++) wr8(--a2, (uint8_t)dz_bits(8));
                continue;
            }
        } else {
            d2 = dz_bits(2);
            if (d2 < 2) { d1 = (uint16_t)(9 + d2); d3 = (uint16_t)(d2 + 2); }
            else if (d2 == 3) { d1 = 8; d4 = 8; goto literales; }
            else { d3 = dz_bits(8); d1 = 12; }
        }
        d2 = dz_bits(d1);
        for (int k = 0; k <= d3; k++) { a2--; wr8(a2, rd8(a2 + d2)); }
    } while (a1 < a2);
    return dz_d5 ? -1 : 0;
}

// FUN_00011576: descomprime A0 en la pantalla de dibujo
static void p_11576_imagen(uint32_t a0) { p_104f4_descomprimir(a0, rd32(0x1670)); }

// FUN_00010d18: borra la otra pantalla entera (0x1F400 bytes)
static void p_10d18_borrar(void) {
    uint32_t a = rd32(0x1674);
    for (uint32_t i = 0; i < 0x1F400; i++) wr8(a + i, 0);
}

// ---------------------------------------------------------------------------
// Fundidos (FUN_0001170c / 11742 / 117b2): de la paleta A0 a la A1 en 16 pasos de 2 frames,
// escribiendo d7+1 colores en la copper list A2 (valor en +2, cada 4 bytes)
static void p_11742_preparar(uint32_t a0, uint32_t a1, int d7) {
    uint32_t a2 = 0x11864, a3 = 0x11804;
    for (int i = 0; i <= d7; i++) {
        uint16_t d = rd16(a1 + i * 2), o = rd16(a0 + i * 2);
        for (int s = 8; s >= 0; s -= 4) {
            wr16(a3, (uint16_t)(((d >> s) & 0xF) - ((o >> s) & 0xF))); a3 += 2;
        }
        wr16(a2, (uint16_t)((o >> 4) & 0xF0)); a2 += 2;
        wr16(a2, (uint16_t)(o & 0xF0)); a2 += 2;
        wr16(a2, (uint16_t)((o << 4) & 0xF0)); a2 += 2;
    }
}
static void p_117b2_paso(uint32_t a2, int d7) {
    for (int i = 0; i < (d7 + 1) * 3; i++)
        wr16(0x11864 + i * 2, (uint16_t)(rd16(0x11864 + i * 2) + rd16(0x11804 + i * 2)));
    for (int i = 0; i <= d7; i++) {
        uint16_t r = rd16(0x11864 + i * 6), g = rd16(0x11866 + i * 6), b = rd16(0x11868 + i * 6);
        wr16(a2 + 2 + i * 4, (uint16_t)(((r & 0xF0) << 4) | (g & 0xF0) | ((b & 0xF0) >> 4)));
    }
}
static void p_1170c_fundido(uint32_t a0, uint32_t a1, uint32_t a2, int d7) {
    wr8(0x11803, 0xFF);
    p_11742_preparar(a0, a1, d7);
    for (int paso = 0; paso < 16; paso++) {
        p_117b2_paso(a2, d7);
        wr16(0x11F62, 0);
        while (rd16(0x11F62) <= 1) esperar_vblank();
    }
    wr8(0x11803, 0);
}

// ---------------------------------------------------------------------------
// Textos con la fuente proporcional (bloque de 0x1A67A, reubicado por FUN_00011a9a).
// Campos: +0x6E alto, +0x74 línea del subrayado, +0x76 desplazamiento de la sombra,
// +0x7A/+0x7B primer carácter y uno más que el último, +0x7C mapa de bits, +0x80 módulo,
// +0x82 (posición en bits, ancho) por carácter, +0x86 avance, +0x8A ajuste.
#define FUENTE   0x11A0Cu
#define T_ESTILO 0x11A10u
#define T_COLOR  0x11A12u
#define T_X      0x11A14u
#define T_Y      0x11A16u

// FUN_00011b90: prepara el carácter c; -1 si no está en la fuente
static int p_11b90_caracter(uint8_t c) {
    uint32_t f = rd32(FUENTE);
    if (c < rd8(f + 0x7A) || c >= rd8(f + 0x7B)) return -1;
    uint16_t i = (uint16_t)(c - rd8(f + 0x7A));
    uint32_t e = rd32(f + 0x82) + i * 4u;
    uint16_t pos = rd16(e), ancho = rd16(e + 2);
    wr16(0x11A1A, ancho);
    wr16(0x11A18, pos & 0xF);
    wr32(0x11A1C, rd32(f + 0x7C) + (uint32_t)(pos >> 4) * 2u);
    wr32(0x11A20, rd32(f + 0x86) + i * 2u);
    wr32(0x11A24, rd32(f + 0x8A) + i * 2u);
    return 0;
}

// FUN_00011aee: ancho en píxeles del texto
static uint16_t p_11aee_ancho(uint32_t a0) {
    uint16_t w = 0;
    for (uint8_t c; (c = rd8(a0++)) != 0;) {
        if (p_11b90_caracter(c) < 0) break;
        w = (uint16_t)(w + rd16(rd32(0x11A20)) + rd16(rd32(0x11A24)));
    }
    return w;
}

// FUN_00011c08: dibuja el carácter preparado con el blitter (y su sombra si el estilo
// tiene el bit 0): A = mapa de la fuente, B = máscara de la línea, C/D = pantalla.
// En cada plano: si el bit del color está a 1 se suma (OR) y si no se borra.
static void p_11c08_dibujar_caracter(void) {
    uint32_t f = rd32(FUENTE);
    uint16_t x = rd16(T_X);
    for (;;) {
        uint32_t a0 = rd32(0x11A2C);
        uint16_t d0 = (uint16_t)(x + rd16(rd32(0x11A24)));
        uint16_t d1 = rd16(T_Y);
        a0 += (uint32_t)(uint16_t)(d1 * 40) + (uint32_t)(d0 >> 4) * 2u;
        uint16_t sh = d0 & 0xF, inicio = rd16(0x11A18);
        if (sh < inicio) { a0 -= 2; sh += 16; }
        sh = (uint16_t)(sh - inicio);
        uint16_t palabras = (uint16_t)(((inicio + rd16(0x11A1A)) >> 4) + 2);
        uint16_t tam = (uint16_t)((rd16(f + 0x6E) << 6) + palabras);
        uint32_t m = 0x11A70;
        for (int k = (tam & 0x3F) - 3; k >= 0; k--, m += 2) wr16(m, 0xFFFF);
        wr16(m, rd16(0x11A50 + ((inicio + rd16(0x11A1A)) & 0xF) * 2u));
        uint16_t w2 = (uint16_t)((tam & 0x3F) * 2);
        blt.afwm = rd16(0x11A30 + inicio * 2u);
        blt.alwm = 0xFFFF;
        blt.amod = (int16_t)(rd16(f + 0x80) - w2);
        blt.bmod = (int16_t)(0 - w2);
        blt.cmod = blt.dmod = (int16_t)(0x28 - w2);
        blt.con1 = (uint16_t)(sh << 12);
        for (int p = 0; p < 4; p++, a0 += 0x1F40) {
            blt.con0 = (uint16_t)((sh << 12) | (((rd8(0x11A13) >> p) & 1) ? 0xFEA : 0xF2A));
            blt.apt = rd32(0x11A1C); blt.bpt = 0x11A70; blt.cpt = a0; blt.dpt = a0;
            blitter_size(tam);
        }
        blt.afwm = blt.alwm = 0xFFFF;
        for (int k = 0; k < 10; k++) wr16(0x11A70 + k * 2, 0);
        if (!(rd8(0x11A11) & 1) || rd8(0x11A98)) break;
        x = (uint16_t)(rd16(T_X) + rd16(f + 0x76));  // sombra
        wr8(0x11A98, 0xFF);
    }
    wr8(0x11A98, 0);
    wr16(T_X, (uint16_t)(rd16(T_X) + rd16(rd32(0x11A20)) + rd16(rd32(0x11A24))));
}

// FUN_00011d9c: subrayado del texto (una línea; color = nibble alto)
static void p_11d9c_subrayar(void) {
    uint32_t f = rd32(FUENTE);
    uint16_t w = p_11aee_ancho(rd32(0x11A28));
    uint16_t x = rd16(T_X), y = (uint16_t)(rd16(T_Y) + rd16(f + 0x74) + 1);
    uint32_t a0 = rd32(0x11A2C) + (uint32_t)(uint16_t)(y * 40) + (uint32_t)(x >> 4) * 2u;
    uint16_t fin = (uint16_t)(x + w);
    uint16_t m1 = rd16(0x11A30 + (x & 0xF) * 2u), m3 = rd16(0x11A50 + (fin & 0xF) * 2u);
    int16_t n = (int16_t)((fin >> 4) - (x >> 4));
    if (!n) return;
    n = (int16_t)(n - 2);
    for (int p = 0; p < 4; p++, a0 += 0x1F40) {
        uint32_t a = a0;
        int on = (rd8(0x11A13) >> (4 + p)) & 1;
        wr16(a, on ? (uint16_t)(rd16(a) | m1) : (uint16_t)(rd16(a) & ~m1)); a += 2;
        for (int k = 0; k <= n; k++, a += 2) wr16(a, on ? 0xFFFF : 0);
        wr16(a, on ? (uint16_t)(rd16(a) | m3) : (uint16_t)(rd16(a) & ~m3));
    }
}

// FUN_00011b2e: escribe un texto (acaba en 0) en la pantalla a1, en (x, y).
// color: nibble bajo letra, alto subrayado. estilo: bit 0 sombra, bit 1 subrayado,
// bit 2 centrado entre x y 'ancho'
static void p_11b2e_texto(uint32_t a0, uint32_t a1, uint16_t x, uint16_t y,
                          uint16_t color, uint16_t estilo, uint16_t ancho) {
    wr32(0x11A28, a0); wr32(0x11A2C, a1);
    wr16(T_Y, y); wr16(T_COLOR, color); wr16(T_ESTILO, estilo);
    if (estilo & 4) {                            // FUN_00011b16: centrar
        uint16_t w = p_11aee_ancho(a0);
        x = (uint16_t)(x + ((uint16_t)(ancho - x - w) >> 1));
    }
    wr16(T_X, x);
    if (rd8(0x11A11) & 2) p_11d9c_subrayar();
    for (uint8_t c; (c = rd8(a0++)) != 0;) {
        if (p_11b90_caracter(c) < 0) break;
        p_11c08_dibujar_caracter();
    }
}

// FUN_0000ed84: byte BCD a texto (sin cero a la izquierda), acabado en 0
static void p_ed84_bcd(uint32_t a0, uint8_t v) {
    if (v & 0xF0) wr8(a0++, (uint8_t)('0' + (v >> 4)));
    wr8(a0++, (uint8_t)('0' + (v & 0xF)));
    wr8(a0, 0);
}

// ---------------------------------------------------------------------------
// Iconos de los mandos en la presentación (pantalla de 320x200, planos cada 0x1F40)

// FUN_000111ba: guarda el fondo (a1, módulo d4) en a2
static void p_111ba_guardar(uint32_t a1, uint32_t a2, uint16_t d4, uint16_t tam) {
    blt.con0 = 0x09F0; blt.con1 = 0; blt.amod = (int16_t)d4; blt.dmod = 0;
    blt.afwm = blt.alwm = 0xFFFF;
    blt.dpt = a2;
    for (int p = 0; p < 4; p++) { blt.apt = a1 + p * 0x1F40u; blitter_size(tam); }
}

// FUN_00011048: dibuja el icono a0 (32 px de ancho, 4 planos seguidos) en (x, y) de la
// pantalla de dibujo con máscara (OR de sus planos); antes guarda el fondo en a2
static void p_11048_icono(uint32_t a0, uint32_t a2, uint16_t x, uint16_t y, uint16_t tam) {
    uint32_t a1 = rd32(0x1670) + (uint32_t)(uint16_t)(y * 40) + ((x & 0xFFF0u) >> 3);
    uint16_t d4 = (uint16_t)(0x28 - (tam & 0x3F) * 2);
    p_111ba_guardar(a1, a2, d4, tam);
    uint16_t t2 = (uint16_t)(tam - 1);
    blt.con0 = 0x09F0; blt.con1 = 0; blt.amod = 0; blt.bmod = 0; blt.dmod = 0;
    blt.afwm = blt.alwm = 0xFFFF;
    blt.apt = a0; blt.dpt = 0x8FB0;
    blitter_size(t2);
    blt.con0 = 0x0FFC;                           // máscara |= plano siguiente del icono
    for (int p = 0; p < 3; p++) { blt.dpt = 0x8FB0; blt.bpt = 0x8FB0; blitter_size(t2); }
    uint16_t sh = (uint16_t)((x & 0xF) << 12);
    blt.con0 = (uint16_t)(sh | 0x0FCA);          // D = (máscara & icono) | (~máscara & fondo)
    blt.con1 = sh;
    blt.amod = blt.bmod = -2;
    blt.cmod = blt.dmod = (int16_t)d4;
    blt.alwm = 0;
    blt.bpt = a0;
    for (int p = 0; p < 4; p++, a1 += 0x1F40) {
        blt.apt = 0x8FB0; blt.cpt = a1; blt.dpt = a1;
        blitter_size(tam);
    }
    blt.alwm = 0xFFFF;
}

// FUN_00011232: vuelve a poner el fondo guardado a0 en (x, y)
static void p_11232_fondo(uint32_t a0, uint16_t x, uint16_t y, uint16_t tam) {
    uint32_t a1 = rd32(0x1670) + (uint32_t)(uint16_t)(y * 40) + ((x & 0xFFF0u) >> 3);
    blt.con0 = 0x09F0; blt.con1 = 0; blt.amod = 0;
    blt.dmod = (int16_t)(0x28 - (tam & 0x3F) * 2);
    blt.afwm = blt.alwm = 0xFFFF;
    blt.apt = a0;
    for (int p = 0; p < 4; p++, a1 += 0x1F40) { blt.dpt = a1; blitter_size(tam); }
}

// FUN_0000fa70 / FUN_0000faca: icono del mando de cada equipo (0x160C / 0x160D:
// 0 ordenador, 1 y 2 joystick)
static uint32_t icono_mando(uint8_t m) { return m == 0 ? 0x1A1A2 : m == 1 ? 0x19DA2 : 0x19FA2; }
static void p_fa70_mando(void) {
    p_11048_icono(icono_mando(rd8(0x160C)), rd32(0x1670) + 0x8000, 0xAA, 0x69, 0x803);
}
static void p_faca_mando(void) {
    p_11048_icono(icono_mando(rd8(0x160D)), rd32(0x1670) + 0x7D00, 0x76, 0x69, 0x803);
}

// ---------------------------------------------------------------------------
// Datos de los equipos (FUN_0000a8ac / a9f8 / aa70)

// FUN_0000a9f8: los 6 jugadores de la alineación (puestos de la tabla 0x1696) a sus
// fichas de 0x20 bytes (a2): número de jugador y atributos escalados a 0-128
static void p_a9f8_alineacion(uint32_t a0, uint32_t a2) {
    for (int k = 0; k < 6; k++, a2 += 0x20) {
        uint8_t puesto = (uint8_t)rd16(0x1696 + k * 2);
        uint32_t a1 = a0; uint8_t n = 1;
        for (int g = 0; g < 10 && rd8(a1 + 5) != puesto; g++) { n++; a1 += 0x14; }
        wr8(a2 + 0x1A, n);
        for (int i = 0; i < 5; i++) wr8(a2 + 0x1B + i, (uint8_t)((rd8(a1 + i) << 7) / 100));
    }
}

// FUN_0000aba4 / FUN_0000abac: desplazan las posiciones de los jugadores (táctica)
static void p_aba4(uint32_t a0, int16_t d) { wr16(a0, (uint16_t)(rd16(a0) - d)); wr16(a0 + 8, (uint16_t)(rd16(a0 + 8) - d)); }
static void p_abac(uint32_t a0, int16_t d) {
    wr16(a0, (uint16_t)(rd16(a0) + d)); wr16(a0 + 8, (uint16_t)(rd16(a0 + 8) + d));
    wr16(a0 + 0x10, (uint16_t)(rd16(a0 + 0x10) + d));
}

static void p_a8ac_equipos(void) {
    uint32_t ea = rd32(0x7C7EE), eb = rd32(0x7C7F2);
    wr32(0x1622, 0x7CDB0u + (int16_t)rd16(ea + 4));
    wr32(0x1626, 0x7CDB0u + (int16_t)rd16(eb + 4));
    // equipaciones: si coinciden (o chocan 7/9, 1/2, 3/6) el visitante usa la segunda
    uint16_t d0 = rd16(ea + 8), d1 = rd16(eb + 8);
    for (;;) {
        if (d0 == d1) d0 = rd16(ea + 0xA);
        uint16_t lo = d0, hi = d1;
        if (hi < lo) { uint16_t t = lo; lo = hi; hi = t; }
        if ((lo == 7 && hi == 9) || (lo == 1 && hi == 2) || (lo == 3 && hi == 6)) { d1 = rd16(eb + 0xA); continue; }
        break;
    }
    uint32_t c0 = 0x16A8u + d0 * 6u, c1 = 0x16A8u + d1 * 6u;
    for (int i = 0; i < 3; i++) {
        wr16(0x17A4 + 0xA + i * 2, rd16(c1 + i * 2));
        wr16(0x17A4 + 0x1A + i * 2, rd16(c0 + i * 2));
    }
    p_a9f8_alineacion(rd32(0x1622), 0x2858);
    p_a9f8_alineacion(rd32(0x1626), 0x2918);
    uint8_t t = rd8(ea + 0x1D);
    if (t & 4) wr8(0x1618, 0xFF);
    if ((t & 3) == 2 || (t & 3) == 3) { p_aba4(0x1B06, 0xE00); p_aba4(0x1B2E, 0xE00); p_aba4(0x1B56, 0xE00); }
    else if ((t & 3) == 1) { p_abac(0x1AEE, 0xE00); p_abac(0x1B16, 0xE00); p_abac(0x1B3E, 0xE00); }
    t = rd8(eb + 0x1D);
    if (t & 4) wr8(0x1619, 0xFF);
    if ((t & 3) == 2 || (t & 3) == 3) { p_aba4(0x1B7E, -0xE00); p_aba4(0x1BA6, -0xE00); p_aba4(0x1BCE, -0xE00); }
    else if ((t & 3) == 1) { p_abac(0x1B66, -0xE00); p_abac(0x1B8E, -0xE00); p_abac(0x1BB6, -0xE00); }
    if (rd8(0x7C736)) {
        wr8(0x160C, 2);
        if (rd8(0x7C737)) wr8(0x160D, 1);
    } else if (rd8(0x7C737)) wr8(0x160D, 2);
}

// FUN_0000aa9e: suplentes disponibles (ni lesionados ni en el médico) y titulares
static uint16_t p_aa9e_plantilla(uint32_t equipo, uint32_t a1, uint32_t a2) {
    uint32_t a0 = 0x7CDB0u + (int16_t)rd16(equipo + 4);
    uint16_t n = 0;
    for (uint8_t d0 = 1; d0 <= 10; d0++, a0 += 0x14) {
        uint8_t puesto = rd8(a0 + 5);
        if (puesto) wr8(a1 + puesto - 1, d0);
        else if (rd8(a0 + 6) != 1 && rd8(a0 + 6) != 5) { n++; wr8(a2++, d0); }
    }
    return n;
}
static void p_aa70_plantillas(void) {
    wr16(0x15CE, p_aa9e_plantilla(rd32(0x7C7EE), 0x29F8, 0x29FE));
    wr16(0x15D0, p_aa9e_plantilla(rd32(0x7C7F2), 0x2A08, 0x2A0E));
}

// ---------------------------------------------------------------------------
// Bobs: objetos de 0x20 bytes en 0x2478 (1 disco, 2 sombra, 3-4 marcas, 9-20 jugadores...):
// +0/+2 posición en la pista, +4/+6 en pantalla, +8/+A la del frame anterior, +C gráfico
// (32 px de ancho, 4 planos seguidos), +10/+14 fondos guardados (uno por pantalla),
// +18/+19 "hay fondo guardado" (uno por pantalla), +1A/+1B punto de apoyo y alto, +1C bits
// (0: el 4º plano borra; 2: visible), +1D/+1E marca de los pies.
// Pantalla del partido: 640x400, 80 bytes por línea, planos cada 0x7D00.

static uint32_t pos_pantalla(uint16_t x, uint16_t y) {
    return rd32(0x1670) + (uint32_t)(int32_t)(int16_t)(uint16_t)(y * 80 + ((x & 0xFFF0u) >> 3));
}

// FUN_000109b4: guarda el fondo (3 palabras de ancho) de a1 en a4
static void p_109b4_guardar(uint32_t a6, uint32_t a1, uint32_t a4, uint16_t tam) {
    wr8(a6 + 0x18, 0xFF);
    blt.dmod = 0; blt.amod = 0x4A; blt.con0 = 0x09F0; blt.con1 = 0;
    blt.dpt = a4;
    for (int p = 0; p < 4; p++) { blt.apt = a1 + p * 0x7D00u; blitter_size(tam); }
}

// FUN_000105b8: repone el fondo guardado en a4 si la marca *a1 lo indica
static void p_105b8_reponer(uint32_t a6, uint16_t x, uint16_t y, uint32_t a4, uint32_t marca) {
    uint8_t m = rd8(marca);
    wr8(marca, m & ~1);
    if (!(m & 1)) return;
    uint32_t a1 = pos_pantalla(x, y);
    uint16_t tam = (uint16_t)((rd8(a6 + 0x1B) << 6) + 3);
    blt.dmod = 0x4A; blt.amod = 0; blt.con0 = 0x09F0; blt.con1 = 0;
    blt.apt = a4;
    for (int p = 0; p < 4; p++) { blt.dpt = a1 + p * 0x7D00u; blitter_size(tam); }
}

// FUN_00010866: bob tapado en parte por las vallas (máscara de pantalla completa mascara)
static void p_10866_bob_tapado(uint32_t a6, uint16_t x, uint16_t y, uint32_t a0, uint32_t a4,
                               uint32_t mascara, uint16_t resta) {
    uint16_t sh = (uint16_t)((x & 0xF) << 12);
    uint16_t off = (uint16_t)(y * 80 + ((x & 0xFFF0u) >> 3));
    uint16_t tam = (uint16_t)((rd8(a6 + 0x1B) << 6) + 3);
    uint32_t a3 = mascara + (uint32_t)(int32_t)(int16_t)(uint16_t)(off - resta);
    // máscara del bob (desplazada) quitando lo que tapa la valla
    blt.amod = -2; blt.bmod = 0x4A; blt.dmod = 0; blt.alwm = 0;
    blt.con0 = (uint16_t)(sh | 0x0D30); blt.con1 = 0;
    blt.dpt = 0x8FB0; blt.apt = a0; blt.bpt = a3;
    blitter_size(tam);
    blt.con0 = (uint16_t)(sh | 0x0FBA); blt.cmod = 0;
    for (int p = 0; p < 3; p++) { blt.bpt = a3; blt.cpt = 0x8FB0; blt.dpt = 0x8FB0; blitter_size(tam); }
    blt.alwm = 0xFFFF;
    uint32_t a1 = rd32(0x1670) + (uint32_t)(int32_t)(int16_t)off;
    p_109b4_guardar(a6, a1, a4, tam);
    blt.cmod = blt.dmod = 0x4A; blt.amod = 0; blt.bmod = -2;
    blt.con0 = 0x0FCA; blt.con1 = sh;
    blt.bpt = a0;
    for (int p = 0; p < 4; p++, a1 += 0x7D00) {
        if (p == 3 && (rd8(a6 + 0x1C) & 1)) blt.con0 = 0x0B0A;
        blt.apt = 0x8FB0; blt.cpt = a1; blt.dpt = a1;
        blitter_size(tam);
    }
}

// FUN_00010652: dibuja el bob a0 en (x, y) guardando antes el fondo en a4
static void p_10652_bob(uint32_t a6, uint16_t x, uint16_t y, uint32_t a0, uint32_t a4) {
    uint8_t h = rd8(a6 + 0x1B);
    uint16_t pie = (uint16_t)(h + y);
    if (h != 2 && pie < 0x47) p_10866_bob_tapado(a6, x, y, a0, a4, 0x1DB86, 0x0A00);
    else if (pie >= 0x176) p_10866_bob_tapado(a6, x, y, a0, a4, 0x1E6C6, 0x6AE0);
    else {
        uint16_t sh = (uint16_t)((x & 0xF) << 12);
        uint32_t a1 = pos_pantalla(x, y);
        uint16_t tam = (uint16_t)((h << 6) + 3);
        p_109b4_guardar(a6, a1, a4, tam);
        uint16_t t2 = (uint16_t)(tam - 1), plano = (uint16_t)(h * 4);
        // máscara = OR de los 4 planos
        blt.amod = blt.bmod = blt.cmod = blt.dmod = 0;
        blt.con0 = 0x0FFE; blt.con1 = 0;
        blt.bpt = a0; blt.cpt = a0 + plano; blt.apt = a0 + 2u * plano; blt.dpt = 0x8FB0;
        blitter_size(t2);
        blt.con0 = 0x0DFC; blt.bpt = 0x8FB0; blt.dpt = 0x8FB0;
        blitter_size(t2);
        blt.cmod = blt.dmod = 0x4A; blt.amod = blt.bmod = -2; blt.alwm = 0;
        blt.con0 = (uint16_t)(sh | 0x0FCA); blt.con1 = sh;
        blt.bpt = a0;
        for (int p = 0; p < 4; p++, a1 += 0x7D00) {
            if (p == 3 && (rd8(a6 + 0x1C) & 1)) blt.con0 = (uint16_t)(sh | 0x0B0A);
            blt.apt = 0x8FB0; blt.cpt = a1; blt.dpt = a1;
            blitter_size(tam);
        }
    }
    blt.alwm = 0xFFFF;
}

static uint32_t objeto(uint8_t n) { return 0x2478u + (uint32_t)(int32_t)(int16_t)(uint16_t)((uint16_t)(uint8_t)(n - 1) << 5); }

// FUN_0000e4b2: repone los fondos de los bobs dibujados en esta pantalla (en orden inverso)
static void p_e4b2_reponer(void) {
    uint32_t a0 = rd32(0x1688);
    if (!rd8(a0)) return;
    a0 += 0x14;
    for (int k = 0; k < 20; k++) {
        uint32_t a6 = objeto(rd8(--a0));
        p_105b8_reponer(a6, rd16(a6 + 8), rd16(a6 + 0xA), rd32(a6 + 0x14), a6 + 0x18);
    }
}

// FUN_0000e4ec: la posición en pantalla pasa a ser la anterior
static void p_e4ec_anteriores(void) {
    for (uint32_t a6 = 0x2478; a6 < 0x2478 + 20 * 0x20; a6 += 0x20) {
        wr16(a6 + 8, rd16(a6 + 4)); wr16(a6 + 0xA, rd16(a6 + 6));
    }
}

// FUN_00010a22: marca de un píxel bajo los pies de un jugador (opción 0x7C804)
static void p_10a22_pies(uint32_t a6) {
    uint32_t a1 = rd32(0x1670);
    uint16_t x = (uint16_t)(rd16(a6 + 4) + rd8(a6 + 0x1A)), y = (uint16_t)(rd16(a6 + 6) + rd8(a6 + 0x1B));
    if (rd8(a6 + 0x1D) & 0x80) {
        uint16_t off = (uint16_t)(y * 80 + ((x & 0xFFF0u) >> 3));
        wr16(a6 + 0x1E, off);
        a1 += (uint32_t)(int32_t)(int16_t)off;
        uint16_t bit = (uint16_t)(0x8000u >> (x & 0xF));
        int p0 = (rd16(a1) & bit) != 0, p1 = (rd16(a1 + 0x7D00) & bit) != 0;
        int p2 = (rd16(a1 + 0xFA00) & bit) != 0, p3 = (rd16(a1 + 0x17700) & bit) != 0;
        if (p0 != p1 || p2 || !p3) return;
        wr16(a1, rd16(a1) ^ bit); wr16(a1 + 0x7D00, rd16(a1 + 0x7D00) ^ bit);
        wr8(a6 + 0x1D, (uint8_t)(x & 0xF));
    } else {
        a1 += (uint32_t)(int32_t)(int16_t)rd16(a6 + 0x1E);
        uint16_t bit = (uint16_t)(0x8000u >> (rd8(a6 + 0x1D) & 0xF));
        wr16(a1, rd16(a1) ^ bit); wr16(a1 + 0x7D00, rd16(a1 + 0x7D00) ^ bit);
        wr8(a6 + 0x1D, 0xFF);
    }
}

static void p_e58c_dibujar_lista(void);

// FUN_0000e57a: proyecta los 20 objetos y dibuja los visibles en el orden de 0x1688
static void p_e57a_dibujar(void) {
    for (uint32_t a6 = 0x2478; a6 < 0x2478 + 20 * 0x20; a6 += 0x20) {   // FUN_0000e508
        uint16_t x = rd16(a6), y = rd16(a6 + 2);
        p_ec00_proyectar(&x, &y);
        x = (uint16_t)(x - rd8(a6 + 0x1A)); y = (uint16_t)(y - rd8(a6 + 0x1B));
        if ((int16_t)x < 0) x = 0;
        wr16(a6 + 4, x); wr16(a6 + 6, y);
    }
    wr16(0x247E, (uint16_t)(rd16(0x247E) - rd16(0x1566)));   // altura del disco
    if ((int16_t)(rd16(0x24BC) - 0x10) < 0) wr16(0x24BC, 0); else wr16(0x24BC, (uint16_t)(rd16(0x24BC) - 0x10));
    if ((int16_t)(rd16(0x24DC) - 0x10) < 0) wr16(0x24DC, 0); else wr16(0x24DC, (uint16_t)(rd16(0x24DC) - 0x10));
    if (rd8(0x7C804))
        for (uint32_t a6 = 0x2578; a6 < 0x2578 + 12 * 0x20; a6 += 0x20) p_10a22_pies(a6);
    p_e58c_dibujar_lista();
}

// FUN_0000e58c: dibuja los objetos visibles en el orden de la lista [0x1688]
static void p_e58c_dibujar_lista(void) {
    uint32_t a2 = rd32(0x1688);
    for (int k = 0; k < 20; k++) {
        uint32_t a6 = objeto(rd8(a2++));
        if (rd8(a6 + 0x1C) & 4) {
            uint16_t x = rd16(a6 + 4), y = rd16(a6 + 6);
            if ((uint16_t)(x + 0x20) >= rd16(0x1680) && x < rd16(0x1684) &&
                (uint16_t)(rd8(a6 + 0x1B) + y) >= rd16(0x1682) && y < rd16(0x1686))
                p_10652_bob(a6, x, y, rd32(a6 + 0xC), rd32(a6 + 0x14));
        }
        uint32_t t = rd32(a6 + 0x14); wr32(a6 + 0x14, rd32(a6 + 0x10)); wr32(a6 + 0x10, t);
        uint8_t b = rd8(a6 + 0x18); wr8(a6 + 0x18, rd8(a6 + 0x19)); wr8(a6 + 0x19, b);
    }
}

// FUN_0000e772: ordena los objetos por x y luego por y (cubetas en 0xA34C) para dibujarlos
// de atrás adelante (lista en [0x1688]); apunta las parejas de jugadores que están cerca
// para los choques
static void p_e772_ordenar(void) {
    uint32_t a1 = 0x26D8;
    for (uint8_t n = 20; n >= 1; n--, a1 -= 0x20) {
        uint32_t a0 = 0xA34Cu + (uint16_t)((uint16_t)(rd16(a1) - 0x4000) >> 8);
        while (rd8(a0)) a0++;
        wr8(a0, n);
    }
    uint32_t a3 = 0xA34C, a4 = 0xA330;
    for (int k = 0; k < 20; k++) {
        while (!rd8(a3)) a3++;
        wr8(a4++, rd8(a3)); wr8(a3++, 0);
    }
    a4 = rd32(0x1688);
    for (int k = 0; k < 20; k++) {
        uint8_t n = rd8(0xA330 + k);
        uint16_t y = rd16(objeto(n) + 2);
        uint32_t a0 = 0xA34Cu + (uint16_t)((uint16_t)(y - 0x7B00) >> 6);
        while (rd8(a0)) a0++;
        wr8(a0, n);
    }
    a3 = 0xA34C;
    uint32_t a2 = 0xA4F0;
    for (int k = 0; k < 20; k++) {
        while (!rd8(a3)) a3++;
        uint8_t d0 = rd8(a3), d1 = rd8(a3 + 1);
        if (!d1) d1 = rd8(a3 + 2);
        if (d1) { wr8(a2++, d0); wr8(a2++, d1); }
        wr8(a4++, d0); wr8(a3++, 0);
    }
    if (rd8(0x15FC) & 4) return;
    for (uint32_t a0 = 0xA4F0; a0 < 0xA4F0 + 40;) {
        if (!rd16(a0)) break;
        uint8_t d0 = rd8(a0), d1 = rd8(a0 + 1);
        wr8(a0, 0); wr8(a0 + 1, 0); a0 += 2;
        if (d0 <= 8 || d1 <= 8 || d0 == 14 || d1 == 14 || d0 == 20 || d1 == 20) continue;
        D[0] = d0; D[1] = d1; m_e87c();
    }
}

// FUN_00010b4c: repone el fondo de 48x12 de una portería/banquillo
static void p_10b4c_reponer(uint32_t a0, uint32_t a1) {
    blt.con0 = 0x09F0; blt.con1 = 0; blt.amod = 0; blt.dmod = 0x44;
    blt.apt = a1;
    for (int p = 0; p < 4; p++, a0 += 0x7D00) { blt.dpt = a0; blitter_size(0x306); }
}

// FUN_0000e27a / FUN_0000e2f4: suplentes en los banquillos de cada equipo
static void p_banquillo(uint16_t off, uint32_t fondo, uint32_t a6, uint16_t n) {
    p_10b4c_reponer(rd32(0x1670) + off, fondo);
    for (uint16_t k = 0; k < n; k++, a6 += 0x20) {
        wr8(a6 + 0x1A, 0xF);
        uint16_t x = rd16(a6), y = rd16(a6 + 2);
        p_ec00_proyectar(&x, &y);
        wr16(a6 + 4, (uint16_t)(x - 0xF));
        wr16(a6 + 6, (uint16_t)(y - rd8(a6 + 0x1B) - 0x12));
    }
    a6 -= n * 0x20u;
    for (int k = 0; k < 4; k++, a6 += 0x20)
        p_10652_bob(a6, rd16(a6 + 4), rd16(a6 + 6), rd32(a6 + 0xC), rd32(a6 + 0x14));
}
static void p_e27a_banquillo1(void) { p_banquillo(0xB70, 0x9EB0, 0x2758, rd16(0x15CE)); }
static void p_e2f4_banquillo2(void) { p_banquillo(0xB54, 0xA0F0, 0x27D8, rd16(0x15D0)); }

// FUN_0000e63a: repone el fondo del objeto 0x26F8 en (0x30, 0x58)
static void p_e63a(void) {
    uint32_t a6 = 0x26F8;
    p_105b8_reponer(a6, 0x30, 0x58, rd32(a6 + 0x14), a6 + 0x18);
    uint8_t b = rd8(a6 + 0x18); wr8(a6 + 0x18, rd8(a6 + 0x19)); wr8(a6 + 0x19, b);
}

// FUN_0000e74c: dibuja el fotograma d0 (de 0x200 bytes) del gráfico a0 en el objeto a6
static void p_e74c(uint32_t a6, uint32_t a0, uint16_t d0) {
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)(d0 << 9);
    wr32(a6 + 0xC, a0);
    p_10652_bob(a6, rd16(a6 + 4), rd16(a6 + 6), a0, rd32(a6 + 0x14));
}

// ---------------------------------------------------------------------------
// Panel inferior: mensajes que pasan (5º plano, desde la línea 0xE1)

// FUN_0000edf6: margen para centrar un texto en 20 caracteres
static uint16_t p_edf6_margen(uint32_t a1) {
    uint16_t n = 0;
    do n++; while (rd8(a1++));
    return (uint16_t)((uint16_t)(0x14 - n) >> 1);
}

// FUN_00010f4c: compone los mensajes pedidos en 0x14B4 (equipo, {tipo, dato}...)
static void p_10f4c_mensajes(void) {
    if (!rd16(0x14B4)) return;
    wr8(0x14CE, 0); wr16(0x1410, 0); wr16(0x1412, 0);
    for (int i = 0; i < 0x78; i++) wr8(0x14CF + i, ' ');
    uint32_t a6 = 0x14B4, a2, a3;
    if (rd16(a6) != 2) { a2 = rd32(0x1622); a3 = rd32(0x163C); }
    else { a2 = rd32(0x1626); a3 = rd32(0x1638); }
    a6 += 2;
    uint32_t a0 = 0x14CF;
    for (;;) {
        a0 += 0x14;
        uint16_t t = rd16(a6); a6 += 2;
        uint32_t s, d;
        if (t == 0) { s = rd32(a6); a6 += 4; d = a0 + p_edf6_margen(s); }
        else if (t == 1) {
            uint16_t n = rd16(a6); a6 += 2;
            s = a2 + (uint32_t)(n - 1) * 0x14 + 7;
            uint16_t c = 0;
            uint32_t q = s;
            do c++; while (rd8(q++) != ' ');
            d = a0 + (uint16_t)((uint16_t)(0x14 - c) >> 1);
        } else if (t == 2) { s = a3; d = a0 + p_edf6_margen(s); }
        else break;
        do wr8(d++, rd8(s++)); while (rd8(s));
    }
    wr8(a0, 0);
    for (int i = 0; i < 26; i++) wr8(0x14B4 + i, 0);
}

// FUN_00010e2e: hace avanzar los mensajes (8 px por frame, pausa de 30 frames cada 20 letras)
static void p_10e2e_mensajes(void) {
    if (rd8(0x14CE)) { wr8(0x14CE, (uint8_t)(rd8(0x14CE) - 1)); return; }
    if (!rd8(0x14CF + rd16(0x1410))) { p_10f4c_mensajes(); return; }
    uint16_t w = (uint16_t)((rd16(0x1412) + 8) & 0xF);
    wr16(0x1412, w);
    if (!w) {
        uint16_t i = (uint16_t)(rd16(0x1410) + 2);
        wr16(0x1410, i);
        if (i == 0x14 || i == 0x28 || i == 0x3C || i == 0x50) wr8(0x14CE, 0x1E);
        uint32_t a0 = 0x14CFu + i;
        for (int k = 0; k < 20; k++) {
            uint8_t c = rd8(a0++);
            if (!c) { a0 = 0x14CF; c = rd8(a0++); }
            uint32_t g = 0x1A3A2u + (uint16_t)((uint16_t)(c - 0x20) << 3);
            for (int l = 0; l < 8; l++) wr8(0x1414 + k + l * 0x14, rd8(g + l));
        }
    }
    blt.afwm = rd16(0x11A30 + w * 2u); blt.alwm = rd16(0x11A50 + w * 2u);
    blt.con0 = (uint16_t)(((15 - w) << 12) | 0x09F0); blt.con1 = 0;
    blt.amod = 0; blt.dmod = 0x3C;
    blt.apt = 0x1414; blt.dpt = 0x3B932;
    blitter_size(0x20A);
    blt.afwm = blt.alwm = 0xFFFF;
}

// FUN_00010dd8: copia el panel compensando el scroll fino de la pista
static void p_10dd8_panel(void) {
    p_10e2e_mensajes();
    blt.con0 = (uint16_t)((((0xFF - rd16(0x1690)) & 0xF) << 12) | 0x09F0); blt.con1 = 0;
    blt.amod = 0x28; blt.dmod = 0x28;
    blt.apt = 0x3B608; blt.dpt = 0x3B5DE;
    blitter_size(0x514);
}

// ---------------------------------------------------------------------------
// Pantalla de presentación (copper list 0x132DA: 320x200, 4 planos cada 0x1F40)

static jmp_buf salida_partido;           // trap #2

// FUN_000118c4: apaga la paleta, borra la otra pantalla, prepara la copper list de la
// presentación sobre esa pantalla y descomprime en ella el fondo (0x1F8E6)
static void p_118c4_presentacion(void) {
    uint32_t a1 = rd32(0x1692) + 0x6E;
    for (int i = 0; i < 16; i++) wr16(a1 + i * 4, 0);
    p_10d18_borrar();
    for (int i = 0; i < 0x20; i++) wr16(0x132E2 + i * 2, rd16(rd32(0x1692) + 0x18 + i * 2));
    for (int i = 0; i < 8; i++) {
        wr16(0x132E4 + i * 8, (uint16_t)0x133DA);
        wr16(0x132E8 + i * 8, (uint16_t)(0x133DAu >> 16));
    }
    wr32(0x1664, rd32(0x1670));
    uint32_t d0 = rd32(0x1674);
    wr32(0x1670, d0);
    for (int p = 0; p < 4; p++, d0 += 0x1F40) {
        wr16(0x13384 + p * 8, (uint16_t)d0);
        wr16(0x13388 + p * 8, (uint16_t)(d0 >> 16));
    }
    wr32(0x166C, rd32(0x1670) + 0x7D00);
    video_cop1lc(0x132DA);
    p_11576_imagen(0x1F8E6);
}

// FUN_00011996: vuelve a la pista: la pantalla guardada en 0x1664 pasa a ser la de dibujo,
// la copia en la otra y pone la copper list del partido
static void p_11996_volver_pista(void) {
    wr32(0x1670, rd32(0x1664));
    uint32_t a0 = rd32(0x1670), a1 = rd32(0x1674);
    for (uint32_t i = 0; i < 0x1F400; i++) wr8(a1 + i, rd8(a0 + i));
    p_11644_camara();
    uint32_t a2 = rd32(0x1692);
    wr16(a2 + 0xCE, rd16(0x1690));
    p_115ea_planos(a2, rd32(0x167C));
    uint32_t t;
    t = rd32(0x167C); wr32(0x167C, rd32(0x1678)); wr32(0x1678, t);
    t = rd32(0x1670); wr32(0x1670, rd32(0x1674)); wr32(0x1674, t);
}

// FUN_00011368: dígito d (0-15) de 13 líneas a los datos de un sprite (cada 4 bytes)
static void p_11368_digito(uint32_t a1, uint16_t d) {
    uint32_t a0 = 0x13C12u + rd16(0x1730 + (d & 0xF) * 2u);
    for (int k = 0; k < 13; k++, a1 += 4) wr8(a1, rd8(a0++));
}

// FUN_000112d0: el reloj (mm:ss en BCD, 0x165E/0x165F) en los sprites del marcador
static void p_112d0_reloj(void) {
    uint8_t m = rd8(0x165E), s = rd8(0x165F);
    p_11368_digito(0x133EE, m >> 4); p_11368_digito(0x133EF, m);
    p_11368_digito(0x1357E, s >> 4); p_11368_digito(0x1357F, s);
}

// FUN_00011318: los goles de los dos equipos (BCD, 0x165A/0x165C) en el marcador
static void p_11318_goles(void) {
    uint8_t a = rd8(0x165A), b = rd8(0x165C);
    p_11368_digito(0x13432, a >> 4); p_11368_digito(0x13433, a);
    p_11368_digito(0x135C2, b >> 4); p_11368_digito(0x135C3, b);
}

// FUN_0001138c: equipaciones (gráficos de 0x7C626...) a los sprites del marcador y punteros
// de los 6 sprites del marcador en la copper list del partido
static void p_1138c_marcador(void) {
    for (int i = 0; i < 0x38; i++) {
        wr8(0x13706 + i, rd8(0x7C6A6 + i)); wr8(0x1384A + i, rd8(0x7C6E6 + i));
        wr8(0x1398E + i, rd8(0x7C626 + i)); wr8(0x13AD2 + i, rd8(0x7C666 + i));
    }
    uint32_t a0 = rd32(0x1692) + 0x1A;
    for (int k = 0; k < 6; k++, a0 += 8) {
        uint32_t d = 0x133E2u + rd16(0x16E4 + k * 2);
        wr16(a0, (uint16_t)d); wr16(a0 + 4, (uint16_t)(d >> 16));
    }
}

// FUN_000114da: carga del disco el fondo de la pista comprimido (0x9BE4 bytes del sector
// 0x2EC a 0x5B06E). El original pide el disco si no está; aquí siempre está.
static void p_114da_cargar_pista(void) {
    disco_leer(0x5B06E, 0x9BE4, 0x2EC);
}

// FUN_00010ad4: copia el fondo de una portería (48x12, 4 planos de la pista) a a1
static void p_10ad4_guardar_porteria(uint32_t a0, uint32_t a1) {
    blt.con0 = 0x09F0; blt.con1 = 0; blt.amod = 0x44; blt.dmod = 0;
    blt.afwm = blt.alwm = 0xFFFF;
    blt.dpt = a1;
    for (int p = 0; p < 4; p++, a0 += 0x7D00) { blt.apt = a0; blitter_size(0x306); }
}

// FUN_00011550: descomprime la pista en 0x3BC6E y deja las dos pantallas preparadas
static void p_11550_pista(void) {
    p_104f4_descomprimir(0x5B06E, 0x3BC6E);
    wr32(0x1664, 0x3BC6E);
    wr32(0x1674, 0x5B06E);
    // FUN_0000aae2: guarda el fondo de las porterías y coloca los dos porteros
    p_10ad4_guardar_porteria(0x3BC6Eu + 0xB70, 0x9EB0);
    p_10ad4_guardar_porteria(0x3BC6Eu + 0xB54, 0xA0F0);
    wr16(0x2718 + 4, 0xFC);  wr16(0x2718 + 6, 0x28);
    wr16(0x2738 + 4, 0x164); wr16(0x2738 + 6, 0x28);
}

// FUN_0000fb20: presentación (y descanso): equipos, entrenadores, marcador y mandos;
// espera el botón de fuego. Si el partido ha terminado, vuelve al menú (trap #2).
static void p_fb20_presentacion(void) {
    if (rd8(0x7C7FF) >= 3 && rd16(0x1656) >= 3) {
        wr16(0x1656, 4);
        if (rd8(0x165C) == rd8(0x165A)) { m_fde2(); return; }
        wr16(0x1656, 3);
    }
    uint32_t t = 0x1BF8u + rd16(0x1BF8 + rd16(0x1656) * 2u);
    t += rd16(t + rd16(0x7C7FC) * 2u);
    uint32_t pant = rd32(0x1670);
    p_11b2e_texto(t, pant, 0, 0x20, 0xAA, 6, 0x140);              // "Start of game." etc.
    p_11b2e_texto(t, pant, 0, 0x20, 0x88, 6, 0x13E);
    p_11b2e_texto(0x1BDE, pant, 0, 0x5A, 0x0A, 4, 0x140);          // "V"
    p_11b2e_texto(0x1BDE, pant, 0, 0x5A, 0x08, 4, 0x13E);
    p_11b2e_texto(0x7C60C, pant, 0x20, 0x5A, 0x0A, 4, 0x8C);      // nombres de los jugadores
    p_11b2e_texto(0x7C60C, pant, 0x20, 0x5A, 0x08, 4, 0x8A);
    p_11b2e_texto(0x7C600, pant, 0xB4, 0x5A, 0x0A, 4, 0x120);
    p_11b2e_texto(0x7C600, pant, 0xB4, 0x5A, 0x08, 4, 0x11E);
    p_ed84_bcd(0x164C, rd8(rd32(0x1644)));                         // goles
    p_11b2e_texto(0x164C, pant, 0x20, 0x6E, 0x0A, 4, 0x8C);
    p_11b2e_texto(0x164C, pant, 0x20, 0x6E, 0x08, 4, 0x8A);
    p_ed84_bcd(0x164C, rd8(rd32(0x1640)));
    p_11b2e_texto(0x164C, pant, 0xB4, 0x6E, 0x0A, 4, 0x120);
    p_11b2e_texto(0x164C, pant, 0xB4, 0x6E, 0x08, 4, 0x11E);
    if (rd16(0x1656) == 0) { p_fa70_mando(); p_faca_mando(); }
    p_1170c_fundido(0x1744, 0x17E4, 0x13342, 15);
    if (rd8(0x1636)) p_114da_cargar_pista();
    for (;;) {
        wr16(0x11F62, 0);
        while (rd16(0x11F62) == 0) esperar_vblank();
        if (rd16(0x1656) == 0) {
            p_11232_fondo(rd32(0x1670) + 0x7D00, 0x76, 0x69, 0x803);
            p_11232_fondo(rd32(0x1670) + 0x8000, 0xAA, 0x69, 0x803);
            p_fa70_mando(); p_faca_mando();
            // arriba/abajo en el joystick 1 intercambia los mandos de los dos equipos
            if ((~rd8(0x120DE)) & 3) {
                if (!rd8(0x1632)) {
                    wr8(0x1632, 0xFF);
                    if (rd8(0x160C)) wr8(0x160C, rd8(0x160C) == 1 ? 2 : 1);
                    if (rd8(0x160D)) wr8(0x160D, rd8(0x160D) == 1 ? 2 : 1);
                }
            } else wr8(0x1632, 0);
        }
        if (!(rd8(0x120DD) & 0x10) || !(rd8(0x120DE) & 0x10)) break;
        if (rd8(0x120E0 + 0x45)) { fin_partido = 1; longjmp(salida_partido, 1); }   // Esc
    }
    wr16(0x1656, (uint16_t)(rd16(0x1656) + 1));
    if (rd16(0x1656) != 1) {                     // fin del partido
        wr8(0x7C738, rd8(rd32(0x1640)));
        wr8(0x7C739, rd8(rd32(0x1644)));
        longjmp(salida_partido, 1);
    }
    p_1170c_fundido(0x17E4, 0x1744, 0x13342, 15);
}

// FUN_0000f8bc: presentación del partido o descanso entre periodos y saque inicial
static void p_f8bc_presentacion(void) {
    wr8(0x1660, 0);
    wr8(0x15F2, 0xFF);
    audio_wr16(0xC8, 0);                         // público en silencio
    audio_wr16(0xD8, 0);
    wr8(0x1636, 0);
    uint16_t periodo = rd16(0x1656);
    int pista;
    if (periodo >= 3 && (rd8(0x7C7FF) < 3 || rd8(0x165C) != rd8(0x165A))) pista = 0;
    else pista = rd8(0x7C804) || periodo == 0;
    if (pista) { wr32(0x1670, 0x5B06E); wr32(0x1674, 0x3BC6E); wr8(0x1636, 0xFF); }
    p_118c4_presentacion();
    if (rd16(0x1656) != 0 && rd16(0x1656) < 3) m_fde2();
    else p_fb20_presentacion();
    if (rd16(0x1656) != 1) m_ffc4();
    wr8(0x165E, rd8(0x164A));
    wr8(0x165F, rd8(0x164B));
    p_112d0_reloj();
    p_11318_goles();
    p_1138c_marcador();
    wr16(0x2478, 0x8000);
    wr16(0x247A, 0xA610);
    wr32(0x1668, 0x2478);
    if (rd8(0x1636)) p_11550_pista();
    p_11996_volver_pista();
    p_e27a_banquillo1();
    p_e2f4_banquillo2();
    uint32_t t = rd32(0x1670); wr32(0x1670, rd32(0x1674)); wr32(0x1674, t);
    p_e27a_banquillo1();
    p_e2f4_banquillo2();
    p_e63a();
    p_a724_frame();
    p_e63a();
    wr16(0x15BA, 0); wr16(0x15BE, 0);
    p_e74c(0x2718, 0x1CF86, 0);                  // porterías
    p_e74c(0x2738, 0x1C786, 0);
    p_a724_frame();
    p_e74c(0x2718, 0x1CF86, 0);
    p_e74c(0x2738, 0x1C786, 0);
    p_1170c_fundido(0x1744, 0x17A4, rd32(0x1692) + 0x6C, 15);
    p_115a8_paleta(0x17A4);
    wr8(0x15FC, rd8(0x15FC) & ~0x40);
    for (int k = 0; k < 20; k++) {
        uint32_t a0 = 0x2478 + k * 0x20u;
        wr8(a0 + 0x1C, rd8(a0 + 0x1C) & ~4);
        wr8(a0 + 0x18, 0); wr8(a0 + 0x19, 0);
    }
    static const uint16_t marcar[6] = { 0x2494, 0x24B4, 0x2534, 0x2514, 0x2574, 0x2554 };
    for (int k = 0; k < 6; k++) wr8(marcar[k], rd8(marcar[k]) | 4);
    wr16(0x15F4, 0);
    wr8(0x15F2, 0);
    wr8(0x15FC, rd8(0x15FC) | 4);
}

// ---------------------------------------------------------------------------
// Bucle de frame

// FUN_0000a724: espera al vertical blank (mínimo 2 frames por iteración), cambia de
// búfer y actualiza la copper list
static void p_a724_frame(void) {
    wr8(0x11F6D, 0);
    while (!rd8(0x11F6D)) esperar_vblank();
    while (rd16(0x11F62) < 2) esperar_vblank();
    wr16(0x11F62, 0);
    if (rd8(0x1141C)) p_1143a_marcador();
    m_13056();
    p_11644_camara();
    uint32_t a2 = rd32(0x1692);
    wr16(a2 + 0xCE, rd16(0x1690));               // BPLCON1: scroll fino
    p_115ea_planos(a2, rd32(0x167C));
    p_10dd8_panel();
    uint32_t t;
    t = rd32(0x167C); wr32(0x167C, rd32(0x1678)); wr32(0x1678, t);
    t = rd32(0x1670); wr32(0x1670, rd32(0x1674)); wr32(0x1674, t);
    t = rd32(0x1688); wr32(0x1688, rd32(0x168C)); wr32(0x168C, t);
    if (rd8(0x11803)) {                          // fundido pendiente de la paleta
        for (int i = 0; i < 16; i++) wr16(a2 + 0x6E + i * 4, rd16(0x17A4 + i * 2));
        p_1170c_fundido(0x1744, 0x17A4, a2 + 0x6C, 15);
        wr8(0x11803, 0);
        wr16(0x11F62, 0);
    }
}

// FUN_0000a7e4: preparación del partido
static void p_a7e4_preparar(void) {
    wr32(0x1670, 0x3BC6E);
    wr32(0x1674, 0x5B06E);
    p_11a9a_reubicar(0x1A67A);
    if (rd8(0x7C805)) {
        // repetición activada: búfer circular en la memoria lenta, terminado en -1
        wr32(0x162A, LENTA_BASE);
        memset(lenta, 0, 0x1405 * 4);
        memset(lenta + 0x1405 * 4, 0xFF, 4);
    }
    p_ec32_borrar(0xA330, 0x1B);
    p_ec32_borrar(0xA34C, 0xDB);
    p_ec32_borrar(0xA4F0, 0x27);
    p_ec32_borrar(0xA518, 0x1B);
    p_ec32_borrar(0xA534, 0x1B);
    wr16(0x1620, rd8(0x16A2 + rd8(0x7C802)));
    p_115a8_paleta(0x1744);
    for (int i = 0; i < 0x12; i++) wr16(0x3B88A + i * 2, 0xAAAA);
    p_a8ac_equipos();
    p_aa70_plantillas();
    p_115ce_equipaciones(0x7C726, 0x7C72E);
    p_f8bc_presentacion();
}

// ---------------------------------------------------------------------------
// Lógica del partido traducida automáticamente del 68000 (motor.inc, generado por
// traductor.py): registros, banderas y memoria como en el original. Las funciones ya
// portadas a mano se llaman desde ahí con las envolturas h_XXXX.

static int fX, fN, fZ, fV, fC;

// Registros del chip (0xDFF000): blitter; el resto (color 0, audio...) se ignora
static void custom_wr16(uint32_t r, uint16_t v) {
    switch (r & 0x1FE) {
    case 0x40: blt.con0 = v; break;
    case 0x42: blt.con1 = v; break;
    case 0x44: blt.afwm = v; break;
    case 0x46: blt.alwm = v; break;
    case 0x48: blt.cpt = (blt.cpt & 0xFFFF) | ((uint32_t)v << 16); break;
    case 0x4A: blt.cpt = (blt.cpt & 0xFFFF0000u) | v; break;
    case 0x4C: blt.bpt = (blt.bpt & 0xFFFF) | ((uint32_t)v << 16); break;
    case 0x4E: blt.bpt = (blt.bpt & 0xFFFF0000u) | v; break;
    case 0x50: blt.apt = (blt.apt & 0xFFFF) | ((uint32_t)v << 16); break;
    case 0x52: blt.apt = (blt.apt & 0xFFFF0000u) | v; break;
    case 0x54: blt.dpt = (blt.dpt & 0xFFFF) | ((uint32_t)v << 16); break;
    case 0x56: blt.dpt = (blt.dpt & 0xFFFF0000u) | v; break;
    case 0x58: blitter_size(v); break;
    case 0x60: blt.cmod = (int16_t)v; break;
    case 0x62: blt.bmod = (int16_t)v; break;
    case 0x64: blt.amod = (int16_t)v; break;
    case 0x66: blt.dmod = (int16_t)v; break;
    case 0x70: blt.cdat = v; break;
    case 0x72: blt.bdat = v; break;
    case 0x74: blt.adat = v; break;
    default: audio_wr16(r, v); break;      // sonido (Paula) y DMACON
    }
}
static uint16_t custom_rd16(uint32_t r) {
    switch (r & 0x1FE) {
    case 0x02: return 0;                          // DMACONR: el blitter nunca está ocupado
    case 0x06: return (uint16_t)rand();           // VHPOSR
    default: return 0;
    }
}
static int es_custom(uint32_t a) { return (a & 0xFFF000u) == 0xDFF000u; }
static int es_cia(uint32_t a) { return (a & 0xFF0000u) == 0xBF0000u; }

// Leer los contadores del vblank es esperar: así los bucles de espera del original avanzan
#ifdef TRAZA_MOTOR
static uint32_t traza[64]; static int traza_i; static long traza_n;
static void m_entra(uint32_t f) {
    static uint16_t ult; if (rd16(0x11F64) != ult) { ult = rd16(0x11F64); traza_n = 0; }
    traza[traza_i++ & 63] = f;
    if (++traza_n > 20000000) {
        printf("motor colgado; últimas funciones:");
        for (int k = 0; k < 64; k++) printf(" %x", traza[(traza_i + k) & 63]);
        printf("\n15F4=%X 1656=%X 15FC=%X\n", rd16(0x15F4), rd16(0x1656), rd8(0x15FC));
        exit(3);
    }
}
#define M_ENTRA(x) m_entra(x)
#endif
#ifdef TRAZA_MOTOR
static void m_lectura(uint32_t a) {
    static uint16_t ult; static long n;
    if (rd16(0x11F64) != ult) { ult = rd16(0x11F64); n = 0; }
    if (++n > 50000000) { printf("bucle leyendo %X, 15F4=%X 1656=%X:", a, rd16(0x15F4), rd16(0x1656)); for (int k = 0; k < 64; k++) printf(" %x", traza[(traza_i + k) & 63]); printf("\n"); exit(4); }
}
#else
#define m_lectura(a)
#endif
// y si el código se queda leyendo el teclado o los joysticks (que cambia la interrupción)
// sin esperar al vblank, también es un bucle de espera
static void m_espera(uint32_t a) {
    m_lectura(a);
    a &= 0xFFFFFE;
    if (a == 0x11F62 || a == 0x11F64) { esperar_vblank(); return; }
    if (a >= 0x120D0 && a < 0x12160) {
        static uint16_t ult; static int n;
        if (rd16(0x11F64) != ult) { ult = rd16(0x11F64); n = 0; }
        if (++n > 500) { esperar_vblank(); n = 0; }
    }
}
static uint8_t m_rd8(uint32_t a) {
    a &= 0xFFFFFF;
    if (es_lenta(a)) return lenta[a - LENTA_BASE];
    if (es_custom(a)) return (uint8_t)(custom_rd16(a & ~1u) >> ((a & 1) ? 0 : 8));
    if (es_cia(a)) return 0xFF;
    m_espera(a);
    return rd8(a);
}
static uint16_t m_rd16(uint32_t a) {
    a &= 0xFFFFFF;
    if (es_lenta(a)) return (uint16_t)(lenta[a - LENTA_BASE] << 8 | lenta[(a + 1 - LENTA_BASE) & (LENTA_TAM - 1)]);
    if (es_custom(a)) return custom_rd16(a);
    if (es_cia(a)) return 0xFFFF;
    m_espera(a);
    return rd16(a);
}
static uint32_t m_rd32(uint32_t a) { return ((uint32_t)m_rd16(a) << 16) | m_rd16(a + 2); }
static void m_wr8(uint32_t a, uint8_t v) {
    a &= 0xFFFFFF;
    if (es_lenta(a)) { lenta[a - LENTA_BASE] = v; return; }
    if (es_custom(a)) { custom_wr16(a & ~1u, (uint16_t)(v << 8 | v)); return; }   // el byte va a las dos mitades
    if (es_cia(a)) return;
    wr8(a, v);
}
static void m_wr16(uint32_t a, uint16_t v) {
    a &= 0xFFFFFF;
    if (es_lenta(a)) { lenta[a - LENTA_BASE] = (uint8_t)(v >> 8); lenta[(a + 1 - LENTA_BASE) & (LENTA_TAM - 1)] = (uint8_t)v; return; }
    if (es_custom(a)) { custom_wr16(a, v); return; }
    if (es_cia(a)) return;
    wr16(a, v);
}
static void m_wr32(uint32_t a, uint32_t v) { m_wr16(a, (uint16_t)(v >> 16)); m_wr16(a + 2, (uint16_t)v); }

__attribute__((unused)) static void m_trap(int n) {
    if (n == 2) longjmp(salida_partido, 1);      // fin del partido: volver al menú
    printf("Partido: trap #%d\n", n);
}

// Envolturas de las funciones portadas a mano (mismos registros que el original)
static void h_a724(void)  { p_a724_frame(); }
static void h_1170c(void) { p_1170c_fundido(A[0], A[1], A[2], (int16_t)D[7]); }
static void h_11742(void) { p_11742_preparar(A[0], A[1], (int16_t)D[7]); }
static void h_117b2(void) { p_117b2_paso(A[2], (int16_t)D[7]); }
static void h_114da(void) { p_114da_cargar_pista(); }
static void h_11576(void) { p_11576_imagen(A[0]); }
static void h_115a8(void) { p_115a8_paleta(A[0]); }
static void h_115ba(void) { p_115ba_paleta_sprites(A[0]); }
static void h_118c4(void) { p_118c4_presentacion(); }
static void h_11996(void) { p_11996_volver_pista(); }
static void h_11b2e(void) {
    p_11b2e_texto(A[0], A[1], (uint16_t)D[0], (uint16_t)D[1], (uint16_t)D[2], (uint16_t)D[3], (uint16_t)D[4]);
}
static void h_10dd8(void) { p_10dd8_panel(); }
static void h_112d0(void) { p_112d0_reloj(); }
static void h_11318(void) { p_11318_goles(); }
static void h_e4b2(void)  { p_e4b2_reponer(); }
static void h_e58c(void)  { p_e58c_dibujar_lista(); }
static void h_e63a(void)  { p_e63a(); }
static void h_e60c(void) {
    uint32_t a6 = 0x26F8;
    p_10652_bob(a6, 0x30, 0x58, rd32(a6 + 0xC), rd32(a6 + 0x14));
    uint8_t b = rd8(a6 + 0x18); wr8(a6 + 0x18, rd8(a6 + 0x19)); wr8(a6 + 0x19, b);
}

#include "motor.inc"

// FUN_0000a550: arranque del motor y bucle principal
static void p_a550_principal(void) {
    p_115ea_planos(rd32(0x1692), 0x5B06E);
    p_113fa_sprites();
    wr32(0x12D40, 0x4B66E);
    wr32(0xEDF2, (uint32_t)rand() << 8 ^ (uint32_t)rand());   // semilla: VHPOSR al arrancar
    wr16(0x11F62, 0);
    while (rd16(0x11F62) == 0) { p_edda_aleatorio(); esperar_vblank(); }
    wr32(0x140C, rd32(0xEDF2));
    m_12d80();
    p_a7e4_preparar();
    // ruido del público: canales 2 y 3 en bucle, empezando en silencio (FUN_00012eaa)
    D[0] = 0; D[1] = 2; D[2] = 0; m_12eaa();
    audio_wr16(0xC8, 0);
    D[0] = 2; D[1] = 3; D[2] = 0; m_12eaa();
    audio_wr16(0xD8, 0);

    while (!fin_partido) {
        if (rd8(0x1634)) m_101da();
        p_e4b2_reponer();
        p_e4ec_anteriores();
        if (rd8(0x120F9) & 1) { wr8(0x120F9, rd8(0x120F9) & ~1); m_f008(); }
        if (rd8(0x15FC) & 0x80) wr16(0x15F4, 0x15);
        if (rd8(0x15FC) & 0x08) m_103c4();
        if (!(rd8(0x15FC) & 0x04) && (rd8(0x12130) & 1)) {
            wr8(0x12130, rd8(0x12130) & ~1);
            m_f05e();
        }
        if (rd8(0x15FC) & 0x40) p_f8bc_presentacion();
        m_e404();
        m_db9a();
        m_c9f2();
        m_dbc8();
        m_e434();
        p_e772_ordenar();
        m_eb06();
        m_e36e();
        p_e57a_dibujar();
        m_10198();
        m_ec2c();
        m_12ffe();
        p_a724_frame();
        // Mientras el motor no esté portado: Esc termina el partido
        if (rd8(0x120E0 + 0x45)) fin_partido = 1;
    }
}

// ---------------------------------------------------------------------------
void partido_jugar(void) {
    if (!disco_listo()) {
        printf("No se puede jugar el partido: falta faceoff.adf\n");
        return;
    }
    // trap #1 machaca el menú: se guarda la memoria para volver como si se hubiera recargado
    static uint8_t copia[0x7C000];
    memcpy(copia, chip_ram, sizeof copia);
    void (*int_menu)(void) = amiga_interrupcion;
    void (*tec_menu)(int, int) = amiga_tecla;
    uint32_t cop_menu = video_leer_cop1lc();

    audio_parar();                           // la música del menú se corta
    disco_leer(0x1000, 0x3AC6E, 0x102);
    for (int i = 0; i < 0x80; i++) wr8(0x120E0 + i, 0);
    amiga_interrupcion = p_11e6e_vblank;
    amiga_tecla = p_teclado;
    amiga_puerto0_joystick = 1;
    fin_partido = 0;
    A[7] = 0x7BC00;                          // pila del motor traducido

    if (!setjmp(salida_partido)) p_a550_principal();

    // trap #2: vuelta al menú
    audio_parar();
    uint8_t resultado[2] = { rd8(0x7C738), rd8(0x7C739) };
    memcpy(chip_ram, copia, sizeof copia);
    wr8(0x7C738, resultado[0]); wr8(0x7C739, resultado[1]);
    amiga_interrupcion = int_menu;
    amiga_tecla = tec_menu;
    amiga_puerto0_joystick = 0;
    video_cop1lc(cop_menu);
}
