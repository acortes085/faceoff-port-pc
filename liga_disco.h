#ifndef LIGA_DISCO_H
#define LIGA_DISCO_H
#include <stdint.h>
// Grabar y cargar la liga en ranuras (partidas\\ligaN.sav). Diseño propio del port.
#define LIGA_DISCO_CERRAR  0xAF00u   // destinos de menu_accion propios del port
#define LIGA_DISCO_SI      0xAF01u
#define LIGA_DISCO_RANURA  0xAF10u   // + número de ranura (0..4)
void liga_disco_grabar(void);        // icono del disquete en la pantalla de la liga
void liga_disco_cargar(void);        // icono del disquete en el menú principal
void liga_disco_accion(uint32_t destino);
#endif
