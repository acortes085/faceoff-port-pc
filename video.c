// Composición de la imagen como la haría el Amiga, sin SDL. Ejecuta la copper list línea a
// línea (WAIT/SKIP/MOVE, COPJMP) y, en cada línea visible, lee los bitplanes con DDFSTRT,
// módulos y scroll (BPLCON1), y hace el DMA de los 8 sprites (POS/CTL, reutilización
// vertical y pares adosados). Sirve igual para el menú y para el motor del partido.
#include "video.h"
#include "amiga.h"

static uint32_t cop1lc = COPPER_LIST, cop2lc = 0;

void video_cop1lc(uint32_t direccion) { cop1lc = direccion; }
uint32_t video_leer_cop1lc(void) { return cop1lc; }

// Estado de los registros que ve el hardware de vídeo durante un frame
typedef struct {
    uint32_t paleta[32];
    uint32_t bpl[6];
    int16_t  mod[2];                // BPL1MOD (planos impares), BPL2MOD (pares)
    uint16_t bplcon0, bplcon1, bplcon2, ddfstrt, ddfstop, diwstrt, diwstop;
    uint32_t spr[8];                // SPRxPT
} Regs;

// DMA de un sprite
typedef struct {
    int vini, vfin, h, adosado;     // posición del bloque actual
    int activo;                     // 1 si está sacando datos en estas líneas
    uint16_t a, b;                  // SPRxDATA / SPRxDATB de la línea
} Sprite;

static Regs r;
static Sprite sp[8];

static uint32_t color_rgb(uint16_t c) {
    uint32_t rr = ((c >> 8) & 0xF) * 0x11, g = ((c >> 4) & 0xF) * 0x11, b = (c & 0xF) * 0x11;
    return 0xFF000000u | (rr << 16) | (g << 8) | b;
}

static void sprite_leer_control(int n) {
    uint16_t pos = rd16(r.spr[n]), ctl = rd16(r.spr[n] + 2);
    r.spr[n] += 4;
    sp[n].vini = (pos >> 8) | ((ctl & 4) << 6);
    sp[n].vfin = (ctl >> 8) | ((ctl & 2) << 7);
    sp[n].h = ((pos & 0xFF) << 1) | (ctl & 1);
    sp[n].adosado = (ctl & 0x80) != 0;
    sp[n].activo = 0;
    sp[n].a = sp[n].b = 0;
}

// MOVE de la copper a un registro del chip
static void escribir_registro(uint16_t reg, uint16_t v, uint32_t* pc) {
    if (reg >= 0x180 && reg <= 0x1BE) { r.paleta[(reg - 0x180) / 2] = color_rgb(v); return; }
    if (reg >= 0x0E0 && reg <= 0x0F6) {
        int i = (reg - 0x0E0) / 4;
        if (reg & 2) r.bpl[i] = (r.bpl[i] & 0xFFFF0000u) | v;
        else         r.bpl[i] = (r.bpl[i] & 0x0000FFFFu) | ((uint32_t)v << 16);
        return;
    }
    if (reg >= 0x120 && reg <= 0x13E) {
        int i = (reg - 0x120) / 4;
        if (reg & 2) r.spr[i] = (r.spr[i] & 0xFFFF0000u) | v;
        else         r.spr[i] = (r.spr[i] & 0x0000FFFFu) | ((uint32_t)v << 16);
        return;
    }
    switch (reg) {
    case 0x080: cop1lc = (cop1lc & 0xFFFF) | ((uint32_t)v << 16); break;
    case 0x082: cop1lc = (cop1lc & 0xFFFF0000u) | v; break;
    case 0x084: cop2lc = (cop2lc & 0xFFFF) | ((uint32_t)v << 16); break;
    case 0x086: cop2lc = (cop2lc & 0xFFFF0000u) | v; break;
    case 0x088: *pc = cop1lc; break;
    case 0x08A: *pc = cop2lc; break;
    case 0x08E: r.diwstrt = v; break;
    case 0x090: r.diwstop = v; break;
    case 0x092: r.ddfstrt = v; break;
    case 0x094: r.ddfstop = v; break;
    case 0x100: r.bplcon0 = v; break;
    case 0x102: r.bplcon1 = v; break;
    case 0x104: r.bplcon2 = v; break;
    case 0x108: r.mod[0] = (int16_t)v; break;
    case 0x10A: r.mod[1] = (int16_t)v; break;
    default: break;
    }
}

// Ejecuta la copper hasta un WAIT que la posición (v, h) aún no alcanza
static uint32_t pc;
static int copper_parada;
static void copper(int v, int h) {
    for (int n = 0; n < 4096 && !copper_parada; n++) {
        uint16_t w1 = rd16(pc), w2 = rd16(pc + 2);
        if (w1 & 1) {
            if (w1 == 0xFFFF && w2 == 0xFFFE) { copper_parada = 1; return; }
            uint16_t mascara = (uint16_t)(0x8000 | (w2 & 0x7FFE));
            uint16_t haz = (uint16_t)((((unsigned)v & 0xFF) << 8) | (h & 0xFE));
            int alcanzado = (haz & mascara) >= ((w1 & 0xFFFE) & mascara);
            if (v > 0xFF && !(w1 & 0x8000)) alcanzado = 1;   // tras la línea 255 (PAL)
            if (w2 & 1) {                                     // SKIP
                pc += 4;
                if (alcanzado) pc += 4;
                continue;
            }
            if (!alcanzado) return;
            pc += 4;
        } else {
            pc += 4;
            escribir_registro(w1 & 0x1FE, w2, &pc);
        }
    }
}

// Composición de una línea visible del haz v en la fila y de la salida
static void linea(uint32_t* fila, int v) {
    int vini = r.diwstrt >> 8;
    int vfin = (r.diwstop >> 8) | ((r.diwstop & 0x8000) ? 0 : 0x100);
    int planos = (r.bplcon0 >> 12) & 7;
    if (planos > 6) planos = 6;
    int dentro = v >= vini && v < vfin;

    uint8_t indice[ANCHO];
    for (int x = 0; x < ANCHO; x++) indice[x] = 0;

    if (dentro && planos) {
        int ddf_ini = r.ddfstrt & 0xFC, ddf_fin = r.ddfstop & 0xFC;
        int palabras = (ddf_fin - ddf_ini) / 8 + 1;
        if (palabras < 0) palabras = 0;
        if (palabras > 30) palabras = 30;
        for (int p = 0; p < planos; p++) {
            int scroll = (p & 1) ? (r.bplcon1 >> 4) & 0xF : r.bplcon1 & 0xF;
            int x0 = ddf_ini * 2 + 0x11 + scroll - 0x81;   // píxel de salida del primer bit
            uint32_t a = r.bpl[p];
            for (int w = 0; w < palabras; w++) {
                uint16_t d = rd16(a + w * 2);
                if (!d) continue;
                for (int b = 0; b < 16; b++) {
                    int x = x0 + w * 16 + b;
                    if (x < 0 || x >= ANCHO) continue;
                    if (d & (0x8000 >> b)) indice[x] |= (uint8_t)(1 << p);
                }
            }
            r.bpl[p] = a + palabras * 2 + r.mod[p & 1];
        }
    }

    for (int x = 0; x < ANCHO; x++) fila[x] = r.paleta[indice[x] & 31];

    // sprites: del 7 al 0, para que el de número más bajo quede delante
    int prioridad = r.bplcon2 & 7;     // PF1P: pares de sprites con número menor van delante
    for (int n = 7; n >= 0; n--) {
        Sprite* s = &sp[n];
        if (!s->activo) continue;
        int adosado = (n & 1) == 0 && sp[n + 1].adosado && sp[n + 1].activo;
        if ((n & 1) && s->adosado) continue;          // el impar se pinta con el par
        uint16_t a = s->a, b = s->b, c = 0, d = 0;
        if (adosado) { c = sp[n + 1].a; d = sp[n + 1].b; }
        if (!(a | b | c | d)) continue;
        int delante = (n / 2) < prioridad;
        for (int k = 0; k < 16; k++) {
            int x = s->h - 0x81 + k;
            if (x < 0 || x >= ANCHO) continue;
            int sh = 15 - k;
            int col = ((a >> sh) & 1) | (((b >> sh) & 1) << 1);
            if (adosado) col |= (((c >> sh) & 1) << 2) | (((d >> sh) & 1) << 3);
            if (!col) continue;
            if (!delante && indice[x]) continue;
            fila[x] = adosado ? r.paleta[16 + col] : r.paleta[16 + (n / 2) * 4 + col];
        }
    }
    (void)dentro;
}

// DMA de sprites de la línea v: lee datos o la siguiente pareja POS/CTL
static void sprites_dma(int v) {
    for (int n = 0; n < 8; n++) {
        Sprite* s = &sp[n];
        if (v == s->vfin && s->vfin > s->vini) {      // fin del bloque: siguiente POS/CTL
            sprite_leer_control(n);
        }
        if (v == s->vini && s->vfin > s->vini) s->activo = 1;
        if (s->activo && v >= s->vfin) s->activo = 0;
        if (s->activo) {
            s->a = rd16(r.spr[n]); s->b = rd16(r.spr[n] + 2);
            r.spr[n] += 4;
        }
    }
}

void video_componer(uint32_t* pixeles) {
    r.diwstrt = 0x2C81; r.diwstop = 0xF4C1;
    r.ddfstrt = 0x38; r.ddfstop = 0xD0;
    pc = cop1lc;
    copper_parada = 0;
    for (int n = 0; n < 8; n++) { sp[n].activo = 0; sp[n].vini = sp[n].vfin = -1; }

    const int primera = 0x2C;          // línea del haz de la fila 0 de la salida
    for (int v = 0; v < primera + ALTO; v++) {
        copper(v, 0x38);               // lo que la copper cambia antes de la lectura de la línea
        if (v == 0x19)                 // fin del borrado vertical: los sprites leen POS/CTL
            for (int n = 0; n < 8; n++) sprite_leer_control(n);
        if (v >= 0x19) sprites_dma(v);
        if (v >= primera) linea(pixeles + (v - primera) * ANCHO, v);
        copper(v, 0xE2);               // el resto de la línea
    }
    // lo que la copper cambia por debajo de la ventana (p. ej. colores para el frame
    // siguiente) también cuenta: los registros siguen así al empezar el próximo frame
    for (int v = primera + ALTO; v < 0x139; v++) { copper(v, 0x38); copper(v, 0xE2); }
}
