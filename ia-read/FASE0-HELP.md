# Fase 0 — bloque inGameMenu Ayuda (u125/u126)

Metodologia del admin 2026-12-12: descompilar TODO antes de portar.
ELF: extracted/lib/armeabi/libGameNDKLIB.so (va ELF = columna 1 de
ia-read/SUBSISTEMAS.md; Ghidra = +0x10000). GOT base 0x79eb4.

## 1. inGameMenuHelpKey @ELF 0x36194..0x36208 — PORTADA (u125)

- push {r3, lr}. Gate: r3 = GOT 0x36208 (base) - 0xc60 = slot 0x79254
  -> **0x1066f8 (bKey); ldrb @0x3619e; cmp 0; beq 0x36206 (epilogo).
- kc = **0x1066f4 (slot 0x79258 via 0xfffff3a4) ldr @0x361a8.
- Arbol @0x361aa..c8 (adds r1,r2,#3):
  - kc == -3 -> 0x361cc pagina abajo.
  - kc > -3: 0x34 -> abajo; 0x36 -> arriba @0x361de; 0x30 -> cerrar
    @0x361f6; resto -> 0x36206.
  - kc < -3: -0x10 -> cerrar; -4 -> arriba @0x361de; resto -> 0x36206.
- Abajo @0x361cc: r3 = *(GOT 0x796fc) = 0x10ea3d (cursor byte);
  cur == 0 -> 0x24 @0x361d4; si no cur-1 (lsls/lsrs #0x18 @0x361ee..f0).
  El max 0x24 es FIJO en la via tecla (no mira 0x106978).
- Arriba @0x361de: cur == 0x24 -> 0 @0x361e8; si no cur+1 (u8).
- Cerrar @0x361f6: movs r0,#7; movs r1,#0; bl 0x2cbb0
  (changeInGameMenu, PORTADA) @0x361fa; movs r0,#0x1c; movs r1,#0;
  bl 0x58a20 (play, PORTADA) @0x36202.

## 2. inGameMenuHelpTouch @ELF 0x36218..0x362e8 — PORTADA (u125)

- push {r4-r7, lr}; sub sp,#0x14.
- t = getTouchEvent bl 0x22e24 @0x3621c (PORTADA; modelo: *(0x1066d0)).
- r6 = GOT base (0x36226: add r6,pc, 0x43c8a -> 0x79eb4).
- [sp+8] = *(int*)*(GOT 0xfffff35c -> slot 0x79210 = 0x1ec188) = CX.
- r4 = *(int*)*(GOT 0xfffff360 -> 0x79214 = 0x1ec184) = CY.
- readyTouchPress bl 0x22d60 @0x36234 (PORTADA: retorna t[0x10] != 0;
  verificado @0x22d60..6c: ldrb [r3,#0x10]; subs/sbcs); != 0 -> 0x362e6.
- Cajas isTouchInBox @0x22fac (PORTADA; w/h por pila [sp]/[sp+4]):
  - Caja 1 @0x36250: (t[0], t[4], CX-0x41, CY+0x56, 0x2d, 0x2d).
    Hit @0x36256: mode = ldrb **(GOT 0xfffff534 -> slot 0x793e8 =
    0x106978) @0x3625c; cur = ldrb **(GOT 0xfffff848 -> slot 0x796fc =
    0x10ea3d); r2 = (mode==1) ? 0x24 : 0x23 @0x36264..6c; cur != 0 ->
    r2 = u8(cur-1) @0x36272..6; strb @0x36278; b 0x362e6.
  - Caja 2 @0x3628a: (t[0], t[4], CX+0x14, CY+0x56, 0x2d, 0x2d).
    Hit: mode @0x3629a; si mode==1: cur == 0x24 -> store r7 (=0),
    si no cur+1; si mode!=1: cur == 0x23 -> store r7 (=0), si no cur+1
    (adds/lsls/lsrs @0x362ae..b2; r7 = 0 por el subs r7,r0,#0
    @0x36254 del gate de caja 1). strb @0x362b4; b 0x362e6.
  - Caja 3 @0x362ca: (t[0], t[4] via ldm r5!,{r0,r1} @0x362ba,
    SCRWIDTH-0x1f, 0, 0x1f, 0x1f). SCRWIDTH = *(int*)*(GOT 0xfffff344
    -> slot 0x791f8 = 0x1ec190) @0x362be; y0 = r4 = 0 (r4 = resultado
    de caja 2 = 0 en esta rama @0x3628e-90).
    Hit: movs r0,#7; r1 = r4 = 0; bl 0x2cbb0 @0x362d6; movs r0,#0x1c;
    r1 = r4 = 0; bl 0x58a20 @0x362e2.
- Global 0x106978: en dialog.c es close_timer2 (int); aqui SOLO se lee
  su byte 0 (ldrb). Port: InGameMenu.mode_106978 (puntero a byte).

## 3. drawInGameMenuHelp @ELF 0x3eb28..0x3ec6e — Fase 0 SIN port (regla 4 [G])

Draw puro; su callee drawGameInfo @0x3ea84 esta FALTANTE. Clasificacion
de externos: drawGameUIBox 0x61670 P, GRP_SetColor 0x69228 P,
GL_SetFontType 0x6c278 P, GL_DrawString 0x6c414 P, drawSimpleText
0x622ac P, GRP_DrawImage 0x6964a P, drawCancelButton 0x60bdc P,
sprintf PLT 13 0x1ad34 P, drawGameInfo 0x3ea84 FALTANTE (bloqueante).

Flujo:
1. @0x3eb54 drawGameUIBox(CX-0x8c, CY-0x5d, 0x118 (lsls r2,r3 = 0x8c<<1),
   0xd8, 0, 1) — args por registro/pila (r0=CX-0x8c @0x3eb4e, r1=CY-0x5d
   @0x3eb4c, r2=0x118, r3=0xd8, [sp]=0, [sp+4]=1).
2. @0x3eb58 GRP_SetColor(0xffba00); @0x3eb5e GL_SetFontType(2);
   @0x3eb74 GL_DrawString(CX-0x82, CY-0x48, *(GOT 0xfffff378 ->
   slot 0x7922c = 0x10675c) [sp+0x1c=ptr str @0x3eb72], 0) — titulo.
   OJO @0x3eb6a-72: r2 = CY (r6) - 0x48; r1 = CX (r5) - 0x82;
   str r2,[sp,#0x1c] reutilizado como buffer/ptr despues @0x3ebf8
   (r2 = *(int*)0x10675c + 2).
3. @0x3eb78 GL_SetFontType(1); @0x3eb7e GRP_SetColor(0xff5000).
4. @0x3eb84..a2: r0 = 0x27 * (s8)cur (cursor 0x10ea3d via GOT 0x796fc,
   ldrb+lsls/asrs #0x18 @0x3eb92..96; muls @0x3eb98) + *(GOT 0xfffff9f4
   -> slot 0x798a8 = 0xca718) = "KEY_STR_211" @0xca718: tabla de strings
   de ayuda stride 0x27 (39) por pagina. bl GL_DrawString @0x3eba2 con
   (r0=CY+0x82? no: r1 = CY+0x82 @0x3eb8e, r2 = CX? [sp,#0x1c] @0x3eb8c
   = CX-0x82 guardado antes? — OJO: r2 = [sp,#0x1c] = el ptr del paso 2;
   el texto de ayuda sale en x = *(0x10675c), y = CY+0x82).
5. @0x3ebae: si (s8)cur == 0x24 -> bl 0x3ea84 drawGameInfo @0x3eb8
   (r0 = CX-0x2f @0x3ebb4, r1 = CY-0x2f @0x3ebb4? orden: r1 = r6-0x2f,
   r0 = r5-0x2f) y b 0x3ebf0. drawGameInfo FALTANTE: bloquea el port.
   Si no: r0 = ((3*cur) << 7 + cur) + *(GOT 0xfffff9f8 -> slot 0x798ac =
   0xc6f73 "HELP_EXP_0") @0x3ebc0..cc = tabla de imagenes stride 385
   (0x181) por pagina; bl drawSimpleText @0x3ebec con r1 = CX-0x78
   (si cur == 0x23: r1 = *(int*)0x10675c @0x3ebd4), r2 = CY-0x2f,
   r3 = 0xf0, [sp]=3, [sp+4]= (cur == 0x23) ? 0 : 1 via
   rsbs/adcs @0x3ebd8..e0, [sp+8] = 0xf4bd85 (color?).
6. @0x3ebf0: r6 = *(int*)0x10675c; r7 = *(GOT 0xfffff408 -> slot
   0x792bc = 0x11c7b4) (struct); [sp+0x1c] = *(int*)0x10675c + 2.
   GRP_SetColor(0x7ba8d0) @0x3ebfc.
7. @0x3ec00..32: mode = ldrb **0x106978 (GOT 0x793e8); r5 = *(int*)
   *(GOT 0xfffff378 -> slot 0x7922c = 0x10675c). sprintf (blx PLT 13
   0x1ad34 @0x3ec32) con fmt "%d / %d" @0x765f6 (pc-rel 0x379da+pc =
   0x765f6 en AMBAS ramas @0x3ec12/0x3ec24): r2 = (s8)cur + 1
   (ldrsb @0x3ec14/26; adds #1 @0x3ec1a/2c), r3 = (mode==1) ? 0x25 :
   0x24 @0x3ec1c/2e; buffer r1 = 0x765f6? no: r1 = pc-rel string en
   r1 @0x3ec18/2a (add r1,pc) = fmt; r0 = r5 = *(int*)0x10675c (buffer
   de salida int). Tras sprintf: GL_DrawString(r0 = r5, r1 = *(0x10675c)+2
   [sp+0x1c], r2 = r7+0x61, r3 = 1) @0x3ec3e — contador de pagina
   "cur+1 / total" con total 0x24/0x25 segun modo.
8. @0x3ec42..64: r4 = *(GOT 0xfffff408 -> slot 0x792bc = 0x11c7b4);
   GRP_DrawImage(r0 = r4[0x20], r1 = CY-0x2b, r2 = *(int*)0x10675c + 2,
   r3 = 0, [sp]=0) @0x3ec54 y GRP_DrawImage(r0 = r4[0x24], r1 = CY+0x1d,
   ...) @0x3ec64 — flechas arriba/abajo.
9. @0x3ec68 bl 0x60bdc drawCancelButton (PORTADA); epilogo @0x3ec6c.

Estado: port diferido hasta portar drawGameInfo @0x3ea84 y el pase
visual (regla 4 [G], raster offline). No bloquea las vias de entrada
(key/touch, ya portadas y con golden).

## 4. Verificacion 1:1 (u125)

- key/touch: comparadas instruccion a instruccion contra el dump
  capstone (direcciones citadas arriba y en los comentarios de
  port/src/ingamemenu.c unidad 4).
- Golden: tests/ingamemenu_golden.c modos helpkey/helptouch +
  espejo independiente tests/ingamemenu_test.py (mirror_helpkey /
  mirror_helptouch, 56 casos, 397 checks OK).

## 5. inGameMenuSelectKey @ELF 0x3b5c8..0x3b7a0 — PORTADA (u126)

- Gate: bKey = **(GOT 0x79254) ldrb @0x3b5d2-6; kc = **(GOT 0x79258)
  ldr @0x3b5de.
- Arbol adds/beq/bgt @0x3b5e0..62a. Ramas:
  - -1/0x32 arriba @0x3b62a: r2 = **(GOT 0xfffff83c -> 0x796f4 ->
    0x10ea3e); v = ldrb [r2]; store u8(v-3) @0x3b630-36; lsls/bmi
    @0x3b63a-40: si bit7 -> store u8(v+6) @0x3b65c (ojo: re-almacena
    r1 = v+6, no r3).
  - -2/0x38 abajo @0x3b642: store u8(v+3); lsls/asrs -> (s8); cmp 8
    bgt @0x3b654-56 -> store u8(v-6) @0x3b65a-c.
  - -3/0x34 izq @0x3b660: 0 -> 8 @0x3b668-c6; si no u8(v-1).
  - -4/0x36 der @0x3b672: 8 -> 0; si no u8(v+1).
  - -0x10/0x30: movs r0,#2; bl 0x22850 (setGamePlayStatus) @0x3b79c.
  - -5/0x35 confirmar @0x3b68a: sel = (s8)**0x10ea3e ldrsb @0x3b690;
    cmp 8 / bhi UNSIGNED @0x3b692-96 -> 0x3b78a directo
    (change((s8)**0x10e98a, 1); NO limpia a3e).
  - Tabla __gnu_thumb1_case_uqi @0x3b69c — BYTES CRUDOS del ELF
    (no decodificar halfwords a mano): 05 09 0d 11 15 20 24 3d 73 ->
    targets 0x3b6a6/0x3b6ae/0x3b6b6/0x3b6be/0x3b6c6/0x3b6dc/0x3b6e4/
    0x3b716/0x3b782. Casos:
    - 0x3b6a6/ae/b6 (sel 0/1/2): strb 0/1/2 en **0x10e98a
      (GOT 0xfffff84c -> 0x79714 -> 0x10e98a) + change(valor,1)
      @0x3b788-94.
    - 0x3b6be (sel 3): strb 4 en 0x10e98a + change(4,1).
    - 0x3b6c6 (sel 4): strb 0x16 en 0x10e98a @0x3b6cc, strb 2 en
      **0x10e9d1 (GOT 0xfffff6a4 -> 0x79670) @0x3b6d4, bl 0x2834c
      (checkCraftCrystal) @0x3b6d6; SIN change.
    - 0x3b6dc (sel 5): strb 5 + change(5,1).
    - 0x3b6e4 (sel 6, save): r0 = canISave() bl 0x34614 @0x3b6e4;
      ret==0 -> popup(r0=0, r1=-1, r2=pc-rel 0x3adf8+pc=0x764f2
      "KEY_STR_65", r3=1, [sp]=-1, [sp+4]=1) bl 0x2b334 @0x3b73a-c;
      ret!=0 -> popup(0, -1, 0x3968d+pc=0x74d93 tarifa servidor
      "서버 접속시\n통화료가 부과됩니다.\n접속할까요?", 4, -1, 4)
      @0x3b70a + setProcessingType(5) bl 0x27c10 @0x3b710 +
      **0x10ede0 = 0 strb r2(=0) @0x3b77e (GOT 0xfffff384 ->
      0x79238 -> 0x10ede0).
    - 0x3b716 (sel 7, cash): r0 = getCashDungeonPlayStruct
      bl 0x50d90 @0x3b716 (OMITIDA, red); c = (s8)r0[0] ldrsb
      @0x3b71c; c != 0 -> 0x3b764: popup(0, -1, 0x3ad8f + pc
      (0x3b76e) = 0x764fd "KEY_STR_64", r3=4, [sp]=-1, [sp+4]=4)
      bl 0x2b334 @0x3b774; c == 0 y canISave!=0 @0x3b72c -> 0x3b742:
      popup(0, -1, 0x39647 + pc (0x3b74c+4... ojo add r2,pc @0x3b748:
      pc = 0x3b74c) = 0x74d93 tarifa, 4, -1, 4) @0x3b752 +
      setProcessingType(6) @0x3b758 + **0x10ede0 = 0 strb r6
      @0x3b760; c == 0 y canISave==0 -> 0x3b72e: popup(0, -1,
      0x3adba + pc (0x3b738) = 0x764f2 "KEY_STR_65", 1, -1, 1,
      color 0xf03300) bl 0x2b334 @0x3b73c.
    - 0x3b782 (sel 8): strb 7 + change(7,1).
  - change bl 0x2cbb0 @0x3b794 con r0 = (s8)**0x10e98a, r1 = 1;
    r2/r3 NO se fijan en el llamador: change carga el puntero del
    heroe de su propia GOT (ldr r6,[r4,r2] @0x2cc98, offset
    0xfffff70c) y lee s16 [ptr+0x13e] @0x2cc9e.

## 6. inGameMenuSelectTouch @ELF 0x3b7dc..0x3ba20 — PORTADA (u126)

- t = getTouchEvent bl 0x22e24; readyTouchPress bl 0x22d60
  (t[0x10] != 0 -> epilogo). CX = *(int*)0x1ec188 (GOT 0x79210),
  CY = *(int*)0x1ec184 (GOT 0x79214), SCRHEIGHT = *(int*)0x1ec18c
  (GOT 0x79200).
- r7 = 0xff (hit) @0x3b7f6; loop 9 celdas @0x3b80c-6c:
  col = c % 3 via __aeabi_idivmod bl 0x6ea94 @0x3b81e (resto en r1),
  row = c / 3 via __aeabi_idiv bl 0x6e9b8 @0x3b836 (cociente r0);
  caja isTouchInBox @0x22fac (CX-0x76 + 0x6e*col - 0x23,
  CY-0x50 + 0x46*row - 0x19, 0x5a, 0x46) -> *0x10ea3e = c strb
  @0x3b862 + r7 = c.
- Sin hit ((u8)r7 > 8 @0x3b874):
  - Caja cierre 1 @0x3b9a8: (t0, t4, x0 = 0 (r2 = 0 confirmado),
    y0 = SCRHEIGHT - 0x23, w = 0x9b, h = 0x23) -> setGamePlayStatus(4)
    bl 0x22850 @0x3b9c8 + change(0x22, 1) @0x3b9cc-d0.
  - Caja cierre 2 @0x3b9d6: (t0, t4, SCRWIDTH - 0x28,
    SCRHEIGHT - 0x23, 0x28, 0x28). OJO: r3 (SCRHEIGHT-0x23) SE
    ARRASTRA del calculo de la caja 1 porque isTouchInBox
    @0x22fac..d2 no toca r1/r3 (verificado 1:1). Hit ->
    setGamePlayStatus(2) @0x3b9ec + *0x10edf1 = 2 strb @0x3b9f4-fa
    (GOT 0x7925c -> 0x10edf1; NO 0x10ede0, correccion sobre el
    primer analisis).
- Con hit -> case_uqi @0x3b87c, BYTES CRUDOS: c1 c1 c1 05 07 c1 0f
  11 13 -> 0,1,2,5 -> 0x3b9fe (r7 = r3 = idx: adds r3,r7,#0
  @0x3b870 hace que r3 = indice de celda en las entradas 0,1,2,5 de
  la tabla); 3 -> 0x3b886 (r7 = 4); 4 -> 0x3b88a (strb 2 en
  **0x10e9d1 @0x3b890 + bl 0x2834c @0x3b892, r7 = 0x16);
  6 -> 0x3b89a (r7 = 0x21); 7 -> 0x3b89e (r7 = 0x12);
  8 -> 0x3b8a2 (r7 = 7). strb r7 en **0x10e98a @0x3b8b0.
  - r7 == 0x12 @0x3b8b8 -> rama cash @0x3b934: a16 = (s16)
    **0x110a16 ldrsh (GOT 0x7953c); a16 == 2 -> popup(0, -1,
    0x37a0d+pc = 0x76515 "KEY_STR_2052", 4, -1, 4) + **0x10ede0 = 0
    @0x3b994-9a; si no c = (s8)r0[0] de 0x50d90: c != 0 -> popup
    "KEY_STR_64" + ede0 = 0; canISave != 0 -> popup tarifa +
    setProcessingType(6) + ede0 = 0; si no popup rojo. TODAS las
    vias de la rama 0x12 salen SIN pasar por 0x3b99c.
  - r7 == 0x21 @0x3b8bc -> r0 = canISave() bl 0x34614 @0x3b8c0:
    ret == 0 -> popup(0, -1, 0x37a0d+pc = 0x76508 "KEY_STR_2029",
    1, -1, 1) @0x3b8cc + s2 (byte **0x10e988) = 1 @0x3b8d8 +
    **0x7cdb8 = (u8)**0x106758 (GOT 0x79884 / 0x793d0) @0x3b8de-e4 +
    **0x7cdb9 = in_game_status (GOT 0x79888 -> 0x7cdb9;
    0x793d4 -> 0x10ea41) @0x3b8ea + r7 = 0x22 movs @0x3b8e4 -> el
    change final es change(0x22, 1), NO 0x21; ret != 0 -> via
    setProcessingType 5/6 @0x3b8f4-908 + **0x10ede0 = 0.
  - default 0x3b99c: setGamePlayStatus(4) bl 0x22850 @0x3b9a0 +
    change((s8)r7, 1) @0x3b9a4-a8.

## 7. Verificacion 1:1 (u126)

- key/touch: comparadas instruccion a instruccion contra el dump
  capstone (direcciones citadas arriba y en los comentarios de
  port/src/ingamemenu.c unidad 5). Tablas case_uqi verificadas con
  bytes crudos del ELF (readelf -x / dd), no con decodificacion
  mental de halfwords.
- Golden: tests/ingamemenu_golden.c modos selkey/seltouch +
  espejo independiente tests/ingamemenu_test.py (mirror_selkey /
  mirror_seltouch, ~85 casos, 486 checks OK). Nota de modelado: el
  change 0x2cbb0 lee el puntero del heroe de su propia GOT
  (@0x2cc98) y el s16 [ptr+0x13e] (@0x2cc9e); el driver asigna
  m->hero = buffer a cero para que el caso 1 del change
  (0x2cc86) se comporte como el espejo (d[2] = 0).

## 8. inGameMenuLostMemoryKey @ELF 0x3d09c..0x3d190 — PORTADA (u127)

- Gate: bKey = **(GOT 0x79254) ldrb @0x3d0a6; kc = **(GOT 0x79258)
  ldr @0x3d0ae. GOT base r1 = 0x3ce0e + pc (0x3d0a6) = 0x79eb4.
- Cursor COMPARTIDO con Help: **(GOT 0xfffff848 -> 0x796fc ->
  0x10ea3d); ldrb @0x3d0f8/0x3d108/0x3d11a/0x3d12c; strb comun
  @0x3d138.
- Arbol adds/beq/bgt @0x3d0b2..f2:
  - -1/0x32 arriba @0x3d0f4: r1 = cur << 0x18; r2 = cur - 1; cmp r1,0
    bgt @0x3d0fe-00 -> store cur-1; si no epilogo (ojo: sin asrs,
    equivale a (s8)cur > 0).
  - -2/0x38 abajo @0x3d104: r1 = (s8)cur (lsls/asrs); r2 = cur + 1;
    cmp r1,#0x1c ble @0x3d110-12 -> store cur+1.
  - -3/0x34 @0x3d116: r1 = (s8)cur; r2 = cur - 6; cmp r1,#5 bgt
    @0x3d122-24 -> store cur-6.
  - -4/0x36 @0x3d128: r1 = (s8)cur; cmp r1,#0x17 bgt @0x3d132-34 ->
    epilogo; si no r2 = cur + 6 @0x3d136 -> store.
  - -0x10/0x30 @0x3d182: setGamePlayStatus(2) bl 0x22850 @0x3d184 +
    play(0x1c,0) bl 0x58a20 @0x3d188-8c.
  - -5/0x35 confirmar @0x3d13c: r3 = **0x796fc (0x10ea3d); r2 =
    **(GOT 0xfffff604 -> 0x794b8 -> 0x110c50, tabla .bss); r3 =
    (s8)cur (lsls/asrs @0x3d146-48); r2 = tabla[(s8)cur] ldrb [r2,r3]
    @0x3d14a; cmp #1 bne @0x3d14c-4e -> epilogo. Si == 1:
    r0 = 0x29 * (s8)cur (muls @0x3d152-54) + **(GOT 0xfffff9dc ->
    0x79890 -> 0xe7050 .data) @0x3d156-58: TITULO por pagina, stride
    0x29 (41) — verificado contra ELF: "KEY_STR_1871", "KEY_STR_1872",
    "KEY_STR_1873", "KEY_STR_1647", "KEY_STR_1874", "KEY_STR_1875"
    en 0xe7050 + 0x29*i.
    r2 = ((s8)cur*3 << 3 + (s8)cur*3) << 4 + (s8)cur @0x3d15a-64 =
    433 * (s8)cur; + **(GOT 0xfffff9e0 -> 0x79894 -> 0xe3d92 .data)
    @0x3d16e: DESCRIPCION por pagina, stride 0x1b1 (433).
    popup bl 0x2b334 @0x3d17a con (r0=titulo, r1=-1 rsbs @0x3d16a-c,
    r2=descripcion, r3=0xfff9d7, [sp]=-1, [sp+4]=0x17) +
    play(0x1b,0) @0x3d17e-8c.

## 9. inGameMenuLostMemoryTouch @ELF 0x3d1b4..0x3d2a8 — PORTADA (u127)

- t = getTouchEvent bl 0x22e24 @0x3d1b8 (r4); r5 = **(pool 0x3c538 +
  pc 0x3d1c4 = GOT 0x796fc -> 0x10ea3d) @0x3d1c2; cur = ldrb [r5]
  @0x3d1c4, copia [sp+0xc] @0x3d1c8; r7 = r5.
- readyTouchPress bl 0x22d60 @0x3d1ca; != 0 -> epilogo @0x3d2a6.
- Caja 1 @0x3d1dc-e2: isTouchInBox @0x22fac (t[0], t[4], 0x0a,
  0x85<<1 = 0x10a, 0x28, 0x28). Hit @0x3d1e8: r2 = (s8)cur; r3 =
  cur - 6; cmp r2,#5 bgt @0x3d1f2-f4 -> store @0x3d21a; si no
  epilogo @0x3d1f6.
- Caja 2 @0x3d1f8-206: isTouchInBox (t[0], t[4], 0xd7, 0x10a, 0x28,
  0x28). Hit: (s8)cur <= 0x17 @0x3d212-16 -> r3 = cur + 6 @0x3d218 ->
  store @0x3d21a; si no epilogo.
- 6 barras @0x3d21e-6e: r6 = 0x36 @0x3d21e; r5 = 0 @0x3d220 (r0 = 0
  del beq de la caja 2); loop @0x3d222: isTouchInBox (t[0], t[4],
  r2 = 0x14 FIJO @0x3d22e, r3 = r6, [sp] = 0xdc @0x3d228, [sp+4] =
  0x21 @0x3d22c). Miss: r5 = u8(r5+1) @0x3d264-68, r6 += 0x25
  @0x3d26a, cmp r5,#6 bne @0x3d26e. Hit @0x3d236:
  - strb r5 (idx) -> *(byte)**(pool 0x3c4ae + pc 0x3d242 = GOT
    0x796f0 -> 0x10ea3e) @0x3d242 (el slot seleccionado de la fila).
  - r0 = (s8)cur / 6: r1 = 6 @0x3d23c; blx __aeabi_idiv 0x6e9b8
    @0x3d24a; r3 = (s8)(cur/6) lsls/asrs @0x3d24e-52; r3 = 6 * eso
    (muls @0x3d254); r5 = idx + 6*row @0x3d256; strb -> *0x10ea3d
    (r7) @0x3d258.
  - play(0x1b, 0) bl 0x58a20 @0x3d25a-5e; b epilogo @0x3d262.
- Cierre @0x3d270-86 (tras 6 misses): r7 = r0 = 0 @0x3d272 (r0 = 0
  del ultimo isTouchInBox); r3 = **(pool 0x3bf7e + pc 0x3d27a = GOT
  0x791f8 -> 0x1ec190) @0x3d276-7a; r2 = *(int*)0x1ec190 - 0x28
  (subs @0x3d282); ldm r4!, {r0, r1} @0x3d274 (t[0], t[4]); r3 = r7
  = 0 @0x3d284; isTouchInBox (t0, t4, SCRWIDTH-0x28, 0, 0x28, 0x28)
  @0x3d286. Hit @0x3d28c: setGamePlayStatus(2) bl 0x22850 @0x3d28e-90
  + play(0x1b, r1 = r7 = 0) bl 0x58a20 @0x3d294-98 + strb 2 ->
  *(byte)**(pool 0x3bfb8 + pc 0x3d2a4 = GOT 0x7925c -> 0x10edf1)
  @0x3d29e-a4 (misma global que la caja 2 del touch Select u126).

## 10. Verificacion 1:1 (u127)

- key/touch: comparadas instruccion a instruccion contra el dump
  capstone (direcciones citadas arriba y en los comentarios de
  port/src/ingamemenu.c unidad 6). GOT 0x796fc/0x794b8/0x79890/
  0x79894/0x79efc/0x796f0/0x79df8/0x79f5c resueltas leyendo la GOT
  del ELF con pyelftools (ojo: 0x79efc/0x79f5c son JUMP_SLOT de
  strcat/glEnable — un error de suma pc-rel apuntaba ahi; las sumas
  correctas dan 0x796fc/0x7925c, coherentes con u125/u126).
- Strides de las tablas .data verificados con bytes crudos del ELF
  (0xe7050 stride 0x29 con "KEY_STR_1871".."KEY_STR_1875";
  0xe3d92 stride 0x1b1).
- Golden: tests/ingamemenu_golden.c modos lmkey/lmtouch + espejo
  independiente tests/ingamemenu_test.py (mirror_lmkey /
  mirror_lmtouch, 73 casos, 559 checks OK).

## 11. inGameMenuSetSystemKey @ELF 0x34648..0x34754 - PORTADA (u128)

- sel = getSelectIndex bl 0x28d80 @0x3464a (**GOT 0x79650 -> 0x10ea98,
  igual getter/setter que usa el touch); r4 = GOT base
  (0x4585c+pc(0x34658) = 0x79eb4).
- Gate bKey **0x1066f8 (offset 0xfffff3a0) @0x34656-5e + kc
  **0x1066f4 (0xfffff3a4) @0x34660-64.
- -1/0x32 -> @0x34692: setSelectIndex((sel==0)?3:sel-1) bl 0x28d70
  @0x346a4; SIN play (b 0x34752 @0x346a8).
- -2/0x38 -> @0x3469c: setSelectIndex((sel==3)?0:sel+1).
- -0x10/0x30 -> @0x3473a: change(0x1c,0) bl 0x2cbb0 @0x3473e (el caso
  0x1c con init=0 copia 0x10e98a a 0x10ea3e @0x2cc32 y pone
  popup_type=0) + *0x10ea3e = 8 (movs r2,#8 @0x34744 + strb @0x3474a,
  **GOT 0x796f0, DESPUES del change) + play(0x1c,0) @0x3474e.
- -5/0x35 -> @0x346aa: (u32)sel > 3 (cmp/bhi @0x346ac) -> solo
  play(0x1b,0) @0x3474e via 0x34736-4c. Si no, salto por tabla
  case_uqi bl 0x6e990 @0x346b0; tabla @0x346b4 = bytes crudos
  02 28 2a 2f (target = 0x346b4 + 2*byte):
  - 0 -> 0x346b8: canISave bl 0x34614 @0x346b8 (r6 = retval):
    - != 0: popup(0,-1,0x76102 "KEY_STR_1898",0xfff9d7,-1,4) bl
      0x2b334 @0x346d6 (r2 = 0x41a32+pc(0x346d0) @0x346cc; sp[4]=4;
      sp[0]=-1) + *0x10ede0 = 0 (strb @0x346e2, **GOT 0x79238) +
      setPopupNextStepType(1) bl 0x277d8 @0x34732 (movs r0,#1
      @0x346de) + play(0x1b,0) @0x3474e.
    - == 0: play(0x1b,r6) bl 0x58a20 @0x346ea (adds r1,r6,#0
      @0x346e6; r6 = 0 aqui) + popup(0,-1,0x75b76 "KEY_STR_2002",
      0xf03300,-1,1) bl 0x2b334 @0x346fe (r2 = 0x4147e+pc(0x346f8)
      @0x346f4; sp[4]=1; sp[0]=-1) + play(0x1b,0) SEGUNDO @0x3474e
      (DOBLE play en esta via).
  - 1 -> 0x34704: change(9,0) bl 0x2cbb0 @0x3470c + play(0x1b,0)
    (b 0x34736 @0x34710).
  - 2 -> 0x34708: change(0xa,0) + play(0x1b,0).
  - 3 -> 0x34712: popup(0,-1,0x7610f "KEY_STR_1899",0xfff9d7,-1,4) bl
    0x2b334 @0x34724 (r2 = 0x419f1+pc(0x3471e) @0x3471a; sp[0]=-1
    @0x34722; sp[4]=4 @0x3471c) + *0x10ede0 = 0 (movs r2,#0 @0x3472a +
    strb @0x34730) + setPopupNextStepType(3) (movs r0,#3 @0x3472c +
    bl 0x277d8 @0x34732) + play(0x1b,0) @0x3474e.
- resto -> epilogo @0x34752 (pop {r0,r1,r4-r6,pc}), sin efecto.

## 12. inGameMenuSetSystemTouch @ELF 0x3459c..0x34610 + helpers (u128)

- t = getTouchEvent bl 0x22e24 @0x345a0 (r5); btn = getButtonUIInfo
  bl 0x28d64 @0x345a6: **GOT = 0x28d6a + 0x508e2 = 0x7964C ->
  0x10ea9c = m_stUIButtonArea (verificado con R_ARM_RELATIVE;
  0x79660 -> 0x10ede8 es OTRA global: correccion de pc-rel, el
  comentario antiguo del port citaba 0x79660).
- r7 = btn[0x10]+8 = btn[4]+8 @0x345aa-ae ([sp,#0xc] @0x345b0);
  readyTouchPress bl 0x22d60 @0x345b2 (t[0x10] != 0) -> epilogo
  @0x3460c.
- Loop r6 = 0..3 @0x345ba-e8: isTouchInBox bl 0x22fac @0x345d2
  (t0, t4, x = btn[3] @0x345ca, y = btn[4]+8+btn[8]*i @0x345bc-c4,
  w = btn[0] @0x345c6->sp, h = btn[1] @0x345ce->sp+4). OJO: w/h son
  btn[0]/btn[1], no btn[0]/btn[4] (correccion del apunte previo).
  hit -> setSelectIndex(i) bl 0x28d70 @0x345dc + pressTouchKeyEvent(-5)
  (movs r0,#5 @0x345e0 + rsbs @0x34606 + bl 0x22f88 @0x34608). El
  touch NO llama a play.
- Cierre @0x345ea-fa: r3 heredado de la ultima iteracion (i=3): y =
  btn[4]+8+3*btn[8]; x = *0x1ec190 - 0x1f (GOT 0x44c04+pc(0x345f4) =
  0x791F8); w = h = 0x1f @0x345ee/f6-f8; hit -> pressTouchKeyEvent(-0x10).
- pressTouchKeyEvent @0x22f88: flag *(GOT 0x79248) -> 0x1066b4
  (ldrb/cmp/bne @0x22f8e-92); si era 0: *flag = 1 (strb @0x22f96) y
  *(int*)*(GOT 0x7925c) -> 0x10edf1 = key (str r0,[r3] @0x22f9e;
  store de 32 bits que solapa el byte g_10edf1).
- setPopupNextStepType @0x277d8: *(byte)*(GOT 0x277de+0x51dfa =
  0x795d8 -> 0x10eb0c) = type (strb r0,[r3] @0x277de; SOLO se usa r0:
  r1/r2/r3 en las llamadas de 0x34648 son basura de registro).
- canISave @0x34614 (ya hook del port, u126): recorre 0x81 entradas
  s16 comparando [r3] vs [r2] (ldrsh @0x34626/2c); match -> 0, sin
  match -> 1.
- drawInGameMenuSetSystem @0x41f80 (Ghidra 0x51f80): draw -> diferido
  regla 4 [G], igual que drawInGameMenuHelp 0x3eb28.

## 13. Verificacion 1:1 (u128)

- Tabla case_uqi leida como bytes crudos del ELF con pyelftools
  (02 28 2a 2f) y decodificada con target = 0x346b4 + 2*byte:
  0->0x346b8, 1->0x34704, 2->0x34708, 3->0x34712. Coincide con las
  vias del desensamblado.
- Strings verificadas leyendo .data: 0x76102 "KEY_STR_1898",
  0x7610f "KEY_STR_1899" (el apunte previo decia 0x76111 "Y_STR_1899"
  por un pc mal sumado: add r2,pc @0x3471a -> pc = 0x3471e),
  0x75b76 "KEY_STR_2002".
- GOT resueltas con R_ARM_RELATIVE (valor embebido leido de la
  seccion): 0x7964C -> 0x10ea9c (getButtonUIInfo), 0x79650 ->
  0x10ea98 (set/getSelectIndex), 0x79248 -> 0x1066b4 (flag),
  0x7925c -> 0x10edf1 (arg), 0x795d8 -> 0x10eb0c (next step type),
  0x796f0 -> 0x10ea3e, 0x79238 -> 0x10ede0, 0x791f8 -> 0x1ec190.
- Golden: modos sskey/sstouch + espejos mirror_sskey/mirror_sstouch
  (24 + 31 casos, 614 checks OK); suite completa 0 FALLA; make all +
  make rayapp 0 warnings.
