// Emulación de Paula: cada canal lee palabras (2 muestras de 8 bits con signo) de la
// memoria chip desde AUDxLC, AUDxLEN palabras, a la velocidad que marca AUDxPER, y al
// acabar vuelve a empezar desde lo que haya entonces en AUDxLC/AUDxLEN (así el juego
// encadena los sonidos). Los canales 0 y 3 van a la izquierda, 1 y 2 a la derecha.
#include "audio.h"
#include "amiga.h"
#include <stdio.h>

#define RELOJ_PAULA 3546895.0           // PAL

typedef struct {
    uint32_t lc;            // registros (los que escribe el juego)
    uint16_t len, per, vol;
    int      activo;        // DMA del canal encendido
    uint32_t ptr;           // estado interno del DMA
    uint32_t quedan;        // palabras que faltan
    int      byte;          // 0 = byte alto de la palabra actual, 1 = bajo
    double   fase;          // fracción de muestra avanzada
    int8_t   muestra;
} Canal;

static Canal canal[4];
static uint16_t dmacon = 0x200;     // DMAEN ya lo deja encendido el sistema al arrancar

static void recargar(Canal* c) {
    c->ptr = c->lc;
    c->quedan = c->len ? c->len : 0x10000;
    c->byte = 0;
}
static void arrancar(Canal* c) { recargar(c); c->fase = 0; c->muestra = 0; }

void audio_wr16(uint32_t reg, uint16_t v) {
    reg &= 0x1FE;
#ifdef AUDIO_TRAZA
    if (reg == 0x96 || (reg & 0xF) <= 2) printf("audio %03X=%04X\n", reg, v);
#endif
    if (reg == 0x96) {                                     // DMACON
        uint16_t antes = dmacon;
        if (v & 0x8000) dmacon |= v & 0x7FFF; else dmacon &= ~v;
        for (int i = 0; i < 4; i++) {
            int on = (dmacon & 0x200) && (dmacon & (1 << i));
            int estaba = (antes & 0x200) && (antes & (1 << i));
            if (on && !estaba) arrancar(&canal[i]);
            canal[i].activo = on;
        }
        return;
    }
    if (reg < 0xA0 || reg >= 0xE0) return;
    Canal* c = &canal[(reg - 0xA0) >> 4];
    switch (reg & 0xF) {
    case 0x0: c->lc = (c->lc & 0xFFFF) | ((uint32_t)v << 16); break;   // AUDxLCH
    case 0x2: c->lc = (c->lc & 0xFFFF0000u) | (v & 0xFFFE); break;    // AUDxLCL
    case 0x4: c->len = v; break;
    case 0x6: c->per = v; break;
    case 0x8: c->vol = v & 0x7F; if (c->vol > 64) c->vol = 64; break;
    default: break;                                                   // AUDxDAT
    }
}

void audio_parar(void) {
    dmacon &= ~0xF;
    for (int i = 0; i < 4; i++) canal[i].activo = 0;
}

void audio_mezclar(int16_t* salida, int muestras) {
    for (int n = 0; n < muestras; n++) {
        int izq = 0, der = 0;
        for (int i = 0; i < 4; i++) {
            Canal* c = &canal[i];
            if (!c->activo || c->per == 0) continue;
            uint16_t per = c->per < 124 ? 124 : c->per;
            c->fase += RELOJ_PAULA / per / AUDIO_FRECUENCIA;
            while (c->fase >= 1.0) {
                c->fase -= 1.0;
                c->muestra = (int8_t)rd8(c->ptr + (uint32_t)c->byte);
                if (++c->byte == 2) {
                    c->byte = 0;
                    c->ptr += 2;
                    if (--c->quedan == 0) recargar(c);
                }
            }
            int v = c->muestra * c->vol;                   // -8192..8128
            if (i == 0 || i == 3) izq += v; else der += v;
        }
        // un poco de mezcla entre lados, como se suele escuchar con auriculares
        salida[2 * n]     = (int16_t)((izq * 3 + der) / 3);
        salida[2 * n + 1] = (int16_t)((der * 3 + izq) / 3);
    }
}
