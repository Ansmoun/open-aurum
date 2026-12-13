# Fase 0 — Matriz MENU IN-GAME (verificacion pdc <-> ASM)

Fase 0 de la METODOLOGIA DEL ADMIN (2026-12-12): descompilar TODAS las
funciones antes de portear + verificacion ASM por funcion, subsistema por
subsistema. Esta matriz cubre el subsistema **MENU IN-GAME** (16 funciones,
SUBSISTEMAS.md: 4 PORTADA / 12 FALTANTE), territorio B2/B3 (BRAVO).

- Fecha: 2026-12-13 · Autor: BRAVO (sesion inicio 01:18 UTC, rama `agent/bravo`)
- Herramienta: `tools/fase0_verify.py` (capstone Thumb sobre
  `extracted/lib/armeabi/libGameNDKLIB.so`, numeros de abajo = salida de la
  herramienta; no copiados a mano).
- Convencion de direcciones verificada empiricamente con prologos:
  **cited (INDEX/Ghidra) = ELF + 0x10000** (p.ej. `changeInGameMenu` INDEX
  0x3cbb0 -> prologo `push` valido @ELF 0x2cbb0; `shopKey` INDEX 0x46f00 ->
  `f8 b5` @ELF 0x36f00). La tabla de `docs/contract_shop.md` rotula
  "INDEX = ELF+0x20000": el numero ELF real (0x36f00) es correcto, la
  rotulacion de la columna INDEX no; el binario manda (ORDENES regla 2).
- `globals (pool)` vacio en casi todas: las globals van via GOT (patron
  `DAT_xxx + ancla`, base 0x79xxx); la resolucion 1:1 se hace en el port de
  cada funcion (mismo metodo de ALFA), aqui se deja el puntero.

## 1. Resumen (16/16 verificadas: pdc existe, ASM desensambla limpio)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Estado port |
|---|---|---:|---:|---:|---|
| changeInGameMenu | 0x2cbb0 | 0xab0 | 347 | 26 | PORTADA |
| drawInGameMenuCharInfo | 0x2fc08 | 0xb30 | 380 | (charinfo) | PORTADA |
| inGameMenuCharInfoKey | 0x30738 | 0x1e0 | 203 | (charinfo) | PORTADA |
| inGameMenuCharInfoTouch | 0x30918 | 0x78 | 53 | (charinfo) | PORTADA |
| drawInGameMenuHelp | 0x3eb28 | 0x188 | 160 | 64 | FALTANTE |
| inGameMenuHelpKey | 0x36194 | 0x84 | 61 | 55 | FALTANTE |
| inGameMenuHelpTouch | 0x36218 | 0xec | 105 | 66 | FALTANTE |
| drawInGameMenuLostMemory | 0x3cd6c | 0x330 | 347 | 126 | FALTANTE |
| inGameMenuLostMemoryKey | 0x3d09c | 0x118 | 127 | 86 | FALTANTE |
| inGameMenuLostMemoryTouch | 0x3d1b4 | 0x108 | 122 | 62 | FALTANTE |
| drawInGameMenuSelect | 0x40534 | 0x2b8 | 310 | 98 | FALTANTE |
| inGameMenuSelectKey | 0x3b5c8 | 0x214 | 235 | 97 | FALTANTE |
| inGameMenuSelectTouch | 0x3b7dc | 0x28c | 264 | 148 | FALTANTE |
| drawInGameMenuSetSystem | 0x41f80 | 0x138 | 138 | 137 | FALTANTE |
| inGameMenuSetSystemKey | 0x34648 | 0x134 | 128 | 99 | FALTANTE |
| inGameMenuSetSystemTouch | 0x3459c | 0x78 | 53 | 38 | FALTANTE |

Los 4 PORTADA ya tienen port 1:1 en `port/src/ingamemenu.c` (sesiones
anteriores); se incluyen para corroboracion: su ASM desensambla limpio y sus
`bl` coinciden con los hooks documentados en `docs/contract_ingamemenu.md`.

## 2. ASM por funcion (salida de fase0_verify.py, literales de pool aparte)

### changeInGameMenu @ELF 0x2cbb0 (0xab0 B, 347 insns)
- prologo: `push {r0, r1, r4, r5, r6, lr}` · epilogo: cola `b 0x2cde6`
- bl: __gnu_thumb1_case_uhi, setPopupType, setButtonInfoIndex,
  setDrawItemInfoStartY2, setSelectIndex, setBoxUIInfo, getBoxUIInfo,
  setButtonUIInfoByBoxInfo, setSendGiftInvenIndex, initSendGiftPhoneNumber,
  setButtonUIBaseInfo
- helpers internos NO listados en INDEX (micro-helpers dentro del rango de la
  funcion): `0x2d554` (`ldr r2,[r4,r2]; strb r3,[r2]; b 0x2d658`),
  `0x2d556` (variante +2) y `0x2d658` = epilogo compartido
  (`pop {r0,r1,r4,r5,r6,pc}`). Al portear: modelar como helper unico de
  escritura de byte + retorno, no como funciones del INDEX.

### drawInGameMenuCharInfo @ELF 0x2fc08 (0xb30 B, 380 insns)
- prologo: `push {r4-r7,lr}` · cola `b 0x2ffaa`
- bl: drawGameUIBox, getDeviceType, GRP_DrawImage, isPad, GL_GetImageWidth,
  GL_GetImageHeight, GRP_DrawSubImage, drawGameUIWidthBox, GRP_SetColor,
  GL_SetFontType, drawThickString, GL_DrawString, drawUnit, GRP_FillBox

### inGameMenuCharInfoKey @ELF 0x30738 (0x1e0 B, 203 insns)
- prologo: `push {r0,r1,r2,r4,r5,lr}` · epilogo: `pop {r0,r1,r2,r4,r5,pc}`
- bl: play, __gnu_thumb1_case_uqi, resetMyStat, setPopupInfo, changeInGameMenu

### inGameMenuCharInfoTouch @ELF 0x30918 (0x78 B, 53 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, setPopupType,
  changeInGameMenu, play

### drawInGameMenuHelp @ELF 0x3eb28 (0x188 B, 160 insns)
- epilogo: `pop {r4-r7,pc}`
- bl: drawGameUIBox, GRP_SetColor, GL_SetFontType, GL_DrawString, drawGameInfo,
  drawSimpleText, GRP_DrawImage, drawCancelButton
- Logica (pdc 0x4eb28): caja 0x118x0xd8 anclada a boxUI (x-0x8c,y-0x5d);
  titulo font2 @x-0x82; cuerpo segun primer char del buffer de pagina:
  `'$'` -> drawGameInfo @y-0x2f, `'#'` -> drawSimpleText(0xf0,3) @x-0x78,
  resto -> drawSimpleText por indice*0x181; pie: `sprintf(buf,"..%d/%d",
  pagina+1, flag?0x25:0x24)` @y+0x61 y 2 imagenes (struct+0x20/0x24);
  drawCancelButton.

### inGameMenuHelpKey @ELF 0x36194 (0x84 B, 61 insns)
- bl: changeInGameMenu, play
- Logica (pdc 0x46194): gate de global activa (return si 0). Key -3/0x34:
  pagina-1 con clamp a 0 (`$`=fin); key -4/0x36: +1 con clamp a `'$'`;
  key -0x10/0x30: `changeInGameMenu(7,0)` + `play(0x1c)`.

### inGameMenuHelpTouch @ELF 0x36218 (0xec B, 105 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, changeInGameMenu,
  saveOption, play
- Logica (pdc 0x46218): `readyTouchPress()` gate; rect (x-0x41, y+0x56,
  0x2d,0x2d) = pagina-1; rect (x+0x14, y+0x56, 0x2d,0x2d) = +1 con tope
  `'$'`/`'#'` segun flag (si flag: solo `$` corta; si no: `#`); rect cancel
  (boxUI-0x1f, 0, 0x1f,0x1f) -> `changeInGameMenu(7,0)` + `saveOption()` +
  `play(0x1c)`.

### drawInGameMenuLostMemory @ELF 0x3cd6c (0x330 B, 347 insns)
- epilogo: `pop {r4-r7,pc}`
- bl: drawGameUIBox, drawGameUIWidthBox, GRP_SetColor, GL_SetFontType,
  drawThickString, GRP_FillBox, GL_DrawString, GRP_DrawImage, drawSimpleText,
  GRP_DrawSubImage, drawCancelButton
- Logica (pdc 0x4cd6c): caja centrada (w/2,h/2) con drawGameUIWidthBox 0x8c;
  pagina = idx/6 (`__divsi3`); 6 filas desde y=0x3a paso 0x25: banda
  GRP_FillBox(0x14,0xdc,0x15), fila seleccionada con color alto; entrada
  vacia (byte==0) -> string fija @0x8c + icono (struct+0xcc) @0x18; entrada
  con dato -> `strcpy(buf, base + (idx)*0x29)` @0x82 (stride NOMBRE 0x29);
  detalle si idx<0x1e y byte fila==1: drawSimpleText nombre (idx*0x29) +
  descripcion (idx*0x1b1, stride DESC 0x1b1); 5 pips de pagina (subimage 6x6
  paso 10 desde x=0x6e, seleccionado y=idx*10+0x6e) y 2 imagenes
  (struct+0x98/0x9c) @y=0x11e; drawCancelButton.

### inGameMenuLostMemoryKey @ELF 0x3d09c (0x118 B, 127 insns)
- bl: setPopupInfo, setGamePlayStatus, play
- Logica (pdc 0x4d09c): idx es byte, 28 entradas (tope 0x1c). -1/0x32: -1
  (0 corta); -2/0x38: +1 (>0x1c corta); -3/0x34: -6 (<6 corta); -4/0x36: +6
  (>0x17 corta); -0x10/0x30: `setGamePlayStatus(2)` + `play(0x1c)`;
  -5/0x35: si byte fila==1 -> `setPopupInfo(nombre=base+idx*0x29,
  desc=base2+idx*0x1b1)` + `play(0x1b)`. Retorno CONCAT44.

### inGameMenuLostMemoryTouch @ELF 0x3d1b4 (0x108 B, 122 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, play, setGamePlayStatus
- Logica (pdc 0x4d1b4): rect (10,0x10a,0x28,0x28) = -6 (idx<6 corta);
  rect (0xd7,0x10a,0x28,0x28) = +6 (idx>0x17 corta); 6 rects de fila
  (0x14, y, 0xdc,0x21, paso 0x25 desde y=0x36) -> idx = fila + (idx/6)*6 +
  `play(0x1b)`; cancel (boxUI-0x28, 0x28x0x28) -> `setGamePlayStatus(2)` +
  `play(0x1b)` + global=2.

### drawInGameMenuSelect @ELF 0x40534 (0x2b8 B, 310 insns)
- cola `b 0x40606` · global de pool: 0x172a39 (unico literal en rango global)
- bl: drawDarkBackground, drawGameUIBox, GRP_SetColor, GL_SetFontType,
  GRP_DrawSubImage, getCashDungeonPlayStruct, canISave, GL_DrawString,
  GRP_DrawImage, GRP_SetAlpha, GRP_FillBox, GRP_DrawBox, getLocalizedString,
  drawCancelButton
- Logica (pdc 0x50534): caja 0x140x0xf0 centrada (x-0xa0,y-0x78); rejilla 3x3
  de iconos 0x24x0x24 (subimage de atlas struct+0xb0) con paso col 0x6e /
  fila 0x46, x0=x-0x6e, y0=y-0x50; label por celda (stride 0x10) con
  overrides: celda 7 -> texto por cashDungeon/modo==2, celda 6 -> por
  canISave; imagen grande struct+0xb4 (modo 1) o +0xb8 (modo 2); 2 pips
  condicionales (struct+0xfc; counters +0xc0/+0xc4 > 0 y pagina/6 < 3) en
  y-0x60 / y-0x1a; barra inferior GRP_SetAlpha(0x96) fill+box
  (5, y-0x1e, 0x96,0x1a) con `sprintf(localized, contador)` e imagen
  struct+0x114; drawCancelButton.

### inGameMenuSelectKey @ELF 0x3b5c8 (0x214 B, 235 insns)
- bl: __gnu_thumb1_case_uqi, checkCraftCrystal, canISave, setPopupInfo,
  setProcessingType, getCashDungeonPlayStruct, changeInGameMenu,
  setGamePlayStatus
- Logica (pdc 0x4b5c8): cursor 3 columnas (0..8). -1/0x32: -3 con wrap
  (<0 -> +6); -2/0x38: +3 (>=9 -> -6); -3/0x34: -1 (clamp 0); -4/0x36: +1
  (clamp 8); -0x10: `setGamePlayStatus(2)`; -5/0x35 (accion):
  jumptable por cursor con fallback `changeInGameMenu(cursor,1)` si >=9.
  **PENDIENTE 1:1**: Ghidra NO recupero el jumptable
  (`Could not recover jumptable at 0x4b698`); antes de portear hay que
  decodificar la tabla a mano desde ELF ~0x3b69c (u16 offsets, patron
  `case_uqi` como en u44/u50). Los overrides de celdas 6/7/8 y el caso 0x0e
  (setProcessingType(5)) aparecen en Touch y delimitan que debe cubrir la
  tabla.

### inGameMenuSelectTouch @ELF 0x3b7dc (0x28c B, 264 insns)
- cola `b 0x3b79c`
- bl: getTouchEvent, readyTouchPress, closePointToRect, __gnu_thumb1_case_uqi,
  checkCraftCrystal, canISave, setPopupInfo, setProcessingType,
  getCashDungeonPlayStruct, changeInGameMenu, setGamePlayStatus
- Logica (pdc 0x4b7dc): 9 rects de celda 0x5a*0x46 (x-0x99+col*0x6e,
  y-0x69+fila*0x46) -> cursor=hit; mapeo de accion: 0/1/2/5 directo,
  3->4, 4->checkCraftCrystal()+global=2+0x16, 6->0x21, 7->0x12, 8->7;
  celda 0x12: popup de guardado segun cashDungeon (string A) / modo==2
  (string B) / canISave (OK -> `changeInGameMenu(0x23,1)`+global=0; fallo ->
  popup + global=0); celda 0x21 (0x6): canISave==0 -> popup + globals
  (cursor, modo); celda 0x0e: canISave==0 -> popup; si no ->
  `setPopupInfo(...,4)` + `setProcessingType(5)`; fuera de rejilla: rect
  (0, y-0x23, 0x9b,0x23) -> `setGamePlayStatus(4)` + `changeInGameMenu(0x22,1)`;
  cancel (boxUI-0x28) -> `setGamePlayStatus(2)` + global=2.

### drawInGameMenuSetSystem @ELF 0x41f80 (0x138 B, 138 insns)
- epilogo: `pop {r4-r7,pc}`
- bl: getBoxUIInfo, getButtonUIInfo, drawDarkBackground, drawGameUIBox,
  drawGameUIWidthBox, GRP_SetColor, GL_SetFontType, drawThickString,
  GL_DrawString
- Logica (pdc 0x51f80): 2 cajas UI + widthbox 0x55; titulo drawThickString
  @x+0x2e; 4 opciones iteradas desde buttonUIInfo (y=bUI[4]+8+i*bUI[8],
  x=bUI[5], ancho bUI[0]) con strings locales copiadas de la rodata
  `KEY_STR_187` @Ghidra 0x5209c (ELF 0x4209c) — el pdc muestra la
  construccion por words (artefacto de Ghidra, no loops reales); 4
  GL_DrawString con paso bUI[8]. NOTA: la 4a fila usa `DAT_000520a8`
  (string distinta de KEY_STR_187).

### inGameMenuSetSystemKey @ELF 0x34648 (0x134 B, 128 insns)
- bl: getSelectIndex, setSelectIndex, __gnu_thumb1_case_uqi, canISave,
  setPopupInfo, play, changeInGameMenu, setPopupNextStepType
- Logica (pdc 0x44648): getSelectIndex (0..3). -1/0x32: idx-1 (clamp 0);
  -2/0x38: idx+1 (clamp 3); -0x10/0x30: `changeInGameMenu(0x1c,0)` + global=8
  + `play(0x1c)`; -5/0x35 (accion): case 0 -> `canISave()` ?
  setPopupInfo(guardar, popup nextstep) : `play(0x1b)` + popup de error;
  case 1 -> `changeInGameMenu(9,0)`; case 2 -> `changeInGameMenu(10,0)`;
  case 3 -> setPopupInfo + `setPopupNextStepType(3)`; `play(0x1b)` al final.
  Retorno CONCAT44.

### inGameMenuSetSystemTouch @ELF 0x3459c (0x78 B, 53 insns)
- bl: getTouchEvent, getButtonUIInfo, readyTouchPress, closePointToRect,
  setSelectIndex, pressTouchKeyEvent
- Logica (pdc 0x4459c): 4 rects (bUI[3], bUI[4]+8+i*bUI[8], bUI[0], bUI[1])
  -> `setSelectIndex(i)` + `pressTouchKeyEvent(-0x10)` (el key handler hace
  el resto); cancel (boxUI-0x1f, 0x1f) -> `pressTouchKeyEvent(-0x10)`.

## 3. Quirks y notas transversales (verificados contra binario/pdc)

1. **Doble convencion de keycodes**: los handlers Key reciben negativos
   (-0x10 salir, -1 arriba, -2 abajo, -3 izq, -4 der, -5 accion) y los
   handlers Touch sintetizan `pressTouchKeyEvent(-N)`; pero el mismo
   `switch` acepta los positivos 0x30/0x32/0x34/0x35/0x36/0x38 (mismos
   significados). Port: cubrir ambas ramas del switch (el binario las tiene
   duplicadas 1:1).
2. **Jumptable sin recuperar** en `inGameMenuSelectKey` @ELF 0x3b698 (ver
   PENDIENTE arriba). Bloquea el port 1:1 de esa funcion hasta decodificarla.
3. **GOT pattern**: todas las globals van por `DAT_xxx + ancla` con base GOT
   0x79xxx; en la matriz no se listan (la herramienta filtra 0x100000-
   0x1fffff y las bases GOT no caen ahi). Resolucion GOT funcion a funcion en
   el port (metodo de ALFA, contract_shop.md SS2).
4. `changeInGameMenu` es el dispatcher central de menus (id de menu por
   parametro) y ya esta PORTADO: los ids vistos en las FALTANTE
   (7 help, 9, 10, 0x1c, 0x22, 0x23) deben existir en su jumptable del port.
5. Rowbase LostMemory: stride NOMBRE 0x29, stride DESC 0x1b1, 28 entradas,
   paginas de 6; vacio = byte 0 de la tabla de flags.

## 4. Estado y siguiente paso

- Matriz MENU IN-GAME: 16/16 funciones con pdc leido + ASM verificado.
- Port de las 12 FALTANTE: bloqueado solo por la regla de REFERENCIA-VISUAL
  (regla 6 de ORDENES.md) para los draw*; los Key/Touch son logicos y
  porteables con golden espejo. Siguiente unidad Fase 0: subsistema
  INVENTARIO/EQUIPO (54 faltantes) o QUICKSLOTS (12), segun ORDEN del COORD.
