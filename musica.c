// Música del menú: reproductor de módulos del original (0xBB72 y sus tres fases en
// 0xBCF0 / 0xBDB4 / 0xBDDA), traducido del 68000 en musica.inc (herramientas/traductor.py).
// En el Amiga lo dispara el temporizador B del CIA-A desde la interrupción de nivel 2:
// cada vez carga el temporizador con la espera de la tabla 0xBBCA y ejecuta una fase
// (nota nueva, encender el DMA, poner la repetición). Aquí se cuentan los ciclos del CIA
// (709379 Hz) que pasan en cada frame y se ejecutan las fases que tocan.
#include <stdio.h>
#include "amiga.h"
#include "audio.h"
#include "musica.h"

static uint32_t D[8], A[8];
static int fX, fN, fZ, fV, fC;

static int es_custom(uint32_t a) { return (a & 0xFFF000u) == 0xDFF000u; }
static uint8_t m_rd8(uint32_t a) {
    a &= 0xFFFFFF;
    if (es_custom(a) || (a & 0xFF0000u) == 0xBF0000u) return 0;
    return rd8(a);
}
static uint16_t m_rd16(uint32_t a) {
    a &= 0xFFFFFF;
    if (es_custom(a) || (a & 0xFF0000u) == 0xBF0000u) return 0;
    return rd16(a);
}
static uint32_t m_rd32(uint32_t a) { return ((uint32_t)m_rd16(a) << 16) | m_rd16(a + 2); }
static void m_wr16(uint32_t a, uint16_t v) {
    a &= 0xFFFFFF;
    if (es_custom(a)) { audio_wr16(a, v); return; }
    if ((a & 0xFF0000u) == 0xBF0000u) return;
    wr16(a, v);
}
static void m_wr8(uint32_t a, uint8_t v) {
    a &= 0xFFFFFF;
    if (es_custom(a)) { audio_wr16(a & ~1u, (uint16_t)(v << 8 | v)); return; }
    if ((a & 0xFF0000u) == 0xBF0000u) return;
    wr8(a, v);
}
static void m_wr32(uint32_t a, uint32_t v) { m_wr16(a, (uint16_t)(v >> 16)); m_wr16(a + 2, (uint16_t)v); }
__attribute__((unused)) static void m_trap(int n) { (void)n; }

#include "musica.inc"

#define CIA_POR_FRAME 14187.58          // 709379 Hz / 50

static double espera;                   // ciclos del CIA hasta la próxima interrupción

void musica_vblank(void) {
    uint32_t pila = A[7];
    A[7] = 0x7B800;                     // pila propia en RAM libre (no la comparte con campeon.c)
    espera -= CIA_POR_FRAME;
    while (espera <= 0) {
        uint16_t d1 = rd16(0xBBC8);
        if (d1 > 8) d1 = 0;
        uint16_t t = (uint16_t)rd32(0xBBCA + d1);   // byte bajo y alto del temporizador
        if (!rd8(0xC7AD)) {
            if (d1 == 0) m_bcf0();
            else if (d1 == 4) m_bdb4();
            else m_bdda();
        }
        d1 = (uint16_t)(d1 + 4);
        if (d1 >= 0xC) d1 = 0;
        wr16(0xBBC8, d1);
        espera += t ? t : 0x10000;
    }
    A[7] = pila;
}
