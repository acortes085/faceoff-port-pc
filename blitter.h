// Emulación del Blitter de Amiga (modo área; sin modo línea ni relleno por ahora).
// Los registros se escriben igual que en el código 68k y la operación arranca al
// escribir BLTSIZE con blitter_size(). Como en el hardware, al terminar los punteros
// quedan apuntando al final, y los registros conservan su valor entre operaciones.
#ifndef BLITTER_H
#define BLITTER_H
#include <stdint.h>

typedef struct {
    uint16_t con0, con1;          // BLTCON0 ($040), BLTCON1 ($042)
    uint16_t afwm, alwm;          // BLTAFWM ($044), BLTALWM ($046)
    uint32_t cpt, bpt, apt, dpt;  // BLTCPT ($048), BLTBPT ($04C), BLTAPT ($050), BLTDPT ($054)
    int16_t  cmod, bmod, amod, dmod; // $060, $062, $064, $066
    uint16_t adat, bdat, cdat;    // datos fijos si el canal no está activo
} Blitter;

extern Blitter blt;

void blitter_size(uint16_t bltsize);   // escribir BLTSIZE ($058): ejecuta la operación

#endif
