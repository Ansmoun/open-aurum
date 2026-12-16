# B3-3: drawDialog @0x4ac54 (Ghidra 0x5ac54) — trazado de preparación (u-BM5.70, 16-dic)

Estado: PREPARADO, no portado. 330 insns (0x4ac54..0x4af18). Todo lo que
sigue está verificado con capstone + relocs; falta resolver las imágenes
de los slots GOT listados en §3 (misma técnica R_ARM_RELATIVE ya usada)
y escribir port + golden. Estimación: 1 unidad completa.

## 1. Estructura general

- r5 = GOT base 0x79eb4 (ldr [pc] 0x2f254 + add r5,pc @0x4ac5c, PC crudo
  insn+4 = 0x4ac60 → 0x2f254+0x4ac60 = 0x79eb4, estándar).
- Guard de entrada @0x4ac5e-66: ptr1 = *(0x79eb4-0x4cc = 0x799e8);
  si *(int*)ptr1 > 0 → return (b 0x4af16). (Contador/cerrando.)
- Tres ramas por bytes de estado:
  - gA = byte *(ptr2), ptr2 = *(0x79844) @0x4ac6a-76: si gA != 0 → rama
    A @0x4ac90; si gA == 0 → gB = byte *(ptr3), ptr3 = *(0x79840)
    @0x4ac84-8a: gB != 0 → rama B @0x4acaa (cae de 0x4ac8c); gB == 0 →
    rama C @0x4ad6c.

## 2. Ramas

### Rama A @0x4ac90-6a (fondo + selección)
1. GRP_SetColor(0) @0x4ac92; GRP_FillBox(0, 0, *r6, 0, 0; sp 0,0)
   @0x4aca6 (r6 = *(0x79b70)).
2. GRP_SetColor(0xffffff) @0x4acac.
3. idx = *r4 (r4 = *(0x799bc)); handle = *(tab + idx*4) donde tab =
   *(sp+0x1c guardado = *(0x79968)?? — ojo: [sp+0x1c] = *(0x79968) es
   el ptr guardado; el store @0x4acc2 es sobre r4' = *(0x79b6c));
   ldrsh r3, [q, idx*2] con q = *(sp+0x1c) (array s16 de dialog buffer).
4. switch (s16)idx2:
   - 0x6a @0x4acca-f0: llama 0x624c4 (DOBLE; args r0 = *(p)-(*(p2)>>1)
     con p = *(0x79924?), p2 = *(0x799b0?), stack: 0x14; r2 = *(p3)-0x32
     con p3 = *(0x799b4?)) y guarda byte ret en *(0x799d8-ish slot
     0xfffffb3c → 0x79978). (Medición de texto / cursor.)
   - 0x6e o 0x6b @0x4acf2-f8 → cae a 0x4acfa: GL_SetFontType(3)
     @0x4acfc; drawTextImage 0x622cc (DOBLE) @0x4ad18 con (r0 = *r4'...,
     r1 = *(p4)-0x6e, r2 = *(p5)-0x19, r3 = 0xdc, stack 0x1e);
     GL_SetFontType(1) @0x4ad1e; luego r0 = (s8)byte *(0x799e0-ish slot
     0xfffffb38 → 0x7997c); si > 0x23 → r0 -= 0x23; elif <= 4 → r0 =
     5 - r0; else → skip @0x4ad5a; bl 0x692b0 (DOBLE trivial: setter de
     1 palabra, gemelo getter 0x692c0) @0x4ad3c; GRP_DrawSubImage? no:
     bl 0x69968 @0x4ad56 con (r0=0, r1 = *(r4')-0xa, r2 = *r6, r3 =
     *(0x79930?)→deref, stack 5, 0x28).
5. Cola común A: GRP_DrawImage 0x6964a @0x4ad66 con (r0 = r7[0x78],
   r1 = *r6 - 0x3c, r2 = 2, r3 = 0, stack 0).

### Rama B @0x4acaa (empieza con SetColor(0xffffff) compartido)
- (el código de 0x4acaa en adelante sirve a A y B; ver 3-5 arriba).

### Rama C @0x4ad6c-6a (lista de dialog buffer)
1. idx = *r4; v = (u16)q[idx*2] (ldrh @0x4ad72) con q = *(sp+0x1c);
   si v > 0x121 → b 0x4af06 (cola).
2. si v <= 0xe (con signo, lsls/asrs) @0x4ad7c-82: r0 = byte *(ptr =
   0x79930-ish slot 0xfffff5f0 → 0x798c4); (s8): 1 → 5, 2 → 0xa, 0 → 0,
   otro → skip strh; strh r3, [q, idx*2] @0x4ada4 (self-write del
   buffer).
3. r3 = ldrsh q[idx*2] @0x4adac; sp+0x14 = *r6 (base x).
4. si r3 > 0xb @0x4adb0: sp+0x14 = *r6; img = *(0x79910-ish slot
   0xfffffa08 → 0x798bc); si *img != 0: r0 = MC_grpGetImageProperty
   0x6bff2 (DOBLE) @0x4adc4 con (handle, 0) → sp+0x14 -= ret.
5. @0x4adce: font-byte = *(0x79940-ish slot 0xfffff7fc → 0x790b8);
   si (u8) <= 0x7f y *(img) != 0: r0 = 0x6bff2(img, 1) @0x4adec;
   si sp+0x14 != 0 → r0 += 0x64; r2 = *(0x79840-ish slot 0xfffff63c →
   0x79878) deref - r0; modo = (s8)font-byte; si modo == 3 →
   GRP_DrawImageEX 0x69736 @0x4ae1e (r0 = *(img), r1 = sp+0x14, r2,
   r3=0, stack modo, 0); si no → GRP_DrawImage 0x6964a @0x4ae2a
   (r0 = *(img), r1 = sp+0x14, r2, r3=0).
6. drawGameUIDialogueBox 0x618ac @0x4ae48 — YA REAL en raydlg.c (u-BM5.68):
   (r0 = *(0x79940-ish slot 0xfffff35c → 0x79b58?) deref, r1 = *(r6),
   r2 = *(0x7997c-ish 0xfffffb50 → 0x79964?) deref, r3 = 7, stack:
   0xe, 1, 0x64).
7. @0x4ae4c-86: r0 = 0x6bff2(r7[0x68], 0) → sp+0x20; r0 =
   0x6bff2(r7[0x68], 1) → sp+0x24; si sp+0x14 != 0 → sp+0x14 = *r6 -
   sp+0x20; y = *(slot 0xfffff63c) deref - 0x64 - sp+0x24; GRP_DrawImage
   0x6964a @0x4ae86 (r0 = r7[0x68], r1 = sp+0x14, r2 = y, r3 = 0,
   stack 1).
8. GRP_SetColor(0xf9c408) @0x4ae8c; GL_SetFontType(2) @0x4aea6;
   GL_DrawString 0x6c414 @0x4aec2 (r0 = q (dialog buffer), r1 = x,
   r2 = y, r3 = 57*idx? + *(0x79088-ish 0xfffff92c → 0x79588), stack 4;
   x = sp+0x14 + (sp+0x20 >> 1), y = sp+0x18 + (sp+0x24 >> 1), el 57 =
   0x39 * ldrsh q[idx*2]).
9. GRP_SetColor(0xefdcb0) @0x4aede (tras r3 = tab[idx*4] store);
   drawTextImage 0x622cc (DOBLE) @0x4aefc (r0 = *(slot 0xfffff35c) deref,
   r1 = *(slot 0xfffff57c → 0x79938?) deref, r2 = *(slot 0xfffff580 →
   0x7993c?) deref - 6, stack 0x2d); GL_SetFontType(1) @0x4af02.
10. Cola común @0x4af06-12: GRP_DrawImage 0x6964a (r0 = r7[0x78],
    r1 = *r6 - 0x3c, r2 = 2, r3 = 0, stack 0). Fin.

## 3. Slots GOT por resolver (fórmula: slot = 0x79eb4 + (s16)offset del pool)

0xfffffb34→0x799e8, 0xfffff344→0x79b70, 0xfffff670→0x79844,
0xfffff4f8→0x799bc, 0xfffffb4c→0x79968, 0xfffff408→0x79aac,
0xfffff674→0x79840, 0xfffff34c→0x79b68, 0xfffffb50→0x79964,
0xfffffb54→0x79960, 0xfffff584→0x79930, 0xfffff35c→0x79b58,
0xfffff360→0x79b54, 0xfffffb3c→0x79978, 0xfffff5c8→0x798ec,
0xfffffa08→0x798bc, 0xfffff7fc→0x790b8, 0xfffff63c→0x79878,
0xfffff5f0→0x798c4, 0xfffff92c→0x79588, 0xfffff57c→0x79938,
0xfffff580→0x7993c. (Verificar imagen R_ARM_RELATIVE de cada uno y
nombrar con el pdc.)

## 4. Dobles necesarios para el golden

- 0x624c4 (compleja, usa strlen 0x1acf8) → hook.
- 0x622cc drawTextImage (fila rayapp.c 1:1 sin port) → hook.
- 0x6bff2 MC_grpGetImageProperty (dispatcher, no goldenable) → hook.
- 0x692b0 (setter 1 palabra, gemelo getter 0x692c0) → hook (o real si
  se identifica con un setter existente de grp.c).
- REALES disponibles: GRP_SetColor 0x69228, GRP_FillBox 0x69370,
  GRP_DrawImage 0x6964a, GRP_DrawImageEX 0x69736, GL_SetFontType
  0x6c278, GL_DrawString 0x6c414, drawGameUIDialogueBox 0x618ac
  (raydlg, u-BM5.68).

## 5. Cómo cerrarla

1. Resolver imágenes de §3 con el script de relocs (patrón loadOption).
2. Nombrar globals con el pdc (Ghidra 0x5ac54: sym.drawDialog).
3. Port en raydlg.c/h (mismo rótulo "pendiente rayapp.c, COORD") con
   ZoneEnv-style env: 20+ campos de estado + 4 hooks.
4. Golden: driver que fija globals, llama, vuelca llamadas (doubles con
   log) + estado final; espejo Python insn a insn; ASAN+UBSan;
   determinismo; suite completa antes de pushear.
