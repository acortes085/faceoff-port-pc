#include "blitter.h"
#include "amiga.h"

Blitter blt = { .afwm = 0xFFFF, .alwm = 0xFFFF };

// Los registros de desplazamiento guardan la palabra anterior de A y B entre
// líneas y entre operaciones, igual que en el hardware.
static uint16_t a_ant, b_ant;

static uint16_t minterm(uint8_t lf, uint16_t a, uint16_t b, uint16_t c) {
    uint16_t d = 0;
    if (lf & 0x80) d |=  a &  b &  c;
    if (lf & 0x40) d |=  a &  b & ~c;
    if (lf & 0x20) d |=  a & ~b &  c;
    if (lf & 0x10) d |=  a & ~b & ~c;
    if (lf & 0x08) d |= ~a &  b &  c;
    if (lf & 0x04) d |= ~a &  b & ~c;
    if (lf & 0x02) d |= ~a & ~b &  c;
    if (lf & 0x01) d |= ~a & ~b & ~c;
    return d;
}

void blitter_size(uint16_t bltsize) {
    int alto  = bltsize >> 6;    if (alto  == 0) alto  = 1024;
    int ancho = bltsize & 0x3F;  if (ancho == 0) ancho = 64;

    int usa_a = blt.con0 & 0x800, usa_b = blt.con0 & 0x400;
    int usa_c = blt.con0 & 0x200, usa_d = blt.con0 & 0x100;
    int ash = blt.con0 >> 12, bsh = blt.con1 >> 12;
    int desc = blt.con1 & 2;              // modo descendente
    uint8_t lf = (uint8_t)blt.con0;
    int paso = desc ? -2 : 2;

    for (int y = 0; y < alto; y++) {
        for (int x = 0; x < ancho; x++) {
            uint16_t a = usa_a ? rd16(blt.apt) : blt.adat;
            uint16_t b = usa_b ? rd16(blt.bpt) : blt.bdat;
            uint16_t c = usa_c ? rd16(blt.cpt) : blt.cdat;
            if (usa_a) blt.apt += paso;
            if (usa_b) blt.bpt += paso;
            if (usa_c) blt.cpt += paso;

            uint16_t am = a;
            if (x == 0)         am &= blt.afwm;
            if (x == ancho - 1) am &= blt.alwm;

            uint16_t as, bs;
            if (!desc) {
                as = (uint16_t)((((uint32_t)a_ant << 16) | am) >> ash);
                bs = (uint16_t)((((uint32_t)b_ant << 16) | b)  >> bsh);
            } else {
                as = (uint16_t)((((uint32_t)am << 16) | a_ant) >> (16 - ash));
                bs = (uint16_t)((((uint32_t)b  << 16) | b_ant) >> (16 - bsh));
            }
            a_ant = am;
            b_ant = b;

            uint16_t d = minterm(lf, as, bs, c);
            if (usa_d) { wr16(blt.dpt, d); blt.dpt += paso; }
        }
        int s = desc ? -1 : 1;
        if (usa_a) blt.apt += s * blt.amod;
        if (usa_b) blt.bpt += s * blt.bmod;
        if (usa_c) blt.cpt += s * blt.cmod;
        if (usa_d) blt.dpt += s * blt.dmod;
    }
}
