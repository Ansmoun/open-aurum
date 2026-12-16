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

## §2 Unidad 2 — saveData @0x5cfb8 (PORTEADA, ELF 0x4cfb8)

Porteada 1:1 en `save_save_data` (port/src/save.c), con los ~46 slots
GOT modelados como `SaveDataRefs` (port/src/save.h): cada campo es el
CONTENIDO del slot que el asm carga con `ldr rX, [r5, off]`. Base r5
resuelta del prologo: r5 = lit@0x4d214 (0x2cef0) + pc 0x4cfc4 =
0x79eb4 ELF; slot = r5 + s32(literal) (pool 0x4d214-0x4d2b4 +
0x4d2b8-0x4d49c, codigo reanudado en 0x4d2b8 con loop count-prefijado).

Hooks ( funciones externas al lane): mem_alloc (malloc 0x1acb0),
mem_free (MC_knlFree 0x6bfc4), file_save_ns (FILE_SaveNSData 0x6c214,
wrapper JNI), save_gem_data (0x4cf0c, doble deref de 0x79400) y
share_save_data (0x4cf18, retorno descartado con subs/sbcs
@0x5d41e-20).

Orden 1:1 verificado (addrs ELF):
- *(0x7945c) = malloc(0x4e20) @0x5cfcc-d8; *(0x79460) = 8 @0x5cfd4-de
  (globals buf/pos de §1).
- writeDataShort(*(s16*)(*0x79324)) @0x5cfe2-e8 (mapa actual);
  writeDataUnit(**0x79318) @0x5cfec-f2; writeDataByte(*(s8*)(*0x794a4))
  @0x5cff6; writeDataByte(*(s8*)(*0x79a8c)) @0x5d002.
- 8 shorts ofuscados (u16 + K, truncado a s16): 0x79708+0x7b
  @0x5d00e, 0x797a8+0x141 @0x5d01e, 0x79710+0xde @0x5d030,
  0x797ac+0x6f @0x5d040, 0x79718+0x14d @0x5d052, 0x797b0+0xd3
  @0x5d064, 0x79720+0x138 @0x5d074, 0x797b4+0x70 @0x5d086.
- 5 writeDataShort: 0x797c0/0x797b8/0x797c4/0x797bc/0x797c8
  @0x5d096-d0.
- 3 writeDataInt con constante: *(0x79a90)+0xc34 @0x5d0d4,
  *(0x79a94)+0x10e5 @0x5d0e2, *(0x79380)+0x4da @0x5d0ee.
- 0x11 writeDataBoolean desde *(0x795a4) @0x5d0fc; 2 desde *(0x795a8)
  @0x5d10c.
- writeDataItem x0x70 desde *(0x792e8) @0x5d11e, x0x20 desde
  *(0x7961c) @0x5d12e, x0x30 desde *(0x79314) @0x5d146, x8 desde
  *(0x795c0) @0x5d160; stride 0x6a.
- writeDataByte x0x62 desde *(0x795ec) @0x5d17e; x6 desde *(0x79550)
  @0x5d190; 6 registros de 3 bytes desde *(0x79590) @0x5d1a2;
  writeDataByte(*(s8*)(*0x7958c)) @0x5d1cc.
- 0x22 writeDataBoolean desde *(0x794c0) @0x5d1da; 0xa7
  writeDataShort desde *(0x7949c) @0x5d1ea.
- Count-prefijada: writeDataShort(*(s16*)(*0x79424)) @0x5d204 y count
  writeDataShort desde *(0x79670) en loop @0x5d2b8-ca (condicion
  cmp/blt contra *0x79424; lit@0x4d438 = 0xfffff7bc -> 0x79670).
- writeDataQuickSlot x8 desde *(0x795c4), stride 0xa @0x5d2ce;
  0xa0 writeDataShort desde *(0x79498) @0x5d2ea; 0x1e writeDataBoolean
  desde *(0x794b8) @0x5d304; writeDataByte(*(s8*)(*0x79360)) @0x5d316;
  9 writeDataBoolean desde *(0x79864) @0x5d324; 3 writeDataShort
  (0x79580/0x79584/0x79588) @0x5d334-56; writeDataBoolean(*(0x7957c))
  @0x5d35a; writeDataByte(*(s8*)(*0x796c4)) @0x5d364;
  writeDataByte(*(s8*)(*0x79a98)) @0x5d370; writeDataBoolean(*(0x794bc))
  @0x5d37c; writeDataByte(1) constante @0x5d386.
- Cola de items 0x30..0x5f desde *(0x79314) @0x5d38c-9c (0x30 items
  mas sobre el mismo array).
- Metadata del slot @0x5d39e-3e4: meta_79870[slot] = *(s16*)(u+0x90);
  meta_79264[slot] = (int)(s16)(u+0x90); meta_79260[slot] =
  *(u32*)(u+0x88); meta_792a8[slot] = *(u8*)(*0x794a4) @0x5d3d8;
  meta_79278[slot] = *(u16*)(*0x79324) @0x5d3e4 (u = **0x79318).
- sprintf("save%d") @0x5d3e6-ec (fmt @ELF vaddr 0x77150, lit@0x4d48c);
  encapData(*0x7945c, *0x79460) @0x5d3f6-fc; FILE_SaveNSData @0x5d400
  (bl 0x6c214); MC_knlFree @0x5d40c (bl 0x6bfc4); saveGemData(**0x79400)
  @0x5d410 (bl 0x4cf0c); shareSaveData @0x5d41a (bl 0x4cf18, retorno
  descartado). Stack check contra slot 0x792f4.

Espejo dorado: S17-S19 en tests/save_test.py (173 checks totales).
S17: los 46 refs con patron, count = 3, rand 9/77, adump + metadump.
S18: patron parcial (resto a 0), share 0, count = 2 con datos
0xffff. S19: count = 0, dos sd seguidos al slot 2 (metadata se
sobreescribe, arena persiste). Comandos nuevos del driver:
rpat/share/sd/sdfile/metadump/adump. Traza hook de `sd`: "A 20000 /
G r1 / G r2 / S save<slot> <size> / F / M / H <share> / P <size>"
(save1 patronado = 18844 bytes < 0x4e20).

## §3 loadData @0x5d9b0 (PORTEADA, ELF 0x4d9b0)

Porteada 1:1 en `save_load_data` (port/src/save.c), con los ~50 slots
GOT modelados como `LoadDataRefs` (port/src/save.h). Base r5 =
lit@0x4dcb4 (0x2c4e6) + pc 0x4d9ce = 0x79eb4 ELF (LA MISMA que
saveData). `add r5, pc` @0x5d9ca con PC = addr + 4 SIN alinear
(verificado empiricamente contra slot 0xfffff5a8 -> 0x7945c = buf).

Hooks: mem_alloc (malloc 0x2acb0), memset 0x2ad10, sprintf
(fmt "save%d" @0x77150, el MISMO string que saveData), file_load_ns
(FILE_LoadNSData 0x6c220), file_ns_size (FILE_GetNSDataSize 0x6c240),
decapData 0x4d4a0, get_unit_from_pool (0x46dc0), readData*
(§1b), readDataItem 0x637e4, readDataUnit 0x5aace,
wear_item_with_data (wearItemWithData 0x665e0), reset_slot_sum
(0x284cc), reset_my_stat (0x5d174), load_gem_data_from_file (0x4d510),
share_load_data (0x4d668), set_game_play_status (0x22850),
set_game_status_game_menu (0x29eac), mem_free (MC_knlFree 0x6bfc4).

Orden 1:1 verificado (addrs ELF):
- malloc(0x4e20) + memset @0x5d9b6-c4; *(0x7945c) = buf @0x5d9d4;
  *(0x79460) = 8 @0x5d9da; sprintf("save%d") @0x5d9dc-ec;
  FILE_LoadNSData @0x5d9ec; FILE_GetNSDataSize @0x5d9f4; decapData
  @0x5d9fc (0 -> tail de fallo).
- readDataShort -> *(0x79328) y *(0x79324) (map2/cur_map) @0x5da06-16;
  *(0x794c4) = 1 (flag) @0x5da1c; getUnitFromPool @0x5da1e;
  *(0x79418) = unit @0x5da26; readDataUnit @0x5da28.
- readDataByte -> *(0x794a4) @0x5da34 y *(0x79a8c) @0x5d03e.
- 4 pares des-ofuscados con guardas (falla si (u16)(v - K) fuera de
  rango; tail @0x5dbc0-d0): 0x79708-0x7b @0x5da40 (guarda > 0x190
  @0x5da56, movs #0xc8 + lsls #1), 0x797a8-0x141 @0x5da5e (guarda >
  0x3e7, lit@0x4dce8), suma -> *(0x795f4) @0x5da72; 0x79710-0xde /
  0x797ac-0x6f -> *(0x795f8) @0x5da7e-b8; 0x79718-0x14d / 0x797b0-0xd3
  -> *(0x795fc) @0x5daba-f6; 0x79720-0x138 / 0x797b4-0x70 ->
  *(0x79600) @0x5daf8-0x5db3a.
- 5 readDataShort -> 0x797c0/0x797b8/0x797c4/0x797bc/0x797c8
  @0x5db3c-6c.
- 3 readDataInt con constante y guarda u32: *(0x79a90) + (-0xc34),
  guarda > 0x1869f (lit@0x4dd14) @0x5db78-7c; *(0x79a94) + (-0x10e5),
  guarda 0x1869f @0x5db80-90; *(0x79380) + (-0x4da), guarda >
  0x77359400 (lit@0x4dd44) @0x5dba8-ba.
- 0x11 readDataBoolean -> *(0x795a4) @0x5dbd2-e0; 2 -> *(0x795a8)
  @0x5dbe2-ec.
- readDataItem x0x70 desde *(0x792e8) @0x5dc04, stride 0x6a; antes
  *(0x792e4) = 0x70 @0x5dbf4; primer id -1 (ldrsh + adds #1
  @0x5dc1e-22) recalcula el contador. Igual 0x20 desde *(0x7961c)
  (cnt *(0x794ac) = 0x20) @0x5dc34-70 y 0x30 desde *(0x79314) (cnt
  *(0x794b0) = 0x30) @0x5dc72-ae.
- Salva unit +0x1c/0x20/0x24/0x28 en stack @0x5dd70-84.
- readDataItem x8 desde *(0x795c0) (cnt *(0x79aac) = 8) @0x5dd94-c4;
  si id >= 0 wearItemWithData(unit, item, (s8)i) @0x5ddbc (bl
  0x665e0); primer id -1 tras el loop @0x5ddc6-e2.
- readDataByte x0x62 -> *(0x795ec) @0x5dde4; x6 -> *(0x79550)
  @0x5ddf4; 6 registros de 3 bytes -> *(0x79590) @0x5de06;
  readDataByte -> *(0x7958c) @0x5de26.
- Restore condicional del unit @0x5de30-5a: si actual +0x1c < salvado
  y salvado +0x20 == actual +0x20 -> +0x1c = salvado; idem +0x24/+0x28.
- *(0x79ab0) = 0 (CONTADOR) @0x5de5e; 0x22 readDataBoolean ->
  *(0x794c0) @0x5de64-7c, cada 1 incrementa *(0x79ab0).
- 0xa7 readDataShort -> *(0x7949c) @0x5de7e; count-prefijada:
  readDataShort -> *(0x79424) @0x5de94 y count shorts -> *(0x79670)
  @0x5dea2-b6.
- readDataQuickSlot x8 desde *(0x795c4) @0x5deb8; resetSlotSum(i) tras
  CADA uno @0x5ded4 (bl 0x284cc).
- 0xa0 readDataShort -> *(0x79498) @0x5dedc; 0x1e readDataBoolean ->
  *(0x794b8) @0x5def2; readDataByte -> *(0x79360) @0x5df04; 9
  readDataBoolean -> *(0x79864) @0x5df10; 3 readDataShort ->
  0x79580/0x79584/0x79588 @0x5df20-34; readDataBoolean -> *(0x7957c)
  @0x5df3e; readDataByte -> *(0x796c4) @0x5df48; readDataByte ->
  *(0x79a98) @0x5df52; readDataBoolean -> *(0x794bc) @0x5df5c.
- readDataByte @0x5df66; si == 1 (cmp #1 @0x5df6a): *(0x794b0) = 0x60
  @0x5df6e y cola de items 0x30..0x5f desde *(0x79314) @0x5df7e +
  primer id -1 con cap 0x60.
- resetMyStat(unit) @0x5dfae (bl 0x5d174); MC_knlFree @0x5dfb6;
  loadGemDataFromFile @0x5dfbc (bl 0x4d510); shareLoadData @0x5dfc0
  (bl 0x4d668), retorno = (share != 0) via subs/sbcs @0x5dfc4-c8.
- Tail de fallo @0x5dbc0-d0: setGamePlayStatus(1) +
  setGameStatusGameMenu(0x18) + MC_knlFree + return 0. Decap 0 salta
  al mismo tail @0x5dbbe.

Espejo dorado: S20-S24 en tests/save_test.py (294 checks totales).
S20: roundtrip save -> load -> save con el mismo rand (los dos adump
byte-identicos; items a 0 por el quirk it[0x49] = 0 de readDataItem;
patrones respetando las guardas 0x190/0x3e7/0x1869f). S21: decap
falla (fsize 100) -> traza "S 1 / T 24 / F", ret 0, pos 8. S22:
guarda del primer obfuscado falla (rpat 3 256 145 2 -> 0x191 >
0x190), pos 287. S23: byte de cola != 1 (fset 15429 0) -> cola
omitida, item 0 con id -1 (cnt30 = 0), pos 15430. S24: restore del
unit (uset +0x1c = 0x7fffffff > stream y +0x20 intacto -> ff ff ff
7f en el offset 0x2a del segundo save). Comandos nuevos: ldfile/fsize/
fset/uset/share2/ld/ldump. Traza hook de `ld` exitoso: "A 20000 / O
save<slot> / U / L <id>... / E <i> <id>... / Q 0..7 / M / F / J / H
<share2> / V <ret> / P <pos>". Tecnica del espejo: memoryview sobre
los refs para que readData* escriba DIRECTO en el target preservando
los bytes que no toca (gaps de items), replicando el quirk it[0x49].

## §4 Resto del lane

- `checkSaveFile @0x706d4` — PORTEADA en §1b (checkSaveFile @ELF
  0x606d4; falta cablear el file_exist real).
- `drawSaveSlot @0x4ad84` / `drawLoadGame @0x4ae64` — draw-heavy [V].
- `saveOption/loadOption @0x59914/0x5f0d4` — opciones; candidatos [G].
- `saveJoypad2File/loadJoypadFromFile` — [D] (dispositivo).
- `shareSaveData/shareLoadData`, `saveGemData*` — dependen de gem data
  (fakeSaveGemData @0x59cec sugiere stub del original).

## §5 — loadItemIconImgs (0x6057c..0x605b2) — carga de iconos de item — u188 (CERRADO trazado 1:1, sin port)

`void loadItemIconImgs(void)` (capstone completo 0x6057c..0x605b2, 0x36 bytes; pool 0x605b4..0x605bc; símbolo .dynsym #1963, size 68). Símbolos validados con readelf: createImage 0x60280, GL_DestroyTexture 0x6cc84, itemIconImg 0x11c5ec (OBJECT 28 B = 7 ptrs, .bss).

- Base del array NO via GOT: lit @0x605b8 = 0x18d50, `add r3,pc` @0x60588 (pc = 0x6058c) → 0x792dc; `itemIconImgs_base = \*(0x792dc) = 0x11c5ec` (doble indirección: 0x792dc es un slot de puntero local, no GOT).
- Loop i = 0..6 (0x60584..0x605b0): si `itemIconImg[i] == 0`:
  1. `r4 = \*(0x79228)` — lit @0x605bc = 0x18c8e, pc = 0x6059a → 0x79228. `\*(0x79228) = 0xc09ee = GAME_VERSION` (OBJECT 19 B, .dynsym #140). **QUIRK: el buffer global GAME_VERSION se reutiliza como scratch de ruta.**
  2. `sprintf(GAME_VERSION, "res/img/itemicon/itemicon_%d.png" @0x77392, i)` (blx PLT 0x1ad34; format verificado con elfread).
  3. `createImage (0x60280)(&itemIconImg[i], GAME_VERSION)` (0x605a8).
- Resultado: itemIconImg[0..6] cargados perezosamente (solo los que estén a 0).

**Funciones hermanas del mismo cluster (mismo patrón, por si SUBSISTEMAS las pide):** 0x605c0 free de 7 (loop 0x1c/4: `GL_DestroyTexture(itemIconImg[i])` + null; al final `\*(0x79458) = 0` — lit @0x605f0, pc 0x605e8), 0x605f4 load de 3 (loop 3, prefijo propio), 0x60638 free de 3, 0x6066c free de 5 (0x14/4), 0x606a0 load-all (bl 0x603cc/0x6048c/0x60504/0x6057c/0x605f4), 0x606b8 free-all (bl 0x60454/0x604d0/0x60548/0x605c0/0x60638/0x6066c). checkSaveFile @0x606d4 (PORTEADA §1b) usa el mismo patrón de scratch.

## §6 — optionDataTouch (0x2d7e8..0x2d8a8, 212 B) — touch de la pantalla de opciones — u188 (CERRADO trazado 1:1, sin port)

`void optionDataTouch(u8 *selIndex /*r0*/)` (capstone completo 0x2d7e8..0x2d8a8, pool 0x2d8ac..0x2d8b8; símbolo .dynsym #1011, size 212). Caller (PDC xref ELF 0x326e4, despachador tipo gameMenuPaint): `drawOptionData(...)` + `optionDataTouch(\*[GOT 0xfffff848] → slot 0x796fc → 0x10ea3d = inGameMenuSelectIdx2)` + `optionDataKey(mismo ptr)` (el `(-1)` del PDC es basura de tipado). Símbolos validados con readelf: closePointToRect 0x22fac, pressTouchKeyEvent 0x22f88, changeInGameMenu 0x2cbb0, isPad 0x6c090, bKey 0x1066f8 (1 B), keyCode 0x1066f4 (4 B), inGameMenuSelectIdx2 0x10ea3d (1 B), inGameStatus 0x10ea41.

- **pressTouchKeyEvent (0x22f88, auxiliar trazada de paso)**: si `\*bKey == 0` → `\*bKey = 1; \*keyCode = id` (encola una pulsación sintética; la consume inGameMenuSelectKey, PDC @0x3b5c8: lee bKey + keyCode).
- Prólogo: `getTouchEvent (0x22e24)` → r4 = touch; CX = \*(0x1ec188) (\*[0x79210]), CY = \*(0x1ec184) (\*[0x79214]); `readyTouchPress (0x22d60)` ≠ 0 → return.
- **Loop 1 — 5 filas de opción (i = 0..4, 0x2d80e..0x2d842)**: `closePointToRect(touch.x, touch.y, CX+0x28, CY−0x48 + i*0x24, 0x46, 0x1e)`. Hit → `\*selIndex = (u8)i` (strb @0x2d838) y `pressTouchKeyEvent(−5)` (r0 = 5 → rsbs → −5 @0x2d8a0); return.
- **Sin hit — botón pad (0x2d844..0x2d880)**: si `(s8)inGameStatus == 9` y `isPad() != 0`: rect `(CX−0xa, CY+0x6c, 0x78, 0x1e)`; hit → `changeInGameMenu (0x2cbb0)(0x25, [sp+0xc])` — QUIRK: r1 = resultado del ÚLTIMO rect del loop 1, que aquí es siempre 0; return sin sonido.
- **Sin hit — esquina superior derecha (0x2d882..0x2d89e)**: rect `(SCRWIDTH−0x1f, 0, 0x1f, 0x1f)` (y = 0 literal); hit → `pressTouchKeyEvent(−0x10)`; return.

**Interpretación (HIPÓTESIS, verificar por A/B visual):** el índice de fila tocado se escribe en inGameMenuSelectIdx2 y se encola la "tecla" −5 que optionDataKey procesa como confirmación de fila; −0x10 = cierre (esquina); el rect extra solo en inGameStatus 9 + pad abre el menú 0x25 (controles custom — el dispatcher vecino dibuja drawControlCustom/controlCustomTouch).

## §7 — freeItemIconImgs (0x605c0..0x605f4, 52 B) + initItemFunction (0x6263c, 24 B) — u195 (CERRADO trazado 1:1, sin port)

**freeItemIconImgs** (void, .dynsym #1964 size 52): hermano de free del cluster §5.
`for (i = 0; i < 7; i++) { if (itemIconImg[i] != 0) { GL_DestroyTexture (0x6cc84)(itemIconImg[i]); itemIconImg[i] = 0; } }`
Array base = \*(0x792dc) → 0x11c5ec itemIconImg (28 B, .dynsym #307) — MISMO array que loadItemIconImgs §5 (pool 0x18d10 + pc 0x605cc = slot 0x792dc; el slot 0x7943c que sale del pool mal alineado es FALSO: el Align de `ldr literal` redondea hacia ABAJO, verificado contra el contenido del slot). Cierre: `\*(0x79458) → 0x10670c g_nFreeMemory (4 B, .dynsym #545) = 0` — quirk: resetea el contador de memoria libre al liberar los iconos (HIPÓTESIS: contabilidad de memoria de texturas; verificar A/B). Caller: 0x606c6 (freeAllImgs, cluster u192).

**initItemFunction** (void, .dynsym #391 size 24): `memset (PLT 0x1ad10 → R_ARM_JUMP_SLOT @0x79ee8 memset)(m_anItemGroupTypeData, 0, 20)`.
Global: 0x11c920 m_anItemGroupTypeData (20 B, .dynsym #2016). Slot GOT 0x79d58 → 0x11c920. Caller: 0x225b8 dentro de initFunction 0x225b0 (PORTADA, mystat.h).

## §8 — handleGameOverUseItem (0x4aa30..0x4aac4, 92 hw) — revive con item tras game over — u228 (CERRADO trazado 1:1, sin port)

CORRECCIÓN u226: la unidad u226 trazó por error la dirección GHIDRA
0x5aa30 como si fuera ELF y atribuyó a handleGameOverUseItem la función
ELF 0x5a8f6..0x5aacc, que en realidad es writeDataUnit (ya ENTENDIDO,
contract_unidades §5) — su trazado serializador sigue siendo válido como
corroboración de aquella sección. Esta §8 es la función verdadera
(INDEX/ELF 0x4aa30; la dirección G 0x5aa30 de INDEX es ELF+0x10000).

Caller ÚNICO (blsweep): gamePlayingPaint 0x55f80 (G 0x65f80) bl @0x564d2.
GOT: r4 = 0x79eb4. Slots: 0x79318→0x11181c (raíz), 0x7931c→0x10fee0,
0x79320→0x11bba8, 0x79508→0xbe2d6 (map_data var, ver u142),
0x79324→0x110efe (currentFieldMap). Cadena "KEY_STR_2010" @0x76ff6.

1. `r0 = searchItemFromInven 0x6295c(0x310)` @0x4aa3a — busca el item
   0x310 (el item de revivir). Si 0 (no lo tiene) @0x4aa42-5c:
   `setPopupInfo 0x2b334(0, −1, "KEY_STR_2010", 0xf03300, −1, 4)`
   ([sp]=−1, [sp+4]=4; popup rojo) + `setPopupNextStepType 0x277d8(0x12)`
   + epilogo `play 0x58a20(0x1b, 0)`. Return.
2. Si lo tiene: `removeItemFromInven 0x6301c((s16)[ret+0], 1)` @0x4aa64
   — lo consume.
3. raiz = *(0x11181c) @0x4aa6e; `[raiz+0x1c] = [raiz+0x20]` @0x4aa72;
   `[raiz+0x24] = [raiz+0x28]` @0x4aa76 (restaura 2 pares de campos del
   líder); `setUnitStatus 0x58df0(raiz)` @0x4aa78 (PORTADA).
4. `(u8)[raiz+0x98] = 0xff` @0x4aa84; `(u8)*(0x10fee0) = 0x12`
   @0x4aa8c; `*(0x11bba8) = 0x1e` @0x4aa94 (timer 30).
5. `setGamePlayStatus 0x22850(2)` @0x4aa96 (PORTADA) +
   `setGameStatusGamePlaying 0x4a8c4(1)` @0x4aa9c (PORTADA) — vuelve al
   juego.
6. Música de mapa: `r0 = (s16)[0xbe2d6 + 0x24*(s16)*(0x110efe) + 0x12]`
   @0x4aaa0-b4; `play 0x58a20(r0, 1)` @0x4aab8; epilogo `play(0x1b, 0)`
   @0x4aac0. Return.

Semántica: en el popup de game over, si el jugador posee el item 0x310,
se consume, se restauran los campos 0x1c/0x24 del líder (copiados desde
0x20/0x28), se marcan estado (0x10fee0=0x12) y timer (0x11bba8=30) y se
regresa al campo con la música del mapa; si no, popup rojo KEY_STR_2010
con next-step 0x12.

## 9. loadEmoticonImgs 0x60504 + freeEmoticonImgs 0x60548 — u233 (CERRADOS trazado 1:1, sin port)

Par hermano de los clusters de itemIconImg (§5/§7), también invocado
desde ellos.

### loadEmoticonImgs 0x60504..0x6053a (27 hw)

```
fmt = "res/img/emot/emot_%d.png"      ; @0x77379 (pool 0x16e6b, pc 0x6050e)
base = *(GOT 0x79c30) = 0x11c608      ; pool 0x1971c, pc 0x60514
buf = *(GOT 0x7922c) = 0x10675c       ; pool 0x18d06, pc 0x60526
for (i = 0; i < 9; i++) {             ; cmp r6,#9 @0x60536
    if (base[i] == 0) {               ; ldr r3,[r5] @0x60516
        sprintf(buf, fmt, i);         ; blx 0x1ad34 @0x60528
        createImage(&base[i], buf);   ; bl 0x60280 @0x60530 (PORTADA)
    }
}
```
Carga perezosa de los 9 emoticons (punteros 0x11c608..0x11c62c, 4 B
cada uno) solo si el slot está vacío.

### freeEmoticonImgs 0x60548..0x6057a (25 hw)

```
base = *(GOT 0x79c30) = 0x11c608      ; pool 0x196dc, pc 0x60554
for (i = 0; i < 0x24; i += 4) {       ; cmp r6,#0x24 @0x60564
    if (base[i/4] != 0) {
        GL_DestroyTexture(base[i/4]); ; bl 0x6cc84 @0x6055c
        base[i/4] = 0;                ; @0x60560
    }
}
*(GOT 0x79458) = 0x10670c = 0         ; pool 0x18ee8, pc 0x60570 — g_nFreeMemory
```
Mismo quirk de g_nFreeMemory 0x10670c = 0 documentado en §7 para
freeItemIconImgs (u195).

### Callers (blsweep, 1 cada uno)

- loadEmoticonImgs ← loadItemIconImgs 0x6057c bl @0x606aa (§5, u192 —
  el "cluster de loads hermanos" ya anotado allí).
- freeEmoticonImgs ← freeItemIconImgs 0x605c0 bl @0x606c2 (§7, u195).

Globals nuevas: 0x11c608 (array 9 punteros de emoticon), 0x10675c
(buffer scratch del sprintf de rutas). 0x10670c ampliada (escritor
freeEmoticonImgs).

### drawEmoticon (0x599bc..0x59a62, 53 hw) — dibuja el emoticon activo de una unidad — u234 (CERRADO trazado 1:1, sin port)

`void drawEmoticon(int id /*r0*/, int x /*r1*/, int y /*r2*/)`
(capstone completo 0x599bc..0x59a62; pool 0x59a64..0x59a72). Sin símbolo
.dynsym propio; nombre por rol (setEmoticionType 0x5aeac escribe el id en
unit[+0xc8] y drawUnitEffect lo consume).

**Guardas** (@0x599c8..0x599da):
1. `adds r2, r0, #1; beq return` @0x599c8 — id == -1 → return. QUIRK:
   guard REDUNDANTE — cualquier negativo ya lo atrapa el guard uhi de
   abajo (solo -1 pasa por aquí; se documenta como está en el binario).
2. `img = m_stMachineInfo[id]` (`ldr r3 = 0x204ea + pc 0x599ca → ancla
   GOT 0x79eb4`; offset @0x59a68 = 0xfffffd7c → slot 0x79e30 → base
   0x1e88f8 = **m_stMachineInfo** (.dynsym #2176, 176 B, .bss); luego
   `ldr r2, [base + 4*id]`) — img == 0 → return.
   **CORRECCIÓN u234 sobre u233**: el array que consume drawEmoticon NO
   es emoticonImg 0x11c608 (cargado por loadEmoticonImgs §9) sino
   m_stMachineInfo[0..8] (primeros 36 B del struct, 9 punteros a
   imagen). HIPÓTESIS pendiente (verificar): o hay dos juegos de
   imágenes de emoticon (loadEmoticonImgs alimenta otro consumidor) o
   m_stMachineInfo[0..8] se rellena copiando emoticonImg / con otra
   carga. Escritor de m_stMachineInfo[0..8] sin identificar; candidatos:
   init que lo pone a 0 con memset(...,0xb0) @0x6b3d6 y los dos callers
   de getMachineInfoP 0x6b3ac (bl @0x6b3c4 y @0x6b514, zona de
   serialización 0x6b3xx).
3. `(u32)id > 8 → return` (bhi @0x599da) — ids válidos 0..8.

**Dispatch** (@0x599dc): `bl case_uqi 0x6e990` con r0 = id — helper de
salto por tabla de BYTES inline en lr (lee `table[id]` con
table = 0x599e0 y salta a `0x599e0 + 2*table[id]`). Tabla de bytes
@0x599e0 = {05,05,1c,2c,2c,0d,1c,1c,2c} → casos:
- ids 0,1 → caso A @0x599ea
- id 5 → caso B @0x599fa
- ids 2,6,7 → caso C @0x59a18
- ids 3,4,8 → caso D @0x59a38

**Caso A (ids 0,1) — sprite completo**: `GRP_DrawImage 0x6964a(img, x,
y, [sp]=0)` @0x599f4; return.

**Casos B/C/D — frame del atlas animado**: todos terminan en la cola
común @0x59a4c: `GRP_DrawSubImage 0x69618(x, y, 0x11, 0xf, [sp]=img,
[sp+4]=sx, [sp+8..0x10]=0)` @0x59a5c — caja de destino 17×15, sy = 0;
la celda fuente se elige con el contador GLOBAL de frames
g = *(0x1ea100) (via slot 0x79250; contract_hud §/globals.md: updateGame2
lo incrementa, envuelve en 0xf4240):
- caso B (id 5) @0x599fa: `sx = 17 * ((g % 15) / 5)` — idivmod 0x6ea94
  (resto r1) + __divsi3 0x6e9b8; animación de 3 frames a 5 ticks.
- caso C (ids 2,6,7) @0x59a18: `sx = 17 * g` — QUIRK: SIN módulo; sx
  crece sin cota con el contador global (17*1.000.000 desborda el
  atlas). HIPÓTESIS (verificar A/B visual): bug del original o celda
  fuente fuera de rango recortada por el renderer; no inferir corrección.
- caso D (ids 3,4,8) @0x59a38: `sx = 17 * (g % 3)` — idivmod; animación
  de 3 frames a 1 tick.

**Caller ÚNICO (blsweep)**: drawUnitEffect 0x5b464 (PORTADA, rayapp.c)
`bl @0x5b7e6` — al final de su cola: guard `unit[+0xc8] == 0xff → skip`
(ldrb @0x5b7ba + cmp @0x5b7c0); args `r0 = (s8)unit[+0xc8]` (el id
escrito por setEmoticionType 0x5aeac), `r1 = x_arg - 9`,
`r2 = y_arg - 0x41 + *(0x1066b0)/2` (división ENTERA CON SIGNO por 2 con
fixup ARM 0x80000003 @0x5b7d2..0x5b7e2; 0x1066b0 via pool 0xfffff39c
desde ancla r6 = 0x79eb0 → slot 0x7924c).

Globals: 0x1e88f8 m_stMachineInfo (NUEVA lectura: primer campo img[9]);
0x1ea100 (contador de frames global, lector drawEmoticon); 0x1066b0
(lector drawUnitEffect, offset vertical del emoticon). CORRECCIÓN en
globals.md: 0x11c608 emoticonImg queda SIN consumidor identificado
(u233 decía que drawEmoticon la consumía — falso, ver arriba).

### writeDataNumberToString (0x4961c..0x496b8, 156 B) + writeDataString (0x49c9c..0x49cc4, 52 B) — serializadores del buffer de guardado — u239 (CERRADOS trazado 1:1, sin port)

Símbolos .dynsym validados con readelf: writeDataNumberToString #1454
(0x4961d, 156 B), writeDataString #1463 (0x49c9d, 52 B). SIN callers
estáticos (blsweep 0 para ambos; los consume el despachador de
serialización por vtable del save — mismo patrón de los makeDataPacket/
handleReadData u192, ya reclasificados OMITIDA red por el COORD).

**writeDataNumberToString(int n /*r0*/)** (@0x4961c..0x496aa):
`buf = *(0x1109c4 saveArray)` (4 B, dynsym #581, slot 0x7945c);
`pos = *(0x1109c8 writePoint)` (4 B, dynsym #582, slot 0x79460);
- n == 0 → escribe '0' (0x30) en buf[writePoint] y writePoint += 1;
- n < 0 → escribe '-' (0x2d) y n = -n;
- cuenta dígitos: `while ((n = n/10) != 0) len++` (blx 0x6e9b8);
- rellena DESDE EL FINAL hacia el puntero de escritura: `p =
  writePoint + len - digits_left; buf[p] = '0' + (n % 10)`
  (idivmod 0x6ea94; loop @0x49678..0x496a2 con n /= 10);
- `writePoint += len` (@0x496a4..0x496a8). Sin terminador NUL — QUIRK:
  el consumidor debe saber cuántos bytes escribió (o el siguiente
  writeData* lo delimita).

**writeDataString(char *s /*r0*/, int len /*r1*/)** (@0x49c9c..0x49cc4):
`r3 = *(0x79460 → 0x1109c8 writePoint)`; bucle `for (i = 0; i < len;
i++) buf[i + *writePoint] = s[i]` donde buf = `*(0x79458 → 0x10670c)`
— QUIRK CONFIRMADO: usa 0x10670c como BASE del buffer (la global
documentada como g_nFreeMemory/tick de campo — mismo slot GOT 0x79458;
la reutilización de la dirección es del binario, no del análisis);
`*writePoint += len`. Tampoco escribe NUL.

ROL: par de serializadores que alimentan saveArray 0x1109c4 con
writePoint 0x1109c8 como cursor (cluster del guardado — mismo vecindario
que myDialogNumber 0x1109c0 y saveDate 0x1109d0, dynsym #431/#1196).
PDC sin CALL XREFs para ambos. Clasificación OMITIDA red aplicable
(mismo cluster que u192, decisión ya del COORD) — se dejan ENTENDIDAS
sin port y sin reclasificar unilateralmente.
## §5 writeDataLong @ELF 0x496b8 (Ghidra 0x596b8) — PORTEADA (2026-12-02, BRAVO)

- Firma asm: (r0 = lo, r1 = hi); 8 bytes en buf+pos (buf = *(GOT 0x79454),
  pos = *(GOT 0x79468), literales 0x2fd90/0x2fd98 via pc @0x496ba-ce);
  pos += 8 @0x498da-dc. Port: `save_write_data_long(SaveCtx*, uint32_t lo,
  int32_t hi)` en save.c (convencion SaveCtx del lane).
- Semantica 1:1 byte a byte (adds/adcs/bpl @0x496d2-0x498d4):
  b0 = lo & 0xff (la rama negativa ((0xffffff00|(b-1))+1) es identidad
  sobre el byte); b1 = ((0|0xff + lo) >> 8) & 0xff con carry en hi y
  correccion -1 si hi+C < 0; b2 = anologo con mascara 0xffff y >> 0x10;
  b3 = mascara 0x00ffffff, >> 0x18; b4 = (hi + C) & 0xff con C de
  (0|0xffffffff + lo), correccion -1 si hi+C < 0; b5/b6 = mascaras
  0xffffffff, extraccion aritmetica >> 8 / >> 0x10 con la misma
  correccion; b7 = mascara 0xffffffff, asrs #0x18, SIN correccion.
- QUIRK (FALLOS F8): con hi < 0 el original NO escribe el LE64 del par;
  el port reproduce la corrupcion exacta. Para hi >= 0 equivale a LE64
  (verificado: 0/100000 vectores aleatorios difieren del LE64).
- Sin llamadores en extracted/pdc/ (solo INDEX.txt): funcion muerta del
  original, porteada por completitud del lane B1.
- Golden: save_golden.c comando `long <lo> <hi>`; espejo S2L en
  tests/save_test.py (grupo hi>=0 vs LE64 + grupo hi<0 vs modelo del asm
  + self-check de 1000 vectores). save_test: 1318 checks OK.

## §6 saveList @ELF 0x494b4 + loadList @ELF 0x49acc (Ghidra 0x594b4/0x59acc) — PORTEADA (2026-12-02, BRAVO)

- Lista de procesos de items; fichero "list" (literal @0x7cd70, ELF).
  Callers asm: drawProcessItem/drawMakingItemPopup/cashItemPayquestionPopup
  -> saveList; successSaveFileDownload -> loadList (retorno descartado).
- Estado global via GOT (base r4 = 0x79eb4 en ambos): idx *(0x7927c) ->
  0x110a20 (int8), list *(0x79868) -> 0x1109d0, time5 *(0x794a0) ->
  0x10fff0, s16a *(0x79870) -> 0x110a2c, bya *(0x792a8) -> 0x110a28,
  s16b *(0x79278) -> 0x110a22, pair1/2 *(0x79264/0x79260), q_a..q_d
  *(0x79268/0x7926c/0x79270/0x79274). Port: `SaveListRefs` con punteros
  nombrados por GOT destino + hook `get_time` en SaveCtx.
- saveList 1:1: get_time(time5); list[idx*5+j] = time5[j]; alloc(1000),
  pos = 0; 3x(writeShort((u16)(s16a[i]+0xd)), writeByte(bya[i]),
  writeShort(s16b[i])); 15x writeInt(list[0xf+i]) (= list+0x3c..0x78);
  3x(writeInt(pair1[i]), writeInt(pair2[i])); 3x(writeInt(q_a+0xc99),
  q_b+0x1b0, q_c+0x144, q_d+0x52c); writeByte(idx); fileSave("list", pos);
  free. Tamaño del stream: 148.
- loadList 1:1: file_exist("list")==0 -> saveList() y return pass. Si no:
  alloc(1000), pos = 0, fileLoad; 3x(short-0xd con cap u>200 -> 1, byte,
  short); 15x int list[0xf+i]; 3x pares; 3x quads con guards: q_a = v-0xc99
  guard <0; q_b = v-0x1b0 SIN guard; CHECK del q_c[i] VIEJO (antes de
  sobreescribir) <0 -> fail; q_c = v-0x144 guard; q_d = v-0x52c guard;
  byte -> idx. Fail: set_game_play_status(1), set_game_status_game_menu(0x18),
  free, deja de leer. Ambos caminos retornan `pass`.
- Golden: comandos `lset/lexist/sl/ll/ldumps/ldumpp/ldumpq/ldumpl`;
  escenarios S25 (saveList + adump + ldumpl), S26 (roundtrip via
  sdfile/ldfile con cap s16a 201->1), S27 (fallo guard q_a con blob de
  ceros: A/O/S 1/T 24/F, pos queda en 100), S28 (lexist 0 -> delega en
  saveList). save_test: 1349 checks OK. Suite 68/68.
- Nota harness: scripted_file_load ahora copia min(sizeof file_blob,
  last_alloc) para no desbordar el alloc de 1000 de loadList (antes
  copiaba 0x4e20 siempre; seguro en loadData/saveData que alocan 0x4e20).

## §7 getItemUseDataType/Idx + freeTmpItemInven + getItemListFromData (ELF 0x630f8 / 0x63124 / 0x638dc / 0x6392c) — PORTEADA (2026-12-02, BRAVO)

- getItemUseDataType @0x630f8: tabla *(GOT 0x79d70) -> 0xe7ab2
  (ITEM_USE_EFFECT_DATA), 34 entradas x 8B; busca s16 id @+0 y devuelve
  el byte type @+2 con extension de signo (lsls/asrs #0x18); -1 si no
  esta. Dato real: ids 768.. con types 0/2/4/...
- getItemUseDataIdx @0x63124: tabla *(GOT 0x79d74) -> 0x110af6 (bss,
  rellena en runtime), 34 entradas x 8B; devuelve el INDICE (contador
  truncado a byte @0x63138-3a, devuelto con extension de signo); -1 si
  no esta.
- freeTmpItemInven @0x638dc: dos bloques iguales sobre pares de vars
  puntero (0x11c948/0x11c93c y 0x11c944/0x11c938): si el primero != 0,
  copia el puntero del segundo (str @0x638f2/@0x63910), free (bl
  0x6bfc4) y pone a 0 SOLO el primero (el segundo queda colgando:
  quirk 1:1). GOT: slots 0x796e0/0x79608/0x79630/0x79634.
- getItemListFromData @0x6392c (GOT base r4 = 0x79eb4): 
  freeTmpItemInven; *0x10ea4f = 0; *0x11c941 = 0; *0x11c940 = 0x60;
  arr = malloc(0xc0) guardado en 0x11c938 y 0x11c944; 96 words de arr
  = 0xffff con limite leido POR ITERACION como byte con signo de
  0x11c940 (@0x6396e-78); scan de SHOP_DATA *(GOT 0x79d78) -> 0xcb7dc
  (17 x 4B: s16 grupo @+0, s16 item id @+2): por cada match escribe
  arr[(int8)*0x11c941] = item id e incrementa el contador de byte
  (wrap 256); retorno = id (r0 restaurado por pop {r0,r1,r2,..}).
  Callers: grupo 0/1/2 = categorias de compra de la tienda.
- Port: SaveItemDataRefs en save.h (10 campos nombrados por GOT/ELF) +
  save_get_item_use_data_type / save_get_item_use_data_idx /
  save_free_tmp_item_inven / save_get_item_list_from_data en save.c.
  Las tablas van por refs (la DB de items es lane B4).
- Golden: comandos usetbl/usetg/udt/udi/gilf/idump/gdump; escenarios
  S29 (type/idx con id negativo s16 y no-match), S30 (grupo 0, 3 ids,
  gdump inicial), S31 (re-llamadas: F del par B, dptr16 colgando,
  reinicio), S32 (duplicados: contador crece por match, sel/max/cur
  pre-setados). save_test: 1377 checks OK. Suite 68/68.
- Nota: patron GOT de DataType/Idx usa anclaje pc = insn+4 SIN align4
  (literal 0x16c6e + 0x63102 = slot 0x79d70 alineado); verificado
  empinicamente contra el contenido del slot (punteros de tabla
  validos 0xe7ab2/0x110af6).

## §8 encodeDataWithKey/decodeDataWithKey + omisiones de la unidad (ELF 0x6e7bc / 0x6e878; 0x21360 / 0x6b6bc / 0x1c778) — (2026-12-02, BRAVO)

- encodeDataWithKey @0x6e7bc y decodeDataWithKey @0x6e878 — PORTEADAS:
  XOR de buf[start..start+len) con clave C-string (klen = strlen, blx
  0x1acf8); el indice de clave avanza por byte y vuelve a 0 exactamente
  cuando alcanza klen (subs/sbcs/rsbs/ands @0x6e7dc-e4; verificado caso
  a caso). Codigo identico en ambas (se duplica 1:1). QUIRK: con
  klen == 0 el indice nunca vuelve a 0 y key[ki] se lee DEL NUL en
  adelante (determinista si el buffer tiene bytes conocidos tras el
  NUL; replicado). Golden: xset/kset/ek/dk/xdump; S33 (roundtrip
  CLAVE), S34 (bordes de wrap), S35 (clave vacia). save_test 1387.
- handleReadData @0x21360 — OMITIDA (network): getNetworkStruct (bl
  0x6b070) + dispatch por jumptable de 15 comandos de paquete
  (uVar5 = cmd-1, bls 0..14 @0x213da-de; tabla en 0x313e8). Del bloque
  de servidores omitido por orden #81.
- handleReadData1 @0x6b6bc — OMITIDA (network): getNetworkP,
  NET_ReadIntInfo/NET_ReadStirngInfo, netCloseSocket, getStartDataP;
  flujo de descarga por red. Mismo motivo #81.
- setSecurityKey @0x1c778 (Ghidra 0x2c778) — OMITIDA (JNI glue):
  __android_log_print + llamadas por vtable JNIEnv (offsets 0x10,
  0x1c4, 0x29c, 0x234, 0x5c) para obtener la clave desde el lado
  Java/Android; sin runtime JVM en el port. La clave que consumen
  encode/decodeDataWithKey la aportara el caller via refs/config.

## §9 MyReadFile + loadMyBoots + cierre del bloque B1 (ELF 0x6b030 / 0x5922c; omisiones 0x6b3a0 / 0x1d42c; aplazadas 0x2d7e8 / 0x2b580 / 0x2b39c) — (2026-12-02, BRAVO)

- MyReadFile @0x6b030 — PORTEADA: copia dst[i] = base[pos+i] para
  [0,len), pos += len, retorna len; con len == 0 NO toca pos (bmi
  @0x6b036). Exportada GLOBAL sin callers internos ni literales
  (helper de stream de memoria para el lado Java/companion); se porta
  por completitud del lane. Golden: mrdb/mrdp/mrd; S36.
- loadMyBoots @0x5922c — PORTEADA: si (int8)unit[0xf] >= 0 (bmi
  @0x59234) llama checkAndCreateBoots (bl 0x44658; hook
  check_and_create_boots en SaveCtx; checkAndCreateBoots @0x44658 es
  FALTANTE de otra tanda). Golden: uboot/lmboot; S37. save_test 1398.
- getStartDataP @0x6b3a0 — OMITIDA: getter de 2 instrucciones que
  retorna *(GOT 0x79e2c) -> 0x1e89a8 (estado de descarga del bloque
  network; su unico caller interno es handleReadData1, omitida por
  #81). Sin el network stack el getter no tiene consumidor.
- makeRecoverySaveData @0x1d42c — OMITIDA: lee slots de datos del
  network struct (getNetworkStruct bl 0x6b070 + offsets) y los escribe
  con FILE_SaveNSData (recuperacion de saves descargados). Fuente de
  datos = network omitido #81; sin descarga es codigo muerto.
- optionDataTouch @0x2d7e8 y loadGameKey @0x2b580 / loadGameTouch
  @0x2b39c — APLAZADAS a B3 MENU IN-GAME (mi lane): son handlers de
  UI (getTouchEvent, closePointToRect, pressTouchKeyEvent,
  changeInGameMenu), no de save/load; se portearan con su menu.

## x. drawSaveSlot 0x3ad84..0x3ae36 (178 B) + drawLoadGame 0x3ae64..0x3af46 (226 B) — u255 (CERRADOS trazado 1:1, sin port)

### x.1 drawSaveSlot(x, y, slot) @0x3ad84

Dibuja una fila de slot de save (caller: drawLoadGame @0x3aeea, y = fila+0xc):
- `GRP_SetColor(0xceb67b)` (literal @0x3ae3c).
- `sprintf(tmpBuffer (0x10675c, slot 0x7922c), "%d/%d/%d %d:%d" @0x764bd,
  saveDate[slot] (0x1109d0, slot 0x79868, stride 0x14: u32 @0/4/8/0xc/0x10))`;
  `GL_DrawString(tmpBuffer, x, y, 1)` (0x6c414).
- `v = (s16)savePos[slot] (0x110a22, slot 0x79278)`; `v >= 0` ->
  `GL_DrawString(MAP_NAME (0xbad9f, slot 0x7986c) + v*0x31, x, y+0x12, 1)`
  (nombre de mapa, stride 0x31).
- `sprintf(tmpBuffer, "LV%d" @0x764cc, (s16)saveLevel[slot] (0x110a2c, slot
  0x79870))`; `GL_DrawString(tmpBuffer, x-0x2d, y+0x25, 0)`.
- `GL_DrawString(HERO_STR (0xb7e4c, slot 0x797a4) + (s8)saveHeroId[slot]
  (0x110a28, slot 0x792a8)*0x10, x+0xa, y+0x25, 0)` (nombre de heroe,
  stride 0x10, índice = heroId<<4).

### x.2 drawLoadGame() @0x3ae64

- `drawGameUIWidthBox(0, 0x14, 0x96, 0, 0x11)` (0x61964);
  `GRP_SetColor(0x94a6c4)`; `GL_SetFontType(3)` (0x6c278);
  `GL_DrawString("KEY_STR_1..." @0x764d1, 0x4b, 0x1e, 4)` (0x6c414);
  `GL_SetFontType(2)`.
- 3 slots i = 0..2: `drawGameUIBox(CX-0xa0, CY-0x71+i*0x54, 0x140, 0x50, 0,0)`
  (0x61670); `GRP_SetColor(0xffffff)`; `(s16)savePos[i] == -1` ->
  `GL_DrawString("Empty" @0x764db, CX, y+0x28, 4)`; si no ->
  `drawSaveSlot(CX, y+0xc, (s8)i)`.
- Cursor: para i = 0..2, si `(u8)m_byIndex (0x10edf1, slot 0x7925c) == i` ->
  `GRP_DrawImage(*(u32*)(baseImg (0x11c7b4, slot 0x792bc) + 0x18),
  CX-0xa0+0x12c, CY-0x2b+i*0x54, 0, [sp]=0)` (0x6964a).
- `drawCancelButton()` (0x60bdc).

Corrobora la fila diferida [G] de SUBSISTEMAS y fase0_save_load (layout
idéntico a newGameTouch/loadGameTouch: 3 slots 0x140x0x50 paso 0x54).
Globals nuevas usadas: saveDate 0x1109d0 (stride 0x14, 5 u32),
saveLevel 0x110a2c (s16), saveHeroId 0x110a28 (s8), MAP_NAME 0xbad9f
(stride 0x31), HERO_STR 0xb7e4c (stride 0x10).

## u298 (2026-12-16): saveOption @0x49914 (Ghidra 0x59914)

Trazado insn a insn con capstone (ELF crudo). 0xd0 de codigo
(0x49914-0x499e0) + literal pool 0x499e4-0x49a28 (17 palabras; los
"bl" basura que capstone muestra desde 0x499e2 SON el pool).

- Prologo push {r3-r7,lr} @0x49914; `movs r0,#0x64; blx 0x1acb0`
  @0x49916-8 (malloc 100, PLT malloc — contract_save.md L159);
  `r4 = *(0x499e4) + 0x49926` @0x4991c-22 (ancla GOT 0x79eb4; ADD
  rd,pc SIN alinear: pc = insn+4 = 0x49926); `r5 = *(0x7945c)`
  @0x4991e-24 (slot en anchor+0xfffff5a8, R_ARM_RELATIVE -> global
  0x1109c4); `*0x1109c4 = r0` @0x49928; `r6 = *(0x79460)` @0x49926-2a
  (anchor+0xfffff5ac -> 0x1109c8); `*0x1109c8 = 0` @0x4992c-e. Las
  celdas 0x1109c4/0x1109c8 SON el buffer y el cursor compartidos de
  TODAS las writeData* (GOT 0x7945c/0x79460).
- `r0 = *0x11c408 (slot 0x799d0, anchor+0xfffffb1c); bl 0x49470`
  @0x49930-6: writeDataInt del volumen bruto (docs/contract_audio.md).
- 8 writeDataBoolean @0x4993e-4a0 (bl 0x498ec), fuentes ldrb via
  slots: 0x799d4->0x11c418, 0x79348->0x10673e, 0x7934c->0x10673d,
  0x79350->0x10673c, 0x79354->0x106730, 0x799d8->0x10673b,
  0x793c8->0x11bbac, 0x79358->0x106739.
- 5 writeDataByte @0x4994c-a/0x499c2-8 (bl 0x49404), fuentes ldrsb
  via slots: 0x79330->0x106749, 0x79340->0x106746, 0x79344->0x10e99a,
  y el 4o @0x499a6-8e llama al getter @0x1d33c
  (`r0 = *(u8*)*(slot 0x7923c → global 0x1066ae)`; `lsls #0x18; asrs #0x18` @0x49940-4
  = no-op como byte) y el 5o es 0x799e0->0x106731 (ldrsb [r3,#0]
  @0x499c4-6).
- `r1 = *r5; r2 = *r6; r0 = 0x7cd69 ("option", rodata); bl 0x6c214`
  @0x499ce-d6: FILE_SaveNSData("option", buf, 17). El 3er arg es el
  CONTADOR de la celda (17 tras 4+8+5 writes), no un valor duro del
  codigo. RETORNO DESCARTADO @0x499da. `free(r7) bl 0x6bfc4`
  @0x499da-c; pop {r3-r7,pc} @0x499e0. SIN valor de retorno.
- Port: `save_save_option(SaveCtx*)` en save.c (u298); el caller fija
  s->buf/s->pos (= celdas compartidas); el getter es hook
  `get_opt_byte` (retorna *(u8*)*(slot 0x7923c → global 0x1066ae)); size paso a
  file_save_ns = 17 fijo (el binario escribe el contador, que aqui es
  constante). Golden: S25-S29 en tests/save_test.py (espejo Python
  independiente: int LE + quirk boolean ==1 + orden 8 bool / 5 byte
  con el 4o via getter).

## §9 — optionDataKey (0x2d660..0x2d7b0, 336 B) — teclado de la pantalla de opciones — u299 (CERRADO trazado 1:1, sin port)

`void optionDataKey(u8 *selIndex /*r0*/)` (capstone completo 0x2d660..0x2d7b0, pool 0x2d7b4..0x2d7da; hermano de optionDataTouch §6, mismo arg). Ancla GOT: lit @0x2d662 + `add r4,pc` @0x2d668 (pc = 0x2d66c sin alinear) → r4 = 0x79eb4.

- **Gate @0x2d66a-72**: `*(u8*)*(slot 0x79254) = *bKey (0x1066f8)`; si 0 → exit (sin tecla encolada, no consume).
- **keyCode @0x2d674-8**: `r3 = *(s32*)*(slot 0x79258) = *(int*)0x1066f4 = keyCode`.
- **Switch keyCode** (negativos via chains cmp, positivos 0x30/0x32/0x34/0x35/0x36/0x38 directos):
  - **−1 @0x2d6bc-8** (subir cursor): `*selIndex = (*selIndex == 0) ? 3 : *selIndex - 1`.
  - **−2 @0x2d6c8-8** (bajar cursor): `*selIndex = (*selIndex == 3) ? 0 : *selIndex + 1`.
  - **−5 @0x2d6da-702** (confirmar fila): `r0 = (s8)*selIndex; if (r0 > 3) exit`; jumptable uqi helper @0x6e990 (tabla 6 bytes en 0x2d6ea, lr = 0x2d6ea): idx 0→0x2d6ee, 1→0x2d6f2, 2→0x2d756 (`bl 0x6c124` = GL_IsPlaying? sin efecto visible — por confirmar semántica; sugerencia: play/stop de muestra), 3→0x2d77e, 4→0x2d766, 5→0x2d8aa (FUERA de la función: UB del binario con selIndex>4 — inaccesible con selIndex<=3; el port lo omite).
    - 0x2d6ee/0x2d6f2: toggle `*0x10673e` / `*0x10673d` (eors/strb @0x2d76e-76).
    - 0x2d766: toggle `*0x10673d` + `bl 0x58a20(0x1b, 0)` @0x2d7aa-c (play sfx 0x1b).
    - 0x2d77e: `setGameStatusGameMenu(7)` @0x29eac + `*selIndex = 2`.
  - **−0x10 @0x2d6f4-702** (cerrar): `r0 = (s8)*selIndex; if (r0 > 4) exit`; jumptable uqi (tabla 5 bytes en 0x2d702, lr = 0x2d702): idx 0→0x2d708, 1→0x2d71c, 2→0x2d720, 3→0x2d75c, 4→0x2d76c.
    - 0x2d708: toggle `*0x106749` + `bl 0x60c40` (0x1f4=500? r0 = 0x1f4 tras lsls: `movs r0,#0xfa; lsls #1` = 500 — vibración).
    - 0x2d71c: toggle `*0x10e99a`.
    - 0x2d720: toggle `*0x10673e`; si el resultado != 0 → leer `*0xbe2d6` (s8) y si == 9 usar `*(s16*)(0x110efe + *(0x11bba8)*0x24 + 0x12)` como arg; `bl 0x58a20(arg, 1)` @0x2d7ac (play sfx condicional).
    - 0x2d75c: toggle `*0x10673d` + `bl 0x58a20(0x1b, 0)` si el toggle dejó 1.
    - 0x2d76c: toggle `*0x106739`.
  - **0x30 @0x2d778-a6** (back/guardar): `r3 = *(int*)*(slot 0x793d0) = *0x106758`; == 1 → `setGameStatusGameMenu(7)` + `*selIndex = 2`; == 4 → `changeInGameMenu(7, 0)` @0x2cbb0 + `*(u8*)*(slot 0x793d4) = 1` (0x10ea41 = inGameStatus… por confirmar nombre); AMBOS casos caen en `bl 0x49914` (saveOption) @0x2d7a4 + `bl 0x58a20(0x1c, 0)` @0x2d7a8-c (play 0x1c)..keyCode fuera de la lista → exit @0x2d7b0.
- **Síntesis 1:1**: TODOS los toggles son `cell ^= 1` (eors r3,r1 / strb) sobre u8 de opciones (los MISMOS globals que saveOption u298 persiste: 0x10673e/0x10673d/0x106749/0x10e99a/0x106739/0x106730); la única escritura no-toggle es `*selIndex` (cursor) y el estado 0x10ea41; el back (0x30) SIEMPRE llama saveOption + play(0x1c) — coincide con optionsmenu.h L7 del port.
- Globales nuevas (slot → celda): 0x79254→0x1066f8 bKey, 0x79258→0x1066f4 keyCode, 0x793d4→0x10ea41 (estado), 0x79508→0xbe2d6 (s8), 0x79324→0x110efe (s16 entry ids), 0x79322→0x11bba8 (idx), 0x793d0→0x106758 (mode==2 en soundq u297), 0x796f0→0x10ea3e. Las celdas de opciones ya catalogadas en u298.
- Port: NO portado en esta unidad (la capa optionsmenu.c del port ya cubre la semántica con sustituciones documentadas); trazado queda CERRADO y citado para auditoría. Los toggles mapean 1:1 a Settings del port (vibration/minimap/music/sfx).

## u423 (2026-12-16): loadOption @0x4f0d4 insn a insn + CORRECCION de saveOption u298 + transición de pantallas

### CORRECCION honesta de u298 (estilo u-BM5.58)

Re-trazado de saveOption @0x49914 resolviendo CADA slot contra su addend
R_ARM_RELATIVE (oraculo tools/save_u423_audit.py) revela que el port
u298 tenia la serializacion MAL:

1. **Orden**: el asm esta INTERCALADO bool/byte, no agrupado. Real:
   wrInt(vol 0x11c408) @0x49936; wrBool(0x11c418) @0x49940; wrByte
   (0x106749) @0x4994c; wrByte(0x106746) @0x49958; wrByte(0x10e99a)
   @0x49964; wrBool(0x10673e) @0x4996e; wrBool(0x10673d) @0x49978;
   wrBool(0x10673c) @0x49982; **wrByte(0x106730)** @0x4998e (ldrsb, NO
   bool como decia u298); wrBool(0x10673b) @0x49998; wrBool(0x10673a)
   @0x499a2; getRegistExperience @0x1d33c @0x499a6 + wrBool(ret)
   @0x499aa; wrBool(0x11bbac) @0x499b4; wrBool(0x106739) @0x499be;
   wrByte(0x106731) @0x499ca.
2. **Campo ausente**: *0x10673A (bool, slot 0x79354) no existia en el
   SaveCtx u298; u298 tenia los slots desplazados una posicion desde
   0x106746 (mapeo correcto: 0x79330→0x106749, 0x79338→0x106746,
   0x79340→0x10e99a, 0x79344→0x10673e, 0x79348→0x10673d, 0x7934c→
   0x10673c, 0x79350→0x106730, 0x799d8→0x10673b, 0x79354→0x10673a,
   0x793c8→0x11bbac, 0x79358→0x106739, 0x799dc→0x106731).
3. **Tamano**: el bloque es de **18 bytes** (4 + 9 bool + 5 byte; el
   getter es UNO de los 9 bools), no 17. FILE_SaveNSData @0x499d6 lleva
   r2 = *0x1109c8 = 18; r0 = *(slot 0x799e0) = 0x7cd69 = "option\0".
4. **Getter**: el hook del 12o campo es getRegistExperience @0x1d33c
   (ldrb de *(slot 0x7923c → global 0x1066ae)), NO un "opt byte" del
   slot 0x7923a como decia el comentario u298. El setter espejo es
   setRegistExperience @0x1d32c (strb sobre el mismo slot).
5. El golden u298 (save_test.py S25-S29 + espejo Python) REPLICABA los
   mismos errores (orden agrupado, 17 bytes, sin 0x10673a): validaba el
   port contra un espejo equivocado. Reescrito completo (S25-S34).

Port corregido: save.c `save_save_option` (orden 1:1, 18 bytes, hook
`regist_experience_get`) + save.h con la tabla slot→global verificada.

### loadOption @0x4f0d4 (304 B dynsym: código 0x4f0d4..0x4f1bc + pool de literales) — trazado insn a insn

- Prologo @0x4f0d4-c0: push {r3-r7,lr}; r4 = lit@0x4f1bc (0x2add4) +
  pc = **0x79eb4** (misma tabla GOT que saveOption); r7 = *(slot
  0x793e0 → global 0x10674a) = puntero al nombre del fichero.
- **MC_fsIsExist(r7, 1) @0x4f0e2** (bl 0x6c00e): retorna 0 <=> existe.
- **Rama NO existe (fsIsExist != 0) → b @0x4f1b6: bl saveOption
  @0x49914** = DEFAULTS (se persisten los valores ya instalados en los
  globals por el arranque) y return.
- Rama existe @0x4f0ea-f6: malloc(100) (blx 0x1acb0) + memset(buf,0,
  100) (blx 0x1ad10); *0x1109c4 = buf @0x4f102 (slot 0x7945c),
  *0x1109c8 = 0 @0x4f108 (slot 0x79460) — MISMAS celdas compartidas
  buf/pos de writeData*/readData*; FILE_LoadNSData(r7, buf) @0x4f10a
  (bl 0x6c220).
- Lectura en el MISMO orden que saveOption escribe (espejo exacto;
  cada destino con su slot verificado):
  | # | insn ELF | readData* | destino (slot → global) |
  |---|---|---|---|
  | 1 | 0x4f10e | rdInt 0x49a94 | 0x799d0 → **0x11c408** (volumen) |
  | 2 | 0x4f118 | rdBool 0x49c38 | 0x799d4 → **0x11c418** |
  | — | 0x4f122 | **bl soundSetting 0x58948** (SIEMPRE) | — |
  | 3 | 0x4f126 | rdByte 0x49a2c | 0x79330 → **0x106749** |
  | 4 | 0x4f130 | rdByte | 0x79338 → **0x106746**; si > 0 @0x4f13a-e → bl **setGameSpeed 0x4f0a0** |
  | 5 | 0x4f142 | rdByte | 0x79340 → **0x10e99a** |
  | 6 | 0x4f14c | rdBool | 0x79344 → **0x10673e** |
  | 7 | 0x4f156 | rdBool | 0x79348 → **0x10673d** |
  | 8 | 0x4f160 | rdBool | 0x7934c → **0x10673c** |
  | 9 | 0x4f16a | rdByte | 0x79350 → **0x106730** |
  | 10 | 0x4f174 | rdBool | 0x799d8 → **0x10673b** |
  | 11 | 0x4f17e | rdBool | 0x79354 → **0x10673a** |
  | 12 | 0x4f188 | rdBool DESCARTADO | r0 → bl **setRegistExperience 0x1d32c** @0x4f18c (strb sobre *(0x7923c → 0x1066ae)) |
  | 13 | 0x4f190 | rdBool | 0x793c8 → **0x11bbac** |
  | 14 | 0x4f19a | rdBool | 0x79358 → **0x106739** |
  | 15 | 0x4f1a4 | rdByte | 0x799dc → **0x106731** |
- Epilogo @0x4f1ae-ba: MC_knlFree(buf) (bl 0x6bfc4); pop.
- Total leido: 18 bytes, pos final = 18.

### setGameSpeed @0x4f0a0 (52 B) — llamado solo si 0x106746 > 0

- subs r0,#1 @0x4f0a2; cmp #4; bhi default (sin escritura) @0x4f0a6.
- r3 = *(slot 0x7933c → global **0x106744**) via lit 0x2a28e @0x4f0d0 +
  pc 0x4f0ae.
- switch **uqi** (helper 0x6e990, regla u421 target = lr + 2*tabla, lr
  = 0x4f0b2, tabla @0x4f0b2 = {0x0b,0x09,0x07,0x05,0x03}): v=1→0x4f0c8
  (movs r2,#0x46=70); v=2→0x4f0c4 (0x37=55); v=3→0x4f0c0 (0x28=40);
  v=4→0x4f0bc (0x19=25); v=5→0x4f0b8 (0x0a=10).
- strh r2,[r3] @0x4f0ca: escribe el delay de frame (s16) en *0x106744.

### soundSetting @0x58948 (resumen; audio detallado en contract_audio)

Lee el volumen guardado (*slot → int) y un flag de mudo; si vol > 0:
levanta el flag de sonido, elige puntero BGM/SFX segun otro byte, y
recomputa el volumen efectivo: r5 = (100 / X) * vol (blx 0x6e9b8) con
clamp <= 100 @0x58982-8a, escrito en *(slot → int de volumen BGM).

### Transición de pantallas (quién llama a loadOption)

Unicos bl a 0x4f0d4 en .text:
- **startGameInit @0x22934** (dynsym 0x22935, 204 B), bl @0x2298c
  (última llamada antes del despacho): tras loadOption lee
  `ldrb r0,[r5]` (byte instalado al inicio de la fn via slot GOT),
  `cmp #1; beq; movs r0,#4` → **setGameStatusGameMenu(r0)** @0x22998
  (bl 0x29eac): estado 1 si el byte == 1, estado 4 si no. O sea: el
  arranque carga opciones y despacha el MENÚ (o pantalla alternativa).
- **updateLoad @0x22b90** (dynsym 0x22b91, 380 B), bl @0x22c26 en la
  rama loadType==0 paso 3 (el golden bootload_test.py la documenta como
  world_setup): loadOption **+ bl loadList @0x49acc** @0x22c2a → tail
  común paso += 1 @0x22cc8. Es la recarga de opciones durante la
  pantalla de carga tipo 0.
- initFunction @0x225d1 llama setRegistExperience @0x22780 (init del
  regist a 0).

### Oráculo y suite

- tools/save_u423_audit.py: TODO CONFORME (insn clave de ambas fns, 8
  targets bl decodificados, 20 slots GOT con tipo+addend R_ARM_RELATIVE,
  tabla uqi de setGameSpeed con targets y movs, simetría save/load).
- tests/save_test.py: 364 checks OK (S25-S29 reescritos al orden real +
  S30 load existe + S31/S32 guard setGameSpeed 0/negativo + S33 rama
  defaults + S34 round-trip save→file→load→optget).
- save_checkfile/datakey/joypad/list/lzma/packet/readdata/recovery/
  wlong tests: OK (9/9). boot* tests: requieren paperdoll (raylib), no
  compilable en este sandbox (limitación de entorno, preexistente).
