// Generado por traductor.py a partir del desensamblado del motor: no editar a mano.
#ifndef M_ENTRA
#define M_ENTRA(x)
#endif
static void m_7bee(void);
static void m_7e30(void);
static void m_7e7a(void);
static void m_7eb0(void);
static void m_7ee0(void);
static void m_815c(void);
static void m_81e4(void);
static void m_82ac(void);
static void m_831c(void);
static void m_8374(void);
static void m_83b6(void);
static void m_8402(void);
static void m_845a(void);
static void m_86ac(void);
static void m_7bee(void) {
    M_ENTRA(0x7bee);
    /* 7bee move.w (0x0007c73e).l,D0w */ { uint16_t v = m_rd16(0x7C73Eu); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7bf4 subq.w #0x1,D0w */ { uint16_t s = (uint16_t)1u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7bf6 lsl.w #0x5,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 5; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7bf8 lea (0x7c810).l,A0 */ { A[0] = 0x7C810u; }
    /* 7bfe adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 7c00 move.l A0,(0x00001c32).w */ { uint32_t v = (uint32_t)A[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C32u, (uint32_t)(v)); }
    /* 7c04 move.l #0x72e36,(0x0000bb24).l */ { uint32_t v = (uint32_t)0x72E36u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0xBB24u, (uint32_t)(v)); }
    /* 7c0e move.w (0x0007c73a).l,(0x00001e34).w */ { uint16_t v = m_rd16(0x7C73Au); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E34u, (uint16_t)(v)); }
    /* 7c16 move.w #-0x1,(0x0007c73a).l */ { uint16_t v = (uint16_t)0xFFFFu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x7C73Au, (uint16_t)(v)); }
    /* 7c1e move.l #0x2150,(0x00001c64).w */ { uint32_t v = (uint32_t)0x2150u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C64u, (uint32_t)(v)); }
    /* 7c26 bsr.w 0x00007ee0 */ { m_7ee0(); }
    /* 7c2a cmpi.b #0x1,(0x0007c7fe).l */ { uint8_t s = (uint8_t)0x1u; uint8_t d = m_rd8(0x7C7FEu); uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* 7c32 beq.w 0x00007e00 */ { if (fZ) goto L_7e00; }
    /* 7c36 cmpi.b #0x4,(0x0007c802).l */ { uint8_t s = (uint8_t)0x4u; uint8_t d = m_rd8(0x7C802u); uint8_t r = (uint8_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x80u) != 0; fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; }
    /* 7c3e bne.w 0x00007e00 */ { if (!fZ) goto L_7e00; }
    /* 7c42 bsr.w 0x000072e4 */ { h_72e4(); }
    /* 7c46 movea.l (0x00001c32).w,A0 */ { A[0] = m_rd32(0x1C32u); }
    /* 7c4a move.w (0x8,A0),D0w */ { uint16_t v = m_rd16((A[0] + (uint32_t)(8))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7c4e add.w D0w,D0w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7c50 move.w D0w,D1w */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7c52 add.w D0w,D0w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7c54 add.w D1w,D0w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7c56 lea (0x1cc2).w,A0 */ { A[0] = 0x1CC2u; }
    /* 7c5a adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 7c5c lea (0x1dea).w,A1 */ { A[1] = 0x1DEAu; }
    /* 7c60 adda.w #0x20,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x20u; }
    /* 7c64 move.w (A0)+,-(A1) */ { uint32_t e0 = A[0]; uint16_t v = m_rd16(e0); A[1] -= 2; A[0] += 2; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(A[1], (uint16_t)(v)); }
    /* 7c66 move.w (A0)+,-(A1) */ { uint32_t e0 = A[0]; uint16_t v = m_rd16(e0); A[1] -= 2; A[0] += 2; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(A[1], (uint16_t)(v)); }
    /* 7c68 move.w (A0)+,-(A1) */ { uint32_t e0 = A[0]; uint16_t v = m_rd16(e0); A[1] -= 2; A[0] += 2; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(A[1], (uint16_t)(v)); }
    /* 7c6a move.l #0x63436,(0x00001c4c).w */ { uint32_t v = (uint32_t)0x63436u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C4Cu, (uint32_t)(v)); }
    /* 7c72 move.l #0x6b136,(0x00001c48).w */ { uint32_t v = (uint32_t)0x6B136u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C48u, (uint32_t)(v)); }
    /* 7c7a move.w #0x0,(0x0000a856).l */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7c82 bsr.w 0x00007eb0 */ { m_7eb0(); }
L_7c86:;
    /* 7c86 move.l #0x484f4b31,D3 */ { uint32_t v = (uint32_t)0x484F4B31u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[3] = v; }
    /* 7c8c bsr.w 0x0000ae4c */ { h_ae4c(); }
    /* 7c90 beq.b 0x00007c9c */ { if (fZ) goto L_7c9c; }
    /* 7c92 move.w #0xfff,(0x0000a856).l */ { uint16_t v = (uint16_t)0xFFFu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7c9a bra.b 0x00007c86 */ { goto L_7c86; }
L_7c9c:;
    /* 7c9c move.w #0x0,(0x0000a856).l */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7ca4 move.l #0x63436,D0 */ { uint32_t v = (uint32_t)0x63436u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 7caa move.l #0x4444,D1 */ { uint32_t v = (uint32_t)0x4444u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[1] = v; }
    /* 7cb0 move.w #0x681,D2w */ { uint16_t v = (uint16_t)0x681u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7cb4 move.l #0x484f4b31,D3 */ { uint32_t v = (uint32_t)0x484F4B31u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[3] = v; }
    /* 7cba bsr.w 0x0000adb4 */ { h_adb4(); }
    /* 7cbe tst.l D0 */ { { uint32_t v = (uint32_t)D[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; } }
    /* 7cc0 bmi.b 0x00007c86 */ { if (fN) goto L_7c86; }
    /* 7cc2 lea (0x63436).l,A0 */ { A[0] = 0x63436u; }
    /* 7cc8 lea (0x6b136).l,A1 */ { A[1] = 0x6B136u; }
    /* 7cce bsr.w 0x00007582 */ { h_7582(); }
    /* 7cd2 movea.l (0x00001c4c).w,A0 */ { A[0] = m_rd32(0x1C4Cu); }
    /* 7cd6 bsr.w 0x00009a9c */ { h_9a9c(); }
    /* 7cda move.w #0x2c91,(0x0000a842).l */ { uint16_t v = (uint16_t)0x2C91u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA842u, (uint16_t)(v)); }
    /* 7ce2 move.w #-0x114f,(0x0000a846).l */ { uint16_t v = (uint16_t)0xEEB1u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA846u, (uint16_t)(v)); }
    /* 7cea move.l (0x00001c4c).w,D0 */ { uint32_t v = m_rd32(0x1C4Cu); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 7cee bsr.w 0x00009830 */ { h_9830(); }
    /* 7cf2 bsr.w 0x00008374 */ { m_8374(); }
    /* 7cf6 move.l #0x1dea,(0x00001c76).w */ { uint32_t v = (uint32_t)0x1DEAu; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C76u, (uint32_t)(v)); }
    /* 7cfe bsr.w 0x00007302 */ { h_7302(); }
    /* 7d02 bsr.w 0x000099ec */ { h_99ec(); }
    /* 7d06 lea (0x1eb0).w,A5 */ { A[5] = 0x1EB0u; }
    /* 7d0a move.w #0x640,(0x00001e38).w */ { uint16_t v = (uint16_t)0x640u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E38u, (uint16_t)(v)); }
    /* 7d10 move.w #0xc80,(0x00001e36).w */ { uint16_t v = (uint16_t)0xC80u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E36u, (uint16_t)(v)); }
    /* 7d16 moveq 0x4,D6 */ { D[6] = (uint32_t)(4); fN = 0; fZ = 0; fV = fC = 0; }
L_7d18:;
    /* 7d18 moveq 0x1,D7 */ { D[7] = (uint32_t)(1); fN = 0; fZ = 0; fV = fC = 0; }
L_7d1a:;
    /* 7d1a move.l (A5)+,(0x00001e3a).w */ { uint32_t e0 = A[5]; uint32_t v = m_rd32(e0); A[5] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1E3Au, (uint32_t)(v)); }
    /* 7d1e lea (0x1e56).w,A6 */ { A[6] = 0x1E56u; }
    /* 7d22 movem.l {  A6 A5 D7 D6},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[7]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[6]); }
    /* 7d26 bsr.w 0x00007e30 */ { m_7e30(); }
    /* 7d2a movem.l (SP)+,{  D6 D7 A5 A6} */ { D[6] = m_rd32(A[7]); A[7] += 4; D[7] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
    /* 7d2e dbf D7w,0x00007d1a */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_7d1a; } }
    /* 7d32 addq.w #0x2,(0x00001e40).w */ { uint16_t s = (uint16_t)2u; uint32_t ad = 0x1E40u; uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* 7d36 movem.l {  A6 A5 D7 D6},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[6]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[7]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[6]); }
    /* 7d3a bsr.w 0x000081e4 */ { m_81e4(); }
    /* 7d3e movem.l (SP)+,{  D6 D7 A5 A6} */ { D[6] = m_rd32(A[7]); A[7] += 4; D[7] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; A[6] = m_rd32(A[7]); A[7] += 4; }
    /* 7d42 dbf D6w,0x00007d18 */ { { uint16_t w = (uint16_t)(D[6] - 1); D[6] = (D[6] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_7d18; } }
    /* 7d46 lea (0x1edc).w,A6 */ { A[6] = 0x1EDCu; }
    /* 7d4a lea (0x1f2a).w,A5 */ { A[5] = 0x1F2Au; }
    /* 7d4e move.w #0x780,(0x00001e38).w */ { uint16_t v = (uint16_t)0x780u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E38u, (uint16_t)(v)); }
    /* 7d54 move.w #0xc80,(0x00001e36).w */ { uint16_t v = (uint16_t)0xC80u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E36u, (uint16_t)(v)); }
    /* 7d5a move.l (A5)+,(0x00001e3a).w */ { uint32_t e0 = A[5]; uint32_t v = m_rd32(e0); A[5] += 4; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1E3Au, (uint32_t)(v)); }
    /* 7d5e bsr.w 0x00007e30 */ { m_7e30(); }
    /* 7d62 bsr.w 0x00008402 */ { m_8402(); }
    /* 7d66 lea (0x146c).w,A0 */ { A[0] = 0x146Cu; }
    /* 7d6a adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 7d6c movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 7d70 move.w (0x00001e44).w,D0w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7d74 add.w D0w,D0w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7d76 adda.w D0w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 7d78 moveq 0x10,D0 */ { D[0] = (uint32_t)(16); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7d7a move.w #0xa0,D1w */ { uint16_t v = (uint16_t)0xA0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7d7e moveq 0x14,D2 */ { D[2] = (uint32_t)(20); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7d80 moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7d82 move.w #0x130,D4w */ { uint16_t v = (uint16_t)0x130u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[4] = (D[4] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7d86 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 7d8c bsr.w 0x00009078 */ { h_9078(); }
    /* 7d90 lea (0xa7e0).l,A2 */ { A[2] = 0xA7E0u; }
    /* 7d96 adda.w #0x80,A2 */ { A[2] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x80u; }
    /* 7d9a lea (0x1d0a).w,A0 */ { A[0] = 0x1D0Au; }
    /* 7d9e lea (0x1cfe).w,A1 */ { A[1] = 0x1CFEu; }
    /* 7da2 moveq 0x0,D7 */ { D[7] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7da4 bsr.w 0x0000a1e6 */ { h_a1e6(); }
    /* 7da8 clr.w (0x0000ad26).l */ { m_wr16(0xAD26u, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_7dae:;
    /* 7dae cmpi.w #0x3c,(0x0000ad26).l */ { uint16_t s = (uint16_t)0x3Cu; uint16_t d = m_rd16(0xAD26u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 7db6 bcs.b 0x00007dae */ { if (fC) goto L_7dae; }
    /* 7db8 lea (0x74876).l,A0 */ { A[0] = 0x74876u; }
    /* 7dbe bsr.w 0x0000845a */ { m_845a(); }
    /* 7dc2 clr.w (0x0000ad26).l */ { m_wr16(0xAD26u, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_7dc8:;
    /* 7dc8 cmpi.w #0x14,(0x0000ad26).l */ { uint16_t s = (uint16_t)0x14u; uint16_t d = m_rd16(0xAD26u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 7dd0 bcs.b 0x00007dc8 */ { if (fC) goto L_7dc8; }
    /* 7dd2 lea (0x84ac).l,A0 */ { A[0] = 0x84ACu; }
    /* 7dd8 bsr.w 0x0000845a */ { m_845a(); }
    /* 7ddc clr.w (0x0000ad26).l */ { m_wr16(0xAD26u, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_7de2:;
    /* 7de2 btst.b #0x4,(0x0000abd5).l */ { uint32_t ad = 0xABD5u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 4; fZ = (v & bm) == 0; }
    /* 7dea beq.b 0x00007e00 */ { if (fZ) goto L_7e00; }
    /* 7dec btst.b #0x4,(0x0000abd6).l */ { uint32_t ad = 0xABD6u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 4; fZ = (v & bm) == 0; }
    /* 7df4 beq.b 0x00007e00 */ { if (fZ) goto L_7e00; }
    /* 7df6 cmpi.w #0xc8,(0x0000ad26).l */ { uint16_t s = (uint16_t)0xC8u; uint16_t d = m_rd16(0xAD26u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 7dfe bcs.b 0x00007de2 */ { if (fC) goto L_7de2; }
L_7e00:;
    /* 7e00 bsr.w 0x000072e4 */ { h_72e4(); }
    /* 7e04 move.l #0x1d0a,(0x00001c76).w */ { uint32_t v = (uint32_t)0x1D0Au; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C76u, (uint32_t)(v)); }
    /* 7e0c move.w #0x2c81,(0x0000a842).l */ { uint16_t v = (uint16_t)0x2C81u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA842u, (uint16_t)(v)); }
    /* 7e14 move.w #-0xb3f,(0x0000a846).l */ { uint16_t v = (uint16_t)0xF4C1u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA846u, (uint16_t)(v)); }
    /* 7e1c move.w (0x00001e34).w,(0x0007c73a).l */ { uint16_t v = m_rd16(0x1E34u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x7C73Au, (uint16_t)(v)); }
    /* 7e24 move.l #0x63436,(0x0000bb24).l */ { uint32_t v = (uint32_t)0x63436u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0xBB24u, (uint32_t)(v)); }
    /* 7e2e rts  */ { return; }
}
static void m_7e30(void) {
    M_ENTRA(0x7e30);
L_7e30:;
    /* 7e30 addq.w #0x1,(0x00001e42).w */ { uint16_t s = (uint16_t)1u; uint32_t ad = 0x1E42u; uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* 7e34 move.w (0x00001e42).w,D0w */ { uint16_t v = m_rd16(0x1E42u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7e38 andi.w #-0x10,D0w */ { uint16_t s = (uint16_t)0xFFF0u; uint16_t r = (uint16_t)((uint16_t)D[0] & s); fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7e3c beq.b 0x00007e66 */ { if (fZ) goto L_7e66; }
    /* 7e3e addq.w #0x1,(0x00001e44).w */ { uint16_t s = (uint16_t)1u; uint32_t ad = 0x1E44u; uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* 7e42 cmpi.w #0x14,(0x00001e44).w */ { uint16_t s = (uint16_t)0x14u; uint16_t d = m_rd16(0x1E44u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 7e48 bcs.b 0x00007e58 */ { if (fC) goto L_7e58; }
    /* 7e4a move.w #0x0,(0x00001e44).w */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E44u, (uint16_t)(v)); }
    /* 7e50 addi.l #0x28,(0x00001c4c).w */ { uint32_t s = (uint32_t)0x28u; uint32_t ad = 0x1C4Cu; uint32_t d = m_rd32(ad); uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; m_wr32(ad, (uint32_t)(r)); }
L_7e58:;
    /* 7e58 move.w #0x0,(0x00001e42).w */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E42u, (uint16_t)(v)); }
    /* 7e5e bsr.w 0x0000831c */ { m_831c(); }
    /* 7e62 bsr.w 0x0000815c */ { m_815c(); }
L_7e66:;
    /* 7e66 bsr.w 0x00007e7a */ { m_7e7a(); }
    /* 7e6a cmpi.w #-0x1,(A6) */ { uint16_t s = (uint16_t)0xFFFFu; uint16_t d = m_rd16(A[6]); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 7e6e bne.b 0x00007e30 */ { if (!fZ) goto L_7e30; }
    /* 7e70 cmpi.w #0xf,(0x00001e42).w */ { uint16_t s = (uint16_t)0xFu; uint16_t d = m_rd16(0x1E42u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 7e76 bcs.b 0x00007e30 */ { if (fC) goto L_7e30; }
    /* 7e78 rts  */ { return; }
}
static void m_7e7a(void) {
    M_ENTRA(0x7e7a);
    /* 7e7a clr.w (0x0000ad26).l */ { m_wr16(0xAD26u, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_7e80:;
    /* 7e80 tst.w (0x0000ad26).l */ { { uint16_t v = m_rd16(0xAD26u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; } }
    /* 7e86 beq.b 0x00007e80 */ { if (fZ) goto L_7e80; }
    /* 7e88 move.w (0x00001e42).w,D0w */ { uint16_t v = m_rd16(0x1E42u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7e8c lea (0x1e46).w,A0 */ { A[0] = 0x1E46u; }
    /* 7e90 adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 7e92 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7e94 move.b (A0),D0b */ { uint8_t v = m_rd8(A[0]); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* 7e96 move.w D0w,(0x0000a8f2).l */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA8F2u, (uint16_t)(v)); }
    /* 7e9c move.l (0x00001c4c).w,D0 */ { uint32_t v = m_rd32(0x1C4Cu); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 7ea0 moveq 0x0,D1 */ { D[1] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7ea2 move.w (0x00001e44).w,D1w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7ea6 add.w D1w,D1w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7ea8 add.l D1,D0 */ { uint32_t s = (uint32_t)D[1]; uint32_t d = D[0]; uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; D[0] = r; }
    /* 7eaa bsr.w 0x00009830 */ { h_9830(); }
    /* 7eae rts  */ { return; }
}
static void m_7eb0(void) {
    M_ENTRA(0x7eb0);
    /* 7eb0 movea.l (0x00001c4c).w,A0 */ { A[0] = m_rd32(0x1C4Cu); }
    /* 7eb4 bsr.w 0x00009a9c */ { h_9a9c(); }
    /* 7eb8 lea (0x146e).w,A0 */ { A[0] = 0x146Eu; }
    /* 7ebc adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 7ebe movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 7ec2 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 7ec8 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7eca moveq 0x64,D1 */ { D[1] = (uint32_t)(100); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7ecc moveq 0x11,D2 */ { D[2] = (uint32_t)(17); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7ece move.w #0x140,D4w */ { uint16_t v = (uint16_t)0x140u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[4] = (D[4] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7ed2 bsr.w 0x00009078 */ { h_9078(); }
    /* 7ed6 move.l (0x00001c4c).w,D0 */ { uint32_t v = m_rd32(0x1C4Cu); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 7eda bsr.w 0x00009830 */ { h_9830(); }
    /* 7ede rts  */ { return; }
}
static void m_7ee0(void) {
    M_ENTRA(0x7ee0);
    /* 7ee0 bsr.w 0x000072e4 */ { h_72e4(); }
    /* 7ee4 move.l #0x63436,(0x00001c48).w */ { uint32_t v = (uint32_t)0x63436u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C48u, (uint32_t)(v)); }
    /* 7eec move.l #0x6b136,(0x00001c4c).w */ { uint32_t v = (uint32_t)0x6B136u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C4Cu, (uint32_t)(v)); }
    /* 7ef4 move.w #0x0,(0x0000a856).l */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7efc bsr.b 0x00007eb0 */ { m_7eb0(); }
L_7efe:;
    /* 7efe move.l #0x484f4b31,D3 */ { uint32_t v = (uint32_t)0x484F4B31u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[3] = v; }
    /* 7f04 bsr.w 0x0000ae4c */ { h_ae4c(); }
    /* 7f08 beq.b 0x00007f14 */ { if (fZ) goto L_7f14; }
    /* 7f0a move.w #0xfff,(0x0000a856).l */ { uint16_t v = (uint16_t)0xFFFu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7f12 bra.b 0x00007efe */ { goto L_7efe; }
L_7f14:;
    /* 7f14 move.w #0x0,(0x0000a856).l */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7f1c move.l #0x6b136,D0 */ { uint32_t v = (uint32_t)0x6B136u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 7f22 move.l #0x3684,D1 */ { uint32_t v = (uint32_t)0x3684u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[1] = v; }
    /* 7f28 move.w #0x34b,D2w */ { uint16_t v = (uint16_t)0x34Bu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7f2c move.l #0x484f4b31,D3 */ { uint32_t v = (uint32_t)0x484F4B31u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[3] = v; }
    /* 7f32 bsr.w 0x0000adb4 */ { h_adb4(); }
    /* 7f36 tst.l D0 */ { { uint32_t v = (uint32_t)D[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; } }
    /* 7f38 bmi.b 0x00007efe */ { if (fN) goto L_7efe; }
    /* 7f3a lea (0x6b136).l,A0 */ { A[0] = 0x6B136u; }
    /* 7f40 lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 7f46 bsr.w 0x00007582 */ { h_7582(); }
    /* 7f4a move.w #0x0,(0x0000a856).l */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7f52 bsr.w 0x00007eb0 */ { m_7eb0(); }
L_7f56:;
    /* 7f56 move.l #0x484f4b31,D3 */ { uint32_t v = (uint32_t)0x484F4B31u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[3] = v; }
    /* 7f5c bsr.w 0x0000ae4c */ { h_ae4c(); }
    /* 7f60 beq.b 0x00007f6c */ { if (fZ) goto L_7f6c; }
    /* 7f62 move.w #0xfff,(0x0000a856).l */ { uint16_t v = (uint16_t)0xFFFu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7f6a bra.b 0x00007f56 */ { goto L_7f56; }
L_7f6c:;
    /* 7f6c move.w #0x0,(0x0000a856).l */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0xA856u, (uint16_t)(v)); }
    /* 7f74 move.l #0x6b136,D0 */ { uint32_t v = (uint32_t)0x6B136u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 7f7a move.l #0x7800,D1 */ { uint32_t v = (uint32_t)0x7800u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[1] = v; }
    /* 7f80 move.w #0x6a4,D2w */ { uint16_t v = (uint16_t)0x6A4u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7f84 move.l #0x484f4b31,D3 */ { uint32_t v = (uint32_t)0x484F4B31u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[3] = v; }
    /* 7f8a bsr.w 0x0000adb4 */ { h_adb4(); }
    /* 7f8e tst.l D0 */ { { uint32_t v = (uint32_t)D[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; } }
    /* 7f90 bmi.b 0x00007f56 */ { if (fN) goto L_7f56; }
    /* 7f92 move.w (0x0007c73e).l,D0w */ { uint16_t v = m_rd16(0x7C73Eu); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7f98 subq.w #0x1,D0w */ { uint16_t s = (uint16_t)1u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7f9a lsl.w #0x8,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 8; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7f9c lsl.w #0x2,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7f9e lea (0x6b136).l,A0 */ { A[0] = 0x6B136u; }
    /* 7fa4 adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 7fa6 move.w #0x1a40,D0w */ { uint16_t v = (uint16_t)0x1A40u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7faa bsr.w 0x000086ac */ { m_86ac(); }
    /* 7fae move.w #0x1a60,D0w */ { uint16_t v = (uint16_t)0x1A60u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 7fb2 bsr.w 0x000086ac */ { m_86ac(); }
    /* 7fb6 movea.l (0x00001c32).w,A3 */ { A[3] = m_rd32(0x1C32u); }
    /* 7fba lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 7fbe moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7fc0 move.b (0x18,A3),D0b */ { uint8_t v = m_rd8((A[3] + (uint32_t)(24))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* 7fc4 moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7fc6 bsr.w 0x00007400 */ { h_7400(); }
    /* 7fca lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 7fce moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7fd0 bsr.w 0x00007458 */ { h_7458(); }
    /* 7fd4 lea (0x1456).w,A0 */ { A[0] = 0x1456u; }
    /* 7fd8 adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 7fda lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 7fe0 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 7fe6 moveq 0x4,D0 */ { D[0] = (uint32_t)(4); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7fe8 moveq 0x7c,D1 */ { D[1] = (uint32_t)(124); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7fea moveq 0x3,D2 */ { D[2] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
    /* 7fec moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 7fee bsr.w 0x00009078 */ { h_9078(); }
    /* 7ff2 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 7ff6 addi.w #0x52,D0w */ { uint16_t s = (uint16_t)0x52u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 7ffa bsr.w 0x00009078 */ { h_9078(); }
    /* 7ffe movea.l (0x00001c32).w,A3 */ { A[3] = m_rd32(0x1C32u); }
    /* 8002 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 8006 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8008 move.b (0x19,A3),D0b */ { uint8_t v = m_rd8((A[3] + (uint32_t)(25))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* 800c moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 800e bsr.w 0x00007400 */ { h_7400(); }
    /* 8012 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 8016 moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8018 bsr.w 0x00007458 */ { h_7458(); }
    /* 801c lea (0x145a).w,A0 */ { A[0] = 0x145Au; }
    /* 8020 adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 8022 lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 8028 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 802e moveq 0x4,D0 */ { D[0] = (uint32_t)(4); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8030 move.w #0x90,D1w */ { uint16_t v = (uint16_t)0x90u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8034 moveq 0x3,D2 */ { D[2] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8036 moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8038 bsr.w 0x00009078 */ { h_9078(); }
    /* 803c lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 8040 addi.w #0x52,D0w */ { uint16_t s = (uint16_t)0x52u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 8044 bsr.w 0x00009078 */ { h_9078(); }
    /* 8048 movea.l (0x00001c32).w,A3 */ { A[3] = m_rd32(0x1C32u); }
    /* 804c lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 8050 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8052 move.b (0x1a,A3),D0b */ { uint8_t v = m_rd8((A[3] + (uint32_t)(26))); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* 8056 moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8058 bsr.w 0x00007400 */ { h_7400(); }
    /* 805c lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 8060 moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8062 bsr.w 0x00007458 */ { h_7458(); }
    /* 8066 lea (0x1458).w,A0 */ { A[0] = 0x1458u; }
    /* 806a adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 806c lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 8072 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 8078 move.w #0xe0,D0w */ { uint16_t v = (uint16_t)0xE0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 807c moveq 0x7c,D1 */ { D[1] = (uint32_t)(124); fN = 0; fZ = 0; fV = fC = 0; }
    /* 807e moveq 0x3,D2 */ { D[2] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8080 moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8082 bsr.w 0x00009078 */ { h_9078(); }
    /* 8086 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 808a addi.w #0x50,D0w */ { uint16_t s = (uint16_t)0x50u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 808e bsr.w 0x00009078 */ { h_9078(); }
    /* 8092 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 8096 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8098 move.b (0x0007c802).l,D0b */ { uint8_t v = m_rd8(0x7C802u); fN = ((v) & 0x80u) != 0; fZ = ((v) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(v) & 0xFFu); }
    /* 809e addq.w #0x1,D0w */ { uint16_t s = (uint16_t)1u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 80a0 moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 80a2 bsr.w 0x00007400 */ { h_7400(); }
    /* 80a6 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 80aa moveq 0x2,D7 */ { D[7] = (uint32_t)(2); fN = 0; fZ = 0; fV = fC = 0; }
    /* 80ac bsr.w 0x00007458 */ { h_7458(); }
    /* 80b0 lea (0x1468).w,A0 */ { A[0] = 0x1468u; }
    /* 80b4 adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 80b6 lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 80bc lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 80c2 move.w #0xe0,D0w */ { uint16_t v = (uint16_t)0xE0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 80c6 move.w #0x90,D1w */ { uint16_t v = (uint16_t)0x90u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 80ca moveq 0x3,D2 */ { D[2] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
    /* 80cc moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 80ce bsr.w 0x00009078 */ { h_9078(); }
    /* 80d2 lea (0x1e2a).w,A0 */ { A[0] = 0x1E2Au; }
    /* 80d6 addi.w #0x50,D0w */ { uint16_t s = (uint16_t)0x50u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 80da bsr.w 0x00009078 */ { h_9078(); }
    /* 80de movea.l (0x00001c32).w,A0 */ { A[0] = m_rd32(0x1C32u); }
    /* 80e2 move.w (0x0,A0),D0w */ { uint16_t v = m_rd16((A[0] + (uint32_t)(0))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 80e6 lea (0x19e2).w,A0 */ { A[0] = 0x19E2u; }
    /* 80ea adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 80ec lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 80f2 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 80f8 moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 80fa move.w #0xb4,D1w */ { uint16_t v = (uint16_t)0xB4u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 80fe move.w #0x13,D2w */ { uint16_t v = (uint16_t)0x13u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[2] = (D[2] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8102 move.w #0x140,D4w */ { uint16_t v = (uint16_t)0x140u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[4] = (D[4] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8106 bsr.w 0x00009078 */ { h_9078(); }
    /* 810a lea (0x146a).w,A0 */ { A[0] = 0x146Au; }
    /* 810e adda.w (A0),A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)m_rd16(A[0]); }
    /* 8110 lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 8116 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 811c moveq 0x0,D0 */ { D[0] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 811e moveq 0x4,D1 */ { D[1] = (uint32_t)(4); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8120 moveq 0x15,D2 */ { D[2] = (uint32_t)(21); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8122 moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8124 move.w #0x140,D4w */ { uint16_t v = (uint16_t)0x140u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[4] = (D[4] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8128 bsr.w 0x00009078 */ { h_9078(); }
    /* 812c move.l #0x63436,D0 */ { uint32_t v = (uint32_t)0x63436u; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; D[0] = v; }
    /* 8132 bsr.w 0x00009830 */ { h_9830(); }
    /* 8136 move.l #0x1e0a,(0x00001c76).w */ { uint32_t v = (uint32_t)0x1E0Au; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32(0x1C76u, (uint32_t)(v)); }
    /* 813e bsr.w 0x00007302 */ { h_7302(); }
    /* 8142 bsr.w 0x000099ec */ { h_99ec(); }
L_8146:;
    /* 8146 btst.b #0x4,(0x0000abd5).l */ { uint32_t ad = 0xABD5u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 4; fZ = (v & bm) == 0; }
    /* 814e beq.b 0x0000815a */ { if (fZ) goto L_815a; }
    /* 8150 btst.b #0x4,(0x0000abd6).l */ { uint32_t ad = 0xABD6u; uint32_t v = m_rd8(ad); uint32_t bm = 1u << 4; fZ = (v & bm) == 0; }
    /* 8158 bne.b 0x00008146 */ { if (!fZ) goto L_8146; }
L_815a:;
    /* 815a rts  */ { return; }
}
static void m_815c(void) {
    M_ENTRA(0x815c);
    /* 815c cmpi.w #-0x3,(A6) */ { uint16_t s = (uint16_t)0xFFFDu; uint16_t d = m_rd16(A[6]); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 8160 beq.b 0x0000819a */ { if (fZ) goto L_819a; }
    /* 8162 tst.l (A6)+ */ { uint32_t e0 = A[6]; { uint32_t v = m_rd32(e0); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; } A[6] += 4; }
    /* 8164 beq.b 0x00008176 */ { if (fZ) goto L_8176; }
    /* 8166 movea.l (-0x4,A6),A0 */ { A[0] = m_rd32((A[6] + (uint32_t)(-4))); }
    /* 816a move.w (0x00001e36).w,D0w */ { uint16_t v = m_rd16(0x1E36u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 816e addi.w #0x26,D0w */ { uint16_t s = (uint16_t)0x26u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 8172 bsr.w 0x000082ac */ { m_82ac(); }
L_8176:;
    /* 8176 tst.l (A6)+ */ { uint32_t e0 = A[6]; { uint32_t v = m_rd32(e0); fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; } A[6] += 4; }
    /* 8178 beq.b 0x0000818a */ { if (fZ) goto L_818a; }
    /* 817a movea.l (-0x4,A6),A0 */ { A[0] = m_rd32((A[6] + (uint32_t)(-4))); }
    /* 817e move.w (0x00001e36).w,D0w */ { uint16_t v = m_rd16(0x1E36u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8182 addi.w #0x526,D0w */ { uint16_t s = (uint16_t)0x526u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 8186 bsr.w 0x000082ac */ { m_82ac(); }
L_818a:;
    /* 818a tst.w (A6) */ { { uint16_t v = m_rd16(A[6]); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; } }
    /* 818c bpl.b 0x000081e2 */ { if (!fN) goto L_81e2; }
    /* 818e cmpi.w #-0x1,(A6) */ { uint16_t s = (uint16_t)0xFFFFu; uint16_t d = m_rd16(A[6]); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 8192 beq.b 0x000081e2 */ { if (fZ) goto L_81e2; }
    /* 8194 cmpi.w #-0x2,(A6) */ { uint16_t s = (uint16_t)0xFFFEu; uint16_t d = m_rd16(A[6]); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 8198 beq.b 0x000081b0 */ { if (fZ) goto L_81b0; }
L_819a:;
    /* 819a addq.w #0x1,(0x00001e3e).w */ { uint16_t s = (uint16_t)1u; uint32_t ad = 0x1E3Eu; uint16_t d = m_rd16(ad); uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; m_wr16(ad, (uint16_t)(r)); }
    /* 819e cmpi.w #0x7,(0x00001e3e).w */ { uint16_t s = (uint16_t)0x7u; uint16_t d = m_rd16(0x1E3Eu); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 81a4 bcs.b 0x000081e2 */ { if (fC) goto L_81e2; }
    /* 81a6 move.w #0x0,(0x00001e3e).w */ { uint16_t v = (uint16_t)0x0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16(0x1E3Eu, (uint16_t)(v)); }
    /* 81ac addq.w #0x2,A6 */ { A[6] += 2u; }
    /* 81ae bra.b 0x000081e2 */ { goto L_81e2; }
L_81b0:;
    /* 81b0 movea.l (0x00001e3a).w,A0 */ { A[0] = m_rd32(0x1E3Au); }
    /* 81b4 move.w (0x00001e38).w,D0w */ { uint16_t v = m_rd16(0x1E38u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 81b8 addi.w #0x26,D0w */ { uint16_t s = (uint16_t)0x26u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 81bc bsr.w 0x000082ac */ { m_82ac(); }
    /* 81c0 addi.l #0x140,(0x00001e3a).w */ { uint32_t s = (uint32_t)0x140u; uint32_t ad = 0x1E3Au; uint32_t d = m_rd32(ad); uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; m_wr32(ad, (uint32_t)(r)); }
    /* 81c8 movea.l (0x00001e3a).w,A0 */ { A[0] = m_rd32(0x1E3Au); }
    /* 81cc move.w (0x00001e38).w,D0w */ { uint16_t v = m_rd16(0x1E38u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 81d0 addi.w #0x526,D0w */ { uint16_t s = (uint16_t)0x526u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 81d4 bsr.w 0x000082ac */ { m_82ac(); }
    /* 81d8 addi.l #0x140,(0x00001e3a).w */ { uint32_t s = (uint32_t)0x140u; uint32_t ad = 0x1E3Au; uint32_t d = m_rd32(ad); uint32_t r = (uint32_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x80000000u) != 0; fN = ((r) & 0x80000000u) != 0; fZ = ((r) & 0xFFFFFFFFu) == 0; m_wr32(ad, (uint32_t)(r)); }
    /* 81e0 addq.w #0x2,A6 */ { A[6] += 2u; }
L_81e2:;
    /* 81e2 rts  */ { return; }
}
static void m_81e4(void) {
    M_ENTRA(0x81e4);
    /* 81e4 movea.l (0x00001c32).w,A0 */ { A[0] = m_rd32(0x1C32u); }
    /* 81e8 move.w (0x4,A0),D0w */ { uint16_t v = m_rd16((A[0] + (uint32_t)(4))); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 81ec lea (0x7cdb0).l,A0 */ { A[0] = 0x7CDB0u; }
    /* 81f2 adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 81f4 move.w (0x00001e40).w,D0w */ { uint16_t v = m_rd16(0x1E40u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 81f8 subq.w #0x2,D0w */ { uint16_t s = (uint16_t)2u; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d - s); fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 81fa lsl.w #0x2,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 81fc move.w D0w,D1w */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 81fe lsl.w #0x2,D0w */ { uint32_t v = (uint16_t)D[0]; int n = 2; fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> 15) & 1; v = (v << 1) & 0xFFFFu; } fV = 0; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8200 add.w D1w,D0w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 8202 adda.w D0w,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 8204 lea (0x7,A0),A0 */ { A[0] = (A[0] + (uint32_t)(7)); }
    /* 8208 movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 820c move.w (0x00001e44).w,D0w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8210 add.w D0w,D0w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 8212 adda.w D0w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 8214 moveq 0x10,D0 */ { D[0] = (uint32_t)(16); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8216 move.w #0x96,D1w */ { uint16_t v = (uint16_t)0x96u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 821a moveq 0x14,D2 */ { D[2] = (uint32_t)(20); fN = 0; fZ = 0; fV = fC = 0; }
    /* 821c moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 821e move.w #0x90,D4w */ { uint16_t v = (uint16_t)0x90u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[4] = (D[4] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8222 lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 8228 bsr.w 0x00009078 */ { h_9078(); }
    /* 822c adda.w #0x14,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x14u; }
    /* 8230 movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 8234 move.w (0x00001e44).w,D0w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8238 add.w D0w,D0w */ { uint16_t s = (uint16_t)D[0]; uint16_t d = (uint16_t)D[0]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 823a adda.w D0w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 823c move.w #0xb0,D0w */ { uint16_t v = (uint16_t)0xB0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8240 move.w #0x96,D1w */ { uint16_t v = (uint16_t)0x96u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8244 moveq 0x14,D2 */ { D[2] = (uint32_t)(20); fN = 0; fZ = 0; fV = fC = 0; }
    /* 8246 moveq 0x0,D3 */ { D[3] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8248 move.w #0x130,D4w */ { uint16_t v = (uint16_t)0x130u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[4] = (D[4] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 824c lea (0x20652).l,A2 */ { A[2] = 0x20652u; }
    /* 8252 bsr.w 0x00009078 */ { h_9078(); }
    /* 8256 clr.w (0x0000ad26).l */ { m_wr16(0xAD26u, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_825c:;
    /* 825c cmpi.w #0xa,(0x0000ad26).l */ { uint16_t s = (uint16_t)0xAu; uint16_t d = m_rd16(0xAD26u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 8264 bcs.b 0x0000825c */ { if (fC) goto L_825c; }
    /* 8266 lea (0xa7e0).l,A2 */ { A[2] = 0xA7E0u; }
    /* 826c adda.w #0x80,A2 */ { A[2] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x80u; }
    /* 8270 lea (0x1d0a).w,A0 */ { A[0] = 0x1D0Au; }
    /* 8274 lea (0x1cfe).w,A1 */ { A[1] = 0x1CFEu; }
    /* 8278 moveq 0x0,D7 */ { D[7] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 827a bsr.w 0x0000a1e6 */ { h_a1e6(); }
    /* 827e clr.w (0x0000ad26).l */ { m_wr16(0xAD26u, (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
L_8284:;
    /* 8284 cmpi.w #0xc8,(0x0000ad26).l */ { uint16_t s = (uint16_t)0xC8u; uint16_t d = m_rd16(0xAD26u); uint16_t r = (uint16_t)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; }
    /* 828c bcs.b 0x00008284 */ { if (fC) goto L_8284; }
    /* 828e lea (0xa7e0).l,A2 */ { A[2] = 0xA7E0u; }
    /* 8294 adda.w #0x80,A2 */ { A[2] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x80u; }
    /* 8298 lea (0x1cfe).w,A0 */ { A[0] = 0x1CFEu; }
    /* 829c lea (0x1d0a).w,A1 */ { A[1] = 0x1D0Au; }
    /* 82a0 moveq 0x0,D7 */ { D[7] = (uint32_t)(0); fN = 0; fZ = 1; fV = fC = 0; }
    /* 82a2 bsr.w 0x0000a1e6 */ { h_a1e6(); }
    /* 82a6 bsr.w 0x000083b6 */ { m_83b6(); }
    /* 82aa rts  */ { return; }
}
static void m_82ac(void) {
    M_ENTRA(0x82ac);
    /* 82ac movem.l {  A5 D7},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[7]); }
    /* 82b0 lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 82b6 movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 82ba move.w (0x00001e44).w,D1w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 82be add.w D1w,D1w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 82c0 adda.w D1w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[1]; }
    /* 82c2 adda.w D0w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 82c4 movea.l A0,A2 */ { A[2] = (uint32_t)A[0]; }
    /* 82c6 adda.w #0x40,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x40u; }
    /* 82ca move.w #0xfca,(0x40,A5) */ { uint16_t v = (uint16_t)0xFCAu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 82d0 clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 82d4 move.w #0x26,(0x66,A5) */ { uint16_t v = (uint16_t)0x26u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(v)); }
    /* 82da move.w #0x26,(0x60,A5) */ { uint16_t v = (uint16_t)0x26u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(96)), (uint16_t)(v)); }
    /* 82e0 clr.w (0x64,A5) */ { m_wr16((A[5] + (uint32_t)(100)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 82e4 clr.w (0x62,A5) */ { m_wr16((A[5] + (uint32_t)(98)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 82e8 moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_82ea:;
    /* 82ea move.l A2,(0x50,A5) */ { uint32_t v = (uint32_t)A[2]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(80)), (uint32_t)(v)); }
    /* 82ee move.l A0,(0x4c,A5) */ { uint32_t v = (uint32_t)A[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(76)), (uint32_t)(v)); }
    /* 82f2 move.l A1,(0x48,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(72)), (uint32_t)(v)); }
    /* 82f6 move.l A1,(0x54,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 82fa move.w #0x801,(0x58,A5) */ { uint16_t v = (uint16_t)0x801u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_8300:;
    /* 8300 btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 8306 bne.b 0x00008300 */ { if (!fZ) goto L_8300; }
    /* 8308 adda.w #0x40,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x40u; }
    /* 830c adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 8312 dbf D7w,0x000082ea */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_82ea; } }
    /* 8316 movem.l (SP)+,{  D7 A5} */ { D[7] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; }
    /* 831a rts  */ { return; }
}
static void m_831c(void) {
    M_ENTRA(0x831c);
    /* 831c movem.l {  A5 D7 D0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[7]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[0]); }
    /* 8320 lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 8326 movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 832a adda.w #0x2a6,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x2A6u; }
    /* 832e move.w (0x00001e44).w,D1w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8332 add.w D1w,D1w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 8334 adda.w D1w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[1]; }
    /* 8336 move.w #0x9ff,D0w */ { uint16_t v = (uint16_t)0x9FFu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 833a clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 833e move.w #0x26,(0x66,A5) */ { uint16_t v = (uint16_t)0x26u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(v)); }
    /* 8344 moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_8346:;
    /* 8346 clr.w (-0x28,A1) */ { m_wr16((A[1] + (uint32_t)(-40)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 834a move.w D0w,(0x40,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 834e move.l A1,(0x54,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 8352 move.w #0x2001,(0x58,A5) */ { uint16_t v = (uint16_t)0x2001u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_8358:;
    /* 8358 btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 835e bne.b 0x00008358 */ { if (!fZ) goto L_8358; }
    /* 8360 eori.b #-0x1,D0b */ { uint8_t s = (uint8_t)0xFFu; uint8_t r = (uint8_t)((uint8_t)D[0] ^ s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* 8364 adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 836a dbf D7w,0x00008346 */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_8346; } }
    /* 836e movem.l (SP)+,{ D0 D7 A5} */ { D[0] = m_rd32(A[7]); A[7] += 4; D[7] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; }
    /* 8372 rts  */ { return; }
}
static void m_8374(void) {
    M_ENTRA(0x8374);
    /* 8374 lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 837a movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 837e adda.w #0x280,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x280u; }
    /* 8382 move.w #0x9ff,D0w */ { uint16_t v = (uint16_t)0x9FFu; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 8386 clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 838a clr.w (0x66,A5) */ { m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 838e moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_8390:;
    /* 8390 move.w D0w,(0x40,A5) */ { uint16_t v = (uint16_t)D[0]; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 8394 move.l A1,(0x54,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 8398 move.w #0x2014,(0x58,A5) */ { uint16_t v = (uint16_t)0x2014u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_839e:;
    /* 839e btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 83a4 bne.b 0x0000839e */ { if (!fZ) goto L_839e; }
    /* 83a6 adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 83ac eori.b #-0x1,D0b */ { uint8_t s = (uint8_t)0xFFu; uint8_t r = (uint8_t)((uint8_t)D[0] ^ s); fN = ((r) & 0x80u) != 0; fZ = ((r) & 0xFFu) == 0; fV = fC = 0; D[0] = (D[0] & ~0xFFu) | ((uint32_t)(r) & 0xFFu); }
    /* 83b0 dbf D7w,0x00008390 */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_8390; } }
    /* 83b4 rts  */ { return; }
}
static void m_83b6(void) {
    M_ENTRA(0x83b6);
    /* 83b6 movem.l {  A5 D7},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)D[7]); }
    /* 83ba lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 83c0 movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 83c4 adda.w #0x1770,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x1770u; }
    /* 83c8 move.w (0x00001e44).w,D1w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 83cc add.w D1w,D1w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 83ce adda.w D1w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[1]; }
    /* 83d0 move.w #0x900,(0x40,A5) */ { uint16_t v = (uint16_t)0x900u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 83d6 clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 83da clr.w (0x66,A5) */ { m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 83de moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_83e0:;
    /* 83e0 move.l A1,(0x54,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 83e4 move.w #0x414,(0x58,A5) */ { uint16_t v = (uint16_t)0x414u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_83ea:;
    /* 83ea btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 83f0 bne.b 0x000083ea */ { if (!fZ) goto L_83ea; }
    /* 83f2 adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 83f8 dbf D7w,0x000083e0 */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_83e0; } }
    /* 83fc movem.l (SP)+,{  D7 A5} */ { D[7] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; }
    /* 8400 rts  */ { return; }
}
static void m_8402(void) {
    M_ENTRA(0x8402);
    /* 8402 lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 8408 lea (0x84ac).l,A0 */ { A[0] = 0x84ACu; }
    /* 840e movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 8412 adda.w #0x9ec,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x9ECu; }
    /* 8416 move.w (0x00001e44).w,D1w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 841a add.w D1w,D1w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 841c adda.w D1w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[1]; }
    /* 841e move.w #0x9f0,(0x40,A5) */ { uint16_t v = (uint16_t)0x9F0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 8424 clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8428 move.w #0x24,(0x64,A5) */ { uint16_t v = (uint16_t)0x24u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(100)), (uint16_t)(v)); }
    /* 842e clr.w (0x66,A5) */ { m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8432 moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_8434:;
    /* 8434 move.l A1,(0x50,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(80)), (uint32_t)(v)); }
    /* 8438 move.l A0,(0x54,A5) */ { uint32_t v = (uint32_t)A[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 843c move.w #0x802,(0x58,A5) */ { uint16_t v = (uint16_t)0x802u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_8442:;
    /* 8442 btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 8448 bne.b 0x00008442 */ { if (!fZ) goto L_8442; }
    /* 844a adda.w #0x80,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x80u; }
    /* 844e adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 8454 dbf D7w,0x00008434 */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_8434; } }
    /* 8458 rts  */ { return; }
}
static void m_845a(void) {
    M_ENTRA(0x845a);
    /* 845a lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 8460 movea.l (0x00001c4c).w,A1 */ { A[1] = m_rd32(0x1C4Cu); }
    /* 8464 adda.w #0x9ec,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x9ECu; }
    /* 8468 move.w (0x00001e44).w,D1w */ { uint16_t v = m_rd16(0x1E44u); fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(v) & 0xFFFFu); }
    /* 846c add.w D1w,D1w */ { uint16_t s = (uint16_t)D[1]; uint16_t d = (uint16_t)D[1]; uint16_t r = (uint16_t)(d + s); fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & 0x8000u) != 0; fN = ((r) & 0x8000u) != 0; fZ = ((r) & 0xFFFFu) == 0; D[1] = (D[1] & ~0xFFFFu) | ((uint32_t)(r) & 0xFFFFu); }
    /* 846e adda.w D1w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[1]; }
    /* 8470 move.w #0x9f0,(0x40,A5) */ { uint16_t v = (uint16_t)0x9F0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 8476 clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 847a move.w #0x24,(0x66,A5) */ { uint16_t v = (uint16_t)0x24u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(v)); }
    /* 8480 clr.w (0x64,A5) */ { m_wr16((A[5] + (uint32_t)(100)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 8484 moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_8486:;
    /* 8486 move.l A0,(0x50,A5) */ { uint32_t v = (uint32_t)A[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(80)), (uint32_t)(v)); }
    /* 848a move.l A1,(0x54,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 848e move.w #0x802,(0x58,A5) */ { uint16_t v = (uint16_t)0x802u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_8494:;
    /* 8494 btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 849a bne.b 0x00008494 */ { if (!fZ) goto L_8494; }
    /* 849c adda.w #0x80,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x80u; }
    /* 84a0 adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 84a6 dbf D7w,0x00008486 */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_8486; } }
    /* 84aa rts  */ { return; }
}
static void m_86ac(void) {
    M_ENTRA(0x86ac);
    /* 86ac movem.l {  A5 A1 A0},-(SP) */ { A[7] -= 4; m_wr32(A[7], (uint32_t)A[5]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[1]); A[7] -= 4; m_wr32(A[7], (uint32_t)A[0]); }
    /* 86b0 lea (0xdff000).l,A5 */ { A[5] = 0xDFF000u; }
    /* 86b6 lea (0x63436).l,A1 */ { A[1] = 0x63436u; }
    /* 86bc adda.w D0w,A1 */ { A[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)D[0]; }
    /* 86be move.w #0x9f0,(0x40,A5) */ { uint16_t v = (uint16_t)0x9F0u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(64)), (uint16_t)(v)); }
    /* 86c4 clr.w (0x42,A5) */ { m_wr16((A[5] + (uint32_t)(66)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 86c8 move.w #0x20,(0x66,A5) */ { uint16_t v = (uint16_t)0x20u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(102)), (uint16_t)(v)); }
    /* 86ce clr.w (0x64,A5) */ { m_wr16((A[5] + (uint32_t)(100)), (uint16_t)(0)); fN = 0; fZ = 1; fV = fC = 0; }
    /* 86d2 moveq 0x3,D7 */ { D[7] = (uint32_t)(3); fN = 0; fZ = 0; fV = fC = 0; }
L_86d4:;
    /* 86d4 move.l A0,(0x50,A5) */ { uint32_t v = (uint32_t)A[0]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(80)), (uint32_t)(v)); }
    /* 86d8 move.l A1,(0x54,A5) */ { uint32_t v = (uint32_t)A[1]; fN = ((v) & 0x80000000u) != 0; fZ = ((v) & 0xFFFFFFFFu) == 0; fV = fC = 0; m_wr32((A[5] + (uint32_t)(84)), (uint32_t)(v)); }
    /* 86dc move.w #0x804,(0x58,A5) */ { uint16_t v = (uint16_t)0x804u; fN = ((v) & 0x8000u) != 0; fZ = ((v) & 0xFFFFu) == 0; fV = fC = 0; m_wr16((A[5] + (uint32_t)(88)), (uint16_t)(v)); }
L_86e2:;
    /* 86e2 btst.b #0x6,(0x2,A5) */ { uint32_t ad = (A[5] + (uint32_t)(2)); uint32_t v = m_rd8(ad); uint32_t bm = 1u << 6; fZ = (v & bm) == 0; }
    /* 86e8 bne.b 0x000086e2 */ { if (!fZ) goto L_86e2; }
    /* 86ea adda.w #0x100,A0 */ { A[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)0x100u; }
    /* 86ee adda.l #0x1f40,A1 */ { A[1] += (uint32_t)0x1F40u; }
    /* 86f4 dbf D7w,0x000086d4 */ { { uint16_t w = (uint16_t)(D[7] - 1); D[7] = (D[7] & 0xFFFF0000u) | w; if (w != 0xFFFF) goto L_86d4; } }
    /* 86f8 movem.l (SP)+,{  A0 A1 A5} */ { A[0] = m_rd32(A[7]); A[7] += 4; A[1] = m_rd32(A[7]); A[7] += 4; A[5] = m_rd32(A[7]); A[7] += 4; }
    /* 86fc rts  */ { return; }
}
