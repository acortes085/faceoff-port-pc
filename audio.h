// Emulación de Paula (los 4 canales de sonido del Amiga) por DMA desde la memoria chip.
// El juego escribe los registros como en el hardware (AUDxLC/LEN/PER/VOL y DMACON) y
// audio_mezclar() genera las muestras para la tarjeta de sonido.
#ifndef AUDIO_H
#define AUDIO_H
#include <stdint.h>

#define AUDIO_FRECUENCIA 44100

void audio_wr16(uint32_t reg, uint16_t v);           // reg: desplazamiento en 0xDFF000
void audio_mezclar(int16_t* salida, int muestras);   // estéreo intercalado (L, R)
void audio_parar(void);                              // silencia los 4 canales

#endif
