// Capa "hardware" del port: Chip RAM, vídeo (copper list, bitplanes y sprites),
// entradas (ratón, joystick, teclado) y sincronía a 50 Hz
#ifndef AMIGA_H
#define AMIGA_H
#include <stdint.h>

#define CHIP_RAM_SIZE 524288u          // 512 KB, todo el juego vive aquí
extern uint8_t chip_ram[CHIP_RAM_SIZE];

// Accesos big-endian a la Chip RAM (las direcciones se reflejan dentro de los 512 KB)
static inline uint8_t  rd8(uint32_t a)  { return chip_ram[a & (CHIP_RAM_SIZE - 1)]; }
static inline uint16_t rd16(uint32_t a) { return (uint16_t)((rd8(a) << 8) | rd8(a + 1)); }
static inline uint32_t rd32(uint32_t a) { return ((uint32_t)rd16(a) << 16) | rd16(a + 2); }
static inline void wr8(uint32_t a, uint8_t v)   { chip_ram[a & (CHIP_RAM_SIZE - 1)] = v; }
static inline void wr16(uint32_t a, uint16_t v) { wr8(a, (uint8_t)(v >> 8)); wr8(a + 1, (uint8_t)v); }
static inline void wr32(uint32_t a, uint32_t v) { wr16(a, (uint16_t)(v >> 16)); wr16(a + 2, (uint16_t)v); }

// Variables del juego que toca el "hardware"
#define COPPER_LIST     0xA7E0u  // COP1LC (lo escribe FUN_00009830)
#define CONTADOR_FRAMES 0xAD26u  // word: lo incrementa la interrupción de nivel 1 (0xAC68)
#define TECLAS          0xABD8u  // byte por tecla raw de Amiga: 0xFF pulsada, 0 suelta
#define ULTIMA_TECLA    0xABD7u  // código raw de la última tecla pulsada
#define ULTIMO_ASCII    0xABD3u  // ASCII de la última tecla (tabla en 0xAB5C)

// Registros de entrada tal como los leería el 68k
uint16_t hw_joy0dat(void);   // $DFF00A: contadores del ratón (puerto 0)
uint16_t hw_joy1dat(void);   // $DFF00C: joystick (puerto 1)
uint8_t  hw_ciaa_pra(void);  // $BFE001: bit 6 = botón puerto 0, bit 7 = botón puerto 1 (0 = pulsado)

// Rutina que se ejecuta en cada frame como la interrupción de nivel 1 del juego.
// Si es NULL solo se incrementa CONTADOR_FRAMES.
extern void (*amiga_interrupcion)(void);
extern int amiga_puerto0_joystick;      // 1 durante el partido: el puerto 0 lee S X Z C + Ctrl izq.

// Lo que hace la interrupción del teclado (nivel 2) con cada código raw: el menú y el
// motor del partido guardan las teclas en sitios distintos
extern void (*amiga_tecla)(int raw, int pulsada);

int  amiga_iniciar(const char* volcado, int escala);
void amiga_cerrar(void);

// Equivale a esperar una interrupción de frame: procesa eventos SDL, actualiza
// teclado/ratón/joystick, ejecuta amiga_interrupcion, pinta la pantalla según la
// copper list y espera hasta completar 1/50 s. Si se cierra la ventana termina.
void esperar_vblank(void);

#endif
