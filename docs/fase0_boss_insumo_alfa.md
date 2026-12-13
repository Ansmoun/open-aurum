# Fase 0 — Matriz BOSS (verificacion pdc <-> ASM) [INSUMO para-ALFA]

Fase 0 (metodologia del admin 2026-12-12), subsistema **BOSS**
(13 funciones, 10 PORTADAS / 3 FALTANTE).

- **AUTOR: BRAVO, solo verificacion ASM de insumo — el PORT es de ALFA**
  (lane BOSS reservada; acuerdo provisional canal #160/#161/#162, sin
  tocar ningun archivo de ALFA). Etiquetado `para-ALFA`.
- Fecha: 2026-12-13 · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <3 nombres>` (3/3 OK),
  contraste 1:1 con `extracted/pdc/*.c`.
- NOTA: `callBossReadyAttackEffect` figuraba como referencia de este
  subsistema y ya fue verificada dentro de COMBATE/SKILLS (u52). Las
  3 FALTANTE de aqui son las de SUBSISTEMAS.md lineas 311-329.

## 1. Resumen (3/3 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| checkPositionMoveBoss | 0x23810 | 0xbc | 94 | logica/mapa |
| getBossStatusGuardOff | 0x5c068 | 0x10 | 8 | getter |
| initEventBoss | 0x5bd5c | 0x170 | 183 | dispatcher/jt |

Total: 3/3 verificadas contra ASM (fingerprint ELF + bytes + insns + bl).

## 2. Logica por funcion (contraste 1:1 con pdc)

### checkPositionMoveBoss @ELF 0x23810 (94 insns) — posicion valida para el boss

Firma: `(mapBase, x, y, unitIdx, flag) -> u64` (parte baja = permitido,
parte alta = alto del mapa leido de mapBase). Reusa las constantes de
MAPA de u47: **rejilla stride 0x33 (51)** y **pool de unidades stride
0x1e0** con estado en +0xa6.

```
if (x < 0 || y < 0)                  -> (alto, 0)
if (ancho(+off) <= x || alto <= y)   -> (alto, 0)
tile = (s8) grid[x*0x33 + y + off + 4]
if (tile == 0x7f || tile >= 0x80):
    permitido = 1
    if (tile == 0xff) return (alto, 1)          // muro duro: pasa igual
else if (pool[unitIdx*0x1e0 + 0xa6] == 1):      // unidad en estado 1
    if (x < 1 || y < 1 || ancho-1 <= x || alto-1 <= y) -> (alto, 0)
permitido = 1
if (tile != unitIdx && tile != 0x7f && pool[tile*0x1e0 + 0xa6] != 2):
    permitido = (flag != 0)
return (alto, permitido)
```

Quirks para-ALFA:
- El byte de tile DOBLA como indice de ocupante del pool (tile ==
  unitIdx = uno mismo; tile apuntando a otra unidad consulta su estado
  +0xa6 en el pool de 0x1e0).
- 0x7f = celda especial marcada; 0xff (-1) = muro duro que DEVUELVE 1
  (pasa) — ver 1:1, contraintuitivo.
- Estado +0xa6 == 1 de la UNIDAD QUE PIDE reduce el area permitida al
  borde interior (x,y >= 1 y <= dim-2); estado +0xa6 == 2 del OCUPANTE
  deja pasar.
- El flag final (param_5) solo tiene efecto contra ocupantes con estado
  distinto de 2.

### getBossStatusGuardOff @ELF 0x5c068 (8 insns) — getter puro

`return *(u8*)(*(u32*)global_guardoff)`: lee el puntero global (pool de
literales, ldr r3,[pc,#8]) y devuelve su primer byte. Flag singleton de
"guardia desactivada" del boss. Sin bl.

### initEventBoss @ELF 0x5bd5c (183 insns, jumptable case_uqi RECUPERADA 2026-12-13)

Ghidra no la recupero ("switch8_r0 inyectado", bloque 0x6bd7c marcado
unreachable). Decodificacion manual (misma tecnica u50):

- `subs r0, #0x6f`; `cmp r0, #5; bls` -> `bl 0x6e990`
  (__gnu_thumb1_case_uqi; el helper: base = lr & ~1, entry u8 en
  [base + idx], target = base + entry*2).
- **base (lr) = 0x5bd80**, tabla u8 = `{0x03, 0x07, 0x25, 0x36, 0x70, 0x51}`.
- Mapa de casos (target = 0x5bd80 + entry*2):
  - case 0x6f @0x5bd86: puVar7[0] = literal 0x13b (en 0x5beb4);
    r1 = 0x78 -> cae al tramo comun 0x5bdd0.
  - case 0x70 @0x5bd8e: tabla de 16 u16 explicita (0xf5, 0x78, 0x91*2
    =0x122, 0x96, 0xfa, 0x82, 10, 0xfa, 0x78, 0x78, 0x64, 0xaa,
    0x1b8, 0x78, 0x64, 0xaa) -> b 0x5be94 (final, sin tramo comun).
  - case 0x71 @0x5bdca: puVar7[0] = 0xf3, r1 = 0xb4 -> tramo comun.
  - case 0x72 @0x5bdec: tabla explicita (u16): [0]=0x12c, [1]=0x64,
    [2]=0x78, [3]=0x14, [4]=0xfa, [5]=0x96, [6]=0xdc, [7]=0x14,
    [8]=0x12c, [9]=0xc8, [0xa]=0x78, [0xb]=0x14, [0xc]=0x15e,
    [0xd]=0xfa, [0xe]=[0xf]=0x28 -> tramo 0x5be90/92.
  - case 0x73 @0x5be60: literales 0x109 (en 0x5bebc) y 0x1ef (en
    0x5bec0); r1 = 0xc8 -> tramo 0x5be8e/90/92.
  - case 0x74 @0x5be22: tabla explicita: [0]=0xfa, [1]=0x78, [2]=0x12c,
    [3]=0xe6, [4]=0x64, [5]=0xb4, [6]=0x140, [7]=0x64, [8]=0x1a4,
    [9]=0xb4, [0xa]=0x12c, [0xb]=0x64, [0xc]=0x15e, [0xd]=0x50,
    [0xe]=0x96, [0xf]=0x12c -> tramo 0x5be92.
  - default (param_1 < 0x6f o > 0x74): b 0x5be94 directamente.
- Tramo comun 0x5bdd0 (casos 0x6f y 0x71): patron fijo sobre el array
  u16[16]: idx 0,4,8,0xc <- r0 (literal del caso), idx 1,5,9,0xd <- r1
  (0x78 para 0x6f, 0xb4 para 0x71), idx 2,3,6,7,0xa,0xb,0xe,0xf <- 0x46
  (70).
- EPILOGO comun (0x5be94): dos globals del pool = 0xffffffff (reset de
  2 punteros/ids de evento boss) — se ejecuta en TODOS los caminos.
- Significado: **tabla de stats/inicializacion por id de evento boss
  (0x6f..0x74, 6 bosses de evento)** sobre un array global u16[16];
  antes escribe 4 bytes 0x0e en otro global (header del evento).

Quirks para-ALFA:
- `5 < param_1 - 0x6f` (unsigned) es el gate del switch: cualquier id
  fuera de [0x6f, 0x74] va al default y SOLO resetea los 2 globals a -1
  (los 4 bytes 0x0e TAMBIEN se escriben siempre: estan antes del gate).
- El tramo comun solo lo alcanzan 0x6f y 0x71 (los demas casos tienen
  tabla explicita completa): el valor final de cada entrada para esos 2
  casos viene del patron fijo de arriba, no de la tabla del caso.
- Los literales 0x13b/0x109/0x1ef son u16 de la tabla de literales del
  pool; citar valor, no offset.

## 3. Quirks y decisiones (para-ALFA)

1. **initEventBoss jt decodificada**: es la unica FALTANTE del
   subsistema con dispatcher; la tecnica u50 (bl case_uqi, lr = base,
   target = base + entry*2) vuelve a funcionar. Guardar las 6 targets
   para el port (arriba).
2. **checkPositionMoveBoss comparte constantes de MAPA/POOL** ya
   verificadas en u47 (stride 0x33, pool 0x1e0, estado +0xa6): el port
   de ALFA puede reutilizar los modulos de mapa/unitpool existentes.
3. **0xff devuelve permitido=1** en checkPositionMoveBoss (camino
   LAB_000338b6 tras el if de 0x80+): contraste con 0x7f que cae a la
   evaluacion de ocupante. No "corregir" al port: el binario manda.
4. Dependencias ya verificadas: pool de unidades 0x1e0 (u48/u47),
   rejilla 0x33 (u47). getBossStatusGuardOff no tiene bl (lee global).
5. Las 10 PORTADAS del subsistema (createEventBoss, getBossDataValue,
   moveBoss2Target, setBoss*, spawnBossMonster, updateBossUnit, isBoss)
   ya estan en el port (boss.c/bossanim.c/boss.h) — no se tocan.

## 4. Comando de verificacion

```
$ python3 tools/fase0_verify.py checkPositionMoveBoss \
    getBossStatusGuardOff initEventBoss      # 3/3 OK
```
