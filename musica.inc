// Generado por traductor.py a partir del desensamblado del motor: no editar a mano.
#ifndef M_ENTRA
#define M_ENTRA(x)
#endif
static void m_bcf0(void);
static void m_bd2c(void);
static void m_bdb4(void);
static void m_bdda(void);
static void m_bea2(void);
static void m_bf6a(void);
static void m_bf8e(void);
static void m_c026(void);
static void m_c090(void);
static void m_c0a8(void);
static void m_c0c0(void);
static void m_c100(void);
static void m_c1da(void);
static void m_c236(void);
static void m_c27e(void);
static void m_c2bc(void);
static void m_c2ea(void);
static void m_c384(void);
static void m_c3fa(void);
static void m_c43e(void);
static void m_c4ba(void);
static void m_c584(void);
static void m_c5a8(void);
static void m_c640(void);
static void m_c66a(void);
static void m_bcf0(void) {
    M_ENTRA(0xbcf0);
    /* bcf0 bsr.w 0x0000c384 */ { m_c384(); }
    /* bcf4 move.l D0,-(SP) */ { uint32_t v = (uint32_t)D[0]; A[7] -= 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[7], (uint32_t)(v)); }
    /* bcf6 sf (0x0000c7aa).l */ { m_wr8(0xC7AAu, (uint8_t)((0) ? 0xFF : 0)); }
    /* bcfc addq.b #0x1,(0x0000c7a8).l */ { uint8_t s = (uint8_t)1u; uint32_t ad = 0xC7A8u; uint8_t d = m_rd8(ad); uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; m_wr8(ad, (uint8_t)(r)); }
    /* bd02 move.b (0x0000c7a8).l,D0b */ { uint8_t v = m_rd8(0xC7A8u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bd08 cmp.b (0x0000c7a6).l,D0b */ { uint8_t s = m_rd8(0xC7A6u); uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bd0e blt.b 0x0000bd1e */ { if ((fN != fV)) goto L_bd1e; }
    /* bd10 clr.b (0x0000c7a8).l */ { m_wr8(0xC7A8u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* bd16 bsr.w 0x0000bd2c */ { m_bd2c(); }
    /* bd1a move.l (SP)+,D0 */ { uint32_t e0 = A[7]; uint32_t v = m_rd32(e0); A[7] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* bd1c rts  */ { return; }
L_bd1e:;
    /* bd1e st (0x0000c7aa).l */ { m_wr8(0xC7AAu, (uint8_t)((1) ? 0xFF : 0)); }
    /* bd24 bsr.w 0x0000c026 */ { m_c026(); }
    /* bd28 move.l (SP)+,D0 */ { uint32_t e0 = A[7]; uint32_t v = m_rd32(e0); A[7] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* bd2a rts  */ { return; }
}
static void m_bd2c(void) {
    M_ENTRA(0xbd2c);
    /* bd2c movem.l {  A6 A5 A4 A3 A2 A1 A0 D4 D3 D2 D1 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[4]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[3]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[2]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[0]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[4]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[3]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[2]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* bd30 lea (0xcbb4).l,A0 */ { A[0] = 0xCBB4u; }
    /* bd36 lea (0xc,A0),A3 */ { A[3] = (A[0] + (uint32_t)(12)); }
    /* bd3a lea (0x3b8,A0),A2 */ { A[2] = (A[0] + (uint32_t)(952)); }
    /* bd3e lea (0x43c,A0),A0 */ { A[0] = (A[0] + (uint32_t)(1084)); }
    /* bd42 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* bd44 moveq 0x0,D1 */ { D[1] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* bd46 move.b (0xa5f,PC),D0b */ { uint8_t v = m_rd8(0xC7A7u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bd4a move.b (0x0,A2,D0w*0x1),D1b */ { uint8_t v = m_rd8(((A[2] + (uint32_t)(0)) + (uint32_t)(int32_t)(int16_t)D[0] * 1)); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bd4e asl.l #0x8,D1 */ { uint32_t v = D[1]; int n = 8; fC = 0; fV = 0; for (int k = 0; k < n; k++) { uint32_t o2 = v; fC = fX = (v >> 31) & 1; v = (v << 1) & 0xFFFFFFFFu; if ((o2 ^ v) & 0x80000000u) fV = 1; } fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; D[1] = v; }
    /* bd50 asl.l #0x2,D1 */ { uint32_t v = D[1]; int n = 2; fC = 0; fV = 0; for (int k = 0; k < n; k++) { uint32_t o2 = v; fC = fX = (v >> 31) & 1; v = (v << 1) & 0xFFFFFFFFu; if ((o2 ^ v) & 0x80000000u) fV = 1; } fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; D[1] = v; }
    /* bd52 add.w (0xa46,PC),D1w */ { uint16_t s = m_rd16(0xC79Au); uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* bd56 andi.w #0x8,(0x0000c79c).l */ { uint16_t s = (uint16_t)0x8u; uint32_t ad = 0xC79Cu; uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* bd5e lea (0xdff0a0).l,A5 */ { A[5] = 0xDFF0A0u; }
    /* bd64 lea (0x9c4,PC),A6 */ { A[6] = 0xC72Au; }
    /* bd68 bsr.w 0x0000bea2 */ { m_bea2(); }
    /* bd6c bsr.w 0x0000bf8e */ { m_bf8e(); }
    /* bd70 lea (0xdff0b0).l,A5 */ { A[5] = 0xDFF0B0u; }
    /* bd76 lea (0x9ce,PC),A6 */ { A[6] = 0xC746u; }
    /* bd7a bsr.w 0x0000bea2 */ { m_bea2(); }
    /* bd7e bsr.w 0x0000bf8e */ { m_bf8e(); }
    /* bd82 lea (0xdff0c0).l,A5 */ { A[5] = 0xDFF0C0u; }
    /* bd88 lea (0x9d8,PC),A6 */ { A[6] = 0xC762u; }
    /* bd8c bsr.w 0x0000bea2 */ { m_bea2(); }
    /* bd90 bsr.w 0x0000bf8e */ { m_bf8e(); }
    /* bd94 tst.b (0x0000c7ab).l */ { { uint8_t v = m_rd8(0xC7ABu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* bd9a beq.b 0x0000bdae */ { if (fZ) goto L_bdae; }
    /* bd9c lea (0xdff0d0).l,A5 */ { A[5] = 0xDFF0D0u; }
    /* bda2 lea (0x9da,PC),A6 */ { A[6] = 0xC77Eu; }
    /* bda6 bsr.w 0x0000bea2 */ { m_bea2(); }
    /* bdaa bsr.w 0x0000bf8e */ { m_bf8e(); }
L_bdae:;
    /* bdae movem.l (SP)+,{ D0 D1 D2 D3 D4 A0 A1 A2 A3 A4 A5 A6} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[1] = m_rd32(A[7]); A[7] += 4; D[2] = m_rd32(A[7]); A[7] += 4; D[3] = m_rd32(A[7]); A[7] += 4; D[4] = m_rd32(A[7]); A[7] += 4; A[0] = m_rd32(A[7]); A[7] += 4; A[1] = m_rd32(A[7]); A[7] += 4; A[2] = m_rd32(A[7]); A[7] += 4; A[3] = m_rd32(A[7]); A[7] += 4; A[4] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
    /* bdb2 rts  */ { return; }
}
static void m_bdb4(void) {
    M_ENTRA(0xbdb4);
    /* bdb4 tst.b (0x0000c7b3).l */ { { uint8_t v = m_rd8(0xC7B3u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* bdba beq.b 0x0000bdc4 */ { if (fZ) goto L_bdc4; }
    /* bdbc tst.b (0x0000c7aa).l */ { { uint8_t v = m_rd8(0xC7AAu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* bdc2 bne.b 0x0000bdd8 */ { if (!fZ) goto L_bdd8; }
L_bdc4:;
    /* bdc4 move.l D0,-(SP) */ { uint32_t v = (uint32_t)D[0]; A[7] -= 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[7], (uint32_t)(v)); }
    /* bdc6 move.w (0x0000c79c).l,D0w */ { uint16_t v = m_rd16(0xC79Cu); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bdcc ori.w #-0x8000,D0w */ { uint16_t s = (uint16_t)0x8000u; uint16_t r = (uint16_t)((uint16_t)D[0] | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* bdd0 move.w D0w,(0x00dff096).l */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xDFF096u, (uint16_t)(v)); }
    /* bdd6 move.l (SP)+,D0 */ { uint32_t e0 = A[7]; uint32_t v = m_rd32(e0); A[7] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
L_bdd8:;
    /* bdd8 rts  */ { return; }
}
static void m_bdda(void) {
    M_ENTRA(0xbdda);
    /* bdda bsr.w 0x0000c43e */ { m_c43e(); }
    /* bdde tst.b (0x0000c7aa).l */ { { uint8_t v = m_rd8(0xC7AAu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* bde4 bne.w 0x0000bea0 */ { if (!fZ) goto L_bea0; }
    /* bde8 movem.l {  A6 A5 D1 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* bdec tst.b (0x0000c7ab).l */ { { uint8_t v = m_rd8(0xC7ABu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* bdf2 beq.b 0x0000be0c */ { if (fZ) goto L_be0c; }
    /* bdf4 lea (0xdff0d0).l,A5 */ { A[5] = 0xDFF0D0u; }
    /* bdfa lea (0x982,PC),A6 */ { A[6] = 0xC77Eu; }
    /* bdfe move.l (0xa,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(10))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* be02 move.w (0xe,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(14))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* be08 bsr.w 0x0000c090 */ { m_c090(); }
L_be0c:;
    /* be0c lea (0xdff0c0).l,A5 */ { A[5] = 0xDFF0C0u; }
    /* be12 lea (0x94e,PC),A6 */ { A[6] = 0xC762u; }
    /* be16 move.l (0xa,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(10))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* be1a move.w (0xe,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(14))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* be20 bsr.w 0x0000c090 */ { m_c090(); }
    /* be24 lea (0xdff0b0).l,A5 */ { A[5] = 0xDFF0B0u; }
    /* be2a lea (0x91a,PC),A6 */ { A[6] = 0xC746u; }
    /* be2e move.l (0xa,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(10))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* be32 move.w (0xe,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(14))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* be38 bsr.w 0x0000c090 */ { m_c090(); }
    /* be3c lea (0xdff0a0).l,A5 */ { A[5] = 0xDFF0A0u; }
    /* be42 lea (0x8e6,PC),A6 */ { A[6] = 0xC72Au; }
    /* be46 move.l (0xa,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(10))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* be4a move.w (0xe,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(14))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* be50 bsr.w 0x0000c090 */ { m_c090(); }
    /* be54 addi.w #0x10,(0x0000c79a).l */ { uint16_t s = (uint16_t)0x10u; uint32_t ad = 0xC79Au; uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* be5c cmpi.w #0x400,(0x0000c79a).l */ { uint16_t s = (uint16_t)0x400u; uint16_t d = m_rd16(0xC79Au); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* be64 bne.b 0x0000be94 */ { if (!fZ) goto L_be94; }
L_be66:;
    /* be66 clr.w (0x0000c79a).l */ { m_wr16(0xC79Au, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* be6c clr.b (0x0000c7a9).l */ { m_wr8(0xC7A9u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* be72 addq.b #0x1,(0x0000c7a7).l */ { uint8_t s = (uint8_t)1u; uint32_t ad = 0xC7A7u; uint8_t d = m_rd8(ad); uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; m_wr8(ad, (uint8_t)(r)); }
    /* be78 andi.b #0x7f,(0x0000c7a7).l */ { uint8_t s = (uint8_t)0x7Fu; uint32_t ad = 0xC7A7u; uint8_t r = (uint8_t)(m_rd8(ad) & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; m_wr8(ad, (uint8_t)(r)); }
    /* be80 move.b (0x0000c7a7).l,D1b */ { uint8_t v = m_rd8(0xC7A7u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* be86 cmp.b (0x0000cf6a).l,D1b */ { uint8_t s = m_rd8(0xCF6Au); uint8_t d = (uint8_t)D[1]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* be8c bne.b 0x0000be94 */ { if (!fZ) goto L_be94; }
    /* be8e clr.b (0x0000c7a7).l */ { m_wr8(0xC7A7u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_be94:;
    /* be94 tst.b (0x0000c7a9).l */ { { uint8_t v = m_rd8(0xC7A9u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* be9a bne.b 0x0000be66 */ { if (!fZ) goto L_be66; }
    /* be9c movem.l (SP)+,{ D0 D1 A5 A6} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[1] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
L_bea0:;
    /* bea0 rts  */ { return; }
}
static void m_bea2(void) {
    M_ENTRA(0xbea2);
    /* bea2 move.l (0x0,A0,D1*0x1),(A6) */ { uint32_t v = m_rd32(((A[0] + (uint32_t)(0)) + D[1] * 1)); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[6], (uint32_t)(v)); }
    /* bea6 addq.l #0x4,D1 */ { uint32_t s = (uint32_t)4u; uint32_t d = D[1]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[1] = r; }
    /* bea8 moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* beaa move.b (0x2,A6),D2b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* beae andi.b #-0x10,D2b */ { uint8_t s = (uint8_t)0xF0u; uint8_t r = (uint8_t)((uint8_t)D[2] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* beb2 lsr.b #0x4,D2b */ { uint32_t v = (uint8_t)D[2]; int n = 4; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* beb4 move.b (A6),D0b */ { uint8_t v = m_rd8(A[6]); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* beb6 andi.b #-0x10,D0b */ { uint8_t s = (uint8_t)0xF0u; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* beba or.b D0b,D2b */ { uint8_t s = (uint8_t)D[0]; uint8_t r = (uint8_t)((uint8_t)D[2] | s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* bebc beq.b 0x0000bf16 */ { if (fZ) goto L_bf16; }
    /* bebe moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* bec0 lea (0x7ec,PC),A1 */ { A[1] = 0xC6AEu; }
    /* bec4 move.l D2,D4 */ { uint32_t v = (uint32_t)D[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[4] = v; }
    /* bec6 subq.l #0x1,D2 */ { uint32_t s = (uint32_t)1u; uint32_t d = D[2]; uint32_t r = (uint32_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[2] = r; }
    /* bec8 asl.l #0x2,D2 */ { uint32_t v = D[2]; int n = 2; fC = 0; fV = 0; for (int k = 0; k < n; k++) { uint32_t o2 = v; fC = fX = (v >> 31) & 1; v = (v << 1) & 0xFFFFFFFFu; if ((o2 ^ v) & 0x80000000u) fV = 1; } fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; D[2] = v; }
    /* beca mulu.w #0x1e,D4 */ { D[4] = (uint32_t)(uint16_t)D[4] * (uint32_t)(uint16_t)0x1Eu; fN = ((D[4]) & 0x80000000u) != 0; fZ = ((D[4]) & 0xFFFFFFFFu) == 0; fV = fC = 0; }
    /* bece move.l (0x0,A1,D2*0x1),(0x4,A6) */ { uint32_t v = m_rd32(((A[1] + (uint32_t)(0)) + D[2] * 1)); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[6] + (uint32_t)(4)), (uint32_t)(v)); }
    /* bed4 move.w (0x0,A3,D4*0x1),(0x8,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(0)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(8)), (uint16_t)(v)); }
    /* beda move.w (0x2,A3,D4*0x1),(0x12,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(2)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
    /* bee0 move.w (0x4,A3,D4*0x1),D3w */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(4)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[3] = (D[3] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bee4 beq.b 0x0000bf06 */ { if (fZ) goto L_bf06; }
    /* bee6 move.l (0x4,A6),D2 */ { uint32_t v = m_rd32((A[6] + (uint32_t)(4))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[2] = v; }
    /* beea add.w D3w,D3w */ { uint16_t s = (uint16_t)D[3]; uint16_t d = (uint16_t)D[3]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[3] = (D[3] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* beec add.l D3,D2 */ { uint32_t s = (uint32_t)D[3]; uint32_t d = D[2]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[2] = r; }
    /* beee move.l D2,(0xa,A6) */ { uint32_t v = (uint32_t)D[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[6] + (uint32_t)(10)), (uint32_t)(v)); }
    /* bef2 move.w (0x4,A3,D4*0x1),D0w */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(4)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bef6 add.w (0x6,A3,D4*0x1),D0w */ { uint16_t s = m_rd16(((A[3] + (uint32_t)(6)) + D[4] * 1)); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* befa move.w D0w,(0x8,A6) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(8)), (uint16_t)(v)); }
    /* befe move.w (0x6,A3,D4*0x1),(0xe,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(6)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(14)), (uint16_t)(v)); }
    /* bf04 bra.b 0x0000bf16 */ { goto L_bf16; }
L_bf06:;
    /* bf06 move.l (0x4,A6),D2 */ { uint32_t v = m_rd32((A[6] + (uint32_t)(4))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[2] = v; }
    /* bf0a add.l D3,D2 */ { uint32_t s = (uint32_t)D[3]; uint32_t d = D[2]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[2] = r; }
    /* bf0c move.l D2,(0xa,A6) */ { uint32_t v = (uint32_t)D[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[6] + (uint32_t)(10)), (uint32_t)(v)); }
    /* bf10 move.w (0x6,A3,D4*0x1),(0xe,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(6)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(14)), (uint16_t)(v)); }
L_bf16:;
    /* bf16 move.w (A6),D0w */ { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bf18 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* bf1c beq.b 0x0000bf30 */ { if (fZ) goto L_bf30; }
    /* bf1e move.b (0x2,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bf22 andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* bf26 cmpi.b #0x3,D0b */ { uint8_t s = (uint8_t)0x3u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bf2a bne.b 0x0000bf32 */ { if (!fZ) goto L_bf32; }
    /* bf2c bsr.w 0x0000bf6a */ { m_bf6a(); }
L_bf30:;
    /* bf30 rts  */ { return; }
L_bf32:;
    /* bf32 move.w (A6),(0x10,A6) */ { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(16)), (uint16_t)(v)); }
    /* bf36 andi.w #0xfff,(0x10,A6) */ { uint16_t s = (uint16_t)0xFFFu; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* bf3c move.w (0x14,A6),(0x00dff096).l */ { uint16_t v = m_rd16((A[6] + (uint32_t)(20))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xDFF096u, (uint16_t)(v)); }
    /* bf44 clr.b (0x1b,A6) */ { m_wr8((A[6] + (uint32_t)(27)), (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* bf48 move.l (0x4,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(4))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* bf4c move.w (0x8,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(8))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* bf52 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bf56 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* bf5a move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* bf5e move.w (0x14,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(20))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bf62 or.w D0w,(0x0000c79c).l */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = 0xC79Cu; uint16_t r = (uint16_t)(m_rd16(ad) | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* bf68 rts  */ { return; }
}
static void m_bf6a(void) {
    M_ENTRA(0xbf6a);
    /* bf6a move.w (A6),D2w */ { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bf6c andi.w #0xfff,D2w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[2] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* bf70 move.w D2w,(0x18,A6) */ { uint16_t v = (uint16_t)D[2]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(v)); }
    /* bf74 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* bf78 sf (0x16,A6) */ { m_wr8((A[6] + (uint32_t)(22)), (uint8_t)((0) ? 0xFF : 0)); }
    /* bf7c cmp.w D0w,D2w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[2]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* bf7e beq.b 0x0000bf88 */ { if (fZ) goto L_bf88; }
    /* bf80 bge.b 0x0000bf8c */ { if ((fN == fV)) goto L_bf8c; }
    /* bf82 st (0x16,A6) */ { m_wr8((A[6] + (uint32_t)(22)), (uint8_t)((1) ? 0xFF : 0)); }
    /* bf86 rts  */ { return; }
L_bf88:;
    /* bf88 clr.w (0x18,A6) */ { m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_bf8c:;
    /* bf8c rts  */ { return; }
}
static void m_bf8e(void) {
    M_ENTRA(0xbf8e);
    /* bf8e move.b (0x2,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bf92 andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* bf96 cmpi.b #0xe,D0b */ { uint8_t s = (uint8_t)0xEu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bf9a beq.b 0x0000bfb6 */ { if (fZ) goto L_bfb6; }
    /* bf9c cmpi.b #0xd,D0b */ { uint8_t s = (uint8_t)0xDu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bfa0 beq.b 0x0000bfd0 */ { if (fZ) goto L_bfd0; }
    /* bfa2 cmpi.b #0xb,D0b */ { uint8_t s = (uint8_t)0xBu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bfa6 beq.b 0x0000bfd8 */ { if (fZ) goto L_bfd8; }
    /* bfa8 cmpi.b #0xc,D0b */ { uint8_t s = (uint8_t)0xCu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bfac beq.b 0x0000bfec */ { if (fZ) goto L_bfec; }
    /* bfae cmpi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bfb2 beq.b 0x0000c00e */ { if (fZ) goto L_c00e; }
    /* bfb4 rts  */ { return; }
L_bfb6:;
    /* bfb6 tst.b (0x3,A6) */ { { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* bfba bne.b 0x0000bfc6 */ { if (!fZ) goto L_bfc6; }
    /* bfbc bclr.b #0x1,(0x00bfe001).l */ { uint32_t ad = 0xBFE001u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 1; fZ = (v & bm) == 0; m_wr8(ad, (uint8_t)(v & ~bm)); }
    /* bfc4 rts  */ { return; }
L_bfc6:;
    /* bfc6 bset.b #0x1,(0x00bfe001).l */ { uint32_t ad = 0xBFE001u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 1; fZ = (v & bm) == 0; m_wr8(ad, (uint8_t)(v | bm)); }
    /* bfce rts  */ { return; }
L_bfd0:;
    /* bfd0 st (0x0000c7a9).l */ { m_wr8(0xC7A9u, (uint8_t)((1) ? 0xFF : 0)); }
    /* bfd6 rts  */ { return; }
L_bfd8:;
    /* bfd8 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bfdc subq.b #0x1,D0b */ { uint8_t s = (uint8_t)1u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* bfde move.b D0b,(0x0000c7a7).l */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8(0xC7A7u, (uint8_t)(v)); }
    /* bfe4 st (0x0000c7a9).l */ { m_wr8(0xC7A9u, (uint8_t)((1) ? 0xFF : 0)); }
    /* bfea rts  */ { return; }
L_bfec:;
    /* bfec moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* bfee move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* bff2 cmpi.b #0x40,D0b */ { uint8_t s = (uint8_t)0x40u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* bff6 ble.b 0x0000bffa */ { if ((fZ || fN != fV)) goto L_bffa; }
    /* bff8 moveq 0x40,D0 */ { D[0] = (uint32_t)(64); fN = 0; fZ = 0; fV = fC = 0; }
L_bffa:;
    /* bffa cmp.w (0x0000c7a0).l,D0w */ { uint16_t s = m_rd16(0xC7A0u); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c000 ble.b 0x0000c008 */ { if ((fZ || fN != fV)) goto L_c008; }
    /* c002 move.w (0x0000c7a0).l,D0w */ { uint16_t v = m_rd16(0xC7A0u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
L_c008:;
    /* c008 move.w D0w,(0x12,A6) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
    /* c00c rts  */ { return; }
L_c00e:;
    /* c00e move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c012 andi.b #0x1f,D0b */ { uint8_t s = (uint8_t)0x1Fu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c016 beq.b 0x0000c024 */ { if (fZ) goto L_c024; }
    /* c018 clr.b (0x0000c7a8).l */ { m_wr8(0xC7A8u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* c01e move.b D0b,(0x0000c7a6).l */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8(0xC7A6u, (uint8_t)(v)); }
L_c024:;
    /* c024 rts  */ { return; }
}
static void m_c026(void) {
    M_ENTRA(0xc026);
    /* c026 movem.l {  A6 A5 A4 D3 D2 D1 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[4]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[3]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[2]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* c02a lea (0x6fe,PC),A6 */ { A[6] = 0xC72Au; }
    /* c02e lea (0xdff0a0).l,A5 */ { A[5] = 0xDFF0A0u; }
    /* c034 bsr.w 0x0000c0c0 */ { m_c0c0(); }
    /* c038 move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* c03c bsr.w 0x0000c090 */ { m_c090(); }
    /* c040 lea (0x704,PC),A6 */ { A[6] = 0xC746u; }
    /* c044 lea (0xdff0b0).l,A5 */ { A[5] = 0xDFF0B0u; }
    /* c04a bsr.w 0x0000c0c0 */ { m_c0c0(); }
    /* c04e move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* c052 bsr.w 0x0000c090 */ { m_c090(); }
    /* c056 lea (0x70a,PC),A6 */ { A[6] = 0xC762u; }
    /* c05a lea (0xdff0c0).l,A5 */ { A[5] = 0xDFF0C0u; }
    /* c060 bsr.w 0x0000c0c0 */ { m_c0c0(); }
    /* c064 move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* c068 bsr.w 0x0000c090 */ { m_c090(); }
    /* c06c tst.b (0x0000c7ab).l */ { { uint8_t v = m_rd8(0xC7ABu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c072 beq.b 0x0000c08a */ { if (fZ) goto L_c08a; }
    /* c074 lea (0x708,PC),A6 */ { A[6] = 0xC77Eu; }
    /* c078 lea (0xdff0d0).l,A5 */ { A[5] = 0xDFF0D0u; }
    /* c07e bsr.w 0x0000c0c0 */ { m_c0c0(); }
    /* c082 move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* c086 bsr.w 0x0000c090 */ { m_c090(); }
L_c08a:;
    /* c08a movem.l (SP)+,{ D0 D1 D2 D3 A4 A5 A6} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[1] = m_rd32(A[7]); A[7] += 4; D[2] = m_rd32(A[7]); A[7] += 4; D[3] = m_rd32(A[7]); A[7] += 4; A[4] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
    /* c08e rts  */ { return; }
}
static void m_c090(void) {
    M_ENTRA(0xc090);
    /* c090 move.w (0x0000c7a0).l,D0w */ { uint16_t v = m_rd16(0xC7A0u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c096 cmp.w (0x12,A6),D0w */ { uint16_t s = m_rd16((A[6] + (uint32_t)(18))); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c09a bge.b 0x0000c0a0 */ { if ((fN == fV)) goto L_c0a0; }
    /* c09c move.w D0w,(0x12,A6) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
L_c0a0:;
    /* c0a0 move.w (0x12,A6),(0x8,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(18))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(8)), (uint16_t)(v)); }
    /* c0a6 rts  */ { return; }
}
static void m_c0a8(void) {
    M_ENTRA(0xc0a8);
    /* c0a8 move.w (0x0000c7a2).l,D0w */ { uint16_t v = m_rd16(0xC7A2u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c0ae cmp.w (0x12,A6),D0w */ { uint16_t s = m_rd16((A[6] + (uint32_t)(18))); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c0b2 bge.b 0x0000c0b8 */ { if ((fN == fV)) goto L_c0b8; }
    /* c0b4 move.w D0w,(0x12,A6) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
L_c0b8:;
    /* c0b8 move.w (0x12,A6),(0x8,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(18))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(8)), (uint16_t)(v)); }
    /* c0be rts  */ { return; }
}
static void m_c0c0(void) {
    M_ENTRA(0xc0c0);
    /* c0c0 move.w (0x2,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(2))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c0c4 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c0c8 beq.w 0x0000c100 */ { if (fZ) goto L_c100; }
    /* c0cc move.b (0x2,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c0d0 andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c0d4 beq.w 0x0000c128 */ { if (fZ) goto L_c128; }
    /* c0d8 cmpi.b #0x1,D0b */ { uint8_t s = (uint8_t)0x1u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c0dc beq.w 0x0000c2bc */ { if (fZ) goto L_c2bc; }
    /* c0e0 cmpi.b #0x2,D0b */ { uint8_t s = (uint8_t)0x2u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c0e4 beq.w 0x0000c2ea */ { if (fZ) goto L_c2ea; }
    /* c0e8 cmpi.b #0x3,D0b */ { uint8_t s = (uint8_t)0x3u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c0ec beq.w 0x0000c1da */ { if (fZ) goto L_c1da; }
    /* c0f0 cmpi.b #0x4,D0b */ { uint8_t s = (uint8_t)0x4u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c0f4 beq.w 0x0000c236 */ { if (fZ) goto L_c236; }
    /* c0f8 cmpi.b #0xa,D0b */ { uint8_t s = (uint8_t)0xAu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c0fc beq.w 0x0000c27e */ { if (fZ) goto L_c27e; }
L_c100:;
    /* c100 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c104 rts  */ { return; }
L_c128:;
    /* c128 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c12a move.b (0x0000c7a8).l,D0b */ { uint8_t v = m_rd8(0xC7A8u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c130 move.b (0xc106,PC,D0w*0x1),D0b */ { uint8_t v = m_rd8((0xC106u + (uint32_t)(int32_t)(int16_t)D[0] * 1)); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c134 beq.b 0x0000c152 */ { if (fZ) goto L_c152; }
    /* c136 cmpi.w #0x2,D0w */ { uint16_t s = (uint16_t)0x2u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c13a beq.b 0x0000c146 */ { if (fZ) goto L_c146; }
    /* c13c moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c13e move.b (0x3,A6),D2b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c142 lsr.b #0x4,D2b */ { uint32_t v = (uint8_t)D[2]; int n = 4; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c144 bra.b 0x0000c158 */ { goto L_c158; }
L_c146:;
    /* c146 moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c148 move.b (0x3,A6),D2b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c14c andi.b #0xf,D2b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[2] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c150 bra.b 0x0000c158 */ { goto L_c158; }
L_c152:;
    /* c152 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c156 rts  */ { return; }
L_c158:;
    /* c158 add.w D2w,D2w */ { uint16_t s = (uint16_t)D[2]; uint16_t d = (uint16_t)D[2]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c15a move.w (0x10,A6),D1w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c15e lea (0x1d8,PC),A4 */ { A[4] = 0xC338u; }
    /* c162 moveq 0x24,D3 */ { D[3] = (uint32_t)(36); fN = 0; fZ = 0; fV = fC = 0; }
L_c164:;
    /* c164 move.w (0x0,A4,D2w*0x1),D0w */ { uint16_t v = m_rd16(((A[4] + (uint32_t)(0)) + (uint32_t)(int32_t)(int16_t)D[2] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c168 cmp.w (A4)+,D1w */ { uint32_t e0 = A[4]; uint16_t s = m_rd16(e0); uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; A[4] += 2; }
    /* c16a dbge D3w,0x0000c164 */ { if (!((fN == fV))) { uint16_t w = (uint16_t)(D[3] - 1); D[3] = (D[3] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_c164; } }
    /* c16e rts  */ { return; }
L_c1da:;
    /* c1da move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1de beq.b 0x0000c1e8 */ { if (fZ) goto L_c1e8; }
    /* c1e0 move.b D0b,(0x17,A6) */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8((A[6] + (uint32_t)(23)), (uint8_t)(v)); }
    /* c1e4 clr.b (0x3,A6) */ { m_wr8((A[6] + (uint32_t)(3)), (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c1e8:;
    /* c1e8 tst.w (0x18,A6) */ { { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; } }
    /* c1ec beq.b 0x0000c212 */ { if (fZ) goto L_c212; }
    /* c1ee moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c1f0 move.b (0x17,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(23))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1f4 tst.b (0x16,A6) */ { { uint8_t v = m_rd8((A[6] + (uint32_t)(22))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c1f8 bne.b 0x0000c218 */ { if (!fZ) goto L_c218; }
    /* c1fa add.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c1fe move.w (0x18,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c202 cmp.w (0x10,A6),D0w */ { uint16_t s = m_rd16((A[6] + (uint32_t)(16))); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c206 bgt.b 0x0000c212 */ { if ((!fZ && fN == fV)) goto L_c212; }
    /* c208 move.w (0x18,A6),(0x10,A6) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(16)), (uint16_t)(v)); }
    /* c20e clr.w (0x18,A6) */ { m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c212:;
    /* c212 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c216 rts  */ { return; }
L_c218:;
    /* c218 sub.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c21c move.w (0x18,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c220 cmp.w (0x10,A6),D0w */ { uint16_t s = m_rd16((A[6] + (uint32_t)(16))); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c224 blt.b 0x0000c230 */ { if ((fN != fV)) goto L_c230; }
    /* c226 move.w (0x18,A6),(0x10,A6) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(16)), (uint16_t)(v)); }
    /* c22c clr.w (0x18,A6) */ { m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c230:;
    /* c230 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c234 rts  */ { return; }
L_c236:;
    /* c236 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c23a beq.b 0x0000c240 */ { if (fZ) goto L_c240; }
    /* c23c move.b D0b,(0x1a,A6) */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8((A[6] + (uint32_t)(26)), (uint8_t)(v)); }
L_c240:;
    /* c240 move.b (0x1b,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(27))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c244 lea (0xd2,PC),A4 */ { A[4] = 0xC318u; }
    /* c248 lsr.w #0x2,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c24a andi.w #0x1f,D0w */ { uint16_t s = (uint16_t)0x1Fu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c24e moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c250 move.b (0x0,A4,D0w*0x1),D2b */ { uint8_t v = m_rd8(((A[4] + (uint32_t)(0)) + (uint32_t)(int32_t)(int16_t)D[0] * 1)); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c254 move.b (0x1a,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(26))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c258 andi.w #0xf,D0w */ { uint16_t s = (uint16_t)0xFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c25c mulu.w D0w,D2 */ { D[2] = (uint32_t)(uint16_t)D[2] * (uint32_t)(uint16_t)D[0]; fN = ((D[2]) & 0x80000000u) != 0; fZ = ((D[2]) & 0xFFFFFFFFu) == 0; fV = fC = 0; }
    /* c25e lsr.w #0x6,D2w */ { uint32_t v = (uint16_t)D[2]; int n = 6; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c260 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c264 tst.b (0x1b,A6) */ { { uint8_t v = m_rd8((A[6] + (uint32_t)(27))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c268 bmi.b 0x0000c26c */ { if (fN) goto L_c26c; }
    /* c26a neg.w D2w */ { uint16_t d = (uint16_t)D[2]; uint16_t r = (uint16_t)(0 - d); fC = fX = d != 0; fV = (d & r & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
L_c26c:;
    /* c26c sub.w D2w,D0w */ { uint16_t s = (uint16_t)D[2]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c26e move.b (0x1a,A6),D1b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(26))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c272 lsr.w #0x2,D1w */ { uint32_t v = (uint16_t)D[1]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c274 andi.w #0x3c,D1w */ { uint16_t s = (uint16_t)0x3Cu; uint16_t r = (uint16_t)((uint16_t)D[1] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c278 add.b D1b,(0x1b,A6) */ { uint8_t s = (uint8_t)D[1]; uint32_t ad = (A[6] + (uint32_t)(27)); uint8_t d = m_rd8(ad); uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; m_wr8(ad, (uint8_t)(r)); }
    /* c27c rts  */ { return; }
L_c27e:;
    /* c27e moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c280 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c284 lsr.b #0x4,D0b */ { uint32_t v = (uint8_t)D[0]; int n = 4; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c286 tst.b D0b */ { { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c288 beq.b 0x0000c2a2 */ { if (fZ) goto L_c2a2; }
    /* c28a add.w D0w,(0x12,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(18)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c28e cmpi.w #0x40,(0x12,A6) */ { uint16_t s = (uint16_t)0x40u; uint16_t d = m_rd16((A[6] + (uint32_t)(18))); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c294 ble.b 0x0000c29c */ { if ((fZ || fN != fV)) goto L_c29c; }
    /* c296 move.w #0x40,(0x12,A6) */ { uint16_t v = (uint16_t)0x40u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
L_c29c:;
    /* c29c move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2a0 rts  */ { return; }
L_c2a2:;
    /* c2a2 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c2a4 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c2a8 andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c2ac sub.w D0w,(0x12,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(18)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2b0 bpl.b 0x0000c2b6 */ { if (!fN) goto L_c2b6; }
    /* c2b2 clr.w (0x12,A6) */ { m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c2b6:;
    /* c2b6 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2ba rts  */ { return; }
L_c2bc:;
    /* c2bc moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c2be move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c2c2 sub.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2c6 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2ca andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c2ce cmpi.w #0x71,D0w */ { uint16_t s = (uint16_t)0x71u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c2d2 bpl.b 0x0000c2e0 */ { if (!fN) goto L_c2e0; }
    /* c2d4 andi.w #-0x1000,(0x10,A6) */ { uint16_t s = (uint16_t)0xF000u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2da ori.w #0x71,(0x10,A6) */ { uint16_t s = (uint16_t)0x71u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
L_c2e0:;
    /* c2e0 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2e4 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c2e8 rts  */ { return; }
L_c2ea:;
    /* c2ea moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c2ec move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c2f0 add.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2f4 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2f8 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c2fc cmpi.w #0x358,D0w */ { uint16_t s = (uint16_t)0x358u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c300 bmi.b 0x0000c30e */ { if (fN) goto L_c30e; }
    /* c302 andi.w #-0x1000,(0x10,A6) */ { uint16_t s = (uint16_t)0xF000u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c308 ori.w #0x358,(0x10,A6) */ { uint16_t s = (uint16_t)0x358u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
L_c30e:;
    /* c30e move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c312 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c316 rts  */ { return; }
}
static void m_c100(void) {
    M_ENTRA(0xc100);
    /* c100 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c104 rts  */ { return; }
}
static void m_c1da(void) {
    M_ENTRA(0xc1da);
    /* c1da move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1de beq.b 0x0000c1e8 */ { if (fZ) goto L_c1e8; }
    /* c1e0 move.b D0b,(0x17,A6) */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8((A[6] + (uint32_t)(23)), (uint8_t)(v)); }
    /* c1e4 clr.b (0x3,A6) */ { m_wr8((A[6] + (uint32_t)(3)), (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c1e8:;
    /* c1e8 tst.w (0x18,A6) */ { { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; } }
    /* c1ec beq.b 0x0000c212 */ { if (fZ) goto L_c212; }
    /* c1ee moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c1f0 move.b (0x17,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(23))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1f4 tst.b (0x16,A6) */ { { uint8_t v = m_rd8((A[6] + (uint32_t)(22))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c1f8 bne.b 0x0000c218 */ { if (!fZ) goto L_c218; }
    /* c1fa add.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c1fe move.w (0x18,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c202 cmp.w (0x10,A6),D0w */ { uint16_t s = m_rd16((A[6] + (uint32_t)(16))); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c206 bgt.b 0x0000c212 */ { if ((!fZ && fN == fV)) goto L_c212; }
    /* c208 move.w (0x18,A6),(0x10,A6) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(16)), (uint16_t)(v)); }
    /* c20e clr.w (0x18,A6) */ { m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c212:;
    /* c212 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c216 rts  */ { return; }
L_c218:;
    /* c218 sub.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c21c move.w (0x18,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c220 cmp.w (0x10,A6),D0w */ { uint16_t s = m_rd16((A[6] + (uint32_t)(16))); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c224 blt.b 0x0000c230 */ { if ((fN != fV)) goto L_c230; }
    /* c226 move.w (0x18,A6),(0x10,A6) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(24))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(16)), (uint16_t)(v)); }
    /* c22c clr.w (0x18,A6) */ { m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c230:;
    /* c230 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c234 rts  */ { return; }
}
static void m_c236(void) {
    M_ENTRA(0xc236);
    /* c236 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c23a beq.b 0x0000c240 */ { if (fZ) goto L_c240; }
    /* c23c move.b D0b,(0x1a,A6) */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8((A[6] + (uint32_t)(26)), (uint8_t)(v)); }
L_c240:;
    /* c240 move.b (0x1b,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(27))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c244 lea (0xd2,PC),A4 */ { A[4] = 0xC318u; }
    /* c248 lsr.w #0x2,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c24a andi.w #0x1f,D0w */ { uint16_t s = (uint16_t)0x1Fu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c24e moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c250 move.b (0x0,A4,D0w*0x1),D2b */ { uint8_t v = m_rd8(((A[4] + (uint32_t)(0)) + (uint32_t)(int32_t)(int16_t)D[0] * 1)); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c254 move.b (0x1a,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(26))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c258 andi.w #0xf,D0w */ { uint16_t s = (uint16_t)0xFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c25c mulu.w D0w,D2 */ { D[2] = (uint32_t)(uint16_t)D[2] * (uint32_t)(uint16_t)D[0]; fN = ((D[2]) & 0x80000000u) != 0; fZ = ((D[2]) & 0xFFFFFFFFu) == 0; fV = fC = 0; }
    /* c25e lsr.w #0x6,D2w */ { uint32_t v = (uint16_t)D[2]; int n = 6; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c260 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c264 tst.b (0x1b,A6) */ { { uint8_t v = m_rd8((A[6] + (uint32_t)(27))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c268 bmi.b 0x0000c26c */ { if (fN) goto L_c26c; }
    /* c26a neg.w D2w */ { uint16_t d = (uint16_t)D[2]; uint16_t r = (uint16_t)(0 - d); fC = fX = d != 0; fV = (d & r & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
L_c26c:;
    /* c26c sub.w D2w,D0w */ { uint16_t s = (uint16_t)D[2]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c26e move.b (0x1a,A6),D1b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(26))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c272 lsr.w #0x2,D1w */ { uint32_t v = (uint16_t)D[1]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c274 andi.w #0x3c,D1w */ { uint16_t s = (uint16_t)0x3Cu; uint16_t r = (uint16_t)((uint16_t)D[1] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c278 add.b D1b,(0x1b,A6) */ { uint8_t s = (uint8_t)D[1]; uint32_t ad = (A[6] + (uint32_t)(27)); uint8_t d = m_rd8(ad); uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; m_wr8(ad, (uint8_t)(r)); }
    /* c27c rts  */ { return; }
}
static void m_c27e(void) {
    M_ENTRA(0xc27e);
    /* c27e moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c280 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c284 lsr.b #0x4,D0b */ { uint32_t v = (uint8_t)D[0]; int n = 4; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c286 tst.b D0b */ { { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c288 beq.b 0x0000c2a2 */ { if (fZ) goto L_c2a2; }
    /* c28a add.w D0w,(0x12,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(18)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c28e cmpi.w #0x40,(0x12,A6) */ { uint16_t s = (uint16_t)0x40u; uint16_t d = m_rd16((A[6] + (uint32_t)(18))); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c294 ble.b 0x0000c29c */ { if ((fZ || fN != fV)) goto L_c29c; }
    /* c296 move.w #0x40,(0x12,A6) */ { uint16_t v = (uint16_t)0x40u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
L_c29c:;
    /* c29c move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2a0 rts  */ { return; }
L_c2a2:;
    /* c2a2 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c2a4 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c2a8 andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c2ac sub.w D0w,(0x12,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(18)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2b0 bpl.b 0x0000c2b6 */ { if (!fN) goto L_c2b6; }
    /* c2b2 clr.w (0x12,A6) */ { m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c2b6:;
    /* c2b6 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2ba rts  */ { return; }
}
static void m_c2bc(void) {
    M_ENTRA(0xc2bc);
    /* c2bc moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c2be move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c2c2 sub.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2c6 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2ca andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c2ce cmpi.w #0x71,D0w */ { uint16_t s = (uint16_t)0x71u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c2d2 bpl.b 0x0000c2e0 */ { if (!fN) goto L_c2e0; }
    /* c2d4 andi.w #-0x1000,(0x10,A6) */ { uint16_t s = (uint16_t)0xF000u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2da ori.w #0x71,(0x10,A6) */ { uint16_t s = (uint16_t)0x71u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
L_c2e0:;
    /* c2e0 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2e4 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c2e8 rts  */ { return; }
}
static void m_c2ea(void) {
    M_ENTRA(0xc2ea);
    /* c2ea moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c2ec move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c2f0 add.w D0w,(0x10,A6) */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c2f4 move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c2f8 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c2fc cmpi.w #0x358,D0w */ { uint16_t s = (uint16_t)0x358u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c300 bmi.b 0x0000c30e */ { if (fN) goto L_c30e; }
    /* c302 andi.w #-0x1000,(0x10,A6) */ { uint16_t s = (uint16_t)0xF000u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c308 ori.w #0x358,(0x10,A6) */ { uint16_t s = (uint16_t)0x358u; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
L_c30e:;
    /* c30e move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c312 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c316 rts  */ { return; }
}
static void m_c384(void) {
    M_ENTRA(0xc384);
    /* c384 tst.b (0x0000c7ab).l */ { { uint8_t v = m_rd8(0xC7ABu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c38a beq.b 0x0000c38e */ { if (fZ) goto L_c38e; }
    /* c38c rts  */ { return; }
L_c38e:;
    /* c38e move.l D0,-(SP) */ { uint32_t v = (uint32_t)D[0]; A[7] -= 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[7], (uint32_t)(v)); }
    /* c390 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c392 move.b (0x0000c7ae).l,D0b */ { uint8_t v = m_rd8(0xC7AEu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c398 beq.b 0x0000c3c4 */ { if (fZ) goto L_c3c4; }
    /* c39a addq.b #0x1,D0b */ { uint8_t s = (uint8_t)1u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c39c cmp.b (0x0000cf6a).l,D0b */ { uint8_t s = m_rd8(0xCF6Au); uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c3a2 bcc.b 0x0000c3c4 */ { if (!fC) goto L_c3c4; }
    /* c3a4 subq.b #0x1,D0b */ { uint8_t s = (uint8_t)1u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c3a6 lsl.w #0x2,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c3a8 lsl.w #0x8,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 8; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c3aa sf (0x0000c7ae).l */ { m_wr8(0xC7AEu, (uint8_t)((0) ? 0xFF : 0)); }
    /* c3b0 move.b #0x6,(0x0000c7af).l */ { uint8_t v = (uint8_t)0x6u; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8(0xC7AFu, (uint8_t)(v)); }
    /* c3b8 move.w D0w,(0x0000c79e).l */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xC79Eu, (uint16_t)(v)); }
    /* c3be clr.b (0x0000c7b1).l */ { m_wr8(0xC7B1u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c3c4:;
    /* c3c4 sf (0x0000c7b3).l */ { m_wr8(0xC7B3u, (uint8_t)((0) ? 0xFF : 0)); }
    /* c3ca addq.b #0x1,(0x0000c7b1).l */ { uint8_t s = (uint8_t)1u; uint32_t ad = 0xC7B1u; uint8_t d = m_rd8(ad); uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; m_wr8(ad, (uint8_t)(r)); }
    /* c3d0 move.b (0x0000c7b1).l,D0b */ { uint8_t v = m_rd8(0xC7B1u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c3d6 cmp.b (0x0000c7af).l,D0b */ { uint8_t s = m_rd8(0xC7AFu); uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c3dc blt.b 0x0000c3ec */ { if ((fN != fV)) goto L_c3ec; }
    /* c3de clr.b (0x0000c7b1).l */ { m_wr8(0xC7B1u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* c3e4 bsr.w 0x0000c3fa */ { m_c3fa(); }
    /* c3e8 move.l (SP)+,D0 */ { uint32_t e0 = A[7]; uint32_t v = m_rd32(e0); A[7] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* c3ea rts  */ { return; }
L_c3ec:;
    /* c3ec st (0x0000c7b3).l */ { m_wr8(0xC7B3u, (uint8_t)((1) ? 0xFF : 0)); }
    /* c3f2 bsr.w 0x0000c640 */ { m_c640(); }
    /* c3f6 move.l (SP)+,D0 */ { uint32_t e0 = A[7]; uint32_t v = m_rd32(e0); A[7] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* c3f8 rts  */ { return; }
}
static void m_c3fa(void) {
    M_ENTRA(0xc3fa);
    /* c3fa movem.l {  A6 A5 A4 A3 A2 A1 A0 D4 D3 D2 D1 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[4]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[3]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[2]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[0]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[4]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[3]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[2]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* c3fe lea (0xcbb4).l,A0 */ { A[0] = 0xCBB4u; }
    /* c404 lea (0xc,A0),A3 */ { A[3] = (A[0] + (uint32_t)(12)); }
    /* c408 lea (0x3b8,A0),A2 */ { A[2] = (A[0] + (uint32_t)(952)); }
    /* c40c lea (0x43c,A0),A0 */ { A[0] = (A[0] + (uint32_t)(1084)); }
    /* c410 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c412 moveq 0x0,D1 */ { D[1] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c414 move.w (0x388,PC),D1w */ { uint16_t v = m_rd16(0xC79Eu); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c418 andi.w #0x7,(0x0000c79c).l */ { uint16_t s = (uint16_t)0x7u; uint32_t ad = 0xC79Cu; uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c420 lea (0xdff0d0).l,A5 */ { A[5] = 0xDFF0D0u; }
    /* c426 lea (0x356,PC),A6 */ { A[6] = 0xC77Eu; }
    /* c42a addi.l #0xc,D1 */ { uint32_t s = (uint32_t)0xCu; uint32_t d = D[1]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[1] = r; }
    /* c430 bsr.w 0x0000c4ba */ { m_c4ba(); }
    /* c434 bsr.w 0x0000c5a8 */ { m_c5a8(); }
    /* c438 movem.l (SP)+,{ D0 D1 D2 D3 D4 A0 A1 A2 A3 A4 A5 A6} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[1] = m_rd32(A[7]); A[7] += 4; D[2] = m_rd32(A[7]); A[7] += 4; D[3] = m_rd32(A[7]); A[7] += 4; D[4] = m_rd32(A[7]); A[7] += 4; A[0] = m_rd32(A[7]); A[7] += 4; A[1] = m_rd32(A[7]); A[7] += 4; A[2] = m_rd32(A[7]); A[7] += 4; A[3] = m_rd32(A[7]); A[7] += 4; A[4] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
    /* c43c rts  */ { return; }
}
static void m_c43e(void) {
    M_ENTRA(0xc43e);
    /* c43e tst.b (0x0000c7ab).l */ { { uint8_t v = m_rd8(0xC7ABu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c444 beq.b 0x0000c448 */ { if (fZ) goto L_c448; }
    /* c446 rts  */ { return; }
L_c448:;
    /* c448 tst.b (0x0000c7b3).l */ { { uint8_t v = m_rd8(0xC7B3u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c44e bne.b 0x0000c4b8 */ { if (!fZ) goto L_c4b8; }
    /* c450 movem.l {  A6 A5 D1 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* c454 lea (0xdff0d0).l,A5 */ { A[5] = 0xDFF0D0u; }
    /* c45a lea (0x322,PC),A6 */ { A[6] = 0xC77Eu; }
    /* c45e move.l (0xa,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(10))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* c462 move.w (0xe,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(14))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* c468 bsr.w 0x0000c0a8 */ { m_c0a8(); }
    /* c46c addi.w #0x10,(0x0000c79e).l */ { uint16_t s = (uint16_t)0x10u; uint32_t ad = 0xC79Eu; uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* c474 cmpi.w #0x400,(0x0000c79e).l */ { uint16_t s = (uint16_t)0x400u; uint16_t d = m_rd16(0xC79Eu); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c47c bne.b 0x0000c4ac */ { if (!fZ) goto L_c4ac; }
L_c47e:;
    /* c47e clr.w (0x0000c79e).l */ { m_wr16(0xC79Eu, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* c484 clr.b (0x0000c7b2).l */ { m_wr8(0xC7B2u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* c48a addq.b #0x1,(0x0000c7b0).l */ { uint8_t s = (uint8_t)1u; uint32_t ad = 0xC7B0u; uint8_t d = m_rd8(ad); uint8_t r = (uint8_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; m_wr8(ad, (uint8_t)(r)); }
    /* c490 andi.b #0x7f,(0x0000c7b0).l */ { uint8_t s = (uint8_t)0x7Fu; uint32_t ad = 0xC7B0u; uint8_t r = (uint8_t)(m_rd8(ad) & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; m_wr8(ad, (uint8_t)(r)); }
    /* c498 move.b (0x0000c7b0).l,D1b */ { uint8_t v = m_rd8(0xC7B0u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c49e cmp.b (0x0000cf6a).l,D1b */ { uint8_t s = m_rd8(0xCF6Au); uint8_t d = (uint8_t)D[1]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c4a4 bne.b 0x0000c4ac */ { if (!fZ) goto L_c4ac; }
    /* c4a6 clr.b (0x0000c7b0).l */ { m_wr8(0xC7B0u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c4ac:;
    /* c4ac tst.b (0x0000c7b2).l */ { { uint8_t v = m_rd8(0xC7B2u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c4b2 bne.b 0x0000c47e */ { if (!fZ) goto L_c47e; }
    /* c4b4 movem.l (SP)+,{ D0 D1 A5 A6} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[1] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
L_c4b8:;
    /* c4b8 rts  */ { return; }
}
static void m_c4ba(void) {
    M_ENTRA(0xc4ba);
    /* c4ba move.l (0x0,A0,D1*0x1),(A6) */ { uint32_t v = m_rd32(((A[0] + (uint32_t)(0)) + D[1] * 1)); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[6], (uint32_t)(v)); }
    /* c4be addq.l #0x4,D1 */ { uint32_t s = (uint32_t)4u; uint32_t d = D[1]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[1] = r; }
    /* c4c0 moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c4c2 move.b (0x2,A6),D2b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c4c6 andi.b #-0x10,D2b */ { uint8_t s = (uint8_t)0xF0u; uint8_t r = (uint8_t)((uint8_t)D[2] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c4ca lsr.b #0x4,D2b */ { uint32_t v = (uint8_t)D[2]; int n = 4; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c4cc move.b (A6),D0b */ { uint8_t v = m_rd8(A[6]); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c4ce andi.b #-0x10,D0b */ { uint8_t s = (uint8_t)0xF0u; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c4d2 or.b D0b,D2b */ { uint8_t s = (uint8_t)D[0]; uint8_t r = (uint8_t)((uint8_t)D[2] | s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c4d4 beq.b 0x0000c530 */ { if (fZ) goto L_c530; }
    /* c4d6 moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c4d8 lea (0xc6ae).l,A1 */ { A[1] = 0xC6AEu; }
    /* c4de move.l D2,D4 */ { uint32_t v = (uint32_t)D[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[4] = v; }
    /* c4e0 subq.l #0x1,D2 */ { uint32_t s = (uint32_t)1u; uint32_t d = D[2]; uint32_t r = (uint32_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[2] = r; }
    /* c4e2 asl.l #0x2,D2 */ { uint32_t v = D[2]; int n = 2; fC = 0; fV = 0; for (int k = 0; k < n; k++) { uint32_t o2 = v; fC = fX = (v >> 31) & 1; v = (v << 1) & 0xFFFFFFFFu; if ((o2 ^ v) & 0x80000000u) fV = 1; } fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; D[2] = v; }
    /* c4e4 mulu.w #0x1e,D4 */ { D[4] = (uint32_t)(uint16_t)D[4] * (uint32_t)(uint16_t)0x1Eu; fN = ((D[4]) & 0x80000000u) != 0; fZ = ((D[4]) & 0xFFFFFFFFu) == 0; fV = fC = 0; }
    /* c4e8 move.l (0x0,A1,D2*0x1),(0x4,A6) */ { uint32_t v = m_rd32(((A[1] + (uint32_t)(0)) + D[2] * 1)); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[6] + (uint32_t)(4)), (uint32_t)(v)); }
    /* c4ee move.w (0x0,A3,D4*0x1),(0x8,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(0)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(8)), (uint16_t)(v)); }
    /* c4f4 move.w (0x2,A3,D4*0x1),(0x12,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(2)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
    /* c4fa move.w (0x4,A3,D4*0x1),D3w */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(4)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[3] = (D[3] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c4fe beq.b 0x0000c520 */ { if (fZ) goto L_c520; }
    /* c500 move.l (0x4,A6),D2 */ { uint32_t v = m_rd32((A[6] + (uint32_t)(4))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[2] = v; }
    /* c504 add.w D3w,D3w */ { uint16_t s = (uint16_t)D[3]; uint16_t d = (uint16_t)D[3]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[3] = (D[3] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c506 add.l D3,D2 */ { uint32_t s = (uint32_t)D[3]; uint32_t d = D[2]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[2] = r; }
    /* c508 move.l D2,(0xa,A6) */ { uint32_t v = (uint32_t)D[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[6] + (uint32_t)(10)), (uint32_t)(v)); }
    /* c50c move.w (0x4,A3,D4*0x1),D0w */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(4)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c510 add.w (0x6,A3,D4*0x1),D0w */ { uint16_t s = m_rd16(((A[3] + (uint32_t)(6)) + D[4] * 1)); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c514 move.w D0w,(0x8,A6) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(8)), (uint16_t)(v)); }
    /* c518 move.w (0x6,A3,D4*0x1),(0xe,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(6)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(14)), (uint16_t)(v)); }
    /* c51e bra.b 0x0000c530 */ { goto L_c530; }
L_c520:;
    /* c520 move.l (0x4,A6),D2 */ { uint32_t v = m_rd32((A[6] + (uint32_t)(4))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[2] = v; }
    /* c524 add.l D3,D2 */ { uint32_t s = (uint32_t)D[3]; uint32_t d = D[2]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[2] = r; }
    /* c526 move.l D2,(0xa,A6) */ { uint32_t v = (uint32_t)D[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[6] + (uint32_t)(10)), (uint32_t)(v)); }
    /* c52a move.w (0x6,A3,D4*0x1),(0xe,A6) */ { uint16_t v = m_rd16(((A[3] + (uint32_t)(6)) + D[4] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(14)), (uint16_t)(v)); }
L_c530:;
    /* c530 move.w (A6),D0w */ { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c532 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c536 beq.b 0x0000c54a */ { if (fZ) goto L_c54a; }
    /* c538 move.b (0x2,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c53c andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c540 cmpi.b #0x3,D0b */ { uint8_t s = (uint8_t)0x3u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c544 bne.b 0x0000c54c */ { if (!fZ) goto L_c54c; }
    /* c546 bsr.w 0x0000c584 */ { m_c584(); }
L_c54a:;
    /* c54a rts  */ { return; }
L_c54c:;
    /* c54c move.w (A6),(0x10,A6) */ { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(16)), (uint16_t)(v)); }
    /* c550 andi.w #0xfff,(0x10,A6) */ { uint16_t s = (uint16_t)0xFFFu; uint32_t ad = (A[6] + (uint32_t)(16)); uint16_t r = (uint16_t)(m_rd16(ad) & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c556 move.w (0x14,A6),(0x00dff096).l */ { uint16_t v = m_rd16((A[6] + (uint32_t)(20))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xDFF096u, (uint16_t)(v)); }
    /* c55e clr.b (0x1b,A6) */ { m_wr8((A[6] + (uint32_t)(27)), (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* c562 move.l (0x4,A6),(A5) */ { uint32_t v = m_rd32((A[6] + (uint32_t)(4))); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(A[5], (uint32_t)(v)); }
    /* c566 move.w (0x8,A6),(0x4,A5) */ { uint16_t v = m_rd16((A[6] + (uint32_t)(8))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(4)), (uint16_t)(v)); }
    /* c56c move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c570 andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c574 move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* c578 move.w (0x14,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(20))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c57c or.w D0w,(0x0000c79c).l */ { uint16_t s = (uint16_t)D[0]; uint32_t ad = 0xC79Cu; uint16_t r = (uint16_t)(m_rd16(ad) | s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(ad, (uint16_t)(r)); }
    /* c582 rts  */ { return; }
}
static void m_c584(void) {
    M_ENTRA(0xc584);
    /* c584 move.w (A6),D2w */ { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c586 andi.w #0xfff,D2w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[2] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c58a move.w D2w,(0x18,A6) */ { uint16_t v = (uint16_t)D[2]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(v)); }
    /* c58e move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c592 sf (0x16,A6) */ { m_wr8((A[6] + (uint32_t)(22)), (uint8_t)((0) ? 0xFF : 0)); }
    /* c596 cmp.w D0w,D2w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[2]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c598 beq.b 0x0000c5a2 */ { if (fZ) goto L_c5a2; }
    /* c59a bge.b 0x0000c5a6 */ { if ((fN == fV)) goto L_c5a6; }
    /* c59c st (0x16,A6) */ { m_wr8((A[6] + (uint32_t)(22)), (uint8_t)((1) ? 0xFF : 0)); }
    /* c5a0 rts  */ { return; }
L_c5a2:;
    /* c5a2 clr.w (0x18,A6) */ { m_wr16((A[6] + (uint32_t)(24)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_c5a6:;
    /* c5a6 rts  */ { return; }
}
static void m_c5a8(void) {
    M_ENTRA(0xc5a8);
    /* c5a8 move.b (0x2,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c5ac andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c5b0 cmpi.b #0xe,D0b */ { uint8_t s = (uint8_t)0xEu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c5b4 beq.b 0x0000c5d0 */ { if (fZ) goto L_c5d0; }
    /* c5b6 cmpi.b #0xd,D0b */ { uint8_t s = (uint8_t)0xDu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c5ba beq.b 0x0000c5ea */ { if (fZ) goto L_c5ea; }
    /* c5bc cmpi.b #0xb,D0b */ { uint8_t s = (uint8_t)0xBu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c5c0 beq.b 0x0000c5f2 */ { if (fZ) goto L_c5f2; }
    /* c5c2 cmpi.b #0xc,D0b */ { uint8_t s = (uint8_t)0xCu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c5c6 beq.b 0x0000c606 */ { if (fZ) goto L_c606; }
    /* c5c8 cmpi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c5cc beq.b 0x0000c628 */ { if (fZ) goto L_c628; }
    /* c5ce rts  */ { return; }
L_c5d0:;
    /* c5d0 tst.b (0x3,A6) */ { { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c5d4 bne.b 0x0000c5e0 */ { if (!fZ) goto L_c5e0; }
    /* c5d6 bclr.b #0x1,(0x00bfe001).l */ { uint32_t ad = 0xBFE001u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 1; fZ = (v & bm) == 0; m_wr8(ad, (uint8_t)(v & ~bm)); }
    /* c5de rts  */ { return; }
L_c5e0:;
    /* c5e0 bset.b #0x1,(0x00bfe001).l */ { uint32_t ad = 0xBFE001u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 1; fZ = (v & bm) == 0; m_wr8(ad, (uint8_t)(v | bm)); }
    /* c5e8 rts  */ { return; }
L_c5ea:;
    /* c5ea st (0x0000c7b2).l */ { m_wr8(0xC7B2u, (uint8_t)((1) ? 0xFF : 0)); }
    /* c5f0 rts  */ { return; }
L_c5f2:;
    /* c5f2 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c5f6 subq.b #0x1,D0b */ { uint8_t s = (uint8_t)1u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c5f8 move.b D0b,(0x0000c7b0).l */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8(0xC7B0u, (uint8_t)(v)); }
    /* c5fe st (0x0000c7b2).l */ { m_wr8(0xC7B2u, (uint8_t)((1) ? 0xFF : 0)); }
    /* c604 rts  */ { return; }
L_c606:;
    /* c606 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c608 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c60c cmpi.b #0x40,D0b */ { uint8_t s = (uint8_t)0x40u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c610 ble.b 0x0000c614 */ { if ((fZ || fN != fV)) goto L_c614; }
    /* c612 moveq 0x40,D0 */ { D[0] = (uint32_t)(64); fN = 0; fZ = 0; fV = fC = 0; }
L_c614:;
    /* c614 cmp.w (0x0000c7a2).l,D0w */ { uint16_t s = m_rd16(0xC7A2u); uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c61a ble.b 0x0000c622 */ { if ((fZ || fN != fV)) goto L_c622; }
    /* c61c move.w (0x0000c7a2).l,D0w */ { uint16_t v = m_rd16(0xC7A2u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
L_c622:;
    /* c622 move.w D0w,(0x12,A6) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[6] + (uint32_t)(18)), (uint16_t)(v)); }
    /* c626 rts  */ { return; }
L_c628:;
    /* c628 move.b (0x3,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c62c andi.b #0x1f,D0b */ { uint8_t s = (uint8_t)0x1Fu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c630 beq.b 0x0000c63e */ { if (fZ) goto L_c63e; }
    /* c632 clr.b (0x0000c7b1).l */ { m_wr8(0xC7B1u, (uint8_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* c638 move.b D0b,(0x0000c7af).l */ { uint8_t v = (uint8_t)D[0]; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; m_wr8(0xC7AFu, (uint8_t)(v)); }
L_c63e:;
    /* c63e rts  */ { return; }
}
static void m_c640(void) {
    M_ENTRA(0xc640);
    /* c640 movem.l {  A6 A5 A4 D3 D2 D1 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[4]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[3]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[2]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* c644 tst.b (0x0000c7ab).l */ { { uint8_t v = m_rd8(0xC7ABu); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; } }
    /* c64a bne.b 0x0000c664 */ { if (!fZ) goto L_c664; }
    /* c64c lea (0xc77e).l,A6 */ { A[6] = 0xC77Eu; }
    /* c652 lea (0xdff0d0).l,A5 */ { A[5] = 0xDFF0D0u; }
    /* c658 bsr.w 0x0000c66a */ { m_c66a(); }
    /* c65c move.w D0w,(0x6,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(6)), (uint16_t)(v)); }
    /* c660 bsr.w 0x0000c0a8 */ { m_c0a8(); }
L_c664:;
    /* c664 movem.l (SP)+,{ D0 D1 D2 D3 A4 A5 A6} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[1] = m_rd32(A[7]); A[7] += 4; D[2] = m_rd32(A[7]); A[7] += 4; D[3] = m_rd32(A[7]); A[7] += 4; A[4] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
    /* c668 rts  */ { return; }
}
static void m_c66a(void) {
    M_ENTRA(0xc66a);
L_c192:;
    /* c192 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c194 move.b (0x0000c7b1).l,D0b */ { uint8_t v = m_rd8(0xC7B1u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c19a move.b (0xc170,PC,D0w*0x1),D0b */ { uint8_t v = m_rd8((0xC170u + (uint32_t)(int32_t)(int16_t)D[0] * 1)); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c19e beq.b 0x0000c1bc */ { if (fZ) goto L_c1bc; }
    /* c1a0 cmpi.w #0x2,D0w */ { uint16_t s = (uint16_t)0x2u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* c1a4 beq.b 0x0000c1b0 */ { if (fZ) goto L_c1b0; }
    /* c1a6 moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c1a8 move.b (0x3,A6),D2b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1ac lsr.b #0x4,D2b */ { uint32_t v = (uint8_t)D[2]; int n = 4; fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; } fV = 0; fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1ae bra.b 0x0000c1c2 */ { goto L_c1c2; }
L_c1b0:;
    /* c1b0 moveq 0x0,D2 */ { D[2] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* c1b2 move.b (0x3,A6),D2b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(3))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c1b6 andi.b #0xf,D2b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[2] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c1ba bra.b 0x0000c1c2 */ { goto L_c1c2; }
L_c1bc:;
    /* c1bc move.w (0x10,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c1c0 rts  */ { return; }
L_c1c2:;
    /* c1c2 add.w D2w,D2w */ { uint16_t s = (uint16_t)D[2]; uint16_t d = (uint16_t)D[2]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c1c4 move.w (0x10,A6),D1w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(16))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c1c8 lea (0x16e,PC),A4 */ { A[4] = 0xC338u; }
    /* c1cc moveq 0x24,D3 */ { D[3] = (uint32_t)(36); fN = 0; fZ = 0; fV = fC = 0; }
L_c1ce:;
    /* c1ce move.w (0x0,A4,D2w*0x1),D0w */ { uint16_t v = m_rd16(((A[4] + (uint32_t)(0)) + (uint32_t)(int32_t)(int16_t)D[2] * 1)); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c1d2 cmp.w (A4)+,D1w */ { uint32_t e0 = A[4]; uint16_t s = m_rd16(e0); uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; A[4] += 2; }
    /* c1d4 dbge D3w,0x0000c1ce */ { if (!((fN == fV))) { uint16_t w = (uint16_t)(D[3] - 1); D[3] = (D[3] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_c1ce; } }
    /* c1d8 rts  */ { return; }
    /* c66a move.w (0x2,A6),D0w */ { uint16_t v = m_rd16((A[6] + (uint32_t)(2))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* c66e andi.w #0xfff,D0w */ { uint16_t s = (uint16_t)0xFFFu; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* c672 beq.w 0x0000c100 */ { if (fZ) { m_c100(); return; } }
    /* c676 move.b (0x2,A6),D0b */ { uint8_t v = m_rd8((A[6] + (uint32_t)(2))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* c67a andi.b #0xf,D0b */ { uint8_t s = (uint8_t)0xFu; uint8_t r = (uint8_t)((uint8_t)D[0] & s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* c67e beq.w 0x0000c192 */ { if (fZ) goto L_c192; }
    /* c682 cmpi.b #0x1,D0b */ { uint8_t s = (uint8_t)0x1u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c686 beq.w 0x0000c2bc */ { if (fZ) { m_c2bc(); return; } }
    /* c68a cmpi.b #0x2,D0b */ { uint8_t s = (uint8_t)0x2u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c68e beq.w 0x0000c2ea */ { if (fZ) { m_c2ea(); return; } }
    /* c692 cmpi.b #0x3,D0b */ { uint8_t s = (uint8_t)0x3u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c696 beq.w 0x0000c1da */ { if (fZ) { m_c1da(); return; } }
    /* c69a cmpi.b #0x4,D0b */ { uint8_t s = (uint8_t)0x4u; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c69e beq.w 0x0000c236 */ { if (fZ) { m_c236(); return; } }
    /* c6a2 cmpi.b #0xa,D0b */ { uint8_t s = (uint8_t)0xAu; uint8_t d = (uint8_t)D[0]; uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* c6a6 beq.w 0x0000c27e */ { if (fZ) { m_c27e(); return; } }
    /* c6aa bra.w 0x0000c100 */ { { m_c100(); return; } }
}
