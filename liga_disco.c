// Grabar y cargar la liga: diseño propio del port (no sigue al original, que usaba un
// disquete con nombres de archivo). Cinco ranuras en archivos partidas\ligaN.sav.
//
// Lo que se guarda es el bloque de la liga en 0x7C73A (0x1DE6 bytes, el mismo que grababa
// el original): equipos, jugadores, entrenadores, grupos, resultados, ronda, nivel...
// Formato del archivo: "FACEOFF1", versión (u32), fecha (s64, time_t), bloque, suma (u32).
//
// La caja usa las zonas del menú (0x1C64) con una tabla propia en RAM libre, así que
// funciona con ratón y con joystick como el resto del menú. Las acciones van a
// menu_accion con destinos 0xAF00.. que no existen en el original.
#include <stdio.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#define crear_carpeta(c) _mkdir(c)
#else
#include <sys/stat.h>
#define crear_carpeta(c) mkdir(c, 0755)
#endif
#include "amiga.h"
#include "texto.h"
#include "juego.h"
#include "liga_disco.h"

#define BLOQUE      0x7C73Au
#define TAM_BLOQUE  0x1DE6u
#define RANURAS     5
#define VERSION     1u
#define CARPETA     "partidas"

#define ZONAS       0x7A800u     // tabla de zonas de la caja (RAM libre en el menú)
#define TEXTO       0x7A900u     // textos para texto_dibujar (acabados en 0xFF)

// Caja: x y ancho en palabras, y y alto en píxeles
#define CAJA_X      1
#define CAJA_Y      0x28
#define CAJA_ANCHO  0x12
#define CAJA_ALTO   0x80
#define FILA_Y(i)   (CAJA_Y + 0x1C + (i) * 0x12)

static int modo_grabar;          // 1 = desde la pantalla de la liga, 0 = desde el menú principal
static int ranura_pendiente = -1;  // ranura ocupada que se va a sobrescribir

// ---------------------------------------------------------------------------
// Archivos

static void ruta(int n, char* r, size_t tam) { snprintf(r, tam, CARPETA "/liga%d.sav", n + 1); }

static uint32_t suma(const uint8_t* d, size_t n) {
    uint32_t s = 0x46414345u;
    for (size_t i = 0; i < n; i++) s = (s << 5 | s >> 27) ^ d[i];
    return s;
}

typedef struct {
    int ocupada, valida;
    int64_t fecha;
    uint8_t datos[TAM_BLOQUE];
} Ranura;

static void leer_ranura(int n, Ranura* r) {
    memset(r, 0, sizeof *r);
    char nombre[64]; ruta(n, nombre, sizeof nombre);
    FILE* f = fopen(nombre, "rb");
    if (!f) return;
    r->ocupada = 1;
    char marca[8]; uint32_t ver, s;
    if (fread(marca, 1, 8, f) == 8 && memcmp(marca, "FACEOFF1", 8) == 0 &&
        fread(&ver, 4, 1, f) == 1 && ver == VERSION &&
        fread(&r->fecha, 8, 1, f) == 1 &&
        fread(r->datos, 1, TAM_BLOQUE, f) == TAM_BLOQUE &&
        fread(&s, 4, 1, f) == 1 && s == suma(r->datos, TAM_BLOQUE))
        r->valida = 1;
    fclose(f);
}

static int grabar_ranura(int n) {
    uint8_t datos[TAM_BLOQUE];
    for (uint32_t i = 0; i < TAM_BLOQUE; i++) datos[i] = rd8(BLOQUE + i);
    crear_carpeta(CARPETA);
    char nombre[64], tmp[72]; ruta(n, nombre, sizeof nombre);
    snprintf(tmp, sizeof tmp, "%s.tmp", nombre);
    FILE* f = fopen(tmp, "wb");
    if (!f) return 0;
    uint32_t ver = VERSION, s = suma(datos, TAM_BLOQUE);
    int64_t fecha = (int64_t)time(NULL);
    int ok = fwrite("FACEOFF1", 1, 8, f) == 8 && fwrite(&ver, 4, 1, f) == 1 &&
             fwrite(&fecha, 8, 1, f) == 1 && fwrite(datos, 1, TAM_BLOQUE, f) == TAM_BLOQUE &&
             fwrite(&s, 4, 1, f) == 1;
    ok = (fclose(f) == 0) && ok;
    if (!ok) { remove(tmp); return 0; }
    remove(nombre);                              // en Windows rename no sobrescribe
    return rename(tmp, nombre) == 0;
}

// ---------------------------------------------------------------------------
// Descripción de una ranura a partir de los datos guardados

static uint16_t be16(const uint8_t* d, uint32_t a) { a -= BLOQUE; return (uint16_t)(d[a] << 8 | d[a + 1]); }

// Copia el nombre de un equipo (de la tabla de nombres del juego, en chip RAM)
static void nombre_equipo(const uint8_t* d, uint16_t equipo, char* s, size_t tam) {
    uint32_t a = 0x19E2u + (int16_t)be16(d, 0x7C810u + (uint32_t)((equipo - 1) << 5));
    size_t i = 0;
    for (uint8_t c; i + 1 < tam && (c = rd8(a + i)) != 0 && c != 0xFF; i++) s[i] = (char)c;
    s[i] = 0;
}

static void describir(int n, const Ranura* r, char* s, size_t tam) {
    if (!r->ocupada) { snprintf(s, tam, "%d.  - libre -", n + 1); return; }
    if (!r->valida)  { snprintf(s, tam, "%d.  archivo no valido", n + 1); return; }
    char equipo[24] = "?";
    uint16_t humanos = be16(r->datos, 0x7C73Cu);
    if (humanos) nombre_equipo(r->datos, be16(r->datos, 0x7C73Eu), equipo, sizeof equipo);
    static const char* rondas[] = { "Grupos 1", "Grupos 2", "Grupos 3", "Octavos",
                                    "Cuartos", "Semifinal", "Final", "Campeon" };
    uint8_t ronda = r->datos[0x7C7FFu - BLOQUE];
    time_t t = (time_t)r->fecha; struct tm* tm = localtime(&t);
    char fecha[40] = "";
    if (tm) snprintf(fecha, sizeof fecha, "%02d/%02d/%02d", tm->tm_mday, tm->tm_mon + 1, tm->tm_year % 100);
    snprintf(s, tam, "%d.  %s%s  %s  %s", n + 1, equipo, humanos > 1 ? " +" : "",
             ronda < 8 ? rondas[ronda] : "?", fecha);
}

// ---------------------------------------------------------------------------
// Dibujo

static void poner_texto(uint32_t a, const char* s) {
    for (; *s; s++) wr8(a++, (uint8_t)*s);
    wr8(a, 0xFF);
}

// Con TEXTO_CENTRAR el texto se centra entre x y x + ancho
static void escribir(const char* s, int x, int y, uint16_t flags, int ancho) {
    if (flags & TEXTO_CENTRAR) ancho += x;
    poner_texto(TEXTO, s);
    texto_dibujar(TEXTO, rd32(PANTALLA_DIBUJO), FUENTE_15PX, x, y, flags, ancho);
}

static void zona(uint32_t* a, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint32_t destino) {
    wr16(*a, x); wr16(*a + 2, y); wr16(*a + 4, w); wr16(*a + 6, h);
    wr16(*a + 8, (uint16_t)(destino - 0x34D2u));
    *a += 10;
}

// Muestra lo dibujado en las dos pantallas y activa las zonas
static void mostrar(int zonas) {
    f_325e_cambiar_pantalla();
    f_9ace_copiar_pantalla(rd32(PANTALLA_VISIBLE), rd32(PANTALLA_DIBUJO));
    wr16(ZONAS, (uint16_t)(zonas - 1));
    wr32(0x1C64, ZONAS);
    wr8(0x1C74, 0xFF);                           // con joystick, el puntero va a la primera zona
}

static void caja_nueva(void) {
    f_9b34_caja(CAJA_X, CAJA_Y, CAJA_ANCHO, CAJA_ALTO, 0x0A, 9, 0);
}

static void lista(void) {
    caja_nueva();
    escribir(modo_grabar ? "GRABAR LIGA" : "CARGAR LIGA", CAJA_X * 16, CAJA_Y + 6,
             TEXTO_CENTRAR | 7, CAJA_ANCHO * 16);
    uint32_t z = ZONAS + 2;
    zona(&z, CAJA_X * 16, CAJA_Y, 0x10, 8, LIGA_DISCO_CERRAR);   // botón de cerrar
    static Ranura r;
    for (int i = 0; i < RANURAS; i++) {
        char s[64];
        leer_ranura(i, &r);
        describir(i, &r, s, sizeof s);
        escribir(s, CAJA_X * 16 + 0x10, FILA_Y(i), r.valida ? 6 : 4, 0);
        zona(&z, CAJA_X * 16 + 8, (uint16_t)(FILA_Y(i) - 2), CAJA_ANCHO * 16 - 0x10, 0x10,
             LIGA_DISCO_RANURA + (uint32_t)i);
    }
    mostrar(1 + RANURAS);
}

// Mensaje en la caja; si espera es 0 se queda con un botón "Vale" que cierra
static void mensaje(const char* linea1, const char* linea2, int frames) {
    caja_nueva();
    escribir(linea1, CAJA_X * 16, CAJA_Y + 0x26, TEXTO_CENTRAR | 7, CAJA_ANCHO * 16);
    if (linea2) escribir(linea2, CAJA_X * 16, CAJA_Y + 0x3A, TEXTO_CENTRAR | 4, CAJA_ANCHO * 16);
    uint32_t z = ZONAS + 2;
    zona(&z, CAJA_X * 16, CAJA_Y, 0x10, 8, LIGA_DISCO_CERRAR);
    if (frames) {
        mostrar(1);
        wr16(CONTADOR_FRAMES, 0);
        while (rd16(CONTADOR_FRAMES) < frames) esperar_vblank();
    } else {
        escribir("VALE", CAJA_X * 16, CAJA_Y + 0x60, TEXTO_CENTRAR | 7, CAJA_ANCHO * 16);
        zona(&z, CAJA_X * 16 + 0x70, CAJA_Y + 0x5C, 0x50, 0x14, LIGA_DISCO_CERRAR);
        mostrar(2);
    }
}

// ---------------------------------------------------------------------------
// Abrir y cerrar

static void abrir(int grabar, uint16_t disquete_y) {
    f_97a6_clic();
    modo_grabar = grabar;
    f_7360_animar_disquete(0x85, disquete_y);
    wr32(0x1C68, 0x2150);                        // lista de animaciones vacía mientras está la caja
    lista();
}

void liga_disco_grabar(void) { abrir(1, rd8(0x7C7FE) ? 0x79 : 0x45); }
void liga_disco_cargar(void) { abrir(0, 0x1F); }

static void cerrar(void) {
    if (modo_grabar) { f_4aec_cerrar_disco(); return; }
    // FUN_0000384c: cerrar la caja del disco del menú principal
    f_97a6_clic();
    f_9d78_quitar_caja();
    f_a39c_dibujar_bob(0x80, 0x1E, 0x0CC5, 0x4C2DE, 0x78EF6);
    f_325e_cambiar_pantalla();
    f_9d78_quitar_caja();
    f_a39c_dibujar_bob(0x80, 0x1E, 0x0CC5, 0x4C2DE, 0x78EF6);
    wr8(0x1C74, 0xFF);
    wr32(0x1C64, 0x21BE);
    wr32(0x1C68, 0x21E8);
}

static void quitar(void) { f_9d78_quitar_caja(); f_325e_cambiar_pantalla(); f_9d78_quitar_caja(); }

static void grabar(int n) {
    quitar();
    if (grabar_ranura(n)) mensaje("LIGA GRABADA", NULL, 50);
    else { mensaje("NO SE PUDO GRABAR", "carpeta partidas", 0); return; }
    quitar();
    cerrar();
}

static void cargar(int n) {
    static Ranura r;
    leer_ranura(n, &r);
    if (!r.ocupada) return;                      // ranura libre: no hace nada
    if (!r.valida) { quitar(); mensaje("ARCHIVO NO VALIDO", NULL, 0); return; }
    uint16_t control = rd16(CONTROL_ELEGIDO);    // ratón/joystick: es del jugador, no de la liga
    for (uint32_t i = 0; i < TAM_BLOQUE; i++) wr8(BLOQUE + i, r.datos[i]);
    wr16(CONTROL_ELEGIDO, control);
    quitar();
    mensaje("LIGA CARGADA", NULL, 40);
    wr16(0xA90E, 0x12C);                         // puntero del ratón, como al volver de un partido
    wr16(0xA910, 0xB4);
    f_3da6_pantalla_liga();
}

void liga_disco_accion(uint32_t destino) {
    if (destino == LIGA_DISCO_CERRAR) {
        if (ranura_pendiente >= 0) { ranura_pendiente = -1; quitar(); lista(); return; }
        quitar();
        cerrar();
        return;
    }
    if (destino == LIGA_DISCO_SI) {
        int n = ranura_pendiente; ranura_pendiente = -1;
        f_97a6_clic();
        grabar(n);
        return;
    }
    if (destino >= LIGA_DISCO_RANURA && destino < LIGA_DISCO_RANURA + RANURAS) {
        int n = (int)(destino - LIGA_DISCO_RANURA);
        f_97a6_clic();
        if (!modo_grabar) { cargar(n); return; }
        static Ranura r;
        leer_ranura(n, &r);
        if (!r.ocupada) { grabar(n); return; }
        // ranura ocupada: confirmar con la caja de sí/no del juego (como en FUN_000076f0)
        ranura_pendiente = n;
        char t[48]; snprintf(t, sizeof t, "SOBRESCRIBIR ?");
        quitar();
        f_9b34_caja(3, 0x3C, 0x0E, 0x50, 0x0A, 9, 2);
        f_a39c_dibujar_bob(0x64, 0x5C, 0x0743, 0x4B62E, 0x78EF6);   // sí
        f_a39c_dibujar_bob(0xB0, 0x5C, 0x0743, 0x4B7FE, 0x78EF6);   // no
        escribir(t, 0, 0x48, TEXTO_CENTRAR | 7, 0x140);
        uint32_t z = ZONAS + 2;
        zona(&z, 0x64, 0x58, 0x20, 0x20, LIGA_DISCO_SI);
        zona(&z, 0xB0, 0x58, 0x20, 0x20, LIGA_DISCO_CERRAR);
        mostrar(2);
    }
}
