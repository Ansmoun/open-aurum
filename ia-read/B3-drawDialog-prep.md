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

## 6. Trazado capstone FRESCO verificado (u-BM5.89, 17-dic, 0x4ac54..0x4af18 + pool 0x4af1c..0x4af88)

GOT base r5 = 0x4ac60 + *(0x4af1c) = 0x4ac60 + 0x2f254 = 0x79eb4 (estándar).
Slots RE-SOLVEDOS con words crudos (imagen R_ARM_RELATIVE detrás de cada
uno); CORRIGEN los estimados de §1-3 (el binario manda):

| rol | lit | slot | imagen |
|---|---|---|---|
| guard (contador > 0 -> return) | 0xfffffb34 | 0x799e8 | 0x110938 |
| r6 (x base) | 0xfffff344 | 0x791f8 | 0x1ec190 |
| ptrA byte gA | 0xfffff670 | 0x79524 | 0x110953 |
| r4 idx dialogo | 0xfffff4f8 | 0x793ac | 0x110870 |
| q buffer dialogo (s16) | 0xfffffb4c | 0x79a00 | 0x110954 |
| r7 struct imgs (0x68/0x78) | 0xfffff408 | 0x792bc | 0x11c7b4 |
| ptrB byte gB | 0xfffff674 | 0x79528 | 0x110952 |
| y base (FillBox r3 + [sp+0x18]) | 0xfffff34c | 0x79200 | 0x1ec18c |
| tab handles | 0xfffffb50 | 0x79a04 | 0x110874 |
| store handle | 0xfffffb54 | 0x79a08 | 0x1109b8 |
| p_x (centro texto) | 0xfffff584 | 0x79438 | 0x11093c |
| p_w | 0xfffff35c | 0x79210 | 0x1ec188 |
| p_y | 0xfffff360 | 0x79214 | 0x1ec184 |
| dst byte (ret 0x624c4) | 0xfffffb3c | 0x799f0 | 0x110950 |
| fontsel byte (rama A) | 0xfffffb38 | 0x799ec | 0x110951 |
| img_sub (stack 0x28 de 0x69968) | 0xfffff5c8 | 0x7947c | 0x1d64a8 |
| modo_cur (byte self-write buffer) | 0xfffff5f0 | 0x794a4 | 0x11c5a1 |
| img (rama C) | 0xfffffa08 | 0x798bc | 0x11085c |
| fontbyte (const rodata, modo 3?) | 0xfffff7fc | 0x796b0 | 0x7d110 (rodata) |
| modo DrawImageEX (byte @0x106994) | 0xfffff63c | 0x794f0 | 0x106994 |
| str offset GL_DrawString | 0xfffff92c | 0x797e0 | 0x102210 |
| r0_src drawTextImage final | 0xfffff57c | 0x79430 | 0x110944 |
| r2_src drawTextImage final | 0xfffff580 | 0x79434 | 0x110940 |

Literales inmediatos NO slot: limite ldrh = 0x121 @0x4af64; color
GRP_SetColor = 0xf9c408 @0x4af78; segundo color = 0xefdcb0 @0x4af80.

Erratas de §1-2 de esta prep corregidas por el trazado fresco:
1. r6 NO es *(0x79b70): es *(0x791f8) -> 0x1ec190. ptrA/ptrB son
   0x79524/0x79528 (no 0x79844/0x79840). r4_idx = 0x793ac (no 0x799bc).
   q = 0x79a00 (no 0x79968). El store del handle @0x4acc2 es sobre
   *(0x79a08) -> 0x1109b8 (no 0x79b6c).
2. Rama A switch (s16)q[idx*2] tras handle = tab[idx] (ldr [r1,r2] con
   r1 = idx*4 sobre tab) -> store handle en *(0x79a08); el ldrsh de q
   usa idx*2 (r3 = idx<<1 @0x4acb8).
3. Caso 0x6a @0x4acca-f0: 0x624c4(r0 = *p_x - (*p_w >> 1), r1 = *p_w,
   r2 = *p_y - 0x32, r3 = 0x14 [sp]) — p_x = 0x79438, p_w = 0x79210,
   p_y = 0x79214; ret byte -> *(0x799f0). (0x14 al stack, no sp 0.)
4. Casos 0x6e/0x6b @0x4acfa: SetFontType(3); drawTextImage 0x622cc con
   r0 = handle store *(0x79a08), r1 = *p_w - 0x6e, r2 = *p_y - 0x19,
   r3 = 0xdc, stack 0x1e; SetFontType(1); luego byte *(0x799ec) con
   signo: > 0x23 -> r0 -= 0x23; elif <= 4 -> r0 = 5 - r0; else skip;
   bl 0x692b0 (setter); bl 0x69968(0, *r6 - 0xa, *r6, *(0x7947c),
   stack 5, 0x28).
5. Cola comun A/B @0x4ad5a: GRP_DrawImage 0x6964a(r7[0x78], *r6 - 0x3c,
   2, 0, stack 0) y b 0x4af06.
6. Rama C @0x4ad6c: idx = *r4; v = (u16)q[idx*2] (ldrh @0x4ad72, cmp
   con 0x121 UNSIGNED bls; > 0x121 -> cola). Si (s16)v <= 0xe: byte
   *(0x794a4) (s8): 1 -> 5, 2 -> 0xa, 0 -> 0, otro -> sin strh;
   strh r3, [q, idx*2] (self-write).
7. r3 = ldrsh q[idx*2]; sp+0x14 = 0; si r3 > 0xb: sp+0x14 = *r6; img =
   *(0x798bc); si handle != 0: sp+0x14 -= 0x6bff2(handle, 0).
8. fontbyte = *(0x796b0) (rodata 0x7d110, u8); sp+0x18 = &(slot
   0x794f0) (PUNTERO al slot, no valor); si (u8)fontbyte <= 0x7f y
   *(0x798bc) != 0: r0 = 0x6bff2(handle, 1); si sp+0x14 != 0 -> r0 +=
   0x64; r2 = *(0x79200) - r0; modo = (s8)*(0x794f0); modo == 3 ->
   GRP_DrawImageEX 0x69736(*(0x798bc), sp+0x14, r2, 0, stack modo, 0);
   si no -> GRP_DrawImage 0x6964a(*(0x798bc), sp+0x14, r2, 0).
9. drawGameUIDialogueBox 0x618ac @0x4ae48 — args FRESCOS (corrigen §2.6):
   r0 = *(0x79210), r1 = *(0x79200), r2 = *r6, r3 = 0x64, stack {7,
   0xe, 1}. (La prep invertia r1/r2 y ponia r3 = 7.)
10. @0x4ae4c: sp+0x20 = 0x6bff2(r7[0x68], 0); sp+0x24 = 0x6bff2(r7[0x68],
    1); si sp+0x14 != 0 -> sp+0x14 = *r6 - sp+0x20; sp+0x18 (y) =
    *(0x79200) - 0x64 - sp+0x24; GRP_DrawImage(r7[0x68], sp+0x14, y, 0,
    stack 1).
11. GRP_SetColor(0xf9c408); SetFontType(2); x = sp+0x14 + (sp+0x20 >> 1),
    y = sp+0x18 + (sp+0x24 >> 1); GL_DrawString 0x6c414(q, x, y, 0x39 *
    ldrsh q[idx*2] + *(0x797e0), stack 4).
12. r3 = tab[idx*4] -> store en *(0x79430) (str r3,[r1] con
    r1 = [sp+0x14] = &(0x79430) @0x4aed2-c); GRP_SetColor(0xefdcb0);
    drawTextImage 0x622cc(r0 = *(0x79430), r1 = *(0x79434), r2 =
    *(0x79434)? NO — r0 = *(0x79430) tras el store, r1 = *(0x79434),
    r2 = *(0x79434)... FRESCO: r0 = *(slot 0x79430), r1 = *(slot
    0x79434), r2 = *(slot 0x79434) - 6? Ver @0x4aee2-f8: r2 = [sp+0x14]
    -> *(0x79430); r0 = *r2; r1 = *(slot 0x79434 -> 0x110940? no: r3 =
    0x4AF84 -> r3 = *(r5+..) = ptr 0x79430... REVISAR en el port: el
    trio r0/r1/r2 sale de los slots 0x79430/0x79434 con r2 -= 6;
    stack 0x2d). SetFontType(1). Cola comun @0x4af06: GRP_DrawImage
    (r7[0x78], *r6 - 0x3c, 2, 0, stack 0).
13. NOTA sobre 0x794f0 (modo DrawImageEX): su imagen 0x106994 cae en
    .text — byte de estado compartido/reusado (la referencia de
    u-BM5.86 anclaba otro valor al mismo slot). Verificar con pdc
    (Ghidra 0x5ac54) antes del port. Igual 0x797e0 -> 0x102210.
14. Falta para el port: nombrar globals con pdc, env ZoneEnv-style
    (23 globals + 4 hooks 0x624c4/0x622cc/0x6bff2/0x692b0), reales
    GRP_SetColor/FillBox/DrawImage/DrawImageEX, GL_SetFontType/
    DrawString, drawGameUIDialogueBox (raydlg u-BM5.68). El punto 12
    hay que re-verificar insn a insn al escribir el port (el binario
    manda).
