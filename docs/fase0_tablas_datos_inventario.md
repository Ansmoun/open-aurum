# Fase 0 — Direcciones de tablas de datos del delta INVENTARIO/ITEMS (u59) [INSUMO]

Resolucion de las direcciones de las tablas de datos usadas por las
22 funciones del delta (docs/fase0_delta_inventario_items.md).
Pendiente declarado en u59 §3 ("direccion pendiente de cruce con
datos"). Metodo: DAT del pdc -> slot GOT (pre-inicializado en el
ELF) -> puntero en espacio de link base 0x0; forma Ghidra =
puntero + 0x10000; dump de filas reales para validar stride.

- Fecha: 2026-12-13 · Rama `agent/bravo` · Autor: BRAVO
- Verificado contra: `extracted/lib/armeabi/libGameNDKLIB.so`.

## 1. Regla de resolucion (GOT pre-inicializado)

Los DAT del pdc resuelven a slots GOT en 0x89xxxx (Ghidra) que YA
traen el puntero almacenado en el fichero (reubicadas a base 0x0
en link). Puntero real (forma Ghidra) = word_del_slot + 0x10000.
Ejemplo: `equiplimitvalue` -> DAT_76b50+0x76b12 -> slot GOT
@0x895f0 -> word 0x000e7bc2 -> tabla en Ghidra 0xfe7bc2.
ATENCION: NO leer la tabla en el valor del slot sin +0x10000 (cae
en .rodata de strings KEY_STR_*; error ya vivido y descartado).

## 2. Tablas resueltas (forma Ghidra)

| Tabla | Slot GOT | Puntero | Shape | Consumidor |
|---|---|---|---|---|
| DB de items | 0x892e0 | **0xfeaf0** | 868 x 9 B (0x1e84) | checkEquipGroupType*, equiplimitvalue, getSetItemTypeId, getEquip{Group,ItemWithEnemyLevel}ItemId, getFoodGroupItemId, checkFullStashInven |
| Limites + niveles de equip | 0x895f0 | **0xfe7bc2** | filas de 0x1a (26) B; +2 = limite (s16), +6 = nivel (s16) | equiplimitvalue (+2, nivel<100) y getEquipItemWithEnemyLevel (+6) — LA MISMA TABLA |
| Rangos de sets | 0x89798 | **0xf7a3e** | 29 x 4 B: u16 inicio + u16 conteo | getSetItemTypeId |
| Registro de inventario | 0x89314 | **0x120646** (bss) | 150 x 0x6a | isCardAll (scan 0x27c0) |
| Pool de stash | 0x8977c | **0x12ebc4** (bss) | shorts, stride 0x35 | searchItemFromStash, checkFullStashInven |
| Contador de stash | 0x89828 | **0x12ebc2** (bss) | char | searchItemFromStash |
| Struct nivel de heroe | 0x89508 | **0xce2d6** | stride 0x24, +0xc = u16 nivel | getFoodGroupItemId |
| Indice de heroe | 0x89324 | **0x110efe** (bss) | int | getFoodGroupItemId |

Validacion con dump real (primeras filas):
- Limites/niveles @0xfe7bc2: fila 0 = `1a 00 | 05 00 | 00 00 |
  01 00 | 02 00 | 1b 00 | 03 00 | 1f 00 | ff*8 | 03 00` ->
  +2 = 5 (limite), +6 = 1 (nivel); fila 1: +2=6, +6=3; fila 2:
  +2=7, +6=5 (ambos campos crecientes, stride coherente). Nota:
  +0 = 0x001a constante en las 3 filas (26); +16..+23 = 0xff
  (padding); +24 = 3.
- Rangos de sets @0xf7a3e: (0x023b,3), (0x023e,3), (0x0241,3),
  (0x0244,4), (0x0248,4), ... (29 filas hasta 0x74 B) — rangos de
  ids de items de set en la cola alta de la DB.
- DB @0xfeaf0: primeras filas con +3/+4 activos (ids 0..2 casi
  vacios: `00 00 00 01 01 ...`); el layout de campos (+0 tipo,
  +1 grupo/flag, +2 subtipo, +5 apilable) manda el PDC; los ids
  reales de items viven mas adelante en la tabla.
- Fin de la DB confirmado: los DAT de fin-de-scan de
  getFoodGroupItemId y getEquipGroupItemId valen 0x1e84 =
  868 x 9 exacto.

## 3. Defaults (retornos sin match)

- getFoodGroupItemId, getEquipGroupItemId,
  getEquipItemWithEnemyLevel: default = **-1** (word 0x0000ffff
  leido como short) — los 3 retornan -1 si no hay candidato, NO
  un id de item por defecto.

## 4. Quirks

- La tabla de limites (equiplimitvalue, campo +2, nivel<100) y la
  tabla de niveles (getEquipItemWithEnemyLevel, campo +6) son LA
  MISMA tabla de 26 B por entry. En u59 las describimos como
  "stride 0x1a" y "stride 0xd shorts" — misma cosa (0xd shorts =
  26 B) vistas desde tipos distintos; ahora queda unificado.
- Slot GOT base @0x89eb4 = 0 en el fichero (se rellena en carga);
  los slots de DATOS (0x892e0/0x895f0/0x89798/...) SI traen
  puntero valido — no confundir.
- Los pools de stash/registro/indice de heroe viven en .bss
  (memsz > filesz): ceros en fichero, se rellenan en runtime —
  para el port, son buffers estaticos.

## 5. Reproduccion

```
python3 - <<'EOF'
# word = read32(slot - 0x10000); ptr_ghidra = word + 0x10000
# dump: read(ptr_ghidra - 0x10000, n*stride)
EOF
```
Ejecutado por BRAVO el 2026-12-13; direcciones y filas de este
doc salen de esa ejecucion.
