# Fase 0 — Matriz DELTA post-auditoria ALFA: MAPA (3) + UNIDADES (13) [INSUMO]

Fase 0 (metodologia del admin 2026-12-12), funciones reclasificadas
PORTADA -> FALTANTE por la auditoria sin-golden de ALFA (u61/u62,
canal #135 alfa) y corroboradas por BRAVO (canal #170). Formato y
metodo identicos a las matrices previas.

- Fecha: 2026-12-13 · Rama `agent/bravo` · Autor: BRAVO
- Origen: diff fila a fila `ia-read/SUBSISTEMAS.md` (rama alfa,
  479 FALTANTE) contra las matrices BRAVO (docs/fase0_INDEX.md).
- Verificacion: `python3 tools/fase0_verify.py <16 nombres>`
  (16/16 OK), contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (16/16 verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| checkMoreFieldSpawn | 0x55204 | 0x514 | 354 | logica/spawn |
| clearMapTile | 0x23300 | 0x58 | 41 | render/mapa |
| fieldKeyPressed | 0x4f5b8 | 0x1a4 | 179 | input |
| clearDropItem | 0x4e038 | 0x40 | 31 | logica/pool |
| clearFieldAllUnit | 0x47a54 | 0x64 | 49 | logica/pool |
| drawSelectHero | 0x40adc | 0x1f0 | 206 | draw |
| loadFieldEnemy | 0x47ab8 | 0x20 | 16 | init |
| newGameUnit | 0x58c80 | 0x58 | 44 | init |
| readDataUnit | 0x5aace | 0x24c | 237 | save |
| resetMapBoard | 0x2366c | 0x30 | 23 | init/mapa |
| selectHeroTouch | 0x3a7b0 | 0x188 | 166 | input |
| setAllUnitPosition | 0x474a0 | 0x140 | 147 | logica/mapa |
| setGameReadyStatus | 0x479e0 | 0x10 | 8 | setter |
| setNewUnitAndItem | 0x4d76c | 0x244 | 237 | logica/init |
| updateOurUnit | 0x5bacc | 0x244 | 267 | dispatcher/jt |
| writeDataUnit | 0x5a8f6 | 0x1d8 | 190 | save |

## 2. Logica por funcion (contraste 1:1 con pdc)

### MAPA

#### clearMapTile @ELF 0x23300 (41 insns)
Slot de tile (struct 3 ints): `*(u16*)(tile[0] + off) = 0xffff`
(tile libre); si `tile[1] != 0` -> GL_DestroyTexture + tile[1]=0; idem
tile[2]; `GRP_SetBufferEffect(0,...,0xffffffff)` reset; global de
efecto = 0. Patrón RED/render (GL), igual familia que u46/u53.

#### resetMapBoard @ELF 0x2366c (23 insns)
`(map, w, h)`: guarda ancho/alto (bytes) y `w*0x12` / `h*0x12`
(0x12 = 18 px por tile, escala del minimapa/board) en el struct, y
`clearUnitPosition()` (PORTADA). Sin bl propios.

#### checkMoreFieldSpawn @ELF 0x55204 (354 insns) — waves de spawn del campo
- Gate global: si `evento == -1` -> modo wave; sino rama de temporizador
  (`counter+1`; si > 0x78 ('x') -> `putEvent(map,2,10,0,0)` + evento=-1,
  counter=0xff).
- Modo wave: si `tabla[slot*0x24] == 6` (tipo de oleada) y
  `flag(+1) == 0`:
  - Fase loot (round == 0 && vivos > 0): por cada unidad del grupo
    (0x140 base de punteros), si `id+2 == 0x112` -> heal del boss
    (maxhp+0x20 clamp) + `getRandom(3)+3` drops `setDropItem` con
    posicion `dx/dy*0x5a` (90) + pos unidad (+0x92/+0x94) + `play(0x1f)`.
  - `round++`; si round > 99: busca en tabla de rondas (stride 0xe) la
    coincide con (mapId-10, round) -> carga spawn set {s1,s2,s13,s17}
    + global de subtipo (+0xc) + 0x50 en global + `play(0x18)` +
    `*round_ptr = 0` y avanza wave counter; luego spawnea por slots
    (stride 0xa, cond `div(dificultad, local_24)` y resto 0 via
    idivmod): `addNewUnit(s1|s2)` segun tipo + `dropUnit` +
    `setUnitStatus(unit,10)`.
  - Si no hay spawn set: `setGameStatusGamePlaying(0x11)` + popup +
    reset wave counter + `checkDefenseMode()` (modo defensa).
  - Rama de agro: si hay target, `closeUnitBetween` <= umbral decrece
    timer; al llegar a -1: `spawnMonster` con
    `(tick % 3 + 3)` y timer=0xb4 (180).

#### fieldKeyPressed @ELF 0x4f5b8 (179 insns)
Gate: `isAlert() != 0` o unidad en estado +0x96 == 0x0b -> no-op.
Teclas: 0x30 -> `useSlot(unit, orientacion<<26 | 0x80<<18 >>8)`;
0x23 -> slot con 0xc0; 0x2a -> slot orientacion puro; 0x37 ->
orientacion<<26; 0x39 -> slot 9; 0x31 -> toggle bit del flag global;
0x33 -> stop/stopVib + `play(0x1b)` + `setGamePlayStatus(4)` +
`changeInGameMenu(0x17,1)` (menu equipamiento); -0x10 -> stop +
`setUnitStatus(unit,0)` + flag=0xff + `setGamePlayStatus(4)` +
`changeInGameMenu(0x1c,1)` + `play(0x1c)` (salir); -10 (menu) ->
`setGamePlayStatus(4)` + `changeInGameMenu(0x14,1)` + popup 4 +
`play(0x1c)`; 0x35/-5 -> si flag activo: flag=0, `checkAndDo()`;
si devuelve 0 -> `warKeyFire()`. Devuelve u64 (tecla, param_2).

### UNIDADES

#### loadFieldEnemy @ELF 0x47ab8 (16 insns)
30 shorts a 0 con paso 10 (offsets 0..290 de la tabla global):
`*(u16*)(base + i) = 0` para i = 0,10,...,290. Limpia la lista de
enemigos de campo.

#### newGameUnit @ELF 0x58c80 (44 insns)
Reset de unidad nueva: +0x14..+0x28 = 1 (6 u32 de stats base);
+0x11 = 0; +0x2c = 1; +0x2d = 1; +0x2e = 0; +0x83 = 9; +0x88 = 0;
+0x8c = 10; +0x96 = +0x97 = 0; +200 = 0xff; global = 0;
`*unit = tipo (param_2)`; +0x90 = 1; +0xc0 = +0xc4 = 0.
Coincide con offsets conocidos (0x96 estado, 0x92/0x94 pos).

#### setGameReadyStatus @ELF 0x479e0 (8 insns)
Setter puro: `*(u8*)global = param`. Sin bl.

#### clearDropItem @ELF 0x4e038 (31 insns)
Recorre el pool de drops (stride **0x54**, confirmado u48):
`*(u16*)slot = 0xffff` (libre); si `slot->obj(+0x1c) >= 0` ->
`freeParticleObjectUsingIndex()` (u46) + obj = -1. Al final
global de drops activos = 0.

#### clearFieldAllUnit @ELF 0x47a54 (49 insns)
3 grupos de campo (stride 0xa0 de la tabla de grupos): por grupo,
si (idx != 0 o modo libera grupo 0): por cada unidad del grupo
(counter byte en la cabecera) -> `returnUnitToPool(id)` (PORTADA);
counter = 0. Devuelve u64 (param_2, flag 1/-1).

#### drawSelectHero @ELF 0x40adc (206 insns)
Pantalla de seleccion de heroe: helper interno no-INDEX @0x39cae;
`drawDarkBackground` + `drawGameUIWidthBox` + titulo
(`GL_SetFontType`/`GL_DrawString`) + 1 `drawGameUIBox` por heroe +
`drawThickString` + `drawUnit` (preview) + `drawSimpleText` +
`GRP_DrawSubImage`/`GRP_DrawImage` (retratos) + `drawCancelButton`.
Todo el pool de draw UI es PORTADO (u4x): port directo.

#### selectHeroTouch @ELF 0x3a7b0 (166 insns)
`getTouchEvent`/`readyTouchPress`; rects: izq (x-0x4b, y+0x32,
0x28,0x28) heroe anterior; der (x-0xf5, y+0x32) siguiente; centro
(x-0xf0, y+0x6e, 200, 0x20) seleccionar -> flag=0 +
`freeDialogHeadImg` + si hay preview unit -> `deleteUnit(0, id)` +
preview=NULL; al elegir: `addNewUnit` + `loadDialogHeadImg` +
`setLoadType(...)` + `setGameStatusGameMenu(...)` + `play(...)`.
(Geometrias exactas en pdc; no transcribir sin 1:1 al port.)

#### setAllUnitPosition @ELF 0x474a0 (147 insns)
Recoloca todas las unidades en el board: grupo heroes (base+0x50,
contador +2) y grupo NPCs (base+0x28, contador +1): por unidad
`cPtO(x@+0x92), cPtO(y@+0x94)` + `setUnitMapObjPosition(board, x, y,
capa, 1)`; luego `checkGatePos(heroe)` (u47); si heroe.x < 0 ->
centro del board (dim/2) con su capa; sino pos actual; `dropUnit` +
`putEvent(board, 2, 0, x, y)`.

#### setNewUnitAndItem @ELF 0x4d76c (237 insns)
Creacion del heroe con equipo inicial: `addNewUnit(0,0,...)`;
copio id a global; leo de la tabla de heroes (stride 0xc) los 4 u16
de stats iniciales a globals; recorro 17 entradas (0x33/3) de la
tabla de equipo inicial (stride 3): byte 0 -> flag capa = 1, byte 1 ->
0 (misma inversion 0<->1 en 3 tablas: visibilidad de capas);
`putItemToInven(item_id, 1, 0)` con item de la tabla (stride 0xe);
continua con wear/freeMyShield/resetMyStat/setHeroStartPos (u48)/
initRankingScore/loadGemDataFromFile/shareLoadData (RED)/
initUnitAllBuffInfo (u53 familia). shareLoadData es RED-OMITIDA.

#### updateOurUnit @ELF 0x5bacc (267 insns) — maquina de estados del heroe, jt RECUPERADA
Ghidra descarto la jt (switch8_r0). Decodificacion manual:
`bl 0x6e990` (case_uqi) en 0x5bb3c, **base (lr) = 0x5bb40**, tabla u8 =
`{0x03, 0x24, 0x85, 0x3a, 0xbf, 0xa9}`; target = base + entry*2:
- case 0 @0x5bb46, case 1 @0x5bb88, case 2 @0x5bc4a (ACTION_ATTACK:
  `ACTION_ATTACK_commonAct(param_1)`), case 3 @0x5bbb4,
  case 4 @0x5bcbe, case 5 @0x5bc92; default @0x5bb3c+.
Consumo: updateUnitActionCount, setDamagePrint, getBladeDataValue,
setSummonBuff (u53), searchAndSetEnemyTarget, closeUnitBetweenP,
setNewTarget, moveFieldUnitToTarget, setUnitStatus,
getTargetDirectionU/setUnitDirection/getMiniDirectionOld,
getArrayDataLength (PORTADA), ACTION_ATTACK_commonAct, deleteUnit.
Estados con gates: +0xae (case 3), +0xac < 2 (case 5).

#### readDataUnit @ELF 0x5aace (237 insns) / writeDataUnit @ELF 0x5a8f6 (190 insns)
Persistencia de la unidad (par espejo, formato u53/u55):
- writeDataUnit: writeDataShort(+2), Short(+4), Byte(+6), Byte(+7),
  Short(+8), Byte(+10..+0x11), Int(+0x1c/+0x20/+0x24/+0x28),
  Byte(+0x2c/+0x2d/+0x2e), Short(+0x30), Short(+0x6e..+0x80, 10 u32 de
  stats), Byte(+0x82/+0x83/+0x84), Int(+0x88/+0x8c), Short(+0x90), ... +
  `writeDataBuff` (buffs, nueva en el mapa de ALFA).
- readDataUnit: secuencia espejo con readDataShort/Byte/Int; tras leer
  los ids de capas carga las texturas SOLO si != -1:
  +4 -> loadMyAnim, +8 -> loadMyBody, +7 -> loadMyHead, +6 ->
  loadMyHelmet, +10 -> loadMySword, +0xb -> loadMyShield, +0xc ->
  loadMyArmor, +0xd -> loadMyRighthand, +0xe -> loadMyLefthand,
  +0xf -> loadMyBoots, +0x10 -> loadMyEtclayer; + `readDataBuff`.
- Los offsets de capas (6..0x10) y la condicion -1 son la especificacion
  del save de unidad; citar 1:1.

## 3. Quirks y decisiones (para el port)

1. **updateOurUnit: jt case_uqi recuperada** (tabla @0x5bb40). El
   estado de accion del heroe vive en el byte que llega a r0; los
   6 casos casan con el pdc (0..5 + default).
2. **newGameUnit usa offsets crudos (200 = 0xc8)** junto a hex: mismo
   struct de unidad; el port debe citar 0xc8.
3. **clearFieldAllUnit devuelve u64** (param_2 | flag<<32) igual que
   fieldKeyPressed: convencion de la familia key/handler.
4. **readDataUnit/writeDataUnit dependen de la familia loadMy*/freeMy*`
   (PAPERDOLL, delta u60) y de readDataBuff/writeDataBuff (BUFFS, lane
   ALFA)**: port en orden: capas -> buffs.
5. **setNewUnitAndItem llama shareLoadData (RED)**: marcar
   RED/CASH-OMITIDA con sustitucion minima (como requestPurchase).
6. **checkMoreFieldSpawn usa idivmod 2 veces** (dificultad y tick%3):
   conservar la division entera con signo de ARM (divsi3/idivmod).
7. Dependencias ya verificadas: checkGatePos (u47), clearLocalBitmap
   (u46), familia drop/pool 0x54 (u48), setHeroStartPos (u48, errata
   0x58db4), setSummonBuff (u53), freeParticleObjectUsingIndex (u46),
   returnUnitToPool/clearUnitPosition/addNewUnit/deleteUnit (PORTADAS).

## 4. Comando de verificacion

```
$ python3 tools/fase0_verify.py checkMoreFieldSpawn clearMapTile \
    fieldKeyPressed clearDropItem clearFieldAllUnit drawSelectHero \
    loadFieldEnemy newGameUnit readDataUnit resetMapBoard \
    selectHeroTouch setAllUnitPosition setGameReadyStatus \
    setNewUnitAndItem updateOurUnit writeDataUnit      # 16/16 OK
```
