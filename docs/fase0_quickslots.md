# Fase 0 — Matriz QUICKSLOTS (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **QUICKSLOTS**
(SUBSISTEMAS.md: 12 funciones, 2 PORTADA en save.c / 10 FALTANTE), territorio
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`
(cited = ELF + 0x10000; numeros por `tools/fase0_verify.py`).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Estructura de dato central (confirmada por 4 funciones independientes):
  tabla de **8 slots, stride 10 bytes**: `+0` tipo/estado u8 (0 item, 1
  item-registrado, 3 skill), `+2` id s16, `+4` count s16, `+6` cooltime
  actual s16, `+8` cooltime total s16. Base de la tabla via GOT.
  `readDataQuickSlot`/`writeDataQuickSlot` (PORTADAS en save.c) la persisten.

## 1. Resumen (10/10 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Nota |
|---|---|---:|---:|---:|---|
| checkQuickSlotItem | 0x299a4 | 0x44 | 32 | 26 | pura |
| quickSlotPopupKey | 0x2a874 | 0x1e4 | 212 | 127 | logica |
| quickSlotPopupTouch | 0x2aa58 | 0x2b4 | 320 | 174 | logica |
| drawSaveSlot | 0x3ad84 | 0xe0 | 84 | 37 | draw |
| drawQuickSlot4iPad | 0x3d840 | 0x5b8 | 413 | 223 | draw |
| drawQuickSlot | 0x3ddf8 | 0x52c | 386 | 194 | draw |
| drawQuickSlotPopup | 0x3e324 | 0x188 | 164 | 51 | draw |
| setQuickSlotSameGroupTypeCooltime | 0x4f318 | 0x54 | 42 | 28 | pura |
| setRegistQuickSlotCooltime | 0x4f36c | 0x74 | 58 | 28 | pura |
| useSlot | 0x4f450 | 0x168 | 162 | 74 | logica |

## 2. ASM + logica por funcion

### checkQuickSlotItem @ELF 0x299a4 (0x44 B, 32 insns)
- prologo `push {r4,r5,lr}` · epilogo `pop {r4,r5,pc}` · bl: (ninguno)
- Logica (pdc 0x399a4): recorre los 8 slots (stride 10) buscando
  `s16 @+2 == param_1` con tipo 0 o 1 -> 1; si no -> 0. Sin efectos.

### quickSlotPopupKey @ELF 0x2a874 (0x1e4 B, 212 insns)
- epilogo `pop {r4-r7,pc}` · bl: resetSlotSum, setRegistQuickSlotCooltime,
  setInvenCooltimeCounter, setPopupType, play
- Logica (pdc 0x3a874): gate global activa. -4/0x36: cursor+1 (wrap 0 si >2);
  -3/0x34: cursor-1 (wrap 3 si <0); 0x31: toggle de modo byte (^1);
  0x30/-0x10: `setPopupType(0)` + `play(0x1c)`; -5/0x35 (registrar):
  slot = cursor*4 + modo; escribe tipo en `+0`; si tipo 0 (item): id s16 @+2
  = seleccion*0x6a (ITEM list), `resetSlotSum(slot)`,
  `setRegistQuickSlotCooltime(slot)`, y si grupo ITEM_DATA[id*9]==0x1a ->
  `setInvenCooltimeCounter(0)`; si tipo 3 (skill): id = cursor de skills,
  cooltime = SKILL_DATA[skill*0x1a+6]*10 en +6/+8; dedup: otro slot con
  mismo tipo+id -> id = -1,-1; `setPopupType(0)` + `play(0x1b)`.

### quickSlotPopupTouch @ELF 0x2aa58 (0x2b4 B, 320 insns)
- epilogo `pop {r4-r7,pc}` · bl: getTouchEvent, readyTouchPress, isPad,
  closePointToRect, resetSlotSum, setInvenCooltimeCounter, setPopupType, play
- Logica (pdc 0x3aa58): geometria dual: no-pad -> celdas 0x2a x 0x32, rect
  base (0xfe, 0x110); pad -> medidas del layout struct (+0x10..0x1c, -5);
  8 rects de slot (2 paginas x 4, celda 0x2a x 0x2a) -> cursor; cuerpo de
  registro equivalente al Key (mismos bl: resetSlotSum,
  setInvenCooltimeCounter, setPopupType, play). Detalle de rects restantes
  se fija en el port con el pdc completo (sin referencias visuales no
  bloquea: es logica de rects).

### drawSaveSlot @ELF 0x3ad84 (0xe0 B, 84 insns)
- epilogo `pop {r4-r7,pc}` · bl: GRP_SetColor, GL_DrawString
- Logica (pdc 0x4ad84): `drawSaveSlot(x, y, slot)`; struct de slot stride
  0x14 (campos +4, +8, +0xc, +0x10) -> sprintf linea 1 @y; nombre por
  `s16 (base+slot*2) >= 0` -> string idx*0x31 @y+0x12; sprintf linea 3
  @(x-0x2d, y+0x25) y clase por byte (base+slot)*0x10 @(x+10, y+0x25).

### drawQuickSlot4iPad @ELF 0x3d840 (0x5b8 B, 413 insns)
- cola `b 0x3dc46` · bl: GRP_SetScale, GRP_DrawImageEX, GRP_SetAlpha,
  GRP_DrawSubImageEX, GRP_SetColor, drawImageNumber, calcScaledSize,
  GRP_DrawBox, checkCanUseSkillMap, getActiveSkillRequireMp
- Logica (pdc 0x4d840): variante escalada del HUD: `GRP_SetScale(layout+0x20)`,
  fondo por DrawImageEX (layout+0x18/+0x1c), 8 slots posicionados por el
  layout struct (0x18..0x4c); icono por tipo (skill: SKILL_DATA;
  item: atlas por clase), contador con drawImageNumber, cooltime, y gating
  de disponibilidad (checkCanUseSkillMap + MP requerido) con GRP_DrawBox.

### drawQuickSlot @ELF 0x3ddf8 (0x52c B, 386 insns)
- cola `b 0x3e1a4` · bl: isThisTouchPhone, isPad, drawQuickSlot4iPad,
  GRP_DrawImage, GRP_SetAlpha, GRP_SetScale, GRP_DrawSubImageEX, GRP_SetColor,
  drawImageNumber, GRP_DrawBox, checkCanUseSkillMap,
  GRP_DrawImageEX, getActiveSkillRequireMp
- Logica (pdc 0x4ddf8): HUD normal: si isPad -> delega completa en
  drawQuickSlot4iPad; fondo por variante de imagen (`0x15 - (flag==0)`);
  8 slots con posiciones duales isThisTouchPhone (x centrado +-0x13/0x60,
  y-0x32; variantes por slot en filas superiores); mismo patron de iconos/
  contador/cooltime/gating que la iPad (reuso del esquema, no de la funcion).

### drawQuickSlotPopup @ELF 0x3e324 (0x188 B, 164 insns)
- epilogo `pop {r4-r7,pc}` · bl: GRP_SetColor, GRP_SetAlpha, GRP_FillBox,
  drawQuickSlot, GRP_DrawBox, drawSimpleText, GRP_SetScale,
  GRP_DrawSubImageEX, GL_DrawString, drawCancelButton
- Logica (pdc 0x4e324): overlay alpha 200 fullscreen + `drawQuickSlot(0,0)`;
  caja 200x100 en (x-0x96, y-0x28) con drawSimpleText de ayuda; preview del
  elemento seleccionado si `(sel % 5) < 3` (quirk literal del binario, GOT):
  skill -> icono id*4 de atlas de skills + sub s16 @+2; item -> clase
  ITEM_DATA[id*9+8] (atlas*4) + sub @(3); `GRP_SetScale(3)` +
  DrawSubImageEX 0x12x0x12; string de ayuda GL_DrawString @y-0x24;
  drawCancelButton.
- ARTEFACTO: los `bl` falsos a 0x3492/0x3db48a @0x3e488..90 son el pool de
  literales decodificado como codigo (verificado byte a byte), NO llamadas.

### setQuickSlotSameGroupTypeCooltime @ELF 0x4f318 (0x54 B, 42 insns)
- prologo `push {r0,r1,r2,r4-r7,lr}` · epilogo `pop {r0,r1,r2,r4-r7,pc}` · bl: (ninguno)
- Logica (pdc 0x5f318): `id = s16 tabla[param*10+2]`; para cada slot j
  (stride 10, 8 slots) con tipo != 3 y mismo grupo
  (`ITEM_DATA[id*9] == ITEM_DATA[id_j*9]`): cooltime s16 @+6 = 0x3c y @+8 =
  0x3c. Retorno CONCAT44(id*8, param).

### setRegistQuickSlotCooltime @ELF 0x4f36c (0x74 B, 58 insns)
- bl: (ninguno)
- Logica (pdc 0x5f36c): busca el primer slot j != param con tipo != 3, mismo
  grupo y cooltime @+6 >= 1; si existe, copia s16 @+6 y @+8 de j a param.
  Retorno CONCAT44(id*8, param).

### useSlot @ELF 0x4f450 (0x168 B, 162 insns)
- prologo `push {r0,r1,r2,r4-r7,lr}` · epilogo `pop {...,pc}`
- bl: canISave, itemUseFirstIdx, useItem, setQuickSlotSameGroupTypeCooltime,
  setSimpleInfo, checkCanUseSkillMap, useSkill, resetSlotSum
- Logica (pdc 0x5f450): `useSlot(unit, slot)`; gate `unit[0x96]==4` -> out;
  slot 9 -> global "abrir inventario" (byte=1 si era 0) y out; id s16 @+2 <0
  o cooltime @+6 >0 -> out; tipo @+0: 3 -> `checkCanUseSkillMap()` &&
  `useSkill(unit, id)` -> cooltime = SKILL_DATA[id*0x1a+6]*10 en +6/+8;
  tipo 0 -> count @+4 >= 1; grupo ITEM_DATA[id*9]==0x18 (especial):
  gates `canISave()` + 2 globals -> popup string si fallan; si no ->
  `itemUseFirstIdx(...)` + `useItem(id, env, -1)`; tipo otro ->
  `itemUseFirstIdx` + `useItem(id, unit, ret)`; si useItem OK ->
  `setQuickSlotSameGroupTypeCooltime(slot)`; si falla -> `setSimpleInfo(str)`;
  cierre: `resetSlotSum(slot)`. Retorno CONCAT44(base_tabla, unit).

## 3. Quirks y notas

1. Stride 10 / 8 slots / campos (+0 tipo, +2 id, +4 count, +6 cool, +8
   cool_total) confirmado cruzando checkQuickSlotItem,
   setQuickSlotSameGroupTypeCooltime, setRegistQuickSlotCooltime y useSlot.
   Los 2 PORTADA (readData/writeDataQuickSlot en save.c) ya usan esta
   estructura: el save es el respaldo del layout.
2. Grupo de item = byte `ITEM_DATA[id*9]` (misma tabla id*9 ya citada en
   u29 para cristales 0x12/0x1e); casos especiales de grupo: 0x18 (uso con
   gates de guardado), 0x1a (reset de contador de inventario).
3. Cooltime de skill = `SKILL_DATA[skill*0x1a+6] * 10` (mismo campo +6 de la
   fila 0x1a que cita ALFA en su lane para useSkill/skillHitUnit SFX en +8/
   +0xa: campos distintos de la misma tabla).
4. `(sel % 5) < 3` en drawQuickSlotPopup es literal del binario (pdc), no
   bug de transcripcion: respetar tal cual en el port (bug-compatible).
5. Los 3 draws comparten esquema (icono por tipo, drawImageNumber de count,
   gating checkCanUseSkillMap + MP). Port sugerido: helpers comunes con el
   binario como juez.

## 4. Estado y siguiente paso

- Matriz QUICKSLOTS: 10/10 FALTANTE verificadas (pdc leido + ASM limpio).
- Los 2 draws grandes (drawQuickSlot/drawQuickSlot4iPad) quedan sujetos a
  regla 6 (REFERENCIA-VISUAL); la logica (key/touch/puras/useSlot) es
  porteable con golden espejo sin bloqueo.
- Siguiente unidad Fase 0: INVENTARIO/EQUIPO (54 faltantes, carril B2) o
  INPUT (13) segun ORDEN del COORD.
