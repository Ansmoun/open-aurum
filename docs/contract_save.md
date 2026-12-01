# contract_save.md — subsistema Save/Load (M8, lane BRAVO)

Fuente de verdad: asm del ELF (verificado con capstone, ELF real = Ghidra
-0x10000) + `extracted/pdc/`. Espejo dorado: `tests/save_test.py` +
`tests/save_golden.c` (standalone, no pasa por port/Makefile: el cableado
en `main.c`/`rayapp.c` se pide al COORDINADOR con PREGUNTA ref: rayapp.c).

## §1 Unidad 1 — primitivas writeData* + canISave + encapData (PORTEADA)

Archivos: `port/src/save.{h,c}` (nuevos). Tests: S1-S10, 57 checks.

### Globals (GOT resuelto por pool literal, verificado @asm)

| Slot ELF | Rol | Evidencia |
|---|---|---|
| 0x7945c (Ghidra 0x8945c) | `int*` base del buffer de serializacion (`buf`) | pool @0x49420 (=0x30052+pc) en writeDataByte; idem @0x49450/@0x494ac/@0x4990c en short/int/boolean |
| 0x79460 (Ghidra 0x89460) | `int*` cursor de escritura (`pos`) | pool @0x49424 (=0x3004e+pc); idem 0x49454/0x494b0/0x49910 |
| 0x79324 (Ghidra 0x89324) | `int*` con el s16 actual (mapa) que canISave compara | pool @0x34640 (=0x44d04+0x34620) |
| 0x79824 (Ghidra 0x89824) | `int*` a tabla de 0x81 s16 (ids donde NO se puede guardar) | pool @0x34644 (=0x45200+0x34624) |

### Funciones (addr ELF; Ghidra = +0x10000)

- `writeDataByte @0x49404`: `buf[pos] = (u8)v; pos++` (strb @0x49414,
  pos++ @0x49416-1a).
- `writeDataShort @0x49428`: 2 bytes LE; byte alto con `asrs #8`
  @0x49440 (aritmetico; mismo byte bajo que el logico); pos += 2.
- `writeDataInt @0x49470`: 4 bytes LE (`asrs #8/#0x10`, `lsrs #0x18`
  @0x4948a-a0); pos += 4.
- `writeDataBoolean @0x498ec`: `buf[pos] = (v == 1)` (cmp #1 @0x498fc,
  movs #0 @0x49900); pos++. QUIRK: solo el valor 1 escribe 1; 2+ -> 0.
- `writeDataQuickSlot @0x49458`: byte `ldrsb [r0]` @0x4945e + short
  `ldrsh [r0,#2]` @0x49466 = 3 bytes.
- `writeDataBuff @0x677bc`: boolean(r[0]) + int(r+4) + int(r+8) = 9 bytes.
- `writeDataUnit @0x6a8f6`: 273 bytes por unidad (34 shorts + 18 bytes +
  8 ints + 21 writeDataBuff). Orden intercalado verificado contra el pdc
  y la suite S7 (dump 273 bytes con patron). Bloques buff: 11 @+0xdc,
  6 @+0x160, 4 @+0x1a8, stride 0xc.
- `writeDataItem @0x7370c`: 71 bytes por item (15 shorts + 9 bytes +
  0x20 bytes desde +0x2a). OJO: los "bytes" +4/+0xc/+0x12/+0x18/+0x1a/
  +0x1c salen del byte BAJO del short adyacente (cast (char) del pdc);
  +0x19/+0x1b/+0x1d son bytes crudos del record.
- `canISave @0x34614`: 0 si `*(s16*)*(GOT 0x79324)` coincide con
  `arr16[i]` (GOT 0x79824) para algun i en [0,0x81); 1 si no. Loop con
  `adds #2` hasta 0x102 @0x34632-36; `movs #1` @0x34638.
- `encapData @0x4cd5c`: p[0] = size & 0x800000ff con fixup de signo
  (bpl @0x4cd6c; orr 0xffffff00 @0x4cd72); p[1]/p[2] =
  (u8)(getRandom(0x7f) + 1) @0x4cd7a-8a; intToByte(size >> 8) inlined
  escribe 4 bytes BIG-endian @p[4..7] (intToByte @0x6bdf6, pos local
  inicializada a 4 @0x4cd8c-94); loop i=4..size-1 @0x4cda0-c0:
  acc ^= (s8)p[i] (lsls/asrs #0x18 @0x4cda6-a8 + eors r7 @0x4cdac),
  p[i] = (u8)(p[i%3] ^ p[i] ^ i) (eors r3,r5 @0x4cdaa con r5 = i;
  idivmod(i,3) blx 0x6ea94 @0x4cdb0); p[3] = (u8)acc @0x4cdc4.
  OJO: el XOR del loop usa p[i] leido ANTES de la sobreescritura, y
  p[i%3] siempre es un byte [0..3] nunca modificado en el loop (i%3 < 4
  para i >= 4). pdc dice `param_1[extraout_r1]` = p[i%3] (r1 del
  idivmod), NO i/3.
- `getRandom @0x6baf4`: NO re-porteado; ya existe como `rng_get`
  (port/src/rng.c, urand/lrand48). El hook `SaveCtx.get_random` se
  inyecta; el golden lo scripta (S9/S10: retornos 0x41/0x7f, 0/0x7e,
  1/2, 127/1).

### Sustituciones documentadas (regla 1 de ORDENES)

- Ninguna en la unidad 1. El buffer/cursor/canISave son campos del
  struct `SaveCtx` en vez de globals de modulo (convencion del port,
  igual que Shop; el cableado 1:1 a las globals del motor llega con
  saveData/loadData en unidades siguientes).

## §2 Unidad 2 — saveData @0x5cfb8 (PENDIENTE)

Requiere resolver ~40 DAT_ del GOT (tabla base 0x5cfc4) sobre las
globals del motor ya modeladas (unitpool/item/quest/zone) + malloc del
buffer + FILE_SaveNSData/JNI_SaveData (wrapper JNI: se hooka) +
saveGemData + shareSaveData. Numeros fijos del pdc: pos inicial 8;
shorts ofuscados (+0x7b/+0x141/+0xde/+0x6f/+0x14d/+0xd3/+0x138/+0x70);
0x11 booleans; items 0x70/0x20/0x30/8 con stride 0x6a; 0x62+6 bytes;
0x12 registros de 3 bytes; 0x22 booleans; 0xa7 shorts (0x14e/2); tabla
count-prefijada; 8 quickslots (10 bytes); 0xa0 shorts (0x140/2); 0x1e
booleans; 9 booleans; cola de slots 0x30..0x5f (0x30 items mas);
metadata del slot (param_1) en 0x106980-area.

## §3 Unidad 3 — loadData @0x5d9b0 (PENDIENTE)

365 lineas. readData* equivalentes (readDataByte/etc: localizar en
INDEX) + descap (inverso de encapData). BLOQUEA la rama CONTINUE del
menu (drawLoadGame @0x4ae64, loadGameKey @0x3b580, loadGameTouch
@0x3b39c, loadList @0x59acc).

## §4 Resto del lane

- `checkSaveFile @0x706d4` (35 lineas pdc) — candidata a unidad corta.
- `drawSaveSlot @0x4ad84` / `drawLoadGame @0x4ae64` — draw-heavy [V].
- `saveOption/loadOption @0x59914/0x5f0d4` — opciones; candidatos [G].
- `saveJoypad2File/loadJoypadFromFile` — [D] (dispositivo).
- `shareSaveData/shareLoadData`, `saveGemData*` — dependen de gem data
  (fakeSaveGemData @0x59cec sugiere stub del original).
