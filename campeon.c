// Secuencia de campeón de la liga (FUN_00007bee), traducida del 68000 en campeon.inc
// (herramientas/traductor.py, raíz 7bee, envueltas en envueltas_campeon.txt).
// Carga del disco la pantalla del trofeo con los datos del equipo y, en el nivel más
// difícil, la imagen final con los créditos que suben. Las funciones que ya estaban
// portadas a mano (fundidos, textos, descompresor, disco) se llaman como h_XXXX.
#include <stdio.h>
#include "amiga.h"
#include "blitter.h"
#include "audio.h"
#include "disco.h"
#include "texto.h"
#include "juego.h"
#include "campeon.h"

static uint32_t D[8], A[8];
static int fX, fN, fZ, fV, fC;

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
    default: audio_wr16(r, v); break;
    }
}
static int es_custom(uint32_t a) { return (a & 0xFFF000u) == 0xDFF000u; }
static int es_cia(uint32_t a) { return (a & 0xFF0000u) == 0xBF0000u; }

// Esperas activas: el contador de frames (0xAD26) y los botones (0xABD6) los cambia la
// interrupción; cada lectura deja pasar un frame
static void m_espera(uint32_t a) {
    a &= 0xFFFFFE;
    if (a == CONTADOR_FRAMES || a == 0xABD6) esperar_vblank();
}
static uint8_t m_rd8(uint32_t a) {
    a &= 0xFFFFFF;
    if (es_custom(a)) return 0;                  // DMACONR: el blitter nunca está ocupado
    if (es_cia(a)) return 0xFF;
    m_espera(a);
    return rd8(a);
}
static uint16_t m_rd16(uint32_t a) {
    a &= 0xFFFFFF;
    if (es_custom(a)) return 0;
    if (es_cia(a)) return 0xFFFF;
    m_espera(a);
    return rd16(a);
}
static uint32_t m_rd32(uint32_t a) { return ((uint32_t)m_rd16(a) << 16) | m_rd16(a + 2); }
__attribute__((unused)) static void m_wr8(uint32_t a, uint8_t v) {
    a &= 0xFFFFFF;
    if (es_custom(a)) { custom_wr16(a & ~1u, (uint16_t)(v << 8 | v)); return; }
    if (es_cia(a)) return;
    wr8(a, v);
}
static void m_wr16(uint32_t a, uint16_t v) {
    a &= 0xFFFFFF;
    if (es_custom(a)) { custom_wr16(a, v); return; }
    if (es_cia(a)) return;
    wr16(a, v);
}
static void m_wr32(uint32_t a, uint32_t v) { m_wr16(a, (uint16_t)(v >> 16)); m_wr16(a + 2, (uint16_t)v); }
__attribute__((unused)) static void m_trap(int n) { (void)n; }

// Envolturas de lo ya portado (mismos registros que el original)
static void h_adb4(void) {                       // cargar del disco: D0 destino, D1 bytes, D2 sector
    int ok = disco_leer(D[0], D[1], D[2] & 0xFFFF) == 0;
    D[0] = ok ? 0 : 0xFFFFFFFFu;
    fN = !ok; fZ = ok;
}
static void h_ae4c(void) { D[0] = 0; fZ = 1; fN = 0; }   // comprobar el disco: solo hay uno
static void h_9078(void) {
    texto_dibujar(A[0], A[1], A[2], (int16_t)D[0], (int16_t)D[1], (uint16_t)D[2], (int16_t)D[4]);
}
static void h_9830(void) { f_9830_poner_pantalla(D[0]); }
static void h_99ec(void) { f_99ec_puntero_sprite0(); }
static void h_9a9c(void) { f_9a9c_borrar_pantalla(A[0]); }
static void h_a1e6(void) { f_a1e6_fundido(A[0], A[1], (uint16_t)D[7], A[2]); }
static void h_72e4(void) { f_72e4_fundido_salida(); }
static void h_7302(void) { f_7302_fundido_entrada(); }
static void h_7582(void) { int r = f_7582_bytekiller(A[0], A[1]); D[0] = (uint32_t)r; fZ = r == 0; fN = r < 0; }
static void h_7400(void) { f_7400_numero_texto(A[0], (uint16_t)D[0], (uint16_t)D[7]); }
static void h_7458(void) { f_7458_quitar_ceros(A[0], (int16_t)D[7]); }

#include "campeon.inc"

void campeon_secuencia(void) {
    uint32_t pila = A[7];
    A[7] = 0x7BC00;                              // RAM libre en el menú (la del partido)
    m_7bee();
    A[7] = pila;
}
