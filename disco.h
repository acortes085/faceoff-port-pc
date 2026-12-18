// Lectura del disquete (imagen ADF): el juego lee sectores crudos de 512 bytes
#ifndef DISCO_H
#define DISCO_H
#include <stdint.h>

int  disco_abrir(const char* adf);                 // 1 si se pudo leer la imagen
int  disco_listo(void);
// Como el cargador de 0x7EE32 / 0x12170: lee 'longitud' bytes desde el sector 'sector'
// a la memoria del Amiga en 'destino'. Devuelve 0 si fue bien.
int  disco_leer(uint32_t destino, uint32_t longitud, uint32_t sector);

#endif
