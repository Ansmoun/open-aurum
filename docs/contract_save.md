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

## §1b Unidad 1b — primitivas readData* + decapData + checkSaveFile (PORTEADA)

Mismos archivos que §1. Tests: S11-S16 (espejo total: 119 checks).

### Globals (compartidas con §1)

| Slot ELF | Rol | Evidencia |
|---|---|---|
| 0x7945c | `int*` buf (lectura) | pools @0x499d0-0x499f4 en readDataByte/Short/Int/Boolean (ELF 0x49a2c-0x49c38) |
| 0x79460 | `int*` pos (lectura) | idem; pos++ con `adds #1` inmediato tras cada lectura |

### Funciones (addr ELF; Ghidra = +0x10000)

- `readDataByte @0x49a2c`: `v = (s8)buf[pos]` (ldrsb @0x49a34); pos++.
- `readDataShort @0x49a50`: low = (u8)buf[pos] (ldrb @0x49a5c);
  high = (s8)buf[pos+1] (ldrsb @0x49a64); result = high*0x100 + low
  (lsls #8 @0x49a6a con high YA sign-extendido; el byte bajo siempre
  aporta 0..255); pos += 2. QUIRK: el high es ARITMETICO, igual que
  writeDataShort.
- `readDataInt @0x49a94`: 4 bytes LE; byte 3 con `ldrsb` + `lsls #0x18`
  @0x49ab0-b6 (sign-extend antes del shift); bytes 0..2 con ldrb y
  lsls #8/#0x10; pos += 4.
- `readDataQuickSlot @0x49a7c` (Ghidra 0x59a7c): readDataByte ->
  [r4] @0x59a80-84, readDataShort -> [r4,#2] @0x59a86-8c, cola
  `*(u16*)(qs+6) = 0` (movs #0; strh [r4,#6] @0x59a8a-e).
- `readDataBoolean @0x49c38` (Ghidra 0x59c38): pos++ @0x59c40-42
  (adds #1; str), ldrsb [buf,pos] @0x59c4c, `subs #1 + rsbs + adcs`
  @0x59c4e-52 = (v == 1). Simetrico al write: solo 1 lee true.
- `readDataBuff` @Ghidra 0x677d4 (ELF 0x577d4): boolean + int + int
  (9 bytes), espejo de writeDataBuff.
- `readDataUnit` @Ghidra 0x6aace (ELF 0x5aace): 273 bytes/unidad.
  ORDEN 1:1 (verificado capstone ELF 0x5aace-0x5ad16): shorts +2/+4, bytes +6/+7, short +8,
  bytes +0xa..+0x10; HOOKS loadMy* en este orden exacto ANTES de leer
  +0x11 (addrs ELF = Ghidra -0x10000): anim(+4, ldrsh @ELF
  0x5ab18-20, bl 0x59120), body(+8, ldrsh, bl 0x59020), head(+7,
  ldrsb, bl 0x58fc8), helmet(+6, bl 0x58f70), sword(+0xa, bl
  0x59074), shield(+0xb, bl 0x590c8), armor(+0xc, bl 0x59130),
  rhand(+0xd, bl 0x59184), lhand(+0xe, bl 0x591d8), boots(+0xf, bl
  0x5922c), etc(+0x10, bl 0x59280); condicion comun `adds #1 + beq` = campo
  != -1. Luego: byte +0x11, ints +0x1c/+0x20/+0x24/+0x28, bytes
  +0x2c/+0x2d/+0x2e, short +0x30, shorts +0x6e..+0x80 (10), bytes
  +0x82/+0x83/+0x84, ints +0x88/+0x8c, shorts +0x90/+0x92/+0x94,
  bytes +0x96/+0x97, ints +0xc0/+0xc4, buffs 11 @+0xdc + 6 @+0x160
  + 4 @+0x1a8 (segundo loop base 0x61+0xff @0x5acf0-a, tercero
  0xa9+0xff @0x5ad08-e).
- `readDataItem` @Ghidra 0x737e4 (ELF 0x637e4): 71 bytes/item.
  ORDEN 1:1 (verificado ELF 0x637e4-0x6388f): short +0, short +2, byte +4, shorts +6/+8/+0xa,
  byte +0xc, shorts +0xe/+0x10, byte +0x12, shorts +0x14/+0x16,
  bytes +0x18..+0x1d (6), shorts +0x1e..+0x28 (6), 0x20 bytes
  @+0x2a (loop @0x63876-88), cola `it[0x49] = 0` @0x6388a-e (el
  ultimo byte del loop queda pisado).
- `decapData @0x4d4a0` (Ghidra 0x5d4a0): guard `size <= 7 -> 0` (cmp
  #7 + ble @0x4d4aa-ac); b0 = (s8)p[0] con fixup de signo (ldrsb
  @0x4d4b0; bge/adds #1 + adds #0xff = +0x100 @0x4d4b4-b8); hi =
  byteToInt BE p[4..7] (bl 0x5be10 @0x4d4c2, pos local 4 @0x4d4ba-c0);
  total = b0 + (hi << 8) (lsls #8 @0x4d4c6, adds @0x4d4c8);
  `total != size -> 0` @0x4d4d0-d2; loop i=4..total-1 @0x4d4da-fc:
  idivmod(i,3) blx 0x5ea94 @0x4d4de, p[i] = (u8)(p[i] ^ i ^
  p[i%3]) (ldrb/ldrb/eors r7,r4/eors r7,r3 @0x4d4e2-e8, strb
  @0x4d4ee), acc ^= (s8)resultado (lsls/asrs #0x18 + eors r6
  @0x4d4f0-f4); return `p[3] == acc` (ldrsb @0x4d500, subs/rsbs/adcs
  @0x4d506-a). Espejo S15: encap->decap roundtrip, decap de size 4
  -> 0, corrupcion de p[3] -> 0.
- `checkSaveFile @0x606d4` (Ghidra 0x706d4): memset(sp,0,0xa)
  @0x606e0-ec; loop slot 0..2 @0x606f0-0x6070e (sprintf via blx
  0x2ad34 @0x606fa; fmt `"save%d"` en ELF vaddr 0x77150, vecino de
  "empdata"); `MC_fsIsExist(name,1)` bl 0x6c00e @0x60702 (wrapper
  JNI @0x2c304; devuelve 0 si el archivo existe, -1 si no); si
  devuelve 0 (existe) -> `movs #1` @0x60714 = hay algun slot ocupado;
  3 slots libres -> `movs #0` @0x60710. Hook `SaveCtx.file_exist`
  con semantica "existe" (compone la inversion de MC_fsIsExist).

### Sustituciones documentadas (regla 1 de ORDENES)

- Hooks `load_my(id, unit)` y `file_exist(path)` en SaveCtx (igual
  convencion que get_random de §1): los destinos reales (loadMyAnim
  @Ghidra 0x69120, etc., y file_exist del motor) se cablean en la
  unidad loadData. El golden los scripta: S14 emite "L <id>" por cada
  hook disparado y comprueba el orden exacto (todos con el patron
  base; variante "todo -1" emite ninguno).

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

- `checkSaveFile @0x706d4` — PORTEADA en §1b (checkSaveFile @ELF
  0x606d4; falta cablear el file_exist real).
- `drawSaveSlot @0x4ad84` / `drawLoadGame @0x4ae64` — draw-heavy [V].
- `saveOption/loadOption @0x59914/0x5f0d4` — opciones; candidatos [G].
- `saveJoypad2File/loadJoypadFromFile` — [D] (dispositivo).
- `shareSaveData/shareLoadData`, `saveGemData*` — dependen de gem data
  (fakeSaveGemData @0x59cec sugiere stub del original).
