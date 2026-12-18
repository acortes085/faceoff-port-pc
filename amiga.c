// Capa "hardware": Chip RAM, vídeo según la copper list, teclado y sincronía a 50 Hz
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include "audio.h"
#include "amiga.h"
#include "video.h"


uint8_t chip_ram[CHIP_RAM_SIZE];

static SDL_Window*   ventana;
static SDL_Renderer* render;
static SDL_Texture*  textura;
static uint32_t      pixeles[ANCHO * ALTO];
static uint64_t      siguiente_frame;
static int           escala_ventana = 1;

void (*amiga_interrupcion)(void) = NULL;

// Estado de las entradas "hardware"
static uint8_t  raton_x, raton_y;       // contadores de JOY0DAT
static int      resto_x, resto_y;       // fracciones de movimiento (ventana escalada)
static int      raton_boton;            // botón izquierdo
static int      raton_capturado = 1;    // F12 lo suelta/captura
static int      joy_arr, joy_aba, joy_izq, joy_der, joy_fuego;   // puerto 1: flechas + M (o Ctrl dcho.)
static int      j2_arr, j2_aba, j2_izq, j2_der, j2_fuego;        // puerto 0: S X Z C + Ctrl izq.
static SDL_GameController* mando;
int amiga_puerto0_joystick;             // en el partido el puerto 0 es un joystick, no el ratón

// Codificación de Amiga de JOYxDAT: der = bit1, izq = bit9, aba = bit1^bit0, arr = bit9^bit8
static uint16_t codificar_joystick(int arr, int aba, int izq, int der) {
    uint16_t v = 0;
    if (der) v |= 0x0002;
    if (izq) v |= 0x0200;
    if (aba ^ der) v |= 0x0001;
    if (arr ^ izq) v |= 0x0100;
    return v;
}

uint16_t hw_joy0dat(void) {
    if (amiga_puerto0_joystick) return codificar_joystick(j2_arr, j2_aba, j2_izq, j2_der);
    return (uint16_t)((raton_y << 8) | raton_x);
}

uint16_t hw_joy1dat(void) {
    int arr = joy_arr, aba = joy_aba, izq = joy_izq, der = joy_der;
    if (mando) {
        const int z = 12000;
        int ax = SDL_GameControllerGetAxis(mando, SDL_CONTROLLER_AXIS_LEFTX);
        int ay = SDL_GameControllerGetAxis(mando, SDL_CONTROLLER_AXIS_LEFTY);
        arr |= ay < -z || SDL_GameControllerGetButton(mando, SDL_CONTROLLER_BUTTON_DPAD_UP);
        aba |= ay >  z || SDL_GameControllerGetButton(mando, SDL_CONTROLLER_BUTTON_DPAD_DOWN);
        izq |= ax < -z || SDL_GameControllerGetButton(mando, SDL_CONTROLLER_BUTTON_DPAD_LEFT);
        der |= ax >  z || SDL_GameControllerGetButton(mando, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    }
    return codificar_joystick(arr, aba, izq, der);
}

uint8_t hw_ciaa_pra(void) {
    int fuego = joy_fuego || (mando && SDL_GameControllerGetButton(mando, SDL_CONTROLLER_BUTTON_A));
    uint8_t v = 0xFF;
    if (raton_boton || (amiga_puerto0_joystick && j2_fuego)) v &= (uint8_t)~0x40;
    if (fuego)       v &= (uint8_t)~0x80;
    return v;
}

// ---------------------------------------------------------------------------
// Teclado: scancode SDL -> código raw de Amiga (teclado ANSI/ES por posición)
static int tecla_raw(SDL_Scancode s) {
    if (s >= SDL_SCANCODE_1 && s <= SDL_SCANCODE_9) return 0x01 + (s - SDL_SCANCODE_1);
    if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F10) return 0x50 + (s - SDL_SCANCODE_F1);
    switch (s) {
    case SDL_SCANCODE_GRAVE: return 0x00;  case SDL_SCANCODE_0: return 0x0A;
    case SDL_SCANCODE_MINUS: return 0x0B;  case SDL_SCANCODE_EQUALS: return 0x0C;
    case SDL_SCANCODE_BACKSLASH: return 0x0D;
    case SDL_SCANCODE_Q: return 0x10; case SDL_SCANCODE_W: return 0x11; case SDL_SCANCODE_E: return 0x12;
    case SDL_SCANCODE_R: return 0x13; case SDL_SCANCODE_T: return 0x14; case SDL_SCANCODE_Y: return 0x15;
    case SDL_SCANCODE_U: return 0x16; case SDL_SCANCODE_I: return 0x17; case SDL_SCANCODE_O: return 0x18;
    case SDL_SCANCODE_P: return 0x19; case SDL_SCANCODE_LEFTBRACKET: return 0x1A;
    case SDL_SCANCODE_RIGHTBRACKET: return 0x1B;
    case SDL_SCANCODE_A: return 0x20; case SDL_SCANCODE_S: return 0x21; case SDL_SCANCODE_D: return 0x22;
    case SDL_SCANCODE_F: return 0x23; case SDL_SCANCODE_G: return 0x24; case SDL_SCANCODE_H: return 0x25;
    case SDL_SCANCODE_J: return 0x26; case SDL_SCANCODE_K: return 0x27; case SDL_SCANCODE_L: return 0x28;
    case SDL_SCANCODE_SEMICOLON: return 0x29; case SDL_SCANCODE_APOSTROPHE: return 0x2A;
    case SDL_SCANCODE_Z: return 0x31; case SDL_SCANCODE_X: return 0x32; case SDL_SCANCODE_C: return 0x33;
    case SDL_SCANCODE_V: return 0x34; case SDL_SCANCODE_B: return 0x35; case SDL_SCANCODE_N: return 0x36;
    case SDL_SCANCODE_M: return 0x37; case SDL_SCANCODE_COMMA: return 0x38; case SDL_SCANCODE_PERIOD: return 0x39;
    case SDL_SCANCODE_SLASH: return 0x3A;
    case SDL_SCANCODE_SPACE: return 0x40; case SDL_SCANCODE_BACKSPACE: return 0x41;
    case SDL_SCANCODE_TAB: return 0x42;   case SDL_SCANCODE_KP_ENTER: return 0x43;
    case SDL_SCANCODE_RETURN: return 0x44; case SDL_SCANCODE_ESCAPE: return 0x45;
    case SDL_SCANCODE_DELETE: return 0x46; case SDL_SCANCODE_KP_MINUS: return 0x4A;
    case SDL_SCANCODE_UP: return 0x4C;    case SDL_SCANCODE_DOWN: return 0x4D;
    case SDL_SCANCODE_RIGHT: return 0x4E; case SDL_SCANCODE_LEFT: return 0x4F;
    case SDL_SCANCODE_F11: return 0x5F;   // HELP
    case SDL_SCANCODE_KP_0: return 0x0F;  case SDL_SCANCODE_KP_PERIOD: return 0x3C;
    case SDL_SCANCODE_KP_1: return 0x1D;  case SDL_SCANCODE_KP_2: return 0x1E; case SDL_SCANCODE_KP_3: return 0x1F;
    case SDL_SCANCODE_KP_4: return 0x2D;  case SDL_SCANCODE_KP_5: return 0x2E; case SDL_SCANCODE_KP_6: return 0x2F;
    case SDL_SCANCODE_KP_7: return 0x3D;  case SDL_SCANCODE_KP_8: return 0x3E; case SDL_SCANCODE_KP_9: return 0x3F;
    case SDL_SCANCODE_LSHIFT: return 0x60; case SDL_SCANCODE_RSHIFT: return 0x61;
    case SDL_SCANCODE_CAPSLOCK: return 0x62; case SDL_SCANCODE_LCTRL: return 0x63;
    case SDL_SCANCODE_LALT: return 0x64;  case SDL_SCANCODE_RALT: return 0x65;
    case SDL_SCANCODE_LGUI: return 0x66;  case SDL_SCANCODE_RGUI: return 0x67;
    default: return -1;
    }
}

// Lo mismo que hace FUN_0000ab20 al recibir un código del teclado
static void tecla_menu(int raw, int pulsada) {
    if (pulsada) {
        wr8(ULTIMA_TECLA, (uint8_t)raw);
        wr8(TECLAS + raw, 0xFF);
        wr8(ULTIMO_ASCII, rd8(0xAB5Cu + raw));
    } else {
        wr8(TECLAS + raw, 0x00);
        wr8(ULTIMA_TECLA, 0x00);
    }
}

void (*amiga_tecla)(int raw, int pulsada) = tecla_menu;

// ---------------------------------------------------------------------------
static void pintar_pantalla(void) {
    video_componer(pixeles);
    SDL_UpdateTexture(textura, NULL, pixeles, ANCHO * sizeof(uint32_t));
    SDL_RenderClear(render);
    SDL_RenderCopy(render, textura, NULL, NULL);
    SDL_RenderPresent(render);
}

// ---------------------------------------------------------------------------
static SDL_AudioDeviceID sonido_dev;
static void SDLCALL sonido(void* u, Uint8* buf, int bytes) {
    (void)u;
    audio_mezclar((int16_t*)buf, bytes / 4);
}

int amiga_iniciar(const char* volcado, int escala) {
    FILE* f = fopen(volcado, "rb");
    if (!f) { printf("Error: no se encuentra %s\n", volcado); return 0; }
    size_t leidos = fread(chip_ram, 1, CHIP_RAM_SIZE, f);
    fclose(f);
    if (leidos != CHIP_RAM_SIZE) { printf("Error: %s es demasiado corto\n", volcado); return 0; }

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) < 0) { printf("SDL_Init: %s\n", SDL_GetError()); return 0; }
    escala_ventana = escala;
    ventana = SDL_CreateWindow("Face-Off (1991) - port nativo  [F12: soltar/capturar ratón]", SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED, ANCHO * escala, ALTO * escala, SDL_WINDOW_SHOWN);
    render  = SDL_CreateRenderer(ventana, -1, SDL_RENDERER_ACCELERATED);
    textura = SDL_CreateTexture(render, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, ANCHO, ALTO);
    if (!ventana || !render || !textura) { printf("SDL: %s\n", SDL_GetError()); return 0; }

    // La semilla del generador aleatorio del juego (0x7494, dentro del código) viene fija en el
    // volcado: se cambia por una que dependa de la hora para que cada partida sea distinta.
    uint32_t semilla = (uint32_t)SDL_GetPerformanceCounter() ^ (uint32_t)SDL_GetTicks() * 2654435761u;
    wr32(0x7494, semilla ? semilla : 1u);

    for (int i = 0; i < 0x80; i++) wr8(TECLAS + i, 0);   // ninguna tecla pulsada
    // Los contadores del ratón siguen donde los dejó el Amiga al hacer el volcado
    // (última lectura de JOY0DAT guardada por el juego en 0xA90C); si no, el puntero salta.
    raton_x = (uint8_t)rd16(0xA90C);
    raton_y = (uint8_t)(rd16(0xA90C) >> 8);
    for (int i = 0; i < SDL_NumJoysticks() && !mando; i++)
        if (SDL_IsGameController(i)) mando = SDL_GameControllerOpen(i);
    SDL_SetRelativeMouseMode(SDL_TRUE);                   // el ratón del Amiga es relativo
    // sonido: Paula emulada en audio.c
    SDL_AudioSpec quiero = {0}, tengo;
    quiero.freq = AUDIO_FRECUENCIA; quiero.format = AUDIO_S16SYS; quiero.channels = 2;
    quiero.samples = 1024; quiero.callback = sonido;
    sonido_dev = SDL_OpenAudioDevice(NULL, 0, &quiero, &tengo, 0);
    if (sonido_dev) SDL_PauseAudioDevice(sonido_dev, 0);
    else printf("Sin sonido: %s\n", SDL_GetError());
    siguiente_frame = SDL_GetPerformanceCounter();
    return 1;
}

void amiga_cerrar(void) {
    if (sonido_dev) SDL_CloseAudioDevice(sonido_dev);
    if (textura) SDL_DestroyTexture(textura);
    if (render)  SDL_DestroyRenderer(render);
    if (ventana) SDL_DestroyWindow(ventana);
    SDL_Quit();
}

// Eventos de SDL: teclado, ratón y mando
static void procesar_eventos(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_QUIT:
            amiga_cerrar(); exit(0);
        case SDL_KEYDOWN:
        case SDL_KEYUP: {
            int baja = e.type == SDL_KEYDOWN;
            SDL_Scancode s = e.key.keysym.scancode;
            if (s == SDL_SCANCODE_F12) {           // soltar/capturar el ratón
                if (baja) { raton_capturado = !raton_capturado; SDL_SetRelativeMouseMode(raton_capturado); }
                break;
            }
            // joystick del puerto 1 por teclado: flechas + M (o Ctrl derecho)
            if (s == SDL_SCANCODE_UP)    joy_arr = baja;
            if (s == SDL_SCANCODE_DOWN)  joy_aba = baja;
            if (s == SDL_SCANCODE_LEFT)  joy_izq = baja;
            if (s == SDL_SCANCODE_RIGHT) joy_der = baja;
            if (s == SDL_SCANCODE_M || s == SDL_SCANCODE_RCTRL) joy_fuego = baja;
            // joystick del puerto 0 (segundo jugador, solo en el partido): S X Z C + Ctrl izquierdo
            if (s == SDL_SCANCODE_S)     j2_arr = baja;
            if (s == SDL_SCANCODE_X)     j2_aba = baja;
            if (s == SDL_SCANCODE_Z)     j2_izq = baja;
            if (s == SDL_SCANCODE_C)     j2_der = baja;
            if (s == SDL_SCANCODE_LCTRL) j2_fuego = baja;
            if (e.key.repeat) break;
            int raw = tecla_raw(s);
            if (raw >= 0) amiga_tecla(raw, baja);
            break;
        }
        case SDL_MOUSEMOTION:
            if (!raton_capturado) break;
            resto_x += e.motion.xrel; resto_y += e.motion.yrel;
            raton_x = (uint8_t)(raton_x + resto_x / escala_ventana); resto_x %= escala_ventana;
            raton_y = (uint8_t)(raton_y + resto_y / escala_ventana); resto_y %= escala_ventana;
            break;
        case SDL_MOUSEBUTTONDOWN:
            if (!raton_capturado) { raton_capturado = 1; SDL_SetRelativeMouseMode(SDL_TRUE); break; }
            if (e.button.button == SDL_BUTTON_LEFT) raton_boton = 1;
            break;
        case SDL_MOUSEBUTTONUP:
            if (e.button.button == SDL_BUTTON_LEFT) raton_boton = 0;
            break;
        case SDL_CONTROLLERDEVICEADDED:
            if (!mando) mando = SDL_GameControllerOpen(e.cdevice.which);
            break;
        }
    }

}

void esperar_vblank(void) {
    if (amiga_interrupcion) amiga_interrupcion();     // interrupción de nivel 1 del juego
    else wr16(CONTADOR_FRAMES, (uint16_t)(rd16(CONTADOR_FRAMES) + 1));
    pintar_pantalla();

    // 50 Hz (PAL)
    uint64_t freq = SDL_GetPerformanceFrequency();
    siguiente_frame += freq / 50;
    uint64_t ahora = SDL_GetPerformanceCounter();
    if (ahora < siguiente_frame) SDL_Delay((uint32_t)((siguiente_frame - ahora) * 1000 / freq));
    else siguiente_frame = ahora;   // vamos tarde: no acumular retraso

    // Las teclas llegan después de la interrupción del frame, como la interrupción del
    // teclado del Amiga (nivel 2), que llega en cualquier momento: así el programa ve
    // la tecla en 0xABD3 antes de que la interrupción de nivel 1 (FUN_0000ad32) la consuma
    procesar_eventos();
}
