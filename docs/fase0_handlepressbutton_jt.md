# Fase 0 — Decodificacion manual: jumptable de handlePressButton (@0x447a8 INDEX)

Pieza critica 1 de la lane BRAVO (ver `docs/fase0_hud_ui_comun.md`).
Ghidra no recupero el switch ("Too many branches"); este documento lo
decodifica desde el binario (convencion: addr citada = ELF + 0x10000).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Metodo: capstone Thumb sobre `libGameNDKLIB.so` + INDEX.txt.

## 1. Mecanismo del switch

- `handlePressButton @ELF 0x3477c` (0x978 B). Gate inicial:
  `if (param > 0x12) bl 0x35002` (default).
- `bl 0x6e9a4` en `0x347a8` = helper `__gnu_thumb1_case_uhi` (INDEX
  0x7e9a4). lr del call = `0x347ac` = inicio de la TABLA (u16, 19
  entradas = 0x26 bytes, `0x347ac..0x347d1`; en `0x347d2` reaparece
  codigo real — verificado). Target = `0x347ac + tabla[i] * 2`.
- Default compartido: `0x35002` (FUN_00045002 INDEX), tambien destino
  de los casos fuera de rango.

## 2. Tabla decodificada (19 tipos de boton)

| Case | Entrada | Target ELF | Tamano | Llamadas (fingerprint ASM) | Semantica |
|---:|---:|---|---:|---|---|
| 0 | 0x0013 | 0x347d2 | 240 B | checkWearItem, getEquipItemPosFromInvenItem, getWeaponItemType, getItemWeaponStyle, getSortIndex, wearItem | EQUIPAR item del inventario |
| 1 | 0x008b | 0x348c2 | 74 B | setPopupInfo | popup de info |
| 2 | 0x00b0 | 0x3490c | 124 B | stripItemInven, getWeaponItemType, stripItem, wearItemWithData | DESEQUIPAR (strip + re-vestir) |
| 3 | 0x00ee | 0x34988 | 586 B | getItemUseDataType, getItemList, checkFullInven, checkUseStatInit, useItem, checkOpenPackageItem, setPopupInfo, checkInvenItemUse, setInvenSameGroupTypeCooltime + SUB-SWITCH | USAR ITEM (flujo completo, ver §3) |
| 4 | 0x0213 | 0x34bd2 | 94 B | getItemInvenType, setPopupType, setPopupInfo | popup de accion por tipo |
| 5 | 0x0242 | 0x34c30 | 98 B | (sin bl) | estado/seleccion pura |
| 6 | 0x0273 | 0x34c92 | 30 B | setPopupInfo | popup de info |
| 7 | 0x0282 | 0x34cb0 | 20 B | getItemList, setPopupType | cerrar/abrir lista |
| 8 | 0x028c | 0x34cc4 | 364 B | resetMyStat + pool de literales | RESET de stats (confirmacion) |
| 9 | 0x042b | 0x35002 | — | (default) | sin efecto |
| 10 | 0x042b | 0x35002 | — | (default) | sin efecto |
| 11 | 0x042b | 0x35002 | — | (default) | sin efecto |
| 12 | 0x042b | 0x35002 | — | (default) | sin efecto |
| 13 | 0x0382 | 0x34eb0 | 72 B | (sin bl) | estado/seleccion pura |
| 14 | 0x03a6 | 0x34ef8 | 82 B | setPopupType | cerrar popup |
| 15 | 0x03cf | 0x34f4a | 130 B | moveItemInvenToStash, removeCopyItem, setPopupInfo | GUARDAR EN ALMACEN (stash) |
| 16 | 0x0410 | 0x34fcc | 54 B | moveItemStashToInven, removeStashItem, setPopupInfo, resetSlotSumItemId | SACAR DEL ALMACEN |
| 17 | 0x042b | 0x35002 | — | (default) | sin efecto |
| 18 | 0x0342 | 0x34e30 | 128 B | removeCopyItem, changeInGameMenu | CERRAR menu (vuelve a pantalla previa) |

NOTA: en los bloques 3 y 8 el linear-sweep marca "bl" falsas
(0xffc7xxxx..) — son literal pools dentro del rango, no llamadas.

## 3. Sub-switch del caso 3 (usar item)

- Llamada `__gnu_thumb1_case_uqi` @`0x349ea`, tabla u8 de 16 entradas
  @`0x349ee` (`07 09 0b 0d 14 a3 75 7b 26 a3 a3 86 8f 37 05 20`),
  target = `0x349ee + tabla[i] * 2`. Selector = retorno de
  `getItemUseDataType`.
- Sub-casos (tipo de uso de item 0..15) y targets:
  - 0->0x349fc, 1->0x34a00, 2->0x34a04, 3->0x34a08, 4->0x34a16,
    5->0x34b34 (comun), 6->0x34ad8, 7->0x34ae4, 8->0x34a3a,
    9->0x34b34 (comun), 10->0x34b34 (comun), 11->0x34afa,
    12->0x34b0c, 13->0x34a5c, 14->0x349f8, 15->0x34a2e.
- 5/9/10 comparten bloque comun @0x34b34 (tipos sin manejo especial).
- El tipo 14 entra por 0x349f8 (pre-comun) — path minimo.

## 4. Estado del artifact

- Jumptable principal: DECODIFICADA (19/19 casos con target y
  fingerprint). Pendiente para el port: analisis insns-a-insns de cada
  bloque (caso 3 y caso 0 son los mas caros), no de la tabla.
- Quedan en mi lane: gameMenuPaint @0x520d6 (misma tecnica, tabla uhi
  ~0x26 casos; previsto siguiente unidad) y las pequinas ya resueltas
  por helper (drawEmoticon case_uqi, setGameSpeed case_uqi — casos
  cubiertos por pdc).
