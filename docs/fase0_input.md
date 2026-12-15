# Fase 0 — Matriz INPUT (TOUCH/KEY/PAD) (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **INPUT**
(SUBSISTEMAS.md detalle: 21 funciones, 8 PORTADAS / 13 FALTANTE), carril B2
(BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`

## 1. Resumen (13/13 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---:|---:|---:|---|
| updateTouchPressCounter | 0x22e30 | 0x20 | 16 | 20 | pura |
| checkReturnKey | 0x60b88 | 0x54 | 41 | 18 | pura |
| mainMenuHelpKey | 0x2a1ac | 0x8c | 64 | 55 | logica |
| mainMenuHelpTouch | 0x2a238 | 0xec | 105 | 66 | logica |
| newGameTouch | 0x2b490 | 0xf0 | 104 | 50 | logica |
| newGameKey | 0x2b668 | 0xec | 107 | 79 | logica |
| stuffPocketKey | 0x32658 | 0x1b8 | 210 | 151 | logica |
| drawVirtualPad | 0x4f768 | 0x188 | 175 | 56 | draw |
| virtualPadTouch | 0x4f8f0 | 0x16c | 147 | 74 | logica |
| drawVirtualPad4iPad | 0x4fc64 | 0x1a8 | 186 | 67 | draw |
| virtualPad4iPadTouch | 0x4fe0c | 0x16c | 147 | 74 | logica |
| drawControlCustom | 0x4ff78 | 0x2d0 | 315 | 123 | draw |
| controlCustomTouch | 0x50248 | 0x2f4 | 348 | 165 | logica |

## 2. ASM + logica por funcion

### updateTouchPressCounter @ELF 0x22e30 (0x20 B, 16 insns)
- prologo `ldr r3,[pc,#0x18]` (leaf, sin push), epilogo `bx lr` · bl: ninguno
- Logica (pdc 0x32e30): `c = struct[0x14]`; si `c >= 0`: `c = (c < 10) ?
  c+1 : -1`; escribe. Contador de press sostenido con reset a -1 al llegar a
  10. Pura (golden directo).

### checkReturnKey @ELF 0x60b88 (0x54 B, 41 insns)
- bl: getPopupType · epilogo pop
- Logica (pdc 0x70b88): devuelve true si `*g1 == 3`; si no: true si
  `getPopupType() == 0x14`; si no: false salvo `*g1 == 2 && *g2 == 1 &&
  unit[0x96] == 0x0b` (estado 11 del heroe). Cadena de gates exacta 1:1
  (evaluacion cortocircuitada, el ASM evalua en el orden del pdc).

### mainMenuHelpKey @ELF 0x2a1ac (0x8c B, 64 insns)
- bl: setGameStatusGameMenu, play
- Logica: tecla -> `setGameStatusGameMenu(...)` + play (ayuda del menu
  principal; pantalla de retorno).

### mainMenuHelpTouch @ELF 0x2a238 (0xec B, 105 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, setGameStatusGameMenu, play
- Logica: mismo retorno con rect(s) de touch.

### newGameKey @ELF 0x2b668 (0xec B, 107 insns)
- bl: setGameStatusGameMenu, setPopupInfo, play
- Logica (pdc 0x2b668): confirmacion de "nueva partida" por teclado (popup
  setPopupInfo + retorno de estado).

### newGameTouch @ELF 0x2b490 (0xf0 B, 104 insns)
- Mismos bl + getTouchEvent/readyTouchPress/closePointToRect: variante touch.

### stuffPocketKey @ELF 0x32658 (0x1b8 B, 210 insns)
- bl: play (unico!)
- Logica (pdc 0x32658): dispatcher de teclas del "stuff pocket" con SOLO
  efectos de sonido externos: toda la logica es escritura de globals/jumptable
  interna (case_uqi). Requiere decodificar su jumptable en el port (mirar
  warning pdc si existe).

### drawVirtualPad @ELF 0x4f768 (0x188 B, 175 insns)
- bl: GRP_DrawImage, GL_SetFlipType, GRP_DrawImageEX, canISave, GRP_SetAlpha
- Logica: pad virtual (d-pad + botones) con flip y alpha; icono de guardado
  condicionado a canISave.

### drawVirtualPad4iPad @ELF 0x4fc64 (0x1a8 B, 186 insns)
- Mismos bl + GRP_SetScale: variante escalada.

### virtualPadTouch @ELF 0x4f8f0 (0x16c B, 147 insns) y virtualPad4iPadTouch @0x4fe0c (0x16c B, 147 insns)
- bl (identico en ambas): getTouchEvent, readyTouchPress, closePointToRect,
  stop, stopVib, play, setUnitStatus, setGamePlayStatus, canISave,
  changeInGameMenu, setPopupInfo
- Logica: touch del pad virtual: botones de pausa/menu/guardado; stop
  (BGM) + stopVib; gates canISave; popups. Gemelas (misma cantidad de
  insns) — verificar duplicacion de bytes en el port.

### drawControlCustom @ELF 0x4ff78 (0x2d0 B, 315 insns)
- bl: GRP_SetScale, GRP_DrawImageEX, GRP_SetColor, GRP_DrawBox,
  drawQuickSlot, drawGameUIBox, drawGameUIWidthBox, GL_DrawString,
  drawGameUIActiveBox, drawCancelButton
- Logica: pantalla de configuracion de controles; incrusta drawQuickSlot
  (la posicion de los slots es parte del layout configurable).

### controlCustomTouch @ELF 0x50248 (0x2f4 B, 348 insns)
- bl: getTouchEvent, readyTouchPress, closePointToRect, setPopupInfo,
  changeInGameMenu, resetJoyPadTouchdata4iPad, saveJoypad2File
- Logica: edicion de posiciones del joypad custom (arrastre de botones),
  guardado con saveJoypad2File + reset del estado del pad, popups de
  confirmacion y salida por changeInGameMenu.

## 3. Quirks y notas

1. virtualPadTouch/virtualPad4iPadTouch: mismas 147 insns y mismos bl ->
   probable duplicado 1:1 con geometria distinta via layout struct; diff de
   bytes en el port para decidir factorizacion.
2. stuffPocketKey con un solo bl externo (play): su complejidad vive en
   escrituras de globals y saltos; port requiere traza ASM completa (no
   confiar en el pdc a secas).
3. updateTouchPressCounter y checkReturnKey son puras: candidatas inmediatas
   a golden espejo junto con las de ITEMS.
4. drawControlCustom depende de drawQuickSlot (FALTANTE en QUICKSLOTS, ya
   matrizada) -> orden de port: drawQuickSlot antes.

## 4. Estado y siguiente paso

- Matriz INPUT: 13/13 FALTANTE verificadas.
- Siguiente unidad Fase 0 (tanda 6): HUD/UI COMUN (24 faltantes) — cierra el
  anillo de interfaz de mi carril; luego REVISION del lote u34-u35.
