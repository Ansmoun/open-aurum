# Fase 0 — Matriz FORJA (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**FORJA** (18 funciones, 7 PORTADAS / 11 FALTANTE), carril B2 (BRAVO).
Mismo metodo y convencion que `docs/fase0_items_db_interfaz.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <11 nombres>` (11/11 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (11/11 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| drawForgeInchant | 0x41504 | 0x528 | 280 | draw |
| drawForgeMelting | 0x411b8 | 0x34c | 365 | draw |
| drawForgeSoketting | 0x41a2c | 0x304 | 332 | draw |
| forgeEnchantKey | 0x37d68 | 0x1d8 | 193 | input |
| forgeEnchantTouch | 0x37f40 | 0x1f8 | 201 | input |
| forgeMeltingKey | 0x39130 | 0xcc | 89 | input |
| forgeMeltingTouch | 0x391fc | 0xf0 | 99 | input |
| forgeSokettingKey | 0x38138 | 0xc4 | 86 | input |
| forgeSokettingTouch | 0x381fc | 0xf0 | 99 | input |
| getMeltingResultRate | 0x65bf8 | 0x10c | 132 | logica/DB |
| handleForge | 0x41d30 | 0x250 | 239 | dispatcher/jt |

## 2. ASM + logica por funcion

### Dispatcher central (jumptable decodificada)

#### handleForge @ELF 0x41d30 (239 insns, case_uhi RECUPERADA 2026-12-13)
- Ghidra no la recupero ("indirect jump as call"). Decodificacion manual:
  `r0 = *(char*)global_pestaña`; `cmp r0, #5; bls` → `bl 0x6e9a4`
  (__gnu_thumb1_case_uhi); **tabla u16 en lr = 0x41d4a**, 6 entradas
  `{0x06, 0x1d, 0x34, 0x63, 0xfb, 0xb5}`; default (r0 > 5) → 0x41f2c.
- Mapa de casos (target = 0x41d4a + entry*2):
  - case 0 @0x41d56 → SOKETTING: drawForgeSoketting(0x41a2c) +
    forgeSokettingTouch(0x381fc) + forgeSokettingKey(0x38138).
  - case 1 @0x41d84 → INCHANT: drawForgeInchant(0x41504) +
    forgeEnchantTouch(0x37f40) + forgeEnchantKey(0x37d68); el bl a
    drawForgeCrystalCraft (0x382ec, PORTADA) cae al final del bloque
    (0x41db2) — la pantalla de cristal se comparte con el caso 2.
  - case 2 @0x41db8 → CRYSTAL CRAFT (popup): forgeCrystalCraftTouch/Key
    (PORTADAS) + drawCraftCrystalPopup(0x3f684) + craftItemPopupTouch
    (0x38344)/Key(0x3b274) + getCheckCraftCrystal(0x383a0) + setPopupType.
  - case 3 @0x41e10 → EQUIP CRAFT: drawForgeEquipCraft(0x389c8, PORTADA) +
    forgeEquipCraftTouch/Key (PORTADAS) + drawCancelButton(0x70bdc) +
    drawCraftItemPopup(0x3f864) + craftItemPopupTouch/Key +
    getCheckCraftCrystal + checkFullInven + setPopupInfo + setPopupType.
  - case 4 @0x41f40 → epilogo inmediato (`pop {r0,r1,r2,r4,r5,pc}`): NO-OP
    (retorna params sin tocar nada).
  - case 5 @0x41ea4 → MELTING: drawForgeMelting(0x411b8) +
    forgeMeltingTouch/Key + drawItemSelectPopup(0x3221c, u49) +
    itemSelectPopupTouch/Key (u49) + getItemSelectIndex + setPopupType +
    freeTmpItemInven(0x738dc) + play.
  - default @0x41f2c (valor > 5): `r1 = *(global) - 0x29`, bl
    drawProcessItem(0x39e24, u49) + drawBasePopup(0x3b2d8) → epilogo
    (pantalla de resultado del proceso de forja).
- Los 3 casos con popup (2/3/5) siguen el patron: draw de pestaña + su
  touch/key + popup compartido de crafteo.

### Pantallas de forja (draw)

#### drawForgeSoketting @ELF 0x41a2c (332 insns)
- bl: drawDarkBackground, drawGameUIBox, drawGameUIWidthBox, GRP_SetColor,
  GL_SetFontType, drawThickString, GRP_FillBox, GL_DrawString,
  GRP_DrawImage, GRP_DrawSubImage, getItemStrColor, getLocalizedString,
  drawCancelButton. Pantalla de engaste de gemas: base oscura + cajas +
  slots de gema + textos. Todo del repertorio ya portado.

#### drawForgeInchant @ELF 0x41504 (280 insns)
- Mismo repertorio que soketting (sin drawCancelButton en la cabecera
  visible). Pantalla de encantamiento: item + material + flechas.

#### drawForgeMelting @ELF 0x411b8 (365 insns)
- Igual + getMeltingResultRate (porcentaje en pantalla) + getMeltingResutItemId
  (PORTADA) + drawCancelButton. Pantalla de fusion con tasa de resultado.

### Input de forja

#### forgeSokettingKey/Touch @ELF 0x38138/0x381fc (86/99 insns)
- Key: `setPopupType`, `getItemList` (u49), `changeInGameMenu`, `play`.
- Touch: getTouchEvent + readyTouchPress + closePointToRect sobre los slots
  + mismo flujo (`setGamePlayStatus` en touch). Seleccion de item a engastar
  via lista temporal.

#### forgeMeltingKey/Touch @ELF 0x39130/0x391fc (89/99 insns)
- Igual + `setGamePlayStatus` en key. Fusion de items: seleccion por
  lista temporal, sin setPopupInfo (el popup lo lleva el dispatcher).

#### forgeEnchantKey/Touch @ELF 0x37d68/0x37f40 (193/201 insns)
- Igual + `canISave` (gate de guardado) + `setPopupInfo` + `setItem` +
  `searchEmptyIdx` (PORTADAS): el encantamiento MUTA el item (nuevo nivel de
  encant) y reordena en inventario; confirmacion con popup.

### Logica de fusion

#### getMeltingResultRate @ELF 0x65bf8 (132 insns, case_uqi decodificable)
- Item actual = registro del equipo (stride 0x6a, u49) → id; DB de items
  stride 9 (u49): `lvl = DB[id*9+0]`, `f1 = DB[id*9+1]`, `f2 = DB[id*9+2]`.
- switch(param_1) 6 casos (base rate): 0 → base 3 (tabla s8 si lvl <= 0xd);
  1 → base 0x19 con mascara de bits por lvl (DAT) que degrada a 10/3;
  2 → 0xf; 3 → base 3 (tabla si lvl <= 0x10); 4 → 0xf/5 con mascara;
  5 → base 3 (tabla si lvl <= 0x10); default → base 0.
- Total = base + f2*2 + f1*10; **clamp a 100**. Tasa de fusion dependiente
  del nivel y tipo del item. Candidata a golden test (pura).

## 3. Quirks y decisiones de port

1. **handleForge = jumptable case_uhi recuperada** (tabla u16 @0x41d4a, 6
   entradas + default). Es la 3a jt decodificada por BRAVO (u42/u43, u38
   gameMenuPaint). El port la reemplaza por switch() C.
2. **case 4 = no-op real del binario** (estado 4 de la forja no hace nada,
   solo retorna). No inventar comportamiento.
3. **default (> 5) = pantalla de resultado** (drawProcessItem +
   drawBasePopup): el estado del popup de forja avanza por el mismo global
   de pestaña; el valor > 5 ES el estado "mostrando resultado".
4. **Comparticion INCHANT/CRYSTAL**: el bl a drawForgeCrystalCraft cae en
   el bloque del caso 1 — al port, respetar que la pantalla de cristal se
   dibuja en el flujo compartido de ambos estados.
5. **getMeltingResultRate es pura** (solo DB + tabla s8 + clamp): golden
   directo contra valores del binario.
6. ** forgeEnchant* es el unico flujo que muta inventario** (setItem +
   searchEmptyIdx + canISave + sortInventory implicito); soketting/melting
   solo seleccionan.
7. Cobertura Fase 0 BRAVO tras esta unidad: **356 funciones** (345 + 11).

## 4. Verificacion

```
$ python3 tools/fase0_verify.py drawForgeInchant drawForgeMelting \
    drawForgeSoketting forgeEnchantKey forgeEnchantTouch forgeMeltingKey \
    forgeMeltingTouch forgeSokettingKey forgeSokettingTouch \
    getMeltingResultRate handleForge      # 11/11 OK
$ python3 - <<EOF   # decodificacion manual de la jt de handleForge
# bl 0x6e9a4 (case_uhi), lr=0x41d4a, tabla u16 {6,0x1d,0x34,0x63,0xfb,0xb5}
# casos -> 0x41d56, 0x41d84, 0x41db8, 0x41e10, 0x41f40, 0x41ea4; default 0x41f2c
EOF
```
