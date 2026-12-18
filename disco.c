#include <stdio.h>
#include <stdlib.h>
#include "disco.h"
#include "amiga.h"

#define TAM_ADF 901120u
static uint8_t* imagen = NULL;

int disco_abrir(const char* adf) {
    FILE* f = fopen(adf, "rb");
    if (!f) return 0;
    if (!imagen) imagen = malloc(TAM_ADF);
    size_t n = fread(imagen, 1, TAM_ADF, f);
    fclose(f);
    if (n != TAM_ADF) { free(imagen); imagen = NULL; return 0; }
    return 1;
}

int disco_listo(void) { return imagen != NULL; }

int disco_leer(uint32_t destino, uint32_t longitud, uint32_t sector) {
    if (!imagen) return -1;
    uint32_t o = sector * 512u;
    if (o + longitud > TAM_ADF) return -1;
    for (uint32_t i = 0; i < longitud; i++) wr8(destino + i, imagen[o + i]);
    return 0;
}
