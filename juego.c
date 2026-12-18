// Rutinas del juego portadas desde el código 68k (Face-Off, Krisalis 1991, versión M5).
// Se mantiene la lógica y los efectos sobre la Chip RAM del original; las esperas a la
// interrupción de frame (CONTADOR_FRAMES) se sustituyen por esperar_vblank().
#include <stdio.h>
#include <setjmp.h>
#include "juego.h"
#include "partido.h"
#include "musica.h"
#include "campeon.h"
#include "liga_disco.h"

static jmp_buf reinicio_menu;           // vuelta a 0x31C4 después de un partido
static int reinicio_listo;
#include "amiga.h"
#include "blitter.h"
#include "texto.h"

#define MODO_OPCIONES 0x7C7FEu   // 0 = opción central del menú, 1 = entrenador, 2 = partido

// ---------------------------------------------------------------------------
// FUN_00007582: descompresor ByteKiller. Lee los datos hacia atrás desde el final:
//   [long tamaño comprimido][datos...][long primeros bits][long checksum][long tamaño final]
typedef struct { uint32_t a0, d0, d5; } Bits;

static int bk_bit(Bits* s) {                       // lsr.l #1,D0 / bsr 0x7620
    int c = (int)(s->d0 & 1);
    s->d0 >>= 1;
    if (s->d0 == 0) {
        s->a0 -= 4;
        uint32_t v = rd32(s->a0);
        s->d5 ^= v;
        c = (int)(v & 1);
        s->d0 = (v >> 1) | 0x80000000u;            // move #$10,CCR / roxr.l #1,D0
    }
    return c;
}

static uint16_t bk_bits(Bits* s, int n) {          // FUN_0000762c
    uint16_t v = 0;
    while (n--) v = (uint16_t)((v << 1) | bk_bit(s));
    return v;
}

int f_7582_bytekiller(uint32_t a0, uint32_t a1) {
    Bits s;
    a0 += 4 + rd32(a0);
    a0 -= 4; uint32_t a2 = a1 + rd32(a0);          // final del destino (se escribe hacia atrás)
    a0 -= 4; s.d5 = rd32(a0);
    a0 -= 4; s.d0 = rd32(a0);
    s.d5 ^= s.d0;
    s.a0 = a0;

    do {
        int literal = 0;
        uint16_t nbits = 0, cuenta = 0;
        if (bk_bit(&s)) {
            uint16_t t = bk_bits(&s, 2);
            if (t < 2)       { nbits = 9 + t; cuenta = t + 2; }               // copia corta
            else if (t == 3) { literal = 1; cuenta = bk_bits(&s, 8) + 8; }    // literales largos
            else             { cuenta = bk_bits(&s, 8); nbits = 12; }         // copia larga
        } else {
            if (bk_bit(&s))  { nbits = 8; cuenta = 1; }                       // copia de 2 bytes
            else             { literal = 1; cuenta = bk_bits(&s, 3); }        // literales cortos
        }
        if (literal) {
            for (int i = 0; i <= cuenta; i++) { a2--; wr8(a2, (uint8_t)bk_bits(&s, 8)); }
        } else {
            uint16_t desp = bk_bits(&s, nbits);
            for (int i = 0; i <= cuenta; i++) { a2--; wr8(a2, rd8(a2 + desp)); }
        }
    } while ((int32_t)a1 < (int32_t)a2);

    return s.d5 == 0 ? 0 : -1;
}

// ---------------------------------------------------------------------------
// FUN_00009830: escribe los 4 BPLxPT en la copper list (y COP1LC = 0xA7E0)
void f_9830_poner_pantalla(uint32_t d0) {
    for (int i = 0; i < 4; i++) {
        wr16(COPPER_LIST + 0xF2 + i * 8, (uint16_t)d0);          // BPLxPTL
        wr16(COPPER_LIST + 0xF6 + i * 8, (uint16_t)(d0 >> 16));  // BPLxPTH
        d0 += 0x1F40;
    }
}

// FUN_0000325e: espera al frame e intercambia el doble buffer
void f_325e_cambiar_pantalla(void) {
    wr16(CONTADOR_FRAMES, 0);
    while (rd16(CONTADOR_FRAMES) == 0) esperar_vblank();
    uint32_t d0 = rd32(PANTALLA_DIBUJO);
    wr32(PANTALLA_DIBUJO, rd32(PANTALLA_VISIBLE));
    wr32(PANTALLA_VISIBLE, d0);
    f_9830_poner_pantalla(d0);
}

// FUN_00009ace: copia una pantalla completa (4 planos, 32000 bytes) con el Blitter
void f_9ace_copiar_pantalla(uint32_t a0, uint32_t a1) {
    blt.con0 = 0x0FF0; blt.con1 = 0;   // D = A
    blt.amod = 0; blt.dmod = 0;
    blt.apt = a0; blt.dpt = a1;
    blitter_size(0x3E80);              // 250 líneas x 64 palabras
}

// FUN_000099ec: si 0x1C7E es 0, SPR0PT = 0x9A94 en la copper list
void f_99ec_puntero_sprite0(void) {
    if (rd8(0x1C7E) != 0) return;
    wr16(COPPER_LIST + 0x1E, 0x9A94);  // SPR0PTL
    wr16(COPPER_LIST + 0x22, 0x0000);  // SPR0PTH
}

// FUN_00009b04: descomprime una imagen en la pantalla de dibujo
void f_9b04_descomprimir_imagen(uint32_t a0) {
    f_7582_bytekiller(a0, rd32(PANTALLA_DIBUJO));
}

// ---------------------------------------------------------------------------
// FUN_0000a50e: guarda en a2 el fondo (4 planos) que va a tapar un bob
void f_a50e_guardar_fondo(uint32_t a1, uint32_t a2, uint16_t d2, uint16_t d4) {
    blt.con0 = 0x09F0; blt.con1 = 0;   // D = A
    blt.amod = (int16_t)d4; blt.dmod = 0;
    blt.alwm = 0xFFFF;
    blt.apt = a1; blt.dpt = a2;
    blitter_size(d2);
    for (int p = 1; p < 4; p++) {      // D sigue donde quedó
        a1 += 0x1F40;
        blt.apt = a1;
        blitter_size(d2);
    }
    blt.alwm = 0xFFFF;
}

// FUN_0000a39c: dibuja un bob de 4 planos con máscara (cookie-cut) en la pantalla de dibujo.
// d2 = BLTSIZE (alto<<6 | palabras+1): los datos tienen una palabra menos por línea.
void f_a39c_dibujar_bob(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t a0, uint32_t a2) {
    uint32_t a1 = rd32(PANTALLA_DIBUJO);
    uint16_t x = d0;
    uint16_t desp = (uint16_t)(((d0 & 0xFFF0) >> 3) + d1 * 40);
    a1 += (int16_t)desp;
    uint16_t d4 = (uint16_t)(0x28 - (d2 & 0x3F) * 2);

    f_a50e_guardar_fondo(a1, a2, d2, d4);

    // Máscara = OR de los 4 planos del bob, en 0x78EF6
    const uint32_t MASCARA = 0x78EF6;
    blt.con0 = 0x09F0; blt.con1 = 0;   // D = A
    blt.amod = blt.bmod = blt.dmod = 0;
    blt.afwm = blt.alwm = 0xFFFF;
    blt.apt = a0; blt.dpt = MASCARA;
    blitter_size((uint16_t)(d2 - 1));
    for (int p = 1; p < 4; p++) {      // A sigue en el plano siguiente del bob
        blt.con0 = 0x0FFC;             // D = A | B
        blt.dpt = MASCARA; blt.bpt = MASCARA;
        blitter_size((uint16_t)(d2 - 1));
    }

    // Cookie-cut: D = (A & B) | (~A & C), A = máscara, B = bob, C = D = pantalla
    uint16_t sh = (uint16_t)((x & 0xF) << 12);
    blt.con0 = sh | 0x0FCA; blt.con1 = sh;
    blt.amod = -2; blt.bmod = -2;
    blt.cmod = (int16_t)d4; blt.dmod = (int16_t)d4;
    blt.alwm = 0;
    blt.apt = MASCARA; blt.bpt = a0; blt.cpt = a1; blt.dpt = a1;
    blitter_size(d2);
    for (int p = 1; p < 4; p++) {      // B sigue en el plano siguiente del bob
        a1 += 0x1F40;
        blt.apt = MASCARA; blt.cpt = a1; blt.dpt = a1;
        blitter_size(d2);
    }
    blt.alwm = 0xFFFF;
}

// FUN_0000733e: dibuja una lista de bobs: word n-1, y n x {x, y, bltsize, puntero}
void f_733e_dibujar_bobs(uint32_t a6) {
    int16_t d7 = (int16_t)rd16(a6); a6 += 2;
    do {
        uint16_t x = rd16(a6), y = rd16(a6 + 2), size = rd16(a6 + 4);
        uint32_t datos = rd32(a6 + 6);
        a6 += 10;
        f_a39c_dibujar_bob(x, y, size, datos, 0x78EF6);
    } while (--d7 != -1);
}

// ---------------------------------------------------------------------------
// FUN_0000a1e6: fundido de paleta en 16 frames. a0 = paleta inicial, a1 = final,
// d7 = colores-1, a2 = primer MOVE de color en la copper list (se escribe en +2)
void f_a1e6_fundido(uint32_t a0, uint32_t a1, uint16_t d7, uint32_t a2) {
    int16_t delta[32 * 3], acum[32 * 3];
    int n = d7 + 1;
    wr8(0xA2DB, 0xFF);
    for (int i = 0; i < n; i++) {                    // FUN_0000a21a
        uint16_t fin = rd16(a1 + i * 2), ini = rd16(a0 + i * 2);
        delta[i * 3 + 0] = (int16_t)(((fin >> 8) & 0xF) - ((ini >> 8) & 0xF));
        delta[i * 3 + 1] = (int16_t)(((fin >> 4) & 0xF) - ((ini >> 4) & 0xF));
        delta[i * 3 + 2] = (int16_t)((fin & 0xF) - (ini & 0xF));
        acum[i * 3 + 0] = (int16_t)((ini >> 4) & 0xF0);
        acum[i * 3 + 1] = (int16_t)(ini & 0xF0);
        acum[i * 3 + 2] = (int16_t)((ini << 4) & 0xF0);
    }
    for (int paso = 0; paso < 16; paso++) {
        for (int i = 0; i < n * 3; i++) acum[i] = (int16_t)(acum[i] + delta[i]);   // FUN_0000a28a
        for (int i = 0; i < n; i++) {
            uint16_t c = (uint16_t)(((acum[i * 3] & 0xF0) << 4) | (acum[i * 3 + 1] & 0xF0) |
                                    ((uint16_t)acum[i * 3 + 2] >> 4));
            wr16(a2 + 2 + i * 4, c);
        }
        wr16(CONTADOR_FRAMES, 0);
        while (rd16(CONTADOR_FRAMES) == 0) esperar_vblank();
    }
    wr8(0xA2DB, 0x00);
}

// ---------------------------------------------------------------------------
// FUN_00003280: pantalla de créditos + elección de control (1 = ratón, 2 = joystick)
void f_3280_creditos(void) {
    f_99ec_puntero_sprite0();
    f_9b04_descomprimir_imagen(0x5BA42);   // fondo (980 bytes -> 32000)
    f_733e_dibujar_bobs(0x21A8);           // iconos de ratón y joystick

    uint32_t pant = rd32(PANTALLA_DIBUJO);
    // "Reconocimientos" centrado, color 6
    texto_dibujar(texto_relativo(0x1476), pant, FUENTE_15PX, 0, 0x0A, TEXTO_CENTRAR | 6, 0x140);
    // 3 filas: cargo (x=0x30) y nombre (x=0xB4), color 4
    uint32_t a6 = 0x1C82;
    uint16_t y = 0x1C;
    for (int i = 0; i < 3; i++) {
        uint32_t cargo  = texto_relativo(rd32(a6)); a6 += 4;
        uint32_t nombre = rd32(a6);                 a6 += 4;
        texto_dibujar(cargo,  rd32(PANTALLA_DIBUJO), FUENTE_15PX, 0x30, y, 4, 0x140);
        texto_dibujar(nombre, rd32(PANTALLA_DIBUJO), FUENTE_15PX, 0xB4, y, 4, 0x140);
        y += 0x10;
    }
    // "Seleccionar control de indicador" centrado, color 6
    texto_dibujar(texto_relativo(0x144A), rd32(PANTALLA_DIBUJO), FUENTE_15PX, 0, 0x64,
                  TEXTO_CENTRAR | 6, 0x140);

    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));

    wr32(0x1C76, 0x1D2A);
    f_a1e6_fundido(0x1D0A, rd32(0x1C76), 15, COPPER_LIST + 0x70);   // de negro a la paleta

    for (;;) {                             // bclr.b #0 sobre las teclas 1 y 2
        uint8_t t1 = rd8(TECLAS + 0x01);
        if (t1 & 1) { wr8(TECLAS + 0x01, t1 & 0xFE); wr16(CONTROL_ELEGIDO, 0x0000); return; }
        uint8_t t2 = rd8(TECLAS + 0x02);
        if (t2 & 1) { wr8(TECLAS + 0x02, t2 & 0xFE); wr16(CONTROL_ELEGIDO, 0xFFFF); return; }
        esperar_vblank();                  // el original espera activamente a la interrupción
    }
}

// ===========================================================================
// Puntero del ratón (sprite 0) y entradas
// ===========================================================================

// FUN_00009880: puntero normal: colores 17-19 (rojos), SPR0 = 0x9A4C, resto = 0xA900 (vacío)
void f_9880_puntero_normal(void) {
    wr16(0xA892, 0x000); wr16(0xA896, 0xF00); wr16(0xA89A, 0x800); wr16(0xA89E, 0x500);
    uint32_t d0 = 0x9A4C;
    uint32_t a0 = COPPER_LIST + 0x1E;
    for (int i = 0; i < 8; i++) {
        wr16(a0, (uint16_t)d0); a0 += 4;
        wr16(a0, (uint16_t)(d0 >> 16)); a0 += 4;
        d0 = 0xA900;
    }
}

// FUN_000098c4: puntero grande (código secreto): 8 sprites desde 0x500A2, colores grises
void f_98c4_puntero_grande(void) {
    wr16(0xA892, 0x000); wr16(0xA896, 0x111); wr16(0xA89A, 0x222); wr16(0xA89E, 0x333);
    uint32_t d0 = 0x500A2;
    uint32_t a0 = COPPER_LIST + 0x1E;
    for (int i = 0; i < 8; i++) {
        wr16(a0, (uint16_t)d0); a0 += 4;
        wr16(a0, (uint16_t)(d0 >> 16)); a0 += 4;
        d0 += 0x108;
    }
}

// Calcula los bytes POS/CTL de un sprite a partir de la posición del puntero
static void pos_sprite(uint16_t alto, uint8_t* pos_v, uint8_t* pos_h, uint8_t* fin_v, uint8_t* ctl) {
    uint16_t x = (uint16_t)(rd16(0x1C54) + 0x80);
    uint16_t y = (uint16_t)(rd16(0x1C56) + 0x2C);
    uint16_t yf = (uint16_t)(y + alto);
    uint8_t c = 0;
    if (x & 1) c |= 1;
    x >>= 1;
    if (y & 0x100)  c |= 4;
    if (yf & 0x100) c |= 2;
    *pos_v = (uint8_t)y; *pos_h = (uint8_t)x; *fin_v = (uint8_t)yf; *ctl = c;
}

// FUN_0000992e: coloca el puntero (16 líneas) en (0x1C54, 0x1C56)
void f_992e_mover_puntero(void) {
    uint8_t v, h, f, c;
    pos_sprite(0x10, &v, &h, &f, &c);
    wr8(0x9A4C, v); wr8(0x9A4D, h); wr8(0x9A4E, f); wr8(0x9A4F, c);
}

// FUN_0000997c: coloca el puntero grande (4 pares adosados de 64 líneas)
void f_997c_mover_puntero_grande(void) {
    uint8_t v, h, f, c;
    pos_sprite(0x40, &v, &h, &f, &c);
    uint32_t a0 = 0x500A2;
    for (int i = 0; i < 4; i++) {
        wr8(a0, v); wr8(a0 + 1, h); wr8(a0 + 2, f); wr8(a0 + 3, c);
        a0 += 0x108;
        wr8(a0, v); wr8(a0 + 1, h); wr8(a0 + 2, f); wr8(a0 + 3, (uint8_t)(c | 0x80));   // adosado
        a0 += 0x108;
        h = (uint8_t)(h + 8);
    }
}

// FUN_0000a9a0: limita el ratón a [0, 0xA908] x [0, 0xA90A]
static void f_a9a0_limitar_raton(void) {
    int16_t x = (int16_t)rd16(0xA90E);
    if (x < 0) x = 0;
    if ((uint16_t)x >= rd16(0xA908)) x = (int16_t)rd16(0xA908);
    wr16(0xA90E, (uint16_t)x);
    int16_t y = (int16_t)rd16(0xA910);
    if (y < 0) y = 0;
    if ((uint16_t)y >= rd16(0xA90A)) y = (int16_t)rd16(0xA90A);
    wr16(0xA910, (uint16_t)y);
}

// FUN_0000a91a: lee el ratón (JOY0DAT) -> 0xA90E/0xA910, botón izquierdo -> 0xA912
void f_a91a_leer_raton(void) {
    uint16_t d0 = hw_joy0dat();
    if (rd8(0xA917) == 0) { wr16(0xA90C, d0); wr8(0xA917, 0xFF); }
    wr8(0xA912, (hw_ciaa_pra() & 0x40) ? 0x00 : 0xFF);
    uint16_t d1 = rd16(0xA90C);
    if (d0 != d1) {
        wr16(0xA90C, d0);
        if ((uint8_t)d0 != (uint8_t)d1)
            wr16(0xA90E, (uint16_t)(rd16(0xA90E) + (int8_t)((uint8_t)d0 - (uint8_t)d1)));
        if ((uint8_t)(d0 >> 8) != (uint8_t)(d1 >> 8))
            wr16(0xA910, (uint16_t)(rd16(0xA910) + (int8_t)((uint8_t)(d0 >> 8) - (uint8_t)(d1 >> 8))));
    }
    f_a9a0_limitar_raton();
}

// FUN_0000aa66: joystick por teclado (teclas configurables en 0x7C61B) -> 0xABD4
static void f_aa66_teclado_joystick(void) {
    // Igual que el original: si la primera tecla de un par está pulsada no se avanza
    // por la segunda, así que las lecturas siguientes quedan desplazadas una posición.
    uint8_t d0 = 0xFF;
    uint32_t a1 = 0x7C61B;
    if (rd8(TECLAS + rd8(a1++))) d0 &= (uint8_t)~0x04;
    else if (rd8(TECLAS + rd8(a1++))) d0 &= (uint8_t)~0x08;
    if (rd8(TECLAS + rd8(a1++))) d0 &= (uint8_t)~0x01;
    else if (rd8(TECLAS + rd8(a1++))) d0 &= (uint8_t)~0x02;
    if (rd8(TECLAS + rd8(a1++))) d0 &= (uint8_t)~0x10;
    wr8(0xABD4, d0);
}

// Convierte JOYxDAT en 4 bits de dirección (activos a 0) con la tabla de 0xA9DE
static uint8_t direccion_joy(uint16_t dat) {
    uint16_t d0 = dat & 0x303;
    uint8_t idx = (uint8_t)((d0 >> 6) | (uint8_t)d0);
    return rd8(0xA9DE + (idx & 0x0F));
}

// FUN_0000879a: salta a la zona (hotspot) más cercana en la dirección pedida.
// lados = 3 códigos de lado válidos (tabla 0x876E)
static void f_879a_saltar_zona(uint8_t l0, uint8_t l1, uint8_t l2) {
    uint32_t a0 = rd32(0x1C64);
    int16_t n = (int16_t)rd16(a0); a0 += 2;
    uint16_t px = rd16(0x1C54), py = rd16(0x1C56);
    uint16_t x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    // zona en la que está el puntero (si no hay, se quedan los límites de la última)
    for (int16_t i = n; i != -1; i--, a0 += 10) {
        x0 = rd16(a0); y0 = rd16(a0 + 2);
        x1 = (uint16_t)(x0 + rd16(a0 + 4)); y1 = (uint16_t)(y0 + rd16(a0 + 6));
        if (px >= x0 && px < x1 && py >= y0 && py < y1) break;
    }
    uint32_t mejor = 0xFFFFFFFFu;
    uint16_t nx = 0, ny = 0;
    a0 = rd32(0x1C64) + 2;
    for (int16_t i = n; i != -1; i--, a0 += 10) {
        uint16_t cx = (uint16_t)(rd16(a0) + (rd16(a0 + 4) >> 1));
        uint16_t cy = (uint16_t)(rd16(a0 + 2) + (rd16(a0 + 6) >> 1));
        uint8_t lado = 0;
        if (cx < x0)  lado |= 1;
        if (cx >= x1) lado |= 2;
        if (cy < y0)  lado |= 4;
        if (cy >= y1) lado |= 8;
        int16_t dx = (int16_t)(cx - px), dy = (int16_t)(cy - py);
        uint16_t ax = (uint16_t)((dx < 0 ? -dx : dx)) >> 1, ay = (uint16_t)((dy < 0 ? -dy : dy)) >> 1;
        uint32_t dist = (uint32_t)ax * ax + (uint32_t)ay * ay;
        if ((lado == l0 || lado == l1 || lado == l2) && dist != 0 && dist <= mejor) {
            mejor = dist; nx = cx; ny = cy;
        }
    }
    if (mejor != 0xFFFFFFFFu) { wr16(0x1C54, nx); wr16(0x1C56, ny); }
}

// FUN_0000872c: al cambiar el joystick (puerto 1), salta de zona
static void f_872c_joystick_menu(void) {
    uint8_t d0 = rd8(0xABD6);
    if (d0 == rd8(0xABD0)) return;
    wr8(0xABD0, d0);
    uint8_t dir = (uint8_t)(~d0 & 0x0F);
    if (!dir) return;
    uint32_t t = 0x876E + dir * 4;
    f_879a_saltar_zona(rd8(t), rd8(t + 1), rd8(t + 2));
}

// FUN_0000a9ee: lee los dos joysticks (0xABD5 puerto 0, 0xABD6 puerto 1; bit 4 = fuego)
void f_a9ee_leer_joystick(void) {
    f_aa66_teclado_joystick();
    wr8(0xA912, 0x00);
    uint8_t pra = hw_ciaa_pra();
    uint8_t j0 = direccion_joy(hw_joy0dat());
    if (!(pra & 0x40)) j0 &= ~0x10;
    wr8(0xABD5, j0);
    uint8_t j1 = direccion_joy(hw_joy1dat());
    if (!(pra & 0x80)) j1 &= ~0x10;
    wr8(0xABD6, j1);
    f_872c_joystick_menu();
    if (!(rd8(0xABD6) & 0x10)) wr8(0xA912, 0xFF);
}

// FUN_0000ad32: código secreto. Se escribe tras un Return y se confirma con Return
static void f_ad32_codigo_secreto(void) {
    uint8_t c = rd8(ULTIMO_ASCII);
    if (c == rd8(0x1BFF)) return;
    wr8(ULTIMO_ASCII, 0xFF);
    wr8(0x1BFF, c);
    if (c == 0xFF) return;
    uint8_t i = rd8(0x1C00);
    if (i >= 0x14) { wr8(0x1C00, 0); i = 0; }
    wr8(0x1BEB + i, c);
    wr8(0x1C00, (uint8_t)(rd8(0x1C00) + 1));
    if (c != 0x0D) return;
    wr8(0x1C00, 0);
    int n = rd8(0x1BD6);                           // longitud-1 y texto en 0x1BD7
    for (int k = 0; k <= n; k++)
        if (rd8(0x1BEB + k) != rd8(0x1BD7 + k)) return;
    wr8(0x1C7E, (uint8_t)~rd8(0x1C7E));
    if (rd8(0x1C7E) == 0) { f_992e_mover_puntero(); f_9880_puntero_normal(); }
    else                  { f_997c_mover_puntero_grande(); f_98c4_puntero_grande(); }
}

// FUN_0000ac68: interrupción de nivel 1 (la lanza la copper en la línea 0xF4)
void f_ac68_interrupcion(void) {
    musica_vblank();                             // nivel 2: temporizador B del CIA-A (0xAABE -> 0xBB72)
    wr16(0xAD28, (uint16_t)(rd16(0xAD28) + 1));
    wr16(CONTADOR_FRAMES, (uint16_t)(rd16(CONTADOR_FRAMES) + 1));
    f_ad32_codigo_secreto();
    if (rd16(CONTROL_ELEGIDO)) {
        f_a9ee_leer_joystick();
    } else {
        f_a91a_leer_raton();
        wr16(0x1C54, rd16(0xA90E));
        wr16(0x1C56, rd16(0xA910));
    }
    if (rd8(0x1C7E) == 0) f_992e_mover_puntero();
    else                  f_997c_mover_puntero_grande();
    // F10 (tecla raw 0x59): alterna PAL/NTSC en BEAMCON0 de la copper list
    uint8_t f10 = rd8(TECLAS + 0x59);
    if (f10 & 1) {
        wr8(TECLAS + 0x59, f10 & 0xFE);
        wr16(0xAD24, (uint16_t)~rd16(0xAD24));
        wr16(0xA7FA, rd16(0xAD24) ? 0x0000 : 0x0020);
    }
}

// FUN_000086fe: pone el puntero en el centro de la primera zona
void f_86fe_puntero_a_primera_zona(void) {
    uint32_t a0 = rd32(0x1C64) + 2;
    wr16(0x1C54, (uint16_t)(rd16(a0) + (rd16(a0 + 4) >> 1)));
    wr16(0x1C56, (uint16_t)(rd16(a0 + 2) + (rd16(a0 + 6) >> 1)));
}

// FUN_00009a2e: recoloca el puntero y vuelve a poner SPR0PT = 0x9A4C
void f_9a2e_activar_puntero(void) {
    f_992e_mover_puntero();
    wr16(COPPER_LIST + 0x1E, 0x9A4C);
    wr16(COPPER_LIST + 0x22, 0x0000);
}

// FUN_00009a0c: tras un fundido, si se usa ratón, sincroniza el puntero
void f_9a0c_preparar_puntero(void) {
    if (rd16(CONTROL_ELEGIDO) != 0 || rd8(0x1C7E) != 0) return;
    f_a91a_leer_raton();
    wr16(0x1C54, rd16(0xA90E));
    wr16(0x1C56, rd16(0xA910));
    f_9a2e_activar_puntero();
}

// ===========================================================================
// Animaciones de bobs (lista en [0x1C68], entradas de 0x16 bytes)
// ===========================================================================

// FUN_00007320: reinicia una lista de animaciones
void f_7320_reiniciar_animaciones(uint32_t a0) {
    int16_t n = (int16_t)rd16(a0); a0 += 2;
    do {
        wr16(a0 + 0x10, 0);
        wr8(a0 + 0x15, 0);
        wr8(a0 + 0x13, 0x14);
        a0 += 0x16;
    } while (--n != -1);
}

// FUN_0000a586: restaura el fondo guardado bajo un bob
void f_a586_restaurar_fondo(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t a0) {
    uint32_t a1 = rd32(PANTALLA_DIBUJO);
    a1 += (int16_t)(uint16_t)(((d0 & 0xFFF0) >> 3) + d1 * 40);
    uint16_t d4 = (uint16_t)(0x28 - (d2 & 0x3F) * 2);
    blt.con0 = 0x09F0; blt.con1 = 0;   // D = A
    blt.amod = 0; blt.dmod = (int16_t)d4;
    blt.alwm = 0xFFFF;
    blt.apt = a0; blt.dpt = a1;
    blitter_size(d2);
    for (int p = 1; p < 4; p++) {      // A sigue en el plano siguiente guardado
        a1 += 0x1F40;
        blt.dpt = a1;
        blitter_size(d2);
    }
    blt.alwm = 0xFFFF;
}

// Lista de dibujo que prepara 0x336A en 0x78BF6: x, y, bltsize, frame, fondo, había_fondo
#define LISTA_ANIM 0x78BF6u

// FUN_0000340a: dibuja la lista en la pantalla de dibujo, cambia de pantalla y la repite
static void f_340a_dibujar_animaciones(void) {
    for (int pasada = 0; pasada < 2; pasada++) {
        if (pasada == 1) f_325e_cambiar_pantalla();
        for (uint32_t a3 = LISTA_ANIM; rd16(a3) != 0xFFFF; a3 += 16) {
            uint16_t x = rd16(a3), y = rd16(a3 + 2), size = rd16(a3 + 4);
            uint32_t frame = rd32(a3 + 6), fondo = rd32(a3 + 10);
            if (rd16(a3 + 14)) f_a586_restaurar_fondo(x, y, size, fondo);
            f_a39c_dibujar_bob(x, y, size, frame, fondo);
        }
    }
}

// FUN_0000336a: avanza las animaciones de [0x1C68] y dibuja las que cambian de frame
void f_336a_animaciones(void) {
    uint32_t a3 = LISTA_ANIM;
    wr32(a3, 0xFFFFFFFFu);
    uint32_t a0 = rd32(0x1C68);
    int16_t n = (int16_t)rd16(a0); a0 += 2;
    if (n == -1) return;
    do {
        uint16_t x = rd16(a0), y = rd16(a0 + 2), ancho = rd16(a0 + 4), alto = rd16(a0 + 6);
        if (rd32(a0 + 8) != 0) {
            int8_t cont = (int8_t)(rd8(a0 + 0x13) + 1);
            wr8(a0 + 0x13, (uint8_t)cont);
            if (cont > (int8_t)rd8(a0 + 0x12)) {
                wr8(a0 + 0x13, 0);
                uint32_t frames = rd32(a0 + 8), fondo = rd32(a0 + 0xC);
                int8_t f = (int8_t)(rd8(a0 + 0x15) + 1);
                if (f > (int8_t)rd8(a0 + 0x14)) f = 0;
                wr8(a0 + 0x15, (uint8_t)f);
                uint16_t tam = (uint16_t)(((uint8_t)ancho >> 1) * alto);   // bytes por frame
                frames += (int16_t)(uint16_t)(tam * (uint16_t)(uint8_t)f);
                uint16_t size = (uint16_t)((alto << 6) + (ancho >> 4) + 1);
                wr16(a3, x); wr16(a3 + 2, y); wr16(a3 + 4, size);
                wr32(a3 + 6, frames); wr32(a3 + 10, fondo);
                wr16(a3 + 14, rd16(a0 + 0x10));
                a3 += 16;
                wr16(a0 + 0x10, 1);
            }
        }
        a0 += 0x16;
    } while (--n != -1);
    wr32(a3, 0xFFFFFFFFu);
    f_340a_dibujar_animaciones();
}

// ===========================================================================
// Menú principal
// ===========================================================================

// FUN_000072e4: fundido de la paleta actual [0x1C76] a negro
void f_72e4_fundido_salida(void) {
    f_99ec_puntero_sprite0();
    f_a1e6_fundido(rd32(0x1C76), 0x1D0A, 15, COPPER_LIST + 0x70);
}

// FUN_00007302: fundido de negro a la paleta [0x1C76]
void f_7302_fundido_entrada(void) {
    f_a1e6_fundido(0x1D0A, rd32(0x1C76), 15, COPPER_LIST + 0x70);
    f_9a0c_preparar_puntero();
}

// FUN_000034d2: monta el menú principal
void f_34d2_menu_principal(void) {
    f_72e4_fundido_salida();
    f_7320_reiniciar_animaciones(0x21E8);
    f_9b04_descomprimir_imagen(0x5BA42);
    f_733e_dibujar_bobs(0x2200);
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr32(0x1C76, 0x1D8A);
    f_7302_fundido_entrada();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x21BE);   // zonas del menú
    wr32(0x1C68, 0x21E8);   // animación (flechas del disco)
}

// Acciones del menú: el original salta a 0x34D2 + desplazamiento (tabla de zonas)
static void f_4f48_repeticion(void);
static void menu_accion(uint32_t destino, int16_t d7) {
    switch (destino) {
    case 0x34D2: f_34d2_menu_principal(); break;
    // menú principal
    case 0x353E: f_353e_jugar_partido(); break;
    // pantalla de opciones del partido
    case 0x4328: f_4328_reiniciar_y_menu(); break;
    case 0x354C: f_354c_caja_jugar(); break;
    case 0x4D58: f_4d58_cambiar_nivel(); break;
    case 0x4ED8: f_4ed8_opcion_izquierda(); break;
    case 0x4F48: f_4f48_repeticion(); break;
    case 0x4F8C: f_4f8c_opcion_arriba(); break;
    case 0x4FD2: f_4fd2_opcion_abajo(); break;
    // caja de "jugar"
    case 0x3590: f_3590_cerrar_caja(); break;
    case 0x35B6: f_35b6_jugar(0); break;
    case 0x35CC: f_35b6_jugar(1); break;
    // menú principal: modo liga (0x3522 = opción central, 0x3530 = entrenador)
    case 0x3522: wr8(MODO_OPCIONES, 0); f_38aa_seleccion_equipos(); break;
    case 0x3530: wr8(MODO_OPCIONES, 1); f_38aa_seleccion_equipos(); break;
    case 0x3974: f_3974_quitar_equipo(); break;
    case 0x39A6: f_39a6_elegir_hueco(d7); break;
    case 0x3BDC: f_3bdc_empezar_liga(); break;
    case 0x39FA: f_39fa_elegir_equipo(d7); break;
    case 0x3AD8: f_3ad8_volver_al_mapa(); break;
    case 0x3B0C: f_3b0c_aceptar_equipo(); break;
    case 0x3B6C: f_3b6c_cambiar_nombre(); break;
    case 0x3DA6: f_3da6_pantalla_liga(); break;
    case 0x4B90: f_4b90_pantalla_opciones(); break;
    // pantalla de la liga
    case 0x428C: f_428c_salir(); break;
    case 0x42D8: case 0x454C: case 0x54B0: f_42d8_cerrar_caja_liga(); break;
    case 0x43E4: f_43e4_duracion(); break;
    case 0x4470: f_4470_elegir_duracion(0); break;
    case 0x4486: f_4470_elegir_duracion(1); break;
    case 0x449C: f_4470_elegir_duracion(2); break;
    case 0x44B2: f_4470_elegir_duracion(3); break;
    case 0x44C8: f_4470_elegir_duracion(4); break;
    case 0x501A: f_501a_seleccionar_partido(); break;
    case 0x5500: f_5500_jugar_partido_liga(d7); break;
    // menú previo al partido
    case 0x561E: f_561e_menu_previo(); break;
    case 0x56C2: f_56c2_alineacion(); break;
    case 0x58E6: f_58e6_entrenamiento(); break;
    case 0x5F78: f_5f78_medico(); break;
    case 0x5AA4: f_5aa4_noche_libre(); break;
    case 0x5DDC: f_5ddc_tacticas(); break;
    case 0x674C: f_674c_jugar(); break;
    case 0x574E: f_574e_asignar_puesto(); break;
    case 0x57BC: f_57bc_jugador_siguiente(); break;
    case 0x57EE: f_57ee_elegir_jugador(d7); break;
    case 0x5818: f_5818_puesto_siguiente(); break;
    case 0x5836: f_5836_elegir_puesto(d7); break;
    case 0x5890: f_5890_pagina_info(); break;
    case 0x58D4: f_58d4_volver_alineacion(); break;
    case 0x598A: f_598a_tipo_entrenamiento(2); break;
    case 0x59C2: f_598a_tipo_entrenamiento(3); break;
    case 0x59FA: f_598a_tipo_entrenamiento(4); break;
    case 0x5A42: f_5a42_entrenar(); break;
    case 0x609A: f_609a_modo_medico(); break;
    case 0x60C8: f_60c8_curar(); break;
    case 0x5C6E: f_5c6e_cerrar_caja_previo(); break;
    case 0x5CBE: f_5cbe_elegir_noche(1); break;
    case 0x5CF6: f_5cbe_elegir_noche(2); break;
    case 0x5D2E: f_5cbe_elegir_noche(3); break;
    case 0x5E96: f_5e96_elegir_tactica(0); break;
    case 0x5EC4: f_5e96_elegir_tactica(1); break;
    case 0x5EFA: f_5e96_elegir_tactica(2); break;
    case 0x5F30: f_5f30_juego_duro(); break;
    case 0x4A86: liga_disco_grabar(); break;        // diseño propio (liga_disco.c), no el original
    case 0x3F70: f_3f70_siguiente_ronda(); break;
    case 0x8CE4: wr8(0x8ED1, 0xFF); break;              // salir del pase de clasificados
    case 0x459C: f_459c_estadisticas(); break;
    case 0x4A36: f_42d8_cerrar_caja_liga(); break;
    case 0x464C: f_464c_grupo_siguiente(); break;
    case 0x4668: f_4668_grupo_anterior(); break;
    case 0x47B6: f_47b6_pagina_equipos(); break;
    case 0x45CA: f_45ca_pagina_grupos(); break;
    case 0x48A6: f_48a6_equipo_anterior(); break;
    case 0x4864: f_4864_equipo_siguiente(); break;
    case 0x48E6: f_48e6_marcar_equipo(); break;
    case 0x4AEC: f_4aec_cerrar_disco(); break;
    case 0x7646: case 0x77D8: case 0x78EC: case 0x79F2:
        printf("Opción de disco en 0x%X: se deja para el final\n", destino);
        fflush(stdout);
        break;
    case 0x37F8: liga_disco_cargar(); break;         // ídem desde el menú principal
    default:
        if (destino >= LIGA_DISCO_CERRAR && destino < LIGA_DISCO_RANURA + 0x10) { liga_disco_accion(destino); break; }
        printf("Opción en 0x%X: aún no portada", destino);
        printf("\n");
        fflush(stdout);
        break;
    }
}

// FUN_0000348c: si el puntero está dentro de una zona de [0x1C64], ejecuta su acción
void f_348c_comprobar_zonas(void) {
    uint32_t a0 = rd32(0x1C64);
    int16_t n = (int16_t)rd16(a0); a0 += 2;
    uint16_t px = rd16(0x1C54), py = rd16(0x1C56);
    do {
        uint16_t x0 = rd16(a0), y0 = rd16(a0 + 2);
        uint16_t x1 = (uint16_t)(x0 + rd16(a0 + 4)), y1 = (uint16_t)(y0 + rd16(a0 + 6));
        if (px > x0 && px <= x1 && py > y0 && py <= y1) {
            menu_accion(0x34D2u + (uint32_t)(int16_t)rd16(a0 + 8), n);
            return;
        }
        a0 += 10;
    } while (--n != -1);
}

// Bucle principal de menús (0x31F2-0x325C), una vuelta
void f_31f2_bucle_menu(void) {
    if (rd8(0x1C74)) {
        wr8(0x1C74, 0);
        if (rd16(CONTROL_ELEGIDO)) { f_86fe_puntero_a_primera_zona(); f_9a2e_activar_puntero(); }
    }
    uint8_t f1 = rd8(0xAC28);                      // F1: alterna ratón / joystick
    if (f1 & 1) {
        wr8(0xAC28, f1 & 0xFE);
        wr16(CONTROL_ELEGIDO, (uint16_t)~rd16(CONTROL_ELEGIDO));
        if (rd16(CONTROL_ELEGIDO)) f_86fe_puntero_a_primera_zona();
        else { wr16(0x1C54, rd16(0xA90E)); wr16(0x1C56, rd16(0xA910)); }
    }
    uint8_t boton = rd8(0xA912);
    if (boton && boton != rd8(0xA914)) f_348c_comprobar_zonas();
    wr8(0xA914, rd8(0xA912));
    f_336a_animaciones();
    f_325e_cambiar_pantalla();
}

static void f_6c5e_apuntar_resultado(uint16_t d1, uint16_t d2);

// FUN_000073b0: byte BCD a binario
static uint16_t f_73b0_bcd(uint8_t v) { return (uint16_t)((v >> 4) * 10 + (v & 0xF)); }

// FUN_000066ee: vuelta de un partido de liga jugado: apunta el resultado (los goles
// vuelven del motor en BCD en 0x7C738/9) y enseña la pantalla de la liga
static void f_66ee_vuelta_partido_liga(void) {
    f_97a6_clic();
    f_9a9c_borrar_pantalla(rd32(PANTALLA_DIBUJO));
    uint16_t d1 = f_73b0_bcd(rd8(0x7C738)), d2 = f_73b0_bcd(rd8(0x7C739));
    uint32_t res = 0x7C7A2u + (uint32_t)(uint16_t)(rd16(0x7C7EC) << 2);
    wr16(res, d1); wr16(res + 2, d2);
    f_6c5e_apuntar_resultado(d1, d2);
    wr16(0xA90E, 0x12C);                         // puntero del ratón
    wr16(0xA910, 0xB4);
    wr32(0x1C76, 0x1D0A);
    f_3da6_pantalla_liga();
}

// Arranque tras la carga del disco (0x31C4): el volcado ya contiene todo lo anterior
// Arranque (0x30FC): el original busca memoria lenta en la lista del sistema y, si no la hay,
// quita la opción de repetición (0x71FC). El volcado se hizo sin ella; el port sí la tiene
// (partido.c), así que se vuelve a poner la zona, el icono y su animación.
static void f_activar_repeticion(void) {
    wr16(0x289A, 5); wr16(0x28F0, 5);            // zonas y bobs de la pantalla de opciones (liga)
    wr16(0x292E, 6); wr16(0x2976, 6);            // ídem en el partido amistoso
    uint32_t a0 = 0x28DA;                        // animación del icono (lista 0x28D8, una entrada)
    wr16(0x28D8, 0);
    wr16(a0, 0x80); wr16(a0 + 2, 0x44); wr16(a0 + 4, 0x40); wr16(a0 + 6, 0x40);
    wr32(a0 + 8, 0x3E10E);                       // f_4f5a lo cambia según 0x7C805
    wr32(a0 + 0xC, 0x798F6);                     // fondo guardado (el mismo búfer que el menú principal)
    wr16(a0 + 0x10, 0);
    wr8(a0 + 0x12, 6); wr8(a0 + 0x13, 0); wr8(a0 + 0x14, 0); wr8(a0 + 0x15, 0);
}

void f_31c4_arranque(void) {
    static int primera = 1;
    if (primera) { primera = 0; f_activar_repeticion(); }
    setjmp(reinicio_menu);                       // aquí se vuelve después de cada partido
    reinicio_listo = 1;
    uint8_t modo = rd8(0x7C61A);
    if (modo == 0) {
        f_3280_creditos();
        f_9880_puntero_normal();
        f_34d2_menu_principal();
    } else if (modo == 0x80) {                   // después de un partido amistoso
        f_4328_reiniciar_y_menu();
    } else {                                     // después de un partido de liga
        f_66ee_vuelta_partido_liga();
    }
    for (;;) f_31f2_bucle_menu();
}

// ===========================================================================
// Cuadro de diálogo (FUN_00009b34) hecho con baldosas de 16x8
// ===========================================================================

// FUN_000097a6: gancho vacío (en esta versión solo es un rts; quizá el sonido de "clic")
void f_97a6_clic(void) {}

// FUN_00009d00: copia una baldosa de 16x8 (4 planos seguidos, 64 bytes) a la pantalla
static void f_9d00_baldosa(uint32_t a0, uint32_t a1) {
    blt.con0 = 0x09F0; blt.con1 = 0;   // D = A
    blt.dmod = 0x26; blt.amod = 0;
    blt.apt = a0; blt.dpt = a1;
    blitter_size(0x0201);
    for (int p = 1; p < 4; p++) {      // A sigue en el plano siguiente de la baldosa
        a1 += 0x1F40;
        blt.dpt = a1;
        blitter_size(0x0201);
    }
}

// FUN_00009ce8: qué baldosa del patrón 2x4 toca según la columna (en palabras) y la fila
static uint16_t f_9ce8_patron(uint16_t x, uint16_t y) {
    return (uint16_t)(((x & 1) ? 0x40 : 0) + ((y & 0x1F) << 4));
}

// FUN_00009b34: dibuja una caja. x y ancho en palabras (16 px), y y alto en píxeles
// (se redondean a múltiplos de 8). d6 bit0 = no guardar el fondo, bit1 = sin botón de cerrar
void f_9b34_caja(uint16_t d0_x, uint16_t d1_y, uint16_t d2_ancho, uint16_t d3_alto,
                 uint8_t d4, uint8_t d5, uint8_t d6) {
    d1_y = (uint16_t)((d1_y + 4) & 0xFFF8);
    d3_alto &= 0xFFF8;
    wr16(0x9B28, d0_x); wr16(0x9B2A, d1_y); wr16(0x9B2C, d2_ancho); wr16(0x9B2E, d3_alto);
    wr8(0x9B30, d4); wr8(0x9B31, d5); wr8(0x9B32, d6);

    uint16_t size = (uint16_t)((d3_alto << 6) + d2_ancho);
    uint16_t mod  = (uint16_t)(0x28 - d2_ancho * 2);
    uint32_t a1 = rd32(PANTALLA_DIBUJO) + (int16_t)(uint16_t)(d1_y * 40) + (int16_t)(uint16_t)(d0_x * 2);
    if (!(d6 & 1)) f_a50e_guardar_fondo(a1, 0x72E36, size, mod);

    uint32_t inicio = a1;
    uint16_t t = f_9ce8_patron(d0_x, d1_y);
    const uint32_t BORDE = 0xC9B4, RELLENO = 0xC7B4;

    // fila de arriba
    uint32_t fila = a1;
    uint16_t t_fila = t;
    for (int i = 0; i < d2_ancho; i++) { f_9d00_baldosa(BORDE + t, a1); a1 += 2; t ^= 0x40; }
    a1 = fila; t = (uint16_t)((t_fila + 0x80) & 0x1FF); a1 += 0x140;
    // filas del medio: borde, relleno, borde
    for (int f = 0; f < (d3_alto >> 3) - 2; f++) {
        t_fila = t; fila = a1;
        f_9d00_baldosa(BORDE + t, a1); t ^= 0x40; a1 += 2;
        for (int i = 0; i < d2_ancho - 2; i++) { f_9d00_baldosa(RELLENO + t, a1); a1 += 2; t ^= 0x40; }
        f_9d00_baldosa(BORDE + t, a1);
        a1 = fila; t = (uint16_t)((t_fila + 0x80) & 0x1FF); a1 += 0x140;
    }
    // fila de abajo
    for (int i = 0; i < d2_ancho; i++) { f_9d00_baldosa(BORDE + t, a1); a1 += 2; t ^= 0x40; }

    if (!(d6 & 2)) f_9d00_baldosa(0x52EC2, inicio);   // botón de cerrar (esquina sup. izq.)
}

// FUN_00009d78: quita la caja restaurando el fondo guardado
void f_9d78_quitar_caja(void) {
    uint16_t x = (uint16_t)(rd16(0x9B28) << 4);
    uint16_t size = (uint16_t)((rd16(0x9B2E) << 6) + rd16(0x9B2C));
    f_a586_restaurar_fondo(x, rd16(0x9B2A), size, 0x72E36);
}

// ===========================================================================
// Pantalla de opciones (FUN_00004b90), compartida por los modos 0, 1 y 2 (0x7C7FE).
// El modo 2 es "jugar un partido" (jugador azul, arriba a la izquierda del menú).
// Los modos 0 y 1 llegan desde 0x38AA (entrenador y opción central), aún no portado.
// ===========================================================================


static uint32_t icono_nivel(void) {          // 0x3C63E + nivel * 0x90
    return 0x3C63Eu + (int16_t)(uint16_t)(rd8(0x7C802) * 0x90);
}

// FUN_00004f5a: animación de la primera entrada de 0x28D8 según 0x7C805
static void f_4f5a_animacion_opcion(void) {
    uint32_t a0 = 0x28DA;
    if (rd32(a0 + 8) == 0) return;
    if (rd8(0x7C805)) { wr8(a0 + 0x14, 3); wr32(a0 + 8, 0x3E90E); }
    else              { wr8(a0 + 0x14, 0); wr32(a0 + 8, 0x3E10E); }
}

// FUN_00004f48: activa/desactiva la repetición de la jugada (necesita memoria lenta)
static void f_4f48_repeticion(void) {
    f_97a6_clic();
    wr8(0x7C805, rd8(0x7C805) ^ 0xFF);
    f_4f5a_animacion_opcion();
}

// FUN_00004c4e: dibuja el estado de las opciones (modos 0 y 2)
static void f_4c4e_dibujar_opciones(void) {
    f_a39c_dibujar_bob(0xEA, 0x77, 0x0243, icono_nivel(), 0x78EF6);
    f_a39c_dibujar_bob(0x80, 0x00, 0x1005, rd8(0x7C804) ? 0x4190E : 0x4210E, 0x78EF6);
    f_a39c_dibujar_bob(0x80, 0x88, 0x1005, rd8(0x7C806) ? 0x4310E : 0x4290E, 0x78EF6);
    f_a39c_dibujar_bob(0x20, 0x4B, 0x1005, rd8(0x7C803) ? 0x4110E : 0x4090E, 0x78EF6);
    f_4f5a_animacion_opcion();
}

// FUN_00004d00: dibuja el estado de las opciones (modo 1)
static void f_4d00_dibujar_opciones_modo1(void) {
    f_a39c_dibujar_bob(0xEA, 0x77, 0x0243, icono_nivel(), 0x78EF6);
    f_a39c_dibujar_bob(0x20, 0x4B, 0x1005, rd8(0x7C803) ? 0x4110E : 0x4090E, 0x78EF6);
}

void f_4b90_pantalla_opciones(void) {
    f_72e4_fundido_salida();
    uint8_t modo = rd8(MODO_OPCIONES);
    if (modo == 1)      { wr32(0x1C64, 0x29BE); wr32(0x1C68, 0x2150); wr32(0x1C6C, 0x29DE); }
    else if (modo == 2) { wr32(0x1C64, 0x292E); wr32(0x1C68, 0x28D8); wr32(0x1C6C, 0x2976); }
    else                { wr32(0x1C64, 0x289A); wr32(0x1C68, 0x28D8); wr32(0x1C6C, 0x28F0); }
    wr8(0x1C74, 0xFF);
    f_7320_reiniciar_animaciones(rd32(0x1C68));
    f_9b04_descomprimir_imagen(0x5BA42);
    f_733e_dibujar_bobs(rd32(0x1C6C));
    if (rd8(MODO_OPCIONES) == 1) f_4d00_dibujar_opciones_modo1();
    else                         f_4c4e_dibujar_opciones();
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    f_336a_animaciones();
    wr8(0x1C62, 0);
    wr32(0x1C76, 0x1D6A);
    f_7302_fundido_entrada();
}

// FUN_0000353e: "jugar un partido" (jugador azul, arriba a la izquierda del menú principal)
void f_353e_jugar_partido(void) {
    wr8(MODO_OPCIONES, 2);
    f_4b90_pantalla_opciones();
}

// Redibuja un bob en la pantalla de dibujo, cambia de pantalla y copia la visible a la otra
static void redibujar_y_copiar(uint16_t x, uint16_t y, uint16_t size, uint32_t datos) {
    f_a39c_dibujar_bob(x, y, size, datos, 0x78EF6);
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
}

// FUN_0000747e: generador pseudoaleatorio; la semilla vive dentro del código (0x7494)
uint32_t f_747e_aleatorio(void) {
    uint32_t d0 = rd32(0x7494);
    int acarreo = (d0 >> 31) & 1;
    d0 <<= 1;
    if (!acarreo) d0 ^= 0x1D279B25u;
    wr32(0x7494, d0);
    return d0;
}

// Número aleatorio (n & mascara) que sea menor que limite
static uint8_t aleatorio_menor(uint16_t mascara, uint16_t limite) {
    uint16_t v;
    do v = (uint16_t)(f_747e_aleatorio() & mascara); while (v >= limite);
    return (uint8_t)v;
}

// FUN_00003cfc: genera los 10 jugadores de un equipo (registros de 0x14 bytes en A0)
// según la tabla de nivel de 5 bytes en A1. Devuelve A0 avanzado, como el original.
uint32_t f_3cfc_generar_jugadores(uint32_t a0, uint32_t a1) {
    uint32_t a6 = 0x3D9C;                               // puestos 1..6 y 4 suplentes
    for (int j = 0; j < 10; j++) {
        wr8(a0 + 5, rd8(a6++));
        wr8(a0 + 0, (uint8_t)(0x50 - rd8(a1 + 0) + aleatorio_menor(0x1F, 0x15)));
        wr8(a0 + 1, (uint8_t)(0x41 - rd8(a1 + 1) + aleatorio_menor(0x3F, 0x24)));
        wr8(a0 + 2, (uint8_t)(0x46 - rd8(a1 + 2) + aleatorio_menor(0x1F, 0x1F)));
        wr8(a0 + 3, (uint8_t)(0x37 - rd8(a1 + 3) + aleatorio_menor(0x3F, 0x2E)));
        wr8(a0 + 4, (uint8_t)(0x41 - rd8(a1 + 4) + aleatorio_menor(0x3F, 0x24)));
        a0 += 0x14;
    }
    return a0;
}

// FUN_00004d58: icono de la derecha: nivel 0..4 (0x7C802)
void f_4d58_cambiar_nivel(void) {
    if (rd8(MODO_OPCIONES) == 0 && rd8(0x7C7FF) != 0) return;
    f_97a6_clic();
    uint8_t n = (uint8_t)(rd8(0x7C802) + 1);
    if (n > 4) n = 0;
    wr8(0x7C802, n);
    uint32_t icono = icono_nivel();
    f_a39c_dibujar_bob(0xEA, 0x77, 0x0243, icono, 0x78EF6);   // en las dos pantallas
    f_325e_cambiar_pantalla();
    f_a39c_dibujar_bob(0xEA, 0x77, 0x0243, icono, 0x78EF6);
    if (rd8(MODO_OPCIONES) != 0) return;
    // modo 0: aplica el nivel a cada equipo elegido (0x7C73E, número en 0x7C73C)
    uint32_t a2 = 0x7C73E, a1 = 0x2FBA + rd8(0x7C802) * 5u;
    int16_t n_eq = (int16_t)(rd16(0x7C73C) - 1);
    do {
        uint16_t eq = (uint16_t)((rd16(a2) - 1) << 5); a2 += 2;
        uint32_t a0 = 0x7CDB0u + (int16_t)rd16(0x7C810u + 4 + (int16_t)eq);
        f_3cfc_generar_jugadores(a0, a1);
    } while (--n_eq != -1);
}

// FUN_00004ed8: icono de la izquierda (0x7C803); también fija 0xC7A0/0xC7A2
void f_4ed8_opcion_izquierda(void) {
    f_97a6_clic();
    wr8(0x7C803, (uint8_t)~rd8(0x7C803));
    uint16_t v = rd8(0x7C803) ? 0x00 : 0x40;
    wr16(0xC7A0, v); wr16(0xC7A2, v);
    redibujar_y_copiar(0x20, 0x4B, 0x1005, rd8(0x7C803) ? 0x4110E : 0x4090E);
}

// FUN_00004f8c: icono de arriba (0x7C804)
void f_4f8c_opcion_arriba(void) {
    f_97a6_clic();
    wr8(0x7C804, (uint8_t)~rd8(0x7C804));
    redibujar_y_copiar(0x80, 0x00, 0x1005, rd8(0x7C804) ? 0x4190E : 0x4210E);
}

// FUN_00004fd2: icono de abajo (0x7C806)
void f_4fd2_opcion_abajo(void) {
    f_97a6_clic();
    wr8(0x7C806, (uint8_t)~rd8(0x7C806));
    redibujar_y_copiar(0x80, 0x88, 0x1005, rd8(0x7C806) ? 0x4310E : 0x4290E);
}

// FUN_00004328: botón de abajo a la izquierda: borra los datos de la temporada y vuelve al menú
void f_4328_reiniciar_y_menu(void) {
    wr16(0x7C73C, 0);
    wr8(0x7C7FF, 0);
    wr16(0x7C7FA, 0);
    wr8(MODO_OPCIONES, 0);
    wr32(0x7C79E, 0);
    wr8(0x7C801, 0);
    wr8(0x7C802, 0);
    for (uint32_t a0 = 0x7C810, i = 0; i < 0x1E; i++, a0 += 0x20) {   // 30 equipos
        wr16(a0 + 0xC, 0);
        wr8(a0 + 0xE, 0); wr8(a0 + 0xF, 0);
        for (int k = 0x15; k <= 0x1E; k++) wr8(a0 + k, 0);
    }
    for (uint32_t a0 = 0x7CDB0, i = 0; i < 0x12C; i++, a0 += 0x14)    // 300 jugadores
        wr8(a0 + 6, 0);
    for (int i = 0; i < 4; i++) wr16(0x7C73E + i * 2, 0);
    wr16(0x23A8, 9);
    for (int i = 0; i < 0x18; i++) wr8(0x7C75E + i, 0);
    f_34d2_menu_principal();
}

// FUN_0000354c: botón de abajo a la derecha: caja para empezar a jugar
void f_354c_caja_jugar(void) {
    f_97a6_clic();
    f_9b34_caja(5, 0x48, 0x0A, 0x46, 0x0A, 9, 0);
    f_733e_dibujar_bobs(0x2272);           // los dos botones
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2252);
    wr32(0x1C68, 0x2150);
}

// FUN_00003590: botón de cerrar de la caja (vuelve a las zonas 0x292E de la pantalla del partido)
void f_3590_cerrar_caja(void) {
    f_97a6_clic();
    f_9d78_quitar_caja();
    f_325e_cambiar_pantalla();
    f_9d78_quitar_caja();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x292E);
    wr32(0x1C68, 0x28D8);
}

// FUN_000036f4: pide los nombres de los dos jugadores (0x7C600 y 0x7C60C)
static void f_36f4_nombres(void) {
    static const uint32_t destino[2] = { 0x7C600, 0x7C60C };
    for (int k = 0; k < 2; k++) {
        f_97a6_clic();
        f_9d78_quitar_caja();
        f_9b34_caja(5, 0x48, 0x0A, 0x46, 0x0A, 9, 2);
        f_94d6_texto8(texto_relativo(0x1452 + k * 2u), 0x0C, 0x52, 7);
        f_325e_cambiar_pantalla();
        f_9ace_copiar_pantalla(rd32(0x1C48), rd32(0x1C4C));
        for (int i = 0; i < 12; i++) wr8(destino[k] + i, 0);
        uint32_t defecto = k == 0 ? 0x1B83 : (rd8(0x7C737) ? 0x1B8C : 0x1B95);
        uint16_t n = f_9daa_editar_texto(0x0E, 0x60, 0x17, 0x0A, defecto);
        for (int i = 0; i <= n; i++) wr8(destino[k] + i, rd8(0x9F10 + i));
        if (k == 0) f_97a6_clic();
    }
}

// FUN_000035ee: partido amistoso: dos equipos al azar, sus jugadores y equipaciones
static void f_35ee_equipos_al_azar(void) {
    uint16_t a, b;
    do {
        do a = (uint16_t)((f_747e_aleatorio() & 0x1F) + 1); while (a >= 0x1F);
        do b = (uint16_t)((f_747e_aleatorio() & 0x1F) + 1); while (b >= 0x1F);
    } while (a == b);
    wr16(0x7C73E, a); wr16(0x7C740, b);
    wr32(0x7C7EE, 0x7C810u + (uint32_t)(uint16_t)((a - 1) << 5));
    wr32(0x7C7F2, 0x7C810u + (uint32_t)(uint16_t)((b - 1) << 5));
    uint32_t niveles = 0x2FBAu + rd8(0x7C802) * 5u;
    for (int k = 0; k < 2; k++) {
        uint16_t eq = rd16(0x7C73E + k * 2u);
        uint32_t jug = 0x7CDB0u + (int16_t)rd16(0x7C810u + (uint32_t)(uint16_t)((eq - 1) << 5) + 4);
        f_3cfc_generar_jugadores(jug, niveles);
    }
    static const uint16_t equip[4] = { 0x000, 0xC00, 0xCCC, 0x0A0 };
    for (int i = 0; i < 4; i++) { wr16(0x7C726 + i * 2u, equip[i]); wr16(0x7C72E + i * 2u, equip[i]); }
    for (int i = 0; i < 0x80; i++) { wr8(0x7C626 + i, rd8(0x517E2 + i)); wr8(0x7C6A6 + i, rd8(0x51862 + i)); }
    wr16(0x7C618, 5);
    wr8(0x7C61A, 0x80);
}

// Tras el partido el original recarga el menú del disco y empieza de nuevo en 0x31C4
static void jugar_y_volver(void) {
    partido_jugar();
    if (reinicio_listo) longjmp(reinicio_menu, 1);
}

// FUN_000035b6 / FUN_000035cc: los dos botones de la caja (0x7C737: el segundo jugador
// es humano o el ordenador); FUN_000035e2: nombres, equipos y trap #1 (partido)
void f_35b6_jugar(int segundo_boton) {
    wr8(0x7C736, 0xFF);
    wr8(0x7C737, segundo_boton ? 0xFF : 0x00);
    f_36f4_nombres();
    f_35ee_equipos_al_azar();
    jugar_y_volver();
}

// ===========================================================================
// Textos con las fuentes de mapa de bits (8 y 16 líneas). x en bytes, y en líneas.
// Cada carácter: pares (máscara, dibujo) por línea. d2 = color (bit n -> plano n).
// ===========================================================================

// FUN_00009312: dirección en pantalla de (x en bytes, y)
static uint32_t f_9312_direccion(uint32_t a1, uint16_t d0_x, uint16_t d1_y) {
    return a1 + (int16_t)(uint16_t)(d1_y * 40) + (int16_t)d0_x;
}

static void letra(uint32_t a3, uint32_t a4, int lineas, uint8_t color) {
    for (int l = 0; l < lineas; l++) {
        uint8_t mascara = rd8(a4++), dibujo = rd8(a4++);
        for (int p = 0; p < 4; p++) {
            uint32_t a = a3 + p * 0x1F40u;
            wr8(a, rd8(a) & mascara);
            if (color & (1 << p)) wr8(a, rd8(a) | dibujo);
        }
        a3 += 0x28;
    }
}

static void texto_mapa(uint32_t a5, uint16_t x, uint16_t y, uint8_t color, uint32_t fuente, int lineas) {
    uint32_t a1 = f_9312_direccion(rd32(PANTALLA_DIBUJO), x, y);
    for (;;) {
        uint8_t c = rd8(a5++);
        if (c == 0xFF) break;
        letra(a1, fuente + (uint16_t)((uint8_t)(c - 0x20) * lineas * 2), lineas, color);
        a1++;
    }
}

// FUN_000094d6: texto con la fuente de 8 líneas (0x216EE)
void f_94d6_texto8(uint32_t a5, uint16_t x, uint16_t y, uint8_t color) {
    texto_mapa(a5, x, y, color, 0x216EE, 8);
}

// FUN_000095a2: texto con la fuente de 16 líneas (0x21A9E)
void f_95a2_texto16(uint32_t a5, uint16_t x, uint16_t y, uint8_t color) {
    texto_mapa(a5, x, y, color, 0x21A9E, 16);
}

// FUN_0000a76e: oscurece con una trama (0xAAAA/0x5555) un rectángulo de 224x80
// en (48, 8) de la pantalla de dibujo, para que destaque la ficha del equipo
static void f_a76e_tramar_fondo(void) {
    uint32_t a0 = rd32(PANTALLA_DIBUJO) + 0x146;
    uint32_t a1 = 0x1C3C;
    blt.amod = -2; blt.dmod = 0; blt.bmod = 0;
    blt.con0 = 0x0DC0; blt.con1 = 0;       // D = A and B
    for (int p = 0; p < 4; p++) {
        uint32_t fila = a0;
        for (int l = 0; l < 80; l++) {
            blt.dpt = fila; blt.bpt = fila; blt.apt = a1;
            blitter_size(0x0381);             // 14 palabras seguidas = una línea de 224 px
            wr16(a1, (uint16_t)~rd16(a1));
            fila += 0x28;
        }
        a0 += 0x1F40;
    }
}

// FUN_00009b0e: copia una imagen sin comprimir a la pantalla de dibujo
static void f_9b0e_copiar_imagen(uint32_t a0) {
    f_9ace_copiar_pantalla(a0, rd32(PANTALLA_DIBUJO));
}

// ===========================================================================
// Entrada de texto (FUN_00009daa): x en bytes, y en líneas, d2 = color
// (bits 4-7: partir del texto en A0), d3 = longitud máxima. El texto queda en 0x9F10.
// ===========================================================================

static void f_9eca_redibujar_entrada(void) {
    f_a586_restaurar_fondo((uint16_t)(rd16(0x9DA0) << 3), rd16(0x9DA2), 0x020B, 0x9F26);
    f_94d6_texto8(0x9F10, rd16(0x9DA0), rd16(0x9DA2), (uint8_t)rd16(0x9DA4));
    f_325e_cambiar_pantalla();
}

uint16_t f_9daa_editar_texto(uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3, uint32_t a0) {
    wr16(0x9DA0, d0); wr16(0x9DA2, d1); wr16(0x9DA6, d3);
    uint16_t d4 = d2;
    wr16(0x9DA4, d2 & 0xF);
    wr8(0x9F10, '>');
    for (int i = 1; i < 20; i++) wr8(0x9F10 + i, ' ');
    wr16(0x9DA8, 0);
    if (d4 & 0xF0) {                         // empezar con un texto ya escrito
        uint32_t a5 = 0x9F10; uint16_t n = 0;
        for (uint8_t c; (c = rd8(a0++)) != 0xFF; n++) wr8(a5++, c);
        wr8(a5, '>');
        wr16(0x9DA8, n);
    }
    uint32_t a1 = rd32(PANTALLA_VISIBLE) + (uint16_t)(d1 * 0x28 + d0);
    f_a50e_guardar_fondo(a1, 0x9F26, 0x020B, 0x12);
    f_9eca_redibujar_entrada();
    uint16_t n = rd16(0x9DA8);
    uint32_t a5 = 0x9F10 + n;
    for (;;) {
        wr8(ULTIMO_ASCII, 0xFF);
        while (rd8(ULTIMO_ASCII) == 0xFF) esperar_vblank();   // espera una tecla
        uint8_t c = rd8(ULTIMO_ASCII);
        if (c == 0x0D) break;                                  // Return
        if (c == 0x0C) {                                       // borrar
            if (n) { n--; wr8(a5, ' '); a5--; wr8(a5, '>'); f_9eca_redibujar_entrada(); }
        } else {
            wr8(a5, c); n++; a5++; wr8(a5, '>'); f_9eca_redibujar_entrada();
        }
        if (n >= rd16(0x9DA6)) break;
    }
    wr8(a5, ' ');
    f_9eca_redibujar_entrada();
    f_9eca_redibujar_entrada();
    return n;
}

// ===========================================================================
// Modo liga: selección de equipos (0x38AA) y mapa de los 30 equipos
// Equipos en 0x7C810 (0x20 bytes c/u), jugadores en 0x7CDB0 (0x14 bytes c/u),
// nombres de entrenador en 0x7CBD0 (0x10 bytes c/u). Elegidos en 0x7C73E (4 words),
// cuántos en 0x7C73C. Grupos (6x4) en 0x7C75E.
// ===========================================================================

#define EQUIPOS_ELEGIDOS 0x7C73Eu
#define NUM_ELEGIDOS     0x7C73Cu
#define EQUIPOS          0x7C810u
#define GRUPOS           0x7C75Eu

void f_38aa_seleccion_equipos(void) {
    f_72e4_fundido_salida();
    f_9b04_descomprimir_imagen(0x5BA42);
    f_733e_dibujar_bobs(0x23A8);
    int16_t n = (int16_t)(rd16(NUM_ELEGIDOS) - 1);
    if (rd16(NUM_ELEGIDOS)) {                // escudos de los equipos ya elegidos
        uint32_t a6 = 0x240E;
        do {
            f_a39c_dibujar_bob(rd16(a6), rd16(a6 + 2), rd16(a6 + 4), rd32(a6 + 6), 0x78EF6);
            a6 += 10;
        } while (--n != -1);
    }
    f_95a2_texto16(0x1AC8, 0x04, 0x80, 8);   // "1".."4"
    f_95a2_texto16(0x1ACA, 0x0E, 0x80, 8);
    f_95a2_texto16(0x1ACC, 0x18, 0x80, 8);
    f_95a2_texto16(0x1ACE, 0x22, 0x80, 8);
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr32(0x1C76, 0x1D4A);
    f_7302_fundido_entrada();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x236A);
    wr32(0x1C68, 0x2150);
}

// FUN_00003974: flecha de la izquierda: quita el último equipo, o vuelve al menú si no hay
void f_3974_quitar_equipo(void) {
    if (rd16(NUM_ELEGIDOS) == 0) { f_4328_reiniciar_y_menu(); return; }
    uint16_t n = (uint16_t)(rd16(NUM_ELEGIDOS) - 1);
    wr16(NUM_ELEGIDOS, n);
    wr16(EQUIPOS_ELEGIDOS + n * 2u, 0);
    f_38aa_seleccion_equipos();
}

static void mostrar_mapa(void) {
    f_9b0e_copiar_imagen(0x53D42);
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
}

// FUN_000039a6: uno de los 4 huecos: abre el mapa (solo el siguiente libre o uno ocupado)
void f_39a6_elegir_hueco(int16_t d7) {
    int16_t hueco = (int16_t)(4 - d7);
    wr16(0x1C38, (uint16_t)hueco);
    if (hueco - 1 > (int16_t)rd16(NUM_ELEGIDOS)) return;
    f_72e4_fundido_salida();
    mostrar_mapa();
    wr32(0x1C76, 0x1D4A);
    f_7302_fundido_entrada();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2022);
    wr32(0x1C68, 0x2150);
}

// FUN_000039fa: un equipo del mapa: muestra su ficha con el nombre del entrenador
void f_39fa_elegir_equipo(int16_t d7) {
    f_97a6_clic();
    uint16_t equipo = (uint16_t)(0x1E - d7);
    for (int i = 0; i < 4; i++) if (rd16(EQUIPOS_ELEGIDOS + i * 2) == equipo) return;
    f_a76e_tramar_fondo();
    wr16(0x1C36, equipo);
    uint32_t a5 = EQUIPOS + (uint32_t)(equipo - 1) * 0x20;
    f_a39c_dibujar_bob(0x37, 0x10, 0x1005, 0x2493Eu + (uint32_t)(equipo - 1) * 0x800, 0x78EF6);
    f_733e_dibujar_bobs(0x2188);             // los tres botones
    uint32_t a1 = f_9312_direccion(rd32(PANTALLA_DIBUJO), 0x10, 0x28);
    f_a50e_guardar_fondo(a1, 0x72E36, 0x020B, 0x12);
    f_94d6_texto8(0x7CBD0u + (int16_t)rd16(a5 + 6), 0x10, 0x28, 7);
    f_94d6_texto8(texto_relativo(0x1466), 0x10, 0x18, 8);   // "NOMBRE: "
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2168);
    wr32(0x1C68, 0x2150);
}

// FUN_00003ad8: botón del centro de la ficha: volver al mapa sin elegir
void f_3ad8_volver_al_mapa(void) {
    f_97a6_clic();
    mostrar_mapa();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2022);
    wr32(0x1C68, 0x2150);
}

// FUN_00003b0c: botón de la derecha de la ficha: aceptar el equipo para el hueco
void f_3b0c_aceptar_equipo(void) {
    f_97a6_clic();
    uint16_t hueco = rd16(0x1C38), equipo = rd16(0x1C36);
    uint16_t i = (uint16_t)(hueco - 1);
    wr16(EQUIPOS_ELEGIDOS + i * 2u, equipo);
    uint32_t escudo = 0x2493Eu + (uint32_t)(equipo - 1) * 0x800;
    wr32(0x7C74E + i * 4u, escudo);
    wr32(0x2414 + i * 10u, escudo);          // el bob del hueco en la tabla 0x240E
    if ((int16_t)hueco > (int16_t)rd16(NUM_ELEGIDOS)) wr16(NUM_ELEGIDOS, (uint16_t)(rd16(NUM_ELEGIDOS) + 1));
    f_38aa_seleccion_equipos();
}

// FUN_00003b6c: botón de la izquierda de la ficha: escribir el nombre del entrenador
void f_3b6c_cambiar_nombre(void) {
    f_97a6_clic();
    f_a586_restaurar_fondo(0x80, 0x28, 0x020B, 0x72E36);
    f_325e_cambiar_pantalla();
    f_a586_restaurar_fondo(0x80, 0x28, 0x020B, 0x72E36);
    f_9daa_editar_texto(0x10, 0x28, 7, 0x0D, 0);
    uint16_t equipo = rd16(0x1C36);
    uint32_t nombre = 0x7CBD0u + (int16_t)rd16(EQUIPOS + (uint32_t)(equipo - 1) * 0x20 + 6);
    for (int i = 0; i < 15; i++) wr8(nombre + i, rd8(0x9F10 + i));
}

// FUN_00003bdc: flecha de la derecha: sortea los grupos, genera los equipos y empieza la liga
void f_3bdc_empezar_liga(void) {
    uint16_t elegidos = rd16(NUM_ELEGIDOS);
    if (elegidos == 0) return;
    // los equipos humanos, cada uno en un grupo al azar (0..5)
    uint32_t a0 = EQUIPOS_ELEGIDOS;
    for (int16_t n = (int16_t)(elegidos - 1); n != -1; n--) {
        uint16_t g = aleatorio_menor(7, 6);
        uint16_t equipo = rd16(a0); a0 += 2;
        uint16_t k = (uint16_t)(g << 2);
        while (rd8(GRUPOS + k)) k++;
        wr8(GRUPOS + k, (uint8_t)equipo);
    }
    // el resto de huecos con equipos al azar (1..29) que no estén ya
    uint16_t k = 0;
    for (int16_t n = (int16_t)(0x17 - elegidos); n != -1; n--) {
        uint8_t eq;
        int repetido;
        do {
            do eq = (uint8_t)((f_747e_aleatorio() & 0x1F) + 1); while (eq > 0x1D);
            repetido = 0;
            for (int i = 0; i < 24; i++) if (rd8(GRUPOS + i) == eq) repetido = 1;
        } while (repetido);
        while (rd8(GRUPOS + k)) k++;
        wr8(GRUPOS + k, eq); k++;
    }
    // jugadores de los 30 equipos
    uint32_t jug = 0x7CDB0, tabla = 0x2F24;
    for (int i = 0; i < 30; i++, tabla += 5) jug = f_3cfc_generar_jugadores(jug, tabla);
    for (int i = 0; i < 30; i++) { wr16(EQUIPOS + i * 0x20 + 0xC, 0x7D0); wr8(EQUIPOS + i * 0x20 + 0xE, 0x28); }
    // los equipos humanos, otra vez con la tabla de nivel 0
    a0 = EQUIPOS_ELEGIDOS;
    for (int16_t n = (int16_t)(elegidos - 1); n != -1; n--) {
        uint16_t eq = (uint16_t)((rd16(a0) - 1) << 5); a0 += 2;
        f_3cfc_generar_jugadores(0x7CDB0u + (int16_t)rd16(EQUIPOS + 4 + (int16_t)eq), 0x2FBA);
    }
    // número de grupo en cada equipo (+0x1C)
    uint32_t g = GRUPOS;
    for (int grupo = 0; grupo < 6; grupo++)
        for (int i = 0; i < 4; i++) {
            uint8_t eq = rd8(g++);
            wr8(EQUIPOS + (uint32_t)((uint16_t)(eq - 1) << 5) + 0x1C, (uint8_t)grupo);
        }
    f_3da6_pantalla_liga();
}

// FUN_0000527e: clasificación de cada grupo por puntos (+0x15) y diferencia (+0x16 - +0x17)
static void f_527e_clasificacion(void) {
    uint32_t grupos = GRUPOS, salida = 0x7C776;
    for (int g = 0; g < 6; g++) {
        uint32_t r[4] = { 0x5390, 0x5394, 0x5398, 0x539C };
        for (int i = 0; i < 4; i++) {
            uint16_t eq = rd8(grupos++);
            wr16(r[i], eq);
            uint32_t e = EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5);
            wr8(r[i] + 2, rd8(e + 0x15));
            wr8(r[i] + 3, (uint8_t)(rd8(e + 0x16) - rd8(e + 0x17)));
        }
        int cambios;
        do {
            cambios = 0;
            for (int i = 0; i < 3; i++) {
                int8_t pa = (int8_t)rd8(r[i] + 2), pb = (int8_t)rd8(r[i + 1] + 2);
                if (pb < pa) continue;
                if (pb == pa && (int8_t)rd8(r[i + 1] + 3) <= (int8_t)rd8(r[i] + 3)) continue;
                cambios++;
                uint32_t t = r[i]; r[i] = r[i + 1]; r[i + 1] = t;
            }
        } while (cambios);
        for (int i = 0; i < 4; i++) wr8(salida++, rd8(r[i] + 1));
    }
}

void f_3e68_fin_de_jornada(void);

// FUN_00003da6: pantalla principal de la liga
void f_3da6_pantalla_liga(void) {
    f_97a6_clic();
    f_72e4_fundido_salida();
    wr32(0x1C76, 0x1D0A);
    if (rd16(NUM_ELEGIDOS) == 0) { f_4328_reiniciar_y_menu(); return; }
    if (rd8(0x7C7FF) < 3) f_527e_clasificacion();
    if (rd16(NUM_ELEGIDOS) == rd16(0x7C7FA)) { f_3e68_fin_de_jornada(); return; }
    wr8(0x1C74, 0xFF);
    if (rd8(MODO_OPCIONES)) { wr32(0x1C64, 0x252C); wr32(0x1C68, 0x2560); wr32(0x1C6C, 0x25A4); }
    else                    { wr32(0x1C64, 0x2436); wr32(0x1C68, 0x2474); wr32(0x1C6C, 0x24CE); }
    f_7320_reiniciar_animaciones(rd32(0x1C68));
    f_9b04_descomprimir_imagen(0x5BA42);
    f_733e_dibujar_bobs(rd32(0x1C6C));
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    f_336a_animaciones();
    wr32(0x1C76, 0x1D8A);
    f_7302_fundido_entrada();
}

// ===========================================================================
// Pantalla de la liga: iconos
// ===========================================================================

// Volver a las zonas de la pantalla de la liga (tras cerrar una caja)
static void zonas_liga(void) {
    if (rd8(MODO_OPCIONES)) { wr32(0x1C64, 0x252C); wr32(0x1C68, 0x2560); wr32(0x1C6C, 0x25A4); }
    else                    { wr32(0x1C64, 0x2436); wr32(0x1C68, 0x2474); wr32(0x1C6C, 0x24CE); }
    wr8(0x1C74, 0xFF);
}

// FUN_000042d8 / FUN_0000454c / FUN_000054b0: cerrar la caja y volver a la liga
void f_42d8_cerrar_caja_liga(void) {
    f_97a6_clic();
    f_9d78_quitar_caja();
    f_325e_cambiar_pantalla();
    f_9d78_quitar_caja();
    zonas_liga();
}

static void mostrar_caja(uint32_t zonas) {
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, zonas);
    wr32(0x1C68, 0x2150);
}

// FUN_0000428c: "¿SALIR DEL JUEGO?" (sí = 0x4328, no = 0x42D8)
void f_428c_salir(void) {
    f_97a6_clic();
    // FUN_000076f0: caja sin botón de cerrar y los botones de sí/no
    f_9b34_caja(3, 0x3C, 0x0E, 0x50, 0x0A, 9, 2);
    f_a39c_dibujar_bob(0x64, 0x5C, 0x0743, 0x4B62E, 0x78EF6);
    f_a39c_dibujar_bob(0xB0, 0x5C, 0x0743, 0x4B7FE, 0x78EF6);
    texto_dibujar(texto_relativo(0x1438), rd32(PANTALLA_DIBUJO), FUENTE_15PX, 0, 0x48, 0x17, 0x140);
    mostrar_caja(0x2516);
}

// --- Duración de los tiempos (0x7C801: 0..4 = 2, 4, 10, 16, 20 minutos) ---

// FUN_00004534 + FUN_000094d6: escribe la opción i con el color dado
static void opcion_duracion(uint8_t i, uint8_t color) {
    uint32_t a5 = texto_relativo(0x1406 + i * 2u);
    f_94d6_texto8(a5, 0x15, (uint16_t)((i + 6) << 3), color);
}

// FUN_000043e4
void f_43e4_duracion(void) {
    f_97a6_clic();
    f_9b34_caja(7, 0x10, 0x0C, 0x58, 0x0A, 9, 0);
    f_94d6_texto8(texto_relativo(0x1410), 0x12, 0x20, 8);       // "DUR. DE TIEMPOS"
    for (uint8_t i = 0; i < 5; i++) {
        uint32_t a5 = texto_relativo(0x1406 + i * 2u);
        f_94d6_texto8(a5, 0x15, (uint16_t)(0x30 + i * 8), i == rd8(0x7C801) ? 7 : 0x0F);
    }
    mostrar_caja(0x261E);
}

// FUN_00004470..FUN_000044c8 + FUN_000044de: elegir una duración
void f_4470_elegir_duracion(uint8_t opcion) {
    wr8(0x1C28, rd8(0x7C801));
    wr8(0x7C801, opcion);
    f_97a6_clic();
    for (int vez = 0; vez < 2; vez++) {      // en las dos pantallas
        opcion_duracion(rd8(0x1C28), 0x0F);
        opcion_duracion(rd8(0x7C801), 7);
        if (vez == 0) f_325e_cambiar_pantalla();
    }
}

// --- Seleccionar partido ---

// FUN_00005182: calendario de la ronda 0x7C7FF en 0x7C7D2 (n-1, luego parejas de equipos)
static void f_5182_calendario(void) {
    uint32_t a0 = GRUPOS, a1 = 0x7C7D2;
    uint8_t ronda = rd8(0x7C7FF);
    static const uint8_t orden[3][4] = { {0,1,2,3}, {0,2,1,3}, {0,3,1,2} };
    if (ronda < 3) {                         // fase de grupos: 6 grupos x 2 partidos
        wr16(a1, 0x0B); a1 += 2;
        for (int g = 0; g < 6; g++, a0 += 4)
            for (int k = 0; k < 4; k++) wr8(a1++, rd8(a0 + orden[ronda][k]));
    } else if (ronda == 3) {                 // octavos: emparejamientos fijos de los 16
        static const uint8_t p[16] = {12,13,14,15, 0,11,2,8, 4,6,1,10, 3,9,5,7};
        wr16(a1, 7); a1 += 2;
        for (int k = 0; k < 16; k++) wr8(a1++, rd8(a0 + p[k]));
    } else if (ronda == 4) {                 // cuartos
        wr16(a1, 3); a1 += 2;
        for (int k = 0; k < 8; k++) wr8(a1++, rd8(a0 + k));
    } else if (ronda == 5) {                 // semifinales
        wr16(a1, 1); a1 += 2;
        for (int k = 0; k < 4; k++) wr8(a1++, rd8(a0 + k));
    } else if (ronda == 6) {                 // final
        wr16(a1, 0); a1 += 2;
        wr8(a1++, rd8(a0)); wr8(a1++, rd8(a0 + 1));
    } else {                                 // 7: el campeón
        wr16(a1, 0); a1 += 2;
        wr8(a1++, rd8(a0)); wr8(a1++, 0);
    }
}

// FUN_000072b8: color del equipo D5: 7 si es humano y aún no ha jugado, si no 6
static uint8_t f_72b8_color_equipo(uint16_t equipo) {
    for (int i = 0; i < 4; i++)
        if (rd16(EQUIPOS_ELEGIDOS + i * 2) == equipo) return rd8(0x7C79E + i) ? 6 : 7;
    return 6;
}

// FUN_00007224: longitud de un texto acabado en 0xFF
static uint16_t f_7224_longitud(uint32_t a5) {
    uint16_t n = 0;
    while (rd8(a5++) != 0xFF) n++;
    return n;
}

static uint32_t nombre_equipo(uint8_t equipo) {
    return 0x19E2u + (int16_t)rd16(EQUIPOS + (uint32_t)(uint16_t)((equipo - 1) << 5));
}

// FUN_0000501a
void f_501a_seleccionar_partido(void) {
    f_97a6_clic();
    f_5182_calendario();
    uint16_t n = rd16(0x7C7D2);
    uint16_t alto = (uint16_t)(((0xA0 - (uint16_t)((0x0B - n) * 9)) + 4) & 0xFFF8);
    f_9b34_caja(1, 0x10, 0x12, alto, 0x0A, 9, 0);
    texto_dibujar(texto_relativo(0x1416), rd32(PANTALLA_DIBUJO), FUENTE_15PX, 0, 0x1C, 0x17, 0x140);
    // una zona por cada partido de un equipo humano que aún no ha jugado
    uint32_t a0 = 0x7C7D4, a3 = 0x7C746, a5 = 0x2A0A;
    wr16(0x29FE, 0);
    uint16_t y = 0x30;
    for (int16_t k = (int16_t)n; k != -1; k--, y += 9) {
        uint8_t a = rd8(a0++), b = rd8(a0++);
        int h = -1;
        for (int i = 0; i < 4 && h < 0; i++) {
            uint16_t e = rd16(EQUIPOS_ELEGIDOS + i * 2);
            if (e == a || e == b) h = i;
        }
        if (h < 0 || rd8(0x7C79E + h)) continue;
        wr8(a3++, a); wr8(a3++, b);
        wr16(0x29FE, (uint16_t)(rd16(0x29FE) + 1));
        wr16(a5 + 2, y);
        a5 += 10;
    }
    // lista: "LOCAL  VS  VISITANTE"
    a0 = 0x7C7D4;
    uint16_t x = 4; y = 0x30;
    for (int16_t k = (int16_t)n; k != -1; k--, a0 += 2, y += 9) {
        uint8_t color = f_72b8_color_equipo(rd8(a0));
        if (color != 7) color = f_72b8_color_equipo(rd8(a0 + 1));
        uint32_t nb = nombre_equipo(rd8(a0 + 1));
        uint16_t lon = f_7224_longitud(nb);
        x = (uint16_t)(x + 0x0C - lon);
        f_94d6_texto8(nb, x, y, color);
        x = (uint16_t)(x + lon + 3);
        f_94d6_texto8(0x1AD0, x, y, color);  // "VS"
        x += 5;
        f_94d6_texto8(nombre_equipo(rd8(a0)), x, y, color);
        x -= 0x14;
    }
    mostrar_caja(0x29FE);
}

static void f_7014_alineacion_cpu(void);

// FUN_00005500: elegir uno de los partidos de la lista
void f_5500_jugar_partido_liga(int16_t d7) {
    uint16_t i = (uint16_t)(rd16(0x29FE) - d7 - 1);
    uint8_t a = rd8(0x7C746 + i * 2u), b = rd8(0x7C747 + i * 2u);
    uint32_t p = 0x7C7D4; uint16_t k = 0;            // número del partido en el calendario
    for (int16_t n = (int16_t)rd16(0x7C7D2); n != -1; n--, k++, p += 2)
        if (rd8(p) == a && rd8(p + 1) == b) break;
    wr16(0x7C7EC, k);
    wr16(0x1C2A, 0); wr16(0x1C2C, 0); wr16(0x7C7F8, 0);
    uint8_t eqs[2] = { a, b };
    for (int t = 0; t < 2; t++) {
        int h = -1;
        for (int n = 0; n < 4 && h < 0; n++) if (rd16(EQUIPOS_ELEGIDOS + n * 2) == eqs[t]) h = n;
        if (h < 0) wr8(0x7C7F8, (uint8_t)(rd8(0x7C7F8) | (1 << t)));      // equipo de la CPU
        else { wr16(t ? 0x1C2C : 0x1C2A, (uint16_t)(h + 1)); wr8(0x7C79E + h, 0xFF); }
    }
    wr32(0x7C7EE, EQUIPOS + (uint32_t)(uint16_t)((a - 1) << 5));
    wr32(0x7C7F2, EQUIPOS + (uint32_t)(uint16_t)((b - 1) << 5));
    wr16(0x7C7F6, 1);
    wr32(0x1C32, rd32(0x7C7EE));
    if (rd8(0x7C7F8) & 1) {                          // el local es la CPU: se alinea solo
        f_7014_alineacion_cpu();
        wr16(0x7C7F6, 2);
        wr32(0x1C32, rd32(0x7C7F2));
    }
    f_561e_menu_previo();
}

// --- Disco (cargar / grabar la liga) ---

// FUN_00007360: animación del icono del disquete (2 fotogramas)
void f_7360_animar_disquete(uint16_t x, uint16_t y) {
    uint32_t a0 = 0x4C93E;
    for (int i = 0; i < 2; i++) {
        f_a39c_dibujar_bob(x, y, 0x0C45, a0, 0x78EF6);
        f_325e_cambiar_pantalla();
        wr16(CONTADOR_FRAMES, 0);
        while (rd16(CONTADOR_FRAMES) < 3) esperar_vblank();
        a0 += 0x620;
    }
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
}

// FUN_00004a86
void f_4a86_disco_liga(void) {
    f_97a6_clic();
    f_7360_animar_disquete(0x85, rd8(MODO_OPCIONES) ? 0x79 : 0x45);
    f_9b34_caja(4, 0x40, 0x0C, 0x3E, 0x0A, 9, 0);
    f_733e_dibujar_bobs(0x2780);
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr8(0x1C7F, 0);
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x274C);
    wr32(0x1C68, 0x2150);
}

// FUN_00004aec: cerrar la caja del disco y dejar el disquete en su sitio
void f_4aec_cerrar_disco(void) {
    f_97a6_clic();
    uint16_t y = rd8(MODO_OPCIONES) ? 0x78 : 0x44;
    f_9d78_quitar_caja();
    f_a39c_dibujar_bob(0x80, y, 0x0CC5, 0x4C2DE, 0x78EF6);
    f_325e_cambiar_pantalla();
    f_9d78_quitar_caja();
    f_a39c_dibujar_bob(0x80, y, 0x0CC5, 0x4C2DE, 0x78EF6);
    zonas_liga();
}

// ===========================================================================
// Estadísticas del equipo (icono de la gráfica, FUN_0000459c)
// ===========================================================================

// FUN_00009c84: rellena un rectángulo con las baldosas de fondo de las cajas
// (x y ancho en palabras, y y alto en líneas, redondeados a 8)
static void f_9c84_rellenar(uint16_t d0_x, uint16_t d1_y, uint16_t d2_ancho, uint16_t d3_alto) {
    d1_y &= 0xFFF8; d3_alto &= 0xFFF8;
    uint32_t a1 = rd32(PANTALLA_DIBUJO) + (uint16_t)(d1_y * 40) + (uint16_t)(d0_x * 2);
    uint16_t t = f_9ce8_patron(d0_x, d1_y);
    for (int f = 0; f < (d3_alto >> 3); f++) {
        uint32_t fila = a1; uint16_t t_fila = t;
        for (int i = 0; i < d2_ancho; i++) { f_9d00_baldosa(0xC7B4u + t, a1); a1 += 2; t ^= 0x40; }
        a1 = fila + 0x140; t = (uint16_t)((t_fila + 0x80) & 0x1FF);
    }
}

// FUN_00009644: número de dos cifras con la fuente de 8 líneas
static void f_9644_numero(uint16_t x, uint16_t y, uint8_t color, uint16_t valor) {
    uint32_t a3 = f_9312_direccion(rd32(PANTALLA_DIBUJO), x, y);
    uint16_t decenas = (uint16_t)(valor / 10), unidades = (uint16_t)(valor % 10);
    letra(a3,     0x216EEu + (uint16_t)(((decenas & 0xF) + 0x10) << 4), 8, color);
    letra(a3 + 1, 0x216EEu + (uint16_t)(((unidades & 0xF) + 0x10) << 4), 8, color);
}

// FUN_000046b0: tabla del grupo 0x1C7D: letra, y por equipo nombre y W L T F A PTS
static void f_46b0_tabla_grupo(void) {
    uint8_t grupo = rd8(0x1C7D);
    letra(f_9312_direccion(rd32(PANTALLA_DIBUJO), 0x16, 0x38),
          0x216EEu + (uint16_t)((grupo + 0x21) << 4), 8, 8);
    uint32_t a0 = 0x7C776u + grupo * 4u;
    uint16_t y = 0x58;
    for (int i = 0; i < 4; i++, y += 9) {
        uint8_t eq = rd8(a0++);
        uint8_t color = 6;
        for (int h = 0; h < 4; h++) if (rd16(EQUIPOS_ELEGIDOS + h * 2) == eq) color = 7;
        wr16(0x1C7A, color);
        uint32_t e = EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5);
        f_94d6_texto8(0x19E2u + (int16_t)rd16(e), 5, y, color);
        static const uint8_t campos[6] = { 0x18, 0x1A, 0x19, 0x16, 0x17, 0x15 };
        for (int c = 0; c < 6; c++) f_9644_numero((uint16_t)(0x12 + c * 3), y, color, rd8(e + campos[c]));
    }
}

static void mostrar_y_copiar(void) {
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
}

// FUN_00004a1c: la caja grande de las estadísticas (sin guardar el fondo otra vez)
static void f_4a1c_caja_estadisticas(void) {
    f_97a6_clic();
    f_9b34_caja(1, 0x10, 0x12, 0xA6, 0x0A, 9, 1);
}

// FUN_000045ca: página de los grupos
void f_45ca_pagina_grupos(void) {
    wr8(0x1C7D, 0);
    f_4a1c_caja_estadisticas();
    f_733e_dibujar_bobs(0x26E4);
    texto_dibujar(texto_relativo(0x1412), rd32(PANTALLA_DIBUJO), FUENTE_15PX, 0, 0x1A, 0x17, 0x140);
    f_94d6_texto8(texto_relativo(0x1414), 0x0F, 0x38, 8);   // "GRUPO"
    f_94d6_texto8(0x1B46, 0x12, 0x48, 8);                   // "W  L  T  F  A  PTS"
    f_46b0_tabla_grupo();
    mostrar_caja(0x265C);
}

// FUN_00004682
static void f_4682_redibujar_grupo(void) {
    f_9c84_rellenar(2, 0x58, 0x10, 0x28);
    f_9c84_rellenar(0x0B, 0x38, 1, 8);
    f_46b0_tabla_grupo();
    mostrar_y_copiar();
}

// FUN_0000464c / FUN_00004668: grupo siguiente / anterior
void f_464c_grupo_siguiente(void) {
    f_97a6_clic();
    uint8_t g = (uint8_t)(rd8(0x1C7D) + 1);
    wr8(0x1C7D, g >= 6 ? 0 : g);
    f_4682_redibujar_grupo();
}
void f_4668_grupo_anterior(void) {
    f_97a6_clic();
    int8_t g = (int8_t)(rd8(0x1C7D) - 1);
    wr8(0x1C7D, g < 0 ? 5 : (uint8_t)g);
    f_4682_redibujar_grupo();
}

// FUN_00006600: busca el jugador con el puesto D0 (devuelve la dirección; si no
// está, la del final de la lista, como el original)
static uint32_t f_6600_buscar_puesto(uint32_t a1, uint8_t puesto) {
    for (int i = 0; i < 10; i++, a1 += 0x14) if (rd8(a1 + 5) == puesto) return a1;
    return a1;
}

// FUN_000064ee: calcula lesionados (+0xF) y medias de portero, defensa y ataque (+0x12..+0x14)
static void f_64ee_medias_equipo(uint32_t a0) {
    uint32_t jug = 0x7CDB0u + (int16_t)rd16(a0 + 4);
    uint8_t lesionados = 0;
    for (int i = 0; i < 10; i++) if (rd8(jug + i * 0x14 + 6) == 1) lesionados++;
    wr8(a0 + 0xF, lesionados);
    uint32_t p;
    p = f_6600_buscar_puesto(jug, 1);
    wr8(a0 + 0x12, (uint8_t)((rd8(p) + rd8(p + 1) + rd8(p + 4)) / 3));
    uint16_t s = 0;
    for (uint8_t q = 2; q <= 3; q++) { p = f_6600_buscar_puesto(jug, q); s += rd8(p) + rd8(p + 1) + rd8(p + 4); }
    wr8(a0 + 0x13, (uint8_t)(s / 6));
    s = 0;
    for (uint8_t q = 4; q <= 6; q++) { p = f_6600_buscar_puesto(jug, q); for (int k = 0; k < 5; k++) s += rd8(p + k); }
    wr8(a0 + 0x14, (uint8_t)(s / 15));
}

// FUN_0000a624: barra vertical de la gráfica. x en píxeles, y en líneas,
// d2 = valor (0..100), d3 = colores (bits 0-3 fondo, bits 4-7 barra)
static void f_a624_barra(uint16_t d0_x, uint16_t d1_y, uint16_t d2, uint16_t d3) {
    uint32_t a1 = rd32(PANTALLA_DIBUJO) + (uint16_t)(d1_y * 40) + ((d0_x & 0xFFF0) >> 3);
    d2 >>= 1;
    uint16_t d4 = (uint16_t)(0x32 - d2);
    uint16_t desp = (uint16_t)((d0_x & 0xF) << 12);
    blt.amod = -2; blt.bmod = -2; blt.cmod = 0x24; blt.dmod = 0x24;
    blt.alwm = 0;
    blt.con1 = desp; blt.con0 = (uint16_t)(0x0FCA | desp);
    for (int tramo = 0; tramo < 2; tramo++) {
        uint32_t a0 = a1;
        int bit = tramo ? 4 : 0;
        uint16_t pares = tramo ? d2 : d4;
        if (tramo == 0 && d4 == 0) continue;
        if (tramo == 1) { a1 += (uint16_t)(d4 * 80); a0 = a1; }
        uint32_t c = a0, d = a1;
        for (int p = 0; p < 4; p++, bit++) {
            uint32_t pa, pb;
            if (d3 & (1 << bit)) { pb = 0xA75A; pa = 0xA75E; } else { pa = 0xA75E; pb = 0xA762; }
            uint32_t cc = c, dd = d;
            for (int k = 0; k <= pares; k++) {
                blt.apt = pa; blt.bpt = pb; blt.cpt = cc; blt.dpt = dd;
                blitter_size(0x0082);
                cc += 0x50; dd += 0x50;
            }
            c += 0x1F40; d += 0x1F40;
        }
    }
    blt.alwm = 0xFFFF;
}

// FUN_00004990: página del equipo de un partido (nombre y barras)
static void f_4990_info_equipo(void) {
    f_97a6_clic();
    f_5182_calendario();
    uint8_t eq = rd8(0x7C7D4u + rd8(0x1C7D));
    uint32_t a3 = EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5);
    f_94d6_texto8(0x19E2u + (int16_t)rd16(a3), 5, 0x58, 8);
    f_64ee_medias_equipo(a3);
    f_a624_barra(0x98, 0x1A, rd8(a3 + 0x12), 0x64);
    f_a624_barra(0xB8, 0x1A, rd8(a3 + 0x14), 0x64);
    f_a624_barra(0xD8, 0x1A, rd8(a3 + 0x13), 0x64);
}

// FUN_00004830
static void f_4830_pagina_equipos(void) {
    f_97a6_clic();
    f_733e_dibujar_bobs(0x270E);
    wr16(0x1C14, 0x63); wr16(0x1C16, 0x63); wr16(0x1C18, 0x63);
    f_4990_info_equipo();
    mostrar_y_copiar();
}

// FUN_000047b6: de la página de grupos a la de equipos
void f_47b6_pagina_equipos(void) {
    f_97a6_clic();
    wr8(0x1C7D, 0);
    f_4a1c_caja_estadisticas();
    f_a39c_dibujar_bob(0x28, 0x1A, 0x0803, 0x4DBA2, 0x78EF6);
    f_a39c_dibujar_bob(0xF8, 0x1A, 0x0803, 0x4E1A2, 0x78EF6);
    f_4830_pagina_equipos();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2686);
    wr32(0x1C68, 0x2150);
}

// FUN_00004810: (fase final) directamente la página de equipos
static void f_4810_estadisticas_finales(void) {
    wr8(0x1C7D, 0);
    f_4830_pagina_equipos();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x26BA);
    wr32(0x1C68, 0x2150);
}

// FUN_0000459c
void f_459c_estadisticas(void) {
    f_97a6_clic();
    f_9b34_caja(1, 0x10, 0x12, 0xA6, 0x0A, 9, 0);
    if (rd8(0x7C7FF) >= 3) f_4810_estadisticas_finales();
    else                   f_45ca_pagina_grupos();
}

// FUN_000048a6 / FUN_00004864: equipo anterior / siguiente
static void redibujar_equipo(void) {
    f_9c84_rellenar(2, 0x58, 7, 8);
    f_4990_info_equipo();
    mostrar_y_copiar();
}
void f_48a6_equipo_anterior(void) {
    f_97a6_clic();
    uint8_t ultimo = (uint8_t)((rd16(0x7C7D2) + 1) * 2 - 1);
    int8_t i = (int8_t)(rd8(0x1C7D) - 1);
    wr8(0x1C7D, i < 0 ? ultimo : (uint8_t)i);
    redibujar_equipo();
}
void f_4864_equipo_siguiente(void) {
    f_97a6_clic();
    uint8_t ultimo = (uint8_t)((rd16(0x7C7D2) + 1) * 2 - 1);
    uint8_t i = (uint8_t)(rd8(0x1C7D) + 1);
    wr8(0x1C7D, i > ultimo ? 0 : i);
    redibujar_equipo();
}

// FUN_000097d8: marca (7 líneas) a la altura del valor d0, en la columna d1 (bytes)
static void f_97d8_marca(uint16_t valor, uint16_t col) {
    f_97a6_clic();
    uint16_t y = (uint16_t)(0x64 - valor + 0x17);
    uint32_t a1 = rd32(PANTALLA_DIBUJO) + (uint16_t)(y * 40 + col);
    uint32_t a0 = 0x4DB7E;
    for (int l = 0; l < 7; l++, a1 += 0x28) {
        uint8_t mascara = rd8(a0++);
        for (int p = 0; p < 4; p++) {
            uint32_t a = a1 + p * 0x1F40u;
            wr8(a, (uint8_t)((rd8(a) & mascara) | rd8(a0++)));
        }
    }
}

// FUN_000048e6: marca en las barras los valores del equipo actual
void f_48e6_marcar_equipo(void) {
    f_97a6_clic();
    static const uint16_t vars[3] = { 0x1C14, 0x1C16, 0x1C18 };
    static const uint16_t cols_borrar[3] = { 9, 0x0B, 0x0D };
    for (int i = 0; i < 3; i++)              // FUN_00004978: borra las marcas anteriores
        f_9c84_rellenar(cols_borrar[i], (uint16_t)(0x64 - rd16(vars[i]) + 0x17), 2, 0x10);
    uint8_t eq = rd8(0x7C7D4u + rd8(0x1C7D));
    uint32_t a3 = EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5);
    static const uint8_t campos[3] = { 0x12, 0x14, 0x13 };
    static const uint16_t cols[3] = { 0x12, 0x16, 0x1A };
    for (int i = 0; i < 3; i++) {
        wr16(vars[i], rd8(a3 + campos[i]));
        f_97d8_marca(rd16(vars[i]), cols[i]);
    }
    f_4990_info_equipo();
    mostrar_y_copiar();
}

// ===========================================================================
// Antes del partido (modo liga): alineación, entrenamiento, médico, noche libre,
// tácticas y, en el modo entrenador, el partido simulado.
// Equipo actual en [0x1C32]; equipos del partido en 0x7C7EE / 0x7C7F2.
// Jugador (0x14 bytes): +0..+4 atributos, +5 puesto (0 = suplente, 1 = portero,
// 2-3 defensas, 4-6 delanteros), +6 estado (1 lesionado, 2 pesas, 3 patinaje,
// 4 tiro, 5 en el médico), +7 nombre.
// ===========================================================================

#define TEXTO_NUM 0x1E2Au   // buffer de números convertidos a texto

static uint32_t equipo_actual(void) { return rd32(0x1C32); }
static uint32_t jugadores_de(uint32_t equipo) { return 0x7CDB0u + (int16_t)rd16(equipo + 4); }

// FUN_00007000: limita un valor a 0..99
static uint8_t f_7000_limitar(uint8_t v) {
    if (v & 0x80) v = 0;
    if (v >= 0x64) v = 0x63;
    return v;
}

// FUN_00007400: número en texto de d7 cifras (con ceros) acabado en 0xFF
void f_7400_numero_texto(uint32_t a0, uint16_t valor, uint16_t cifras) {
    a0 += cifras;
    wr8(a0, 0xFF);
    for (int i = 0; i < cifras; i++) { wr8(--a0, (uint8_t)('0' + valor % 10)); valor /= 10; }
}

// FUN_00007458: quita ceros a la izquierda (deja al menos una cifra)
void f_7458_quitar_ceros(uint32_t a0, int16_t cifras) {
    for (int16_t d7 = (int16_t)(cifras - 2); d7 >= 0; d7--) {
        if (rd8(a0) != '0') break;
        for (int16_t k = 0; k <= d7 + 1; k++) wr8(a0 + k, rd8(a0 + k + 1));
    }
}

static void dinero_texto(uint32_t equipo) {
    f_7400_numero_texto(TEXTO_NUM, rd16(equipo + 0xC), 4);
    f_7458_quitar_ceros(TEXTO_NUM, 4);
}

// FUN_00009324 / FUN_00009374: texto opaco con la fuente de 8 líneas (d2 tinta, d3 fondo)
static void f_9324_texto_opaco(uint32_t a5, uint16_t x, uint16_t y, uint8_t tinta, uint8_t fondo) {
    uint32_t a1 = f_9312_direccion(rd32(PANTALLA_DIBUJO), x, y);
    for (uint8_t c; (c = rd8(a5++)) != 0xFF; a1++) {
        uint32_t a4 = 0x216EEu + (uint16_t)((uint8_t)(c - 0x20) << 4);
        uint32_t a3 = a1;
        for (int l = 0; l < 8; l++, a4 += 2, a3 += 0x28) {
            uint8_t dibujo = rd8(a4 + 1);
            for (int p = 0; p < 4; p++) {
                uint8_t v = (fondo & (1 << p)) ? 0xFF : 0x00;
                v = (tinta & (1 << p)) ? (uint8_t)(v | dibujo) : (uint8_t)(v & ~dibujo);
                wr8(a3 + p * 0x1F40u, v);
            }
        }
    }
}

static void texto2(uint32_t texto, uint16_t x, uint16_t y, uint16_t flags, uint16_t ancho) {
    texto_dibujar(texto, rd32(PANTALLA_DIBUJO), FUENTE_2, x, y, flags, ancho);
}
static void texto15(uint32_t texto, uint16_t x, uint16_t y, uint16_t flags, uint16_t ancho) {
    texto_dibujar(texto, rd32(PANTALLA_DIBUJO), FUENTE_15PX, x, y, flags, ancho);
}

// FUN_00007248: dibuja un bob (x, y, size de la entrada a1) con los datos a0 en las dos pantallas
static void f_7248_bob_doble(uint32_t a1, uint32_t a0) {
    f_a39c_dibujar_bob(rd16(a1), rd16(a1 + 2), rd16(a1 + 4), a0, 0x78EF6);
    f_325e_cambiar_pantalla();
    f_a39c_dibujar_bob(rd16(a1), rd16(a1 + 2), rd16(a1 + 4), a0, 0x78EF6);
}

// FUN_00007276: dibuja la entrada d0 (1..n) de una tabla de bobs en las dos pantallas
static void f_7276_entrada_doble(uint32_t tabla, uint16_t d0) {
    uint32_t a1 = tabla + (uint16_t)((d0 - 1) * 10);
    f_7248_bob_doble(a1, rd32(a1 + 6));
}

// FUN_000062d4: dirección del jugador d0 del equipo actual
static uint32_t f_62d4_jugador(uint16_t n) {
    return jugadores_de(equipo_actual()) + (uint16_t)(n * 0x14);
}

static uint8_t color_jugador(uint32_t j) {
    uint8_t e = rd8(j + 6);
    return (e == 1 || e == 5) ? 0x0D : 1;
}

// FUN_000062f0: nombre del jugador en la fila d1
static void f_62f0_nombre(uint32_t j, uint16_t fila, uint8_t color) {
    texto2(j + 7, 0x19, (uint16_t)(fila * 10 + 0x54), color, 0);
}

// FUN_00006316: puesto y estado del jugador
static void f_6316_puesto_estado(uint32_t j) {
    f_97a6_clic();
    f_9324_texto_opaco(0x1AE0, 0x16, 0x20, 0, 6);
    f_9324_texto_opaco(0x1B28, 0x1A, 0x20, 0, 6);
    uint32_t puesto;
    uint8_t e = rd8(j + 6);
    if (e == 1 || e == 5) puesto = 0x1BD2;                      // sin puesto
    else puesto = rd32(0x1B9E + rd8(j + 5) * 4u);
    texto2(puesto, 0xB0, 0x20, 1, 0);
    texto2(0x1478u + (int16_t)rd16(0x1478 + e * 2u), 0xE0, 0x20, 1, 0);
}

// FUN_00006224: resalta el jugador elegido y dibuja sus barras
static void f_6224_jugador_elegido(void) {
    f_97a6_clic();
    uint32_t ant = f_62d4_jugador(rd16(0x1C3A));
    f_62f0_nombre(ant, rd16(0x1C3A), color_jugador(ant));
    uint32_t j = f_62d4_jugador(rd16(0x1C38));
    f_62f0_nombre(j, rd16(0x1C38), 9);
    f_6316_puesto_estado(j);
    static const uint8_t attr[5] = { 0, 4, 2, 1, 3 };
    for (int i = 0; i < 5; i++) f_a624_barra((uint16_t)(0x78 + i * 0x20), 0x2F, rd8(j + attr[i]), 0xDF);
}

// FUN_000061b0: lista de jugadores
static void f_61b0_lista_jugadores(void) {
    f_97a6_clic();
    f_733e_dibujar_bobs(0x2C7C);
    texto2(texto_relativo(0x1428), 0x78, 0x20, 1, 0);           // "POSICION :"
    uint32_t j = jugadores_de(equipo_actual());
    for (int i = 0; i < 10; i++, j += 0x14) texto2(j + 7, 0x19, (uint16_t)(0x54 + i * 10), color_jugador(j), 0);
    f_6224_jugador_elegido();
}

static void blanquear_lista(uint32_t texto) {   // 20 líneas de espacios (0x1AE7 / 0x1B07)
    for (int i = 0; i < 20; i++) f_9324_texto_opaco(texto, 3, (uint16_t)(0x18 + i * 8), 1, 6);
}

// --- Menú previo al partido ---

// FUN_0000561e
void f_561e_menu_previo(void) {
    f_72e4_fundido_salida();
    wr32(0x1C64, 0x2A32); wr32(0x1C68, 0x2A70); wr32(0x1C6C, 0x2A9E);
    wr8(0x1C74, 0xFF);
    f_7320_reiniciar_animaciones(rd32(0x1C68));
    f_9b04_descomprimir_imagen(0x5BA42);
    f_733e_dibujar_bobs(rd32(0x1C6C));
    texto15(0x19E2u + (int16_t)rd16(equipo_actual()), 0, 8, 0x17, 0x140);
    mostrar_y_copiar();
    f_336a_animaciones();
    wr32(0x1C76, 0x1D6A);
    f_7302_fundido_entrada();
}

// FUN_00005c6e: cerrar una caja del menú previo
void f_5c6e_cerrar_caja_previo(void) {
    f_97a6_clic();
    f_9d78_quitar_caja();
    f_325e_cambiar_pantalla();
    f_9d78_quitar_caja();
    wr32(0x1C64, 0x2A32); wr32(0x1C68, 0x2A70); wr32(0x1C6C, 0x2A9E);
    wr8(0x1C74, 0xFF);
}

static void entrar_pantalla(uint32_t zonas, uint32_t animacion) {
    wr32(0x1C76, 0x1D6A);
    f_7302_fundido_entrada();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, zonas);
    wr32(0x1C68, animacion);
}

// --- Alineación ---

// FUN_0000584e: mueve la marca del puesto elegido (0x1C2E)
static void f_584e_marca_puesto(void) {
    uint32_t a1 = 0x2C10, a0 = 0x2C26u + rd16(0x1C2E) * 4u;
    wr8(a1 + 0x15, 0);
    wr8(a1 + 0x13, 0x14);
    f_336a_animaciones();
    wr16(a1 + 0x10, 0);
    wr8(a1 + 0x13, 0);
    wr8(a1 + 0x15, 0);
    wr16(a1, rd16(a0)); wr16(a1 + 2, rd16(a0 + 2));
}

// FUN_0000570a
static void f_570a_pagina_alineacion(void) {
    f_97a6_clic();
    blanquear_lista(0x1AE7);
    f_733e_dibujar_bobs(0x2C3E);
    f_61b0_lista_jugadores();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2B3A);
    wr32(0x1C68, 0x2C0E);
}

// FUN_000056c2
void f_56c2_alineacion(void) {
    f_72e4_fundido_salida();
    f_9b04_descomprimir_imagen(0x5BE1A);
    wr16(0x1C38, 0); wr16(0x1C2E, 0);
    f_570a_pagina_alineacion();
    mostrar_y_copiar();
    f_7320_reiniciar_animaciones(0x2C0E);
    f_584e_marca_puesto();
    wr32(0x1C76, 0x1D6A);
    f_7302_fundido_entrada();
}

// FUN_0000574e: pone al jugador elegido en el puesto elegido
void f_574e_asignar_puesto(void) {
    f_97a6_clic();
    uint32_t base = jugadores_de(equipo_actual());
    uint32_t j = base + rd16(0x1C38) * 0x14u;
    uint8_t e = rd8(j + 6);
    if (e == 1 || e == 5) return;
    uint8_t viejo = rd8(j + 5), nuevo = (uint8_t)(rd16(0x1C2E) + 1);
    for (int i = 0; i < 10; i++)
        if (rd8(base + i * 0x14 + 5) == nuevo) { wr8(base + i * 0x14 + 5, viejo); break; }
    wr8(j + 5, nuevo);
    f_6316_puesto_estado(j);
    f_325e_cambiar_pantalla();
    f_6316_puesto_estado(j);
}

static void cambiar_jugador(uint16_t n) {
    wr16(0x1C3A, rd16(0x1C38));
    wr16(0x1C38, n);
    f_6224_jugador_elegido();
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
}

// FUN_000057bc: siguiente jugador / FUN_000057ee: jugador de la lista
void f_57bc_jugador_siguiente(void) {
    f_97a6_clic();
    uint16_t n = (uint16_t)(rd16(0x1C38) + 1);
    cambiar_jugador(n >= 10 ? 0 : n);
}
void f_57ee_elegir_jugador(int16_t d7) {
    f_97a6_clic();
    cambiar_jugador((uint16_t)(9 - d7));
}

// FUN_00005818: siguiente puesto / FUN_00005836: puesto del dibujo
void f_5818_puesto_siguiente(void) {
    f_97a6_clic();
    uint16_t n = (uint16_t)(rd16(0x1C2E) + 1);
    wr16(0x1C2E, n >= 6 ? 0 : n);
    f_584e_marca_puesto();
}
void f_5836_elegir_puesto(int16_t d7) {
    f_97a6_clic();
    wr16(0x1C2E, (uint16_t)(6 - (d7 - 9)));
    f_584e_marca_puesto();
}

// FUN_000063b2: información del equipo (dinero, moral, lesionados y medias)
static void f_63b2_info_equipo(void) {
    f_97a6_clic();
    uint32_t eq = equipo_actual();
    f_64ee_medias_equipo(eq);
    f_733e_dibujar_bobs(0x2CEE);
    texto15(texto_relativo(0x1418), 0x20, 0x19, 0x12, 0x110);
    dinero_texto(eq);
    texto2(TEXTO_NUM, 0x4A, 0x40, 2, 0);
    f_7400_numero_texto(TEXTO_NUM, rd8(eq + 0xE), 2);
    texto2(TEXTO_NUM, 0x4A, 0x4A, 2, 0);
    f_7400_numero_texto(TEXTO_NUM, rd8(eq + 0xF), 2);
    texto2(TEXTO_NUM, 0x4A, 0x54, 2, 0);
    texto2(texto_relativo(0x141A), 0x18, 0x40, 4, 0);       // DINERO
    texto2(texto_relativo(0x141C), 0x18, 0x4A, 4, 0);       // MORAL
    texto2(texto_relativo(0x141E), 0x18, 0x54, 4, 0);       // LESIONES
    f_a624_barra(0x78, 0x2F, rd8(eq + 0x12), 0xDF);
    f_a624_barra(0x98, 0x2F, rd8(eq + 0x14), 0xDF);
    f_a624_barra(0xB8, 0x2F, rd8(eq + 0x13), 0xDF);
}

// FUN_00005890: segunda página de la alineación
void f_5890_pagina_info(void) {
    f_97a6_clic();
    blanquear_lista(0x1B07);
    f_63b2_info_equipo();
    mostrar_y_copiar();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x2CD8);
    wr32(0x1C68, 0x2150);
}

// FUN_000058d4: volver a la página de la alineación
void f_58d4_volver_alineacion(void) {
    f_97a6_clic();
    f_570a_pagina_alineacion();
    mostrar_y_copiar();
}

// --- Entrenamiento y médico ---

static void dinero_en_pantalla(uint32_t eq) {
    dinero_texto(eq);
    texto2(texto_relativo(0x141A), 0x18, 0x36, 1, 0);
    texto2(TEXTO_NUM, 0x18 + 0x38, 0x36, 1, 0);
}

// FUN_000058e6
void f_58e6_entrenamiento(void) {
    f_72e4_fundido_salida();
    f_9b04_descomprimir_imagen(0x5BE1A);
    wr16(0x1C38, 0);
    f_61b0_lista_jugadores();
    f_733e_dibujar_bobs(0x2DD8);
    dinero_en_pantalla(equipo_actual());
    mostrar_y_copiar();
    wr16(0x1C24, 0);
    entrar_pantalla(0x2D36, 0x2150);
}

// FUN_00006120: redibuja el dinero y el estado del jugador en las dos pantallas
static void f_6120_redibujar_compra(uint32_t j, uint32_t eq) {
    f_97a6_clic();
    dinero_texto(eq);
    for (int vez = 0; vez < 2; vez++) {
        f_9324_texto_opaco(0x1B40, 0x0A, 0x36, 0, 6);
        texto2(TEXTO_NUM, 0x50, 0x36, 1, 0);
        f_6316_puesto_estado(j);
        if (vez == 0) f_325e_cambiar_pantalla();
    }
}

// FUN_0000598a / FUN_000059c2 / FUN_000059fa: elegir pesas (2), patinaje (3) o tiro (4)
void f_598a_tipo_entrenamiento(uint16_t tipo) {
    f_97a6_clic();
    static const uint32_t resaltado[3] = { 0x4902E, 0x4942E, 0x4982E };
    uint16_t actual = rd16(0x1C24);
    if (actual) {
        f_7276_entrada_doble(0x2DDA, (uint16_t)(actual - 1));   // FUN_00005a32
        if (actual == tipo) { wr16(0x1C24, 0); return; }
    }
    wr16(0x1C24, tipo);
    f_7248_bob_doble(0x2DDAu + (tipo - 2) * 10u, resaltado[tipo - 2]);
}

static uint32_t jugador_elegido(void) {
    return jugadores_de(equipo_actual()) + rd16(0x1C38) * 0x14u;
}

static int pagar(uint32_t eq, uint16_t precio) {
    int16_t resto = (int16_t)(rd16(eq + 0xC) - precio);
    if (resto < 0) return 0;
    wr16(eq + 0xC, (uint16_t)resto);
    return 1;
}

// FUN_00005a42: entrenar al jugador elegido
void f_5a42_entrenar(void) {
    f_97a6_clic();
    uint32_t j = jugador_elegido(), eq = equipo_actual();
    uint16_t tipo = rd16(0x1C24);
    if (!tipo || rd8(j + 6) != 0) return;
    if (!pagar(eq, rd16(0x1C06 + (tipo - 2) * 2u))) return;
    wr8(j + 6, (uint8_t)tipo);
    f_6120_redibujar_compra(j, eq);
}

// FUN_00005f78
void f_5f78_medico(void) {
    f_72e4_fundido_salida();
    f_9b04_descomprimir_imagen(0x5BE1A);
    uint32_t eq = equipo_actual();
    f_64ee_medias_equipo(eq);
    if (rd8(eq + 0xF) == 0) {
        texto15(texto_relativo(0x1464), 0, 0x3C, 0x1B, 0x118);  // "Ningun jugador lesionado !"
        f_a39c_dibujar_bob(0x11E, 0x86, 0x0803, 0x4822E, 0x78EF6);
        mostrar_y_copiar();
        entrar_pantalla(0x2F18, 0x2150);
        return;
    }
    f_733e_dibujar_bobs(0x2EEE);
    wr16(0x1C38, 0);
    f_61b0_lista_jugadores();
    dinero_en_pantalla(eq);
    mostrar_y_copiar();
    wr16(0x1C22, 0);
    entrar_pantalla(0x2E60, 0x2150);
}

// FUN_0000609a: activar / desactivar el médico
void f_609a_modo_medico(void) {
    f_97a6_clic();
    wr16(0x1C22, (uint16_t)~rd16(0x1C22));
    f_7248_bob_doble(0x2EF0, rd16(0x1C22) ? 0x49C2E : 0x49A2E);
}

// FUN_000060c8: mandar al jugador lesionado al médico
void f_60c8_curar(void) {
    f_97a6_clic();
    uint32_t j = jugador_elegido(), eq = equipo_actual();
    if (!rd16(0x1C22) || rd8(j + 6) != 1) return;
    if (!pagar(eq, rd16(0x1C0C))) return;
    wr8(j + 6, 5);
    f_6120_redibujar_compra(j, eq);
}

// --- Noche libre ---

// FUN_00005d66: redibuja el dinero de la caja
static void f_5d66_dinero_caja(void) {
    dinero_texto(equipo_actual());
    for (int vez = 0; vez < 2; vez++) {
        f_9c84_rellenar(0x0B, 0x90, 3, 0x10);
        texto2(TEXTO_NUM, 0xB0, 0x94, 9, 0);
        if (vez == 0) f_325e_cambiar_pantalla();
    }
}

// FUN_00005aa4
void f_5aa4_noche_libre(void) {
    f_97a6_clic();
    f_9b34_caja(3, 0x40, 0x0E, 0x6C, 0x0A, 9, 0);
    f_733e_dibujar_bobs(0x2E40);
    texto15(texto_relativo(0x1420), 0, 0x48, 0x17, 0x140);
    static const uint16_t x0[3] = { 0x4C, 0x84, 0xBC }, x1[3] = { 0x84, 0xBC, 0xF4 };
    for (int i = 0; i < 3; i++) {
        f_7400_numero_texto(TEXTO_NUM, rd16(0x1C0E + i * 2u), 3);
        texto2(texto_relativo(0x1422), x0[i], 0x7C, 0x17, x1[i]);   // "PRECIO"
        texto2(TEXTO_NUM, (uint16_t)(x0[i] + 0x16), 0x86, 7, 0);
    }
    uint32_t eq = equipo_actual();
    dinero_texto(eq);
    texto2(texto_relativo(0x141A), 0, 0x94, 0x19, 0x130);
    texto2(TEXTO_NUM, 0xB0, 0x94, 9, 0);
    uint8_t elegida = rd8(eq + 0x1B);
    if (elegida) {
        uint32_t a1 = 0x2E42u + (elegida - 1) * 10u;
        f_a39c_dibujar_bob(rd16(a1), rd16(a1 + 2), rd16(a1 + 4), rd32(a1 + 6) + 0x200, 0x78EF6);
    }
    mostrar_caja(0x2E16);
}

// FUN_00005cbe / FUN_00005cf6 / FUN_00005d2e: elegir la noche libre 1, 2 o 3
void f_5cbe_elegir_noche(uint8_t n) {
    f_97a6_clic();
    uint32_t eq = equipo_actual();
    if (rd8(eq + 0x1B)) return;
    if (!pagar(eq, rd16(0x1C0E + (n - 1) * 2u))) return;
    wr8(eq + 0x1B, n);
    static const uint32_t datos[3] = { 0x4A02E, 0x4A42E, 0x4A82E };
    f_7248_bob_doble(0x2E42u + (n - 1) * 10u, datos[n - 1]);
    f_5d66_dinero_caja();
}

// --- Tácticas (+0x1E: bits 0-1 táctica, bit 2 juego duro) ---

// FUN_00005ddc
void f_5ddc_tacticas(void) {
    f_97a6_clic();
    f_9b34_caja(3, 0x40, 0x0E, 0x50, 0x0A, 9, 0);
    texto15(texto_relativo(0x1448), 0, 0x48, 0x17, 0x140);
    f_733e_dibujar_bobs(0x2B10);
    uint32_t eq = equipo_actual();
    uint32_t a1 = 0x2B12u + (rd8(eq + 0x1E) & 3) * 10u;
    f_a39c_dibujar_bob(rd16(a1), rd16(a1 + 2), rd16(a1 + 4), rd32(a1 + 6) + 0x200, 0x78EF6);
    if (rd8(eq + 0x1E) & 4)
        f_a39c_dibujar_bob(rd16(0x2B30), rd16(0x2B32), rd16(0x2B34), 0x522E2, 0x78EF6);
    mostrar_caja(0x2ADC);
}

// FUN_00005e96 / FUN_00005ec4 / FUN_00005efa: elegir táctica 0, 1 o 2
void f_5e96_elegir_tactica(uint8_t t) {
    f_97a6_clic();
    uint32_t eq = equipo_actual();
    uint8_t actual = rd8(eq + 0x1E) & 3;
    if (actual == t) return;
    f_7276_entrada_doble(0x2B12, (uint16_t)(actual + 1));          // FUN_00005f62
    wr8(eq + 0x1E, (uint8_t)((rd8(eq + 0x1E) & 0xFC) | t));
    static const uint32_t datos[3] = { 0x526E2, 0x51AE2, 0x51EE2 };
    f_7248_bob_doble(0x2B12u + t * 10u, datos[t]);
}

// FUN_00005f30: activar / desactivar el juego duro
void f_5f30_juego_duro(void) {
    f_97a6_clic();
    uint32_t eq = equipo_actual();
    uint8_t v = rd8(eq + 0x1E);
    if (v & 4) { wr8(eq + 0x1E, v & ~4); f_7276_entrada_doble(0x2B12, 4); }
    else       { wr8(eq + 0x1E, v | 4);  f_7248_bob_doble(0x2B30, 0x522E2); }
}

// --- Preparación y resultado del partido ---

// FUN_00007108: el jugador con la mayor puntuación de 0x7146 (los empates, el último)
static uint32_t f_7108_mejor(uint32_t a1) {
    uint16_t maximo = 0, mejor = 0;
    for (uint16_t i = 0; i < 10; i++) {
        uint16_t v = rd16(0x7146 + i * 2u);
        if (!(maximo > v)) { maximo = v; mejor = i; }
    }
    wr16(0x7146 + mejor * 2u, 0);
    return a1 + mejor * 0x14u;
}

// FUN_00007014: alineación automática del equipo de la CPU
static void f_7014_alineacion_cpu(void) {
    uint32_t a1 = jugadores_de(equipo_actual());
    for (int i = 0; i < 10; i++) wr8(a1 + i * 0x14 + 5, 0);
    for (int i = 0; i < 10; i++) {
        uint32_t j = a1 + i * 0x14u; uint16_t v = 0;
        if (rd8(j + 6) != 1) v = (uint16_t)((rd8(j) + rd8(j + 1) + rd8(j + 2) + rd8(j + 3) + rd8(j + 4)) / 5);
        wr16(0x7146 + i * 2u, v);
    }
    wr8(f_7108_mejor(a1) + 5, 6);
    wr8(f_7108_mejor(a1) + 5, 5);
    wr8(f_7108_mejor(a1) + 5, 4);
    for (int i = 0; i < 10; i++) {
        uint32_t j = a1 + i * 0x14u; uint16_t v = 0;
        if (rd8(j + 6) != 1 && rd8(j + 5) == 0) v = (uint16_t)((rd8(j) + rd8(j + 1) + rd8(j + 4)) / 3);
        wr16(0x7146 + i * 2u, v);
    }
    wr8(f_7108_mejor(a1) + 5, 3);
    wr8(f_7108_mejor(a1) + 5, 2);
    wr8(f_7108_mejor(a1) + 5, 1);
}

// FUN_00006f84: desgaste antes del partido (titulares -1, suplentes -2, lesionados -4)
static void f_6f84_desgaste(uint32_t eq) {
    uint32_t j = jugadores_de(eq);
    for (int i = 0; i < 10; i++, j += 0x14) {
        uint8_t d = rd8(j + 5) ? 1 : (rd8(j + 6) == 1 ? 4 : 2);
        for (int k = 0; k < 5; k++) wr8(j + k, f_7000_limitar((uint8_t)(rd8(j + k) - d)));
    }
}

// FUN_00006de4: efectos de la noche libre y del entrenamiento, y medias con la moral
static void f_6de4_preparar_equipo(uint32_t eq) {
    uint8_t n = rd8(eq + 0x1B);
    if (n == 1) wr8(eq + 0xE, (uint8_t)(rd8(eq + 0xE) + 6));
    else if (n == 2) wr8(eq + 0xE, (uint8_t)(rd8(eq + 0xE) + 8));
    else if (n == 3) wr8(eq + 0xE, (uint8_t)(rd8(eq + 0xE) + 10));
    wr8(eq + 0x1B, 0);
    wr8(eq + 0xE, f_7000_limitar(rd8(eq + 0xE)));
    uint32_t j = jugadores_de(eq);
    for (int i = 0; i < 10; i++, j += 0x14) {
        if (rd8(j + 6) == 2) {               // pesas
            wr8(j + 4, f_7000_limitar((uint8_t)(rd8(j + 4) + 6)));
            wr8(j + 2, f_7000_limitar((uint8_t)(rd8(j + 2) + 6)));
            wr8(j + 1, f_7000_limitar((uint8_t)(rd8(j + 1) + 6)));
            wr8(j + 6, 0);
        }
        if (rd8(j + 6) == 3) {               // patinaje
            wr8(j + 0, f_7000_limitar((uint8_t)(rd8(j + 0) + 8)));
            wr8(j + 6, 0);
        }
        if (rd8(j + 6) == 4) {               // tiro
            wr8(j + 2, f_7000_limitar((uint8_t)(rd8(j + 2) + 7)));
            wr8(j + 3, f_7000_limitar((uint8_t)(rd8(j + 3) + 7)));
            wr8(j + 6, 0);
        }
        for (int k = 0; k < 5; k++) wr8(j + k, f_7000_limitar(rd8(j + k)));
    }
    f_64ee_medias_equipo(eq);
    uint8_t m = (uint8_t)(rd8(eq + 0xE) >> 4);
    for (int k = 0x12; k <= 0x14; k++) wr8(eq + k, (uint8_t)(rd8(eq + k) + m));
    // (el original calcula aquí un ajuste por táctica, pero no lo guarda)
    for (int k = 0x12; k <= 0x14; k++) wr8(eq + k, f_7000_limitar(rd8(eq + k)));
}

// FUN_00006bec: goles que marca el equipo a0 al equipo a1 en un tiempo (15 ocasiones)
static uint16_t f_6bec_goles(uint32_t a0, uint32_t a1) {
    uint16_t ataque = (uint16_t)((rd8(a0 + 0x14) << 8) / 100);
    uint16_t defensa = (uint16_t)((rd8(a1 + 0x13) << 8) / 100);
    uint16_t portero = (uint16_t)((rd8(a1 + 0x12) << 8) / 100);
    uint16_t goles = 0;
    for (int i = 0; i < 15; i++) {
        if (((f_747e_aleatorio() >> 16) & 0xFF) >= ataque) continue;
        if ((f_747e_aleatorio() & 0xFF) < defensa) continue;
        if (((f_747e_aleatorio() >> 16) & 0xFF) >= ataque) continue;
        if ((f_747e_aleatorio() & 0xFF) < portero) continue;
        goles++;
    }
    return goles;
}

// FUN_00006ae0: marcador (local en x=0xDC, visitante en x=0x5A)
static void f_6ae0_marcador(uint16_t d1, uint16_t d2) {
    f_7400_numero_texto(TEXTO_NUM, d1, 2);
    texto15(TEXTO_NUM, 0xDC, rd16(0x1C26), 0x0E, 0);
    f_7400_numero_texto(TEXTO_NUM, d2, 2);
    texto15(TEXTO_NUM, 0x5A, rd16(0x1C26), 0x0E, 0);
}

// FUN_00006a8a: un tiempo: título, goles y marcador acumulado
static void f_6a8a_tiempo(uint32_t titulo, uint16_t *d1, uint16_t *d2) {
    texto15(texto_relativo(titulo), 0, rd16(0x1C26), 0x1E, 0x140);
    uint32_t a = rd32(0x7C7EE), b = rd32(0x7C7F2);
    uint16_t gb = f_6bec_goles(b, a);
    uint16_t ga = f_6bec_goles(a, b);
    *d1 = (uint16_t)(*d1 + ga);
    *d2 = (uint16_t)(*d2 + gb);
    f_6ae0_marcador(*d1, *d2);
}

static void esperar_frames(uint16_t n) {
    wr16(CONTADOR_FRAMES, 0);
    while (rd16(CONTADOR_FRAMES) < n) esperar_vblank();
}

// FUN_00006d44: quien estaba en el médico vuelve a estar disponible
static void f_6d44_alta_medico(uint32_t j) {
    for (int i = 0; i < 10; i++, j += 0x14) if (rd8(j + 6) == 5) wr8(j + 6, 0);
}

// FUN_00006d66: lesión al azar de un titular (siempre con juego duro; si no, al 50%)
static void f_6d66_lesion(uint32_t eq) {
    if (rd8(eq + 0xF) >= 3) return;
    if (!(rd8(eq + 0x1E) & 4)) {
        uint16_t r = (uint16_t)f_747e_aleatorio();
        if ((uint16_t)((r >> 8) | (r << 8)) & 1) return;
    }
    uint8_t puesto;
    do puesto = (uint8_t)(f_747e_aleatorio() & 7); while (puesto >= 6);
    puesto++;
    uint32_t base = jugadores_de(eq), j = base;
    int i;
    for (i = 0; i < 10 && rd8(j + 5) != puesto; i++) j += 0x14;
    wr8(j + 6, 1);
    uint8_t p = rd8(j + 5);
    wr8(j + 5, 0);
    j = base;
    for (i = 0; i < 10; i++, j += 0x14)
        if (rd8(j + 5) == 0 && rd8(j + 6) != 1) break;
    wr8(j + 5, p);
}

// FUN_00006c5e: resultado en la clasificación (+0x15 puntos, +0x16/+0x17 goles,
// +0x18 ganados, +0x19 empatados, +0x1A perdidos, +0xE moral)
static void f_6c5e_apuntar_resultado(uint16_t d1, uint16_t d2) {
    uint32_t a = rd32(0x7C7EE), b = rd32(0x7C7F2);
    f_6d44_alta_medico(jugadores_de(a));
    f_6d44_alta_medico(jugadores_de(b));
#define SUMA(e, k, v) wr8((e) + (k), (uint8_t)(rd8((e) + (k)) + (v)))
    if (d1 == d2) {
        SUMA(a, 0x15, 1); SUMA(b, 0x15, 1); SUMA(a, 0x19, 1); SUMA(b, 0x19, 1);
        SUMA(a, 0x16, d1); SUMA(b, 0x16, d2); SUMA(b, 0x17, d1); SUMA(a, 0x17, d2);
    } else {
        uint32_t gana = d2 < d1 ? a : b, pierde = d2 < d1 ? b : a;
        uint16_t gg = d2 < d1 ? d1 : d2, gp = d2 < d1 ? d2 : d1;
        SUMA(gana, 0x15, 2); SUMA(gana, 0x18, 1); SUMA(gana, 0x16, gg); SUMA(gana, 0x17, gp);
        SUMA(pierde, 0x1A, 1); SUMA(pierde, 0x16, gp); SUMA(pierde, 0x17, gg);
        SUMA(gana, 0xE, 6);
        if (rd8(pierde + 0xE) >= 8) SUMA(pierde, 0xE, -8);
    }
#undef SUMA
    wr8(a + 0xE, f_7000_limitar(rd8(a + 0xE)));
    wr8(b + 0xE, f_7000_limitar(rd8(b + 0xE)));
    f_6d66_lesion(a);
    f_6d66_lesion(b);
}

// FUN_000067f2: partido simulado del modo entrenador
static void f_67f2_partido_simulado(void) {
    f_72e4_fundido_salida();
    wr8(0x1C80, 0xFF);
    f_9b04_descomprimir_imagen(0x5BA42);
    uint32_t a = rd32(0x7C7EE), b = rd32(0x7C7F2);
    uint8_t ronda = rd8(0x7C7FF);
    uint32_t titulo;
    if (ronda < 3) titulo = texto_relativo(0x149E) + rd8(a + 0x1C) * 10u;   // "Grupo   X"
    else titulo = 0x149Eu + (int16_t)rd16(0x149E + (ronda - 2) * 2u);
    texto15(titulo, 0, 0, 0x1D, 0x140);
    f_a39c_dibujar_bob(0x40, 0x14, 0x1005, 0x2493Eu + ((b - EQUIPOS) << 6), 0x78EF6);
    f_a39c_dibujar_bob(0xC0, 0x14, 0x1005, 0x2493Eu + ((a - EQUIPOS) << 6), 0x78EF6);
    texto2(0x7CBD0u + (int16_t)rd16(b + 6), 0x30, 0x56, 0x1D, 0x90);
    texto2(0x7CBD0u + (int16_t)rd16(a + 6), 0xB0, 0x56, 0x1D, 0x110);
    f_733e_dibujar_bobs(0x25E4);
    mostrar_y_copiar();
    wr32(0x1C76, 0x1D4A);
    f_7302_fundido_entrada();
    f_99ec_puntero_sprite0();
    uint16_t d1 = 0, d2 = 0;
    static const uint16_t ys[3] = { 0x6E, 0x82, 0x96 };
    for (int t = 0; t < 3; t++) {
        wr16(0x1C26, ys[t]);
        f_6a8a_tiempo(0x145Cu + t * 2u, &d1, &d2);
        mostrar_y_copiar();
        if (t < 2) esperar_frames(0xC8);
    }
    if (ronda >= 3 && d1 == d2) {            // eliminatoria empatada: tiempo adicional
        wr16(0x1C26, 0xAA);
        texto15(texto_relativo(0x1462), 0, 0xAA, 0x1E, 0x140);
        uint16_t r = (uint16_t)f_747e_aleatorio();
        r = (uint16_t)((r >> 6) | (r << 10));
        if (r & 2) d1++; else d2++;
        f_6ae0_marcador(d1, d2);
        esperar_frames(0xFA);
        mostrar_y_copiar();
    }
    uint32_t res = 0x7C7A2u + rd16(0x7C7EC) * 4u;
    wr16(res, d1); wr16(res + 2, d2);
    f_6c5e_apuntar_resultado(d1, d2);
    esperar_frames(0xFA);
    f_9a0c_preparar_puntero();
    wr8(0x1C80, 0);
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x25FA);
    wr32(0x1C68, 0x2150);
}

// FUN_00006614: prepara el partido jugado (modo 0) para el motor
static void f_6614_preparar_partido(void) {
    for (int k = 0; k < 2; k++) {
        uint32_t eq = rd32(k ? 0x7C7F2 : 0x7C7EE);
        uint32_t a1 = k ? 0x7C60C : 0x7C600;
        uint32_t nombre = 0x19E2u + (int16_t)rd16(eq);          // FUN_000066aa
        uint8_t c;
        while ((c = rd8(nombre++)) != 0xFF) wr8(a1++, c);
        wr8(a1, 0);
        uint32_t c1 = k ? 0x7C72E : 0x7C726, c2 = k ? 0x7C6A6 : 0x7C626;   // FUN_000066c4
        uint32_t t = 0x1F32u + (int16_t)rd16(eq + 2);
        uint16_t desp = rd16(t);
        wr16(c1, 0);
        for (int i = 1; i < 4; i++) wr16(c1 + i * 2u, rd16(t + i * 2u));
        for (int i = 0; i < 0x40; i++) wr16(c2 + i * 2u, rd16(0x508E2u + desp + i * 2u));
    }
    wr16(0x7C618, rd16(0x1D00 + rd8(0x7C801) * 2u));
    wr8(0x7C736, 0); wr8(0x7C737, 0);
    wr8(0x7C61A, 0xFF);
    if (!(rd8(0x7C7F8) & 1)) wr8(0x7C736, 0xFF);
    if (!(rd8(0x7C7F8) & 2)) wr8(0x7C737, 0xFF);
}

// FUN_0000674c: ">>": jugar el partido
void f_674c_jugar(void) {
    wr16(0x7C7FA, (uint16_t)(rd16(0x7C7FA) + 1));
    f_6f84_desgaste(equipo_actual());
    uint32_t j = jugadores_de(equipo_actual());
    int titulares = 0;
    for (int i = 0; i < 10; i++) if (rd8(j + i * 0x14 + 5)) titulares++;
    if (titulares != 6) return;                          // faltan jugadores en la alineación
    if (rd16(0x7C7F6) != 2) {
        wr16(0x7C7F6, 2);
        wr32(0x1C32, rd32(0x7C7F2));
        if (!(rd8(0x7C7F8) & 2)) { f_561e_menu_previo(); return; }   // el rival también es humano
        f_7014_alineacion_cpu();
    }
    f_6de4_preparar_equipo(rd32(0x7C7EE));
    f_6de4_preparar_equipo(rd32(0x7C7F2));
    if (rd8(MODO_OPCIONES)) { f_67f2_partido_simulado(); return; }
    f_6614_preparar_partido();
    jugar_y_volver();
}

// ===========================================================================
// Fin de jornada (FUN_00003e68) y paso de ronda (FUN_00003f70)
// Ronda 0x7C7FF: 0-2 grupos, 3 octavos, 4 cuartos, 5 semifinales, 6 final, 7 campeón
// ===========================================================================

// FUN_00006b3e: partido simulado sin pantalla (en eliminatorias se repite si hay empate)
static void f_6b3e_simular(uint16_t *r1, uint16_t *r2) {
    uint32_t a = rd32(0x7C7EE), b = rd32(0x7C7F2);
    uint16_t d6 = 0, d1, d2;
    for (;;) {
        d1 = 0; d2 = 0;
        for (int t = 0; t < 3; t++) {
            uint16_t gb = f_6bec_goles(b, a);
            uint16_t ga = f_6bec_goles(a, b);
            d1 = (uint16_t)(d1 + ga); d2 = (uint16_t)(d2 + gb);
        }
        if (rd8(0x7C7FF) < 3 || d1 != d2) break;
        if (++d6 >= 100) {
            if (f_747e_aleatorio() & 1) d2++; else d1++;
            break;
        }
    }
    *r1 = d1; *r2 = d2;
}

// FUN_0000715a: juega los partidos entre equipos de la CPU de la jornada
static void f_715a_partidos_cpu(void) {
    uint32_t p = 0x7C7D4, res = 0x7C7A2;
    for (int16_t n = (int16_t)rd16(0x7C7D2); n != -1; n--, p += 2, res += 4) {
        uint8_t a = rd8(p), b = rd8(p + 1);
        int humano = 0;
        for (int i = 0; i < 4; i++) {
            uint16_t e = rd16(EQUIPOS_ELEGIDOS + i * 2);
            if (e == a || e == b) humano = 1;
        }
        if (humano) continue;
        wr32(0x7C7EE, EQUIPOS + (uint32_t)(uint16_t)((a - 1) << 5));
        wr32(0x7C7F2, EQUIPOS + (uint32_t)(uint16_t)((b - 1) << 5));
        wr32(0x1C32, rd32(0x7C7EE)); f_7014_alineacion_cpu();
        wr32(0x1C32, rd32(0x7C7F2)); f_7014_alineacion_cpu();
        f_6de4_preparar_equipo(rd32(0x7C7EE));
        f_6de4_preparar_equipo(rd32(0x7C7F2));
        uint16_t d1, d2;
        f_6b3e_simular(&d1, &d2);
        f_6c5e_apuntar_resultado(d1, d2);
        wr16(res, d1); wr16(res + 2, d2);
    }
}

// FUN_00009694: número de hasta dos cifras (sin cero a la izquierda)
static void f_9694_numero(uint16_t x, uint16_t y, uint8_t color, uint16_t valor) {
    uint32_t a3 = f_9312_direccion(rd32(PANTALLA_DIBUJO), x, y);
    uint16_t decenas = (uint16_t)((valor / 10) & 0xF), unidades = (uint16_t)(valor % 10);
    if (decenas) letra(a3, 0x216EEu + (uint16_t)((decenas + 0x10) << 4), 8, color);
    letra(a3 + 1, 0x216EEu + (uint16_t)(((unidades & 0xF) + 0x10) << 4), 8, color);
}

void f_3e68_fin_de_jornada(void) {
    f_97a6_clic();
    wr16(0x7C7FA, 0);
    wr32(0x7C79E, 0);
    f_715a_partidos_cpu();
    f_9b04_descomprimir_imagen(0x5D0A2);
    texto15(texto_relativo(0x1424), 0, 8, 0xDD, 0x140);       // "RESULTADOS"
    uint32_t p = 0x7C7D4, res = 0x7C7A2;
    uint16_t n = rd16(0x7C7D2);
    uint16_t x = 4, y = (uint16_t)(0x28 + 9 * ((uint16_t)(0x0B - n) >> 1));   // FUN_00007236
    for (int16_t k = (int16_t)n; k != -1; k--, p += 2, res += 4, y += 0x0C) {
        uint32_t nb = nombre_equipo(rd8(p + 1));
        uint16_t lon = f_7224_longitud(nb);
        x = (uint16_t)(x + 0x0C - lon);
        f_94d6_texto8(nb, x, y, 0x0D);
        x = (uint16_t)(x + 1 + lon);
        f_9694_numero(x, y, 0x0D, rd16(res + 2));
        x += 4;
        f_9694_numero(x, y, 0x0D, rd16(res));
        x += 4;
        f_94d6_texto8(nombre_equipo(rd8(p)), x, y, 0x0D);
        x -= 0x15;
    }
    mostrar_y_copiar();
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x25D8);
    wr32(0x1C68, 0x2150);
    wr32(0x1C76, 0x1DAA);
    f_7302_fundido_entrada();
}

// FUN_00005426: copia los grupos a 0x7C776 y los ordena por puntos
static void f_5426_ordenar_por_puntos(void) {
    for (int i = 0; i < 24; i++) wr8(0x7C776 + i, rd8(GRUPOS + i));
    int cambios;
    do {
        cambios = 0;
        for (uint32_t a6 = 0x7C776; a6 < 0x7C776 + 24; a6++) {   // (compara también con 0x7C78E)
            uint8_t e0 = rd8(a6), e1 = rd8(a6 + 1);
            int8_t p0 = (int8_t)rd8(EQUIPOS + (uint32_t)(uint16_t)((e0 - 1) << 5) + 0x15);
            int8_t p1 = (int8_t)rd8(EQUIPOS + (uint32_t)(uint16_t)((e1 - 1) << 5) + 0x15);
            if (p1 > p0) { cambios++; wr8(a6, e1); wr8(a6 + 1, e0); }
        }
    } while (cambios);
}

// FUN_000053a0: clasificados de los grupos: los 2 primeros de cada grupo y los 4 mejores terceros
static void f_53a0_clasificados_grupos(void) {
    for (int i = 0; i < 24; i++) {               // guarda los puntos de la fase de grupos
        uint32_t e = EQUIPOS + (uint32_t)(uint16_t)((rd8(0x7C776 + i) - 1) << 5);
        wr8(e + 0x1D, rd8(e + 0x15));
    }
    uint32_t a0 = 0x7C776, a1 = 0x7C78E;
    for (int g = 0; g < 6; g++, a0 += 4) {
        for (int k = 0; k < 2; k++) {
            uint8_t eq = rd8(a0 + k);
            wr8(a1++, eq);
            wr8(EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5) + 0x15, 0);
        }
    }
    f_5426_ordenar_por_puntos();
    for (int i = 0; i < 4; i++) wr8(a1++, rd8(0x7C776 + i));
    for (int i = 0; i < 16; i++) wr8(GRUPOS + i, rd8(0x7C78E + i));
}

// FUN_00005480: ganadores de la ronda (eliminatorias) a 0x7C75E
static void f_5480_ganadores(void) {
    uint32_t res = 0x7C7A2, p = 0x7C7D4, g = GRUPOS;
    for (int16_t n = (int16_t)rd16(0x7C7D2); n != -1; n--, p += 2, res += 4) {
        uint16_t ga = rd16(res), gb = rd16(res + 2);
        wr8(g++, gb >= ga ? rd8(p + 1) : rd8(p));
    }
}

// FUN_00009a9c: borra una pantalla entera
void f_9a9c_borrar_pantalla(uint32_t a0) {
    for (uint32_t i = 0; i < 0x7D00; i++) wr8(a0 + i, 0);
}

// FUN_00008cec: fin del pase de clasificados
static void f_8cec_fin_pase(void) {
    f_72e4_fundido_salida();
    wr32(0x1C76, 0x1D0A);
    wr16(COPPER_LIST + 0x66, 0xF4C1);       // DIWSTOP normal
    wr16(0xA90A, 0xBB);
}

// FUN_00008e06 / FUN_00008ea6: mete por abajo una línea del escudo, o una línea vacía
static void linea_escudo(uint32_t a0, int vacia) {
    uint32_t a1 = rd32(PANTALLA_DIBUJO) + 0x1F20 + (rd8(0x7C7FF) == 3 ? 0 : 8);
    for (int p = 0; p < 4; p++, a1 += 0x1F40, a0 += 0x200)
        for (int k = 0; k < 8; k++) wr8(a1 + k, vacia ? 0 : rd8(a0 + k));
}

static void comprobar_clic(void) {
    uint8_t b = rd8(0xA912);
    if (b && b != rd8(0xA914)) f_348c_comprobar_zonas();
    wr8(0xA914, rd8(0xA912));
}

// FUN_00008d10: sube la zona central una línea y mete otra abajo, d7+1 veces
static uint32_t f_8d10_subir(uint32_t a0, int16_t d7) {
    do {
        uint32_t d = rd32(PANTALLA_DIBUJO) + 0x328, s = rd32(PANTALLA_VISIBLE) + 0x350;
        blt.con0 = 0x09F0; blt.con1 = 0; blt.amod = 0x14; blt.dmod = 0x14;
        blt.afwm = 0xFFFF; blt.alwm = 0xFFFF;
        for (int p = 0; p < 4; p++, d += 0x1F40, s += 0x1F40) {
            blt.dpt = d; blt.apt = s;
            blitter_size(0x2CCA);
        }
        linea_escudo(a0, !rd8(0x8ED0));
        f_325e_cambiar_pantalla();
        comprobar_clic();
        if (rd8(0x8ED1)) return a0;
        a0 += 8;
    } while (--d7 != -1);
    return a0;
}

// FUN_00008b00: pase de los equipos clasificados
static void f_8b00_pase_clasificados(void) {
    f_72e4_fundido_salida();
    wr16(COPPER_LIST + 0x66, 0xE4C1);       // DIWSTOP: recorta las 16 líneas de abajo
    wr16(0xA90A, 0xAB);
    f_9a9c_borrar_pantalla(rd32(PANTALLA_DIBUJO));
    f_9a9c_borrar_pantalla(rd32(PANTALLA_VISIBLE));
    f_733e_dibujar_bobs(0x2606);
    texto15(texto_relativo(0x143A + (rd8(0x7C7FF) - 3) * 2u), 0, 0, 0x15, 0x140);
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr32(0x1C76, 0x1D4A);
    f_7302_fundido_entrada();
    wr32(0x1C64, 0x2612);
    wr32(0x1C68, 0x2150);
    wr16(0x8ED2, 0);
    wr8(0x8ED1, 0);
    for (;;) {
        for (int par = 0; par < 2; par++) {
            wr8(0x8ED0, 0xFF);
            uint32_t a0 = rd32(0x8ED4 + rd16(0x8ED2) * 4u);
            if (a0 == 0xFFFFFFFFu) { f_8cec_fin_pase(); return; }
            uint32_t textos = 0x8F18u + rd16(0x8ED2) * 8u;
            a0 = f_8d10_subir(a0, 0x1F);
            if (rd8(0x8ED1)) { f_8cec_fin_pase(); return; }
            texto_dibujar(rd32(textos), rd32(PANTALLA_VISIBLE), FUENTE_15PX, 0x96, 0xB8, 4, 0);
            a0 = f_8d10_subir(a0, 0x13);
            if (rd8(0x8ED1)) { f_8cec_fin_pase(); return; }
            texto_dibujar(rd32(textos + 4), rd32(PANTALLA_VISIBLE), FUENTE_15PX, 0x96, 0xB8, 4, 0);
            a0 = f_8d10_subir(a0, 0x0B);
            if (rd8(0x8ED1)) { f_8cec_fin_pase(); return; }
            wr8(0x8ED0, 0);
            f_8d10_subir(a0, 0x17);
            if (rd8(0x8ED1)) { f_8cec_fin_pase(); return; }
            wr16(0x8ED2, (uint16_t)(rd16(0x8ED2) + 1));
        }
        wr16(CONTADOR_FRAMES, 0);            // pausa de 2 segundos entre partidos
        do {
            esperar_vblank();
            comprobar_clic();
            if (rd8(0x8ED1)) { f_8cec_fin_pase(); return; }
        } while (rd16(CONTADOR_FRAMES) < 0x64);
    }
}

// FUN_0000410c: un equipo humano queda eliminado: su balance
static void f_410c_eliminado(uint16_t equipo) {
    f_97a6_clic();
    f_72e4_fundido_salida();
    f_9b04_descomprimir_imagen(0x611C6);
    uint32_t e = EQUIPOS + (uint32_t)(uint16_t)((equipo - 1) << 5);
    texto15(0x19E2u + (int16_t)rd16(e), 0xA0, 0x32, 0x14, 0x140);
    texto15(texto_relativo(0x1426), 0xA0, 0x46, 0x14, 0x140);
    static const uint16_t tabla[3] = { 0x1456, 0x1458, 0x145A }, campo[3] = { 0x18, 0x1A, 0x19 }, ys[3] = { 0x64, 0x78, 0x8C };
    for (int i = 0; i < 3; i++) {
        f_7400_numero_texto(TEXTO_NUM, rd8(e + campo[i]), 2);
        texto15(texto_relativo(tabla[i]), 0xA0, ys[i], 4, 0);
        texto15(TEXTO_NUM, 0xA0 + 0x78, ys[i], 4, 0);
    }
    mostrar_y_copiar();
    wr32(0x1C76, 0x1DCA);
    f_7302_fundido_entrada();
    wr16(CONTADOR_FRAMES, 0);                // hasta un clic o 6 segundos
    for (;;) {
        uint8_t b = rd8(0xA912);
        if (b && b != rd8(0xA914)) break;
        wr8(0xA914, rd8(0xA912));
        if (rd16(CONTADOR_FRAMES) >= 0x12C) break;
        esperar_vblank();
    }
}

// FUN_00004102: campeón: la secuencia final y vuelta al menú
static void f_4102_campeon(void) {
    campeon_secuencia();                         // FUN_00007bee (campeon.c)
    f_4328_reiniciar_y_menu();
}

void f_3f70_siguiente_ronda(void) {
    uint8_t ronda = (uint8_t)(rd8(0x7C7FF) + 1);
    wr8(0x7C7FF, ronda);
    if (ronda < 3) { f_3da6_pantalla_liga(); return; }
    if (ronda == 3) { f_527e_clasificacion(); f_53a0_clasificados_grupos(); }
    else f_5480_ganadores();
    f_5182_calendario();
    if (ronda != 7) {
        uint32_t a0 = 0x8ED4, a6 = 0x8F18, a1 = 0x7C7D4;
        int16_t n = (int16_t)(rd16(0x7C7D2) * 2 + 1);
        for (; n != -1; n--) {
            uint8_t eq = rd8(a1++);
            uint32_t e = EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5);
            uint32_t t1 = 0x1BD0, t2 = 0x1BD0;
            if (ronda < 4) {
                t1 = texto_relativo(0x1484 + rd8(e + 0x1C) * 2u);   // "Grupo   X"
                t2 = texto_relativo(0x1490 + rd8(e + 0x1D) * 2u);   // "Puntos   N"
            }
            wr32(a6, t1); wr32(a6 + 4, t2); a6 += 8;
            wr32(a0, 0x2493Eu + ((uint32_t)(uint16_t)((eq - 1) << 5) << 6)); a0 += 4;
        }
        wr32(a0, 0xFFFFFFFFu);
        f_8b00_pase_clasificados();
    }
    // los humanos que siguen cobran 500; los eliminados salen de la lista
    for (int i = 0; i < 4; i++) wr16(0x1C1A + i * 2u, rd16(EQUIPOS_ELEGIDOS + i * 2u));
    for (int16_t d6 = 3; d6 >= 0; d6--) {
        uint16_t eq = rd16(0x1C1A + d6 * 2u);
        if (!eq) continue;
        int sigue = 0;
        uint32_t p = 0x7C7D4;
        for (int16_t n = (int16_t)rd16(0x7C7D2); n != -1 && !sigue; n--, p += 2)
            if (rd8(p) == (uint8_t)eq || rd8(p + 1) == (uint8_t)eq) sigue = 1;
        if (sigue) {
            uint32_t e = EQUIPOS + (uint32_t)(uint16_t)((eq - 1) << 5);
            wr16(e + 0xC, (uint16_t)(rd16(e + 0xC) + 0x1F4));
            continue;
        }
        f_410c_eliminado(eq);
        wr16(NUM_ELEGIDOS, (uint16_t)(rd16(NUM_ELEGIDOS) - 1));
        uint32_t a1 = EQUIPOS_ELEGIDOS;
        switch (d6) {                            // (el original borra mal el caso 1: lo copia tal cual)
        case 0: wr16(a1, rd16(a1 + 2)); wr16(a1 + 2, rd16(a1 + 4)); wr16(a1 + 4, rd16(a1 + 6)); wr16(a1 + 6, 0); break;
        case 1: wr16(a1 + 2, rd16(a1 + 4)); wr16(a1 + 4, rd16(a1 + 6)); wr16(0x1C1A + 2 + 6, 0); break;
        case 2: wr16(a1 + 4, rd16(a1 + 6)); wr16(a1 + 6, 0); break;
        case 3: wr16(a1 + 6, 0); break;
        }
    }
    if (rd8(0x7C7FF) == 7 && rd16(EQUIPOS_ELEGIDOS)) { f_4102_campeon(); return; }
    f_3da6_pantalla_liga();
}
