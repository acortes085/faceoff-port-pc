// Face-Off (Krisalis, 1991) - port nativo a PC (C + SDL2)
//
// Parte de la Chip RAM volcada de WinUAE (cram_limpia.bin), que ya contiene todo lo
// cargado del disco, y ejecuta las rutinas del juego portadas a C desde 0x31C4.
// La pantalla se pinta igual que en el Amiga: según la copper list de 0xA7E0.
//
// Controles: ratón (capturado; F12 lo suelta), joystick = flechas + Ctrl derecho o un
// mando, F1 alterna ratón/joystick, el resto del teclado es el del Amiga.
#include "amiga.h"
#include <stdio.h>
#include "juego.h"
#include "disco.h"

#define ESCALA 3

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    if (!amiga_iniciar("cram_limpia.bin", ESCALA)) return 1;
    if (!disco_abrir("faceoff.adf"))
        printf("Aviso: no se encuentra faceoff.adf (el disquete): no se podrán jugar partidos\n");
    amiga_interrupcion = f_ac68_interrupcion;
    f_31c4_arranque();   // créditos -> menú principal -> bucle de menús
    return 0;
}
