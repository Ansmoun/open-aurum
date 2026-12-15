# Fase 0 — Matriz EVENTOS/CUTSCENE/DIALOGO/QUEST (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **EVENTOS/CUTSCENE/
DIALOGO/QUEST** (SUBSISTEMAS.md detalle: 56 funciones, 39 PORTADAS /
17 FALTANTE), carril B2 (BRAVO). Mismo metodo y convencion que
`docs/fase0_menu_ingame.md` (addr citada = ELF + 0x10000; binario manda).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <17 nombres>` (17/17 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (17/17 FALTANTE verificadas; 17 PORTADAS)

ESTADO 2026-12-14 (BRAVO, sesion U41): las 17 funciones FALTANTE estan
portadas a C limpio con golden espejo propio, INCLUIDA `requestPurchase`
(JNI puro, portada u82 como hook inyectable — ver §2 "Compra (JNI)").
Portadas: questbookui (u64-u66), touchevent x7 (u67-u73), sceneinput x3
(u74-u76), questionpopup x2 (u77-u78), uibox/drawGameUIBaseDialogueBox
(u79), drawGameUIMapBox + drawMapBox (u80-u81), requestPurchase (u82,
`port/src/purchase.c` + golden 8 casos). El billing real sigue en
RED/CASH-OMITIDA (decision Ansmoun): lo portado es el flujo JNI 1:1 con
mock JNIEnv para A/B; la observacion real en dispositivo queda para M9
(Frida, entorno del admin).

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---:|---:|---:|---|
| cutSceneKey | 0x47244 | 0x30 | 24 | 12 | logica |
| cutSceneTouch | 0x4720c | 0x38 | 24 | 25 | logica |
| dialogTouch | 0x4aae8 | 0xc4 | 71 | 37 | logica |
| dragGameTouchEvent | 0x22db8 | 0x34 | 25 | 23 | logica |
| dragTouchEvent | 0x23204 | 0x84 | 54 | 29 | logica |
| drawGameUIBaseDialogueBox | 0x6131c | 0x354 | 394 | 85 | draw |
| drawInGameMenuQuestBook | 0x34144 | 0x458 | 417 | 153 | draw |
| drawLeftRightQuestionPopup | 0x27f50 | 0x128 | 136 | 46 | draw |
| inGameMenuQuestBookKey | 0x33e5c | 0x2e8 | 325 | 172 | logica |
| inGameMenuQuestBookTouch | 0x33c54 | 0x15c | 157 | 70 | logica |
| initTouchEvent | 0x22e50 | 0x1c | 13 | 12 | logica |
| leftRightQuestionPopupTouch | 0x2af78 | 0xd8 | 92 | 49 | logica |
| pressGameTouchEvent | 0x22d74 | 0x44 | 33 | 28 | logica |
| pressTouchEvent | 0x23104 | 0x88 | 55 | 32 | logica |
| releaseGameTouchEvent | 0x22dec | 0x38 | 27 | 24 | logica |
| releaseTouchEvent | 0x2318c | 0x78 | 49 | 25 | logica |
| requestPurchase | 0x1c8c4 | 0x98 | 76 | 37 | JNI hook |

Sin jumptables sin recuperar en este lote (0 casos; las del submenu quest
de mi PENDIENTE resuelven por cadena if/else de keycodes).

## 2. ASM + logica por funcion

### Familia touch-event (6 funciones, nucleo de input de juego)

#### initTouchEvent @ELF 0x22e50 (0x1c B, 13 insns)
- bl: updateTouchPressCounter
- Logica (pdc 0x32e50): `updateTouchPressCounter(); if (g->flag10 == 0)
  g->flag10 = 1;` Reset de estado de touch + activacion.

#### pressGameTouchEvent @ELF 0x22d74 (0x44 B, 33 insns)
- bl: getViewType
- Logica (pdc 0x32d74): escribe struct touch `t`: `t[0x10] = 0`;
  `axis = (getViewType() == 2) ? y : (screen_w - x)` (swap de eje en
  vista 2 + espejo horizontal); `t[0x11] = 1` (pressed); `t[0..3] =
  {axis, mirror, axis, mirror}`; `t[5] = 0`. Estado inicial de pulsacion.

#### releaseGameTouchEvent @ELF 0x22dec (0x38 B, 27 insns)
- bl: getViewType
- Logica (pdc 0x32dec): mismo swap/espejo; `t[0] = axis; t[1] = mirror;
  t[0x11] = 0` (released). Gemelo de press sin inicializar el resto.

#### dragGameTouchEvent @ELF 0x22db8 (0x34 B, 25 insns)
- bl: getViewType
- Logica (pdc 0x32db8): `t[0] = axis; t[1] = mirror` sin tocar flag
  0x11. Variante mas corta de las tres.

#### pressTouchEvent @ELF 0x23104 (0x88 B, 55 insns)
- bl: checkReturnKey, readyTouchPress, pressGameTouchEvent, isPad,
  gamePlayingPressTouch, gamePlayingPressTouch4iPad
- Logica (pdc 0x33104): gate `checkReturnKey() == 0`; si flag global de
  escala activo: `x = x * scaleX / scaleW; y = y * scaleY / scaleH`
  (divisiones `__divsi3`); gate `readyTouchPress() != 0`; despacha
  `pressGameTouchEvent` + `isPad() ? gamePlayingPressTouch4iPad(x,y,0) :
  gamePlayingPressTouch(x,y)`.

#### dragTouchEvent @ELF 0x23204 (0x84 B, 54 insns)
- bl: checkReturnKey, dragGameTouchEvent, isPad,
  gamePlayingPressTouch4iPad, gamePlayingPressTouch
- Logica (pdc 0x33204): igual a pressTouchEvent pero SIN
  `readyTouchPress` y SIN `pressGameTouchEvent` (solo dragGameTouchEvent);
  reutiliza los mismos handlers de press con tercer arg 1. Gemelo
  estructural de pressTouchEvent (diff: 1 gate).

#### releaseTouchEvent @ELF 0x2318c (0x78 B, 49 insns)
- bl: releaseGameTouchEvent, isPad, gamePlayingReleaseTouch4iPad,
  gamePlayingReleaseTouch
- Logica (pdc 0x3318c): SIN gate checkReturnKey; aplica escala; despacha
  release. Unica de la familia sin gate.

### Cutscene: salto

#### cutSceneKey @ELF 0x47244 (0x30 B, 24 insns)
- bl: ninguno · prologo leaf `ldr r3,[pc,#0x20]`
- Logica (pdc 0x57244): si `*g_key_char != 0 && *g_int == 0x23` entonces
  `*g_skip_byte = 1`. Salto de cutscene por tecla: keycode 0x23 sostenido.

#### cutSceneTouch @ELF 0x4720c (0x38 B, 24 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, pressTouchKeyEvent
- Logica (pdc 0x5720c): si `readyTouchPress() == 0` y el punto cae en
  rect `(g_x - 0x4b, 0, 0x4b, 0x23)` (zona inferior-izquierda) ->
  `pressTouchKeyEvent(0x23)` (inyecta la misma keycode que la via tecla).
- QUIRK: la funcion devuelve constantes `(0x4b, 0x23)` en r0/r1 cuando no
  hay pulsacion y los params originales cuando la hay; los callers
  parecen ignorar el retorno — verificar en port.

### Dialogo

#### dialogTouch @ELF 0x4aae8 (0xc4 B, 71 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect,
  clearAllDialogEmoticon, nextDialogSetting, clearDialogBuffer, putEvent,
  setGameStatusGamePlaying
- Logica (pdc 0x5aae8): gates `readyTouchPress() == 0` y `*g_counter < 1`;
  tap en rect `(w - 0x4b, 0, 0x4b, 0x23)` -> `clearAllDialogEmoticon()`;
  si el tap NO cae ahi: `nextDialogSetting()`; si retorno 0 (dialogo
  terminado) y dos flags globales en 0 -> `clearDialogBuffer();
  putEvent(g_ev, 2, 6, 9);
  setGameStatusGamePlaying(*g_status)` (vuelve al juego). Avance de
  dialogo por tap; cierre automatico al agotar lineas.

### Quest book (submenu del menu in-game; cubre quest status 2 de mi PENDIENTE)

#### inGameMenuQuestBookTouch @ELF 0x33c54 (0x15c B, 157 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect,
  setGameStatusGameMenu, changeInGameMenu, play
- Logica (pdc 0x43c54): 6 filas de lista en `x=0x14, y=0x36 + i*0x25,
  w=0xdc, h=0x21`; tap en fila: si `quest_id < 0` return; `sel = row +
  (sel / 6) * 6`. Flecha prev `(10, 0x10a, 0x28, 0x28)`: `sel -= 6` solo
  si `sel > 5`. Flecha next `(0xd7, 0x10a, 0x28, 0x28)`:
  `sel += 6` si `sel + 6 < pages * 6` con `pages = ceil(count / 6)`.
  Boton cerrar `(g_w - 0x28, 0, 0x28, 0x28)`:
  `setGameStatusGameMenu(4); changeInGameMenu(0x1c, 0); *g_estado = 6;
  play(0x1c, 0)`.

#### inGameMenuQuestBookKey @ELF 0x33e5c (0x2e8 B, 325 insns)
- bl: checkShowQuest, setPopupInfo, changeInGameMenu, play
- Logica (pdc 0x43e5c): doble convencion de keycodes, resuelta por cadena
  if/else (SIN jumptable):
  - back: `-0x10` / `0x30` -> `changeInGameMenu(0x1c, 0); *g_estado = 5;
    play(0x1c, 0)`
  - sel-1: `-1` / `0x32` (clamp `sel == 0` -> return)
  - sel+1: `-2` / `0x38` (clamp `< pages * 5 - 1`)
  - pag+5: `-4` (clamp `pages * 5 <= sel + 5` -> return)
  - pag-5: `0x34` (clamp `sel < 5` -> return)
  - `-3`: NO-OP explicito (cae fuera de todas las ramas)
  - select: `-5` / `0x35` -> `checkShowQuest(quest_id)`;
    texto de detalle con `sprintf` (stride nombres `* 0xff`; progreso:
    tabla tipo 1 `+8+2 * 0x39`, tipo 2 `+6+2 * 0x2d`; comparacion con
    contador global);
    `setPopupInfo(popup_x + id * 0x31, color_segun_completada, texto,
    ..., -1, 0x17)`; `play(0x1b, 0)`.
- QUIRKS (binario manda, documentar en port): mezcla 6/5 — `pages` se
  calcula como `ceil(count / 6)` pero los clamps de teclado usan
  `pages * 5`, mientras el touch usa `pages * 6`; con count no multiplo
  de 6 el teclado permite seleccionar hasta `pages*5-1`, el touch hasta
  `pages*6-1`. Nombres de quest: tabla con stride `0x31` (49) en UI y
  `0xff` (255) en strings.

#### drawInGameMenuQuestBook @ELF 0x34144 (0x458 B, 417 insns)
- bl: drawGameUIBox, drawGameUIWidthBox, GRP_SetColor, GL_SetFontType,
  drawThickString, GRP_FillBox, GL_DrawString, checkShowQuest,
  drawSimpleText, getLocalizedString
- Logica (pdc 0x44144): pantalla completa `drawGameUIBox(0,0,w,h,0,2)`;
  panel izquierdo `GRP_FillBox(x+10, 0x28, w/2 - 0x14, h - 0x41, 0, 2)`;
  6 filas `y = 0x37 + i*0x25`, `w = 0xdc, h = 0x15`, fila seleccionada
  (`i == sel % 6`) con color de highlight; titulo de quest
  `GL_DrawString(id * 0x31 + tabla_nombres, 0x82, y+3, 1)`, color segun
  byte de completada; panel derecho: `checkShowQuest(id)` + detalle
  `drawSimpleText` con el mismo sprintf de progreso que la via teclado
  (usando `getLocalizedString`); paginacion: `pages` puntos 6x6
  (step 10, activo el de `sel / 6`); flechas atlas `+0x98` / `+0x9c`
  en `(0x1e, 0x11e)` y `(0xeb, 0x11e)`.

### Popups de pregunta SI/NO

#### drawLeftRightQuestionPopup @ELF 0x27f50 (0x128 B, 136 insns)
- bl: getPopupInfo, getPopupArea, drawGameUIBox, GRP_DrawImage,
  getStrHalfHeight, drawSimpleText, drawGameUIWidthBox, GRP_SetColor,
  GL_DrawString
- Logica (pdc 0x37f50): gate `popup_info + 0x88 != 0`; caja
  `drawGameUIBox(area[2..5], 0, 1)`; X de cerrar
  `GRP_DrawImage(atlas + 0x44, area_x + area_w - 0x19, area_y + 8)`;
  titulo centrado con `getStrHalfHeight`; dos sub-cajas
  `drawGameUIWidthBox(area[8..9] / area[10..11], area[0xc], 0, 0x10)`;
  etiquetas `GL_DrawString` centradas (half-width); cursor
  `GRP_DrawImage(atlas + 0x18, box + w - 0x14, box + h - 10)` sobre la
  opcion activa segun byte global de seleccion.

#### leftRightQuestionPopupTouch @ELF 0x2af78 (0xd8 B, 92 insns)
- bl: getTouchEvent, getPopupArea, readyTouchPress, closePointToRect,
  getSortIndex, wearItem, setPopupType, play
- Logica (pdc 0x3af78): gates `readyTouchPress() == 0`; rect izq =
  `area[0x20..0x24]` -> `wearItem(item, getSortIndex(idx), 3)`;
  rect der = `area[0x28..0x2c]` -> `wearItem(item, getSortIndex(idx), 4)`;
  ambos -> `setPopupType(0)` (sin play). X de cerrar =
  `(area_x + area_w - 0x19, area_y + 8, 0x28, 0x28)` ->
  `setPopupType(0); play(0x1c, 0)`. Slots de area consistentes con el
  draw (0x20/0x28 = cajas izq/der).

### Caja de dialogo base (9-slice)

#### drawGameUIBaseDialogueBox @ELF 0x6131c (0x354 B, 394 insns)
- bl: GRP_SetAlpha, GRP_DrawSubImage, GRP_SetColor, GRP_FillBox
- Logica (pdc 0x7131c): 9-slice parametrizada por struct `s` de 11 ints:
  corners `s[4]x s[5]` desde atlas `(s[0], s[1])` tamano total
  `(s[2], s[3])`; 4 esquinas + bordes tileados (`s[6]` stride horizontal,
  `s[7]` stride vertical, con loops de resto 1px) + fill
  `GRP_FillBox` con `s[10]` si `s[8] == 0`; alpha `s[9]` en todas las
  llamadas; indicador extra `GRP_FillBox(0x17 x 0x14)` en
  `(x, y+h - s[5])` cuando `param_8 > 0` (marcador de nombre/hablante).
- NOTA port: en el segundo loop vertical derecho el pdc muestra
  `y + iVar2 * s[7]` (multiplicacion) donde el resto usa offsets
  acumulados — artifact del pdc; verificar contra ASM al portar (los
  loops de borde usan contadores, no pointers).

### Compra (JNI)

#### requestPurchase @ELF 0x1c8c4 (0x98 B, 76 insns) — PORTADA u82 (2026-12-14)
- bl: NINGUNO (todas las llamadas son indirectas `blx rX` por vtable —
  el verificador confirma 0 bl directos). ASM 0x1c8c4..0x1c946
  re-verificado insn a insn con capstone esta sesion.
- Port: `port/src/purchase.c` (`purchase_request`) + golden espejo
  `tests/purchase_test.py` (8 casos, driver `tests/purchase_golden.c`
  con mock JNIEnv). ASAN/UBSAN limpio.
- Globals (anclas reales del pool 0x1c948..0x1c958 + add rX,pc):
  `g_vm = *(0x1062d8)` (JavaVM*, .bss — .bss empieza en 0x1062d8),
  `g_clazz = *(0x1062dc)` (.bss, adyacente), `env_slot = *(GOT 0x791ec)`
  (&var JNIEnv* que escribe AttachCurrentThread), `mid_slot =
  *(GOT 0x791f0)` (&var jmethodID). NOTA: leer la vaddr del .got como
  file offset da basura (relocations); mapeo vaddr->off = -0x10000 en
  ese tramo (ver docs/globals.md).
- Literales rodata: "requestPurchaseItem" @0x74b40 y
  "(Ljava/lang/String;I)V" @0x74b54 (metodo ESTATICO: (String, int)V).
- Vtables JNI (offset = 4*indice de JNINativeInterface):
  JavaVM+0x10 AttachCurrentThread(vm, &env, NULL) — retorno ignorado;
  env+0x1c4 GetStaticMethodID (idx 113); env+0x29c NewStringUTF
  (idx 167); env+0x1c8 CallStaticObjectMethod (idx 114; payload via
  pila [sp], 5o arg); env+0x5c DeleteLocalRef (idx 23).
- Secuencia: vm==0 -> return 0; AttachCurrentThread; clazz==0 ->
  return 0; mid = GetStaticMethodID(*env_slot, clazz, 0x74b40,
  0x74b54); *mid_slot = mid; QUIRK: si mid==0 devuelve 1 igualmente
  (0x1c90e) — solo vm/clazz nulos dan 0; NewStringUTF(producto);
  CallStaticObjectMethod(env, clazz, mid, jstr, payload);
  DeleteLocalRef(jstr); return 1.
- OJO 1:1: `*env_slot` se RELEE antes de CADA llamada (0x1c8ee,
  0x1c912, 0x1c922, 0x1c938) — el port replica la releccion (golden U5
  la cubre con mutacion de la var env entre getmid y las calls).
- DECISION: billing real -> RED/CASH-OMITIDA (decision Ansmoun); el
  flujo JNI queda portado con hooks inyectables para A/B. La caja
  negra con observacion real en dispositivo pertenece a M9 (Frida,
  requiere entorno del admin). Cero logica de juego en la funcion.

## 3. Quirks y decisiones para el port

1. Familia touch (press/drag/release x game/plain): swap de eje +
   espejo `screen_w - x` cuando `getViewType() == 2`; unificable en un
   helper de coordenadas en port (los 6 son wrappers finos).
2. dragTouchEvent reutiliza gamePlayingPressTouch* con arg 1 (no hay
   gamePlayingDragTouch*) — respetar en port.
3. cutSceneTouch retorna constantes (0x4b, 0x23) — quirk sin efecto
   aparente; documentar.
4. Quest book: mezcla 6/5 entre clamps de teclado (`pages * 5`) y touch
   (`pages * 6`) con `pages = ceil(count / 6)`; keycode `-3` no-op.
   Strides de tablas: nombres UI `0x31`, strings `0xff`, progreso
   `*8+2 *0x39` / `*6+2 *0x2d`.
5. requestPurchase = JNI puro (0 bl) -> PORTADA u82 con hooks
   inyectables (purchase.c); billing real sigue RED/CASH-OMITIDA y la
   observacion real en dispositivo es M9.
6. drawGameUIBaseDialogueBox: struct de 11 campos; verificar el loop
   derecho del pdc contra ASM en el port.
