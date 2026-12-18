// Motor de texto de Face-Off, portado desde el código 68k (0x901A-0x92A8)
#ifndef TEXTO_H
#define TEXTO_H
#include <stdint.h>
#include "amiga.h"

// Fuentes del juego (estructura con un TextFont de AmigaOS en +0x5A)
#define FUENTE_15PX  0x20652u  // la que usan los menús (tf_YSize = 15)
#define FUENTE_2     0x1F9D6u  // la otra fuente usada con lea x,A2

// flags (registro D2): bits 0-3 = color (un bit por bitplane),
//                      bit 4  = centrar dentro de [x, ancho_centrado]
#define TEXTO_CENTRAR 0x10

// FUN_0000901a: ancho en píxeles de un texto (no cuenta los espacios finales)
int texto_medir(uint32_t fuente, uint32_t texto);

// FUN_00009078: dibuja un texto (terminado en 0x00 o 0xFF) en 4 bitplanes
//   texto = A0, pantalla = A1 (plano 0; los demás a +0x1F40), fuente = A2,
//   x = D0, y = D1, flags = D2, ancho_centrado = D4
void texto_dibujar(uint32_t texto, uint32_t pantalla, uint32_t fuente,
                   int x, int y, uint16_t flags, int ancho_centrado);

// Resuelve los textos con offset relativo: lea (tabla).w,A0 / adda.w (A0),A0
uint32_t texto_relativo(uint32_t tabla);

#endif
