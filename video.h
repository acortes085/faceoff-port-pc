// Composición de la pantalla a partir de la copper list (sin dependencias de SDL)
#ifndef VIDEO_H
#define VIDEO_H
#include <stdint.h>

#define ANCHO 320
#define ALTO  200     // DIWSTRT 2C81 / DIWSTOP F4C1 -> 200 líneas

// Rellena pixeles[ANCHO*ALTO] (ARGB8888) con lo que mostraría el Amiga ahora mismo
void video_componer(uint32_t* pixeles);

// COP1LC: dirección de la copper list que el haz ejecuta al empezar cada frame
void video_cop1lc(uint32_t direccion);
uint32_t video_leer_cop1lc(void);

#endif
