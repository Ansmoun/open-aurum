# CONTRACT — UNIDADES / PROGRESIÓN

Trazado 1:1 desde `extracted/lib/armeabi/libGameNDKLIB.so` (Ghidra = ELF + 0x10000).
Convención de anchors: `add rX, pc` → base = addr + 4 (sin alinear); `ldr rX, [pc, #imm]` → literal en ((addr+4) & ~3) + imm; literal negativo = base − (0x100000000 − lit).
Cada slot GOT citado se verificó leyendo su contenido en el binario (v2o: 2º LOAD 0x790c4..0x1062d4 → file off 0x780c4 + (vaddr − 0x790c4)).

## §1 Experiencia registrada, auto-loot y ciclo de vida básico

### setRegistExperience — 0x1d32c (Thumb)
- `r0 = value` → `strb r0, [m_bRegistExperience]`.
- Anchor: `add r3, pc` @0x1d332 → base 0x1d334; literal 0x5bf0a @0x1d338 → slot **0x7923e → 0x1066ae** (verificado).
- Callers: `initFunction` @0x22780, `loadOption` @0x4f18c.
- Semántica: flag global "experiencia registrada" persistida en options (loadOption/saveOption).

### getRegistExperience — 0x1d33c (Thumb)
- `ldrsh/ldrb r0, [m_bRegistExperience]` → return del byte 0x1066ae.
- Caller: `saveOption` @0x499a6.

### checkExperienceNotRegist — 0x1d34c (Thumb)
- **SIEMPRE return 0** (stub; cuerpo = `movs r0,#0; bx lr`).
- Callers: `fcn.000267b4` +0x732, `gameMenuPaint` @0x4213a y @0x42302.
- Interpretación: la rama "experiencia no registrada" de UI está desactivada; el flag m_bRegistExperience se persiste pero ninguna ruta de gameplay lo consulta vía esta función.

### initDropItem — 0x4eddc (Thumb)
- Memset de **stDropItem (0x1101e4)** — anchor: `ldr r3,[pc,#0x20]` @0x4edde → lit 0x2accc @0x4ee00; `add r3,pc` @0x4ede4 → base 0x4ede8 → slot **0x79ab4 → 0x1101e4** (verificado).
- Tamaño: **0x4ec bytes** (literal @0x4ee04) = **15 records × 0x54** exacto.
- Dentro del bucle de inicialización: rec[+0x00] = −1 (halfword), rec[+0x1c] = −1 (word) — sentinella "slot vacío".
- Termina con `bl setAutoLootState(0)`.
- Caller: `initFunction` @0x22746.

### setAutoLootState — 0x4edcc (Thumb)
- `r0 = value` → `strb r0, [m_bAutoLoot]`.
- Anchor (verificado con capstone): `ldr r3,[pc,#8]` @0x4edcc → lit 0x2ad22 @0x4edd8; `add r3,pc` @0x4edce → base 0x4edd2 → slot **0x79af4 → 0x1101e1** (verificado).
- Callers: `initDropItem` @0x4eddc, `checkAutoLootItem` @0x4f08e, `removeCopyItem` @0x62dae, `putItemToInven` @0x651f2, `+0x1` @0x119705.

### resetLCDInfo — 0x691c4 (Thumb)
- **SIEMPRE return 1** (`movs r0,#1; bx lr` — stub).

## PENDIENTES

- setItemLevel 0x63bb0: trazado parcial (inventario §, ver contract_inventario §PENDIENTES); bucles de gemas/bonos 0x63e8e..0x64224 sin cerrar (case tables @0x63eac, @0x63fd2, @0x640e0; literal 0xfffffec8 @0x64228). Llamado desde setItem 0x6425a, getDropItem 0x4e92e, drawMakingItemPopup 0x2bc4e. Cerrarlo en §2 de este contract o derivarlo a contract_items según la estructura de ITEM_OPTION_DATA que domina.
