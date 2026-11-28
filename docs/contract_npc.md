# Contrato: NPCs y spawn de capa3 (M1)

Direcciones: Ghidra; ELF = Ghidra − 0x10000; file_off de .got/.data = vaddr − 0x1000.

## 1. setNpcUnitType @0x69724 (ELF 0x59724)

```
u[0x96] = 0;  u[0x97] = 0;
u[2..3] = (short)type_id;                       /* charIdx en CHAR_DATA */
u[0x12] = (char)*(u16*)(CHAR_DATA + type_id*0x1a);   /* kind, truncado */
u[0xa6] = 2;                                    /* tipo NPC */
u[0xc9] = 0;  u[0x82] = 0;
setUnitImageNumber(u);                          /* hook no-op (visual M3) */
```

Diferencias con `setEnemyUnitType @0x596f4` (esa pone `u[0xd4] = 0xff`) y con
`setOurUnitType @0x6975c` (sin `u[0x12]`; pone `u[0x90] = 1`).

**NO llama `setMyStat`** → `u[0x83]` queda a 0: los NPCs son estáticos
(velocidad 0), fiel al original. `addNewUnit @0x56df8` llama
setNpcUnitType/setOurUnitType/setEnemyUnitType directamente (sin hook;
verificado en asm ELF 0x46e38/0x46e4a/0x46e9c).

## 2. Tabla de triples de spawn

- Ubicación: **.data @ELF 0xc2f5c (Ghidra 0xd2f5c)**, `0x101` records ×
  3 shorts: `[id_capa3, charIdx, type]`.
- El puntero llega a `loadMap` por el slot GOT **ELF 0x7951c**
  (R_ARM_RELATIVE → la propia .data; los slots de spawnX/spawnY ELF
  0x79514/0x79518 apuntan a .bss, arrays runtime).
- Hallazgo clave del direccionamiento: `loadMap` computa la base como
  `DAT_00035e70 (0x54338) + 0x35b7c = 0x89eb4 (Ghidra)` y los accesos son
  `base + 0xfffff660/64/68` (= 0x89514/0x89518/0x8951c Ghidra). **Los valores
  almacenados en los slots son vaddrs ELF** (no hace falta restar 0x10000 al
  leerlos; leer ELF 0xb2f5c da basura).
- Contenido: 80 records con id real (todos únicos), tipos {2: 127, 1: 130}
  (los type 0 nunca aparecen); 177 records con id −1 (muertos: loadMap solo
  busca celdas capa3 ≥ 0x91 y descarta 0xffff/−1 antes de buscar).
- Cobertura verificada contra los 278 `mapData_*.dat`: los únicos valores
  capa3 ≥ 0x91 sin registro son 0xb4 (objlist), 0xb5 (portal), 0xb6 (sin
  efecto en loadMap; la celda se deja tal cual) y 0xb7 (spawn point).
- Port: `port/src/npc.c` (`k_spawn_table`, generada con `tools/elfread.py`).

## 3. Loop de spawn de capa3 (loadMap @0x35b6c, ELF 0x25b6c)

Tras leer capa3 al board (+0x32da, u16 column-major, stride 0x66 = 51
celdas), loadMap recorre `x < w`, `y < h` (w/h bytes con signo @+0x5155/56):

| celda (short) | efecto |
|---|---|
| −1 (0xffff) | vacía, skip |
| 0xb7 | `spawnX[cap] = x; spawnY[cap] = y` (cap 20, contador byte; celda NO se toca) |
| 0xb4 / 0xb5 | objlist (+0x523a, 10 B/entrada) y celda → −1 (port: `map.c` objlist) |
| < 0x91 | tileUsed/footprint flags=2 (pendiente, contract_map §6) |
| ≥ 0x91 (resto) | con `param_3 != 0`: primera coincidencia en la tabla; si `charIdx >= 0`: `addNewUnit(charIdx, (char)type)` + `setUnitObjPosition(u, x, y)` y **celda → 0xFFFF**; si `charIdx < 0`: solo break (celda intacta) |

Port: `npc_load_layer3(capa3, w, h, stride, pool, spawn_units, out)` en
`port/src/npc.c` (stride 0x33 sobre la copia del board, h sobre GameMap
denso). El orden importa: el spawn corre **antes** de `eventGateCheck`
(ese escribe 200 en celdas de trigger que la tabla podría consumir como
id 0xc8).

## 4. setAllUnitPosition @0x574a0 (registro en occ)

Los spawns de loadMap NO registran nada en el grid de ocupantes; lo hace
`setAllUnitPosition` al arrancar el mapa:
- loop 1: lista tipo 2 (`unitIndex + 0x50`, count `unit_counts[2]`) →
  `setUnitMapObjPosition(board, cPtO(u[0x92]), cPtO(u[0x94]), u[0], 1)`;
- loop 2: lista tipo 1 (`unitIndex + 0x28`, count `unit_counts[1]`);
- luego `checkGatePos` + `dropUnit(líder)` + `putEvent(2,0)`.

Port: `npc_register_occ(pool)` (solo loop tipo 2; héroes/enemigos del port
ya se registran vía dropUnit). `u[0]` = índice de pool, lo fija el port al
spawn (misma convención que spawn_hero; el escritor original de u[0] no se
localizó en el pdc, pero setAllUnitPosition/drawMap lo leen como idx).

## 5. Estado del port y deuda

- `setNpcUnitType`/`setOurUnitType` reales en `unitpool.c` (los hooks no-op
  salieron del struct `UnitPoolEnv`).
- Fix colateral: `unit_counts`/`unit_index` del rayapp/CLI eran
  `[2]`/`[0x140]` → overflow con type 2 (ASan); ahora `[4]`/`[0x1e0]`
  (3 tipos × 0x28 slots × 4 B).
- Pendiente: `setUnitImageNumber` (visual NPC/monstruo → placeholder rombo),
  footprint flags=2 de capa3 (contract_map §6), los usuarios anónimos de la
  tabla (función ELF 0x26308–0x275b8, usa spawnX/spawnY para lógica de
  cash-dungeon; no afecta al spawn M1).
