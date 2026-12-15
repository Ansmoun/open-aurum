# Fase 0 — Matriz HUD/UI COMUN (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **HUD/UI COMUN**
(SUBSISTEMAS.md detalle: 58 funciones, 34 PORTADAS / 24 FALTANTE), carril B2
(BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`

## 1. Resumen (24/24 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| callSystemPopup | 0x1cf8c | 0x23c | 258 | JNI (hook) |
| setPressNumberButton | 0x27d00 | 0x10 | 8 | setter |
| drawOkPopupBox | 0x28580 | 0x5c | 42 | draw |
| getActionPopupType | 0x299e8 | 0x138 | 145 | logica |
| drawBaseResultPopup | 0x29b20 | 0x10 | 7 | trampoline |
| getButtonInfoIndex | 0x29b6c | 0x10 | 7 | getter |
| setSelectedButtonType | 0x29b7c | 0x10 | 7 | setter |
| getSelectedButtonType | 0x29b8c | 0x10 | 6 | getter |
| drawButtonInfoWindow | 0x29b9c | 0x154 | 151 | draw |
| drawButtonInfoWindow2 | 0x29cf0 | 0x114 | 124 | draw |
| buttonInfoWindowTouch | 0x2d978 | 0x1b8 | 201 | logica |
| drawCharInfoBox | 0x2fa9c | 0x16c | 160 | draw |
| changeWeaponPopupSelect | 0x2c92c | 0x204 | 231 | logica |
| handlePressButton | 0x3477c | 0x978 | 362 | dispatcher |
| drawInGameBagButton | 0x3ba68 | 0x1b0 | 191 | draw |
| updateDrawWar | 0x4eec4 | 0x1ac | 185 | draw/logica |
| drawVirtualPad-family -> (INPUT) | — | — | — | — |
| drawLeftArrow | 0x60aa8 | 0x44 | 33 | draw |
| drawRightArrow | 0x60aec | 0x48 | 35 | draw |
| drawUpArrow | 0x60b34 | 0x28 | 19 | draw |
| drawDownArrow | 0x60b5c | 0x2c | 21 | draw |
| drawUDCursor | 0x60c10 | 0x30 | 23 | draw |
| initUIBaseBox | 0x60e90 | 0x18 | 11 | ciclo de vida |
| drawGameUIBoardBox | 0x61814 | 0x98 | 72 | draw |
| drawGameUISubjectBox | 0x61aec | 0x154 | 147 | draw |

## 2. ASM + logica por funcion (agrupado)

### Getters/setters/trampolines (1 word a global, golden trivial)

- **getButtonInfoIndex** @0x29b6c: `return **g;` (doble puntero).
- **getSelectedButtonType** @0x29b8c: `return **g;`.
- **setSelectedButtonType** @0x29b7c: `**g = v;`.
- **setPressNumberButton** @0x27d00: `**g = v;` (global distinta).
- **initUIBaseBox** @0x60e90: `memset(global, 0, 0x2c)`.
- **drawBaseResultPopup** @0x29b20 (0x10 B): tail-call `drawGameUIBox()`
  con argumentos en registros + retorno constante 0x500000000. Gemelo del
  drawInvenPopup de INVENTARIO (misma fabrica de wrappers: los args pasan
  intactos; verificar firma real en ASM al portear).

### Flechas y cursor (helpers de 0x28-0x48 bytes)

- **drawUpArrow** @0x60b34: `GRP_DrawSubImage(x,y,0xd,0xb, atlas+0x5c, 0,0,
  modo, 1)`.
- **drawDownArrow** @0x60b5c: igual con sub-y=0xd.
- **drawLeftArrow** @0x60aa8 / **drawRightArrow** @0x60aec: dos variantes
  por param_4 (0: atlas+0x58, 0x10xe/0x10; 1: atlas+0x14, 0xf/0xd o 0xe).
- **drawUDCursor** @0x60c10: `GRP_DrawImage(atlas+0x18, x+p3-0x14,
  y + p4/2 + p6*(p4+p5))`, retorno CONCAT44(y, x). Pura.

### Draw de UI base

- **drawGameUIBoardBox** @0x61814 (0x98 B, 72 insns): GRP_SetAlign +
  struct global de alineacion (+8 = 0, +9*4 = 0xff) y caso param_6==0xd con
  medidas 0x1e... (builder del tablero de UI).
- **drawGameUISubjectBox** @0x61aec (0x154 B, 147 insns): caja de asunto
  (titulo de seccion), misma familia.
- **drawOkPopupBox** @0x28580 (0x5c B, 42 insns): `drawGameUIBox(x,y,0xf0,
  0xb4,0,1)` + widthbox 0x50 @y+0x93 + `GRP_SetScale(0)` +
  drawImageAlphabet("OK") centrado en el widthbox.
- **drawCharInfoBox** @0x2fa9c (0x16c B, 160 insns): caja de info de
  personaje hecha SOLO con GRP_FillBox de 1 px (8 colores de borde/pixel
  via pool) — dibujo por pixeles, sin imagenes. Port directo.
- **drawButtonInfoWindow / 2** @0x29b9c (0x151 insns) / @0x29cf0 (124):
  ventanas de info de boton (2 variantes, ya referenciadas por las colas
  buttonInfoWindowTouch2 de u25-u27).
- **drawInGameBagButton** @0x3ba68 (0x1b0 B, 191 insns): boton de bolsa
  in-game (abre el menu de inventario).
- **updateDrawWar** @0x4eec4 (0x1ac B, 185 insns): update del HUD de guerra
  (estructuras dinamicas, corte < 0x1e).

### Logica de popups/botones

- **getActionPopupType** @0x299e8 (0x138 B, 145 insns): resuelve el tipo de
  popup activo combinando globals (accion pendiente).
- **buttonInfoWindowTouch** @0x2d978 (0x1b8 B, 201 insns): touch de la
  ventana de info de boton (cola ya citada en u25-u27).
- **changeWeaponPopupSelect** @0x2c92c (0x204 B, 231 insns): popup de
  seleccion de arma (cambio de equipo).
- **handlePressButton** @0x3477c (0x978 B, 362 insns): **dispatcher central
  de botones**. pdc: `if (param_1 > 0x12) FUN_00045002();` y jumptable
  indirecta **NO recuperada por Ghidra** @0x447a8 (`Could not recover
  jumptable. Too many branches`), tabla @~0x447ac (u16 x 0x13 entradas).
  Decodificar la tabla a mano ANTES del port (como inGameMenuSelectKey y
  wearItemWithData). FUN_00045002 = ELF 0x45002 (fallback fuera de rango).

### JNI / sistema

- **callSystemPopup** @0x1cf8c (0x23c B, 258 insns): llamadas a vtable C++
  del JNIEnv (offsets 0x10/0x1c4/0x29c/0x1d4/0x5c) para mostrar un popup
  del sistema Android. **no aplica / hook**: en el port es sustitucion
  documentada (ya se usa como hook en showGemDataChangeWarning).

## 3. Quirks y notas

1. **handlePressButton** es el dispatcher de TODOS los botones del juego
   (0x13 tipos): su jumptable @0x447a8 es la pieza mas critica pendiente de
   decodificar de mi carril (impacta menus, HUD y popups).
2. Familia de wrappers de 1 caja (drawBaseResultPopup, drawInvenPopup):
   retornan 0x500000000 (r0=0, r1=5); argumenos en registros tal cual —
   verificar firmas reales en ASM (los pdc dicen `void()`).
3. drawCharInfoBox sin imagenes (FillBox 1px con 8 colores): barato de
   portear y de verificar con golden de raster.
4. Los setters/getters de boton (4 funciones de 6-8 insns) son globales
   compartidas con los dispatchers ya portados (u25-u29 usaban sus gemelas
   `ButtonUIInfo`): mapear globals exactas al portear.

## 4. Estado y siguiente paso

- Matriz HUD/UI COMUN: 24/24 FALTANTE verificadas.
- Fase 0 BRAVO acumulado: 113 funciones verificadas + herramienta.
- Siguiente: REVISION del lote u34-u35 y limpieza de jumptables pendientes
  (handlePressButton @0x447a8 es la maxima prioridad del carril).
