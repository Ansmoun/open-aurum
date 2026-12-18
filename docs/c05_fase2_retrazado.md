# c05_fase2_retrazado.md — [C05] Fase 2: re-trazado de fidelidad (lane ALFA)

Instrucción [C05] (ordenes/open-aurum/canal-2026-12-15.md, aprobada por el
admin 2026-12-15): ninguna PORTADA es definitiva sin (a) trazado
insn-a-insn con direcciones ELF o (b) golden espejo independiente. Cola
del bloque 1 (adaptaciones front-end de rayapp.c): drawSelectHero,
selectHeroTouch, setAllUnitPosition, updateOurUnit,
checkDialogHeadAndEmoticon.

## §1 drawSelectHero + selectHeroTouch + selectWeaponKey (u274)

Estado del par draw/touch: ya trazado 1:1 en contract_unidades §11/§12
(u188). Esta unidad cierra el hueco [C05] que quedaba: la ADAPTACIÓN del
port (`port/src/selecthero.c` + el bloque APP_SELECT_HERO de
`port/src/rayapp.c`) contra ese contrato, con golden propio.

### 1.1 Golden espejo (regla (b) de [C05])

- `tests/selecthero_golden.c` + `tests/selecthero_test.py`: 146 checks
  VERDE. El espejo se calcula desde el ELF, no desde el C del port.
- selectWeaponKey @ELF 0x3a938..0x3aa4a (304 B, dynsym, pool 0x3aa4c)
  trazado insn-a-insn para el golden (nuevo, no estaba en §11/§12):
  - Gate 0x3a940-8: byte *(u8*)*(GOT [r4+r3]) == 0 -> return sin actuar
    (gate de "tecla disponible" del motor; en el port vive en el caller:
    rayapp solo llama selecthero_key con tecla pulsada — adaptación
    estructural del front-end, sin efecto semántico).
  - Switch (cmp/adds encadenados 0x3a94e..0x3a97c): key -3/0x34 -> izq
    (idx==0 -> 2, si no idx-1); -4/0x36 -> der (idx==2 -> 0, si no
    idx+1); -5/0x35 -> confirm; -0x10/0x30 -> cancel; resto -> return.
  - Bloque común de flechas 0x3a9a0-e0: selectHeroIdx Y dialogImgNumber
    = nuevo idx (DOBLE strb @0x3a9a2/a6, dos slots GOT distintos),
    loadDialogHeadImg 0x4a0b8, deleteUnit(0, preview) + *tmpHeroUnit=0,
    addNewUnit(6*idx, 0) 0x46df8, unit[+0xc9]=unit[+0x82]=0. En el port
    esto es SELH_CHANGED -> rayapp regenera el paperdoll cacheado
    (adaptación: sin sistema de unidades vivo en el menú; equivalencia
    visual por A/B, hypothesis ya anotada en §11).
  - Confirm 0x3a9e2-18: dialogImgNumber=0 + freeDialogHeadImg 0x4a09c +
    deleteUnit preview + selectUnitId=(u8)selectHeroIdx + setLoadType(1)
    0x22884 + play(0x1b, 0) 0x58a20. Port: SELH_CONFIRM + play(0x1b);
    selectUnitId/setLoadType quedan implícitos en el puente
    world_setup(sel*6) de rayapp.c (desviación CONSCIENTE ya documentada
    in-situ: "puente provisional hasta portar la carga", fallo #10).
  - Cancel 0x3aa1a-46: dialogImgNumber=0 + freeDialogHeadImg +
    deleteUnit preview + setGameStatusGameMenu(8) 0x29eac +
    play(0x1c, 0). Port: SELH_CANCEL + play(0x1c); el destino estado 8
    (selección de slot, drawNewGame @0x4af70 sin port) cae a título en
    el port (documentado in-situ, fallo #10).
- selectHeroTouch §11: los 4 rects del port coinciden valor a valor
  (der W-0x4b/CY+0x32/0x28/0x28; izq W-0xf5/idem; confirm W-0xf0/
  CY+0x6e/0xc8/0x20 SIN sfx; cancel W-0x1f/0/0x1f/0x1f CON play(0x1c);
  el QUIRK y=0 del cancel replicado). closePointToRect @0x22fac
  re-verificada insn-a-insn: x<=px<=x+w && y<=py<=y+h para coordenadas
  no negativas (cmp/bgt x2 + carry adcs @0x22fc4..cc, u8 @0x22fce..d0) —
  el helper del port coincide.

### 1.2 Auditoría del paint (selecthero_paint vs §12)

Los 12 puntos de §12 están en el port, coordenada a coordenada:
retrato (0, SCRHEIGHT, align 6), drawDarkBackground, caja título
(0,0x14,0xd2, caso 0x11), título KEY_STR_5 (0x69,0x1e) 0x94a6c4, panel
drawGameUIBox(W-0xfa, CY-0x64, 0xdc, 0xc8), nombre drawThickString
(HERO_STR+sel*0x10 -> KEY_STR_261+sel, W-0x8c, CY-0x4b) 0xef7d6b,
preview drawUnit (W-0x8c, CY-0x14) con contador de frames 1:1
(updateUnitActionCount @0x68ecc emulado), rasgos drawSimpleText
(W-0xe6, CY-0xa, ancho 0xb4, color 0xceb67b), flechas baseImg+0x98/0x9c
(W-0xe1 / W-0x37, CY+0x46), selector GRP_DrawSubImage 3 pestañas
(W-0xa4+i*0xf, sub_x = sel==i ? 0 : 6), barra drawGameUIWidthBox
(W-0xf0, CY+0x6e, 0xc8, caso 0xf), texto KEY_STR_6 (W-0x8c, CY+0x7e)
0xded7de, drawCancelButton omitido (touch-only del dispositivo,
documentado).

Desviaciones conscientes (todas ya anotadas in-situ en el .c):
1. drawDarkBackground: relleno de franjas laterales con el alpha medio
   del borde de base_49 cuando el canvas es más ancho que 480 (el
   original asume pantalla fija).
2. drawSimpleText -> wrap propio por palabras a 30 chars / 5 líneas
   (el motor delega el wrap en el render de texto de Android).
3. Preview por paperdoll cacheado + contador de frames, en vez de
   tmpHeroUnit vivo (deleteUnit/addNewUnit). El golden cubre la
   máquina de estados de entrada; la equivalencia de la IMAGEN es
   hipótesis pendiente de A/B visual (raylib no corre en este sandbox).
4. Confirm/cancel: puentes documentados (world_setup / título) por los
   fallos #10 (carga y selección de slot sin port).

### 1.3 Veredicto [C05]

drawSelectHero/selectHeroTouch/selectWeaponKey: CUMPLEN — trazado
insn-a-insn (§11/§12 + 0x3a938 nuevo) + golden espejo 146 checks. La
adaptación de rayapp.c está justificada con ASM; pendiente solo el A/B
visual (fuera de este sandbox, según contract_jni).

## §2 setAllUnitPosition 0x474a0 — hook del port (u275)

Contrato base: contract_unidades **§3** (fila SUBSISTEMAS ENTENDIDO).
Re-trazado insn-a-insn (capstone Thumb, 0x474a0..0x475cc, to_off por
PT_LOAD; slots GOT 0x79318/0x794c4 confirmados vía literales 0x475d0 =
0x31e6c → pc 0x474ac + 0x31e6c = **0x79318** (unitIndex) y 0x475d4 =
0x3200e → pc 0x474b6 + 0x3200e = **0x794c4** (unitIndexCount)):

1. **Bucle grupo 2** @0x474be-0x47502: recs = unitIndex + 0xa0*2 =
   +0x140, count = (s8)unitIndexCount[2]; por rec: x = cPtO 0x60d10
   (ldrsh rec[+0x92]), y = cPtO(ldrsh rec[+0x94]), type = (s8)rec[0]
   (lsls/asrs #0x18), `setUnitMapObjPosition 0x235d0(board, x, y, type, 1)`.
2. **Bucle grupo 1** @0x4750c-0x4754a: recs = unitIndex + 0xa0, count =
   (s8)unitIndexCount[1]; misma llamada.
3. **checkGatePos 0x47364(unitIndex[0])** @0x4754e (contract_map §7.8).
4. **Héroe** @0x47552-0x4759e: si ldrsh hero[+0x92] >= 0 → x = cPtO(+0x92),
   y = cPtO(+0x94); si no (blt 0x47586) → **x = (s8)board[0x5155] >> 1**,
   **y = (s8)board[0x5156] >> 1** (ldrsb con literales 0x475d8/0x475dc =
   0x5155/0x5156, asrs #1). Ambas ramas: type = (s8)hero[0],
   `dropUnit 0x238cc(board, x, y, type, 1)`.
5. **putEvent 0x245dc(board, 2, 0, x, y)** @0x475a2-0x475c6 con x/y
   **RE-leídos de hero[+0x92/94] TRAS el drop** (dropUnit puede mover al
   héroe a una celda libre de la espiral y actualizar +0x92/94).

### Veredicto sobre el port (rayapp.c `zh_set_all_unit_position`)

Estado previo: solo `occupy(-1,-1, cPtO(hero+0x92), cPtO(hero+0x94),
pool_idx)` — le faltaban checkGatePos, la rama fallback, dropUnit y el
putEvent. **Corregido (u275)**:

- checkGatePos portado 1:1 como `zh_check_gate_pos` (gate-ids {2,3,1} →
  pares (0,-1)/(1,0)/(-1,0), capa3 en board+0x32da+x*0x66+y*2, cota 0xC8
  de portal, cOtP + setUnitDirection con getMiniDirectionOld =
  (s8)((id<<25)>>25); QUIRK de la 4ª entrada 0x07050301 inalcanzable
  documentado en contract_map §7.8).
- Rama fallback `(s8)board[0x5155]>>1` / `[0x5156]>>1` añadida.
- `unitpool_drop_unit(&g_pool, x, y, (s8)hero[0], 1)` (dropUnit @0x238cc
  con set_status=1 y espiral de búsqueda) en vez de occupy.
- `event_put(&g_eenv, 2, 0, x, y)` con posición RE-leída tras el drop.

Desviación **justificada** (no corregida): los bucles de grupos 2/1 no
se ejecutan dentro del hook. En el port, load_map_world (paso 1 de la
máquina de zonas, via zh_load_map) ya reconstruye el board y registra el
grupo 2 con `npc_register_occ` (npc.c:139, setUnitMapObjPosition(...,1),
misma convención u[0]) sobre el MISMO grid de ocupantes de g_board; los
pasos intermedios (load_object, event_gate_check, load_field_enemy —
este NULL en el port, grupo 1 vacío) no tocan el grid de ocupantes, así
que re-ejecutar los bucles en el paso 7 sería idempotente. Estado final
idéntico; nota: los no-líderes quedan desactivados (0xd8=0) tras la
recarga, igual que clearFieldAllUnit @0x47a54.

### Verificación

- Re-trazado insn-a-insn completo 0x474a0..0x475cc + literales
  0x475d0-0x475dc (capstone; sin inferencia).
- `cc -fsyntax-only` de rayapp.c limpio (cero warnings; raylib no
  compila en sandbox: A/B visual fuera de alcance, contract_jni).
- Suite: make all OK; zone_test 20 OK; bootconfirm 7/7; bootload 4/4.
- checkGatePos caller único verificado (bl 0x47364 solo en 0x4754e).

## §3 updateOurUnit 0x5bacc — auditoría del seguidor del port (u276)

Contrato base: contract_combate **§22** (u186, CERRADO trazado 1:1).
Re-verificación contra el binario (capstone): tabla de casos @0x5bb40 =
bytes crudos `03 24 85 3a bf a9` ✓ (artefacto del PDC confirmado);
prólogo 0x5bacc..0x5bb36 insn-a-insn idéntico (r5 = \*unitIndex[0] =
héroe; updateUnitActionCount @0x58ecc; `--(s16)unit[+0x1da]` via
0xed<<1, <= 0 → setDamagePrint(8, x, (u16)y+0x28, 8) @0x466c0 +
deleteUnit(0, (s8)unit[0]) @0x4911c; si no: getBladeDataValue @0x5809c,
setSummonBuff @0x586b8, unit[+0x83] = hero[+0x83], st = (s8)unit[+0x96]).
Caller 0x55b72-0x55b90: loop k=1..(s8)unitIndexCount[0] excluyendo [0].

### Veredicto sobre el port (rayapp.c `follow_leader`, llamado por los
héroes i>0 siguiendo a g_hero[i-1] @3068)

Desviación **estructural justificada** (ya anotada en rayapp.c:717 y en
la nota de §22): el original no tiene "cadena de héroes" — unitIndex[1..]
son seguidores/INVOCACIONES gobernados por la máquina de 6 estados
(st0 búsqueda de target, st1 aproximar, st2 AUTO-ATAQUE con
ACTION_ATTACK_commonAct @0x54070 en el último frame, st3 seguir target
con umbral POR UNIDAD unit[+0x14], st4 EXPIRACIÓN de invocación via
timer +0x1da → damage print + deleteUnit, st5 restauración de
tint/buff). El port modela los compañeros como seguidores permanentes en
cadena con las primitivas del original ya portadas (closeUnitBetweenP
@0x47ae8, moveFieldUnitToTarget @0x5a2b4, setNewTarget @0x5a870,
searchAndSetEnemyTarget @0x47b80 — todas PORTADAS según SUBSISTEMAS):
st2/st4/st5 no aplican a miembros permanentes del grupo y la
invocación del blade no está portada (setSummonBuff ENTENDIDO sin
port; pendiente de M2b/post-A/B).

Hallazgos de fidelidad del `follow_leader` vs §22:

- u[0x83] = leader[0x83] copiado cada frame ✓ (0x5bb26-0x5bb30).
- Radio de seguir: el port usa SIEMPRE FOLLOW_RADIUS2 = 2916 (0xb64,
  el umbral de st0/st1 @lit 0x5bd04); el original en st3 usa el umbral
  POR UNIDAD `unit[+0x14]` (word). Desviación consciente: los héroes
  del port comparten stat base (setMyStat), umbral uniforme equivalente;
  anotar si se porta la invocación.
- El port NO implementa st2 (auto-ataque del seguidor), st4 (expiración)
  ni st5 (tint) — cubierto por la desviación estructural de arriba.
- updateUnitActionCount corre por toda unidad viva en el port
  (rayapp.c:3127) ✓ igual que el original (caller común).

Cuando se porte la invocación (M2b o post-A/B), updateOurUnit debe
portarse 1:1 según contract_combate §22 sin pasar por follow_leader.

### Verificación

- Re-verificación binaria de §22 (tabla de casos + prólogo completo).
- Suite: make all OK; zone_test 20 OK; bootconfirm 7/7; bootload 4/4
  (sin cambios de código en esta unidad — solo auditoría).



## §4 checkDialogHeadAndEmoticon 0x4a100 — auditoría de la distribución en el port (u277)

Contrato base: contract_paperdoll **§9** (u151, CERRADO 1:1; calculTextImage
caller único @0x4a64e, contract_events §22). El port reparte la función en
rayapp.c: `dlg_head_of` (1124), `dlg_load_head` (1142), `dhk_check_head`
(1184), `dlg_entry_is_marker` (1032).

Cubierto 1:1:

- **§9.1 switch de cabeza**: `dlg_head_of` valor a valor (0x11→4, 0→img
  del héroe, 0xf→3, 0x14→6, 0x15→7, 0x12→5, resto 0xff/-1 = sin retrato).
  El original escribe en dialogImgNumber y SIEMPRE continúa a la parte 2;
  el port devuelve el índice y aplica loadDialogHeadImg — mismo efecto.
- **loadDialogHeadImg 0x4a0b8**: `dlg_load_head` (sprintf path +
  free previo ✓).
- **Líneas marcador 이티**: el port las SALTA (dlg_entry_is_marker,
  4-byte prefix EUC-KR C0 CC C6 BC → return 1 sin render). Justificado
  con §9: para las líneas de clase 2 (marcador) el original hace return
  0/1 SIN llamar calculTextImage (0x4a654/0x4a588 y rama clase 2), es
  decir la línea jamás se renderiza — coherente con docs/dialogos.md 9.4.

Pendiente (desviación documentada, NO corregida en u277): los EFECTOS
SECUNDARIOS del parseo del marcador no están portados:

- dialogueCounter (0x110938) = 0xa para los 6 primeros matches (§9.2).
- setEmoticionType (unit[+0xc8] = tipo; tipos 2/3/4/5/6/8 para
  주의/눈물/좋아/점점/싫어/뚜뚜) sobre la unidad hablante o por posición.
- CLEA/해제 → unit[+0xc8] = 0xff del target (searchUnit(h) o
  searchUnitByPos(atoi(linea+0xf), atoi(linea+0x12))).

Motivo: el port no tiene ni `searchUnit 0x491e4` ni `searchUnitByPos
0x49220` (ambos ENTENDIDOS en contract_unidades §2, barrido del pool
directPoint 0x1119fc, 40×0x1e0) ni consumidor de `unit[+0xc8]` en la
capa de dibujo (grep verificado: solo questemoti.c escribe 0xc8; nadie
lo lee para renderizar la burbuja). Cuando se porte la capa visual de
emoticones (dex / post-A/B): portar searchUnit/searchUnitByPos en
unitpool.c y aplicar §9.2/§9.3 sobre las entries marcador.

### Verificación

- Auditoría contra contract_paperdoll §9 valor a valor (sin re-trazado
  binario: §9 ya cerrada 1:1 con ASM en u151).
- Suite: make all OK; zone_test 20 OK; bootconfirm 7/7; bootload 4/4
  (sin cambios de código en esta unidad — solo auditoría).

## §5 Bloque 2 — hooks sin wiring real / aproximaciones del loader (u278)

Estado verificado hook a hook (zone.c case 0/4/5, rayapp.c zone_env_wire):

- **clearDropItem 0x4e038 — PORTADO y CABLEADO (u278)**. Trazado
  insn-a-insn 0x4e038..0x4e068 (capstone): loop r6 += 0x54 hasta 0x4ec
  (15 records de stDropItem 0x1101e4, slot 0x79ab4); por record:
  `strh -1,[rec]` @0x4e04a (id = -1, ANTES del test), `ldr r0,[rec+0x1c]`
  @0x4e048, `cmp #0; blt` @0x4e04c → si >= 0:
  `bl freeParticleObjectUsingIndex 0x67c10` + `[rec+0x1c] = -1`
  @0x4e054; al salir: `dropItemCheckFlag (0x10fedf, slot 0x79ab8) = 0`
  @0x4e066. Port: `drop_clear_all()` nuevo en drop.c (id = -1; +0x1c >= 0
  → -1; el free de partículas es no-op: el port no tiene subsistema de
  partículas — desviación documentada, drop_hook_create_particle es el
  único productor de +0x1c) + hook `zh_clear_drop_item` registrado.
  Golden espejo: comando `clear` en tests/drop_golden.c + escenario en
  tests/drop_test.py (mirror con la semántica del ASM) — 58 checks OK.
- **loadFieldEnemy 0x47ab8 — PORTADO y CABLEADO (u278)**. Contract
  contract_unidades §3 (ya 1:1): 30 halfwords a 0 en board+0x523e stride
  0xa (contadores PATH B del sistema de spawn de campo 0x5238..0x5242,
  contract_map; el sistema consumidor aún sin portar). Hook
  `zh_load_field_enemy` registrado.
- **clearMapTile 0x23300 — NULL justificado** (contract_map §7.6, u203):
  el original invalida el atlas primario (`*(s16*)(board+0x515c) = -1`),
  libera texturas GL y resetea GRP_SetBufferEffect + g_nFreeMemory (0x10670c
  = zone tick, que zone.c ya pone a 0 en cada paso). El port reconstruye
  el board y el atlas COMPLETOS en load_map_world (rayapp.c:1776), lo que
  subsume la invalidación; +0x515c se rellena del .DAT en cada carga.
- **freeObject 0x47330 / loadObject 0x472a4 — NULL justificado** (visual,
  contract_paperdoll §7, u149): objetos/atlas decorativos del mapa; el
  port no tiene la capa de objetos decorativos — pendiente de la capa
  visual (dex/post-A/B).
- **setGameReadyStatus 0x479e0 / get_game_ready_status /
  setNewUnitAndItem 0x4d76c / load_data — NULL justificado** (init-path,
  contract_unidades §2/§8): el original decide en el paso 1 de la máquina
  entre new-game (setNewUnitAndItem → newGameUnit 0x58c80 +
  setHeroStartPos 0x58db4) y load (loadData según load_data_arg). El port
  inicializa el mundo UNA vez en world_setup (rayapp.c, equivalente a
  setNewUnitAndItem) antes de entrar en la máquina; el paso 1 no tiene
  trabajo que hacer. m_byGPlayReadyStatus 0x1101e0 no tiene consumers
  portados (grep verificado).
- **loadMyAnim 0x59120 / loadMyHead / loadMySword 0x59074 — NULL
  justificado** (contract_paperdoll §3.1, u147): hooks de SAVE del
  paperdoll; el port cachea el paperdoll y tiene su propio save.c —
  wiring pendiente del flujo cargar-partida.
- **resetSlotSumItemId 0x28548 — ya PORTADA** (u113, inventory.c
  inven_reset_slot_sum_item_id; fuera del alcance de este bloque).

### Verificación

- Trazado binario de clearDropItem (0x4e038..0x4e068) + confirmación de
  slots 0x79ab4/0x79ab8 (§16.0).
- make all OK; zone_test 20 OK; bootconfirm 7/7; bootload 4/4;
  **drop_test 58 OK** (+3 nuevos con el escenario `clear`).

## Pendientes del bloque 2 ([C05])

- Bloque 1 COMPLETO (u274-u277): drawSelectHero/selectHeroTouch ✓,
  setAllUnitPosition ✓ (hook corregido 1:1), updateOurUnit ✓ (auditoría),
  checkDialogHeadAndEmoticon ✓ (auditoría; efectos de marcador pendientes
  de la capa visual, ver §4).
- Bloque 2 COMPLETO (u278): clearDropItem + loadFieldEnemy portados y
  cableados (golden 58 OK); clearMapTile/freeObject/loadObject/
  setGameReadyStatus/setNewUnitAndItem/load_data/loadMy* justificados con
  contrato (§5); resetSlotSumItemId ya PORTADA.
- Bloques 3-6 de la cola [C05] (setItem/setItemLevel, wiring
  useItem/getItemUseDataType, ~130 sin golden, port base).

## §6 Bloque 3 — setItemLevel 0x63bb0 portado + golden (u279)

Trazado binario insn-a-insn 0x63bb0..0x64226 (capstone, volcados
/tmp/setitemlevel.asm + /tmp/sil2.asm). Portado como `item_set_level()`
en port/src/item.c, declarado en item.h, cableado en la rama weapon de
`item_set()` con `level = (s16)ITEM_OPTION_DATA[id*0x1a + 6]`
(ldrsh @0x6424e..58). Tabla NUEVA en gamedata.h:
WEAPON_TYPE_OPTION_DATA @ELF 0xd8d7b (36 B, via R_ARM_RELATIVE addend;
ARMOR_TYPE_OPTION_DATA @0xd8d57 ya estaba).

### CORRECCIONES al contract_inventario §6 (binario manda)

1. **Límite del rango de id = literal 0x363 en pool @0x63ec0**
   (ldr r2,[pc,#0x2d4] @0x63bea -> 0x63ec0), NO `word *[0x7a217]`
   (§6 erróneo). Comparación firmada: id > 0x363 -> rank 0.
2. **Overwrite de dst+0x12** con (u8)ITEM_DATA[id*9+1] también cuando
   subtype > 2, SIN checkEquipItem (bgt @0x63c86 -> 0x63c92 directo);
   checkEquipItem solo participa para subtype <= 2 (@0x63c88-90:
   != 0 conserva arg3, == 0 sobrescribe).
3. **Bound del loop de opciones (§9) = nº de dados del bono salvaje
   (r7)**, NO (s8)dst[+0x12]: type1 -> rng_get(2)+1 (1..2), type2 ->
   rng_get(3)+3 (3..5), type3 -> 0 (sin opciones), type4 -> rng_get(3)+1,
   sin bono -> 0 (r7=0 @0x63ea0). Los rangos de id de opción (8/14/18/18
   arma @0x63fd4; 7/14/18/18 armor @0x640e0) sí dependen de dst[0x12];
   default (bhi) -> r5 sin cambiar (reusa el id de la iteración
   anterior — QUIRK, conservado en el port).

### Semántica verificada por rama (todas con direcciones)

- step1 cabecera @0x63bb2..0x63c58: dst+0x10 = level, dst[0] = id,
  dst[2] = 1, strcpy(dst+0x2a, ITEM_NAME[id]).
- step2 rango @0x63bdc..0x63c5a: tipo ITEM_DATA[id*9+1] ∈ {3,4} ->
  dst[4] = getRandom(3); si no getRandom(100) con umbrales 0x32 /
  0x33-0x50 / 0x51-0x62 / 0x63 para level <= 29 y 0x28 / 0x29-0x4b /
  0x4c-0x5f / 0x60 para level >= 30.
- step3 campos base @0x63c5c..0x63c9e: -1 en +6/+8/+0a, 0 en
  +0c/+0e; dst[+0x12] = arg3 con la corrección 2.
- step4 opciones base @0x63ca0..0x63cd8: ITEM_OPTION_DATA stride 0x1a:
  +0xa -> +0x14, +0xe -> +0x16, +0x10 -> +0x18 (byte), +0x14 -> +0x19
  (byte), +0x1a..+0x1d = 0xff, +0x12 -> +0x1e, +0x16 -> +0x20,
  +0x22..+0x28 = 0. Legend si dst[0x12] ∈ {3,4} via getLegendBonusValue
  0x626ec (§8.2 cerrada: gate level <= 99 -> base; statId unsigned
  > 0x21 -> base; incrementos de §8.2; dst+0x20 usa (s8)dst[0x19]).
- step5 arma @0x63d06..0x63e8e: tier +1/+2/+3 (tabla 0x63d26 =
  02 06 04 06: type1 -> +1, type3 -> +2, type2/4 -> +3); atk =
  (u16)(4*lvl/3 + 33 + 35*lvl²/625) con WRAP 32-bit en lvl² y
  0x23*lvl² (muls wrap — implementado con uint32). Sub-cases
  (tabla 0x63d74 = 08 05 0a 0d 10 12 1f 2c 3b, (s8)ITEM_DATA[id*9]):
  sub0 90%; sub1 +3% y 85%; sub2 +2% y 95%; sub3 +5% y 85%; sub4 46% y
  85%; sub5 48% y 95%; sub6 49% y 80%; sub7 27% y 85%; sub8 +4% y 90%
  (dst+0x16 se re-escribe ANTES de dst+0x14 en sub1..8; sub0 no toca
  +0x16; sub > 8 -> skip sin tocar +0x14). Armor (tabla 0x63e2a =
  0d 04 27 27 27 21 1e 17): sub9 lvl+6 y lvl/10+5; sub10 9*lvl/10+4;
  sub11-13 6*lvl/10+3; sub14 (lvl+10)*2; sub15 lvl*10; sub16 lvl/5+1;
  dst+0x16 = 0 en armor. wtype == -1 -> RETURN @0x63e9a.
- step6 bono salvaje @0x63e9c..0x63f7c (tabla 0x63eac = 0e 1f 29 45):
  type1 += getRandom(x/100) a ambos; type2/type4 ×3/100; type3 /50.
- step7 cap arma @0x63f80: si (s16)dst14 >= (s16)dst16 ->
  dst14 = dst16-1.
- step8 conteo slots @0x63f9c: k ∈ 0..4 con (s8)dst[0x18+k] != -1
  (5 bytes, +0x1d excluido).
- step9 loop @0x63fc6..0x64226: dedupe scan j ∈ 0..assigned-1 sobre
  (s8)dst[0x18+j] == (s8)tabla[2*id_opt] -> ACUMULA
  (s16)(dst[0x1e+2j] + (s8)tabla[2j+1]*(s8)roll) SIN assigned++; el
  índice externo i AVANZA igual (gaps posibles). Slot nuevo ->
  dst[0x18+i] = (u8)tabla[2*id_opt], dst[0x1e+2i] = (u16)(valor);
  si 0 -> escribir 1; **assigned++ SIEMPRE en slot nuevo**.
  roll = (u8)rng_get(n), n = (s16)dst[0x10]/10+1, luego
  max(roll, n/2) con corrección de signo (r3 = r0>>31; (r0+r3)>>1).

### Verificación

- Golden espejo tests/itemlevel_golden.c + tests/itemlevel_test.py
  (mirror python desde ELF: ITEM_DATA @0xeeaf0 rec 9, ITEM_OPTION_DATA
  @0xe7bc2 rec 0x1a, ITEM_NAME @0xf69ad rec 45, WEP/ARMOR_OPT_TAB; RNG
  espejo lrand48+xorshift de rng_test.py con time = 1000000 constante
  interpuerta en el driver C). 338 checks OK: arma sub 0..8 × niveles
  {1,29,30,55,99,100} (3 ids por sub), armor sub 9..16 ídem, no-equipable
  (wtype -1 -> retorno sin opciones ni bono), Legend dst[0x12] ∈ {3,4}
  (arg3 0..5, 0xff), rank paths tipo 3/4, `set` weapon (rama item_set).
- item_set_test.py actualizado: rama weapon ahora se compara contra el
  mirror de itemlevel_test (905 checks OK); link con rng.c + time
  interpuesta.
- inventory_test.py: item_set_bytes (mirror de id/count impresos)
  actualizado — ambas ramas escriben +0=id, +2=1 antes de cualquier RNG
  (908 checks OK). drop_test.py: link con rng.c (58 OK).
- Suite: make all + zone 20 + bootconfirm 7/7 + bootload 4/4 +
  gamedata 77 tablas + rng 260 + inventory 908 + item_set 905 +
  itemlevel 338 + drop 58 + stash 42 + mvs 60 + shop 45 + purchase 8 +
  reward 193 + resto de inven_* verde.

## §7 Bloque 4a — helpers ENTENDIDO-sin-port de handlePressButton (u280)

Preparatorio para el dispatcher handlePressButton 0x3477c (contract_hud
§16): portadas las 5 piezas pequeñas que necesita y estaban ENTENDIDO sin
port. Asm re-verificado con capstone (fase0_dis2) insn-a-insn antes de
portear. Todo en port/src/inventory.c + inventory.h:

- **setInvenCooltimeCounter 0x4f204 / getInvenCooltimeCounter 0x4f214**:
  getter/setter de m_nInvenCooltimeCounter @0x110198 (GOT 0x79af8) ->
  `inven_cooltime_counter`.
- **checkInvenItemUse 0x4f224** (contract_inventario §2.5) ->
  `inven_check_item_use`: loop 8 records de 0xa sobre quickSlot
  0x10ff9e (= inven_copy_tab, el juego reutiliza el buffer; (s8)rec[0]
  == 3 -> skip; (s8)ITEM_DATA[9*itemIdx] != (s8)ITEM_DATA[9*(s16)rec[2]]
  -> skip; (s16)rec[6] > 0 -> 0). group = (s8)ITEM_DATA[9*itemIdx];
  != 0x1a -> 1; == 0x1a -> (u32)(c | (c-1)) >> 31 (LSRS LOGICO
  @0x4f27e) = 1 sii contador <= 0.
- **setInvenSameGroupTypeCooltime 0x4f294** (§2.6) ->
  `inven_set_same_group_type_cooltime`. **CORRECCION binaria a §2.6**:
  el set del contador 0x3c ocurre cuando NO se encontro ningun slot del
  grupo (cmp r1,#0 / bne @0x4f2e8-ea salta si found != 0), no "si
  found" como decia el contrato. Los writes son STRH (halfword +6 y
  +8), no bytes — el golden lo cazó (rec[7] residual 0xff -> -196).
- **getEquipItemPosFromInvenItem 0x639c4** (§3.2) ->
  `inven_get_equip_item_pos`: (s8)POS_TABLE de 17 entradas @0x77a0e
  (verificada desde ELF) sobre (u8)ITEM_DATA[(s16)pItem[0]*9]; > 0x10
  -> -1.
- **getSetItemTypeId 0x639f0** (§3.1) -> `inven_get_set_item_type_id`:
  -1 si (s8)ITEM_DATA[id*9+1] != 3; si no loop SET_ITEM_DATA (29x4
  @0xe7a3e, ya en gamedata.h) hasta offset 0x74; QUIRK del return 0
  conservado.

### Verificación

- Golden espejo tests/invenhelper_golden.c + tests/invenhelper_test.py
  (mirror desde ELF: ITEM_DATA, SET_ITEM_DATA, POS_TABLE @0x77a0e):
  **4024 checks OK** — pos y setid sobre los 868 ids, contador
  set/get, y 9 escenarios de quickSlot × 11 itemIdx (grupos 0x1a y
  otros) para use/cool con tab y contador verificados.
- Suite completa verde: make all + zone 20 + bootconfirm 7/7 +
  bootload 4/4 + drop 58 + item_set 905 + itemlevel 338 + inventory
  908 + stash 42 + mvs 60 + rng 260 + gamedata 77 + shop 45 +
  purchase 8 + reward 193.
- Pendiente para cerrar handlePressButton: checkWearItem (§4.1),
  stripItemInven (§4.2), stripItem (contract_items §6), y los popups
  (setPopupInfo ya PORTADA).

## §8 Bloque 4b — clúster equip-group + equiplimitvalue (u281)

Segunda tanda de helpers ENTENDIDO-sin-port para handlePressButton y
callers (setDropItemForEquip, touch de equipo). Asm re-verificado con
capstone insn-a-insn. Todo en port/src/inventory.c + inventory.h:

- **checkEquipGroupTypeItem 0x5d0c0** (§2.1) ->
  `inven_check_equip_group_type_item(equip_inven, type)`: mano derecha
  (+0x13e, ldrsh) y luego izquierda (+0x1a8, ldrh + extensión de signo
  @0x5d0ea-ee) contra (s8)ITEM_DATA[9*id] == type.
- **checkRighthandEquipGroupTypeItem 0x5d114** (§2.2) y
  **checkLefthandEquipGroupTypeItem 0x5d144** (§2.3): solo una mano,
  retorno via rsbs/adcs.
- **getEquipGroupItemId 0x64cec** (§2.4) ->
  `inven_get_equip_group_item_id(group, sub)`. **2 CORRECCIONES
  binarias a §2.4**: (a) count == 0 -> return -1 (0xffff, beq @0x64d2e
  -> 0x64d88), el contrato decía 0; (b) group < 0 es COMODÍN en la
  pasada 2 (cmp r7,#0 / blt @0x64d4e-50 salta la comparación de
  grupo). Pasada 1 cuenta (checkEquipItem + (s8)item[1] == group +
  (s8)item[2] == sub), pick = getRandom(count)+1, pasada 2 devuelve el
  pick-ésimo match (índice u16, loop while != 0x364 = 868).
- **equiplimitvalue 0x66afc** (§3.5) -> `inven_equip_limit_value(id,
  kind)`: kind < 0 -> 0; kind <= 0x63 -> (s16)ITEM_OPTION_DATA
  [id*0x1a+2]; kind >= 100 -> base = (kind-1)*4/3; (s8)ITEM_DATA
  [id*9] == 9 -> (base+0xa)/3 + 1 (el +0xa va ANTES del /3); si no
  base + 0xa; return (s16)(u16).

### Verificación

- Golden espejo tests/equipgrp_golden.c + tests/equipgrp_test.py
  (mirror desde ELF + RNG espejo de itemlevel_test): **3348 checks
  OK** — grp: 10 manos rh × 10 lh × 7 tipos (3 funciones); gid: 124
  pares (group,sub) reales + comodines + sin match; lim: 124 ids × 9
  kinds (incluye req==9 y wrap s16).
- Suite: make all (0 warnings) + inventory 908 + invenhelper 4024 +
  itemlevel 338 + zone 20 verde.

## §9 Bloque 5 — checkQuickSlotItem 0x299a4 portado + golden (u282)

- **checkQuickSlotItem 0x299a4** (contract_hud §17.0, cola quick slots de
  los FALTANTES) -> `inven_check_quickslot_item(id, quickslot)` en
  port/src/inventory.c. Scan 8 records ×0xa de quickSlot (0x10ff9e =
  inven_copy_tab; inyectado como param): (u8)rec[0]==0 (item) y
  (s16)rec[2]==id -> 1; (s8)rec[0]==1 (skill) y (s16)rec[2]==id -> 1;
  tipos 2/3 ignorados; sin match -> 0.
- **CORRECCIÓN a §17.0**: el QUIRK anterior ("skill devuelve el id") era
  incorrecto. El return de la rama skill es `adds r0,r2,#0` @0x299de con
  r2 = (s8)rec[0] = 1 (el id queda en r1 @0x299ca y no se propaga).
  Item y skill devuelven 1; sin impacto en callers (solo !=0).
  Asm re-verificado insn-a-insn con capstone.
- Golden: tests/quickslot_golden.c + quickslot_test.py, 826 checks OK
  (matriz sistemática t∈{0,1,2,3,0x7f,0x80,0xff} × v × id + casos de
  doble match + 300 aleatorios con semilla 282).
- NOTA: 0x299e6/0x299e8 es getActionPopupType (contract_events §28.1); el apunte
  erróneo): es el dispatcher de estado del HUD (lee inGameStatus 0x10ea41
  via GOT 0xfffff5f0→base 0x10eaae y salta a ~12 ramas). No tocarlo sin
  nombre de símbolo real.

## §10 Bloque 6 — getWeaponStylePointIdx + getNumberWidthCount portados + golden (u283)

- **getWeaponStylePointIdx 0x5b84c** (contract_inventario §13.3) ->
  `item_weapon_style_point_idx(weapon_ptr, style_table)` en
  port/src/item.c (globals inyectados: *(*(0x7a9a4)) y tabla 0x11c5a2).
  (s8)w<0 -> -1; si no (s8)(u8)(tabla[(s8)w] + 5*w).
- **getNumberWidthCount 0x6bc90** (contract_events §29, u265) ->
  `uitext_number_width_count(n)` en port/src/uitext.c: return
  digitos_decimales(n) + (n <= 0). OJO: el asm suma sign en CADA
  entrada al add (r3 = cnt + sign @0x6bca2) y devuelve el r3 PREVIO al
  incremento final; para n>0 es digits, para n<=0 es 1 (un
  do-while naive da 2 con INT_MIN — cazado por el golden).
- La tabla 0x11c5a2 vive en .bss (se rellena en runtime): el golden usa
  tabla sintética determinista (el asm no depende del contenido).
- Golden: tests/misc283_golden.c + misc283_test.py, 367 checks OK
  (25 bordes + 200 aleatorios num; w 0x78..0xff + bordes wp).

## §11 Bloque 7 — stripItemInven + stripItem portados + golden (u284)

- **stripItemInven 0x5f874** (contract_inventario §4.2) ->
  `inven_strip_item_inven(unit, slot, env)` y **stripItem 0x5f9b8**
  (contract_items §6.1, u223) -> `inven_strip_item(unit, slot, env)` en
  port/src/inventory.c, con `InvenStripEnv` (globals inyectados:
  equipItemInven 0x11e872, mainItemInven 0x123b4a, cur/max size
  0x123b49/48, heroCharSet 0x110024, currentWeaponType 0x11c448) +
  hooks de la capa visual (freeMy*, change*, resetMyStat,
  getCharSetType 0x5b19c, getCurrentWeaponType 0x5b338) + log de orden
  para el golden. Clúster de dependencias de handlePressButton cerrado.
- Ambos asm re-verificados insn-a-insn con capstone (u284):
  - searchEmptyIdx se llama ANTES de los guards en stripItemInven
    (pura, sin efecto observable).
  - QUIRK confirmado: setItem(dst, 0x6a*slot, (s8)rec[0x12]) @0x5f8de
    con el offset como 2º arg, sobrescrito por memcpy 0x6a.
  - case_uqi tablas 0x5f8fe/0x5f9da {07,23,20,03,23,0b}: slots 1/3/4
    helmet/sword/shield, 6 cadena de 5 change* (r1=0), 2/5/default
    nada; slot-1 > 5 (bhi) -> tramo común.
  - Único return 0: getCharSetType < 0 tras el strip.
- Golden: tests/strip_golden.c + strip_test.py, 1188 checks OK
  (matriz slot × id × (cur,max,occ consistentes) × cs × cwt; estados
  imposibles cur<occ excluidos: escribirían antes del array, UB no
  comparable). Tabla heroCharSet sintética (.bss runtime).

## §12 Bloque 8 — initDefenseMode 0x53b04 portado + golden (u285)

- **initDefenseMode 0x53b04** (contract_loop §4, u252) ->
  `zone_init_defense_mode(wave_data, g)` en port/src/zone.c con
  `ZoneDefenseGlobals` (las 10 globals .bss inyectadas: waveSpawn*
  0x10fdc0-2/dbe, b4* 0x10fdb4-8, currentFieldMap 0x110efe,
  crystalDungeonNumber 0x110a1e, héroe *(0x11181c)). Asm re-verificado
  insn-a-insn con capstone (sin bl, todo pool): detalles confirmados —
  r0 arranca en 1 (waveLevel) y el scan lo reaprovecha, así que SIN
  match waveSpawnTotalNumbers = 1; el beq @0x53b6a salta val == -1 y
  se queda con el ÚLTIMO match válido.
- Corrección menor a la NOTA de §9: 0x299e8 es getActionPopupType
  (contract_events §28.1, ya trazado); mi nota anterior de "dispatcher
  HUD sin nombre" apuntaba al límite 0x299e6/8.
- Golden: tests/defmode_golden.c + defmode_test.py, 270 checks OK
  (cdn 10..127 × map × hero × preset con tabla determinista; la lógica
  no depende del contenido de DEFENSE_WAVE_DATA).

## §13 Bloque 9 — freeGamePlayingImgs: CORRECCIÓN u252 + port con hooks (u286)

- **HALLAZGO (capstone + dynsym, insn-a-insn)**: freeGamePlayingImgs
  0x606b8 NO llama a la familia free\* como decía contract_loop §3
  (u252). El binario es push {r3,lr} + 5 bl a los LOAD: loadPlayingImgs
  0x603cc, loadCombatEffectImgs 0x6048c, loadEmoticonImgs 0x60504,
  loadItemIconImgs 0x6057c, loadSkillIconImgs 0x605f4, + pop. Sin
  freeTmpImgs. El nombre dynsym es engañoso: es un (re)cargador (los
  load\* son lazy-load sprintf+createImage, contract_map §6.6).
  Contract_loop §3 y SUBSISTEMAS corregidos.
- **PORTADA**: `zone_free_game_playing_imgs(ZoneLoadImgsEnv*)` en
  port/src/zone.c (los 5 loaders inyectados como hooks + log de orden).
  Golden: tests/gpi_golden.c + gpi_test.py (orden 1..5).
- PENDIENTE relacionado: los 5 free\* (0x60454/0x604d0/0x605c0/0x60638/
  0x6066c, scan de slots con GL_DestroyTexture 0x6cc84 + contador a 0;
  freePlayingImgs cubre 0x128/4 = 74 slots, no 37 como decía u245) sin
  port; candidatos para un bloque siguiente.

## §14 Bloque 10 — familia free*Imgs portada + golden (u287)

- **PORTADAS** las 5 (asm re-verificado capstone en los dumps u286):
  freePlayingImgs 0x60454 (74 slots = 0x128/4 — el "37 imgs" de u245
  era la mitad: el scan llega a 0x128), freeCombatEffectImgs 0x604d0
  (17), freeItemIconImgs 0x605c0 (7), freeSkillIconImgs 0x60638 (3),
  freeTmpImgs 0x6066c (5). Todas: slot != 0 -> GL_DestroyTexture
  (0x6cc84) + slot = 0; al final *(GOT 0x79458) = 0 (contador 0x10670c
  COMPARTIDO por las 5). freeEmoticonImgs 0x60548 ya portada (u39).
- Firma: `zone_free_*_imgs(slots, counter, ZoneFreeImgsEnv*)` con hook
  destroy_texture + log de ids en orden. Golden:
  tests/freeimgs_golden.c + freeimgs_test.py (15 checks: 5 funciones ×
  log/contador/slots).

## §15 Bloque 11 — familia load*Imgs portada + golden (u288)

- **PORTADAS** los 5 loaders (asm re-verificado capstone u288; fmts
  leídos de rodata vía ADR pc-sin-alinear): loadPlayingImgs 0x603cc
  (74 slots, fmts res/img/playing/playing_%d.png | %dK | %dJ según
  *(0x106978) para i==0x49/0x46, cola bl resetJoyPadTouchdata4iPad
  0x4fb5c @0x60430), loadCombatEffectImgs 0x6048c (17,
  effects_%d.png), loadEmoticonImgs 0x60504 (9, emot_%d.png),
  loadItemIconImgs 0x6057c (7, itemicon_%d.png), loadSkillIconImgs
  0x605f4 (3, skillicon_%d.png). Patrón común: slot == 0 ->
  sprintf(*(0x7922c) = buf 0x10675c, fmt, i) + createImage(&slot, buf)
  (0x60280; retorno ignorado).
- Firma: `zone_load_*_imgs(slots, ZoneLoadImgEnv*)` con hooks
  create_image / reset_joy_pad + device_byte + name_buf inyectados.
  Golden: tests/loadimgs_golden.c + loadimgs_test.py (21 checks: 5
  loaders + 2 variantes de device byte, nombres y slots verificados).
- Con u286/u287 el clúster de imágenes de partida queda completo:
  orquestador + 5 free* + 5 load*.

## §16 Bloque 12 — updateDrawWar portada + golden (u289)

- **PORTADA** updateDrawWar 0x4eec4 (428 B, u269 trazado): war.c/war.h
  con WarEnv (globals inyectados: cola de anuncios 0x110a3a como buffer
  directo de 3 lineas de 0x32, timers 0x110ad0, shift 0x110adc,
  announce 0x110a38/a39, event_timer 0x10fee2, revive_state 0x10fee0,
  toast 0x110afe, shop 0x110af2/af0, unit_base *(0x11181c)) + hooks
  remove_drop_item 0x4ee18 / update_shake 0x48fa8 / put_event 0x245dc
  con board *(0x116508).
- **CORRECCIONES contract_combate §25** (asm re-verificado u289):
  strcpy del paso 2 resueltos (strcpy(p,p+0x32), strcpy(p+0x32,p+0x64)
  en i=0 y i=1); putEvent lleva r1=2 (valor del record que paso el cmp)
  -> putEvent(board,2,0xd,0,0); rec = *(u32*)0x11181c + 0x90 con UNA
  desreferencia; p+0xc8 no se accede; los clears de linea son strb de
  1 byte; QUIRK: timer2++ tambien en la rama que acaba de copiar.
- Golden: tests/war_golden.c + war_test.py (60 seeds x hasta 200
  frames, estado completo C vs espejo asm; put_event disparado en 15
  seeds). war.c fuera del build del port (wiring fase posterior, igual
  que screenfx.c).

## §17 Bloque 13 — getAutoLootState + handleRemoveDropItem portados (u290)

- **PORTADAS** en drop.c/drop.h: getAutoLootState 0x4ee08
  (drop_get_auto_loot + global drop_auto_loot 0x1101e1, GOT 0x79af4)
  y handleRemoveDropItem 0x4ee18 (drop_handle_remove): tick de drops
  llamado por updateDrawWar (war.c ya lo tenia como hook — u289).
  Hooks: drop_hook_get_item 0x4e7f8 (getDropItem §16.1 sigue sin
  port), drop_hook_create_particle 0x67b50 (reutilizado de
  drop_valid_check, retorno ignorado aqui) y drop_hook_free_particle
  0x67c10.
- **CORRECCIONES contract_combate §16.3** (asm re-verificado u290):
  el modulo es (timer TRAS el decremento) % 0x14 (el contrato decia
  (timer+1) % 0x14); en el tick de pickup (mod==0) el chequeo
  timer < 0 NO se ejecuta (ambas ramas continuan con el siguiente
  record); getAutoLootState se lee ANTES del gate del flag.
- Golden: tests/droptick_golden.c + droptick_test.py (48 seeds x
  hasta 64 frames, estado completo C vs espejo asm; create_particle
  disparado en 9 seeds, free_particle en 8).

## §18 Bloque 14 — getDropItem portado + golden (u291)

- **PORTADA** getDropItem 0x4e7f8 en drop.c (drop_get_item +
  DropGetEnv): dinero (id -2, gate maptype (s16)MAP_DATA[0x24*mapId],
  bladeMoney/myMoney + aviso sprintf 0x10675c + display 0xb3b3c4),
  GEM (id 0x311, setSimpleInfo KEY_STR_2044 + myGEM++ + saveGemData),
  item (putItemToInven real de inventory.c; ret 3/4 con mod
  rec[+0x18] % 0xdc y sysmsg 0xb877c/0xb875c a 0xff0000; color
  getItemStrColor con 0xbdb6ce → 0xb3b3c4; copia al slot mainInven
  via setItemLevel + strncpy 0x32 a +0x2a + level byte +0x5b = 0) y
  tail comun (id = -1 + free particula, return 1).
- **CORRECCIONES contract_combate §16.1**: gate inicial SOLO id == -1;
  putItemToInven(id, 1, (s8)rec[+0x10]) — no record[+0x10] primero;
  myGEM > 0x3e7 consume el drop sin dar gema; getWeaponItemType == -1
  consume sin copia; slots GOT re-verificados word-a-word (myMoney =
  GOT 0x79380 → 0x110aec, bladeMoney = GOT 0x79578 → 0x11bbec).
- Golden: tests/dropget_golden.c + dropget_stubs.c + dropget_test.py
  (13 escenarios con stubs escenificados de putItemToInven/
  getWeaponItemType/checkEquipItem). drop_test/droptick_test/reward_test
  actualizados para enlazar inventory.c+question.c (drop.c ahora llama
  a inven_put_item real).

## §19 Bloque 15 — GRP_FillBorderBox @0x694ea portada + golden (u293)

PORTADA falsa de la matriz (citada solo en un comentario de hud.h, sin
implementacion). Portada 1:1 en grp.c/grp.h: firma (x,y,w,h,fill,
border,align,mode); jt uqi 0x6e990, tabla @0x69544 = [02,16,2a,3e]
verificada byte-exacto -> cuerpos 0x69548/0x69570/0x69598/0x695c0:
mode 0 = GL_FillRect(x+1,y+1,w-2,h-2) + GL_DrawRect 0x6cf94; mode 1 =
mismo fill + helper 0x68f50; mode 2 = 0x68f9e + 0x68fd6; mode 3 =
0x6906c + 0x690c8; >3 sin dibujo (bhi @0x69536); cierre SetAlpha(0xff)
@0x695e6 siempre. **Errata a §36.68 (BRAVO)**: bordes de modes 0/1
intercambiados en el doc (mode 0 = GL_DrawRect). Golden grpbox_test
extendido (+6 escenarios fbb, 974 px, 74 cmds). Matriz: 625 portadas /
542 con golden / 82 sin golden.

## §20 Bloque 16 — drawGage @0x39d50 portado 1:1 + golden (u294)

PORTADA aproximada: hud_draw_gage_frame era un sustituto vectorial sin
callers (firma con `type` inexistente en el binario). Trazado 1:1:
drawGage @0x39d50 (0xca B) = FillBorderBox(x, y, w, len, 0x233145,
0x233145, 0, 1) @0x39d6a + SetColor(0x38bde7) @0x39d6e/@0x39de0 +
9 FillBox mode 0 (filas x+2, y+1..y+4, len, 1; pixeles x+1 y x+2+len en
y+2/y+3). len alimenta tambien la altura de la caja ([sp+0x14]).
Callers: drawNetProcessPopup @0x1d262 (w=0x50, len=0x4c*prog/total),
drawProcessItem @0x39f2a (w=0x73, len=0x6f*val/0x14). Port:
hud_draw_gage (hud.c/hud.h; aproximacion eliminada). Golden
tests/hudgage_test.py (espejo ASM, 1385 px, 12 cmds). ASAN limpio.
Suite 151/151; make all + rayapp 0 warnings.

## §21 Bloque 17 — cluster BOSS-AI portado real + golden (u295)

Portadas falsas de la matriz (hooks sin cuerpo): setBossTargetArea
@0x5cb34, moveBoss2Target @0x5cc30 (+ checkPositionMoveBoss @0x23810
como dependencia nueva). Portadas 1:1 en boss.c/boss.h (u295a):

- setBossTargetArea: bossAreaIndex @0x11c44c (GOT 0x79c78) indexa
  bossArea @0x11c450 (GOT 0x79c74, 16 s16) con stride 8 (lsls r2,#3
  @0x5cb42); target = (e[0]+getRandom(e[2]), e[1]+getRandom(e[3])) y
  setNewTarget(u,2,...,-1). getRandom @0x6baf4: 1 arg confirmado
  (n<=0 -> 0; el r1=6 del caller es dead).
- moveBoss2Target: moveFieldUnitToTarget(u,1) + llegada modo 2 +
  gate de frame 0x1d < u[0xac] <= 0x45 + probe final con
  checkPositionMoveBoss sobre cPtO del target; resultado rsbs/adcs
  (1 si check <= 0).
- checkPositionMoveBoss: CORREGIDO el QUIRK de §15.2 — occ==0x7f -> 0
  (el pdc decia 1); margen interior con el tipo de unit_idx @0x23864,
  tipo final con occ @0x238a6; sin consulta de walkable +0xd; retorno
  final = carry de cmp tipo,#2 (sbcs @0x238b0), el 5o arg se cancela.

Golden tests/bosstgt_test.py (espejo ASM; mft reusa espejo u70 de
combo_test.py; LCG cronologico comparado linea a linea): 46
escenarios, 0 fallos. Suite 152/152; make all + rayapp 0 warnings.
Quedan del cluster: initEventBoss @0x5bd5c + createEventBoss @0x5bf4c
(trazados, jt @0x5bf62 verificado) — unidad siguiente.

## §22 Bloque 18 — initEventBoss + createEventBoss portados + golden (u296)

PORTADAS falsas/hook del cluster boss-evento: initEventBoss @0x5bd5c y
createEventBoss @0x5bf4c -> boss.c/boss.h (boss_init_event +
boss_create_event + BossEventEnv). Jumptable uqi @0x5bd80 resuelto con
el helper __gnu_thumb1_case_uqi @0x6e990 (target = (lr&~1) + 2*tabla,
tabla = bytes en 0x5bd80 = [03,07,25,36,70,51,4b]). **CORRECCIÓN §15.1
de contract_combate (u165)**: las 6 tablas de bossArea NO son
{315,0x78,0x46,0x46}x4 — cada boss 0x6f..0x74 tiene la suya
(decodificadas insn a insn; §15.1 reescrita). createEventBoss: jt
@0x5bf62 -> {0x71,0x70,0x72,0x6f,0x74,0x73,0x74}; escaneo de objetos
con QUIRK y=1..h (y=0 no se escanea, y=h se lee una vez), límites
cruzados 0x5155 (x, stride 0x66) / 0x5156 (y, stride 2); la ÚLTIMA
fila con tile 0xb6 gana; setAllUnitPosition @0x474a0 solo usa r0 (hook);
sbn>6 -> el binario crashea (contrato de caller). §15.3 nueva.
Golden tests/bossevt_test.py + bossevt_golden.c (29 escenarios; espejo
addNewUnit via Sim de unitpool_test.py). Suite 153/153; make all +
rayapp 0 warnings.

## §23 Bloque 19 — cola de sonido ELF portada + golden (u297)

PORTADAS del clúster audio lógico: soundq.c/soundq.h (paralelo al
front-end raylib audio.c, que NO se toca): isValidChannel 0x6c0da,
bgm set/get 0x6c114/0x6c168, play 0x58a94, request 0x58a20, runSound
0x58ad0, stopTick 0x58b48, play2 0x58b64. Backend JNI como hooks
(JNI_* @0x1c399..0x1c69d verificados en dynsym). Hallazgo insn: en
play2 los checks rec[+0x12]==-1 y bgm>=0 saltan al TAIL (0x58c1c), no
a la salida; counter = sbcs (vol!=0)?-1:1 @0x58b0a. contract_audio.md
§3.6-3.8 nuevos. Golden tests/soundq_test.py (40 escenarios). Suite
154/154; make all + rayapp 0 warnings.

## §24 Bloque 20 — setAutoLootState + checkAutoLootItem portados + golden (u300)

- **PORTADAS** en inventory.c/inventory.h: setAutoLootState 0x4edcc
  (`inven_set_auto_loot_state`) y checkAutoLootItem 0x4f070
  (`inven_check_auto_loot_item`, SIN params — usa los globals reales
  inven_main 0x123b4a / inven_main_cur_size 0x123b49, como el asm).
  Ambas verificadas insn a insn con capstone (contract_combate
  §16.5). Escritura del estado via hook inven_hook_auto_loot_state
  (patron drop_hook_*; estado real drop_auto_loot 0x1101e1 en drop.c
  desde u290; wiring en la capa de integracion — los sets de link de
  inventory/drop son disjuntos).
- Resolución del bloqueo heredado: los slots de checkAutoLootItem NO
  eran bKey/keyCode. Slots verificados por R_ARM_RELATIVE (type 23,
  sym 0): 0x792e4 → 0x123b49 `currentMainInvenSize` (s8),
  0x792e8 → 0x123b4a `mainItemInven` (112×0x6a), ancla del setter
  0x79af4 → 0x1101e1 `m_bAutoLoot` (nombres de symtab: validación
  fuerte). Anclas con pc = insn+4 SIN alinear (0x4edd2, 0x4f07c,
  0x4f080): confirmadas en las tres.
- Semántica 1:1: `m_bAutoLoot = (getItemTotalCount(mainItemInven,
  (s8)currentMainInvenSize, 0x312) != 0)`; item fijo 0x312 (786) del
  pool literal 0x4f09c; conversión bool vía asrs #31 / subs / lsrs #31
  (@0x4f088..8c). Caller: updateDrawWar paso 8 @0x559d4 (hook
  check_auto_loot_item en zone.c; sigue NULL en el demo, rayapp.c del
  COORD).
- Golden tests/dropaloot_test.py (12 escenarios, espejo Python
  independiente desde ASM; getItemTotalCount real via inventory.c):
  OK 12 escenarios. Fila 0x4f070 en ASM-VERIFICACION → 1:1+golden.

## §26 Bloque 21 — shopItemSet 0x65f80 re-trazado insn a insn y PORTADO 1:1 + golden (u302)

Re-trazado completo de shopItemSet @0x65f80..0x665e0 (1632 B, 0x75f80
en Ghidra). El trazo previo (nivel contract) era esquemático; este
re-trazado insn a insn corrige y cierra:

- Proólogo: 7 (no 6) llamadas getfluctuantNumber(1): 3× +4 → bounds
  A/B1/B2 ([sp+0x10/0x14/0x18]), 4× +3 → bounds B3-B7
  ([sp+0x20/0x24/0x28/0x2c]).
- Ancla GOT r5 = W(0x66314) + pc 0x66000 = 0x79eb4 CONFIRMADA; slots
  = ancla + word relativo: 0x66318→0x79750 reset_cnt_a, 0x6631c→
  0x79754 reset_recs_a, 0x66320/0x665d8→0x79758 reset_cnt_b,
  0x66324/0x665dc→0x7975c reset_recs_b (mismos slots de
  shopItemReset u25).
- Jumptable del bloque A: los bytes `08 02 04 06` EN 0x66018 son la
  TABLA (el desensamblador lineal los ve como 2 insns falsas); helper
  0x6e990 (push {r1}/mov r1,lr/lsrs#1/lsls#1/ldrb/lsls#1/add lr/pop/
  bx lr): target = (lr&~1) + 2*tabla[idx], lr = 0x66018 → casos
  0x66028 (r6=0), 0x6601c (r6=1), 0x66020 (r6=2), 0x66024 (r6=3) =
  MAPEO IDENTIDAD. Duda del trazo previo resuelta.
- Cuerpo común de los 8 bloques idéntico (hoisteado): giis → scan dup
  (s16)rec[j*0x6a]==id con j<(s8)*cnt → budget>0 && decide(0x50)==0 →
  tail (nivel 2/1 vía rsbs/adcs/adds + budget--) → item_set(recs +
  (s8)idx*0x6a, id, nivel) con adds r4,#1 tras el cómputo del offset.
- B7 reusa el bound de B6 ([sp+0x14] = (s8)n7, sin re-carga).
- Port 1:1 `shop_item_set` en shop.c + hooks fluctuant/decide_rate en
  Shop; golden espejo tests/shop_sis_test.py 36 checks verde (9
  escenarios: jt identidad, mapeos B1/B2, dup, tails 0/1/2, budgets
  compartidos, bounds fl con wrap, giis -1).

Estado: RE-TRAZADO cerrado → 1:1+golden (fila 0x65f80 de
ASM-VERIFICACION actualizada).

## §27 Bloque 22 — sortItemInven 0x65a40 retrazado insn a insn y PORTADO 1:1 + golden (u303)

Hallazgo de metadata: ASM-VERIFICACION fila 0x65a40 decia `1:1 | -`
(shop.c/shop.h) y contract_inventory SS10 (u10, pipeline viejo)
documentaba un `inven_sort_item_inven(..., env)` con golden `sitem`,
pero el CODIGO NO ESTA EN EL ARBOL: el sort nunca se porto en la
metodologia actual. u303 lo re-traza y lo porta de verdad.

Trazado (verificado insn a insn contra 0x65a40..0x65b5c, 0x138 B):
- Ancla GOT r5 = W(0x65b60)+pc 0x65a52 = 0x14462+0x65a52 = 0x79eb4;
  canario slot 0x792f4 (pool 0x65b64 = 0xfffff440).
- Selector de kind: jt uqi @0x6e990, lr = 0x65a7c, bytes
  {02,04,06,08} -> targets 0x65a80/84/88/8c (IDENTIDAD 0..3);
  pools 0x65b68/6c/70/74 = 0xfffff430/0xfffff5f8/0xfffff5fc/
  0xfffff9d8 -> slots GOT 0x792e4/0x794ac/0x794b0/0x7988c ->
  globals 0x123b49/0x122e07/0x120645/0x11ebc3; (unsigned)kind > 3
  (bhi @0x65a74) -> count = 0. kind == 3 (beq @0x65a64) ademas SE
  SALTA gatherOverlapItem.
- PLT confirmado POR RELOC JUMP_SLOT (type 22): 0x1ad04=memcpy,
  0x1ad10=memset, 0x1acb0=malloc, 0x1ad40=__stack_chk_fail.
- Algoritmo: selection sort ascendente sobre (s16)rec[0] (solo swap
  si elem_m > elem_ij signed), count RELEIDO de la global (param_2
  solo va al gather), indices paralelos u16 malloc(maxn*2) no
  observables (se liberan), canario omitido.

Port: `inven_sort_item_inven(arr, gather_n, maxn, kind)` en
inventory.c/inventory.h (sin env, sin hooks nuevos; gather real u137
llamada directo). Golden espejo: `tests/sortinv_test.py`, 22 checks
VERDE (4 kinds con global propia, kind 7, count 0x80 -> -128,
negativos, duplicados, vacios, re-lectura de count tras gather_n,
single). Contract: contract_inventory.md §22. NOTA u304: el gather_n
del caller real es el (s8)count actual, no 0 — ver §28.

Deja abierto: sortAllItemInven 0x65b78 (15 lineas, 4 llamadas a
sortItemInven con (global+1, 0, cap, kind)) sigue solo como hook
m->sort_all_item_inven en ingamemenu.c; su fila ASM-VERIFICACION
cita goldens del pipeline viejo (avisado a BRAVO).

## §28 Bloque 23 — sortAllItemInven 0x65b78 retrazado y PORTADO 1:1 + golden (u304)

Cierra el abierto de §27. Ancla GOT r4 = W(0x65bd4)+pc 0x65b80 =
0x14334+0x65b80 = 0x79eb4. Gate arg0 != 0 (beq @0x65b7e-80) -> stash
primero. 4 llamadas a sortItemInven con patron comun: r0 = *(GOT) =
base del array (stash 0x7977c->0x11ebc4, main 0x792e8->0x123b4a,
stuff 0x7961c->0x122e08, card 0x79314->0x120646), gather_n = (s8)
count ACTUAL via ldrsb (0x7988c/0x792e4/0x794ac/0x794b0 ->
0x11ebc3/0x123b49/0x122e07/0x120645), maxn 0x40/0x70/0x20/0x60, kinds
3/0/1/2. CORRECION sobre u303: gather_n NO es 0 (u303 lo documento
mal; corregido en §27 y contract §22). Consecuencia: el gather SI
corre para main/stuff/card con apilables reales (merge via
put_item); stash nunca (gate kind 3 del callee).

Port: `inven_sort_all_item_inven(with_stash)` en inventory.c/h.
Golden espejo: `tests/sortall_test.py`, 32 checks VERDE (4 escenarios
x 4 arrays x records+cur; ids no apilables en main/stuff/card ->
gather no-op demostrable no modelado; escenario 2 con 0x2c2 apilables
en stash discrimina el gate por composicion; with_stash=0; cur
0x80 -> (s8) doble). Contract: contract_inventory.md §23. Fila
0x65b78 ASM-VERIFICACION -> 1:1+golden | sortall_test.py (la fila
vieja citaba goldens del pipeline viejo).

## §29 Bloque 24 — releaseAllEffectObjects 0x66b80 + clearAllUiEffects 0x4b4b4 portados + golden (u305)

- releaseAllEffectObjects @0x66b80..0x66bb8 (0x38 B, capstone):
  reset del pool de efectos. Bucle @0x66b92-a6 (r4 = 0xb0<<3 = 0x580,
  paso 0x2c, 32 records): [rec+8] = -1 (movs r6,#1; rsbs r6,r6,#0;
  str r6,[r0,#8] @0x66b94/66b9e, r0 = off + *(GOT 0x79d8c) = 0x130a84)
  y *tab++ = 0 (stm r3!,{r5}, r5 = 0 @0x66b96/66ba0, tab = *(GOT
  0x79d90) = 0x130a04); cola: count = 0 (str r0,[r3] @0x66bae, GOT
  0x79d94 -> 0x130a00) y sort flag byte = 0 (strb @0x66bb6, GOT 0x79d98
  -> 0x1309fe). Confirma contract_combate §18.3 slot a slot. Port:
  zone_release_all_effect_objects(ZoneEffectPoolEnv*) en zone.c/h (los
  4 slots del pool via env).
- clearAllUiEffects @0x4b4b4..0x4b4ce (0x1c B, capstone): push {r3,lr}
  + 5 bl en orden fijo SIN pool ni GOT propia: initDamagePrint 0x46b80
  @0x4b4b6 (REAL hud_init_damage_print), clearMissile 0x4b494 @0x4b4ba
  (REAL skill_clear_missile), setShake 0x48124 con (0,0) @0x4b4be-c2
  (movs r0,#0; adds r1,r0 — real no portada como fn, hook del
  CombatEnv), releaseAllEffectObjects 0x66b80 @0x4b4c6 (REAL arriba),
  releaseAllSkillObjects 0x6b928 @0x4b4ca (REAL skill_release_all_
  objects) + pop. Port: zone_clear_all_ui_effects(ZoneClearUiEnv*) en
  zone.c/h con hooks inyectables + log de orden (patron u286); el hook
  z->hooks.clear_all_ui_effects de zone.h:44 queda como estaba (rayapp
  lo deja NULL; wiring del env real fuera de alcance, rayapp.c
  intocable).
- Golden: tests/clrui_golden.c + tests/clrui_test.py — 2 escenarios x
  5 checks = 10 VERDE (orden 1..5, shake (ud,0,0) con ud=0x1234abcd /
  hooks NULL -> shake no llamado, reset exacto del pool: 32 x
  [rec+8] == -1 con el RESTO de bytes intactos, 32 tab a 0, count 0,
  flag 0).

## §30 Bloque 25 — loadGamePlayingImgs 0x606a0 portado + golden (u306)

loadGamePlayingImgs @0x606a0..0x606b6 (0x18 B, capstone) es GEMEO de
freeGamePlayingImgs 0x606b8 (u286): push {r3,lr} + los MISMOS 5 bl a
los LOAD en el MISMO orden (0x603cc playing @0x606a2, 0x6048c
combatEffect @0x606a6, 0x60504 emoticon @0x606aa, 0x6057c itemIcon
@0x606ae, 0x605f4 skillIcon @0x606b2) + pop. Port:
zone_load_game_playing_imgs(ZoneLoadImgsEnv*) en zone.c/h (mismo env y
patron que zone_free_game_playing_imgs). Golden:
tests/lgpi_golden.c + tests/lgpi_test.py — orden 1..5 (1 check VERDE).

## §31 Bloque 25 — drawKeyInfo 0x3d2bc portado + golden (u307)

drawKeyInfo(idx, x, y) @0x3d2bc..0x3d30c (0x50 B, capstone insn a insn):
- Gate: bl 0x691b4 isThisTouchPhone; cmp/bne 0x3d2fe -> salida si != 0.
- idx -= 0x23 (subs @0x3d2ce); cmp r4,#0x16; bhi 0x3d2dc salta el ldrsb
  con r0 = retorno del gate (= 0); si no, ldrsb r0 = tabla s8 de 23
  bytes @.rodata 0x77819 (verificada: [6,0,0,0,0,0,0,5,0,0,0,0,0,0,1,0,
  2,0,0,0,3,0,4]).
- Cola @0x3d2dc: r3 = W(0x3d308)=0x3bfd6 + pc 0x3d2e6 -> GOT 0x792bc
  (R_ARM_RELATIVE addend 0x11c7b4 — struct .bss baseImg de la forja,
  globals.md L323 / contract_hud §19.1); r3 = [r3+0x50] (atlas, runtime);
  GRP_DrawSubImage @0x69618 con r0=x r1=y r2=r3=0xb, pila [sp]=atlas
  [sp+4]=r0*11 [sp+8..0x10]=0 -> icono 11x11, sub-rect (off*11, 0).
- CORRECCION de metadata: minimap.h:14 (u-sin-numero) decia
  "drawKeyInfo(0x33,...) se omite (solo touch, deuda)" — falso; portado
  en esta unidad. ASM-VERIFICACION fila 0x3d2bc tenia target minimap.h
  "1:1 | -" (stale, sin port) — actualizado.
- Port: minimap_draw_key_info(vp, idx, x, y, key_atlas, atlas_w, atlas_h)
  en minimap.c/h; key_atlas = campo +0x50 del struct 0x11c7b4 (runtime,
  lo suministra el llamador); iw/ih explicitos (el binario los lee de la
  cabecera de imagen dentro de GL_DrawSubImage).
- Golden: tests/keyinfo_golden.c + tests/keyinfo_test.py — 28 checks
  VERDE (gate touch, 23 entradas de tabla por pixel, 2 fuera de rango ->
  icono 0, rect destino exacto 11x11).

## §32 Bloque 25 — freeCutSceneImage 0x471d8 portado + golden (u308);
## re-trazado loadDialogHeadImg 0x4a0b8

freeCutSceneImage @0x471d8..0x47202 (0x34 B, capstone insn a insn):
- Bucle do-while (0x471e4..96): r6=0; r5 = r6 + *(GOT 0x79994) (addend
  verificado = 0x110008 = dynsym `cutSceneImage`, 24 B = 6 slots word);
  slot != 0 -> bl 0x6cc84 GL_DestroyTexture + slot = 0 (str 0x471f0);
  r6 += 4 hasta 0x18 (6 iteraciones).
- Cola (0x471f8..00): r3 = lit @0x47208 + pc 0x47200 -> GOT 0x79458
  (addend 0x10670c, tick de campo s32 compartido con la familia u287);
  *(0x10670c) = 0.
- Port: zone_free_cutscene_imgs(slots, counter, ZoneFreeImgsEnv*) en
  zone.c/h — reutiliza free_img_slots (patron u287). Golden
  tests/csi_golden.c + tests/csi_test.py — 8 checks VERDE (mixto con
  orden de destroy, vacio con tick a 0, 6 llenos en orden, hooks NULL).

loadDialogHeadImg @0x4a0b8..0x4a0ec (0x48 B) — RE-TRAZADO (confirmacion
de adaptacion, rayapp.c intocable):
- ASM insn a insn: push; r4 = lit @0x4a0f0 + pc 0x4a0c0 -> GOT 0x798b8
  (addend 0xb82ac = INGAMEMENU_STATUS_STR .data; el dword [0] reutilizado
  como handle del retrato); bl 0x4a09c freeDialogHeadImg (1:1+golden,
  dialog.c); si *(0xb82ac) != 0 -> return (ya cargado).
- Si no: buffer = *(GOT 0x79228) = 0xc09ee GAME_VERSION (QUIRK: scratch
  de ruta, patron contract_save §9); fmt @rodata 0x76ebe =
  "res/dialogHead/dialogHead_%d.png"; idx = (s8)*(*(GOT 0x796ac) =
  0x10e998 heroSel/dialogImgNumber); sprintf (PLT 0x1ad34) + createImage
  @0x60280(out 0xb82ac, path).
- El port (rayapp.c dlg_load_head) es ADAPTADO, no insn-a-insn: caching
  por idx (vs. check de handle no-cero del asm), free incondicional, idx
  por parametro (vs. leer dialogImgNumber del global), assets_root
  prefix, image_load_png (vs. createImage). Semantica observable
  equivalente para el flujo del juego. Fila 0x4a0b8 actualizada a
  "adaptado (re-trazado u308)". Divergencias documentadas, sin cambio de
  codigo (rayapp.c intocable por orden).

## §33 Bloque 25 — settingDisplayTxt 0x48ff8 portado + golden (u309)

settingDisplayTxt(str, color) @0x48ff8..0x49078 (0x90 B, capstone insn a
insn) — productor de la cola de anuncios que updateDrawWar @0x4eec4
(u269) rota:
- Globals: displayList 0x110a3a (150 B, GOT 0x799c4; addend verificado),
  displayColor 0x110adc (12 B, GOT 0x79384), displayCount 0x110ad0
  (12 B, GOT 0x79388) — los mismos campos msg/timer/shift del WarEnv del
  port (war.h u269). strcpy = PLT 0x1ad28 (resolucion u303).
- Pagina destino: primera con primer byte a 0 (ldrb [0] @0x4900a,
  [0x32] @0x4901c, [0x64] @0x49026); el asm SOLO mira el byte 0 de cada
  pagina (no hay flag de ocupacion aparte).
- Camino normal (0x49032-6): strcpy(msg + page*0x32, str); displayColor
  [page] = color (lsls #2); displayCount[page] = 0.
- Camino lleno (0x4904a-6): strcpy(line0, line1); strcpy(line1, line2);
  shift[0]=shift[1], shift[1]=shift[2], timer[0]=timer[1],
  timer[1]=timer[2]; strcpy(line2, str); shift[2]=color; timer[2]=0.
  Los strcpy desplazan solo hasta el NUL (resto de la linea intacto).
- Port: war_setting_display_txt(WarEnv*, const char*, int) en war.c/h.
  Fila 0x48ff8 decia target zone.h "1:1 | -" (stale, sin port) ->
  1:1+golden | settxt_test.py.
- Golden: tests/settxt_golden.c + tests/settxt_test.py — 12 checks VERDE
  (llenado 0/1/2, shift completo con contenido y shift/timers, timers de
  paginas 0/1 intactos en camino normal, byte-0-solo -> pagina 2).

## §34 Bloque 25 — re-trazado eventGateCheck 0x24658 (u310): corrección
## off-by-one del scan + golden

eventGateCheck @0x24658..0x2471c (0xc4 B = dynsym, capstone insn a insn):
- Récords crudos de 0x100 B en *(GOT 0x79494) = 0x106a36 (dynsym
  `tempEventString`, 32512 B; globals.md L200); count en *(board+0x5368)
  (ldr [r0,0x5368] @0x24660, lit @0x2470c); r4 = i*0x100 (adds #1 + adds
  #0xff @0x246fe-02); r1 = índice.
- trig[0] (s16 rec[0]) == 2 (cmp @0x24674); sub = u16 rec[2] (ldrh
  @0x24678).
- Camino sub==0 (rec[2]==0): ncond = (s16)rec[6] con mask -1->0 (mvns/
  asrs @0x24684-88); scan j < limit: short crudo en
  rec[ncond*10 - 1 + 10*j] (r2 = base + i*0x100 + ncond*0x14, read en
  r2-2+0x14*j @0x246aa-ae) == 0xe -> UNA escritura por record:
  *(u16*)(map + 2 + 2*(trig[3]*0x33 + trig[4] + 0x196c)) = 200
  (0x246b4-ce; 0x196c = lit @0x24714), y para (b 0x246fe). Para j=0 el
  short es cond[ncond-1].b y para j>=1 es instr[j-1].b — el binario NO
  llega a instr[limit-1].b. Con ncond==0 lee el short -1 (último short
  del record anterior, buffer 0x100).
- Camino sub==2 (rec[2]==2): trig[3] >= 0 y trig[4] >= 0 (blt
  0x246e4/ec) -> map[0x4728 + 4 + trig[3]*0x33 + trig[4]] = 0x7f
  (strb @0x246fc; 0x4728 = lit @0x24718).
- CORRECCIÓN del port (event.c event_gate_check): el scan portado leía
  instr[j].b (llega a instr[limit-1].b y no mira cond[ncond-1].b) —
  off-by-one respecto al binario. Corregido a raw[ncond*10-1+10*j]
  con guardas (o < 0 || o >= nraw -> skip; divergencia documentada del
  caso ncond==0). Camino sub==2 y escrituras ya eran 1:1.
- Golden: tests/gate_golden.c + tests/gate_test.py — 5 checks VERDE
  (puerta 200 con match en cond[0].b, sin escritura cuando el match
  cae en instr[limit-1].b, bloqueo 0x7f, trig[0]!=2 no-op).
- Fila 0x24658 -> 1:1+golden | gate_test.py.

## §35 Bloque 25 — re-trazado drawGameUIBaseWidthBox 0x61208 (u311):
## confirmación 1:1 del port + golden de geometría

drawGameUIBaseWidthBox(x, y, w, img, cfg) @0x61208..0x6131c (0x114 B =
dynsym 276, capstone insn a insn): 9-slice horizontal dirigido por cfg
(r4 = arg5): [0]=srcx base, [4]=srcy, [8]=cap_off, [0x10]=edge,
[0x14]=slice_h, [0x18]=tile, [0x24]=alpha (GRP_SetAlpha @0x69230 antes de
cada grupo), cfg[0x20]=align. Geometría verificada:
- Borde izq: GRP_DrawSubImage(x, y, edge, slice_h, img, srcx, srcy, 0,
  cfg[0x20]) @0x61240.
- Borde der: (x + w - edge, y, edge, slice_h, img, srcx + cap_off -
  edge, srcy, 0, cfg[0x20]) @0x61274.
- Medios: n = (w - 2*edge) / tile (__aeabi_idiv 0x6e9b8 @0x61284); tiles
  (x + edge + i*tile, y, tile, slice_h, img, srcx + edge, srcy, 0,
  cfg[0x20]) @0x612be — src fijo (patrón repetido).
- Restos: rem = (w - 2*edge) % tile (__aeabi_idivmod 0x6ea94 @0x612cc);
  (x + edge + n*tile + i, y, 1, slice_h, img, srcx + edge, srcy, 0,
  cfg[0x20]) @0x6130e.
- El port grp_ui_width_box (skin duro caso 0xf: edge 0x1b, slice 0x20,
  tile 7, src (0,0), cap 0x3c, alpha 0xff) REPRODUCE la geometría exacta
  (confirmado insn a insn). Divergencias documentadas (comentarios
  grp.c): el cfg del original es el global .bss 0x11c8b4 y align viene
  de cfg[0x20]; el port pasa align 0 y alpha fijo por caso.
- Golden NUEVO (no existía directo): tests/wbox_golden.c +
  tests/wbox_test.py — espejo independiente en Python de la geometría:
  3200 px, checksum 6163488, muestras izq/der/medio/resto/fuera
  (2 checks VERDE). Fila 0x61208 -> 1:1+golden | wbox_test.py.

## §36 Bloque 25 — re-trazado drawGameUIBase4EdgeBox 0x60ea8 (u312):
## confirmación 1:1 del port + golden de geometría; espejo event_test
## actualizado al scan real del binario

drawGameUIBase4EdgeBox(x, y, w, h, img, cfg) @0x60ea8..0x61206 (0x360 B =
dynsym 864, capstone insn a insn): 9-slice completo dirigido por cfg
(r4 = arg6): [0]=srcx, [4]=srcy, [8]=cap_x, [0xc]=cap_y, [0x10]=edge,
[0x14]=slice_h, [0x18]=htile, [0x1c]=vtile, [0x24]=alpha (GRP_SetAlpha
0x69230 antes de cada grupo), [0x28]=color de fill (GRP_SetColor 0x69228),
cfg[0x20]=align/flag de fill (byte).
- Esquinas: TL (x, y, edge, slice_h, srcx, srcy, align 0) @0x60ee6; TR
  (x + w, y, ..., srcx + cap_x - edge, srcy, align 2) @0x60f18 — el
  align 2 del GRP desplaza x -= w (borde derecho efectivo x+w-edge); BL
  (x, y + h, ..., srcx, srcy + cap_y - slice_h, align 6) @0x60f48; BR
  (x + w, y + h, ..., align 8) @0x60f78.
- Fill SOLO si cfg[0x20] == 0 (cmp/bne @0x60f8e): GRP_SetColor([0x28]) +
  GRP_FillBox(x + edge, y + slice_h, w - 2e, h - 2s, cfg[0x20],
  cfg[0x20]) @0x69370/bl 0x60fb0.
- Tiras horizontales (par top/bottom por iteración): n = (w - 2e) /
  htile (idiv 0x6e9b8); top (x + edge + i*htile, y, htile, slice_h,
  srcx + edge, srcy, 0) @0x60ff6; bottom (mismo x, y + h - slice_h,
  srcx + edge, srcy + cap_y - slice_h) @0x61038. Restos 1px (par)
  @0x61086/610cc.
- Tiras verticales (par izq/der): nv = (h - 2s) / vtile; izq (x, y +
  slice_h + k*vtile, edge, vtile, srcx, srcy + slice_h, 0) @0x61116;
  der (x + w - edge, ..., srcx + cap_x - edge, srcy + slice_h) @0x6115c.
  Restos 1px alto (par) @0x611aa/611fa.
- El port grp_ui_box (skin base_1 30x30: edge = slice_h = 10, htile =
  vtile = 10, cap_x = cap_y = 0x1e, fill por caso) REPRODUCE la
  geometría y el ORDEN exactos (esquinas -> fill -> tiras H par ->
  restos H -> tiras V par -> restos V). Divergencias documentadas: fill
  incondicional en el port vs gate cfg[0x20]==0 del asm; alpha por caso.
- Golden NUEVO: tests/ebox_golden.c + tests/ebox_test.py — espejo
  independiente en Python (con los desplazamientos de align 2/6/8 del
  binario): 2332 px, checksum 2661762, muestras TL/TR/BL/BR/fill/tira
  (2 checks VERDE). Fila 0x60ea8 -> 1:1+golden | ebox_test.py.
- CONSECUENCIA de u310: el espejo de referencia de tests/event_test.py
  (sim_ref) usaba el scan viejo (instrs[j].b) y divergía del port
  corregido en 169 mapas. Actualizado al scan real del binario
  (raw[ncond*10-1+10*j] == 0xE, con skip del short -1) -> 556/556
  mapas iguales. RESULTADO: OK.

## §37 Bloque 25 — re-trazado runEventOneLine 0x275b8 (u313): port
## confirmado 1:1 en lógica; QUIRK de direccion del binario documentado

runEventOneLine(ev, slot) @0x275b8..0x276b0 (0x128 B = dynsym 296,
capstone insn a insn):
- Entrada: *(u32*)(ev + 0x5374) = 0 (match_count, str @0x275c0, lit
  @0x276b4 = 0x5374).
- Loop i (r5 = i, bound = [sp+4]... bound leído de [ev+0x5368]? no:
  cmp r5, [ev + lit 0x276d8 = 0x5368] @0x27682-84 — el bound del loop de
  records es *(u32*)(ev+0x5368), no ev->set.count; en el port el count
  viene del set parseado, mismo valor).
- Comparación: rec base = *(GOT 0x79494) (tempEventString) + i*0x100;
  los 6 shorts del trigger se comparan contra el slot del ring leído en
  ev + 0x5470 + i*0xc + {6,8,10,12,14,16} (ldrsh [r0,#6] con [sp]
  avanzando +2: lits 0x5470/72/74/76/78/7a) — es decir, el binario lee
  el trigger del ring con base desplazada +6 bytes; en el port el ring
  es ring[slot][0..5] con putEvent consistente (misma semántica,
  indexing autoconsistente, validado por eventsim 556 mapas).
- Match completo: bl 0x24890 checkEvent(ev, i, 1); si != 0 ->
  matches[count++] = (u16)i — ESCRITO en ev + 2*(count + 0x29bc) =
  0x5378 + 2*count (lit @0x276d4 = 0x29bc, strh @0x27672).
- Drenaje: for j < *(u32*)(ev+0x5374): bl 0x262ec runResult(ev,
  *(u16*)(ev + 0x5376 + 2*j)) — lits @0x276dc = 0x5376 y @0x276b4 =
  0x5374. QUIRK DEL BINARIO: escribe matches en base 0x5378 pero los
  LEE en base 0x5376 (offset -2): j=0 lee la mitad alta de match_count
  (siempre 0) -> runResult(ev, 0), y el ÚLTIMO match nunca se ejecuta.
  El port (event_run_one_line) drena matches[j] escritos y leídos en el
  mismo índice (semántica idealizada, sin el quirk). DECISIÓN
  (acción por defecto, conservadora): NO replicar el quirk — replicar
  la lectura basura requeriría modelar runResult(0) con semántica de
  record 0 y la pérdida del último match, comportamiento no observable
  como intencional y no cubierto por evidencia de juego; DOCUMENTADO
  aquí. Si el COORD pide réplica estricta, es un cambio local en
  event_run_one_line.
- Golden: sin golden directo (la unidad es un re-trazado); la lógica del
  port está cubierta por tests/event_test.py eventsim (556/556 mapas) y
  los goldens de putEvent/runResult.
- Fila 0x275b8 -> 1:1 (re-trazado u313, quirk documentado) | event_test.py.

## §38 u314 — GameMainInit @0x23098 (0x40 B, ELF; Ghidra 0x33098)

- Wrapper de arranque: push {r3,lr}; 4 literales y 3 bl; pop {r3,pc}.
- Literales (todos R_ARM_RELATIVE, type 23 sym 0, addend = global ELF, leído del
  contenido del .got): GOT 0x791f8 -> **SCRWIDTH 0x1ec190**; GOT 0x79200 ->
  **SCRHEIGHT 0x1ec18c**; GOT 0x791f4 -> **REAL_LCD_WIDTH 0x1ec1a0**; GOT
  0x791fc -> **REAL_LCD_HEIGHT 0x1ec19c** (nombres dynsym; SCRHEIGHT/REAL_LCD_*
  son dword, SCRWIDTH es puntero dword — se desreferencia igual).
- Secuencia exacta: **GL_Init @0x6c7b0(\*SCRWIDTH, \*SCRHEIGHT,
  \*REAL_LCD_WIDTH, \*REAL_LCD_HEIGHT)** (args r0-r3 @0x230a6..0x230b8) +
  **GL_FontInit @0x6c2b8()** (@0x230c0) + **startGameInit @0x22934()**
  (@0x230c4). startGameInit ya trazado (setLocaleType + setGameStatus* +
  setGamePlayStatus 1 @0x106758, ver boot.h).
- Estado del port: el port NO modela este wrapper como función — el init de GL
  vive en rayapp (main loop del host, raylib window). La secuencia del binario
  queda documentada aquí como referencia de orden de inicialización:
  GL_Init -> GL_FontInit -> startGameInit (locale/estado). boot.h corregido
  (antes describía solo startGameInit/setLocaleType, sin GL_Init/GL_FontInit).
- Sin cambio de código portado; sin golden (wrapper de init, sin lógica).
- Fila 0x23098 -> 1:1 (re-trazado u314, c05 §38) | -.

## §39 u315 — drawDetailMiniMap2 @0x3d4f8 (0x348 B, ELF; Ghidra 0x4d4f8)

Re-trazado insn a insn con correcciones REALES al port (el binario manda):

- **Estructura**: push/sub sp 0x44; SetColor(0x6b5518) @0x3d516 (entrada,
  persiste); X0 = *CX (0x1ec188, GOT 0x79210) - 0x43; Y0 = *CY (0x1ec184,
  GOT 0x79214) - 0x3c; cur = MAP_DATA (0xbe2d6, GOT 0x79508, addend
  EXACTO verificado en .rel.dyn) + (s16)currentFieldMap (0x110efe, GOT
  0x79324) * 0x24; count = (s16)cur+0x1c; gate count <= 0 -> fallback;
  gate (s8)byMinimapType (0x10e999, GOT 0x79774) == 0 -> fallback.
- **CORRECCION 1 (campos MAP_DATA)**: el port leia +0x14 (grupo; en los
  datos es constante 1000 -> gate siempre pasado), +0x16 (pos), +0x18
  (conn), +0x1a (flag). El binario lee **+0x1c** (grupo, valores 0..N en
  los datos), **+0x1e** (pos de rejilla), **+0x20** (conector), **+0x22**
  (flag). La nota de minimap.h "puntero desplazado +8" era FALSA: la
  relocations del GOT 0x79508 apunta a 0xbe2d6 exacto. Corregidos los 4
  accessors y minimap.h.
- **CORRECCION 2 (centrado de la rejilla)**: el binario posiciona con X0/Y0
  = CX/CY - 0x43/0x3c CONSTANTES (sin termino de textura); el port sumaba
  cx - tex_w/2 y cy - tex_h/2 adicionales. Corregido: bx = cx - 0x43 +
  0x23*(pos%4), by = cy - 0x3c + 0x23*(pos/4) (@0x3d564..0x3d598, div/mod
  por 4 con magic 0x80000003 y fixup con signo).
- **CORRECCION 3 (diagonales espejadas)**: switch __gnu_thumb1_case_uqi
  @0x3d5a6 (bl 0x6e990; tabla de bytes @0x3d5aa = 05 0c 14 1b 23 33 43
  4a 52 5a, destinos = 0x3d5aa + 2*byte) sobre conn-1, casos 0..9. Los 4
  casos diagonales del port tenian los endpoints espejados verticalmente.
  Geometria correcta (insn a insn): case 7: (X-12,Y-12)->(X+2,Y+2);
  case 8: (X-12,Y+38)->(X-2,Y+24); case 9: (X+24,Y-2)->(X+38,Y-12);
  case 10: (X+24,Y+24)->(X+38,Y+38). Los 6 casos rectos confirmados 1:1.
  draw_line del port extendido con Bresenham (antes dibujaba VERTICAL en
  diagonales; GRP_DrawLine = GL_LINES, rasterizacion aproximada —
  divergencia documentada).
- **CORRECCION 4 (cajas)**: el port usaba minimap_ui_box (fill completo +
  borde negro 2px) donde el binario usa grp_fill_box/grp_draw_box con
  modes: seleccionado = FillBox(bx+1,by+1,0x18,0x18,align 0,mode 1)
  0xcaa27c + FillBox(bx+5,by+5,0x10,0x10,0,1) 0xffe3a1 + DrawBox(bx,by,
  0x1a,0x1a,0,mode 2) 0x8e7652 + pulso SetAlpha + DrawBox(bx-1,by-1,
  0x1c,0x1c,0,mode 1) 0xffffff; generico = 0x8a6e3c/0xa38755/0x715c3c
  mismos modes. Pilas del asm: [sp]=0 (align), [sp+4]=1/2 (mode).
  Sustituido por grp_set_color + grp_fill_box/grp_draw_box (ports 1:1).
- **Pulso**: idivmod(*g_nGameCounter (0x1ea100, GOT 0x79250), 12)
  @0x3d6dc (blx __aeabi_idivmod 0x6ea94); rem<=5: alpha = 20*rem+10; si
  no: 250-20*rem. Port ya correcto (tick % 12; rayapp pasa frame_no).
- **Marcador del lider** @0x3d70a: GRP_DrawSubImage 0x69618(bx+0xd,
  by+0xd, 13, 14, [sp]=*(baseImg (0x11c7b4, GOT 0x792bc)+0x64), [sp+4]=
  heroID (0x11c5a1, GOT 0x794a4, s8)*13, [sp+8]=0, [sp+0xc]=4 (align,
  centrado), [sp+0x10]=0). El port mantiene placeholder rojo 5x5
  (atlas baseImg sin portar) — adaptacion documentada.
- **Flag icono** @0x3d78e: si (s16)rec+0x22 == 0 -> GRP_DrawImage 0x6964a
  (*(gamePlayingImg (0x11c670, GOT 0x792d4)+0x10c), bx+0xd, by+0xd,
  r3=4, [sp]=0). Deuda mantenida (textura UI sin portar), condicion
  documentada.
- **Fallback** @0x3d7c0 (count<=0 o byMinimapType==0): drawDetailMiniMap
  0x3d30c(*CX - (*m_nMiniMapWidth (0x10eae4, GOT 0x79844) >> 1), *CY -
  (*m_nMiniMapHeight (0x10eae0, GOT 0x79848) >> 1), r2=1) @0x3d7da. El
  camino r2=1 de 0x3d30c (trazado aqui como bonus): draw 0x69668(x, y,
  m_nMiniMapWidth, m_nMiniMapHeight, textura) = textura COMPLETA centrada
  + marcador: DrawSubImage(x + leader_px*m_nMiniMapWidth/mapW, y +
  leader_py*m_nMiniMapHeight/mapH, 13, 14, *(baseImg+0x64), heroID*13, 0,
  align 4) con leader = *(s16)(unidad+0x92/0x94) y divisor = (s16) del
  struct 0x116508 (GOT 0x79420) +0x5158/+0x515a (map pixel size). Port:
  mm_blit_full + placeholder rojo, dentro del gate group<=0. m_nMiniMap
  Width/Height <-> mm->tex_w/tex_h (dims px de la textura). Quedado: el
  gate byMinimapType del binario se modela a nivel caller
  (g_mm_overlay_on); trazar drawMiniMap 0x51098 para confirmar orden.
- **Golden nuevo**: tests/mm2_golden.c + mm2_test.py (espejo Python
  independiente: fase fallback cur_map=0 y fase grupo 35 de MAP_DATA
  (7 records, diagonal conn=7 en rec 142), painted/checksum + 12
  muestras) — 4 checks VERDE.
- Fila 0x3d4f8 -> 1:1 (re-trazado u315, c05 §39) | mm2_test.py.

## §40 u316 — getSetNameDefineIdx @0x5c258 (0x5e4 B, ELF; Ghidra
## 0x6c258): re-trazado completo, default del port corregido
- Trazado insn a insn (dump capstone completo, 714 lineas). Prologo:
  bl 0x58d48 -> gate `(s8)unit[0] == (s8)*(u8*)*(GOT 0x79314)` (tipo
  heroe), [sp+4] = resultado; [sp] = arg2 (modo). Dispatch uhi
  (0x6e9a4 = __gnu_thumb1_case_uhi, tabla u16 @0x5c27a =
  [0004, 0242, 0242, 029c], target = 0x5c27a + 2*entry) sobre arg2+1:
  modo -1 -> dispatch por estado; 0/1 -> 0x5c6fe; 2 -> 0x5c7b2; >=3 ->
  exit 0x5c822 (return r3). Los modos 0/1/2 NO estan portados (los
  callers del port solo usan modo -1) — quedado documentado.
- Dispatch por (s8)unit[0x96] (switch uqi 0x6e990, tabla bytes
  @0x5c2e2): 0/0x2d -> 0x5c2e2; 1,3 -> 0x5c35a; 2 -> 0x5c38e;
  4 -> 0x5c482; 5 -> 0x5c568; 0xb -> 0x5c31a; 0xc -> 0x5c69c;
  0xe -> 0x5c4e4; default -> 0x5c6be.
- Formula comun (tail 0x5c5d8/0x5c5e0): resultado = (s8)DEF[set]
  [0x388 + 0x42*block + frame], DEF = animDataDefine array (GOT slot
  0xfffffa7c -> 0x79930), set = (s16)unit[4], frame = (s16)unit[0xac]
  % len, len = getArrayDataLength 0x45d30 (fila del bloque, cap 0x42)
  = n de frames del bloque. Cache global *(GOT 0xfffff950 -> 0x79504).
- Cadenas verificadas EXACTAS contra paperdoll_state_block_full:
  1/3: dir+4 -> 4 -> dir -> 0; 2: dir+8 -> 8 -> dir+4 -> 4 -> dir -> 0;
  4: 12 -> 0; 5 heroe: dir -> 0 (frame = counter%len); 5 no-heroe:
  12+dir -> 12 -> dir -> 0 con frame = row[4] si counter<=1 (r1=4 en
  0x5c672) y row[len-1] (lit 0x387 @0x5c694) si counter>1; 0xb/0xc:
  16+dir sin fallback, frame = getHeroSkillMotionAnimNumber 0x58d68
  (= Ghidra 0x68d68) o 0x5c184/0x5c0bc si el gate 0x58d48 da 0;
  0xe: 12+dir -> 0.
- **CORRECCION**: el port fundia el caso 0/0x2d del binario (0x5c2e2:
  bloque dir con fallback 0) con el default; el default REAL
  (0x5c6be) = bloque 0 FIJO sin cadena (len = ADL(DEF[set]+0x388), sin
  fallback; frame = counter%len). Port corregido: case 0/0x2d con
  cadena dir->0, default = b=0. Cabecera de paperdoll_state_block_full
  reescrita con la traza completa.
- Quedado: frame del estado 5 no-heroe (counter<=1 -> frame 4) vive en
  el frame-domain de rayapp, no en paperdoll.c — documentado, no
  replicado aqui.
- **Golden nuevo**: tests/gsdi_golden.c + gsdi_test.py (espejo Python
  independiente de las cadenas; AnimData sintetico con 3 configs de
  longitudes: all-full, solo-bloque-0, holes 4-7/12-15; 11 estados x
  4 dirs x 2 hero x 3 configs) — 264 checks VERDE.
- Fila 0x5c258 -> 1:1 (re-trazado u316, default corregido, c05 §40) |
  gsdi_test.py.

## §41 u317 — drawDialog @0x4ac54 (0x338 B, ELF; Ghidra 0x5ac54,
## dynsym size 824): re-trazado insn a insn; fila ASM corregida (el
## port NO es 1:1 aquí: adaptación funcional en rayapp.c)
- Trazado completo (tools/fase0_dis2.py 0x4ac54 0x4af8c, 371 líneas
  + pool). GOT base r5 = 0x4ac60 + 0x2f254 = 0x79eb4 (add r5,pc).
- Gate de entrada @0x4ac5e-66: *dialogueCounter (0x110938, GOT
  0x799e8) > 0 → return inmediato (emoticon activo tapa el diálogo;
  consistente con §9/ESTADO-ALFA 1090).
- Base: r6 = &SCRWIDTH (0x1ec190, GOT 0x791f8); r4 = &currentDialogNum
  (0x110870, GOT 0x793ac); [sp+0x1c] = dialogHeadNumber (0x110954,
  GOT 0x79a00, s16[49]); r7 = baseImg (0x11c7b4, GOT 0x792bc).
- **Rama A** (*dialogBlackFlag 0x110953 != 0, @0x4ac90):
  GRP_SetColor(0) 0x69228 + GRP_FillBox(0, 0, SCRWIDTH, SCRHEIGHT,
  align 0, mode 0) 0x69370 — fundido a negro completo → tail.
- **Rama B** (*dialogSpotFlag 0x110952 != 0, @0x4acaa): GRP_SetColor
  (0xffffff); *tempDialogLine (0x1109b8, GOT 0x79a08) =
  dialogBlockDPTR[idx] (0x110874 + 4*idx, GOT 0x79a04); head =
  (s16)dialogHeadNumber[idx]:
  - head == 0x6a @0x4acca: *dialogMonologueEnd (0x110950, GOT 0x799f0)
    = (u8)drawCharString 0x624c4(0xffffff, CX - dialogWidth/2,
    CY-0x32, dialogWidth, [sp]=0x14) (dialogWidth 0x11093c, GOT
    0x79438; CX/CY 0x1ec188/0x1ec184 GOT 0x79210/0x79214).
  - head == 0x6b/0x6e @0x4acfa: GL_SetFontType(3) 0x6c278;
    drawTextImage 0x622cc(*tempDialogLine, CX-0x6e, CY-0x19, 0xdc,
    [sp]=0x1e); GL_SetFontType(1); a = (s8)dialogueBlackCounter
    (0x110951, GOT 0x799ec): a > 0x23 → a -= 0x23; a <= 4 →
    a = 5-a; (5..0x23 → sin efecto); GRP_SetBufOPLevel(a) 0x692b0;
    GRP_BufferEffect 0x69968(0, CY-0xa, SCRWIDTH, 0x28, [sp]=5,
    [sp+4]=*g_cBackBuffer (0x1d64a8, GOT 0x7947c)).
  - tail común @0x4ad5a: GRP_DrawImage 0x6964a(*(baseImg+0x78),
    SCRWIDTH-0x3c, 2, 0, [sp]=0).
- **Rama C** (ambas flags 0, @0x4ad6c): head = (u16)dialogHeadNumber
  [idx]; head > 0x121 → solo tail. (s16)head <= 0xe @0x4ad7c-84:
  REMAP por heroID (0x11c5a1, GOT 0x794a4): 1 → 5; 2 → 0xa; 0 → 0;
  otro → sin escritura; strh a dialogHeadNumber[idx] @0x4ada4.
  head = (s16) re-leído @0x4adac.
  - x = [sp+0x14] = 0; si head > 0xb y *dialogHeadImg (0x11085c, GOT
    0x798bc) != 0 @0x4adb4: x = SCRWIDTH - MC_grpGetImageProperty
    0x6bff2(img, 0) (ancho) — retrato alineado a la derecha.
  - Cabeza @0x4adce: si (u8)dialogImgNumber (0x7d110, GOT 0x796b0)
    <= 0x7f y *dialogHeadImg != 0: h = prop(img, 1); y = SCRHEIGHT -
    h - (x != 0 ? 0x64 : 0); (s8)cutSceneEffectGray (0x106994, GOT
    0x794f0) == 3 → GRP_DrawImageEX 0x69736(img, x, y, 0, [sp]=3,
    [sp+4]=0); si no GRP_DrawImage(img, x, y, 0, [sp]=0).
  - Caja @0x4ae2e: drawGameUIDialogueBox 0x618ac(CX, SCRHEIGHT,
    SCRWIDTH, 0x64, [sp]=7, [sp+4]=0xe, [sp+8]=1).
  - Texto @0x4ae4c: textimg = *(baseImg+0x68); tw = prop(textimg,0);
    th = prop(textimg,1); si x != 0 → x = SCRWIDTH - tw; y =
    SCRHEIGHT - 0x64 - th; GRP_DrawImage(textimg, x, y, 0, [sp]=1).
  - Nombre @0x4ae8a: GRP_SetColor(0xf9c408); cx = x + tw/2; cy =
    y + th/2; GL_SetFontType(2); GL_DrawString 0x6c414(CHAR_NAME
    (0x102210, GOT 0x797e0) + 0x39*head, cx, cy, 4) — clave de
    strtable en +8 del record (contract_events §0x102210).
  - Línea @0x4aec6: GRP_SetColor(0xefdcb0); *tempDialogLine =
    dialogBlockDPTR[idx]; drawTextImage(*tempDialogLine,
    dialogStartX (0x110944, GOT 0x79430), dialogStartY (0x110940,
    GOT 0x79434) - 6, dialogWidth, [sp]=0x2d); GL_SetFontType(1).
- Nombres de globals: TODOS verificados en .dynsym (dialogueCounter,
  dialogBlackFlag, dialogSpotFlag, dialogHeadNumber, dialogBlockDPTR,
  tempDialogLine, dialogHeadImg, dialogImgNumber, dialogStartX/Y,
  dialogWidth, dialogMonologueEnd, dialogueBlackCounter, g_cBackBuffer,
  cutSceneEffectGray, CHAR_NAME, baseImg, heroID, CX/CY/SCRWIDTH/
  SCRHEIGHT). Funciones: GRP_SetColor/FillBox/DrawImage/DrawImageEX/
  SetBufOPLevel/BufferEffect, GL_SetFontType/GL_DrawString,
  MC_grpGetImageProperty, drawCharString, drawTextImage,
  drawGameUIDialogueBox — todas dynsym.
- **[CORRECCIÓN u-BM5.71, 2026-12-17]**: (1) el 1er arg de drawCharString
  0x624c4 en el caso 0x6a es dialogBlockDPTR[idx], NO 0xffffff — esta
  sección lo errató; verificado en el cuerpo de drawCharString (@0x624ce
  adds r7,r0,#0; @0x624fc ldrb r2,[r7,r3]: lee bytes de la cadena). (2) El
  orden (CX, SCRHEIGHT, SCRWIDTH, 0x64) de la caja 0x618ac está CONFIRMADO
  insn a insn (@0x4ae2e-48: r1=*(0x1ec18c) SCRHEIGHT, r2=*(r6) SCRWIDTH).
  Port 1:1 + golden 123 checks en port/src/raydlg.c (raydlg_draw_dialog),
  ia-read/ESTADO-BRAVO.md u-BM5.71.
- **Estado del port**: la fila ASM decía "1:1 | -" (pre-Fase 2, sobre-
  afirmación). El port renderiza el diálogo SOLO como adaptación
  funcional en rayapp.c:3700-3742 (panel fe_* propio, retrato
  g_dlg_head, placa de nombre, sin dialogBlackFlag/dialogSpotFlag, sin
  BufferEffect, sin monólogo drawCharString, sin remap por heroID, sin
  drawGameUIDialogueBox real). Corrección de fila aplicada; port 1:1
  QUEDADO (rayapp.c intocable por regla de la jornada; la lógica
  vive íntegra en el render de rayapp).

## §42 u318 — searchDialogCheck @0x24d40 (0x134 B, ELF; Ghidra
## 0x34d40) + checkNpcBox @0x2447c (0xb0 B, ELF; Ghidra 0x3447c):
## re-trazado insn a insn; ncond del port alineado al clamp del binario
- **searchDialogCheck** (ELF 0x24d40, dynsym size 308; GOT base r5 =
  0x24d4e + 0x55166 = 0x79eb4). Gate: trig[0] (s16 rec+0) == 2,
  sub (u16 rec+2) en {1,2} (u16: (sub-1) <= 1), checkEvent 0x24890
  (ev, idx, 0) != 0. ncond = (s16)u16 rec+0xc con CLAMP: mvns+asrs #31
  @0x24d8a-8c → mask = (ncond >= 0) ? -1 : 0; ncond &= mask → negativo
  → 0 (NO abs). base = ncond*10 shorts.
- limit = (s16) raw short (i*128 + base + 7) (ldrsh @0x24da2; el
  record i vive en rawbase + i*0x100 bytes, stride verificado: adds
  #1 + adds #0xff @0x24e42-4). QUIRK base+15 CONFIRMADO: adds r3,#0xf
  @0x24da0 (Ghidra 0x34da0, cita del port correcta) → scan desde short
  base+15, paso 10 shorts (adds #0x14 @0x24e36); comparaciones (s16):
  [o]==9, [o+1]==p2, [o+2]==p3. occ = (u8)map[0x4728+4+ (s16)rec[+6]*
  0x33 + (s16)rec[+8]] (sub 1) o 0x4727 (sub 2); occ == 0xff →
  continue; return (s8)units[occ*0x1e0] (occ*15<<5, ldrsb, units via
  GOT 0x7935c). Todo 1:1 con el port (que indexa rec->raw en SHORTS,
  event.h:44 int16_t raw[]).
- **CORRECCION menor**: el port usaba abs(ncond); el binario clampea a
  0. Alineado (event.c event_search_dialog). Inalcanzable hoy: el
  parse del port rechaza ncond < 0 (event.c event_set_parse), asi que
  el cambio es de fidelidad, no de conducta. Documentado ademas: el
  loadEvent del binario @0x24584 NO valida nada (lee n shorts por
  record con wrap n<0 → n+0x100, stride 0x100); la validacion es
  decision del port (datos reales: 2374 records sin ncond negativo).
- **checkNpcBox** (ELF 0x2447c, dynsym size 176): EXACTO 1:1
  confirmado insn a insn. tx = cPtO 0x60d10((s16)unit[0x92] +
  (s8)dir_table[dir*2]*0x12, r1=0), ty = cPtO((s16)unit[0x94] +
  (s8)dir_table[dir*2+1]*0x12, r1=1); dir_table via GOT 0x79490,
  cPtO = (short)(x/0x12) (__divsi3). Gates: ty<0 || tx<0 → 1;
  w = (s8)map[0x5155], h = (s8)map[0x5156]; tx >= w || ty >= h → 1.
  occ = (u8)map[0x4728+4+tx*0x33+ty]; 0xff → 0; (s8)0x7f → 1;
  status = (s16)[units + occ*0x1e0 + 0xa6] (ldrsh r2=[r2,#2] tras
  adds #0xa4 — byte 0xa6 exacto); status==2 → 1; else truco
  subs/rsbs/adcs @0x2450a-e: return = carry de rsbs(0, status-1) = 1
  ssi status-1 == 0 ssi status == 1 — el port ya lo modela como
  `return status == 1` (verificado signo del carry: carry=1 ssi
  rn==0 unsigned).
- Sin golden nuevo (sin cambio de conducta; questemoti_test.py ya
  cubre searchDialogCheck — 1:1+golden vigente).

## §43 u319 — checkHaveEvent @0x24640 (0x18 B, ELF; Ghidra 0x34640):
## confirmación 1:1 insn a insn
- r2 = *(ev+0x536c) (head), r3 = *(ev+0x5370) (tail); subs r3, r0, #1
  (r0 = head-tail) + sbcs r0, r3 @0x2464a-c: resultado = carry de
  (u32)head-tail >= 1 = (head != tail). El port ya lo modela como
  `ev->head != ev->tail` (event.c event_have) — EXACTO 1:1. Offsets
  head/tail consistentes con count @ev+0x5368 (§42).

## §44 u320 — mainMenuKey @0x2a324 (0xac B) + mainMenuTouch @0x2a3d0
## (0xdc B, ELF; Ghidra 0x3a324/0x3a3d0): re-trazado insn a insn; zona
## back del touch PORTADA al port + golden
- **mainMenuKey** (GOT base r4 = 0x2a32e + 0x4fb86 = 0x79eb4): gate
  (u8)bKey (0x1066f8, GOT 0x79254) == 0 → return; key = (int)keyCode
  (0x1066f4, GOT 0x79258). Teclas: -1/0x32 arriba (cursor = c==0 ? 3 :
  c-1), -2/0x38 abajo (c==3 ? 0 : c+1), -0x10/0x30 → estado 6, -5/0x35
  confirmar = play(0x1b, 0) 0x58a20 + setGameStatusGameMenu 0x29eac
  ((s8)tabla[cursor] con cursor <= 4, si no 0); tabla @ELF 0x77788
  (Ghidra 0x87788) = {8,9,10,11,12} ✓ port EXACTO (cursor @0x10edf1,
  GOT 0x7925c). El wiring del port (rayapp pasa key solo si != 0)
  cubre el gate keyCode; bKey es el flag del evento de teclado del
  motor — equivalente por construccion del dispatcher.
- **mainMenuTouch** (GOT base r5 = 0x2a3de + 0x4fad2 = 0x79eb4):
  getTouchEvent 0x22e24 + gate readyTouchPress 0x22d60 != 0 → exit
  (solo release ✓ port). 4 cajas closePointToRect 0x22fac(tx, ty,
  SCRWIDTH-0xe2, CY-0x5b+i*0x32, 200, 0x20) → play(0x1b), cursor = i,
  setGameStatus((s8)tabla[i]) con tabla @ELF 0x7778d ✓ port EXACTO.
- **CORRECCION (u320)**: el port OMITIA la zona back del binario
  @0x2a448: closePointToRect(tx, ty, SCRWIDTH-0x24, 4, 0x1f, 0x1f) →
  setGameStatusGameMenu(6) @0x2a460 + cursor = [sp+0xc] = 0 (el slot
  guarda el ultimo resultado del loop de cajas = 0, determinista).
  Portada a mainmenu_touch (m->pending = 6, m->cursor = 0). La zona
  gotoFaceBook (0, SCRHEIGHT-0x3c, 0x3c, 0x3c) → bl gotoFaceBook
  0x1cf7c sigue sin efecto (JNI), documentado en mainmenu.h.
  closePointToRect verificada inclusive (cmp/bgt + adcs tail
  @0x22fac-f0) ✓.
- mainmenu.h: struct MainMenu movido al header (patron QuestMenu) para
  el golden; sin cambio de layout ni de API.
- **Golden nuevo**: tests/mmenu_golden.c + mmenu_test.py (espejo
  Python independiente de key y touch; 10 teclas x estados + 10
  puntos: 4 cajas, miss, back-zone, facebook-zone, esquinas) — 20
  checks VERDE (incluye conteo de sfx play(0x1b) en confirmar).

## §45 u321 — drawSelectHero @0x40adc (0x1f0 B) + selectHeroTouch
## @0x3a7b0 (0x188 B, ELF; Ghidra 0x50adc/0x4a7b0): re-verificación
## insn a insn; filas AÑADIDAS a ASM-VERIFICACION (estaban ausentes)
- Las 5 adaptaciones front-end del bloque 1 [C05] NO tenian fila en la
  matriz. Verificadas esta unidad las 2 del selector de heroe:
- **selectHeroTouch** (GOT base r4 = 0x3a7c6 + 0x3f6ee = 0x79eb4):
  getTouchEvent 0x22e24 + gate readyTouchPress 0x22d60 (release);
  4 rects closePointToRect 0x22fac: der (SCRWIDTH-0x4b, CY+0x32,
  0x28, 0x28) @0x3a7fa, izq (SCRWIDTH-0xf5, CY+0x32, 0x28, 0x28)
  @0x3a820, confirm (SCRWIDTH-0xf0, CY+0x6e, 0xc8, 0x20) @0x3a896,
  cancel ([sp+0x10]-0x1f, 0, 0x1f, 0x1f) @0x3a8d2. Der/izq → sel
  wrap 0..2 + loadDialogHeadImg 0x4a0b8 + deleteUnit 0x4911c +
  addNewUnit 0x46df8 (+0xc9=0, +0x82=0); confirm → selectHeroIdx
  (0x10e998, GOT 0x796ac) = sel + freeDialogHeadImg 0x4a09c +
  deleteUnit + setLoadType(1) 0x22884, sin SFX. Port selecthero.c
  EXACTO (golden selecthero_golden.c preexistente valida key+touch
  contra espejo del ELF).
- **drawSelectHero** (GOT base r4 = 0x40ae8 + 0x393cc = 0x79eb4): 12
  pasos verificados en direcciones exactas @0x40afa-0x40c82:
  DrawImage(dialogHeadImg, 0, SCRHEIGHT, 6, [sp]=1) 0x6964a;
  drawDarkBackground 0x401b4; drawGameUIWidthBox(0, 0x14, 0xd2, 0,
  0x11) 0x61964; SetColor(0x94a6c4) + SetFontType(3) +
  GL_DrawString(0x35c0e "KEY_STR_5", 0x69, 0x1e, 4) 0x6c414;
  drawGameUIBox(SCRWIDTH-0xfa, CY-0x64, 0xdc, 200, 0, 0) 0x61670;
  SetColor(0xef7d6b) + drawThickString 0x61e82(HERO_STR+sel*0x10,
  SCRWIDTH-0x8c, CY-0x4b, 4); drawUnit 0x5c83c(tmpHeroUnit,
  SCRWIDTH-0x8c, CY-0x14, 0); SetFontType(1) + drawSimpleText
  0x622ac(HERO_FEATURE_STRING+sel*0x9d, SCRWIDTH-0xe6, CY-0xa, 0xb4,
  5, 0, 0xceb67b); flechas DrawImage(SCRWIDTH-0xe1/-0x37, CY+0x46);
  dots DrawSubImage 0x69618(SCRWIDTH-0xa4+i*0xf, CY+0x46, 6, 6);
  drawGameUIWidthBox(SCRWIDTH-0xf0, CY+0x6e, 200, 0, 0xf);
  SetColor(0xded7de) + GL_DrawString(0x35ac8 "KEY_STR_6",
  SCRWIDTH-0x8c, CY+0x7e, 4) + drawCancelButton 0x60bdc. Port
  selecthero_paint conforme (sustituciones de fuente/texto ya
  documentadas en selecthero.h).
- Filas añadidas: 0x3a7b0 → 1:1+golden | selecthero_golden.c,
  selecthero_test.py; 0x40adc → 1:1 (re-trazado u321) |
  selecthero_test.py. Filas mainMenuKey/mainMenuTouch actualizadas a
  re-trazado u320 | mmenu_test.py.
- Quedan del bloque 1 sin fila: setAllUnitPosition 0x474a0,
  updateOurUnit 0x5bacc, checkDialogHeadAndEmoticon 0x4a100.

## §46 u322 — setAllUnitPosition 0x474a0: re-verificación de §2

Dump independiente 0x474a0..0x475e0 (320 B = st_size de dynsym
`setAllUnitPosition` 0x474a1) y cotejo insn a insn contra el trazado de
§2 (u275). Confirmado sin divergencias:

- GOT: literal 0x475d0 = 0x31e6c + pc 0x474ac = **0x79318** → word
  0x11181c `unitIndex` (480 B); literal 0x475d4 = 0x3200e + pc 0x474b6
  = **0x794c4** → word 0x111818 `unitIndexCount` (3 B). Igual que §2.
- Bucle grupo 2 @0x474be-0x47502 (recs = unitIndex+0x140, count =
  (s8)unitIndexCount[2] ldrsb @0x474fa) y bucle grupo 1 @0x4750c-0x4754a
  (recs = unitIndex+0xa0, count = (s8)unitIndexCount[1] ldrsb
  @0x47546): por rec, x = cPtO 0x60d10 (ldrsh rec[+0x92]), y =
  cPtO(ldrsh rec[+0x94]), type = (s8)rec[0], `setUnitMapObjPosition
  0x235d0(board, x, y, type, 1)` (sp[0]=1 @0x474e6/@0x47536).
- checkGatePos 0x47364(unitIndex[0]) @0x4754c-0x4754e.
- Héroe @0x47552-0x4759e: ldrsh hero[+0x92] >= 0 → x/y = cPtO(+0x92/94)
  (@0x47560-0x47572); si no blt 0x47586 → x = (s8)board[0x5155] asrs #1,
  y = (s8)board[0x5156] asrs #1 (ldrsb literales 0x475d8/0x475dc);
  ambas ramas type = (s8)hero[0], `dropUnit 0x238cc(board, x, y, type, 1)`
  @0x4759e.
- putEvent 0x245dc(board, 2, 0, x, y) @0x475a2-0x475c6, con x/y
  RE-leídos de hero[+0x92/94] tras el drop (ldrsh de nuevo @0x475a8 y
  @0x475b6, cada uno pasado por cPtO). Calle 0x245dc verificado:
  contador anillo board[0x5370] mod 0x28 (cmp #0x27 ble @0x245e8-ec),
  records de 12 B en board+0x5476+cnt*0xC: [+6]=2, [+8]=0, [+0xA]=0>>8,
  [+0xC]=x, [+0xE]=y, [+0x10]=y>>8 — el putEvent 1:1 ya portado y con
  golden (fila 0x245dc).

Port `zh_set_all_unit_position` (rayapp.c) y la delegación de los
bucles a `npc_register_occ` (npc.c, llamada en load_map_world /
carriles de main.c) ya cubren todo; sin cambios de código, sin golden
nuevo. Fila 0x474a0 AÑADIDA a ASM-VERIFICACION (queda fuera del bloque
1: updateOurUnit 0x5bacc, checkDialogHeadAndEmoticon 0x4a100).

## §47 u323 — updateOurUnit 0x5bacc: re-trazado completo (u276 §3 confirmado)

Dump 0x5bacc..0x5bd00 (0x244 B = 580 B, dynsym `updateOurUnit`
0x5bacd) y cotejo insn a insn contra §3 (u276). Confirmado, con dos
refinamientos:

- **Dispatch**: switch sobre (s8)unit[+0x96] vía helper uqi 0x6e990
  (bl @0x5bb3c); tabla tbb @0x5bb40 = bytes crudos `03 24 85 3a bf a9`,
  base 0x5bb40 (lr del bl): st0→0x5bb46, st1→0x5bb88, st2→0x5bc4a,
  st3→0x5bbb4, st4→0x5bcbe, st5→0x5bc92.
- **st0** @0x5bb46: unit[+0xc9] = 0; searchAndSetEnemyTarget
  0x47b80(unit, 1, global sin nombre @0x11cc4); si halló (ret != 0) →
  setUnitStatus(unit, 3); si no: closeUnitBetweenP 0x47ae8(unit, héroe,
  0xb64) → si cerca, return (sigue st0); si no, setNewTarget 0x5a870
  (unit, 1, (s8)héroe[0], 8) + setUnitStatus(unit, 1).
- **st1** @0x5bb88: si (s16)unit[+0xa0] != 1 → estado 0; si
  closeUnitBetweenP(unit, héroe, 0xb64) → estado 0; si no,
  moveFieldUnitToTarget 0x5a2b4(unit, 1) + estado 1.
- **st2** @0x5bc4a: dir = getMiniDirectionOld((s8)unit[+0x97]); ptr =
  m_nAnimDataMemoryId 0x10f8cc[(s16)unit[+4]] (GOT 0x79930); len =
  getArrayDataLength 0x45d30(ptr + (dir+8)*0x42 + 0x388); si len > 0 y
  (s16)unit[+0xac] % len == len-1 → ACTION_ATTACK_commonAct 0x54070.
- **st3** @0x5bbb4: target = (s16)unit[+0xa2]; si -1 o
  target[0x96] == 4 → estado 0 (+0xa0 = 0, +0xa2 = -1); si
  closeUnitBetweenP(unit, directPoint 0x1119fc + target*0x1E0 (GOT
  0x7935c), umbral POR UNIDAD *(u32*)(unit+0x14)) → divideDirection
  0x60d3c + setUnitDirection 0x58de8, y si (s16)unit[+0xae] <= 0 →
  estado 2; si lejos: si (s16)unit[+0xac] > 0x3b → estado 0, si no
  moveFieldUnitToTarget(unit, 1) y sigue st3.
- **st4** @0x5bcbe: REFINAMIENTO vs §3 — no es el timer +0x1da (ese
  está en el PRÓLOGO para todos los estados: --(s16)unit[+0x1da] <= 0 →
  setDamagePrint(8, x, y+0x28) + deleteUnit(0, (s8)unit[0])). El bloque
  st4 borra la unidad cuando (s16)unit[+0xa6] == 0 y (s16)unit[+0xac] >
  5 (mismo damage print + deleteUnit).
- **st5** @0x5bc92: restauración — si (s16)unit[+0xac] > 1: unit[+0xc9]
  = unit[+0xca] y *(u32*)(unit+0xcc) = *(u32*)(unit+0xd0), luego
  setUnitStatus(unit, 0). (§3 lo asignaba bien a st5.)
- **Globals del prólogo**: r5 = *unitIndex[0] (héroe, GOT 0x79318);
  getBladeDataValue 0x5809c((s8)selectBlade 0x7d808 (GOT 0x7958c), 2) +
  setSummonBuff 0x586b8; unit[+0x83] = héroe[+0x83] ✓.

Port: `follow_leader` (rayapp.c) sigue siendo la desviación estructural
justificada de u276 (st2/st4/st5 no aplican a compañeros permanentes;
invocación sin portar, pendiente M2b). Sin cambios de código, sin
golden nuevo. Fila 0x5bacc AÑADIDA a ASM-VERIFICACION. Bloque 1 [C05]
queda solo con checkDialogHeadAndEmoticon 0x4a100 sin fila.

## §48 u324 — checkDialogHeadAndEmoticon 0x4a100: re-trazado completo (§4/u277 confirmado)

Dump 0x4a100..0x4a68c (0x58c B = 1420 B, dynsym
`checkDialogHeadAndEmoticon` 0x4a101) cotejado insn a insn contra
contract_paperdoll §9 (u151) y §4 (u277). Confirmado sin divergencias
de conducta; refinamientos:

- **Switch de cabeza** @0x4a124-0x4a16a EXACTO: speaker =
  (s16)dialogHeadNumber 0x110954[arg] (GOT 0x79A00); 0x11→4, 0xf→3,
  0x12→5, 0x14→6, 0x15→7, 0→*(u8*)heroID 0x11c5a1 (GOT 0x794A4),
  resto→0xff; escrito en dialogImgNumber 0x7d110 (GOT 0x796B0); si
  head <= 0x7f → loadDialogHeadImg 0x4a0b8 (0x4a318 y 0x4a578). Igual
  que §9.1/§4.
- **Bifurcación @0x4a184 es por LOCALE, no por clase de línea**:
  class byte = *(u8*)game_locale 0x106978 (GOT 0x793E8, nombre dynsym
  `game_locale`); locale == 2 → rama de marcadores ASCII (0x4a18a:
  'EMOT_ATTE' 0x76EDF n9, '이티_눈물' 0x76EE9 n10, 'EMOT_GOOD' 0x76EF7
  n9, 'EMOT_DOTO' 0x76F01 n10, 'EMOT_HATE' 0x76F0B n10, '이티_뚜뚜'
  0x76F15 n6, 'EMOT_CLEA' 0x76F23 n10 — strncmp 0x6c02a); locale != 2 →
  rama EUC-KR (0x4a378: '이티_주의' 0x76F37, '이티_눈물', '이티_좋아'
  0x76F45, '이티_점점' 0x76F53, '이티_싫어' 0x76F61, '이티_뚜뚜',
  '이티_해제' 0x76F6F). §4 hablaba de "líneas de clase 2": la lógica
  observable es la misma, pero el discriminante es game_locale.
- **Tipos de emoticon confirmados**: 주의/ATTE→2, 눈물→3, 좋아/GOOD→4,
  점점/DOTO→5, 싫어/HATE→6, 뚜뚜→8; en TODOS los matches
  dialogueCounter 0x110938 (GOT 0x799E8) = 0xa (§9.2 ✓).
- **Target del emoticon** (0x4a5a8..0x4a642 y espejo 0x4a348..0x4a390):
  strncpy(temp, línea+0xa, 4); '화자'/'SPEA' → searchUnit 0x491e4
  ((s16)dialogHeadNumber[arg]); '좌표'/'COOR' → searchUnitByPos 0x49220
  (atoi(línea+0xf), atoi(línea+0x12)); hallado → setEmoticionType
  0x5aeac(unit, tipo). CLEA/해제 → [unit+0xc8] = 0xff directo. Temp
  actual = tempDialogLine 0x1109b8 (GOT 0x79A08); líneas =
  dialogBlockDPTR 0x110874 (GOT 0x79A04).
- **Retornos**: marcador-emoticon aplicado → return 0 SIN renderizar;
  CLEA o tipo 0xff → return 1; línea normal → calculTextImage 0x623c4
  (línea, dialogWidth 0x11093c, 0x2d) @0x4a64e + return 0. Coincide con
  §9/u277 (marcador jamás se renderiza).
- **Pendiente se MANTIENE** (u277): efectos de marcador sin portar
  (dialogueCounter = 0xa, setEmoticionType, searchUnit/searchUnitByPos,
  [unit+0xc8] = 0xff) hasta la capa visual de emoticones (dex/post-A/B).
  Sin cambios de código, sin golden nuevo.

Fila 0x4a100 AÑADIDA a ASM-VERIFICACION. Con esto el BLOQUE 1 [C05]
queda CERRADO: las 622 portadas del re-trazado tienen fila (u321 añadió
las front-end; u322-u324 las tres que faltaban).

## §49 u325 — Bloque 2: hooks verificados contra binario y filas añadidas

Re-trazado/verificación de los 7 hooks del bloque 2 (§5, u278) contra el
binario; sin divergencias, filas añadidas a ASM-VERIFICACION:

- **clearDropItem 0x4e038** (64 B): idéntico a §5 — `strh -1,[rec]`
  @0x4e04a ANTES del test, `[rec+0x1c] >= 0` → freeParticleObjectUsingIndex
  0x67c10 + `[rec+0x1c] = -1` @0x4e054, 15 records × 0x54 (loop hasta
  0x4ec @0x4e56-5c), dropItemCheckFlag (0x10fedf) = 0 @0x4e066. Portado
  (drop_clear_all + hook) con golden drop_golden.c.
- **loadFieldEnemy 0x47ab8** (32 B): 30 halfwords (r2 = 0x96<<1 = 0x12c
  bytes) a 0 en board+0x523e, stride 0xa @0x47ac2-cc. Portado (hook).
- **clearMapTile 0x23300** (88 B): *(s16*)(board[0]+0x515c) = -1
  @0x2330a; GL_DestroyTexture 0x6cc84 sobre board[+4] y board[+8] con
  NULL-out; reset GRP (push de -1s). NULL justificado (port reconstruye
  board+atlas completos en load_map_world).
- **freeObject 0x47330** (52 B): loop 0x91 records × 0x10 (base
  *(GOT 0x79470)); [rec+4] != 0 → freeImageGameObject 0x45e14; contador
  final *(GOT) = 0. NULL justificado (capa decorativa sin portar).
- **loadObject 0x472a4** (140 B): loop 0x91; si board[0x51a7+i] == 0 →
  free previo + newGameObject 0x45d46/loadImageGameObject 0x45d4c;
  reset final de 0x1e bytes. NULL justificado (ídem).
- **setGameReadyStatus 0x479e0** (16 B): *(u8*)(*GOT 0x79344) = r0
  (m_byGPlayReadyStatus 0x1101e0); getter 0x479f0. NULL justificado
  (init-path, sin consumers).
- **setNewUnitAndItem 0x4d76c** (580 B): prólogo verificado
  (addNewUnit 0x46df8(0,0) @0x4d772; carga de defaults por clase con
  stride 0xc y flags de toggles stride 3 hasta 0x33); cuerpo conforme a
  contract_unidades §2/§8 (trazado 1:1 en su unidad). NULL justificado
  (world_setup del port es el equivalente, se ejecuta antes de la
  máquina).

Bloque 2 [C05] queda con TODAS sus unidades con fila. Suite completa
relanzada en fondo (/tmp/suiteN.log) al abrir la unidad.

## §50 u326 — loadMy* (11 setters de 16 B): re-trazado y filas

Los 11 hooks loadMy* (dynsym, 16 B cada uno) re-trazados: patrón común
"si el slot de la unidad es válido → bl al loader de la capa". Detalle:
loadMyHelmet 0x58f70 ((s8)u[0x6] < 0 → no-op, si no 0x4357c),
loadMyHead 0x58fc8 (u[0x7] / 0x43778), loadMyBody 0x59020 ((s16)u[+8] >= 0
→ 0x43978), loadMySword 0x59074 (u[0xa] / 0x43b78), loadMyShield
0x590c8 (u[0xb] / 0x43d94), loadMyAnim 0x59120 ((s16)u[+4] >= 0 →
0x44a9c), loadMyArmor 0x59130 (u[0xc] / 0x43fdc), loadMyRighthand
0x59184 (u[0xd] / 0x441f4), loadMyLefthand 0x591d8 (u[0xe] / 0x44410),
loadMyBoots 0x5922c (u[0xf] / 0x44658), loadMyEtclayer 0x59280 (u[0x10]
/ 0x44874). NULL justificado se mantiene (save del paperdoll propio del
port, §3.1 u147). 11 filas añadidas a ASM-VERIFICACION.

## §51 u327 — clearAllDialogEmoticon 0x4a68c: corrección 1:1 + golden

Re-trazado 0x4a68c..0x4a6ae (44 B, dynsym 0x4a68d): r5 =
*currentDialogNum 0x110870 (GOT 0x793ac); loop `while (r5 < (s8)
*currentTotalLineNum 0x110868 (GOT 0x793a8))) { checkDialogHeadAndEmoticon
0x4a100(r5); r5++; }` (bl @0x4a6a0, cmp/blt @0x4a6a8-0x4a6ac).

DIVERGENCIA corregida en el port: `dhk_clear_emo` (rayapp.c) solo
re-aplicaba la entry actual; ahora replica el loop literal sobre los
campos del env (entry_idx → count). Los efectos de marcador dentro del
check siguen pendientes (u277, §48). El caller dialog_key_pressed
@0x5abac (llave 0x23, ya portado) no cambia.

Golden: dlgkey_golden.c S8 nuevo (dos casos: entry=1/count=3 y
entry=-1/count=2 — el -1 es el estado tras clearDialogVariable y el
binario lo itera igual) + dlgkey_test.py: aserciones capstone del ASM
(único bl a 0x4a100, literales GOT 0x2ed16/0x2ed0e, ldrsb+blt del
bucle) + modelo S8. 61 checks VERDE. make all 0 warnings.

## §52 u328 — drawMainMenu 0x29338: re-trazado completo (confirmado)

Re-trazado 0x29338..0x2942c (276 B, dynsym 0x29339 "drawMainMenu").
Prologo: 5 structs de 0x20 en stack (sp+0x10, stride 0x20, memset
0xa0): "KEY_" (lit 0x5f59454b @0x29430) + "STR_" (0x5f525453 @0x29434)
+ id byte 0x30..0x34 (@0x2934a..0x29392) = "KEY_STR_0".."KEY_STR_4".
La 5a clave se prepara y NUNCA se dibuja: el loop es `cmp r5,#4`
(@0x293f8) — muerta; el port usa 4 claves, conforme.

Geometria (resuelto contra binario): x = *(GOT 0x791F8) - 0xe2
(@0x293ba); y0 = *(GOT 0x79214) - 0x5b (@0x293ca). Words: 0x791F8 ->
0x1ec190 SCRWIDTH; 0x79214 -> 0x1ec184 CY. Es decir x = SCRWIDTH-0xe2,
y0 = CY-0x5b = h/2-0x5b — IDENTICO al port. CORRECCION de mis
anotaciones pre-u328 (y0=SCRHEIGHT-0x5b era errata de lectura; y el
x del texto es r6=SCRWIDTH-0x7e @0x293ea, no r4): el port YA estaba
conforme, SIN cambios de codigo.

Loop x4 (r5=0..3, r4 += 0x32 @0x293f6): drawGameUIWidthBox 0x61964
(r0=x, r1=y, r2=0xc8, r3=0, [sp]=0xf) @0x293d6; GRP_SetColor 0x69228
(0xded7de, lit @0x29440) @0x293dc; GL_DrawString 0x6c414 (clave
[r5*0x20], x=SCRWIDTH-0x7e, y=y+0x10, align 4) @0x293f2. Fuente:
GL_SetFontType 0x6c278(3) @0x293c6 antes del loop y (1) @0x293fe
despues — en el port queda subsumido por la fuente fija de
fe_draw_uitext (sustitucion documentada, fase0_texto_fuente.md).

Cancel: r0 = sub_691b4 @0x293a4 (20 B sin nombre: `*(u8*)(*(GOT
0x79DD8))`, GOT -> m_bTouchPhone 0x1d640c, dynsym 1 B — hoy
identificado); si !=0 -> drawCancelButton 0x60bdc @0x29408. El port lo
omite: desviacion autorizada (documento en mainmenu.c).

Facebook: GRP_DrawImage 0x6964a (*(gameOpenImg 0x11c798 + 0x18), 0x28,
*(GOT 0x79200 -> SCRHEIGHT 0x1ec18c) - 0x28, 4, [sp]=0) @0x29426 —
omitido (autorizado; gotoFaceBook via JNI). NOTA: mi primera lectura
del slot 0x79200 fue 0x79600 (errata) que apunta a heroVit 0x11c58c.

Golden: mmenu_test.py extendido con seccion capstone 0x29338 (slots
GOT 0x791F8/0x79214 -> 0x1ec190/0x1ec184, literales 0x5f59454b/
0x5f525453/0xded7de, ids 0x30..0x34, loop cmp r5,#4 + bne, bl targets
0x691b4/0x6c278/0x61964/0x69228/0x6c414/0x60bdc/0x6964a, gameOpenImg+
0x18, SCRHEIGHT-0x28, m_bTouchPhone). 68 checks VERDE (34 -> 68).
make all 0 warnings. Fila 0x29338: 1:1 (re-trazado u328) + golden.

## §53 u329 — drawProcessingAni 0x61c98: re-trazado completo (spinner)

Re-trazado 0x61c98..0x61d9a (260 B, dynsym 0x61c99 "drawProcessingAni").
Firma (x, y): r0 -> sp+0x1c, r1 -> sp+0x20. Copia 3 tablas de rodata
(base 0x778F4 = lit 0x15c4c + pc 0x61ca8):
  - A[12] @0x77900 = {0,6,10,12,10,6,0,-6,-10,-12,-10,-6} (offsets x)
  - B[12] @0x77930 = {-12,-10,-6,0,6,10,12,10,6,0,-6,-10} (offsets y)
  - C[7] @0x77960 = {25,51,102,127,153,204,255} (alphas)
  (anillo de radio 12 px en pasos de 4x4).

half = (*(g_nGameCounter 0x1ea100, GOT 0x79250) % 0x18) / 2
(__aeabi_idivmod 0x6ea94 @0x61cf8 + asr #1 @0x61d02 -> sp+0x24).
P = *(GOT 0x792BC) = baseImg 0x11c7b4 (dynsym 200 B); arg img =
*(baseImg+0x54) (@0x61d10/@0x61d66).

Loop 1 (12 iter, r5 paso 4, cmp #0x30 @0x61d34): GRP_DrawSubImage
0x69618 (x - A[i], y - B[i], 4, 4, *(baseImg+0x54), [sp+4]=0, [sp+8]=0,
[sp+0xc]=4, [sp+0x10]=1) @0x61d30 — dibuja el anillo completo.
GRP_SetColor 0x69228(0x889188, lit @0x61d98) @0x61d3a.
Loop 2 (7 iter, cmp #7 @0x61d82): k = (i + half) % 0xc (idivmod
@0x61d46, resto en r1); GRP_SetAlpha 0x69230(C[i]) @0x61d54;
GRP_DrawSubImage 0x69618 (x - A[k], y - B[k], 4, 4, *(baseImg+0x54),
[sp+4]=4, [sp+8]=0, [sp+0xc]=4, [sp+0x10]=1) @0x61d7e — re-dibuja 7
tiles consecutivos con alpha creciente, rotando con el contador:
efecto de carga giratorio.

Port: popupdraw.c llama por hook env->draw_processing_ani(x, y)
(@popupdraw.c:119 desde drawProcessingPopup @0x27c34); el cuerpo real
se cablea fuera del env (igual que los demas hooks GRP). SIN cambios
de codigo: el hook ya cubre la llamada; el cableado de la
implementacion pertenece a la fase de render (rayapp).
Golden: popupdraw_test.py extendido con seccion capstone 0x61c98
(slots GOT -> g_nGameCounter/baseImg, tablas A/B/C re-derivadas del
ELF byte a byte, modulos 0x18/0xc, loops 12/7, bl targets 0x6ea94/
0x69618/0x69228/0x69230, baseImg+0x54, color 0x889188) — 54 checks
VERDE. make all 0 warnings. Fila 0x61c98: 1:1 (re-trazado u329).

## §54 u330 — eventPopupTouch 0x4b3ba: re-trazado completo (no portado)

Re-trazado 0x4b3ba..0x4b3f0 (54 B, dynsym 0x4b3bb "eventPopupTouch").
Semantica exacta:
  if (readyTouchPress 0x22d60() == 0) {
      rec = getTouchEvent 0x22e24(); area = getPopupArea 0x277bc();
      tx = rec[0]; ty = rec[1] (ldm r5!,{r0,r1} @0x4b3d0);
      if (closePointToRect 0x22fac(tx, ty, *(area+0x18) @0x4b3d4,
          *(area+0x1c) @0x4b3d6, *(area+0x30) @0x4b3d2,
          *(area+0x34) @0x4b3da))
          pressTouchKeyEvent 0x22f88(-5) (@0x4b3e6-0x4b3ea: movs r0,#5;
          rsbs r0,r0,#0).
  }
Nombres dynsym verificados: getTouchEvent 0x22e25, getPopupArea
0x277bd, readyTouchPress 0x22d61, closePointToRect 0x22fad,
pressTouchKeyEvent 0x22f89. Rect del popup: (x,y,w,h) =
(area+0x18, area+0x1c, area+0x30, area+0x34).

Port: NO se porta — decision ya documentada en popup.h:56 (los 5
llamados son motor de input touch, cluster pendiente). La fila "1:1"
de la matriz era sobre el trazado, no sobre codigo portado; queda
anotada como re-trazado con nota de no-porte.
Golden: popup_test.py + seccion capstone 0x4b3ba (bl targets 0x22e24/
0x277bc/0x22d60/0x22fac/0x22f88, ldm del record, campos del rect
0x18/0x1c/0x30/0x34, rsbs -> -5) — 46 checks VERDE. make all 0
warnings. Tiempo real: ~10 min (medido por contador, cierre en min 187).

## §55 u331 — gamePlayingKeyPressed 0x4f75c / gamePlayingKeyReleased
## 0x47274: re-trazado completo

gamePlayingKeyPressed (10 B, dynsym 0x4f75d): wrapper — push {r3,lr};
movs r1,#1; bl 0x4f5b8 (dispatch comun de teclas de juego, r0 = codigo
de tecla, r1 = 1 pressed); pop. El dispatch 0x4f5b8 (~0x180+ B) es
funcion aparte sin dynsym (queda para unidad propia si procede).

gamePlayingKeyReleased (48 B, dynsym 0x47275):
  b = *(u8*)gameStatus 0x110f01 (GOT 0x79374 = lit 0x320fa + pc
  0x4727a); r2 = (s8)b (lsls/asrs @0x4727c-da);
  if (b == 1) *(u8*)shotReleased 0x110004 (GOT 0x79440 = lit 0x321b6 +
  pc 0x4728a) = r2; (@0x47280-0x4728a)
  *(u8*)nextFieldMove 0x110f05 (GOT 0x79368 = lit 0x320d4 + pc
  0x47294) = 8; (@0x4728c-0x47294)
CORRECCION de lectura propia en vuelo: primer slot es gameStatus (no
maxClearCashDungeon — esa lectura venia de un typo 0x79274 vs 0x79374)
y el tercero es nextFieldMove 0x110f05 (no portalLastVisit — typo de
pc: add @0x47290 -> pc = 0x47294, slot 0x79368). Globals verificadas
por dynsym: gameStatus 0x110f01 (1 B), shotReleased 0x110004 (1 B),
nextFieldMove 0x110f05 (1 B).

Port: keyevt.c llama por hooks env->game_playing_key_pressed/released
(keyevt.h:29-30); los cuerpos reales se cablean fuera del env. SIN
cambios de codigo.
Golden: keyevt_test.py + seccion capstone (wrapper bl 0x4f5b8/r1=1;
slots GOT -> gameStatus/shotReleased/nextFieldMove; cmp #1; strb 8) —
20 checks VERDE. make all 0 warnings. Fila 0x4f75c/0x47274
actualizadas. Tiempo real: ~13 min (medido por contador, cierre en min
179).

## §56 u332/u333 — [C07] §setItem + bloque de 11 wrappers cortos: re-trazado insn a insn

### u332 — [C07] contract_shop §33 (ya en su commit 3c0179e)

setItem @0x64231 (148 B) + setItemLevel @0x63bb1 trazados; rama weapon
ESCRIBE via setItemLevel (bl @0x6425a). Detalle en contract_shop.md §33.

### u333 — bloque wrappers cortos (11 filas plain "1:1" del bloque audio/
GL/GRP/util): re-trazado insn a insn (capstone), SIN cambios de codigo
(el port ya es 1:1 en todos; verificacion de que la clasificacion era
correcta, ahora con evidencia de cuerpo citada):

- **BGM_PauseMusic @0x6c107** (2 B): `bx lr` — NO-OP puro (stub del
  original; pausa no existia). Fila 0x6c106.
- **checkDefenseMode @0x53bb5** (2 B): `bx lr` — NO-OP puro. Fila
  0x53bb4.
- **BGM_PlayMusic @0x6c0ff** (8 B): `push {r3,lr}; bl 0x1c470
  JNI_StartBGMSound; pop` — passthrough puro. Fila 0x6c0fe.
- **BGM_StopMusic @0x6c125** (16 B): movs r0,#1; rsbs r0,r0,#0 (-1);
  bl 0x6c114 BGM_SetSoundNumber(-1) @0x6c12a; bl 0x1c554
  JNI_StopBGMSound @0x6c12e. Fila 0x6c124.
- **FILE_GetResourceData @0x6c20d** (8 B): tail bl 0x1bf04
  JNI_GetResourceData. Fila 0x6c20c.
- **GRP_DrawLine @0x69369** (8 B): tail bl 0x6cee8 GL_DrawLine. Fila
  0x69368.
- **GRP_SetFlipType @0x692a1** (8 B): tail bl 0x6cec8 GL_SetFlipType.
  Fila 0x692a0.
- **GL_SetScale @0x6ce89** (16 B): r3 = *(GOT 0x79d78) (= 0xcb7dc,
  global de escala); *r3 = r0 @0x6ce8e. Fila 0x6ce88.
- **setEmoticionType @0x5aead** (6 B): *(u8*)(r0+0xc8) = r1 @0x5aeae.
  Fila 0x5aeac.
- **MC_grpGetImageProperty @0x6bff3** (28 B): r1==0 -> bl 0x6cc9a
  GL_GetImageWidth (4 B); r1==1 -> bl 0x6cc9e GL_GetImageHeight (4 B);
  otro -> movs r0,#0 @0x6c00a. Fila 0x6bff2.
- **PNG_Write_CRC @0x6bf3d** (36 B): r5 = stream, r4 = ptr; len =
  PNG_ReadInt(stream) bl 0x6bea8 @0x6bf42 (r6 = len); crc =
  PNG_Calculate_CRC(stream, ptr+4, len+4) bl 0x6bf0c @0x6bf4e (r2 =
  len+4, r1 = ptr+4 — CRC cubre len+type); PNG_WriteInt(stream,
  ptr+8+len, crc) bl 0x6be94 @0x6bf52-5a (r1 = ptr+8+len
  @0x6bf56). Fila 0x6bf3c.

Tiempo real: ~8 min. Cola plain "1:1": 46 -> 35.

## §57 u334 — bloque GL color/texturas (4 filas plain "1:1"): re-trazado insn a insn

Sin cambios de codigo (bloque raster "no aplica"/adaptado en el port).
Verificados los cuerpos con capstone + dynsym + PLT:

- **GL_SetColor @0x6ce01** (92 B, 0x6ce00..0x6ce4c): r5 = color 0xRRGGBB.
  Tres veces el mismo patron: canal -> float (__floatsisf 0x6f520) ->
  /255.0f (lit 0x437f0000, __divsf3 0x6f764) -> float a global:
  r = (c>>16)&0xff -> *(0x1ec1b8) (GOT 0x79e68) @0x6ce06-1a; g =
  (c>>8)&0xff -> *(0x1ec1b4) (GOT 0x79e6c) @0x6ce1c-30; b = c&0xff ->
  *(0x1ec1b0) (GOT 0x79e70) @0x6ce32-46. SIN alpha.
- **getColotInt @0x6cb1d** (60 B, helper de color, dynsym): firma
  `(int)packColor(float b?, float g?, float r?)` — cada arg *255.0f
  (__mulsf3 0x6f5cc) -> int (__fixsfsi 0x6f9c0); empaca arg0 |
  arg1<<8 | arg2<<16 @0x6cb3e-4e. Con el orden del caller (r,g,b de
  SetColor) devuelve el color original 0xRRGGBB.
- **GL_CreateTextTexture @0x6cb59** (68 B): color = getColotInt(r,g,b)
  bl 0x6cb1c @0x6cb78 (los 3 floats de los globals de SetColor);
  img = JNI_CreateUTFTextImage(text, color, arg2) bl 0x1b748 @0x6cb82;
  GL_MakeTexture(dst, img) bl 0x6c8a8 @0x6cb8a.
- **GL_CreateMultiTextTexture @0x6cb9d** (80 B): mismo patron; img =
  JNI_CreateUTFMultiTextImage(text, color, a2, a3, CONST 3 (movs
  r3,#3 @0x6cbc2 -> [sp]), *(sp+0x20)) bl 0x1b808 @0x6cbd2; GL_MakeTexture
  bl 0x6c8a8 @0x6cbda. QUIRK: el 5º arg del JNI es la constante 3.
- **GL_CreateSubTextureByImage @0x6cab5** (80 B): img =
  JNI_CreateSubImageByImage(src, x, y, w, h) bl 0x1b600 @0x6cacc (args
  reordenados del caller); ret = GL_MakeTexture(dst, img) bl 0x6c8a8
  @0x6cad4; si 0 -> __android_log_print(4, "TS Ndk OpenGL" @0x74320,
  fmt @0x77523, ...) blx 0x1acc8 @0x6caf0 (log del fallo) y devuelve 0.

Tiempo real: ~9 min. Cola plain "1:1": 35 -> 31.

## §58 u335 — bloque menú: drawMainMenuOption 0x2d8bc + drawNewGame 0x3af70

Re-trazado insn a insn (capstone + dynsym). Sin cambios de codigo.

- **drawMainMenuOption @0x2d8bd** (140 B, 0x2d8bc..0x2d92e):
  1. drawGameUIWidthBox(0, 0x14, 0x96, 0, caso 0x11) bl 0x61964
     @0x2d8ca (r3=0x11 [sp], caja de titulo, MISMA que
     drawSelectHero §1.2);
  2. GRP_SetColor(0x94a6c4) bl 0x69228 @0x2d8d0 (literal
     @0x2d930); GL_SetFontType(3) bl 0x6c278 @0x2d8d6;
  3. GL_DrawString("KEY_STR_2" @0x75dd1, 0x4b, 0x1e, align 4) bl
     0x6c414 @0x2d8e4 (titulo "OPCIONES");
  4. GL_SetFontType(2) @0x2d8ea; drawCancelButton bl 0x60bdc @0x2d8ee;
  5. gate: *(u8*)*(GOT 0x796a8 = 0x10ea5d) == 1 @0x2d8f2-fc → panel:
     drawOptionData(*(GOT 0x79210 = 0x1ec188) = screenW?, -0x8c,
     *(GOT 0x79214 = 0x1ec184) = screenH?, -0x54, *(s8)*(GOT
     0x7925c = 0x10edf1)) bl 0x2944c @0x2d91c; optionDataTouch(r4)
     bl 0x2d7e8 @0x2d922; optionDataKey(r4) bl 0x2d660 @0x2d928
     (los handlers del panel se disparan desde el PAINT del binario —
     quirk medido, no portear asi en el port: el port los llama desde
     el loop, adaptacion ya documentada en optionsmenu.c).
- **drawNewGame @0x3af71** (268 B, 0x3af70..0x3b07c):
  1. Misma caja de titulo 0x11 (0, 0x14, 0x96) bl 0x61964 @0x3af80;
     GRP_SetColor(0x94a6c4) @0x3af86; GL_SetFontType(3) @0x3af8c;
     GL_DrawString("KEY_STR_0" @0x764e1, 0x4b, 0x1e, align 4)
     @0x3af9a (titulo "NUEVA PARTIDA");
  2. GL_SetFontType(2) @0x3afa2; GOT base r4 = 0x79eb4 (lit
     0x3ef08 @0x3af9e);
  3. screenW = *(GOT-0xca4) → r3 [sp+0xc], screenH = *(GOT-0xca0)
     → r5 @0x3afa6-be; x0 = W-0xa0 [sp+0x10], y0 = H-0x71;
  4. Panel: drawGameUIBox(W-0xa0, H-0x71, 0xa0<<1=0x140, 0x50, 0, 0)
     bl 0x61670 @0x3afd2; GRP_SetColor(0xffffff) @0x3afd8;
  5. Loop 3 slots (r6 = 0..2 @0x3b00c-12, r5 y += 0x54):
     ids = *(s16*)(GOT 0xfffff3c4 → tabla de slots)[r6<<1] @0x3afdc-e6;
     si id != -1 (`adds r3,#1; beq` @0x3afe8-a) → drawSaveSlot(W-0xa0,
     H-0x71+0xc+0x54*i, (s8)r6<<24>>24, *(GOT 0x79eb4 base))
     bl 0x3ad84 @0x3aff6; si id == -1 → GL_DrawString("Empty" @0x764db,
     W-0xa0, H-0x71+0x28, align 4) bl 0x6c414 @0x3b008;
  6. Selector: r6 = H-0x2b (second block, y arranca -0x2b tras el
     panel); loop r5 = 0..2 @0x3b026-48: si *(u8*)(GOT 0xfffff3a8)
     == r5 (slot seleccionado @0x3b026-2a) → GRP_DrawImage(*(GOT
     0xfffff408)+0x18, W-0xa0+0x2d+0xff, y, 0) bl 0x6964a @0x3b03a
     (flecha del selector; x = W-0xa0+0x12c — el adds 0xff envuelve
     el byte, mismo estilo del 0x12c medido);
  7. drawCancelButton bl 0x60bdc @0x3b04a.

Estado del port: drawMainMenuOption ya documentado en optionsmenu.c
(cita 0x2d8bc); drawNewGame SIN port (fallo #10, slot de guardado no
llegó a portearse; rayapp.c cae a título). El trazado queda como
insumo para R2. Tiempo real: ~11 min. Cola plain "1:1": 31 -> 29.

## §59 u336 — bloque boot: paintGame 0x230e5 + paintGame2 0x22ec5 + ndkOpenGLInit/Draw

Re-trazado insn a insn (capstone + dynsym + PLT). Sin cambios de codigo
(el ciclo de pintado vive en rayapp.c, territorio COORD; el port ya
reproduce este orden — verificacion de fidelidad del ciclo).

- **paintGame @0x230e5** (32 B): bl paintGame2 0x22ec4 @0x230e6; flag
  *(u8*)*(GOT 0x79450 = 0x10fedc): si != 0 → lo pone a 0 @0x230f6-8 y
  bl spawnMyUnit 0x5b898 @0x230fa (respawn del heroe una vez por carga).
- **paintGame2 @0x22ec5** (196 B, 0x22ec4..0x22f88): keyPressed2 bl
  0x22b20 @0x22ec8; switch (s = *(u32*)*(GOT 0x793d0 = 0x106758)) - 1,
  jt de bytes @0x22ede = `26 02 05 08` (helper __gnu_thumb1_case_uqi
  0x6e990, bl @0x22eda): case 0 → openPaint bl 0x40ccc @0x22f2a;
  case 1 → gamePlayingPaint bl 0x55f80 @0x22ee2; case 2 → drawLoadStatus
  bl 0x22a00 @0x22ee8; case 3 (default >3 → 0x22f2e sin pintar juego) →
  ladder sobre sub = (s8)*(u8*)*(GOT 0x793d4 = 0x10ea41) @0x22eee-1e:
  {0..2, 0x15, 0x1d, 0x21, 0x22} → gameMenuPaint bl 0x420b8 @0x22f24;
  resto (incl. sub < 0) → gamePlayingPaint bl 0x55f80 @0x22f20. TAIL
  comun @0x22f2e: bl drawFrontScreenEffect 0x67a04 (confirma §36.76);
  fade = *(GOT 0x7943c = 0x106701): si != 0 → fade-1 (u8) @0x22f3c-40;
  si quedó 0 → *(GOT 0x7940c = 0x106700) = 0 @0x22f48-4c;
  *(GOT 0x79440 = 0x110004 shotReleased) = 1 @0x22f4e-4; *(GOT 0x79254
  = 0x1066f8) = 0 @0x22f56-5c; bl drawTouchEffect 0x22e6c @0x22f5e;
  bl initTouchEvent 0x22e50 @0x22f62; bl play2 0x58b64 @0x22f66.
- **ndkOpenGLInit @0x1b2f1** (72 B): GL_Init(*(GOT 0x791f4 = 0x1ec1a0),
  *(0x791f8 = 0x1ec190) w, *(0x79200 = 0x1ec18c) h, *(0x791fc =
  0x1ec19c)) bl 0x6c7b0 @0x1b312; GL_SetClip(0, 0, w, h) bl 0x6cce8
  @0x1b31e; bl GameMainInit 0x23098 @0x1b322.
- **ndkOpenGLDraw @0x1b399** (34 B): glClear(0x82<<7 = 0x4100 =
  COLOR|DEPTH) blx 0x1acd4 @0x1b39e; glClearColor(0, 0, 0, 0xfe<<22 =
  0x3f800000 = 1.0f) blx 0x1ace0 @0x1b3ac; bl updateGame 0x230d8
  @0x1b3b0; bl paintGame 0x230e4 @0x1b3b4.

Tiempo real: ~12 min. Cola plain "1:1": 29 -> 25.

## §60 u337 — menú in-game: drawGameUIDialogueBox 0x618ad + drawTextImage 0x622cd

Re-trazado insn a insn (capstone + dynsym). Sin cambios de codigo (ambas
viven adaptadas en rayapp.c, territorio COORD; el trazado fija la
geometría exacta para el A/B visual).

- **drawGameUIDialogueBox @0x618ad** (184 B, 0x618ac..0x61964): firma
  (x, y, w, align, arg4 [sp+0x30], preset [sp+0x34], mode [sp+0x38]).
  GRP_SetAlign(align) bl 0x6ccaa @0x618c8; rec = *(GOT 0x79d30 =
  0x11c8b4): rec[0x20] = 0 (strb @0x618d2, byte 0x1f+1), rec[0x24] =
  0xff @0x618d6; si preset == 0xe @0x618da → campos del preset:
  rec[0x08]=0x14, rec[0x0c]=0x30, rec[0x00]=0, rec[0x04]=0, rec[0x10]=7,
  rec[0x14]=0x18, rec[0x18]=6, rec[0x28]=0x2d2e59 (lit @0x6195c),
  rec[0x1c]=0x10, rec[0x24]=0xcc @0x618de-900. Offset vertical por
  mode @0x61902-2c: mode 1 → off = 0x1e*w/100 + 0x2a (__divsi3
  0x6e9b8), r3 = 0x17; mode 2 → off = 0x46*w/100 - 0x2a, r3 = 0x17;
  otro → off = 0, r3 = 0. y = y + off - r3/2 @0x6193a-6; bl
  drawGameUIBaseDialogueBox(x, y, w, align, *(GOT 0x792bc → 0x11c7b4)
  +8 [sp], rec [sp+4], off [sp+8]) 0x6131c @0x61950.
- **drawTextImage @0x622cd** (248 B, 0x622cc..0x623c4): firma
  (str, x, y, maxW). font/size = GL_GetFontType 0x6c288 / GL_GetFontSize
  0x6c348 @0x622d8-dc; multiline si *(u32)0x110868 > *(u32)0x110864
  @0x622f4: loop por líneas — r4 = inicio, r5 = fin, r6 = línea,
  lineCount [sp+0xc] vs maxVisible *(u32)0x11086c @0x6233c-46: si
  lineCount < max → GL_DrawDataString(str, x, y + 15*line (lsls 4;
  subs = 15*r6 @0x6234a-4e), 0) bl 0x6c5dc @0x62356, line++ y
  lineCount++. Estado de corte [sp+8] @0x62308-38: GL_GetSubStringWidth
  (str, r5, 1) bl 0x6c384 @0x62314 > maxW → 2 (wrap por ancho); r4 >=
  strlen [sp+0x1c] → 1 (fin); char '|' (0x7c) o '\n' (0xa) → 3 (corte
  explícito). Avance @0x62370-9e: salta ' ', '\n', '|' desde r5;
  luego r4 += ((u8)(c+0x50) >= 0x18) ? 2 : 1 (adcs @0x62398-9c —
  doble byte para c >= 0xcc, coreano). Single-line (si
  *(0x110868) <= *(0x110864)) → GL_DrawDataMultiString(str, x, y, maxW,
  0) bl 0x6c6b4 @0x623ae. Globals: 0x110868/0x110864/0x11086c (via GOT
  0x793b4/0x793b8/0x793b0).

Tiempo real: ~12 min. Cola plain "1:1": 25 -> 23.

## §61 u338 — sprites de números: drawImageNumber 0x6084c + loadCutSceneImage 0x470c0

Re-trazado insn a insn (capstone + dynsym + literales). Sin cambios de
codigo (drawImageNumber vive como hook en kill.h, loadCutSceneImage en
rayapp.c — territorio COORD; el trazado fija la semantica exacta).

- **drawImageNumber @0x6084d** (332 B, 0x6084c..0x60998): firma de 8 args
  (number r0, x r1, y r2, align r3, p9 [sp+0x60], p10 u8 [sp+0x64],
  style [sp+0x68], spacing [sp+0x6c]). scale = GRP_GetScale 0x6926c
  @0x60866; alpha = GRP_GetAlpha 0x69238 @0x6086c; n =
  getNumberWidthCount(number) 0x6bc90 @0x60874 (port:
  uitext_number_width_count, u283). Switch(style) por
  __gnu_thumb1_case_uqi 0x6e990 con tabla de 9 bytes @0x60888
  (05 29 29 0b 29 11 17 1d 23; bound cmp #8 bhi @0x6087e):
  style 0 → w=8, h=9, img = *(baseImg 0x11c7b4 via GOT 0x792bc)+0x3c
  (bloque @0x60892); style 3 → w=0xe, h=0x11, img =
  *(gamePlayingImg 0x11c670 via GOT 0x792d4)+4 @0x6089e; style 5 →
  w=4, h=7, img +0x30 @0x608aa; style 6 → w=0x15, h=0x14, img +8
  @0x608b6; style 7 → w=5, h=7, img +0x2c @0x608c2; style 8 → w=6,
  h=7, img +0x28 @0x608ce; styles 1/2/4 y >8 → w=h=img=0 (default
  @0x608da; la tabla manda 1/2/4 al mismo default). Escalado entero:
  D = spacing + spacing*scale/10 (blx __aeabi_idiv 0x6e9b8 @0x608e8);
  wS = w + w*scale/10 @0x608f8; W = n*(wS + D) - D @0x608ee-908
  (resta el spacing final). GRP_SetAlign(&x, &y, W, h, align) bl
  0x6ccaa @0x60916 (h SIN escalar); x_der = x + W @0x6091c. Bucle de
  digitos derecha-a-izquierda (menos significativo primero)
  @0x60926-86: GRP_SetAlpha(alpha) bl 0x69230 y GRP_SetScale(scale) bl
  0x69240 en CADA iteracion (DrawSubImageEX resetea alpha/scale al
  terminar → re-arma por digito); D_i = (i==0) ? 0 : D @0x60932-8;
  offset += wS + D_i @0x60948-4c; dx = x_der - offset @0x6094e;
  idivmod(number, 10) blx 0x6ea94 @0x60956 → digito = number%10,
  number /= 10 (guardado [sp+0x1c] @0x6097c); GRP_DrawSubImageEX(dx,
  y, w, h, img, srcx = digito*w, srcy = 0, p8 = 0, p9, p10) bl
  0x69668 @0x60974 (pila: img=r6, digito*w, 0, 0, p9, p10). Sin
  restauracion final: el reset de la ultima DrawSubImageEX deja
  alpha=255/scale=1.0. Consumidores coherentes: drawKill (kill.h:
  (s16)0x11c42e, x-0x28, y, align 2, 0, 0, style 6, spacing 0);
  contract_inventario (estilo 2, spacing 1); contract_combate 0x4683c.
  p9/p10 son passthrough sin semantica resuelta aqui (PENDIENTE,
  fuera de alcance de esta unidad).

- **loadCutSceneImage @0x470c1** (222 B de codigo 0x470c0..0x4719e +
  pool 0x471a0..0x471d8): t = (s16)hardCutSceneType 0x7cd98 (dynsym,
  via GOT 0x794fc, ldrsh @0x470cc). t == 0 @0x470d8 → r4 =
  cutSceneImage 0x110008 (dynsym, 24 B = 6 slots word, GOT 0x79994):
  para cada slot k de 0..5 con slot[k] == 0 → createImage(&slot[k],
  path) bl 0x60280 (carga PEREZOSA: no libera nada antes). Paths del
  pool 0x471ac..0x471c0 (res/img/effect/): effect_244, effect_278,
  effect_279, effect_33, effect_208, effect_209. t == 1 @0x47142 →
  effect_191, effect_290, effect_291, effect_292 y QUIRK @0x4718e-98:
  el 5.o chequeo lee slot[0x10] pero el createImage escribe en
  r0 = r4+0xc (slot[3], el MISMO del 292) con effect_294 → los slots
  [0x10]/[0x14] quedan sin cargar en modo 1; si slot[0xc] ya era != 0
  no se cargan ni 292 ni 294. Otro valor de t → return sin cargar
  nada (@0x470d4 bne 0x4719c). Divergencias vs el port csh_image_load
  (rayapp.c, territorio COORD — solo se anotan, no se tocan):
  (a) el port trata mode != 0 como set B; el binario SOLO con t == 1
  (otros valores no cargan nada); (b) el port libera todo y recarga;
  el binario es de carga perezosa por slot nulo sin liberar; (c) el
  port pone las 5 imgs del modo 1 en slots 0..4; el binario deja el
  294 en slot[0xc]. Listas y rutas: coinciden 1:1.

Tiempo real: ~11 min. Cola plain "1:1": 23 -> 21.

## §62 u339 — bloque GL: createChangePaletteImage 0x601d4 + GL_DrawSubImageFull 0x6dbe0 + GL_DrawShadowImage 0x6e020

Re-trazado insn a insn (capstone + dynsym + PLT). Sin cambios de codigo.

- **createChangePaletteImage @0x601d5** (172 B, 0x601d4..0x60280):
  firma (a0, a1, paletteIdx). Si paletteIdx < 0 @0x601e4 → bl
  JNI_CreateImage 0x1b491 con r0 = r1 = a1 @0x601e8 y return (r4 = 0
  inicial; devuelve lo que retorne el JNI). Si no: FILE_GetResourceData
  0x6c20d(a1, &buf1 [sp+8]) → handle [sp+4] @0x601f2; FILE_GetResourceData
  (a0, &buf2 [sp+0xc]) @0x601fc (retorno ignorado); pltePos = PNG_Get_PLTE_POS
  0x6bec1(buf1) @0x60202; count = PNG_Get_PLTE_Count 0x6befd(buf1, pltePos)
  @0x6020c (r5 = pltePos, r7 = count). buf2: n = (s8)buf2[4] (ldrsb
  @0x60216); bucle de entradas de 5 bytes @0x6021e-3c: r2 = (s8)cur[5];
  si r2 == paletteIdx → off = UTIL_ByteToInt 0x6bd75(buf2, i*5 + 6)
  @0x60230 y sale; si no i++ (registro de avance r3 += 5). Sin match →
  off = 0 @0x6023e. memcpy(buf1 + pltePos + 8, buf2 + off, count*3)
  blx 0x1ad04 @0x60250 (PLTE data tras header de 8 bytes; 3 bytes por
  entrada); PNG_Write_CRC 0x6bf3d(buf1, pltePos) @0x60258 (re-CRC del
  chunk); r4 = JNI_CreateDataImage 0x1b699(buf1, pltePos) bl 0x1b699
  @0x60260; MC_knlFree 0x6bfc5(buf2) @0x60270 y MC_knlFree(buf1)
  @0x60276. Devuelve r4.

- **GL_DrawSubImageFull @0x6dbe1** (288 B, 0x6dbe0..0x6dcfe): firma
  (x r0, y r1, w r2, h r3, img [sp+0x40], f6 [sp+0x44], f7 [sp+0x48],
  align [sp+0x4c], additive u8 [sp+0x50], arg10 [sp+0x54] sin uso,
  screenH [sp+0x58]). GRP_SetAlign(&x, &y, w, h, align) bl 0x6ccaa
  @0x6dbfe; y_gl = screenH - h - y @0x6dc02-0c (conversion origen
  bottom-left de GL). glPushMatrix blx 0x1af14 @0x6dc0e; glEnable
  (GL_TEXTURE_2D 0xde1) blx 0x1ae6c @0x6dc14; glEnable(GL_BLEND 0xbe2)
  @0x6dc1a; glBindTexture(GL_TEXTURE_2D, img[0]) blx 0x1ae24 @0x6dc24
  (r1 = [img], primer word = id de textura). Mezcla @0x6dc28-4e: alphaG
  = *(GOT 0x79e74 = 0x1ec1bc); si alphaG >= 1.0f (__aeabi_fcmpge
  0x6f998) → glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA 0x303); si no →
  glBlendFunc(GL_SRC_ALPHA 0x302, additive != 0 ? GL_ONE : 0x303) blx
  0x1adf4 @0x6dc4e. glColor4f(1.0f, 1.0f, 1.0f, alphaG) blx 0x1ae90
  @0x6dc5a. Coords a float (__aeabi_i2f 0x6f520): x, y_gl, w, h, f6,
  f7; r4 = 0x3f800000 → [sp+0xc]. GL_DrawTexture(x, y_gl, w, h, pila:
  img, f6, f7, 1.0f) bl 0x6d178 @0x6dc9a. glDisable(0xbe2)/glDisable
  (0xde1)/glPopMatrix @0x6dca0-b0. Restauracion @0x6dcae-d2:
  glColor4f(*0x1ec1b8, *0x1ec1b4, *0x1ec1b0, *0x1ec1bc) (los globals de
  GL_SetColor, u334) via GOT 0x79e68/0x79e6c/0x79e70/0x79e74;
  GL_SetAlpha(0xff) bl 0x6cda0 @0x6dcce; glBlendFunc(0x302, 0x303)
  @0x6dcd6.

- **GL_DrawShadowImage @0x6e021** (352 B, 0x6e020..0x6e158): firma (x,
  y, w, h, tex [sp+0x38], align [sp+0x3c], colorMode [sp+0x40],
  additive u8 [sp+0x44]). scaleF = GL_GetScale 0x6ce98 @0x6e032 (r4,
  float); wS = (int)(w * scaleF) (__mulsf3 0x6f5cc + __fixsfsi 0x6f9c0
  @0x6e04a); hS = (int)(h * scaleF) @0x6e058. GRP_SetAlign(&x, &y, wS,
  hS, align) bl 0x6ccaa @0x6e06e; y_gl = *(*(GOT 0x79200) = altura de
  pantalla 0x1ec18c) - hS - y @0x6e072-80. glPushMatrix; glEnable
  (TEXTURE_2D); glEnable(BLEND); misma mezcla que DrawSubImageFull
  @0x6e092-b4 (alphaG = *(GOT 0x79e74); fcmpge 1.0f → (GL_ONE, 0x303);
  si no (0x302, additive ? GL_ONE : 0x303)). Color por switch(colorMode)
  jt uqi @0x6e0cc, tabla 8 bytes @0x6e0d0 (0d 04 04 0d 04 04 09 09):
  case 1/2/4/5 → glColor4f(r, g, b, alphaG) con los globals 0x1ec1b8/
  b4/b0 (bloque @0x6e0d8); case 0/3 → glColor4f(1.0f, 1.0f, 1.0f,
  alphaG) @0x6e0ea; case 6/7 → glBlendFunc(0x302, GL_ONE) @0x6e0e2 +
  glColor4f(1, 1, 1, alphaG); colorMode > 7 → sin glColor. Coords a
  float; GL_DrawShadowTexture(x, y_gl, w, h, tex) bl 0x6d968 @0x6e112
  (280 B, dynsym). glDisable x2 + glPopMatrix @0x6e116-22; restauracion
  glColor4f(r, g, b, alphaG) @0x6e126; GL_SetAlpha(0xff) @0x6e134;
  resets finales: GL_SetRotate(0) bl 0x6cea8 @0x6e13a, GL_SetScale
  (0x3f800000 = 1.0f) bl 0x6ce88 @0x6e142, GL_SetFlipType(0) bl 0x6cec8
  @0x6e148 (el mismo GL_SetFlipType de u333); glBlendFunc(0x302, 0x303)
  @0x6e150.

Tiempo real: ~10 min. Cola plain "1:1": 21 -> 18.

## §63 u340 — GRP_Init 0x697b4 + GL_DrawMultiString 0x6c4f4 + lote libgcc/PLT "no aplica"

Re-trazado insn a insn. Sin cambios de codigo.

- **GRP_Init @0x697b5** (424 B, 0x697b4..0x6995c): bl
  isTouchScreenSupport 0x691a1 @0x697b8 (retorno ignorado); bl
  setTouchPhone 0x691a5 @0x697bc; setViewType(2) bl 0x691c9 @0x697c4.
  *(GOT 0x79df8 → 0x1d6424) = 0 @0x697d4; memset(*(GOT 0x79df4 →
  0x1d6434), 0, 0x24) blx 0x1ad10 @0x697da. GRP_SetBufferEffect 0x69789
  (0,0,0,0; pila 0, 0, -1, -1, -1) bl @0x697f4 ([sp+8/0xc/0x10] =
  0xffffffff @0x697de-e2). memset(*(GOT 0x79dfc → 0x1d6458), 0, 0x44)
  @0x69800. bl initUtil_LIB 0x6be79 @0x69804. Generacion de 5 tablas
  (todas via GOT base 0x79eb4): t1 = *(GOT 0x79e00 → 0x1b640c), t2 =
  *(GOT 0x79e04 → 0x13640c), t3 = *(GOT 0x79e08 → 0x13540c), t4 =
  *(GOT 0x79e0c), t5 = *(GOT 0x79e10). Bucles insn-a-insn:
  @0x69854-846 (t1): 32 pasadas (r5 += 0x20 hasta 0x400), r0
  decrementa desde 0 (@0x6983e subs #1), 32 filas x 32 words por
  pasada; valor = r2 + (acc >> 5) con clamp superior 0x1f
  (@0x69818-1e). @0x698a0-88e (t2, mismo esqueleto): clamp 0x3f
  (@0x69860-6). @0x69898-904 (t3): constantes 0x3c1 (lit @0x6994c) y
  limite r2 >= -0x3e0 (lit 0xfffffc20 @0x6992c... @0x698b6), shift #6
  y clamp r6=0x3f (@0x698dc-e2). @0x698fc-904 (t4): constante 0xf81
  (lit @0x69954), limite -0xfc0 (lit 0xfffff040 @0x698f0), mismo
  cuerpo. @0x69912-20 (t5): rampa de 256 words: *(t5++) = (i * 0xff) /
  0x2000 con i = 0..0x1fe0 paso 0x20 (blx __divsi3 0x6e9b8 @0x69916).
  Semantica geometrica de t1..t4 (gradientes/sen-cos?) no deducible
  de la llamada sola — PENDIENTE, anotado sin inventar.

- **GL_DrawMultiString @0x6c4f5** (232 B, 0x6c4f4..0x6c5d4): firma
  (str r0, x r1, y r2, arg4 r3, arg5 [sp+0x48]). font = GL_GetFontType
  0x6c288 @0x6c500; tmp = strdup(str) blx 0x1cc74 @0x6c508 (QUIRK: tmp
  nunca se libera); if (*tmp == 0) → return @0x6c510. Cache por font:
  base = *(GOT 0x79e5c → 0x1ea140); entry = base + font*2060 + 0xc
  (r6 = ((font*256+font)*2+font)*4 = font*2060 @0x6c516-24); if
  strcmp(entry, tmp) != 0 blx 0x1ad1c @0x6c52e → strcpy(entry, tmp)
  blx 0x1ad28 @0x6c540 + GL_DestroyTexture(*(base + font*2060)) bl
  0x6cc84 @0x6c546 + GL_CreateMultiTextTexture(entry, tmp,
  (b?1:2)*entry[+8], arg5*(b!=0), arg4) bl 0x6cb9c @0x6c566 (b = (s8)
  *(GOT 0x7920c → 0x1ec180), ldrb @0x6c54a; rsbs/adcs = bool @0x6c550-2;
  factor 1 si b!=0 sino 2 @0x6c556). Despues (siempre): w =
  GL_GetImageWidth(*(base + font*2060)) bl 0x6cc9a @0x6c576; h =
  GL_GetImageHeight bl 0x6cc9e @0x6c57e. Si b != 0: GL_SetScale
  (0x3f000000 = 0.5f) bl 0x6ce88 @0x6c58e y GL_DrawSubImageEX(x, y, w,
  h; pila: img, 0, 0, arg4, 0, 1) bl 0x6dd00 @0x6c5ae; si no:
  GL_DrawSubImage(x, y, w, h; pila: img, 0, 0, arg4, 1) bl 0x6da80
  @0x6c5cc. Sin reset final de escala en la rama b!=0 (queda 0.5 —
  como el binario).

- **Lote "no aplica" (justificacion por fila, sin cuerpo C propio)**:
  - glBlendFunc @0x1adf4: stub PLT de la libGL del sistema (rel.plt idx
    29); el port lo resuelve en el raster GL propio (rayapp.c/gl.c del
    COORD) — no hay codigo de juego que portear.
  - __aeabi_fcmpgt 0x6f9ac (20 B), __aeabi_uidivmod 0x718ac, __muldi3
    0x6fa70: rutinas libgcc del compilador (comparacion float unsigned
    / division-modulo u64 / mult 64x64); en C99 nativo el compilador
    las emite solo si hace falta. Verificadas por dynsym + tamaño; no
    aplican como port.
  - abort @0x1b034: stub PLT (libc).
  - _INIT_0 @0x22fd4: init de constructores C++ del NDK (llamada a
    inicializadores estaticos); sin homologo en el port C99 plano.

Tiempo real: ~14 min. Cola plain "1:1": 18 -> 11.

## §64 u341 — checkNewFreePowerDungeon 0x49f5c + caseD_4 (unitWarMove 0x54808, caso 4)

Re-trazado insn a insn. Sin cambios de codigo.

- **checkNewFreePowerDungeon @0x49f5d** (96 B, 0x49f5c..0x49fb2): bl
  getCurrentTime 0x47d28 @0x49f5e (llena *(GOT 0x794a0) = 0x10fff0 =
  {y+1900, m, d, h, min}, ver contract_map:1061); ldm r3!, {r4,r5,r6}
  @0x49f68 → (y', m, d); bl loadJoypadFromFile 0x49e30 @0x49f6a
  (retorno queda en r0); st = *(GOT 0x799e4 → 0x11bbb0) = m_stFreeTicket
  {anio, mes, dia, flag+0xc} (contract_map:1064): si st.flag > 0 →
  return r0 (de loadJoypadFromFile) @0x49f7a. Comparacion
  lexicografica por el primer campo que difiere @0x49f7c-9e: st.anio ==
  y' → st.mes == m → st.dia == d → ya guardado → return; si el campo
  nuevo es MAYOR (bgt) → update @0x49fa0: st.{anio,mes,dia} = (y', m,
  d), st.flag = 1, bl saveJoypad2File 0x49d3c @0x49faa, return 1
  (@0x49fae adds r0,r4,#0 con r4 = 1); si menor → return r0 sin nada.

- **caseD_4 @0x54f6a** (fila move.c): NO es funcion propia — es el caso
  4 del jumptable de unitWarMove @0x54809 (1904 B, dynsym 0x54808) que
  salta DIRECTO al epilogo compartido. Switch sobre (s8)u[0x96]
  (ldrsb @0x54814) via __gnu_thumb1_case_uhi 0x6e9a4 @0x5481c, tabla
  de 5 entries u16 @0x54820 (0a 00 | 0a 00 | 05 00 | 28 00 | a5 03):
  case 0/1 → 0x54834 (byte de ataque pendiente: getCurrentWeaponType
  0x5b338 == 2 → *(GOT 0x7935c... lit 0xfffffd00) timer <= 0 → 8 sino
  flag=0; sino searchSwordUnitAttack 0x4bef0 + flag=0); case 2 →
  0x5482a: bl ACTION_ATTACK_commonAct 0x54070 @0x5482c + bl 0x54f6a;
  case 3 → 0x54870: setUnitStatus(u, 0) bl 0x58df0 @0x54874 + cae al
  default 0x54878; case 4 → 0x54f6a (RETORNO INMEDIATO — la animacion
  del tick la gestiona el caller; confirma contract_move:93); default
  (>4) → 0x54878 (setUnitDirection 0x58de8 + bloque de estado). Epilogo
  compartido 0x54f6a: add sp,#0x4c; pop {r4-r7,pc}. Ramas que caen al
  epilogo por la cola 0x54f18-0x54f66: (a) bl moveMap 0x59cc8(r5,
  (s8)u[0x83], 0, 0, [sp]=0) @0x54f2a; si == 0 → return; (b) x =
  cPtO((s16)u[0x92]) bl 0x60d10 @0x54f3a, y = cPtO((s16)u[0x94])
  @0x54f46, putEvent 0x245dc([sp+0x18], 2, 0, y, x) bl @0x54f54
  (putEvent tipo 2); (c) rama 0x54f5a (tambien alcanzada desde
  0x54898): if ((s8)*r4 == 0xb) → return; sino setUnitStatus(u, 0) bl
  0x58df0 @0x54f66.

Tiempo real: ~9 min. Cola plain "1:1": 11 -> 9.

## §65 u342 — drawPublishLogo 0x2a4e8 (736 B): re-trazado insn a insn

Sin cambios de codigo (pantalla de logo/publish; no portada — el trazado
fija la secuencia exacta para la fase render).

- **drawPublishLogo @0x2a4e9** (0x2a4e8..0x2a7c8 + pool): void(void).
  GRP_SetColor(0xffffff) bl 0x69228 @0x2a4f0; W = *(GOT 0x791f8 =
  0x1ec190), H = *(GOT 0x79200 = 0x1ec18c); GRP_FillBox(0, 0, W, H, 0,
  0) bl 0x69370 @0x2a50a (borrado blanco total). g = *(GOT 0x79660 =
  0x10ede8) (estado del logo): si g <= 4 → return @0x2a51c. Tablas:
  stringData = *(GOT 0x796b8 = 0x7ce1c) (bytes con signo, paso 3),
  layout = *(GOT 0x796c0 = 0x7cf45) (u8), quads = *(GOT 0x796bc =
  0x7ce46) (cuartetos {w, dx, dy, h} por glifo, c*4), img = *(GOT
  0x7965c = 0x11c5cc), alphaCnt = 0x11c5ca (GOT 0x79658). idx(g) =
  (g <= 0x18) ? (g-5)*2 : 0x26.
- **Fase 1 (4 < g <= 0x22)** @0x2a52c-0x2a64a, loop i = 0..: cx = W/2
  ([sp+0x1c], asrs #1), cy = H/2; off = layout[idx] + i; c = (s8)
  stringData[3*off]; d0 = quads[c*4+0] → w, d1 = quads[c*4+1] → x = cx
  + (s8)d1 (lsls/asrs #0x18 sign-extend @0x2a558-5a), d2 = quads
  [c*4+2] → y = cy + (s8)d2, d3 = quads[c*4+3]; GRP_DrawSubImage(x, y,
  w, h, img, d2, d3, 0, 0) bl 0x69618 @0x2a632. Bound: n = layout
  [(g <= 0x18) ? g*2-9 : 0x27] @0x2a638-44; si i >= n → salir. Al
  salir, si g == 0x22 @0x2a64c: bl setProcessTime 0x61d9c @0x2a652;
  *(u16*)0x11c5ca = 0xff (strh) @0x2a65c; return.
- **Fase 2 (g > 0x22)** @0x2a660: a = (s16)*(u16*)0x11c5ca (ldrsh);
  GRP_SetAlpha(a) bl 0x69230 @0x2a668; MISMO loop de letras
  @0x2a66c-0x2a776 (insn a insn identico al de fase 1, con la alpha
  puesta); al salir: bl getProcessTime 0x61db4 @0x2a790; si r1 > 0 →
  decae; si r1 == 0 y t <= 0x3e8 (0xfa<<2) → return; sino @0x2a7a2:
  *(u16*)0x11c5ca = (u16)(valor - 15) @0x2a7a6-ae; si quedó <= 0: bl
  freeTmpImgs 0x6066d @0x2a7b8 y bl setGameStatusGameMenu(4) 0x29eac
  @0x2a7be. Epilogo @0x2a7c2.

Tiempo real: ~12 min. Cola plain "1:1": 9 -> 8.

**CORRECCION u-D1 (2026-12-19, port 1:1 + golden)**: los roles de las
3 tablas estaban ROTADOS en el trazado de arriba (verificado re-leyendo
los literales GOT y los ldrsb/ldrb/lsls #2 insn a insn):

- `stringData = *(GOT 0x796b8 = 0x7ce1c)` es la **TABLA INDICE** (T0,
  42 u8 = 21 pares {start, count}), NO la de records: se lee con
  `ldrb` (u8) y entra en idx2 = (g <= 0x18) ? (g-5)*2 : 0x26 y
  bound = (g <= 0x18) ? g*2-9 : 0x27.
- `quads = *(GOT 0x796bc = 0x7ce46)` son los **RECORDS {c, dx, dy}**
  (T1, 85 records x 3 s8 = 0xff bytes, termina exacto en 0x7cf45), NO
  cuartetos: c = (s8)T1[3*off] (ldrsb), dx = (s8)T1[3*off+1],
  dy = (s8)T1[3*off+2]. dx/dy se suman a W/2 y H/2 — **NO vienen de
  quads** como decia el trazado; el "d1/d2" del texto de arriba es
  dx/dy del record.
- `layout = *(GOT 0x796c0 = 0x7cf45)` son las **METRICAS por char**
  (T2, 25 entries x 4 u8 {w, h, srcx, srcy}, 0x7cf45..0x7cfa9),
  indexadas con 4*c (lsls #2): w = T2[4c], h = T2[4c+1],
  srcx = T2[4c+2], srcy = T2[4c+3] (args [sp+4]/[sp+8] del bl
  0x69618); chars 0-19 = linea de texto, 20-24 = wordmark 151x22.
- El SetAlpha de fase 2 NO es inocuo: el back-edge 0x2a78e
  `b 0x2a660` re-ejecuta `ldrsh + bl 0x69230` ANTES de cada draw y el
  draw termina reseteando alpha a 0xff (@0x7dd00), asi que sin el
  re-armado solo el primer glifo saldria atenuado.
- getProcessTime @0x61db4 devuelve el **ELAPSED 64-bit (r0 = lo,
  r1 = hi), no un booleano**: asrs r3,r5,#31 + mvns + asrs + ands
  @0x61dc8-0x61dd0 saturan la resta negativa a (0,0) (verificado por
  bytes; corregido en port/src/boot.c y espejo combo_test ppt).
- El decay comprueba el valor NUEVO: subs 0xf + strh @0x2a7ae y
  `lsls/asrs #0x10 + cmp #0 + bgt` @0x2a7b0-b6 sobre el valor ya
  almacenado.

Port: `draw_publish_logo` en port/src/boot.c (cableado en open_paint
case 3); golden `tests/bootpub_test.py` (76 frames, checksum del
canvas 480x320 píxel a píxel contra espejo PIL independiente).

## §66 u343 — drawUnitEffect 0x5b464 (928 B): re-trazado insn a insn

Sin cambios de codigo (efectos sobre unidad en la pool; el trazado fija
condiciones y llamadas exactas para la fase render).

- **drawUnitEffect @0x5b465** (0x5b464..0x5b7ee): firma (u r0, y r1,
  x r2, type u8 r3). Si (u8)type <= 1 → return @0x5b47c. Si
  (s16)u[0xa6] == 1 y (s8)u[0x12] ∉ {9, 0xa} → drawMonsterBuffIcon(u)
  bl 0x57f20 @0x5b49a. Si (s16)u[0xa6] == 0 y (s8)u[0] != (s8)
  *(*(GOT 0x79318 = 0x11181c)) @0x5b4ae-be (no es su turno): barras de
  seleccion — GRP_SetColor(0xff0000) @0x5b4c2, GRP_SetColor(0)
  @0x5b4c8, GRP_FillBox(x-0x10, y, 0x20, 6, 0, 0) bl 0x69370
  @0x5b4de; GRP_SetColor(0xff7149) @0x5b4e4, wHP = u[0x1c]*0x1e/u[0x20]
  (__divsi3 0x6e9b8 @0x5b4fc), GRP_FillBox(y-0xf, x+1, wHP, 4, 0, 0)
  @0x5b50c; GRP_SetColor(0xaed9) @0x5b512, wMP = ((s16)u[0x1da] << 5) /
  (s16)u[0x1d8] @0x5b52a, GRP_FillBox(x-0x10, y+8, wMP, 2, 0, 0)
  @0x5b53a. Si (s16)u[2] == 0x47 (boss) @0x5b542: fase = (tick % 12)/3
  (tick = *(GOT 0x79250 = 0x1ea100), idivmod 0x6ea94 + divsi3
  @0x5b54e-6); si fase == 3 → 1; GRP_SetAlpha(255 - 50*fase)
  @0x5b568; GRP_DrawImageEX(*(gamePlayingImg 0x11c670)+0xf4, y, x+5,
  1, [sp]=7, [sp+4]=1) bl 0x69736 @0x5b582. Si (u8)type != 0xff →
  return @0x5b58c.
- Switch (u8)u[0x96] @0x5b592-0xa0: == 4 → 0x5b632; == 0x2d → 0x5b5a2;
  otro → cola 0x5b7b8.
- **Caso 0x2d** @0x5b5a2: si *(u8*)(u+0xd4) != 0x22 → cola. k =
  (s8)u[0xd5] % 3 (idivmod @0x5b5b4); GRP_SetAlpha(255 - 100*(2-k))
  @0x5b5ca; GRP_DrawImage(*(0x11c62c via GOT 0x79968)+0x3c, y, x-0x2d,
  1, [sp]=4) bl 0x6964a @0x5b5e8; loop j = 0..3 @0x5b5f8-62e:
  GRP_SetAlpha(*(GOT 0x79c60 = 0x7d878)[k*0x10 + j]) @0x5b5fe;
  GRP_DrawImage(*(0x11c62c)+0x40, y + (s8)*(GOT 0x79c64 = 0x7d8b4)
  [k*4+j], x-0x2d + (s8)*(GOT 0x79c68 = 0x7d8a8)[k*4+j], 1, [sp]=4)
  @0x5b628.
- **Caso 4** @0x5b632: si (s16)u[0xa6] == 0: exige *(GOT 0x79324 =
  0x110efe) (s16) == 1 @0x5b646, *(GOT 0x7949c = 0x110dae) != 3
  @0x5b656 y (s16)u[0xac] > 5 @0x5b664; entonces u[0x1c] = u[0x20]
  @0x5b66c, bl setUnitStatus(u, r1 heredado) 0x58df0 @0x5b66e (r1 sin
  asignacion visible en esta ruta — PENDIENTE re-verificar),
  *(GOT 0x7931c = 0x10fee0) = 0x12 @0x5b678. Si (s16)u[0xa6] != 0 →
  0x5b67c: si (s8)u[0x12] == 0xa y u[0x14] <= 0: flag *(0x11c420): si
  0 y (s16)u[0xac] == 2 → flag = 1 + play(0x1a) bl 0x58a20 @0x5b6a6;
  si (s16)u[0xac] == 3 → *(0x11c420) = 0 @0x5b6bc.
- **Comun** @0x5b6c0: t = getEnemyType(u) bl 0x5b44c @0x5b6c2; si t ==
  3 → idx = (s16)u[0xac] - 2 (0..3, bhi @0x5b6d6), switch jt uqi
  @0x5b6dc (tabla 02 0c 11 34): case 0 → GRP_DrawImage(*(0x11c62c)
  +0x11)[+0x2c], y, x-0x12, 4, [sp]=1) bl 0x6964a @0x5b6f2; case 1/2/3
  → GRP_SetScale(10) bl 0x69240 + GRP_DrawImageEX(img = [base+0x2c/0x30
  /0x34], y, x-0x12, 4, [sp]=0, [sp+4]=1) bl 0x69736 @0x5b760. Flags:
  *(0x11c420): si 0 y (s16)u[0xac] == 2 → flag = 1 + play(0x19)
  @0x5b77a; segunda flag check → play(0x19) @0x5b79e; si (s16)u[0xac]
  == 3 → *(0x11c420) = 0 @0x5b7b6.
- **Cola** @0x5b7b8: r5 += 0xc8 (siguiente slot de la pool, 200 B);
  b = *(u8*)r5; si (s8)b != 0xff: m = tick % 4 con manejo de signo
  (@0x5b7d0-e0, and 0x80000003 + fix negativo); drawEmoticon(x - 0x41
  + (m >> 1), y - 9, ...) bl 0x599bc @0x5b7e6.

Tiempo real: ~14 min. Cola plain "1:1": 8 -> 7.

## §67 u344 — optionDataKey 0x2d660 + checkAndDo 0x4ea18

Re-trazado insn a insn. Sin cambios de codigo.

- **optionDataKey @0x2d661** (0x2d660..0x2d7b2, 338 B): firma (opt r0 =
  puntero al byte de la opcion). Si *(GOT 0x79254 = 0x1066f8) (fade
  activo) != 0 → return @0x2d670. sel = *(GOT 0x79258 = 0x1066f4)
  (int). Switch sobre sel @0x2d67e-0xd0: sel 0/0x32 → 0x2d6bc (ciclo
  atras: *opt = (*opt == 0) ? 3 : *opt - 1); sel 0x38/-2 → 0x2d6c8
  (ciclo adelante: *opt = (*opt == 3) ? 0 : *opt + 1); sel 0x34/-4/-3
  → 0x2d6da (por (s8)*opt, bound > 3, jt uqi @0x2d6e8, tabla 2 bytes
  10 1a): case 0 → toggle *(GOT 0x79344) ^= (1 - idx) @0x2d76e-74;
  case 1 → toggle *(GOT 0x79340) @0x2d71c-76e. sel 0x36/-5 → 0x2d6f4
  (por (s8)*opt, bound > 4, jt uqi @0x2d702): case 0 → toggle
  *(GOT 0x79338) @0x2d70e-14 + vib(500) bl 0x60c40 @0x2d716 (r0 =
  0x1f4); case 1 → toggle *(GOT 0x79348) @0x2d75c-66; si el toggle
  quedó 0 → BGM_StopMusic bl 0x6c124 @0x2d756; sino play(0x1b, 0) bl
  0x58a20 @0x2d7ac... (via 0x2d76a→0x2d7aa). sel 0x30/-0x10 → 0x2d778:
  g = *(GOT 0x793d0 = 0x106758): g == 1 → setGameStatusGameMenu(7) bl
  0x29eac @0x2d78a + *opt = 2 @0x2d790; g == 4 → changeInGameMenu(7, 0)
  bl 0x2cbb0 @0x2d798 + *(GOT 0x796f0) = 1 @0x2d7a2; luego bl
  saveOption 0x49914 @0x2d7a4 y play(0x1c, 0) bl 0x58a20 @0x2d7ac.
  Toggle-targets (bytes de opciones, valores iniciales .data): GOT
  0x79338/0x79340/0x79344/0x79348/0x79358.

- **checkAndDo @0x4ea19** (304 B, 0x4ea18..0x4eb28): actor = *(*(GOT
  0x79318 = 0x11181c)); dirTable = *(GOT 0x79490 = 0x7d8c0) (byte-pairs
  {dx, dy} por dir). px = cPtO((s16)actor[0x92]) bl 0x60d10 @0x4ea34;
  dir = (s8)actor[0x97] @0x4ea56; nx = px + (s8)dirTable[dir*2]
  @0x4ea5e; si nx < 0 → return 0 @0x4ea60. board = *(GOT 0x79420 =
  0x116508); si nx >= (s8)board[0x5155] (w) → return 0 @0x4ea70. ny =
  cPtO((s16)actor[0x94]) + (s8)dirTable[dir*2+1] @0x4ea8c; si ny < 0
  o >= (s8)board[0x5156] (h) → return 0. handleLootDropItem((s16)
  actor[0x92], (s16)actor[0x94]) bl 0x4e9b0 @0x4eaa6; si != 0 →
  return 0. occ = (s8)*(board + 0x472c + nx*0x33 + ny) @0x4eaba-c0: si
  occ == 0x7f (vacio) u occ == 0xff → 0x4eaee; sino: entry = *(GOT
  0x7935c = 0x1119fc) + occ*480 (lsls #4; subs; lsls #5 = *15*32
  @0x4eaca-d4); si (s16)entry[0xa6] == 2 @0x4eadc → putEvent(board, 2,
  nx, ny, [sp]=ny) bl 0x245dc @0x4eae8 y return 1. Caso libre
  @0x4eaee: v = (s16)*(board + (nx*0x33 + ny + 0x196c)*2 + 2)
  @0x4eaf2-b02 (array de shorts +0x32d8); si v == -1 → return 0; sino
  putEvent(board, 2, nx, ny, [sp]=ny) bl 0x245dc @0x4eb12 + runEvent
  (board) bl 0x276e0 @0x4eb18; return (ret != 0) (subs/sbcs
  @0x4eb1e-20).

Tiempo real: ~13 min. Cola plain "1:1": 7 -> 5.

## §68 u345 — initFunction 0x225b0 (656 B): re-trazado insn a insn

Sin cambios de codigo (inicializador de estado de nueva partida/piso; el
port ya cubre la mayoria via sus inits propios — el trazado fija el
orden y los valores exactos).

- **initFunction @0x225b1** (0x225b0..0x22840, args r0-r2 reservados en
  pila por el push {r0,r1,r2,...}): bl initPopupInfo 0x2cb30 @0x225b4;
  bl initItemFunction 0x6263c @0x225b8; memset(*(GOT 0x7922c =
  0x10675c), 0, 0x200) blx 0x1ad10 @0x225c8. Resets @0x225cc-0x22724
  (todos via GOT base 0x79eb4, valores medidos): *(GOT 0x7932c =
  0x1066d0): [0x14] = -1, [0x11] = 0; *(GOT 0x79250 = 0x1ea100) (tick)
  = 0; *(GOT 0x79330 = 0x106749) = 1; *(GOT 0x79334 = 0x7cd7c) = 1;
  *(GOT 0x79338 = 0x106746) = 5; *(GOT 0x7933c = 0x106744) = 0x00ff
  (strh); toggles de opciones: *(GOT 0x79340 = 0x10e99a) = 1,
  *(GOT 0x79344 = 0x10673e) = 1, *(GOT 0x79348 = 0x10673d) = 1,
  *(GOT 0x7934c = 0x10673c) = 0, *(GOT 0x79350 = 0x106730) = 0,
  *(GOT 0x79354 = 0x10673a) = 1, *(GOT 0x79358 = 0x106739) = 0.
  Pool de slots: base = *(GOT 0x7930c = 0x1062e8): por slot (stride
  0x1e0 = 15*32): [0] = 0xffff (strh -1), [2] = -1, [3] = 0xff,
  [6..0xc] = -1; segunda mitad (+0x1dd+0xff=0x2dc... desplazamientos
  acumulados 0x1dd/0xff/0xe1/0xff): [base+0x2dc] = -1 (strh), +0xe1
  mas: [base+0x3bd]... — bucle @0x22636-6c con r0 acumulando
  0xe1+0xff+0xe1+0xff... = 0x1e0 por iteracion (40 iteraciones,
  cmp r0, 0x96<<7 = 0x4b00 @0x2266a); luego bl returnUnitToPool
  0x46d64(base + i*0x1e0) bl @0x22732 para i = 0..0x27 (jt @0x22736).
  Mas resets @0x2266e-0x22724: *(GOT 0x79360 = 0x1164fd) = -1 (strb
  r1 con r1 = -1 de rsbs @0x22664); *(GOT 0x79364 = 0x110f02) = 0;
  *(GOT 0x79368 = 0x110f05) = 8; *(GOT 0x7936c = 0x110f04) = 8;
  *(GOT 0x79370 = 0x10fede) = 0; *(GOT 0x79374 = 0x110f01) = 1;
  *(GOT 0x79378 = 0x110f00) = 1; *(GOT 0x79324 = 0x110efe) = 0xffff
  (strh -1); *(GOT 0x79328 = 0x110efc) = -1 (strh); *(GOT 0x7937c =
  0x110af4) = -1 (strh); *(GOT 0x79380 = 0x110aec) = 0; *(GOT 0x79384
  = 0x110adc) = -1 (str); *(GOT 0x79388 = 0x110ad0): [0] = 0, [4] = 0,
  [8] = 0; *(GOT 0x7938c = 0x110a39) = 0x1f (str r2 con r2 = 0x1f de
  movs @0x226a0); *(GOT 0x79390 = 0x110a38) = 0x1f; *(GOT 0x79394 =
  0x110a34) = 0x1f; *(GOT 0x79398 = 0x110a1f) = -1 (strb r1);
  *(GOT 0x7939c = 0x110a0e) = 0; *(GOT 0x793a0 = 0x110a0d) = 0;
  *(GOT 0x793a4 = 0x1109c0) = -1 (strb); *(GOT 0x793a8 = 0x1109bc) =
  0; *(GOT 0x793ac = 0x110870) = 0; *(GOT 0x793b0 = 0x11086c) = -1
  (str); *(GOT 0x793b4 = 0x110868) = 0; *(GOT 0x793b8+) = 0 (varios
  str/strb hasta lit 0xfffff510 = *(0x110... via GOT 0x793c4?) —
  secuencia de ceros). Inits finales @0x2273a-0x22780: bl
  initEffectObject 0x67ad0; bl initSkillObject 0x6b838; bl
  initUIBaseBox 0x60e90; bl initDropItem 0x4eddc; bl
  setMapParticleIndex(-1) 0x23b1c @0x2274e; bl NET_InitNetwork1 0x6b054
  @0x22752; bl initNetworkUI 0x1dca8 @0x22756; bl
  initCashDungeonPlayStruct 0x50d68 @0x2275a; *(GOT 0x793c8? lit
  0xfffff3c4): [0]/[2]/[4] = -1 (strh x3) @0x22762-6; bl
  isThisTouchPhone 0x691b4 @0x22768; r0 = (ret != 0) ? 1 : 0; bl
  setGameServiceType(r0) 0x601b4 @0x22772; *(GOT 0x793cc? lit
  0xfffff514) = 1 @0x2277e; bl setRegistExperience 0x1d32c @0x22780;
  pop.

Tiempo real: ~11 min. Cola plain "1:1": 5 -> 4.

## §69 u346 — updateOurLeader 0x54f78 (652 B): re-trazado insn a insn

Sin cambios de codigo (tick del lider en campo; el port lo cubre con su
update propio — trazado como insumo de verificacion).

- **updateOurLeader @0x54f79** (0x54f78..0x551ce): u = *(GOT 0x79318 =
  0x11181c) (lider) @0x54f86; t = *(GOT 0x798c8): si > 0 → -1
  @0x54f8e-94; bl updateEventPlayTime 0x2771c @0x54f96; t2 = *(GOT
  0x79314): si > 0 → -1 @0x54fa0-6; loop k = 0..4 @0x54faa-d2 sobre
  *(GOT 0x798b4): si *p > 0 → -1; si quedó 0 → putEvent(*(GOT 0x79948),
  2, 0x10, 0x12, [sp]=0) bl 0x245dc @0x54fc8; t3 = *(GOT 0x79bb4 =
  0x10ff3c): si > 0 → -1 @0x54fd8. bl updateSkillBuff(u) 0x57dd8
  @0x54fe4; bl updateUnitActionCount(u) 0x58ecc @0x54fea; bl
  unitWarMove(u, *(GOT 0x79948)) 0x54808 @0x54ff4.
- **Regen** @0x54ff8-0x55038: periodo = ((u8)u[0x96] <= 1) ? 0x14 :
  0x28 @0x54ffe-04; tick = *(GOT 0x79250 = 0x1ea100); si tick % periodo
  == 0 (idivmod 0x6ea94 @0x5500e): u[0x1c] (HP) += (s8)u[0x2c]
  @0x5501a-20; clamp a u[0x20] (maxHP) @0x5502c-30; u[0x24] (MP) +=
  (s8)u[0x2d] @0x55024-2a; clamp a u[0x28] @0x55032-8.
- **Veneno** @0x5503a-0x55088: si tick % 5 == 0 @0x5503e y (s8)u[0x2e]
  > 0 @0x55050: u[0x1c] -= (s8)u[0x2e] @0x55056; bl setDamagePrint(u,
  (s16)u[0x92], (s16)u[0x94], 1) 0x466c0 @0x5506a; si u[0x1c] <= 0:
  u[0x1c] = 0 @0x55076; si (s8)u[0x96] != 4 → setUnitStatus(u, 4) bl
  0x58df0 @0x55088.
- **Decay de buffs** @0x5508c-0x5510e: base = *(GOT 0x797a4), slots de
  0xa bytes hasta base+0x52: por slot: t0 = (s16)[+2] >= 0, t1 =
  (u16)[+4], t2 = (s16)[+6]; condiciones @0x55098-a8; si t1 > 0 →
  t1-1 (strh) @0x550b0-b6; si quedó > 0: r = getBladeSkill(3) bl
  0x58608 @0x550c2 (x2); step = 10 - r/5 (divsi3 @0x550d2), +1 y clamp
  >= 1 @0x550de-f2; si tick % step == 0 @0x550fa-fe → [slot+4] -= 1
  @0x55102-6.
- **Timers** @0x55110-0x55138: cd = (u16)*(GOT 0x794cc): si > 0 y (s16)
  *(GOT 0x794d0) >= cd → cd-1 (strh) @0x5512a-c; bl
  getInvenCooltimeCounter 0x4f214 @0x5512e; si > 0 →
  setInvenCooltimeCounter(ret - 1) bl 0x4f204 @0x55138.
- **Switch (u8)u[0x96]** @0x55142-4c: == 5 → 0x5518e: si (s16)u[0xac]
  > 4 @0x55198: u[0xc9] = u[0xca] @0x551a4; *(u32*)(u+0xaf) = *(u32*)
  (u+0xd0) @0x551aa-ae; cae a 0x55178 → setUnitStatus(u, 0). == 0xb →
  0x5514e: v = (s8)u[0x98]; si v > 0x3e → 0x55178 (setUnitStatus(u,
  0)); sino idx = (s16)u[0xac] + 0x23*v @0x55168; b = *(GOT 0x79bb8)
  [idx] @0x5516e; si b > 0x7f o (s16)u[0xac] > 0x21 → setUnitStatus(u,
  0) @0x5517c. Otro → 0x55180.
- **Cola (party)** @0x55180-0x551cc: r6 = *(GOT 0x798c8) + 0x140
  @0x55186-8; n = (s8)(*(GOT 0x798a4))[2] @0x551c0; loop i = 0..n-1:
  bl updateUnitActionCount(*(u32*)r6) 0x58ecc @0x551b4; r6 += 4.
  Epilogo @0x551ca.

Tiempo real: ~12 min. Cola plain "1:1": 4 -> 3.

## §70 u347 — setDropItemForEquip 0x4e284 (1128 B, 0x4e284..0x4e6ec): re-trazado insn a insn

(Cuerpo trazado 0x4e284..0x4e6c4 = 1088 B; dynsym da 1128 B: los 40 B
extra son el literal pool 0x4e6c4..0x4e6ec — GOT ptrs + padding, verif.
BRAVO u-BV2.)

Sin cambios de codigo: el port la tiene como hook inyectable
(drop_hook_set_for_equip, drop.h); esta traza cierra el "pendiente" del
hook con el contrato real del binario. 8 argumentos (r0..r3 + 4 en
stack, verificado contra la llamada de setDropItem 0x4e71e..36):
r0 = owner/map, r1 = id, r2 = count, r3 = -1; stack A@+0x40 = -1,
B@+0x44 = px, C@+0x48 = py, D@+0x4c = 1. GOT base r4 = 0x79eb4 (lit
0x4e580). Nota: A/B/C/D se leen como (s16) (ldrsh) en 0x4e292-0x4e2b2.

- **Camino A (id >= 0, 0x4e2bc..0x4e34e)** — relleno directo del record
  (espejo del cuerpo de setDropItem 0x4e6ec): rand r7 = 0x6baf4(0x65)
  @0x4e2b6 (se llama siempre, se usa solo en camino B); dropArray =
  *(GOT 0x79ab4), 15 slots stride 0x54, terminador (s16)rec[0] == -1
  @0x4e2c8-ce; sin slot libre → 0x4e6c2 (return). Fill en orden
  exacto @0x4e2d0-0x4e33e: rec[0] = (u16)id (strh 0x4e2dc); rec+4 =
  cOtP(cPtO(B)) (bl 0x60d10 + bl 0x60d04 @0x4e2de-e2); rec+8 =
  cOtP(cPtO(C)) @0x4e2f0-f8; rec+0xc = D @0x4e2fe; rec+0x18 = 0xf0
  @0x4e300-02; rec+0x14 = 0x19 @0x4e304-06; rec+0x10 (byte) =
  ITEM_DATA[id*9+1] (GOT 0xfffff42c → 0x792e0, index r6*9 via lsls 3
  +add @0x4e30c-12); rec+0x20 (u16) = ITEM_OPTION_DATA[id*0x1a+6]
  (GOT 0xfffff73c → 0x795f0, ldrh +6 @0x4e316-22); memcpy(rec+0x22,
  ITEM_NAME + id*0x2d (GOT 0xfffff448 → 0x792fc), 0x32) via blx
  0x1acbc @0x4e326-36; rec+0x53 = 0 @0x4e33a-e. Salta al tail comun
  0x4e6a6 con (owner, slot).
- **Camino B (id < 0, 0x4e350..0x4e42e)** — drop aleatorio ponderado:
  loop k = 0..4 (r5) @0x4e35c-a6 sobre 5 tablas de pesos s16 via GOTs
  0xfffffc08/0c/10/14/18 → 0x79abc/c0/c4/c8/acc; si count (r2 arg)
  <= 5: bl 0x6e990(count) → r5 = ret.lo << 0xc, r3 = ret.hi >> 0x18
  @0x4e364-6c; acumulador r3 += (s16)tabla[k][id] con gates sobre el
  stack arg A (cmp A,0 @0x4e374). Al terminar: si r7 (rand) <= r3 →
  item = (u8)*(GOT 0xfffffc1c → 0x79ad0)[k] @0x4e392-96, guardado en
  [sp+0x10]; si item & 0x80 → return sin drop @0x4e39a-e; si r7 > r3 →
  siguiente k; 5 k's agotados → return @0x4e3a8.
  - Caso count == 5 @0x4e3aa-c0: flag = *(GOT 0xfffffc20 → 0x79ad4);
    si *flag == 0: *flag = 1 y item = 3 ([sp+0x10] = 3) — drop
    especial de primera vez.
  - Lookup @0x4e3c2-0x4e42c: idx = (s16)*(GOT 0xfffff470 → 0x79a44);
    entry = *(GOT 0xfffff654 → 0x79860) + idx*0x24; w = (s16)entry[0xc]
    @0x4e3d8-de. w < 0 → bl 0x64a34(A, (s8)item) @0x4e41e-22. w >= 0:
    si *(GOT 0xfffff608 → 0x798ac) (byte) != 0 y (u16)(w-1) <= 0x11 →
    w = 0x12 @0x4e3e2-f6; si (s8)item > 4 → return @0x4e3f8-fc; bl
    0x6e990((s8)item) @0x4e404; r7 = ret; mini-seleccion r0 ∈ {0,3,4}
    @0x4e40e-16 (selector de 2 saltos; condiciones exactas PENDIENTE de
    fijar insn a insn); bl 0x64cec(r0, w) @0x4e418. r6 = (s16)ret →
    [sp+8] = item id final; si < 0 → return @0x4e42a-e.
- **Fill comun camino B (0x4e430..0x4e480)**: primer slot libre del
  dropArray (mismo bucle que camino A, r6 = k*0x54); rec[0] = (u16)id
  final (strh @0x4e44a); rec+4 = cOtP(cPtO(B)); rec+8 = cOtP(cPtO(C));
  rec+0xc = D; rec+0x10 = (u8)[sp+0x10] (item byte del camino B,
  ldrb [sp+0x10] @0x4e472); rec+0x18 = 0xf0; rec+0x14 = 0x19; rec+0x20
  = (u16)ITEM_OPTION_DATA[item*0x1a+6] @0x4e47e-88.
- **Ajuste de precio (quirk) 0x4e48a-0x4e4c4**: A = stack arg A; w =
  (s16)rec+0x20. Ajusta (rec+0x20 = w + 0x64) si (A > 0x63 && w > 0x63)
  o (0x54 < A <= 0x63 && w <= 0x1d); tras ajustar, si A <= 0x81 y
  w > 0x32 revierte (rec+0x20 = w) @0x4e4b8-c4. Si no aplica, deja w.
- **Nombre 0x4e4c6-0x4e680**: si (s16)rec+0x20 > 0x63 (item caro) →
  nombre compuesto: switch (s8)item: == 3 → getString("KEY_STR_120")
  (lit 0x4e5b8 → 0x77157) + sprintf("%s %s", buf, nombre) @0x4e4de-502;
  == 4 → "KEY_STR_121" (0x77163) @0x4e508-52a; item ∈ {0,1,2} → si
  count <= 5 @0x4e53e-46: bl 0x6e990(count), tabla de sufijos
  *(GOT 0xfffffc24 → 0x79ad8)[item*0x10] (lsls 4) + getString
  @0x4e546-5a, luego sprintf "%s %s" @0x4e55e-57a. El sprintf escribe
  en el buffer *(GOT 0xfffff378 → 0x79b3c) via blx 0x1ad34 (sprintf
  PLT) y cae a 0x4e626/0x4e66c. Si rec+0x20 <= 0x63 → 0x4e682: memcpy
  directo de ITEM_NAME[item*0x2d]. En ambos: memcpy(rec+0x22, fuente,
  0x32) @0x4e676/0x4e696; rec+0x53 = 0 @0x4e67e.
- **Tail comun (0x4e6a2-0x4e6c4)**: bl dropValidCheck(owner, slot)
  0x4e0f4 @0x4e6a6; drop_flag_any = 1 (byte, *(GOT 0xfffffc04 →
  0x79ab8) → 0x10fedf) @0x4e6aa-b0; epilogo 0x4e6c2. Return implicito
  r0 = retorno de dropValidCheck.

PENDIENTE (no inventado): (1) condiciones exactas del mini-selector
r0 ∈ {0,3,4} en 0x4e40e-16; (2) semantica fina de la suma ponderada de
las 5 tablas 0x4e36c-0x4e38c (gates sobre stack arg A por tabla y
particion del u64 de 0x6e990). Ambos no afectan al port (hook).

Tiempo real: ~14 min. Cola plain "1:1": 3 -> 2.

## §71 u348 — drawInGameMenuCharInfo 0x2fc08 (2818 B, 0x2fc08..0x30708): re-trazado por bloques

Sin cambios de codigo (pintor de la pestana personaje del menu in-game;
el port cubre los handlers inGameMenuCharInfoKey @0x30738 / Touch
@0x30918 en ingamemenu.c y referencia esta firma desde levelup.h).
GOT base r0 = 0x79eb4 (lit 0x2ff4c). Registros base: r6 = *(GOT
0xfffff464 → 0x79318) (holder del lider, mismo global que updateOurLeader
§69); r5 = *(holder) = unidad lider; [sp+0x24] = *(GOT 0xfffff420 →
0x792d4) (tabla de imgs UI); [sp+0x3c] = *(GOT 0xfffff35c → 0x79b58);
[sp+0x28] = GOT base para loads tardios.

- **Imagen del personaje 0x2fc26-0x2fd2e**: bl 0x61670(0, 0,
  **(GOT 0xfffff34c → 0x79200), **(GOT 0xfffff35c? no: 0xfffff344 →
  0x791f8), [sp]=0, [sp+4]=2) @0x2fc30 + bl 0x6c0b0 @0x2fc34 → r0.
  Si r0 == 0 (sin sprite): 0x6964a con img = [tabla0x792d4+0xfc+0x1c]
  @0x2fc4c-5c y [..+0x28] @0x2fc60-6e (r2 = sprite ret, 0x1f).
  Si r0 != 0: bl 0x6c090 (orientacion) → [sp+0x1c]; si != 0 → 0x2fc82:
  dibuja [img+0x1c] escalada a rect (0x10, 0x29) con 0x6cc9a/0x6cc9e
  (w/h) y 0x69618 @0x2fc82-a6; luego [img+0x28] en x = *(0x79b58)+0xa
  @0x2fcaa-d6. Si == 0 → 0x2fcd8: mismas imgs con 0x69618(6, 0x1f,
  w-1, h-1) tamano natural @0x2fcd8-d2a.
- **Panel + titulo 0x2fd2e-0x2fd58**: bl 0x61964(4, 4, 0x72, 0,
  [sp]=0x11) @0x2fd3a (caja); setColor 0x69228(0x94a6c4) @0x2fd40;
  0x6c278(2) @0x2fd46 (tamano texto); getString("KEY_STR_7" @0x75eb2)
  via 0x61e82(x=0x3d, y=0xe, modo 4) @0x2fd4a-54.
- **Cabecera 0x2fd58-0x2fdaa**: 0x6c278(1); base = bl 0x6c090: si 0 →
  r4 = 0x37, ybase = 0xe ([sp+0x20]); si != 0 → r4 = 0x41, ybase =
  0x18 @0x2fd5e-72. strcpy(buf, *(GOT 0xfffff8f0 → 0x795c4) +
  0x10*(s8)*(GOT 0xfffff5f0 → 0x798c4)) via blx 0x1ad28 @0x2fd74-90
  (nombre de clase); setColor 0xf1cf0c @0x2fdac; draw 0x6c414(buf,
  ybase+0xa1, r4+0xa, 4) @0x2fd9a-a6.
- **Nombre + nivel 0x2fdb0-0x2fde2**: sprintf(buf, lit 0x45072 (format
  no anotado por el tool), (s16)lider[0x90]) @0x2fdb0-be; draw(buf,
  ybase+0x28, r4+0x38, 3) @0x2fdc2-ce; bl 0x5c83c(lider, ybase+0x23,
  r4+0x28, 0) @0x2fdd2-de (sub-draw del lider).
- **Barras HP/MP/EXP 0x2fde2-0x2feb4**: setColor 0x233145 @0x2fde4;
  marco 0x69370(buf2 = ybase+0x74, r4+0x1d, 0x5a, 4, [sp]=0, [sp+4]=1)
  @0x2fde8-fe; marco 2 @0x2fe02-12; marco 3 @0x2fe16-26. setColor
  0xf75a00 @0x2fe2c: barra HP = 0x69370(ybase+0x75, r4+0x1e, len =
  lider[0x1c]*0x58/lider[0x20] (divsi3), 2) @0x2fe30-56. "String"
  0xa5dd @0x2fe5a: barra MP = lider[0x24]*0x58/lider[0x28] @0x2fe64-7e.
  setColor 0xffc000 @0x2fe82: barra EXP = (s32)(lider[0x88])*0x58/
  lider[0x8c] @0x2fe86-b2 (campos +0x88/+0x8c leidos como u32).
- **HP/MP numericos 0x2feb4-0x2ff2a**: setColor 0x94a4cb @0x2feb6;
  0x6c278(r7=0); sprintf(buf, "%d%s%d" (lit 0x45ff2 → 0x73256425),
  lider[0x1c], "/", lider[0x20]) @0x2fec0-d8; draw(buf, ybase+0xcd,
  r4+0x11, 2) @0x2fedc-ea; sprintf(buf2, lider[0x24], "/", lider[0x28])
  @0x2feee-fa; draw(buf2, ybase+0xe4? no: r1=[sp+0x20] reutilizado,
  r4+0x23, 2) @0x2fefe-2a.
- **Sellos de estado + mail 0x2ff2e-0x3000e**: *(GOT 0xfffff874 →
  0x79640) = 0 (byte) @0x2ff2e-34; bl 0x6c090: si 0 → r4 = 0xa5, w =
  4 ([sp+0x1c]); si != 0 → 0x2ffa4: r4 = 0xaf, w = 0xe. 0x6c278(1);
  0x6c278(0); setColor 0xf1cf0c; sprintf(buf, *(lider+0xc0) (nombre,
  via [r6] → lider+0xc0)) @0x2ffbc-c8; draw(buf, w+0xa0, r4+0x7d, 4)
  @0x2ffcc-d8. Blink mail: si *(lider+0xc0) > 0 @0x2ffdc-e4 y tick
  *(GOT 0xfffff39c → 0x79250 = 0x1ea100) % 6 > 2 (idivmod) @0x2ffe6-f6:
  bl 0x6964a(img = *(GOT 0x792d4+0x88 → [sp+0x24]+0x88), x = w+0x19,
  y = r4+0x76, 0) @0x2fff8-0a.
- **Stats base 0x3000e-0x30166**: patrón repetido x5: color = 0xffffff;
  v = (s16)*(GOT 0xfffff8f4 → 0x797a8) (y luego 0xfffff8f8 → 0x797ac,
  0xfffff8fc → 0x79fb0, 0xfffff900 → 0x79fb4, 0xfffff904 → 0x79fb8,
  0xfffff908 → 0x79fbc, 0xfffff90c → 0x79fc0, 0xfffff910 → 0x79fc4):
  v > 0 → setColor 0xd5d73d (amarillo); v == 0 → 0x2c99bd (gris);
  v < 0 → queda 0xffffff. sprintf "%d" (lit 0x44df2/0x44dac/0x44d68/
  0x44ce0 → 0x74e30) con (s16)*(GOT 0xfffff740/44/48/4c → 0x79774/78/
  7c/80) @0x30032-42 etc.; draw(buf, ybase+0x68/0x68/0x68... r4+0x18/
  0x30/0x48/0x60, 2) @0x30046-62.
- **Rango de ataque "%d-%d" (bloque 1) 0x30172-0x30234**: base1 =
  0x58018(lider, 0x2f) @0x30172-7a; val1 = lider[0x34]*base1/0x64
  @0x3017c-86; val2 = lider[0x38]*base1/0x64 @0x30188-92; base2 =
  0x58018(lider, 0x31) → sumas a val1/val2 @0x30196-b8; base3 =
  0x58018(lider, 0x35) → sumas @0x301c0-e8; 0x58018(lider, 0x51) →
  final: min = val1 + lider[0x34]*s51/0x64 + lider[0x3c]*s31... (patron
  identico al bloque 2, ver abajo) → sprintf "%d-%d" (lit 0x45c9d →
  0x75ec5) @0x30224-30; draw(buf, ybase+0xe4, r4+0x18, 2) @0x30234-42.
- **Rango de ataque "%d-%d" (bloque 2) 0x30246-0x30318**: mismo patron
  exacto con stats 0x2f/0x31/0x35/0x51 (0x30246-0x3030c) y draw en
  (ybase+0xe4, r4+0x48? no: [sp+0x40] = r4+0x30) @0x30310-18. Los dos
  bloques calculan min y max: cada stat s aporta lider[0x34]*s/0x64 al
  minimo y lider[0x38]*s/0x64 (y pares 0x3c/0x40) al maximo; el 0x51
  final cierra ambos con el mismo par de multiplicadores.
- **Critico +精湛 0x3031c-0x3037c**: crit = 0x58018(lider, 0x2c)
  @0x3031c-24; bonus = 0x58608(0) (getBladeSkill(0)) si > 0 @0x30326-30;
  v = (s16)lider[0x7c] + crit (+bonus), clamp <= 0x5f @0x30332-44;
  sprintf "%d" @0x3033a-48; draw(buf, ybase+0xab, r4+0x2c, 2)
  @0x3034c-58; sprintf "%d%s" (lit 0x45b5d → "%d%s", sufijo lit 0x45b60
  → 0x454b0025 = "%") con (s16)lider[0x7e] @0x3035c-6e; draw(buf,
  ybase+0xe7, r4+0x2c, 2) @0x30372-7c.
- **Velocidad 0x30380-0x303e6**: spd = 0x58018(lider, 0x32);
  val = (s16)lider[0x70]*0x64/0x64... (tres pasadas idem patron min/max:
  lider[0x70] con 0x64/0x30/0x52 como divisores percent — sprintf suma
  las 3) @0x30380-d6; draw(buf, ybase+0xdb, r4+0x30, 2) @0x303de-e6.
- **Bloque atributos 2 0x303ea-0x305c2**: si *(lider+0xc0) > 0 @0x30406-0e:
  bl 0x617a4(0x10/6, 0xc0/0xb6, 0x78, 0xc, [sp]/[sp+4] segun
  0x6c090) @0x30410-32 (caja 2). *(GOT 0x79640) = 1 @0x30436-3a; r4 =
  *(GOT 0xfffff8f4?? no: [sp+0x3c] → *(0x79b58)) + 4 (o +0xe si
  0x6c090 != 0) @0x3043c-7e; [sp+0x1c] = 0x28 o 0x32. setColor
  0xffffff/0x2c99bd @0x30480-9a; sprintf "%d" con *(GOT 0xfffff904 →
  0x79fb8) @0x3049e-b0; draw(buf, r4+0x77, 0x28+0x13, 2) @0x304b4-c4;
  sprintf (s8)lider[0x2c] @0x304c8-d0; draw @0x304d4-e2; sprintf
  *(GOT 0xfffff908 → 0x79fbc) @0x304e6-f4; draw @0x304f8-504; sprintf
  0x58018(lider, 0x53)... no: 0x58018(lider, 0x53) @0x30508-0c con
  (s16)*(GOT 0xfffff90c → 0x79fc0)*0x64/0x64 → suma @0x30510-28; draw
  @0x3052c-3a; setColor 0xffffff/0x2c99bd @0x3053e-46; sprintf
  *(GOT 0xfffff910 → 0x79fc4) @0x3054a-58; draw(buf, r4+0xdb, 0x28+0x2b,
  2) @0x3055c-68; sprintf (s8)lider[0x2d] @0x3056c-74; draw @0x30578-80;
  sprintf *(GOT 0xfffff914 → 0x79fc8) @0x30584-92; draw @0x30596-9e;
  sprintf (s16)lider[0x80] @0x305a2-ae; draw @0x305b2-ba; *(GOT
  0x79640) = 2 @0x305be-c2.
- **Resistencias "%d/%d" 0x305c4-0x306f0**: r4 = *(0x79b58) + 4/0xe
  (segun 0x6c090), r6 = 0xa5/0xaf @0x305c4-dc; setColor 0xffffff;
  0x6c278(1); 0x6c278(0); setColor 0x2c99bd; fmt "%d/%d" (lit 0x458ab →
  0x75ea1) @0x305de-f2. 7 pares: sprintf(lider[0x4c], "/", lider[0x5c])
  → draw(r4+0x77, r6+0x17) @0x305fa-1a; (lider[0x50], lider[0x60]) →
  (r4+0x77, r6+0x2f) @0x3061e-36; (lider[0x48], lider[0x58]) → (r4+0x77,
  r6+0x47) @0x3063a-54; (lider[0x44], lider[0x54]) → (r4+0x77, r6+0x5f)
  @0x30658-72; setColor 0x2c99bd @0x30676-8; sprintf "%d" (s16)lider[0x68]
  @0x3067c-8a; draw(r4+0xdb, r6+0x17) @0x3068e-9a; (s16)lider[0x6a] →
  (r4+0xdb, r6+0x2f) @0x3069e-b6; (s16)lider[0x66] → (r4+0xdb, r6+0x47)
  @0x306ba-c6; (s16)lider[0x64] → (r4+0xdb, r6+0x5f) @0x306ca-ea.
- **Cierre 0x306f0-0x30708**: 0x6c278(2); si *(GOT 0xfffff720 →
  0x79794) == 0 → bl 0x60bdc @0x306f6-702 (refresco); epilogo 0x30706.

Notas: (a) los format strings que el tool no anota (0x45072, 0x44df2,
0x44dac, 0x44d68, 0x44ce0, 0x44aee, 0x44a5e) resuelven todos a la
misma pagina 0x74e30 ("...%d") — coherente con "%d" y derivados;
(b) offsets de lider: 0x1c/0x20 HP, 0x24/0x28 MP, 0x88/0x8c EXP,
0x90 id/nivel mostrado, 0x2c/0x2d bytes, 0x34/0x38/0x3c/0x40
multiplicadores % de stats, 0x44-0x60 pares resistencia, 0x64-0x70
secundarios, 0x7c/0x7e crit, 0x7c velocidad base. Nombre exacto de
cada stat (ids 0x2f/0x31/0x35/0x51/0x2c/0x32/0x53) PENDIENTE de
mapear a las etiquetas KEY_STR_* — no afecta al 1:1 estructural.

Tiempo real: ~18 min. Cola plain "1:1": 2 -> 0. COLA [C05] AGOTADA.

### Resolución PENDIENTE (1) de §70 (u349, mismo día)

Mini-selector 0x4e40e-16 verificado byte a byte (raw: 0x4e40e=2000
movs r0,#0; 0x4e410=e002 b; 0x4e412=2003 movs r0,#3; 0x4e414=e000 b;
0x4e416=2004 movs r0,#4) y barrido de TODAS las ramas de
0x4e284..0x4e6c4 con capstone: NINGUNA rama apunta a 0x4e40e/0x4e412/
0x4e416. Es código muerto del compilador (patrón de switch plegado): la
ruta viva llama siempre 0x64cec(r0=0, w, entry, (s8)item << 20) — los
dos lsls 0x4e408/0x4e40a (raw 0303/0503) dejan r3 = ret << 20 (el
primer lsls #0xc es sobrescrito por el #0x14). PENDIENTE (1) CERRADO.
PENDIENTE (2) (suma ponderada 5 tablas) sigue abierto, sin impacto en
el port (hook).

## §72 u351 — clearFieldAllUnit 0x47a55 (100 B, 0x47a54..0x47ab8: cuerpo 88 B + pool 0x47aac..0x47ab8): re-trazado insn a insn

Función sin mapear en ASM-VERIFICACION.md; dynsym 448: `00047a55 100 FUNC GLOBAL clearFieldAllUnit` (size 100). Callee interno: `returnUnitToPool` dynsym 392: 0x46d65 (92 B), llamada en bl 0x47a7a.

### Trazado

```
0x47a54  push {r0,r1,r2,r4,r5,r6,r7,lr}      ; sp[0..2] = 3 locales (r0 usado como flag en sp[0])
0x47a56  ldr r4,[pc,#0x54]  ; lit@0x47aac=0x318b6
0x47a58  subs r3,r0,#1
0x47a5a  sbcs r0,r3                          ; r0 = (arg0 != 0) ? 1 : 0  (idioma subs/sbcs; negativos también → 1)
0x47a5c  mov r2,sp
0x47a5e  add r4,pc                           ; eff=0x79318 (.got) → valor inicial 0x11181c
0x47a60  ldr r4,[r4]                         ; r4 = P_base  (array de 3 structs, stride 0xa0, cada uno empieza con array de u32 = punteros de unidad)
0x47a62  movs r6,#0                          ; i = 0
0x47a64  strb r0,[r2]                        ; sp[0] = flag
; --- cabeza de bucle externo (i = grupo 0..2) ---
0x47a66  cmp r6,#0
0x47a68  bne 0x47a82                         ; i>0: entra SIEMPRE al bloque de grupo
; --- solo iteración i==0: check del flag ---
0x47a6a  mov r2,sp
0x47a6c  ldrb r2,[r2]                        ; flag (re-leído, constante)
0x47a6e  lsls r3,r2,#24
0x47a70  lsrs r3,r3,#24                      ; uxtb
0x47a72  bne 0x47a82                         ; flag!=0 → procesar grupo 0
0x47a74  b 0x47a98                           ; flag==0 → grupo 0 SALTADO (sin returnUnitToPool, sin zero de count[0])
; --- bloque de grupo (0x47a82..0x47a96) ---
0x47a82  ldr r5,[pc,#0x2c]  ; lit@0x47ab0=0x31a3a
0x47a86  add r5,pc                           ; eff=0x794c4 (.got) → 0x111818
0x47a88  ldr r5,[r5]                         ; r5 = P_count (bytes counts[3], (s8) cada uno)
0x47a84  movs r7,#0                          ; j = 0
0x47a8a  adds r3,r6,r5                       ; r3 = P_count + i
0x47a8c  movs r2,#0
0x47a8e  ldrsb r2,[r3,r2]                    ; count_i = (s8)P_count[i]
0x47a90  cmp r7,r2
0x47a92  blt 0x47a76                         ; j < count_i
0x47a76  lsls r3,r7,#2
0x47a78  ldr r0,[r4,r3]                      ; r0 = P_base_grp[j]  (u32 ptr de unidad)
0x47a7a  bl 0x46d64                          ; returnUnitToPool(ptr)
0x47a7e  adds r7,#1
0x47a80  b 0x47a8a
0x47a94  movs r2,#0
0x47a96  strb r2,[r3]                        ; P_count[i] = 0
; --- incremento externo ---
0x47a98  adds r6,#1
0x47a9a  adds r4,#0xa0                       ; grupo siguiente: +0xa0 bytes
0x47a9c  cmp r6,#3
0x47a9e  bne 0x47a66
; --- cierre ---
0x47aa0  ldr r3,[pc,#0x10]  ; lit@0x47ab4=0x31edc
0x47aa4  add r3,pc                           ; eff=0x79984 (.got) → 0x110020
0x47aa6  ldr r3,[r3]
0x47aa8  str r2,[r3]                         ; *(u32*)(*(0x79984)) = 0
0x47aaa  pop {r0,r1,r2,r4,r5,r6,r7,pc}
; pool 0x47aac..0x47ab8: 0x318b6, 0x31a3a, 0x31edc (offsets ADR)
```

### Semántica y QUERK (byte-level, verificado)

- Firma: `void clearFieldAllUnit(int arg0)`; flag = (arg0 != 0) vía subs/sbcs.
- Registro de campo: `.got 0x794c4 → 0x111818` = counts[3] (bytes con signo), `.got 0x79318 → 0x11181c` = base de arrays de punteros (3 structs de stride 0xa0; grupo i usa punteros en base + 0xa0*i, count en 0x111818+i). Layout contiguo: 0x111818..0x11181a = counts, 0x11181c = base punteros (los 3 slots .got iniciales verificados en .data: 0x78318=1c181100, 0x784c4=18181100, 0x78984=20001100).
- **QUERK**: el flag solo se comprueba en la iteración i==0 (bne 0x47a68 salta el check para i=1,2). Con arg0==0 (caller updateGamePlaying @0x55798): grupo 0 NO se limpia (ni returnUnitToPool ni count[0]=0), grupos 1 y 2 sí. Con arg0!=0: los 3 grupos se limpian.
- Cierre incondicional: u32 en *(0x79984→0x110020) = 0 (todas las ramas lo alcanzan).
- Callers (bl, barrido completo .text con decodificación BL J1/J2 correcta): 0x228e6 en `setLoadType` 0x22885 (r0=1: clear total), 0x22c8e en `updateLoad` 0x22b91 (r0=1), 0x55798 en `updateGamePlaying` 0x55719 (r0=0: conserva grupo 0). Coincide con A-V11 §9.8 (bl 0x47a54 en updateGamePlaying) y con la nota de §69/u345 (los no-líderes desactivados tras recarga).
- 0x111818/0x11181c/0x110020 están en .bss (0x1062d8.., NOBITS): cero bytes en fichero; los valores los instala el runtime. Escaneo de literales absolutos de estas direcciones en .text: solo falsos positivos (bytes de insn). PENDIENTE: sitios de REGISTRO (quién escribe counts[] y los punteros) no localizados por escaneo simple — acceso a los slots .got vía ADR PC-relativo (mismo patrón que en esta función); correlato del port: los grupos ya gestionados por npc_register_occ/zh_load_map (§69), estado final equivalente.

### Verificación

- Dump 0x47a54..0x47b20 (disann) + bytes crudos de TODAS las ramas verificadas: bne@0x47a68 d10b→0x47a82, b@0x47a74 e010→0x47a98, blt@0x47a92 dbf0→0x47a76, b@0x47a80 e003→0x47a8a, bne@0x47a9e d1e2→0x47a66.
- dynsym: clearFieldAllUnit (448, 0x47a55, 100), returnUnitToPool (392, 0x46d65, 92), setLoadType/updateLoad/updateGamePlaying (contenedores de los 3 bl).
- Secciones: .data vaddr 0x7a000 (delta 0x1000 uniforme), .bss 0x1062d8 NOBITS.

## §73 u352 — clearUnitPosition 0x23625 (72 B, 0x23624..0x2366c: cuerpo 0x23624..0x2365e + pool 0x23660..0x2366c) + helper sin nombre @0x2366c: re-trazado insn a insn

dynsym: `00023625 72 FUNC GLOBAL clearUnitPosition`. Helper setter @0x2366c (sin entrada dynsym propia, cola física de la misma) llamado solo desde `loadMap` 0x25b6d en bl 0x25c48.

### Trazado clearUnitPosition (r0 = base de struct de mapa/unidad)

```
0x23624  push {r4,r5,r6,r7,lr}
0x23626  ldr r3,[pc,#0x38] ; lit@0x23660=0x5155
0x23628  movs r2,#2                    ; 2 pasadas
0x2362a  ldrsb r6,[r0,r3]              ; r6 = (s8)base[0x5155]  (filas, leída UNA vez)
0x2362c  mov ip,r6
0x2362e  b 0x23658
; --- pasada ---
0x23658  adds r4,r0,#0                 ; r4 = base
0x2365a  movs r1,#0                    ; i = 0
0x23646  cmp r1,ip
0x23648  bge 0x23652                   ; i >= filas → fin pasada
0x2364a  ldr r3,[pc,#0x1c] ; lit@0x23668=0x5156
0x2364c  ldrsb r6,[r0,r3]              ; r6 = (s8)base[0x5156]  (cols, re-leída CADA i)
0x2364e  movs r3,#0                    ; j = 0
0x2363e  cmp r3,r6
0x23640  blt 0x23630
0x23642  adds r1,#1
0x23644  adds r4,#0x33                 ; fila siguiente: stride 0x33
0x23630  ldr r5,[pc,#0x30] ; lit@0x23664=0x472c
0x23632  adds r7,r4,r3
0x23634  adds r3,#1
0x23636  adds r7,r7,r5                 ; r7 = base + 0x472c + 0x33*i + j
0x23638  movs r5,#1
0x2363a  rsbs r5,r5,#0                 ; -1
0x2363c  strb r5,[r7]                  ; base[0x472c + 0x33*i + j] = -1
0x23652  subs r2,#1
0x23654  cmp r2,#0
0x23656  beq 0x2365e
0x2365e  pop {r4,r5,r6,r7,pc}
; pool 0x23660..0x2366c: 0x5155, 0x472c, 0x5156
```

Semántica: `for pass in 0..1: for i < (s8)base[0x5155]: for j < (s8)base[0x5156]: base[0x472c + 0x33*i + j] = 0xff`. Grid con filas de stride 0x33 (51), se limpian `cols` bytes por fila. **Nota byte-level**: la doble pasada es REAL (r2=2, cuerpo idéntico en ambas — idempotente); el bound de filas (0x5155) se lee una sola vez al entrar (ip), el de cols (0x5156) se re-leé en cada i.

### Helper setter @0x2366c (sin dynsym; r0=base, r1=rows, r2=cols)

```
0x2366c  push {r4,lr}
0x2366e  ldr r3,[pc,#0x1c] ; lit@0x2368c=0x5155
0x23670  ldr r4,[pc,#0x1c] ; lit@0x23690=0x5158
0x23672  strb r1,[r0,r3]               ; base[0x5155] = rows
0x23674  ldr r3,[pc,#0x1c] ; lit@0x23694=0x5156
0x23676  strb r2,[r0,r3]               ; base[0x5156] = cols
0x23678  movs r3,#0x12
0x2367a  muls r1,r3,r1                 ; rows*18
0x2367c  muls r2,r3,r2                 ; cols*18
0x2367e  strh r1,[r0,r4]               ; *(u16*)(base+0x5158) = rows*18
0x23680  ldr r1,[pc,#0x14] ; lit@0x23698=0x515a
0x23682  strh r2,[r0,r1]               ; *(u16*)(base+0x515a) = cols*18
0x23684  bl 0x23624                    ; clearUnitPosition(r0)
0x23688  pop {r4,pc}
```

### Callers / contexto

- bl→0x23624: solo 0x23684 (el setter). bl→0x2366c: solo 0x25c48 en `loadMap` 0x25b6d — ahí r4 = struct de mapa, rows/cols leídas del fichero de mapa vía lecturas sucesivas (bl 0x49a2c) y almacenadas en [r4+0x5155]/[r4+0x5156] justo antes (0x25c38/0x25c42), luego setter(r4, (s8)rows, cols). Los u16*18 en +0x5158/+0x515a son las dimensiones en píxeles de la rejilla (celda 18 px) — coherentes con el stride de render; el stride del clear es 0x33=51 (fila completa de datos).
- Contraste con u351: clearFieldAllUnit limpia el REGISTRO global de campo (punteros + counts en .bss vía .got); clearUnitPosition limpia la REJILLA embebida en el struct del mapa (offsets absolutos 0x472c/0x5155/0x5156). Funciones distintas y complementarias.

### Verificación

- Dump 0x23624..0x236c0 (disann) + literales crudos: 0x23660=0x00005155, 0x23664=0x0000472c, 0x23668=0x00005156.
- Ramas: b@0x2362e→0x23658, bge@0x23648→0x23652, blt@0x23640→0x23630, b@0x23650→0x2363e, beq@0x23656→0x2365e (leídas del dump).
- dynsym: clearUnitPosition (0x23625, 72); contenedor del bl 0x25c48 = loadMap (0x25b6d, 1596).

## §74 u353 — newGameMap 0x23511 (136 B, 0x23510..0x23598: cuerpo 0x23510..0x2355c + pool 0x2355c..0x23598) y newGameMapTile 0x232f5 (10 B): re-trazado insn a insn

dynsym: `00023511 136 FUNC GLOBAL newGameMap` (491), `000232f5 10 FUNC GLOBAL newGameMapTile` (574), `00023599 56 FUNC GLOBAL removeUnitPosition` (583, helper contiguo — ver abajo).

### Trazado newGameMap (r0 = base de struct de mapa)

```
0x23510  push {r3,lr}
0x23512  ldr r2,[pc,#0x48] ; lit@0x2355c=0x5192
0x23514  adds r1,r0,#0                 ; r1 = base
0x23516  movs r3,#0
0x23518  strh r3,[r1,r2]               ; *(u16*)(base+0x5192) = 0
0x2351a  ldr r2,... =0x5196 ; 0x2351c adds r0,r1,#0   ; r0 = base
0x2351e..0x23552 (secuencia idéntica strh r3 / str r3):
  u16 = 0 @ 0x5196, 0x519a, 0x519e, 0x51a2   (lit 0x23560/64/68/6c)
  u16 = 0 @ 0x5194, 0x5198, 0x519c, 0x51a0   (lit 0x23570/74/78/7c)
  u16 = 0 @ 0x51a4                            (lit 0x23580)
  u8  = 0 @ 0x51a6                            (lit 0x23584, strb)
  u32 = 0 @ 0x5368, 0x536c, 0x5370, 0x5374    (lit 0x23588/8c/90/94, str)
0x23554  bl 0x232f4                    ; newGameMapTile(base, base)
0x23558  pop {r3,pc}
; pool 0x2355c..0x23598: 0x5192, 0x5196, 0x519a, 0x519e, 0x51a2,
;   0x5194, 0x5198, 0x519c, 0x51a0, 0x51a4, 0x51a6, 0x5368, 0x536c, 0x5370, 0x5374
```

Semántica: cero-init de 5 pares de u16 contiguos en 0x5192..0x51a5 (contadores de eventos de mapa, orden de escritura: 0x5192, 0x5196, 0x519a, 0x519e, 0x51a2, luego 0x5194, 0x5198, 0x519c, 0x51a0, 0x51a4), u8 @0x51a6, y 4 u32 @0x5368/0x536c/0x5370/0x5374. Al final (r0=r1=base, sin modificar desde 0x2351c/0x23514) tail bl:

```
0x232f4 (newGameMapTile, 10 B): movs r3,#0 ; str r1,[r0] ; str r3,[r0,#4] ; str r3,[r0,#8] ; bx lr
```

→ header del struct de mapa: *(u32*)base = base (auto-puntero), *(u32*)(base+4) = 0, *(u32*)(base+8) = 0.

### Caller

- bl→0x23510: único, 0x22bd4 en `updateLoad` 0x22b91 (380 B) — newGameMap se invoca durante la carga, antes de loadMap 0x25b6d (que llena filas/cols y llama al setter de u352).

### Cross-referencia con u352 (rejilla del struct de mapa)

- El helper contiguo `removeUnitPosition` 0x23599 (56 B, dynsym 583) opera sobre la MISMA rejilla: comprueba r1 < (s8)base[0x5155] y r2 < (s8)base[0x5156], calcula base + 0x33*r1 + **0x4728** + r2 y lee (s8)[+4] — es decir, celda[+4] = base[0x472c + 0x33*i + j], la MISMA dirección que clearUnitPosition pone a -1 (u352). Refinamiento: la rejilla tiene base 0x4728 con celdas de stride 0x33 y el byte de estado en celda+4; clearUnitPosition limpia exactamente ese byte; removeUnitPosition lo compara con r3 y (rama 0x235be) escribe 0xff.
- Mapa de offsets del struct (u351-u353): header {+0 self_ptr, +4, +8}, dims {(s8)+0x5155 rows, (s8)+0x5156 cols, u16 +0x5158 rows*18, u16 +0x515a cols*18}, contadores 0x5192..0x51a6, u32 ×4 @0x5368..0x5377, rejilla stride 0x33 base 0x4728.

### Verificación

- Dump 0x23510..0x235c0 (disann); literales leídos del dump (15 palabras del pool); ramas: b@0x2362e n/a aquí, cmp/bge/bne del helper según dump.
- dynsym: newGameMap (491, 0x23511, 136), newGameMapTile (574, 0x232f5, 10), removeUnitPosition (583, 0x23599, 56); contenedor del bl 0x22bd4 = updateLoad (0x22b91, 380).

## §75 u354 — pressGameTouchEvent 0x22d75 (68 B, 0x22d74..0x22db8) + getViewType 0x691d9 (16 B): re-trazado insn a insn

dynsym: `00022d75 68 FUNC GLOBAL pressGameTouchEvent` (516), `000691d9 16 FUNC GLOBAL getViewType` (517).

### Trazado pressGameTouchEvent (r0 = arg0, r1 = arg1)

```
0x22d74  push {r3,r4,r5,lr}
0x22d76  adds r4,r1,#0                 ; r4 = arg1
0x22d78  adds r5,r0,#0                 ; r5 = arg0
0x22d7a  bl 0x691d8                    ; getViewType()
0x22d7e  ldr r3,[pc,#0x30] ; lit@0x22db0=0x565a4
0x22d84  add r3,pc                     ; eff=0x7932c (.got) → 0x1066d0
0x22d86  ldr r3,[r3]                   ; S = *(0x7932c)  (estado de vista, .data init: +0=0x91, +4=7)
0x22d80  movs r2,#0
0x22d88  strb r2,[r3,#0x10]            ; S[0x10] (u8) = 0
0x22d8a  cmp r0,#2
0x22d8c  bne 0x22d90
0x22d8e  adds r1,r5,#0                 ; tipo==2: r1 = arg0
0x22d90  str r1,[r3]                   ; S[0x00] = r1
0x22d92  cmp r0,#2
0x22d94  beq 0x22da0
0x22d96  ldr r2,[pc,#0x1c] ; lit@0x22db4=0x56464
0x22d98  add r2,pc                     ; eff=0x79200 (.got) → 0x1ec18c (.bss)
0x22d9a  ldr r2,[r2]
0x22d9c  ldr r4,[r2]                   ; r4 = *T
0x22d9e  subs r4,r4,r5                 ; r4 = *T - arg0
0x22da0  movs r2,#1
0x22da2  strb r2,[r3,#0x11]            ; S[0x11] (u8) = 1
0x22da4  movs r2,#0
0x22da6  str r4,[r3,#4]                ; S[0x04] = r4
0x22da8  str r1,[r3,#8]                ; S[0x08] = r1
0x22daa  str r4,[r3,#0xc]              ; S[0x0c] = r4
0x22dac  str r2,[r3,#0x14]             ; S[0x14] = 0
0x22dae  pop {r3,r4,r5,pc}
; pool 0x22db0..0x22db8: 0x565a4, 0x56464 (offsets ADR)
```

### getViewType 0x691d9 (16 B)

```
0x691d8  ldr r3,[pc,#8] ; lit@0x691e4=0x10bfe
0x691da  add r3,pc                     ; eff=0x79ddc (.got) → 0x1d6430 (.bss)
0x691dc  ldr r3,[r3]
0x691de  ldr r0,[r3]                   ; return *(u32*)(*(0x79ddc))
0x691e0  bx lr
```

### Semántica (byte-level)

- Estado global S = *(0x7932c→0x1066d0). La función registra un evento de pulsación de juego: S[0x10]=0 (flag previo limpio), S[0x11]=1 (activo), S[0x14]=0.
- Valor registrado: si el tipo de vista (getViewType, valor runtime en *(0x79ddc→0x1d6430)) == 2, se usa arg0 tal cual (r1=arg0; r4 queda = arg1 del caller); si != 2, r4 = *(0x79200→0x1ec18c, .bss runtime) - arg0 y r1 queda = arg1. Luego S[0x00]=r1, S[0x04]=r4, S[0x08]=r1, S[0x0c]=r4 (pares duplicados x/y según tipo de vista).
- Callers: bl→0x22d74 único en 0x23154, dentro de `pressTouchEvent` 0x23105 (136 B): tras bl 0x22d60 (check, r0!=0) y cálculo con __divsi3 0x6e9b8 (r6), llama pressGameTouchEvent(r5, r6) y continúa con bl 0x6c090 y bl 0x5092c condicionales.
- PENDIENTE: significado exacto de tipo==2 (valor runtime de getViewType; el struct apuntado por 0x1d6430 se rellena en runtime).

### Verificación

- Dump 0x22d74..0x22dc0 + 0x691d8..0x691e8 + 0x23140..0x23170 (disann).
- .data init de S: file 0x1056d0 = 91000000 07000000 (S[0]=0x91, S[4]=7 en carga; valores runtime posteriores).
- dynsym: pressGameTouchEvent (516), getViewType (517); contenedor del bl 0x23154 = pressTouchEvent (0x23105, 136).

## §76 u355 — releaseTouchEvent 0x2318d (120 B, 0x2318c..0x23204) + releaseGameTouchEvent 0x22ded (56 B): re-trazado insn a insn

dynsym: `0002318d 120 FUNC GLOBAL releaseTouchEvent` (38), `00022ded 56 FUNC GLOBAL releaseGameTouchEvent` (519), `0006c091 16 FUNC GLOBAL isPad` (568), `00050c85 228 FUNC GLOBAL gamePlayingReleaseTouch4iPad` (571), `00050855 216 FUNC GLOBAL gamePlayingReleaseTouch` (572), `00022d61 20 FUNC GLOBAL readyTouchPress` (191).

### Trazado releaseTouchEvent (r0 = arg0, r1 = arg1; base .got r4 = 0x79eb4)

```
0x2318c  push {r4,r5,r6,lr}
0x2318e  ldr r4,[pc,#0x5c] ; lit@0x231ec=0x56d1c
0x23194  add r4,pc                     ; r4 = 0x79eb4 (base .got)
0x23190  ldr r3,[pc,#0x5c] ; lit@0x231f0=0xfffff358
0x23192  adds r5,r0,#0                 ; r5 = arg0
0x23196  ldr r3,[r4,r3]                ; slot 0x7920c → 0x1ec180
0x23198  adds r6,r1,#0                 ; r6 = arg1
0x2319a  ldrb r3,[r3]                  ; flag = *(u8*)(*(0x7920c))
0x2319c  cmp r3,#0
0x2319e  beq 0x231c8                   ; flag==0: sin conversión
0x231a0  ldr r3,[pc,#0x50] ; =0xfffff350 → slot 0x79204 → 0x1ec198
0x231a4  ldr r0,[r3]                   ; mx = *(int*)(*(0x79204))
0x231a8  muls r0,r5,r0                 ; arg0 * mx
0x231a6/aa  ldr r3,[pc,#0x50] ; =0xfffff340 → slot 0x791f4 → 0x1ec1a0
0x231ac  ldr r1,[r3]                   ; dx = *(int*)(*(0x791f4))
0x231ae  blx 0x6e9b8                   ; __divsi3 (sdiv, trunca hacia 0)
0x231b4  adds r5,r0,#0                 ; r5 = arg0*mx/dx
0x231b6..0x231c2 (idéntico en y):
  slot 0x79208 → 0x1ec194 (my), slot 0x791fc → 0x1ec19c (dy)
  r6 = arg1*my/dy
0x231c8  adds r0,r5,#0
0x231ca  adds r1,r6,#0
0x231cc  bl 0x22dec                    ; releaseGameTouchEvent(r5, r6)
0x231d0  bl 0x6c090                    ; isPad()
0x231d4  cmp r0,#0
0x231d6  beq 0x231e2
0x231d8  bl 0x50c84                    ; gamePlayingReleaseTouch4iPad(r5, r6)
0x231e0  b 0x231ea
0x231e2  bl 0x50854                    ; gamePlayingReleaseTouch(r5, r6)
0x231ea  pop {r4,r5,r6,pc}
; pool 0x231ec..0x23204: 0x56d1c(base), 0xfffff358, 0xfffff350, 0xfffff340, 0xfffff354, 0xfffff348
```

### releaseGameTouchEvent 0x22ded (56 B) — hermano de release de u354

```
0x22dec  push {r3,r4,r5,lr}
0x22dee  adds r4,r1,#0 ; 0x22df0 adds r5,r0,#0
0x22df2  bl 0x691d8                    ; getViewType()
0x22df6  adds r2,r4,#0                 ; r2 = arg1
0x22df8  cmp r0,#2
0x22dfa  bne 0x22dfe
0x22dfc  adds r2,r5,#0                 ; tipo==2: r2 = arg0
0x22dfe  ldr r3,[pc,#0x1c] ; lit@0x22e1c=0x56528
0x22e00  add r3,pc                     ; eff=0x7932c (.got) → 0x1066d0 (mismo S que u354)
0x22e02  ldr r3,[r3]
0x22e04  str r2,[r3]                   ; S[0x00] = (tipo==2 ? arg0 : arg1)
0x22e06  cmp r0,#2
0x22e08  beq 0x22e14
0x22e0a  lit@0x22e20=0x563f0 → eff=0x79200 → 0x1ec18c (.bss)
0x22e10  ldr r4,[r2=r4?] → r4 = *T
0x22e12  subs r4,r4,r5                 ; r4 = *T - arg0
0x22e14  movs r2,#0
0x22e16  str r4,[r3,#4]                ; S[0x04] = r4
0x22e18  strb r2,[r3,#0x11]            ; S[0x11] (u8) = 0   ← release: flag a 0
0x22e1a  pop {r3,r4,r5,pc}
```

### Semántica / contexto

- releaseTouchEvent = entry nativo del RELEASE táctil: el único caller es 0x1b3cc dentro de `ndkTouchRelease` (0x1b3c7, 12 B, JNI). Conversión de coordenadas opcional: si *(u8*)(*(0x7920c→0x1ec180)) != 0, escala x e y con multiplicador/divisor runtime (slots 0x79204/0x791f4 para x, 0x79208/0x791fc para y, todos .bss; __divsi3 trunca hacia 0). Luego releaseGameTouchEvent (marca release en el estado de vista S=0x1066d0: S[0x11]=0, simétrico de pressGameTouchEvent u354 que pone S[0x11]=1) y dispatch a gamePlayingReleaseTouch 0x50855 o gamePlayingReleaseTouch4iPad 0x50c85 según isPad().
- Diferencia press/release en S (u354 vs u355): press escribe S[0x00], S[0x04], S[0x08], S[0x0c], S[0x10]=0, S[0x11]=1, S[0x14]=0; release escribe solo S[0x00], S[0x04] y S[0x11]=0.

### Verificación

- Dump 0x2318c..0x23210 + 0x22dec..0x22e24 (disann).
- Slots .got leídos de .data (file = vaddr-0x1000): 0x7920c→0x1ec180, 0x79204→0x1ec198, 0x791f4→0x1ec1a0, 0x79208→0x1ec194, 0x791fc→0x1ec19c (todos → .bss).
- dynsym de los 6 símbolos citados; caller único 0x1b3cc (ndkTouchRelease) por barrido BL.

## §77 u356 — dragTouchEvent 0x23205 (132 B, 0x23204..0x23288) + dragGameTouchEvent 0x22db9 (52 B): re-trazado insn a insn

dynsym: `00023205 132 FUNC GLOBAL dragTouchEvent` (40), `00022db9 52 FUNC GLOBAL dragGameTouchEvent` (518), `00060b89 84 FUNC GLOBAL checkReturnKey` (567), `0005092d 856 FUNC GLOBAL gamePlayingPressTouch4iPad` (569), `0005053d 792 FUNC GLOBAL gamePlayingPressTouch` (570).

### Trazado dragTouchEvent (r0 = arg0, r1 = arg1; base .got r4 = 0x79eb4)

```
0x23204  push {r4,r5,r6,lr}
0x23206  ldr r4,[pc,#0x68] ; lit@0x23270=0x56ca4
0x2320c  add r4,pc                     ; r4 = 0x79eb4 (base .got)
0x23208  adds r5,r0,#0 ; 0x2320a adds r6,r1,#0
0x2320e  bl 0x60b88                    ; checkReturnKey()
0x23212  cmp r0,#0
0x23214  bne 0x2326e                   ; != 0: EARLY RETURN (pop, sin procesar drag)
; --- escalado de coords, IDÉNTICO a releaseTouchEvent (u355) ---
0x23216..0x23246: flag *(u8*)(*(0x7920c→0x1ec180)); si != 0:
  r5 = arg0 * *(int*)(*(0x79204→0x1ec198)) / *(int*)(*(0x791f4→0x1ec1a0))
  r6 = arg1 * *(int*)(*(0x79208→0x1ec194)) / *(int*)(*(0x791fc→0x1ec19c))
  (ambas __divsi3 0x6e9b8, trunc hacia 0)
0x23248  adds r0,r5,#0 ; 0x2324a adds r1,r6,#0
0x2324c  bl 0x22db8                    ; dragGameTouchEvent(r5, r6)
0x23250  bl 0x6c090                    ; isPad()
0x23254  cmp r0,#0
0x23256  beq 0x23264
0x2325c  movs r2,#1
0x2325e  bl 0x5092c                    ; gamePlayingPressTouch4iPad(r5, r6, 1)
0x23262  b 0x2326e
0x23268  movs r2,#1
0x2326a  bl 0x5053c                    ; gamePlayingPressTouch(r5, r6, 1)
0x2326e  pop {r4,r5,r6,pc}
; pool 0x23270..0x23288: 0x56ca4(base), 0xfffff358, 0xfffff350, 0xfffff340, 0xfffff354, 0xfffff348
```

### dragGameTouchEvent 0x22db9 (52 B) — cierra el trío press/release/drag

```
0x22db8  push {r3,r4,r5,lr}
0x22dba  adds r4,r1,#0 ; 0x22dbc adds r5,r0,#0
0x22dbe  bl 0x691d8                    ; getViewType()
0x22dc2  adds r2,r4,#0                 ; r2 = arg1
0x22dc4  cmp r0,#2
0x22dc6  bne 0x22dca
0x22dc8  adds r2,r5,#0                 ; tipo==2: r2 = arg0
0x22dca  lit@0x22de4=0x5655c → eff=0x7932c → S = *(0x7932c) = *(0x1066d0 ptr)
0x22dd0  str r2,[r3]                   ; S[0x00] = (tipo==2 ? arg0 : arg1)
0x22dd2  cmp r0,#2
0x22dd4  beq 0x22de0
0x22dd6  lit@0x22de8=0x56424 → eff=0x79200 → 0x1ec18c (.bss)
0x22ddc  ldr r4,[r2]                   ; r4 = *T
0x22dde  subs r4,r4,r5                 ; r4 = *T - arg0
0x22de0  str r4,[r3,#4]                ; S[0x04] = (tipo==2 ? arg1 : *T-arg0)
0x22de2  pop {r3,r4,r5,pc}
```

### Semántica / contexto

- dragTouchEvent = entry nativo del DRAG (caller único 0x1b3d8 en `ndkTouchDrag` 0x1b3d3, 12 B, JNI). Guard checkReturnKey (early return). Escalado de coordenadas idéntico al de releaseTouchEvent (mismos 5 slots .got/.bss). dragGameTouchEvent actualiza solo S[0x00] y S[0x04] del estado de vista 0x1066d0 (sin tocar flags S[0x10]/S[0x11]/S[0x14] — a diferencia de press u354 y release u355). Dispatch final: gamePlayingPressTouch 0x5053d (792 B) o gamePlayingPressTouch4iPad 0x5092d (856 B), AMBOS con r2=1 — el drag reutiliza los handlers de press con flag 1.
- Trío completo en el estado S = *(0x7932c→0x1066d0): press escribe {0x00,0x04,0x08,0x0c, u8 0x10=0, u8 0x11=1, 0x14=0}; release escribe {0x00, 0x04, u8 0x11=0}; drag escribe {0x00, 0x04}.
- checkReturnKey 0x60b89 (84 B): no trazada aquí (fuera de alcance de la unidad); PENDIENTE su trazo si se necesita.

### Verificación

- Dump 0x23204..0x23290 + 0x22db8..0x22dec (disann); slots .got iguales a u355 (verificados allí en .data).
- dynsym de los 5 símbolos citados; caller único 0x1b3d8 (ndkTouchDrag) por barrido BL.

## §78 u357 — checkReturnKey 0x60b89 (84 B, 0x60b88..0x60bdc): re-trazado insn a insn

dynsym: `00060b89 84 FUNC GLOBAL checkReturnKey` (567), `000277c9 16 FUNC GLOBAL getPopupType` (775). Cierra el PENDIENTE de u356.

### Trazado

```
0x60b88  push {r3,r4,r5,lr}
0x60b8a  ldr r4,[pc,#0x44] ; lit@0x60bd0=0x1883e
0x60b8e  add r4,pc                     ; eff=0x793d0 (.got) → 0x106758 (.bss)
0x60b90  ldr r4,[r4]                   ; PT = *(0x793d0) = 0x106758
0x60b8c  movs r5,#1                    ; retorno por defecto = 1
0x60b92  ldr r3,[r4]                   ; *(u32*)0x106758
0x60b94  cmp r3,#3
0x60b96  beq 0x60bca                   ; == 3 → return 1
0x60b98  bl 0x277c8                    ; getPopupType()
0x60b9c  cmp r0,#0x14
0x60b9e  beq 0x60bca                   ; == 20 → return 1
0x60ba0  ldr r3,[r4]
0x60ba2  movs r5,#0                    ; retorno por defecto ahora 0
0x60ba4  cmp r3,#2
0x60ba6  bne 0x60bca                   ; != 2 → return 0
0x60ba8  ldr r3,[pc,#0x28] ; lit@0x60bd4=0x187c6
0x60baa  add r3,pc                     ; eff=0x79374 (.got) → 0x110f01 (.bss)
0x60bac  ldr r3,[r3]
0x60bae  ldrb r3,[r3]
0x60bb0  lsls r3,r3,#24
0x60bb2  asrs r3,r3,#24                ; (s8)
0x60bb4  cmp r3,#1
0x60bb6  bne 0x60bca                   ; != 1 → return 0
0x60bb8  ldr r3,[pc,#0x1c] ; lit@0x60bd8=0x18758
0x60bba  movs r5,#0x96
0x60bbc  add r3,pc                     ; eff=0x79318 (.got) → 0x11181c  ← MISMO slot que clearFieldAllUnit (u351)
0x60bbe  ldr r3,[r3]                   ; P_base (registro de campo)
0x60bc0  ldr r3,[r3]                   ; *P_base = primer puntero del grupo 0
0x60bc2  ldrsb r5,[r3,r5]              ; r5 = (s8)(*P_base)[0x96]
0x60bc4  subs r5,#0xb
0x60bc6  rsbs r3,r5,#0
0x60bc8  adcs r5,r3                    ; r5 = (r5 == 0) ? 1 : 0  (idioma rsbs/adcs)
0x60bca  adds r0,r5,#0
0x60bcc  pop {r3,r4,r5,pc}
```

### Semántica (byte-level)

`checkReturnKey()` devuelve 1 si: (a) *(u32*)0x106758 == 3, o (b) getPopupType() == 0x14, o (c) *(u32*)0x106758 == 2 AND (s8)*(u8*)(*(0x79374→0x110f01)) == 1 AND (s8)(*(*(0x79318→0x11181c)))[0x96] == 0xb. En cualquier otro caso 0.

- Enlace con u351: usa el slot 0x79318 → 0x11181c (P_base del registro de campo de 3 grupos stride 0xa0) y lee el byte con signo @0x96 del PRIMER puntero del grupo 0, comparándolo con 0xb (11). Es decir, el drag táctil (u356) se ignora cuando la primera unidad del grupo 0 está en estado 11 con el flag de 0x110f01 activo y popup-type 2.
- 0x106758 y 0x110f01 están en .bss (sin bytes en fichero; runtime). 0x277c9 = getPopupType (16 B).
- Consumidor: guard de dragTouchEvent (u356, early return si checkReturnKey != 0).

### Verificación

- Dump 0x60b88..0x60be0 (disann); slots .got en .data: 0x783d0=58671000 (→0x106758), 0x78374=010f1100 (→0x110f01), 0x78318=1c181100 (→0x11181c).
- Idioma rsbs/adcs verificado por tabla de flags (r5==0 → 1; r5!=0 → 0).
- dynsym: checkReturnKey (567), getPopupType (775).

## §79 u358 — familia checkAndFree* (10 × 72 B): checkAndFreeHelmet 0x43731, Head 0x43931, Body 0x43b31, Sword 0x43d4d, Shield 0x43f95, Armor 0x441ad, Righthand 0x443c9, Lefthand 0x44611, Boots 0x4482d, Etclayer 0x44a55: re-trazado insn a insn (esqueleto común + tabla)

dynsym: `00043731 72 FUNC GLOBAL checkAndFreeHelmet` (1308); las 10 comparten esqueleto byte-idéntico salvo 4-9 bytes (ver tabla). Callees: `0006cc85 22 FUNC GLOBAL GL_DestroyTexture` (575) y `0006bfc5 12 FUNC GLOBAL MC_knlFree` (311).

### Esqueleto común (r0 = arg0 índice; trazado en checkAndFreeHelmet 0x43730)

```
0x43730  push {r0,r1,r2,r4,r5,r6,r7,lr}      ; 3 locales en pila
0x43732  ldr r4,[pc,#0x40] ; lit@+0x44 = offset ADR
0x43734  lsls r6,r0,#2                       ; r6 = arg0*4
0x43736  str r0,[sp,#4]
0x43738  add r4,pc                           ; r4 = slot .got propio (ver tabla)
0x4373a  ldr r4,[r4]                         ; A = *(u32**)(slot) → array .bss de punteros
0x4373c  ldr r3,[r6,r4]                      ; r3 = A[arg0]
0x4373e  cmp r3,#0
0x43740  beq fin                             ; NULL → return sin tocar nada
0x43742  movs r5,#0                          ; j = 0
0x43744  ldr r3,[r4,r6]                      ; r3 = A[arg0] (re-leído tras cada destroy)
0x43746  lsls r7,r5,#2
0x43748  adds r3,r3,r7
0x4374a  ldr r0,[r3,#4]                      ; r0 = *(u32*)(A[arg0] + 4 + 4*j)
0x4374c  cmp r0,#0
0x4374e  beq skip
0x43750  bl 0x6cc84                          ; GL_DestroyTexture(ptr)
0x43754  ldr r3,[r4,r6]
0x43756  adds r7,r3,r7
0x43758  movs r3,#0
0x4375a  str r3,[r7,#4]                      ; A[arg0][4+4*j] = 0
0x4375c  adds r5,#1
0x4375e  cmp r5,#COUNT                       ; count propio (tabla)
0x43760  bne 0x43744
0x43762  ldr r3,[sp,#4]
0x43764  lsls r5,r3,#2
0x43766  ldr r0,[r4,r5]                      ; r0 = A[arg0]
0x43768  bl 0x6bfc4                          ; MC_knlFree(A[arg0])
0x4376c  movs r3,#0
0x4376e  str r3,[r4,r5]                      ; A[arg0] = 0
0x43770  pop {r0,r1,r2,r4,r5,r6,r7,pc}
```

Semántica: libera la capa de equipamiento `arg0`: destruye hasta COUNT texturas del holder A[arg0] (campo +4+4*j, stride 4), libera el holder con MC_knlFree y pone A[arg0]=0. Si A[arg0] ya es NULL, no-op.

### Tabla por función (slot .got → array .bss; COUNT = imm del cmp r5 en +0x2e)

| función | entrada | slot .got | array init (.bss) | COUNT |
|---|---|---|---|---|
| checkAndFreeHelmet | 0x43731 | 0x798e0 | 0x10f82c | 12 (0xc) |
| checkAndFreeHead | 0x43931 | 0x798e8 | 0x10f750 | 36 (0x24) |
| checkAndFreeBody | 0x43b31 | 0x798f0 | 0x10f4a0 | 82 (0x52) |
| checkAndFreeSword | 0x43d4d | 0x798f8 | 0x10f3ac | 72 (0x48) |
| checkAndFreeShield | 0x43f95 | 0x79900 | 0x10f2f0 | 48 (0x30) |
| checkAndFreeArmor | 0x441ad | 0x79908 | 0x10f1a4 | 21 (0x15) |
| checkAndFreeRighthand | 0x443c9 | 0x79910 | 0x10f0a8 | 50 (0x32) |
| checkAndFreeLefthand | 0x44611 | 0x79918 | 0x10efe8 | 50 (0x32) |
| checkAndFreeBoots | 0x4482d | 0x79920 | 0x10ef30 | 70 (0x46) |
| checkAndFreeEtclayer | 0x44a55 | 0x79928 | 0x10ee80 | 70 (0x46) |

Slots .got consecutivos (0x798e0..0x79928, paso 8), arrays .bss todos (sin bytes en fichero). Todas las funciones miden 72 B (dynsym) pero NO son contiguas (p.ej. 0x43730→0x43930 hay 0x200 con otro código entre medias).

### Evidencia del esqueleto común

- Diff byte a byte de cada cuerpo de 72 B (0x48) contra checkAndFreeHelmet: Helmet [] (idéntico); los demás difieren SOLO en: +0x20/+0x22/+0x23 (offset del ldr r4 y codificación ADR por posición), +0x2e (imm del cmp = COUNT), +0x38..+0x3b (lit del pool para el ADR), +0x44/+0x45 (lit del pool, mitad baja). Ninguna otra instrucción difiere → mismo flujo, distinto slot/count.

### Verificación

- Dump 0x43730..0x43780 (disann) + lectura cruda de pool/cmp por función (script con base ADR = (a+0xc)&~3).
- dynsym: checkAndFreeHelmet (1308, 72), GL_DestroyTexture (575, 22), MC_knlFree (311, 12).
- Nota: el destroy de textura aquí es GL_DestroyTexture 0x6cc85 (22 B) — no confundir con el destroy 0x6cc84 citado en unidades previas (misma entrada Thumb).

## §80 u359 — showHideObject 0x45e29 (232 B, 0x45e28..0x45f10): re-trazado insn a insn

dynsym: `00045e29 232 FUNC GLOBAL showHideObject` (1347). Opera sobre el MISMO struct de mapa de u352/u353 (dims (s8)+0x5155 filas / (s8)+0x5156 cols).

### Trazado (r0 = map, r1 = valor, r2 = modo)

Locales: sp+0x10 = map, sp+0x18 = valor (arg1), sp+0x1c = modo (arg2), sp+0x24 = filas, sp+0x20 = cols, sp+0x4 = (s16)outer, sp+0xc = idx*2, sp+0x14 = dir de celda actual, sp+0x8 = P. Registros: r5 = map (avanza +0x66 por fila), r4 = col*2, r0 = col (inner), r2/ip = fila (outer), r3 = contador de celdas procesadas (máx 4), r1 = base .got 0x79eb4.

```
0x45e28  push {r4,r5,r6,r7,lr} ; sub sp,#0x2c
0x45e2c  str r0,[sp,#0x10] ; 0x45e2e adds r5,r0,#0
0x45e30  ldr r0,[pc,#0xc4] ; lit 0x5155
0x45e32  str r1,[sp,#0x18] ; 0x45e34 str r2,[sp,#0x1c]
0x45e36  ldr r1,[pc,#0xc4] ; lit 0x34074
0x45e38  ldrsb r0,[r5,r0]          ; filas = (s8)map[0x5155]
0x45e3a  movs r2,#0                ; outer = 0
0x45e3c  add r1,pc                 ; r1 = 0x79eb4 (.got)
0x45e3e  adds r3,r2,#0             ; r3 = 0 (contador matches)
0x45e40  str r0,[sp,#0x24]
0x45e42  b 0x45ed4
; --- cabeza externa ---
0x45ed4  ldr r7,[sp,#0x24]
0x45ed6  (s16)r2 ; cmp r6,r7 ; bge 0x45ef2   ; outer >= filas → fin
0x45ede  ldr r0,[sp,#0x10] ; lit 0x5156
0x45ee2  movs r4,#0                ; r4 = 0 (offset bytes)
0x45ee6  ldrsb r0,[r0,r7]          ; cols = (s8)map[0x5156]
0x45ee8  mov ip,r2                 ; ip = outer
0x45eec  str r0,[sp,#0x20]
0x45eee  adds r0,r4,#0             ; inner = 0
0x45ef0  b 0x45ec0
; --- cabeza interna ---
0x45ec0  ldr r6,[sp,#0x20]
0x45ec2  (s16)r0 ; cmp r7,r6 ; blt 0x45e44   ; inner < cols → cuerpo
0x45eca  mov r2,ip ; adds r2,#1 (u16) ; adds r5,#0x66   ; fila siguiente
0x45ed4  (loop)
; --- cuerpo ---
0x45e44  r6 = (s8)r3
0x45e48  cmp r6,#3
0x45e4a  bgt 0x45ef2               ; >3 matches procesados → FIN total
0x45e4c  ldr r2,[sp,#0x1c] ; cmp r2,#0
0x45e50  beq 0x45e88               ; modo==0 → RESTAURAR
; ----- MODO SHOW (modo != 0): limpiar celdas == valor -----
0x45e52  ldr r7,[pc,#0xac] ; lit 0x32da
0x45e54  adds r2,r5,r4 ; 0x45e56 adds r7,r2,r7   ; dir celda = map + 0x66*fila + col*2 + 0x32da
0x45e58  str r7,[sp,#0x14]
0x45e5c  ldrsh r2,[r7]             ; (s16)celda
0x45e5e  ldr r7,[sp,#0x18]         ; valor
0x45e60  cmp r2,r7
0x45e62  bne 0x45eb8               ; no match → siguiente
0x45e64  ldr r2,[pc,#0x9c] ; lit 0xfffffaac → slot 0x79960 → P=0x10fb28 (.bss)
0x45e66  mov r7,ip                 ; fila
0x45e68  adds r3,#1                ; match++
0x45e6a  ldr r2,[r1,r2]
0x45e70  str r2,[sp,#8]
0x45e72  lsls r2,r6,#1             ; idx*2 (idx = match ANTES de incrementar)
0x45e76  strh r7,[r2,r6=P]         ; P[idx] = (s16)fila
0x45e78  ldr r7,[pc,#0x8c] ; lit 0xfffffab0 → slot 0x79964 → Q=0x10fb20 (.bss)
0x45e7a  movs r6,#1 ; rsbs r6,r6,#0   ; -1
0x45e7e  ldr r7,[r1,r7]
0x45e80  strh r0,[r2,r7=Q]         ; Q[idx] = (s16)col
0x45e82  ldr r2,[sp,#0x14]
0x45e84  strh r6,[r2]              ; celda = -1
0x45e86  b 0x45eb8
; ----- MODO HIDE (modo == 0): restaurar en orden -----
0x45e88  ldr r2,[pc,#0x78] ; lit 0xfffffaac → P
0x45e8a  lsls r6,r6,#1             ; idx*2 (idx = matches ya restaurados)
0x45e8c  ldr r2,[r1,r2]
0x45e8e  str r6,[sp,#0xc]
0x45e90  ldrsh r2,[r6,r2]          ; P[idx]
0x45e92  ldr r6,[sp,#4]            ; (s16)outer
0x45e94  cmp r2,r6
0x45e96  bne 0x45eb8
0x45e98  ldr r2,[pc,#0x6c] ; lit 0xfffffab0 → Q
0x45e9e  ldrsh r6,[r6,r2]          ; Q[idx]
0x45ea0  cmp r6,r7                 ; r7 = (s16)inner (de la cabeza interna)
0x45ea2  bne 0x45eb8
0x45ea4  ldr r6,[pc,#0x58] ; lit 0x32da
0x45ea6  adds r2,r5,r4 ; 0x45eaa adds r7,r2,r6   ; dir celda
0x45ea8  adds r3,#1                ; idx++
0x45eac  movs r6,#0x18 ; ldrh r2,[r6,sp]         ; (u16)valor (sp+0x18)
0x45eb2/4  uxtb r3
0x45eb6  strh r2,[r7]              ; celda = (s16)valor
0x45eb8  adds r0,#1 (u16)          ; inner++
0x45ebe  adds r4,#2                ; offset += 2
0x45ec0  (loop interno)
0x45ef2  add sp,#0x2c ; pop {r4,r5,r6,r7,pc}
; pool 0x45ef8..0x45f10: 0x5155, 0x34074(base), 0x32da, 0xfffffaac, 0xfffffab0, 0x5156
```

### Semántica (byte-level)

Rejilla de OBJETOS del mapa: s16 en map + 0x32da + 0x66*fila + 2*col, filas = (s8)map[0x5155], cols = (s8)map[0x5156] (mismas dims que la rejilla de unidades de u352/u353; stride de fila 0x66 = 102 bytes → hasta 51 celdas s16 por fila).

- Modo != 0 (SHOW/limpiar): recorre la rejilla; cada celda con valor (s16) == arg1 se pone a -1 y su posición se apunta en P=*(0x79960→0x10fb28)[idx]=fila y Q=*(0x79964→0x10fb20)[idx]=col (idx secuencial). La función ABORTA el barrido en cuanto el contador de celdas procesadas (s8) supera 3 → MÁXIMO 4 celdas por llamada (idx 0..3; arrays de 4 s16 contiguos 0x10fb20..0x10fb2f).
- Modo == 0 (HIDE/restaurar): re-barre en el mismo orden fila-major; cuando la celda actual coincide con P[idx]/Q[idx] (la lista grabada en el show anterior, consumida EN ORDEN), escribe (s16)arg1 en la celda e idx++.
- Sin callers por bl directo en .text → llamada INDIRECTA (tabla de eventos de mapa / puntero). PENDIENTE localizar el registro. Slots: 0x79960→0x10fb28, 0x79964→0x10fb20 (ambos .bss).

### Verificación

- Dump 0x45e28..0x45f10 (disann); slots 0x79960/0x79964 leídos de .data (file = vaddr-0x1000).
- Barrido BL completo → 0 callers; dynsym showHideObject (1347, 232).
- Coherencia con u352/u353: mismas celdas dims (0x5155/0x5156), otra rejilla (0x32da s16 vs 0x4728 stride 0x33).

## §81 u360 — setHeroCharSetNumber 0x46cf5 (112 B, 0x46cf4..0x46d64): re-trazado insn a insn

dynsym: `00046cf5 112 FUNC GLOBAL setHeroCharSetNumber` (1373), `0005993d 64 FUNC GLOBAL getBodyCostumeImgIdx` (1374).

### Trazado

Slots .got (init en .data, file = vaddr-0x1000): 0x79974→0x11c4f2 (.bss, SALIDA), 0x79978→0x7d101 (.data, array bytes), 0x7997c→0x7a00c (.data, tabla u16 stride 0x16), 0x79980→0x7b8f8 (.data, tabla stride 0x14).

```
0x46cf4  push {r0,r1,r2,r4,r5,r6,r7,lr}
0x46cf6  ldr r4,[pc,#0x5c] ; 0x46cfc add r4,pc → eff=0x79974
0x46cf8  ldr r7,[pc,#0x5c] ; 0x46cfe add r7,pc → eff=0x79978
0x46cfa  ldr r6,[pc,#0x60] ; 0x46d00 add r6,pc → eff=0x7997c
0x46d02  ldr r4,[r4]               ; OUT = 0x11c4f2 (init; .bss)
0x46d04  ldr r7,[r7]               ; CS  = 0x7d101 → bytes 00 01 02 .. 0e ff (identidad 0..14)
0x46d06  ldr r6,[r6]               ; T6  = 0x7a00c (records 22 B)
0x46d08/0a  movs r1,#0 ; str r1,[sp,#4]        ; i = 0
0x46d0e  ldr r5,[pc,#0x50] ; 0x46d16 add r5,pc → eff=0x79980 ; ldr r5,[r5]  ; T5 = 0x7b8f8 (records 20 B)
; --- loop i = 0..0xe (15) ---
0x46d0c  ldr r2,[sp,#4]            ; i
0x46d10  movs r1,#0x14 ; 0x46d14 movs r2,#0x16
0x46d12  ldrsb r3,[r7,r2]          ; cs = (s8)CS[i]        (= i con la identidad)
0x46d16  ...
0x46d18  muls r2,r3,r2             ; off6 = cs*22
0x46d1a  ldrh r3,[r2,r6]           ; v = *(u16*)(T6 + cs*22)
0x46d1c  ldr r5,[r5]               ; T5 (re-load cada iter)
0x46d1e  adds r2,r6,r2             ; dir record T6
0x46d20  strh r3,[r4]              ; OUT[i][+0] = (u16)v
0x46d22  (s16)v ; muls r3,r1,r3    ; v*20
0x46d28  adds r3,r5,r3             ; entry = T5 + v*20
0x46d2a  movs r1,#4
0x46d2c  ldrsh r0,[r3,r1]          ; arg = (s16)entry[+4]
0x46d2e  ldrb r1,[r2,#6] ; (s8)    ; arg2 = (s8)T6rec[+6]
0x46d34  bl 0x5993c                ; getBodyCostumeImgIdx(arg, arg2)
0x46d38  movs r2,#0x14
0x46d3a  strh r0,[r4,#4]           ; OUT[i][+4] = (u16)ret
0x46d3c  muls r0,r2,r0             ; ret*20
0x46d3e  adds r5,r5,r0             ; entry2 = T5 + ret*20
0x46d40  ldrh r3,[r5,#2]           ; *(u16*)(entry2+2)
0x46d42  strb r3,[r4,#2]           ; OUT[i][+2] = (u8)eso
0x46d44  ldr r3,[sp,#4] ; 0x46d46 adds r4,#8 ; 0x46d48 adds r3,#1
0x46d4a  str r3,[sp,#4]
0x46d4c  cmp r3,#0xf
0x46d4e  bne 0x46d0c
0x46d50  pop {r0,r1,r2,r4,r5,r6,r7,pc}
; pool 0x46d54..0x46d64: 0x32c74, 0x32c76, 0x32c78, 0x32c66 (offsets ADR)
```

### Semántica (byte-level)

Construye 15 records de 8 B en OUT = *(0x79974) (init 0x11c4f2, .bss — **base IMPAR**, strh no alineado con el valor init; o el runtime la re-apunta, o el juego original opera así — PENDIENTE de confirmación en runtime):
- `cs = (s8)CS[i]` con CS = 0x7d101 = {0,1,...,14} (identidad verificada en .data, 15 bytes + 0xff).
- `OUT[i][+0] = *(u16*)(T6 + cs*22)` — con T6 = 0x7a00c, los primeros valores son 0,1,2,... (el u16 @+0 de cada record T6 replica el índice en la zona inicial de la tabla).
- `v = ese valor`; `OUT[i][+4] = (u16)getBodyCostumeImgIdx((s16)T5[v*20+4], (s8)T6[cs*22+6])` con T5 = 0x7b8f8.
- `OUT[i][+2] = (u8)*(u16*)(T5 + ret*20 + 2)`.
- Callers (bl, 2): 0x53994 en `initGamePlaying` 0x536c9 (1082 B) y 0x66678 en `wearItemWithData` 0x665e1 (220 B).

### Verificación

- Dump 0x46cf4..0x46d68 (disann); slots y tablas leídos crudos de .data: 0x7d101 = 000102030405060708090a0b0c0d0eff, T6 @0x7a00c primer u16 de cada record = 0..7 (para los 8 primeros), T5 @0x7b8f8 records de 20 B.
- dynsym: setHeroCharSetNumber (1373), getBodyCostumeImgIdx (1374); contenedores de callers vía tabla dynsym.

## §82 u361 — getBodyCostumeImgIdx 0x5993d (64 B, 0x5993c..0x5997c): re-trazado insn a insn

dynsym: `0005993d 64 FUNC GLOBAL getBodyCostumeImgIdx` (1374). Cierra la cadena de u360.

### Trazado (r0 = arg0, r1 = arg1)

```
0x5993c  push {r4,r5,r6,r7,lr}
0x5993e  ldr r2,[pc,#0x34] ; lit@0x59974=0x1ffac
0x59944  add r2,pc                     ; eff=0x798f4 (.got) → 0x7c912 (.data)
0x59946  ldr r2,[r2]                   ; T = 0x7c912 (tabla de records 4 B)
0x59940  movs r6,#0xac
0x59948  lsls r6,r6,#2                 ; LIM = 0x2b0 (688 B = 172 records)
0x59942  movs r4,#0                    ; off = 0
0x5994a  adds r3,r4,#0                 ; idx = off/4 (default)
; --- bucle de búsqueda ---
0x5994e  adds r5,r4,r2
0x59950  movs r6,#0
0x59952  ldrsh r7,[r5,r6]              ; a = (s16)T[i].a
0x59954  cmp r7,r0
0x59956  bne 0x59960
0x59958  movs r6,#2
0x5995a  ldrsh r5,[r5,r6]              ; b = (s16)T[i].b
0x5995c  cmp r5,r1
0x5995e  beq 0x5996e                   ; match (r3 = idx actual)
0x59960  adds r3,#1 ; uxtb16
0x59964  adds r4,#4
0x59968  cmp r4,ip                     ; ip = 0x2b0
0x5996a  bne 0x5994e
0x5996c  ldr r3,[pc,#8] ; lit@0x59978 = 0xffff   ; NO match → r3 = 0xffff
0x5996e  (s16)r3
0x59972  pop {r4,r5,r6,r7,pc}
; pool 0x59974..0x5997c: 0x1ffac (ADR), 0xffff
```

### Semántica (byte-level)

`getBodyCostumeImgIdx(a, b)`: búsqueda LINEAL en la tabla fija 0x7c912 (.data, file 0x7b912) de **172 records {s16 a, s16 b}** (0x2b0 = 688 B); devuelve el índice i del primer record con `a == arg0 && b == arg1`, o **-1 (0xffff)** si no hay match. Verificado: primeros records = {0,-1},{1,-1},...,{7,-1} (b=-1 = "sin variante"). Caller único (bl): 0x46d34 = setHeroCharSetNumber (u360) — allí arg0 = (s16)T5[v*20+4] y arg1 = (s8)T6rec[+6]; el índice retornado se re-usa como índice de record en T5 (ret*20) → es un índice de "body/costume" compartido por ambas tablas.

### Verificación

- Dump 0x5993c..0x59980 (disann); tabla y slot leídos crudos (0x798f4→0x7c912).
- dynsym: getBodyCostumeImgIdx (1374, 64); caller único por barrido BL.

## §83 u362 — createNewUnitImage 0x434e5 (152 B, 0x434e4..0x4357c): re-trazado insn a insn

dynsym: `000434e5 152 FUNC GLOBAL createNewUnitImage` (1303), `0006c20d 8 FUNC GLOBAL FILE_GetResourceData` (578), `0006bd75 24 FUNC GLOBAL UTIL_ByteToInt` (134), `0006bd9f 12 FUNC GLOBAL UTIL_ByteToShort` (365), `0006cab5 80 FUNC GLOBAL GL_CreateSubTextureByImage` (1304).

### Trazado (r0 = imageId, r1 = nombre de recurso, r2 = array destino)

```
0x434e4  push {r4,r5,r6,r7,lr} ; sub sp,#0x2c
0x434e8  movs r6,#0
0x434ea  str r0,[sp,#8]                ; imageId
0x434ec  adds r0,r1,#0                 ; nombre
0x434ee  add r1,sp,#0x24
0x434f0  adds r7,r2,#0                 ; dest (avanza +4 por frame)
0x434f2  str r6,[sp,#0x24]             ; handle = NULL
0x434f4  bl 0x6c20c                    ; FILE_GetResourceData(nombre, &handle, 0)
0x434f8  adds r1,r6,#0                 ; 0
0x434fa  ldr r0,[sp,#0x24]             ; res = data ptr
0x434fc  bl 0x6bd74                    ; r4 = UTIL_ByteToInt(res, 0)   (offset de header)
0x43502  adds r1,r4,#0
0x43506  bl 0x6bd9e                    ; sp+0xc = (s16)res[r4]        = COUNT frames
0x4350a  adds r1,r4,#2
0x4350e  bl 0x6bd9e                    ; sp+0x10 = (s16)res[r4+2]     = A (celda rejilla)
0x43514  adds r1,r4,#4
0x4351a  bl 0x6bd9e                    ; sp+0x14 = (s16)res[r4+4]     = B (celda rejilla)
0x4351e  adds r5,r4,#6                 ; r5 = r4+6 (meta por frame)
0x43522  adds r4,r6,#0                 ; i = 0
0x4356c  ldr r3,[sp,#0xc] ; ldr r0,[sp,#0x24]
0x43570  cmp r4,r3
0x43572  blt 0x43526                   ; i < COUNT
0x43574  bl 0x6bfc4                    ; MC_knlFree(res)   (r0 = res)
0x43578  fin
; --- cuerpo por frame ---
0x43526  adds r1,r5,#0
0x4352c  bl 0x6bd9e                    ; r6 = (s16)res[r5]        = w_i
0x4352c  adds r1,r5,#2
0x43532  bl 0x6bd9e                    ; sp+0x18 = (s16)res[r5+2] = h_i
0x4353a  adds r0,r4,#0 ; movs r1,#5
0x4353c  blx 0x6ea94                   ; __aeabi_idivmod: r0 = i/5 (descartado), r1 = i%5
0x43540  ldr r3,[sp,#0x10]
0x43548  muls r2,r1,r2                 ; x = (i%5) * A
0x4354a  movs r1,#5 ; adds r0,r4,#0
0x4354e  blx 0x6e9b8                   ; __divsi3 → r0 = i/5
0x43552  ldr r2,[sp,#0x14]
0x4355a  muls r3,r0,r3                 ; y = (i/5) * B
0x4355c  ldr r2,[sp,#0x18]             ; h_i
0x4355e  adds r0,r7,#0                 ; &dest[i]
0x43556  str r6,[sp]                   ; arg pila 1 = w_i
0x43562  str r2,[sp,#4]                ; arg pila 2 = h_i
0x43564  ldr r2,[sp,#0x1c]             ; x
0x43566  bl 0x6cab4                    ; GL_CreateSubTextureByImage(&dest[i], imageId, x, y, w_i, h_i)
0x4356a  adds r7,#4 ; adds r5,#4 ; adds r4,#1
0x4356c  (loop)
```

### Semántica (byte-level)

`createNewUnitImage(imageId, resName, dest)`: carga el recurso `resName` (FILE_GetResourceData), lee el offset de header con UTIL_ByteToInt(res,0) y de ahí: COUNT = (s16)@[hdr], A = (s16)@[hdr+2], B = (s16)@[hdr+4]. Para cada frame i < COUNT: w_i = (s16)@[hdr+6+4i], h_i = (s16)@[hdr+8+4i]; crea una sub-textura del spritesheet `imageId` en dest[i] con **rejilla de 5 columnas**: x = (i%5)*A, y = (i/5)*B, tamaño w_i × h_i (GL_CreateSubTextureByImage). Libera el recurso con MC_knlFree 0x6bfc5.

- Callers (bl, 10): 0x436fa, 0x438fa, 0x43af8, 0x43d18, 0x43f56, 0x44176, 0x44392, 0x445d2, 0x447f8, 0x44a16 — los homólogos "checkAndCreate*" de las capas de equipo (p.ej. 0x43af8 en checkAndCreateBody 0x43979, 440 B), simétricos de la familia checkAndFree* de u358 (que liberan exactamente estos arrays con GL_DestroyTexture + MC_knlFree).

### Verificación

- Dump 0x434e4..0x43580 (disann); callees identificados por dynsym.
- Barrido BL completo → 10 callers; contenedor verificado para 0x43af8/0x43b2a (checkAndCreateBody 0x43979).
- El resto de contenedores (0x436fa etc.) corresponden a las demás capas por adyacencia a la familia (no se verificó cada uno individualmente — nota honesta; el patrón checkAndCreate<capa> está junto a su checkAndFree<capa> en todas las direcciones).

## §84 u363 — pushFootStep 0x2507d (240 B, 0x2507c..0x2516c): re-trazado insn a insn

dynsym: `0002507d 240 FUNC GLOBAL pushFootStep` (653), `00060dff 24 FUNC GLOBAL getRotateDirection` (654), `00060d11 14 FUNC GLOBAL cPtO` (623), `00058df1 220 FUNC GLOBAL setUnitStatus` (369), `000235d1 84 FUNC GLOBAL setUnitMapObjPosition` (584). FUNCIÓN DE PASO DE UNIDAD — enlaza u351 (registro 0x11181c), u353 (removeUnitPosition/setUnitMapObjPosition) y u357 (estado 0xb).

### Trazado (sin args; opera sobre la PRIMERA unidad del grupo 0 del registro de campo)

```
0x2507c  push {r4,r5,r6,r7,lr} ; sub sp,#0x1c
0x2507e  ldr r3,[pc,#0xdc] ; 0x25084 add r3,pc → eff=0x79318 → 0x11181c
0x25086  ldr r3,[r3] ; 0x2508a ldr r5,[r3]     ; r5 = *P_base = 1ª unidad grupo 0 (igual que u357)
0x25080  movs r0,#0x97 ; 0x2508c ldrsb r0,[r5,r0]
0x25088  movs r1,#4
0x2508e  bl 0x60dfe                  ; dir = getRotateDirection((s8)unit[0x97], 4) → sp+0xc
0x25092  adds r3,r5,#0 ; 0x25094 adds r3,#0x96
0x25098  ldrb r2,[r3] ; (s8)         ; estado = (s8)unit[0x96]
0x2509e  cmp r2,#2
0x250a0  bne 0x250c4
; --- estado == 2 ---
0x250a2  ldr r3,[pc,#0xbc] ; 0x250a6 add r3,pc → eff=0x794c8 → 0x10ff6d (.bss)
0x250aa  ldrb r3,[r3]
0x250ac  cmp r3,#0x7f
0x250ae  bls 0x250ba                 ; (u8)<=0x7f: sin recalcular
0x250b0  movs r1,#4 ; ldrsb r0,[r5,#0x97]
0x250b2  bl 0x60dfe                  ; dir = getRotateDirection(...) (2ª vez)
0x250b8  str r0,[sp,#0xc]
0x250b6  movs r6,#0x24               ; paso = 36
0x250ba  adds r0,r5,#0 ; movs r1,#0
0x250be  bl 0x58df0                  ; setUnitStatus(unit, 0)
0x250c2  b 0x250d4
; --- estado != 2 ---
0x250c4  movs r6,#0x12               ; paso = 18
0x250c6  cmp r3,#0xb
0x250c8  bne 0x250d4
0x250ca  adds r0,r5,#0 ; movs r1,#0
0x250ce  bl 0x58df0                  ; setUnitStatus(unit, 0)  (estado 11, cf. u357)
0x250d2  movs r6,#0x24               ; paso = 36
; --- mover ---
0x250d4  adds r1,r5,#0 ; adds r1,#0x92 ; str r1,[sp,#0x10]   ; &unit[0x92] (x s16)
0x250dc  ldrsh r0,[r1,r3=0]
0x250de  bl 0x60d10                  ; cPtO(x) → sp+0x14
0x250e2  adds r7,r5,#0 ; adds r7,#0x94                       ; &unit[0x94] (y s16)
0x250ea  ldrsh r0,[r7,r1=0]
0x250ec  bl 0x60d10                  ; cPtO(y) → r0
0x250f0  ldr r4,[pc,#0x70] ; 0x250f6 add r4,pc → eff=0x79420 → 0x116508 (.bss)
0x250f8  ldr r4,[r4]                 ; map = *(0x79420)
0x250f4/fe  movs r3,#0 ; ldrsb r3,[r5,r3]                    ; (s8)unit[0]
0x250fa  adds r2,r0,#0               ; y conv
0x250fc  ldr r1,[sp,#0x14]           ; x conv
0x25100  bl 0x23598                  ; removeUnitPosition(map, x, y, unit_byte)  (u353)
0x25104  ldr r3,[sp,#0xc]            ; dir
0x25108  lsls r2,r3,#0x18 ; asrs r2,r2,#0x17   ; r2 = (s8)dir * 2
0x2510a  ldr r3,[pc,#0x5c] ; 0x25110 add r3,pc → eff=0x79490 → 0x7d8c0 (.data)
0x25112  ldr r3,[r3]                 ; DIRS = 0x7d8c0
0x25114  mov ip,r1                   ; ip = (s16)unit[0x92]  (re-leído 0x2510e)
0x25118  ldrsb r0,[r2,r3]            ; dx = (s8)DIRS[2*dir]
0x2511a  adds r3,r3,r2
0x2511c  muls r0,r6,r0               ; dx*paso
0x2511e  add r0,ip                   ; nueva x
0x25120/22  uxth
0x25124  strh r0,[r1]                ; unit[0x92] = (u16)(x + dx*paso)
0x25126  ldrb r3,[r3,#1] ; (s8)      ; dy = (s8)DIRS[2*dir+1]
0x25130  muls r6,r3,r6               ; dy*paso
0x25132  ldrh r3,[r7]                ; y actual
0x25134  adds r6,r6,r3
0x25136  strh r6,[r7]                ; unit[0x94] = (u16)(y + dy*paso)
0x25138  bl 0x60d10                  ; cPtO(nueva x) → r6
0x25140  ldrsh r0,[r7,r3=0]
0x25142  bl 0x60d10                  ; cPtO(nueva y) → r0
0x25146  movs r1,#1
0x2514a  ldrsb r3,[r5,r3=0]          ; (s8)unit[0]
0x2514c  adds r2,r0,#0
0x2514e  str r1,[sp]                 ; arg pila = 1
0x25150  adds r0,r4,#0 ; adds r1,r6,#0
0x25154  bl 0x235d0                  ; setUnitMapObjPosition(map, cPtO(nx), cPtO(ny), (s8)unit[0], 1)
0x25158  fin
; pool 0x2515c..0x2516c: 0x54290, 0x5441e, 0x54326, 0x5437c (offsets ADR)
```

### Semántica (byte-level)

Ejecuta UN PASO de la primera unidad del grupo 0 del registro de campo (*(*(0x79318→0x11181c)), el mismo puntero que lee checkReturnKey u357):
1. `dir = getRotateDirection((s8)unit[0x97], 4)` (2ª llamada si estado==2 y *(u8*)(0x10ff6d) > 0x7f).
2. `paso`: estado (s8)unit[0x96] == 2 → 36 si el byte .bss 0x10ff6d > 0x7f, si no 18; == 0xb (11) → 36; resto → 18. En los casos 2 (condición) y 0xb llama `setUnitStatus(unit, 0)`.
3. `removeUnitPosition(map, cPtO((s16)unit[0x92]), cPtO((s16)unit[0x94]), (s8)unit[0])` — saca la unidad de su celda (rejilla 0x4728 de u353); map = *(0x79420→0x116508, .bss).
4. Mueve con la tabla de 8 direcciones 0x7d8c0 (.data): pares (dx,dy) = (0,1),(-1,1),(-1,0),(-1,-1),(0,-1),(1,-1),(1,0),(1,1) — `unit[0x92] += dx*paso; unit[0x94] += dy*paso` (u16).
5. `setUnitMapObjPosition(map, cPtO(nx), cPtO(ny), (s8)unit[0], 1)` — la re-registra (arg pila 1; la misma convención u[0] citada en §69/u345).

### Verificación

- Dump 0x2507c..0x25170 (disann); tabla de direcciones y slots leídos crudos (0x7d8c0 = 8 pares s8; 0x79420→0x116508, 0x79490→0x7d8c0, 0x794c8→0x10ff6d).
- dynsym de los 5 símbolos; removeUnitPosition (u353) y setUnitMapObjPosition (0x235d1) verificados.

### Complemento §84 (u364)

- Caller de pushFootStep (barrido BL): único, 0x2677e en `runResult` 0x262ed (4812 B, intérprete de eventos/resultados).
- `cPtO` 0x60d11 (14 B, dynsym 623): `(s16)(arg0 / 18)` — píxel→celda (celda 18 px, consistente con las dims *18 de u352). En removeUnitPosition el índice r1 (que recorre filas stride 0x33) sale de cPtO(unit[0x92]) y r2 (columnas) de cPtO(unit[0x94]).

## §85 u364 — setUnitStatus 0x58df1 (220 B, 0x58df0..0x58ec4: cuerpo 0x58df0..0x58ec0 + pool 0x58ec4..0x58ec8): re-trazado insn a insn

dynsym: `00058df1 220 FUNC GLOBAL setUnitStatus` (369), `00058d49 32 FUNC GLOBAL isHeroUnit` (667), `0006bb81 84 FUNC GLOBAL decideRunByRandomRate` (1639).

### Trazado (r0 = unit, r1 = nuevo estado)

```
0x58df0  push {r3,r4,r5,lr}
0x58df2  adds r3,r0,#0 ; 0x58df4 adds r3,#0x96
0x58df8  ldrsb r2,[r3,r2=0]            ; old = (s8)unit[0x96]
0x58dfa  adds r4,r0,#0                 ; r4 = unit
0x58dfc  cmp r2,r1
0x58dfe  beq 0x58e08
0x58e02  adds r2,r0,#0 ; adds r2,#0xac
0x58e06  strh r0(=0),[r2]              ; *(u16*)(unit+0xac) = 0  (si cambia el estado)
0x58e08  strb r1,[r3]                  ; unit[0x96] = (u8)nuevo
0x58e0a  cmp r1,#5 ; beq 0x58e5a
0x58e0e  cmp r1,#4 ; bne+1 ; b 0x58e20
0x58e16  cmp r1,#0xb ; beq 0x58e20
0x58e1a  cmp r1,#0x2d ; bne 0x58ec0
0x58e1e  b 0x58eae
; --- casos 4 y 0xb ---
0x58e20  adds r0,r4,#0
0x58e22  bl 0x58d48                    ; isHeroUnit(unit)
0x58e26  cmp r0,#0 ; beq 0x58e34
0x58e2a  ldr r3,[pc,#0x98] ; 0x58e2e add r3,pc → eff=0x793a0 → 0x110a0d (.bss)
0x58e32  strb r2(=0),[r3]              ; *(u8*)(*(0x793a0)) = 0
0x58e34  ldrb r3,[r4+0x96] ; (s8)
0x58e3e  cmp r3,#4 ; bne 0x58ec0
0x58e42  movs r3,#0x12 ; ldrsb r3,[r4,r3]
0x58e46  cmp r3,#0xa ; bne 0x58ec0
0x58e4a  movs r0,#0x5a
0x58e4c  bl 0x6bb80                    ; decideRunByRandomRate(90)
0x58e50  cmp r0,#0 ; beq 0x58ec0
0x58e54  movs r3,#0
0x58e56  str r3,[r4,#0x14]             ; *(u32*)(unit+0x14) = 0
0x58e58  b 0x58ec0
; --- caso 5 ---
0x58e5a  ldrsh r3,[r4+0xac]            ; (s16)unit[0xac]
0x58e62  cmp r3,#0 ; bne 0x58ec0       ; requiere == 0
0x58e66  adds r3,r4,#0 ; adds r3,#0xc9
0x58e6a  ldrb r1,[r3] ; (s8)           ; s = (s8)unit[0xc9]
0x58e70  cmp r2(=s),#2 ; beq fin       ; s==2 → nada
0x58e74  cmp r2,#4 ; beq fin           ; s==4 → nada
0x58e7a  strb r1,[r4+0xca]             ; unit[0xca] = (u8)s
0x58e7e  adds r4,#0xcc ; ldr r5,[r4]   ; r5 = *(u32*)(unit+0xcc)
0x58e82  adds r0,#6 (=unit+0xca+6=unit+0xd0)
0x58e84  str r5,[r0]                   ; *(u32*)(unit+0xd0) = *(u32*)(unit+0xcc)
0x58e86  cmp r1(=(u8)s),#7 ; bhi fin   ; s > 7 → nada más
0x58e8a  movs r1,#1 ; lsls r1,r2       ; mask = 1 << s
0x58e92  tst r2(=mask),#0xb9
0x58e94  bne 0x58ea4
0x58e98  tst r2(=mask),#6
0x58e9a  beq fin                        ; s ∈ {6} → nada
0x58e9c  movs r2,#2
0x58e9e  strb r2,[r3=unit+0xc9]         ; s ∈ {1,2}: unit[0xc9] = 2
0x58ea0  movs r3,#0xa
0x58ea2  b 0x58eaa
0x58ea4  movs r2,#4
0x58ea6  strb r2,[r3]                   ; s ∈ {0,3,4,5,7}: unit[0xc9] = 4
0x58ea8  ldr r3,[pc,#0x1c] ; lit@0x58ec8 = 0x00ffffff (raw: ff ff ff 00)
0x58eaa  str r3,[r4=unit+0xcc]          ; *(u32*)(unit+0xcc) = 0x00ffffff  (caso {1,2}: 0xa ya en r3)
0x58eac  b 0x58ec0
; --- caso 0x2d (45) ---
0x58eae  adds r3,r4,#0 ; adds r3,#0xcc
0x58eb2  ldr r2,[r3]
0x58eb4  ldr r3,[pc,#0x10] ; lit@0x58ec8 = 0x00ffffff
0x58eb6  cmp r2,r3
0x58eb8  bne 0x58ec0
0x58eba  adds r4,#0xc9
0x58ebe  strb r3(=0),[r4]               ; unit[0xc9] = 0
0x58ec0  pop {r3,r4,r5,pc}
; pool 0x58ec4..0x58ec8: 0x0002056e (ADR a 0x793a0); 0x58ec8: 0x00ffffff
```

### Semántica (byte-level)

Máquina de estados del byte 0x96 de la unidad (el campo que u363 usa para el tamaño de paso y u357 comprueba contra 0xb):
- Si el estado cambia, resetea el contador u16 @0xac; luego escribe el nuevo estado.
- estado 4 o 0xb: si `isHeroUnit(unit)` → `*(u8*)(*(0x793a0→0x110a0d)) = 0`; y si estado==4 && (s8)unit[0x12]==0xa && `decideRunByRandomRate(90)` → `*(u32*)(unit+0x14) = 0`.
- estado 5: si (s16)unit[0xac]==0 y (s8)unit[0xc9] ∉ {2,4}: unit[0xca]=unit[0xc9]; *(u32*)(unit+0xd0)=*(u32*)(unit+0xcc); si (u8)unit[0xc9] ≤ 7: con mask=1<<s — s∈{0,3,4,5,7} (bits de 0xb9) → unit[0xc9]=4 y *(u32*)(unit+0xcc)=0x00ffffff; s∈{1,2} (bits de 6) → unit[0xc9]=2 y *(u32*)(unit+0xcc)=0xa; s==6 → sin cambio.
- estado 0x2d (45): si *(u32*)(unit+0xcc) == 0x00ffffff → unit[0xc9] = 0.
- **NOTA**: el literal es 0x00ffffff (16777215), no -1 — el volcado de disann lo muestra truncado como "0xffffff"; verificado crudo (bytes ff ff ff 00 en 0x58ec8).

### Verificación

- Dump 0x58df0..0x58ec8 (disann) + pool crudo; slot 0x793a0→0x110a0d (.bss).
- dynsym: setUnitStatus (369), isHeroUnit (667), decideRunByRandomRate (1639).

## §86 u365 — pressTouchEvent 0x23105 (136 B, 0x23104..0x2318c) + readyTouchPress 0x22d61 (20 B): re-trazado insn a insn

dynsym: `00023105 136 FUNC GLOBAL pressTouchEvent` (37), `00022d61 20 FUNC GLOBAL readyTouchPress` (191). Completa la familia táctil (u354/u355/u356).

### Trazado (r0 = arg0, r1 = arg1; base .got r4 = 0x79eb4)

```
0x23104  push {r4,r5,r6,lr}
0x23106  ldr r4,[pc,#0x6c] ; 0x2310c add r4,pc     ; r4 = 0x79eb4
0x23108  adds r5,r0,#0 ; 0x2310a adds r6,r1,#0
0x2310e  bl 0x60b88                    ; checkReturnKey() (u357)
0x23112  cmp r0,#0
0x23114  bne 0x23172                   ; early return
; --- escalado de coords: IDÉNTICO a releaseTouchEvent (u355) y dragTouchEvent (u356) ---
0x23116..0x23146: flag *(u8*)(*(0x7920c→0x1ec180)); si != 0:
  r5 = arg0 * *(int*)(*(0x79204→0x1ec198)) / *(int*)(*(0x791f4→0x1ec1a0))
  r6 = arg1 * *(int*)(*(0x79208→0x1ec194)) / *(int*)(*(0x791fc→0x1ec19c))
  (__divsi3 0x6e9b8, trunc hacia 0)
0x23148  bl 0x22d60                    ; readyTouchPress()
0x2314c  cmp r0,#0
0x2314e  beq 0x23172                   ; 0 → solo pop (sin procesar)
0x23150  adds r1,r6,#0 ; 0x23152 adds r0,r5,#0
0x23154  bl 0x22d74                    ; pressGameTouchEvent(r5, r6)  (u354)
0x23158  bl 0x6c090                    ; isPad()
0x2315c  adds r1,r6,#0 ; 0x2315e adds r2,r0,#0
0x23160  adds r0,r5,#0
0x23162  cmp r2,#0
0x23164  beq 0x2316e
0x23166  movs r2,#0
0x23168  bl 0x5092c                    ; gamePlayingPressTouch4iPad(r5, r6, 0)
0x2316c  b 0x23172
0x2316e  bl 0x5053c                    ; gamePlayingPressTouch(r5, r6, 0)
0x23172  pop {r4,r5,r6,pc}
; pool 0x23174..0x2318c: 0x56da4(base), 0xfffff358, 0xfffff350, 0xfffff340, 0xfffff354, 0xfffff348
```

### readyTouchPress 0x22d61 (20 B)

```
0x22d60  ldr r3,[pc,#0xc] ; lit@0x22d70=0x565c6
0x22d62  add r3,pc                     ; eff=0x7932c (.got) → 0x1066d0 (mismo S de u354/355/356)
0x22d64  ldr r3,[r3]
0x22d66  ldrb r0,[r3,#0x10]            ; S[0x10]
0x22d68  subs r3,r0,#1
0x22d6a  sbcs r0,r3                    ; return (S[0x10] != 0) ? 1 : 0
0x22d6c  bx lr
```

### Semántica / contexto

- pressTouchEvent = entry nativo del PRESS (caller único 0x1b3c0 en `ndkTouchPress` 0x1b3bb, 12 B, JNI; barrido BL). Mismo guard (checkReturnKey) y mismo escalado de coords que release (u355) y drag (u356).
- readyTouchPress = `(S[0x10] != 0)` sobre el estado de vista 0x1066d0 — el flag que pressGameTouchEvent (u354) PONE a 0 al registrarse (S[0x10]=0) y que este check exige distinto de 0 ANTES de procesar. Es decir: solo se acepta un press nuevo si el flag S[0x10] está levantado (lo levanta otra parte del sistema; PENDIENTE quién escribe S[0x10]=1).
- Dispatch: press usa r2=0 (gamePlayingPressTouch 0x5053d / ...4iPad 0x5092d), drag usa r2=1 (u356) — mismo handler, flag distinto.
- Familia táctil completa (entries JNI → handlers): ndkTouchPress→pressTouchEvent, ndkTouchRelease→releaseTouchEvent, ndkTouchDrag→dragTouchEvent; los tres comparten guard + escalado; estados S[0x10]/S[0x11] distinguen press/release.

### Verificación

- Dump 0x23104..0x23190 + 0x22d60..0x22d74 (disann); slots iguales a u355/u356.
- dynsym: pressTouchEvent (37), readyTouchPress (191); caller único 0x1b3c0 (ndkTouchPress).

## §87 u366 — initTouchEvent 0x22e51 (28 B) + updateTouchPressCounter 0x22e31 (32 B): re-trazado insn a insn — CIERRA el PENDIENTE de §86

dynsym: `00022e51 28 FUNC GLOBAL initTouchEvent` (521), `00022e31 32 FUNC GLOBAL updateTouchPressCounter` (520). Escaneo exhaustivo de accesos al slot 0x7932c (S = *(0x7932c→0x1066d0), patrón ldr-lit + add-pc sobre todo .text): 5 accesores = pressGameTouchEvent (u354), dragGameTouchEvent (u356), releaseGameTouchEvent (u355), updateTouchPressCounter, initTouchEvent (+lectura en drawTouchEffect 0x22e6d vía el mismo patrón con r5 — no toca S[0x10]).

### Trazado

```
; updateTouchPressCounter (r0 sin uso)
0x22e30  ldr r3,[pc,#0x18] ; 0x22e32 add r3,pc → eff=0x7932c
0x22e34  ldr r3,[r3]                   ; S
0x22e36  ldr r2,[r3,#0x14]             ; S[0x14] (contador de efecto táctil)
0x22e38  cmp r2,#0
0x22e3a  blt 0x22e4a                   ; < 0 → sin cambio
0x22e3c  cmp r2,#9
0x22e3e  bgt 0x22e44
0x22e40  adds r2,#1                    ; 0..9 → ++
0x22e42  b 0x22e48
0x22e44  movs r2,#1 ; rsbs r2,r2,#0    ; > 9 → -1
0x22e48  str r2,[r3,#0x14]             ; S[0x14] = resultado
0x22e4a  bx lr

; initTouchEvent
0x22e50  push {r3,lr}
0x22e52  bl 0x22e30                    ; updateTouchPressCounter()
0x22e56  ldr r3,[pc,#0x10] ; 0x22e58 add r3,pc → eff=0x7932c
0x22e5a  ldr r3,[r3]                   ; S
0x22e5c  ldrb r2,[r3,#0x10]
0x22e5e  cmp r2,#0
0x22e60  bne 0x22e66
0x22e62  movs r2,#1
0x22e64  strb r2,[r3,#0x10]            ; S[0x10] = 1  ← EL ESCRITOR del flag (si estaba 0)
0x22e66  pop {r3,pc}
```

### Semántica — handshake completo de S[0x10] (cierra u354/u365)

- `paintGame2` 0x22ec5 (196 B) llama a initTouchEvent (bl 0x22f62, único caller) — es decir, CADA FRAME de pintado del juego re-arma S[0x10]=1 (si estaba 0) y avanza el contador de efecto S[0x14] (0..9, luego -1).
- `pressTouchEvent` (u365): readyTouchPress exige S[0x10]!=0; si pasa, pressGameTouchEvent (u354) escribe S[0x10]=0 (consume el permiso) y registra la pulsación.
- Resultado: **un press por frame máximo** — handshake productor/consumidor entre el pintado (productor) y el entry JNI del touch (consumidor).
- Consumidor adicional de S[0x14]: `drawTouchEffect` 0x22e6d (88 B) — dibuja el efecto táctil si *(0x793d0→0x106758) != 4 y S[0x14]-1 ≤ 3 (valores 1..4), con decideRunByRandomRate/utilidades de sonido (bl 0x6e990, 0x69230, 0x69736) — trazo grueso, no unidad propia.

### Verificación

- Dump 0x22e30..0x22ec0 (disann); escaneo de patrón ADR al slot 0x7932c sobre .text completo (5 accesores listados).
- dynsym: initTouchEvent (521), updateTouchPressCounter (520); caller único de initTouchEvent = 0x22f62 en paintGame2 (0x22ec5, 196 B).

## §88 u367 — drawItemSelectPopup 0x3221d (192 B): re-trazado insn a insn (función sin mapear, bloque popups)

dynsym: `0003221d 192 FUNC GLOBAL drawItemSelectPopup` (ELF
0x3221c..0x322b8). Pareja DRAW del teclado itemSelectPopupKey u219
(contract_items §2) y del touch u220 (§3). Callers (barrido BL completo
con decodificación J1/J2, 4): handleItemInvenPopup 0x3e4ac @0x3e546,
handleForge 0x41d30 @0x41ed2, gameMenuPaint 0x420b8 @0x42240 y @0x428f2
— los mismos 4 sitios que itemSelectPopupKey.

### Flujo insn-a-insn

1. W = *(0x1ec188) (slot 0x79210, ancho), H = *(0x1ec184) (slot 0x79214,
   alto) — @0x3222e/0x3223a.
2. `drawInvenPopup 0x29b30(W−0x8c, H−0x8c, 0x118, 0x5a)` @0x32240 —
   wrapper de 16 B: sp[0]=0, sp[4]=5, tail `bl drawGameUIBox 0x61670`
   (dynsym 308 B) — caja del popup (0x118×0x5a = 280×90); drawGameUIBox
   toma &x/&y (0x6ccaa) antes de pintar, transform interna no trazada.
3. `cursor = (s8)*(u8*)0x10ea4f` (selectTmpInvenItemIdx, slot 0x79638)
   @0x3224c-5a — el MISMO byte que u219 navega con -3/-4.
4. `drawItemTmpInven 0x31f3c(0, W−0x64, H−0x62, cursor, 0)` @0x3225e —
   el grid (u250 §11.1: arg3/5 = página, 5 items por página; aquí
   arg3 = cursor). sp[0]=0 (flags).
5. `GRP_SetColor 0x69228(0x00add2ed)` @0x32264 — azul claro literal.
6. `GL_DrawString 0x6c414(*(0x797d4), W, H−0x82, 1)` @0x32274 — título:
   el slot 0x797d4 apunta al string fijo **"KEY_STR_184"** @0xb89fc
   (file 0xb79fc; .data 0x7a000 file 0x79000 → delta −0x1000 uniforme).
7. Gate: `tmpItemIdxInven 0x11c948` (char\*, slot 0x796e0) == 0 → out
   @0x3227c-80.
8. Refresco de caché: `*(char\*\*)0x11c948 = *(char\*\*)0x11c93c`
   (tmpItemInvenIdxDptr, slot 0x79608) @0x32288-8a — patrón idéntico al
   paso 2 de changeWeaponPopupSelect 0x2c92c (contract_inventario §13.1).
9. `idx = (s8)arr[(s8)cursor]` (ldrb+sxtb @0x3228e-94); idx < 0 → out
   (bmi 0x322b6) — sin info si el cursor no apunta a entry válida.
10. `rec = arg0 + idx*0x6a` (muls @0x3229a; stride 0x6a de
    mainItemInven) — arg0 lo trae cada caller por slot GOT:
    handleItemInvenPopup alterna **equipItemInven 0x11e872** (slot
    0x795c0, lit 0xfffff70c) / **mainItemInven 0x123b4a** (slot 0x792e8,
    lit 0xfffff434) según un flag `(s8)==1` @0x3e53a; gameMenuPaint y
    handleForge lo cargan por slot (@0x428f0 `ldr r0,[r3,r5]`,
    @0x41ed0 `ldr r0,[r3,r1]`).
11. `(s16)rec[0] < 0` (ldrsh @0x322a2) → out @0x322a6 — record vacío.
12. `drawItemSimpleInfo 0x2e0ec(rec, W−0x8c, H−0x34, 0)` @0x322b2
    (dynsym 2300 B) — panel de info del item seleccionado.

### Semántica

- Caja + grid + título se dibujan SIEMPRE; la info del item solo si hay
  lista tmp cargada (0x11c948 != 0 tras refresco desde 0x11c93c), el
  cursor apunta a entry válida (>= 0) y el record tiene id (s16) >= 0.
- El refresco de caché 0x11c948 ← 0x11c93c en el DRAW explica el gate de
  u219: key y draw comparten la misma fuente de verdad (la lista tmp).
- Título KEY_STR_184 con GL_DrawString anclado a (W, H−0x82): el string
  es literal fijo de .data, no dinámico.

### Verificación

- Dump 0x3221c..0x322dc + 0x29b30..0x29b40 (disann); bytes crudos de
  literals; slots .got resueltos con init: 0x79210→0x1ec188, 0x79214→
  0x1ec184, 0x79638→0x10ea4f, 0x796e0→0x11c948, 0x79608→0x11c93c,
  0x797d4→0xb89fc. dynsym de los 5 callees: drawInvenPopup (16 B),
  drawItemTmpInven (736 B), GRP_SetColor (8 B), GL_DrawString (224 B),
  drawItemSimpleInfo (2300 B); drawGameUIBox 0x61670 (308 B).
- Callers: barrido BL completo .text 0x16000..0x77000 → 4 sitios
  listados; r0 de cada caller verificado en dump.

### §88.1 — Añádase (u372, 2026-12-16): cita exacta insn-a-insn de la caché de §88

Cierre del punto que BRAVO dejó sin re-verificar en el cross u367
(14:26Z, buzón): el refresh de caché 0x11c948 <- 0x11c93c, con
direcciones exactas (verificadas byte-level, delta .text = 0):

- Gate: `ldr r3,[pc,#0x58]` lit 0xfffff82c @0x32278 → slot .got
  0x796E0 (init .data @file 0x786e0 = 48c91100 → **0x11c948**,
  tmpItemIdxInven); `ldr r2,[r4,r3]` @0x3227a; `ldr r3,[r2]` @0x3227c;
  `cmp r3,#0` @0x3227e; beq → epilogo @0x32280 (==0 → out).
- Carga del valor fuente: `ldr r3,[pc,#0x54]` lit 0xfffff754 @0x32282
  → slot .got 0x79608 (init @file 0x78608 = 3cc91100 → **0x11c93c**,
  tmpItemInvenIdxDptr); `ldr r3,[r4,r3]` @0x32286; **`ldr r3,[r3]`
  @0x32288 (bytes 1b68)** = valor *(0x11c93c).
- **REFRESH: `str r3,[r2]` @0x3228a (bytes 1360, encoding 0x6013)** →
  *(0x11c948) = *(0x11c93c) — patrón §13.1 exacto.
- Después: cursor via sp[0x14] (slot 0x79638, lit 0xfffff784 @0x32244),
  (s8) @0x3228e, idx=(s8)arr[cursor] @0x32290-94 (bmi out), rec =
  arg0 + (s8)idx*0x6a @0x32298-9e, (s16)rec[0]<0 → out @0x322a4-a6,
  drawItemSimpleInfo 0x2e0ec @0x322b2 con (W-0x8c, H-0x34, 0).

## §89 u368 — getSkillObject 0x6b88c (44 B): re-trazado insn a insn (última función dynsym sin mapear de .text)

dynsym: `0006b88d 44 FUNC GLOBAL _Z14getSkillObjectv` (C++
getSkillObject(), ELF 0x6b88c..0x6b8b8). Última función con dynsym de
.text sin fila (las otras 2 restantes eran getItemIdInShop — ya
1:1+golden en matriz — y connect_nonb, zona red omitida).

### Flujo insn-a-insn

- `base = *(0x79e38 → 0x1e8b04)` (m_stSkillObject; pool ya documentado
  en contract_combate u168: 50 records × 0x5c B, +0 = -1 libre) — lit
  0xe5a4 @0x6b8b4, add pc @0x6b890.
- Bucle de búsqueda first-fit (r2 = idx 0..0x31, 50 records):
  `r0 = *(int*)(base + idx*0x5c)`; si `r0 < 0` (record libre):
  `*(int*)(base + idx*0x5c) = idx` (str r2 @0x6b8a0 — marca OCUPADO
  escribiendo el índice del record en su primera word) y
  `return base + idx*0x5c` @0x6b8a2-4. Si no, idx++ (adds r3,#0x5c
  @0x6b8a8) hasta 0x32; agotado → `return 0` @0x6b8ae.

### Semántica

- Allocador del pool de skill objects: convención +0 = índice (>= 0,
  ocupado) vs < 0 (libre) — coincide con la marca -1 de initSkillObject
  0x6b838 (dynsym 84 B, 1:1+golden en matriz) y el release de u168.
- El valor escrito NO es 0: es el índice propio del record — identity
  embebida, presumiblemente para campos back-reference.
- Caller único (barrido BL .text completo): `createSkillObject
  0x6b8b9` (dynsym 112 B) @0x6b8c2 — getSkillObject es su paso de
  asignación; NULL → camino de fallo @0x6b8c8-91c.

### Verificación

- Dump 0x6b88c..0x6b8b8 (disann; OJO: la entrada real es 0x6b88c —
  ldr r3,[pc,#0x24] — el dump empezado en 0x6b88e pierde la 1ª insn);
  lit crudo @0x6b8b4 = 0xe5a4 → slot 0x79e38, init 0x1e8b04 ✓ (coincide
  con la tabla de globals de contract_combate).
- Callers: barrido BL completo .text 0x16000..0x77000 → único
  0x6b8c2 en createSkillObject.

## §90 u369 — showHideObject 0x45e29: PENDIENTE de §81 (u359) CERRADO — export puro, no hay tabla de eventos

u359 documentó showHideObject 0x45e29 (232 B) sin callers bl y dejó
PENDIENTE la "llamada indirecta (tabla de eventos)". Cierre por triple
barrido exhaustivo (u369):

1. Barrido BL completo .text 0x16000..0x77000 (decodificación J1/J2):
   0 llamadas a 0x45e28/0x45e29.
2. Barrido de words de 32 bits sobre el FICHERO COMPLETO buscando
   0x45e28/0x45e29: única aparición = su PROPIA entrada dynsym
   (st_value @file 0x5548, dentro de .dynsym 0x114..0x9da4) — `1347:
   00045e29 232 FUNC GLOBAL DEFAULT 7 showHideObject`. Cero referencias
   en .data/.rodata/.got: no hay JNINativeMethod ni tabla de handlers
   que la contenga.
3. Barrido ADR (add rd, pc, imm8, encoding 0xA000-0xA7FF) sobre .text
   completo con targets 0x45e20..0x45e30: 0 hits.

Conclusión: showHideObject es un EXPORT puro de dynsym (invocable por
dlsym desde la capa host/Java); el binario no la llama por ningún medio
estático. La rejilla de objetos (map+0x32da, stride 0x66) y su
restauración quedan documentadas en §81; la vía de invocación real es
externa a la librería. PENDIENTE cerrado sin cambios de código.

## §91 u370 — PENDIENTE de §82 (u360) CERRADO: heroCharSet 0x11c4f2 es OBJECT dynsym y stripItemInven 0x5f875 la LEE con el layout exacto

u360 documentó setHeroCharSetNumber 0x46cf5 construyendo 15 records de
8 B en OUT = *(0x79974 → 0x11c4f2) y dejó PENDIENTE la base IMPAR
("o el runtime la re-apunta, o el juego opera así"). Cierre (u370):

1. **El objeto tiene nombre y tamaño en dynsym**: `1375: 0011c4f2 120
   OBJECT GLOBAL DEFAULT 16 heroCharSet` — 120 B = 15 × 8 EXACTOS. La
   base 0x11c4f2 es la real del binario (alineada a 2, no a 4; los
   accesos de u360 son strh/strb compatibles). No hay re-apuntado: el
   barrido de words del fichero solo encuentra 0x11c4f2 en su st_value
   (file 0x5708) y en el slot .got 0x79974 (file 0x78974) — el ÚNICO
   puente hacia .text.
2. **Lector nuevo localizado** (barrido ldr-lit de 0xfffffac0 → slot
   0x79974 sobre .text completo): 2 accesores — setHeroCharSetNumber
   (u360) y **stripItemInven 0x5f875** @0x5f95a-f7e:
   `idx = getCharSetType 0x5b19c(unit)` (dynsym 412 B; idx < 0 → skip
   @0x5f958); `rec = heroCharSet + idx*8` (lsls #3 @0x5f95c); luego
   `changeHead 0x59864(unit, (s8)rec[+2])` @0x5f96a,
   `changeBody 0x597e4(unit, (s16)rec[+4])` @0x5f974,
   `changeSetAnim 0x59804(unit, (s16)rec[+0])` @0x5f97e (dynsym 32 B
   cada uno), `getCurrentWeaponType 0x5b339` @0x5f982 y
   `*(u8*)(slot 0x799a4) = r0` @0x5f98a.
3. El orden de lectura (setAnim +0 s16, head +2 s8, body +4 s16)
   CONFIRMA el layout que u360 escribió (OUT[+0]=T6, OUT[+2]=(u8)T5,
   OUT[+4]=imgIdx) — productor y consumidor casan campo a campo.

PENDIENTE cerrado sin cambios de código. Los 3 records escritos por
setHeroCharSetNumber son el estado que stripItemInven restaura al
quitar el arma del héroe (ciclo wear/strip coherente).

## §92 u371 — PENDIENTE de §72 (u351) CERRADO: sitios de REGISTRO del campo (counts 0x111818 / ptrs 0x11181c) — alta=addNewUnit 0x46df9, baja=removeUnitFromGroup 0x47d79, reset=initGamePlaying 0x536c9, restore=loadData 0x4d9b1

u351 (§72) dejó PENDIENTE localizar quién ESCRIBE counts[] y los
punteros. Método: barrido ldr-lit de los slots .got 0x794c4 (counts,
19 accesos) y 0x79318 (ptrs, 134 accesos) sobre .text completo,
enclosing function por dynsym bisect; los 4 escritores son dynsym.

### El pool de unidades (insumo del alta)

- **getUnitFromPool 0x46dc1** (56 B, dynsym 1389) — allocador first-fit:
  base = *(slot 0x7935c → 0x1119fc; init .data @file 0x7835c =
  fc191100); 40 records de stride 0x1E0 (avance del scan r2 += 0xE1 +
  0xFF = 0x1E0 @0x46de4-e8); busy flag u8 @rec+0xD8 (@0x46dcc);
  scan i=0..0x27, el primer slot con flag==0 se marca 1 (@0x46de0) y se
  retorna; agotado → 0 (@0x46dee).
- **returnUnitToPool 0x46d65** (92 B, dynsym 392): 12 limpiadores con
  r0=rec — 0x58f81, 0x58fd9, 0x58f29, 0x59031, 0x59085, 0x59141,
  0x59195, 0x591e9, 0x5923d, 0x59781, 0x590d9, 0x58cd9 — y cierre
  *(u32*)(slot 0x79458) = 0 (@0x46db6). Su cuerpo NO toca el busy flag
  +0xD8 (la reutilización depende de los limpiadores o de
  initGamePlaying).

### ALTA — addNewUnit 0x46df9 (192 B, dynsym 669): ÚNICO escritor incremental

```
0x46dfe  bl 0x46dc0            ; rec = getUnitFromPool(); 0 → out @0x46ea4
0x46e0a  strh r5,[r3]          ; *(u16*)(rec+0xA6) = groupId (arg1)
0x46e12  add r3,pc             ; eff slot 0x794c4 → 0x111818 (counts)
0x46e14  ldr r3,[r3]           ; M counts
0x46e1a  add r2,pc             ; eff slot 0x79318 → 0x11181c (ptrs)
0x46e1c  ldr r2,[r2]           ; M ptrs
0x46e18  ldrb r1,[r3,r5]       ; r1 = counts[g]
0x46e16  muls r0,r5,#0x28      ; g*0x28 ENTRADAS (= 0xA0 B/grupo: casa con u351)
0x46e22  adds r0,r0,r7         ; + counts[g]
0x46e24  lsls r0,r0,#2         ; *4 B
0x46e28  str r4,[r0,r2]        ; ptrs[g*0x28 + counts[g]] = rec   ← REGISTRO
0x46e2a  strb r1(+1),[r3,r5]   ; counts[g]++                     ← REGISTRO
```

Dispatch de init por grupo: g==0 → 0x5975d(rec,typeId) + 0x5fda9(rec,g);
g==1 → 0x596f5(rec,typeId) + 0x5fda9 + 0x5b44d(rec) [r0∈{0,1} →
rec+0xC9=9, *(u32*)(rec+0xCC)=5; r0==1 → *(slot 0x79b84→0x11e730)=rec,
*(u16*)(slot 0x79b88→0x11e732)=0x1E; luego rec+0xD9=0]; g==2 →
0x59725(rec,typeId); otro g → sin init. Siempre retorna rec.

### BAJA — removeUnitFromGroup 0x47d79 (104 B, dynsym 1434): firma (g, idx, freeFlag)

- freeFlag != 0 (@0x47d82): returnUnitToPool(ptrs[g*0x28+idx])
  (@0x47d94; misma aritmética g*0x28+idx, lsls #2).
- Compactación SIEMPRE (@0x47da4-0x47dce): count = (s8)counts[g]
  (ldrb+sext @0x47da6-aa); shift-left de ptrs[g*0x28+idx .. count-2] ←
  +1 (bucle 0x47db2-dc8, comparación (s8) sign-extendida); counts[g] =
  count-1 (strb @0x47dce).
- Nota ABI: `pop {r0,r1,r2,r4,r5,r6,r7,pc}` (@0x47dd0) — retorno
  clobberiza r0-r2 con basura de pila (sin valor de retorno utilizable).

### RESET — initGamePlaying 0x536c9 (1082 B, dynsym 447), site +0x73 = 0x5373c

- @0x5373c-0x53748: counts[0] = counts[1] = counts[2] = 0 (3× strb
  sobre *(slot 0x794c4)) — SOLO los 3 grupos del registro.
- @0x5372a-0x5373a: recicla el pool completo — bucle i=0..0x27:
  returnUnitToPool(poolBase + i*0x1E0) (lsls #4 / subs / lsls #5 =
  ×0x1E0; poolBase = *(slot 0x7935c), MISMO slot que getUnitFromPool).
- No se observa zero del array ptrs en la ventana trazada: counts=0
  deja los punteros viejos inalcanzables (mismo patrón que u351, que
  solo zeroa counts).
- Adyacente: 17 bytes a 1 en *(slot 0x795a4→0x11c4e1) (@0x5370e-d4);
  2 bytes a 0 @0x795a8 (@0x5371c-e); *(u32*)(slot 0x793e8)=0 (@0x53724);
  *(u16*)(slot 0x79424)=0 (@0x5374e); bucle u16 0x14E B alternando
  0 / -1 sobre slots 0x7949c/0x79670 (@0x5375c-e).

### RESTORE — loadData 0x4d9b1 (1672 B, dynsym 1576), @0x4da18-0x4da26

- Slot counts: `ldr r3,[pc,#0x2b4]` lit 0xfffff610 @0x4da18 → slot
  0x794c4; `ldr r3,[r5,r3]` @0x4da1a (r5 = base .got); **counts[0] = 1**
  (`strb r4=1,[r3]` @0x4da1c; r4=1 de movs @0x4da0c).
- `bl 0x46dc0` getUnitFromPool @0x4da1e; slot ptrs: lit 0xfffff464
  @0x4da22 → slot 0x79318, `ldr r7,[r5,r3]` @0x4da24; **ptrs[0] = rec**
  (`str r0,[r7]` @0x4da26). Grupo 0 = el héroe del save.
- Verificación byte-level (delta .text = 0, file == vaddr): 0x4da1c =
  1c70 (strb r4,[r3]), 0x4da26 = 3860 (str r0,[r7]), lits 0x4bad/0x4bac
  → 0x4dcd0/0x4dcd4 ✓ (0xfffff610/0xfffff464).

### ALTA EN MASA — spawnMyUnit 0x5b899 (508 B, dynsym 565): usa addNewUnit, no toca counts/ptrs directo

- Gates: (s8)*(slot 0x7958c→0x7d808) >= 0 (@0x5b8a8-b4, si no → out
  0x5ba70); (s16)*(slot 0x7989c→0x11bbf4) <= 0 (@0x5b8bc-c4).
- r5 = ptrs[0] (ldr [0x11181c] @0x5b8aa); exige *(r5+0x24) >=
  getBladeDataValue 0x5809d(id, 8) (@0x5b8f6-fe) — el coste en el
  campo +0x24 del héroe.
- Despawn (@0x5b916-0x5b95e, hacia abajo j = counts0-1..1, índice 0 =
  héroe NO se toca): setDamagePrint 0x466c1(8, (s16)*(rec+0x92),
  (s16)((u16)*(rec+0x94)+0x28)) + deleteUnit 0x4911d(0, (s8)rec[0]).
- Coste: *(r5+0x24) -= bladeVal8 (@0x5b960-6a).
- Spawn (@0x5b97e-0x5ba60): N = (s8)getBladeDataValue(id, 1); type =
  (u16) field+2 de la tabla *(slot 0x795bc→0x100418)[id] (stride 10);
  por unidad: rec = addNewUnit(type, 0) (0 → skip); resetOurUnitStat
  0x5ad1b(rec, (s16)bladeVal9); x/y = cPtO 0x60d11((s16)*(r5+0x92))
  ×2; dropUnit 0x238cd(*(slot 0x79548→0x110af0), x, y, (s8)rec[0], 0);
  setUnitStatus 0x58df1(rec, 0); bl 0x67b51((s16)*(rec+0x92),
  (s16)*(rec+0x94), 1, 0); stats getBladeDataValue(id,k): k=5 →
  +0x20,+0x1C; k=3 → +0x40,+0x38; k=7 → (u8)+0x83; k=4 → (u16)+0x70;
  k=6 → +0x18 y +0x14 = 6*6; k=0 → (u16)+0x1D8 y +0x1DA.
- Cierre (@0x5ba62-0x5ba6e): *(u16*)(*(slot 0x79898→0x7d806)) = 0x12C y
  *(u16*)(*(slot 0x7989c→0x11bbf4)) = 0x12C (300) — el gate de entrada
  exigía <= 0: cooldown de 300 tras el spawn.

### Contrato completo del registro de campo (cierre del PENDIENTE de §72)

| Operación | Función | Efecto sobre counts/ptrs |
|---|---|---|
| ALTA (1 unidad) | addNewUnit 0x46df9 | ptrs[g*0x28+counts[g]]=rec; counts[g]++ |
| ALTA (masa, grupo 0) | spawnMyUnit 0x5b899 | vía addNewUnit ×N; despawn previo de índices 1..counts0-1 |
| BAJA | removeUnitFromGroup 0x47d79 | shift-left desde idx; counts[g]-- |
| RESET | initGamePlaying 0x536c9 (+0x73) | counts[0..2]=0 + pool ×40 returnUnitToPool |
| RESET (parcial) | clearFieldAllUnit 0x47a55 (u351) | counts[g]=0 por grupo (flag querk grupo 0) |
| RESTORE | loadData 0x4d9b1 (stores @+0x6b/+0x75) | counts[0]=1; ptrs[0]=getUnitFromPool() |

Lectores (134 accesos al slot ptrs): searchAndSetEnemyTarget,
questEmoticonCheck, getRewardFromTarget, updateGrenade,
updateGamePlaying ×3, goBackTownHero, setSkillAllAffectedBuff,
setSummonBuff, hitSwordAttack, updateEnemyUnitCommon,
updateOurLeader+0x209, checkMoreFieldSpawn, removeUnitFromGroup,
spawnMyUnit, clearFieldAllUnit, 0x60bbc (§u354/u357).

PENDIENTE de §72/u351 CERRADO sin cambios de código: el correlato del
port (grupos gestionados por npc_register_occ/zh_load_map, §69) sigue
válido — la estructura binaria (3×40 slots, stride 0xA0 B) ya está
reflejada y el contrato de alta/baja no añade estado nuevo que portear.
Fricción de la unidad: dumps previos de spawnMyUnit/removeUnitFromGroup
salieron garbled por arrancar en `entry` en vez de `entry-1`; re-hechos
con la convención.
### §92.1 — Añádase (u377, 2026-12-16): censo de callers de addNewUnit 0x46df9

Barrido BL/BLX por patrón (decodificador validado 5 BL + 2 BLX): **22
callers en 12 funciones dynsym** — runCutScene+0x1b6, loadMap+0x43c y
+0x512, runResult+0xf3a y +0x1062, setGameStatusGameMenu+0x222,
selectHeroTouch+0xbe, selectWeaponKey+0x96, spawnMonster+0x6c,
setNewUnitAndItem+0x6, checkMoreFieldSpawn+0x254/+0x272/+0x374/+0x3a6,
updateGamePlaying+0x38a, spawnMyUnit+0xea (la alta en masa de §92) y
createEventBoss+0x22..+0x68 (×6, un boss por slot). addNewUnit es la
PUERTA de alta única: ningún caller escribe counts/ptrs directamente
además de loadData (restore) e initGamePlaying (reset).

### §92.2 — Añádase (u378, 2026-12-16): censo de callers de la baja y de la alta en masa

- **removeUnitFromGroup 0x47d79: 1 caller** — deleteGroupUnit+0x62
  (bl @0x490ea). Toda la baja del registro pasa por deleteGroupUnit →
  removeUnitFromGroup (y la limpieza masiva por clearFieldAllUnit /
  initGamePlaying, §72/§92).
- **spawnMyUnit 0x5b899: 1 caller** — paintGame+0x16 (bl @0x230fa). El
  respawn del grupo 0 se dispara desde el pintado del juego.

### §92.3 — Añádase (u379, 2026-12-16): deleteGroupUnit 0x49089 y el gate de paintGame

- **deleteGroupUnit 0x49089** (148 B, dynsym): bucle sobre el grupo g
  (arg0) del registro (base = *(slot 0x79318), stride 0x28 entradas):
  rec = ptrs[g*0x28+j]; si `(s16)*(rec+2) == arg1` (id buscado) →
  x/y = cPtO((s16)(rec+0x92)) y cPtO((s16)(rec+0x94)),
  0x23599(*(slot 0x79420), x, y, (s8)rec[0]) (drop/efecto en su
  posición) y **removeUnitFromGroup(g, j, 1)** @0x490ea (freeFlag=1 →
  returnUnitToPool). La baja unitaria con drop completo.
- **paintGame 0x230e5** (32 B, dynsym): gate one-shot — byte global via
  slot 0x79450 (lit 0x56360 @0x230ea + add pc): si != 0 → se pone a 0 y
  `bl spawnMyUnit` @0x230fa. El respawn del grupo 0 se CONSUME una vez
  por pintada (nadie más re-dispara mientras el flag esté a 0).


### §92.4 — Añádase (u380, 2026-12-16): cierre de la cadena de baja — callers de deleteGroupUnit, identidad de 0x23599 y slot 0x79420

- **Callers de deleteGroupUnit 0x49089: 2** (barrido BL/BLX por patrón,
  decodificador validado) — **runCutScene+0x1f4** (bl @0x254bc) y
  **runResult+0xf02** (bl @0x271ee). La baja unitaria con drop se dispara
  desde la cutscene y desde la pantalla de resultados; ningún otro sitio
  del binario llama a deleteGroupUnit.
- **Identidad de 0x23599**: entrada dynsym n.º 583 —
  `00023599 56 FUNC GLOBAL DEFAULT 7 removeUnitPosition`. El "drop" de
  §92.3 es una llamada directa a **removeUnitPosition** (56 B, exportada),
  args (slot, x, y, tipo): elimina la posición/unidad del mapa en (x,y).
  Cadenas de la baja completas: runCutScene/runResult → deleteGroupUnit
  0x49089 → {removeUnitPosition 0x23599; removeUnitFromGroup 0x47d79 →
  returnUnitFromPool 0x46d65}.
- **Slot 0x79420**: NO es estado de juego — es una **entrada de .got**
  (sección .got @0x791ec) cuyo valor inicial @0x79420 = **0x116508**,
  puntero a RAM en .bss (cero-init en carga). El primer arg de
  removeUnitPosition es, pues, un puntero global a zona bss (estado vivo,
  no file-init). Corrige la lectura de §92.3 donde "slot 0x79420" podía
  entenderse como slot de datos.

### §92.5 — Añádase (u381, 2026-12-16): removeUnitPosition 0x23599 trazado insn a insn + censo de callers

- **removeUnitPosition 0x23599** (56 B, dynsym 583, exportada). Firma
  `(slot, x, y, tipo)` — r0=slot (el puntero bss pasado por deleteGroupUnit
  desde la .got 0x79420 → 0x116508), r1=x, r2=y, r3=tipo. Flujo:
  1. `w = (s8)*(slot+0x5155)` (lit @0x235c4); `if (x >= w) return`;
  2. `h = (s8)*(slot+0x5156)` (lit @0x235c8); `if (y >= h) return`;
  3. `cell = slot + x*0x33 + y + 0x4728` (stride de fila 0x33=51, lit
     0x4728 @0x235cc) → rejilla 51×51 de bytes con dims (w,h) en
     +0x5155/+0x5156 (layout: 51*51=2601=0xA2D → 0x4728+0xA2D+4=0x5155,
     dims justo tras la 2.ª rejilla);
  4. `if ((s8)*(cell+4) == tipo) *(cell+4) = 0xFF` — limpia la celda de
     ocupación (byte +4, 2.ª rejilla paralela @+0x472C) SOLO si el tipo
     coincide; 0xFF = celda vacía. Si no coincide, no toca nada.
- **Censo de callers: 13** (barrido BL/BLX por patrón) — pushFootStep+0x84,
  runCutScene+0x11e, runResult+0xfe, deleteGroupUnit+0x58 (la baja de
  §92.3/§92.4), deleteUnit+0x6e, unitWarMove+0x194 y +0x378,
  updateUnitMovingForward+0x92, moveMap+0x11a y +0x40a, moveMapP+0x3c,
  deletePet+0x34, updateBossUnit+0x154. removeUnitPosition es la limpiadora
  de ocupación de celda del mapa: la invocan las muertes/bajas (delete*),
  los movimientos (unitWarMove, updateUnitMovingForward, moveMap*) y la
  huella (pushFootStep).
- Verificación doble: halfwords de progreso y destino del bl de
  deleteGroupUnit+0x58 confirmados por capstone en §92.4; literales
  0x5155/0x5156/0x4728 leídos de los pools @0x235c4/c8/cc.

### §92.6 — Añádase (u382, 2026-12-16): deleteUnit 0x4911d (200 B, dynsym 1188) trazado insn a insn — la baja POR ID

- **deleteUnit 0x4911d**, firma `(g, id)` (r0=g byte, r1=id→ip). Baja por
  id del registro de campo, sobre los MISMOS slots de §92 (resolves
  pc-relative verificados): counts via GOT 0x794c4 (lit 0x3039c
  @0x491d8 + pc @0x49124), ptrs via GOT 0x79318 (lit 0x301d4 @0x491dc +
  pc @0x49140), mapa via GOT 0x79420 (lit 0x3029a @0x491e0 + pc
  @0x49182 → 0x116508, §92.4).
- Flujo: `n = (s8)counts[g]`; loop j en 0..n-1 sobre `rec = ptrs[g*40+j]`
  (stride fila 0xA0): si `(s8)rec[0] == id` (match por PRIMERA ocurrencia,
  salta a epílogo tras remover):
  1. `x = (s16)rec[+0x92]` → `cPtO` (bl 0x60d10 @0x49158; cPtO 0x60d11,
     14 B, dynsym 623); `y = (s16)rec[+0x94]` → `cPtO` (bl @0x49174);
  2. `removeUnitPosition(mapa, cPtO(x), cPtO(y), (s8)rec[0])`
     (bl 0x23598 @0x4918a) — limpia la celda de ocupación (§92.5);
  3. `returnUnitToPool(rec)` (bl 0x46d64 @0x49190; 0x46d65, 92 B,
     dynsym 392) — SIN freeFlag: deleteUnit siempre libera al pool;
  4. compacta la fila shift-left (`row[k]=row[k+1]` para k=j..n-2) y
     `counts[g]--` (strb @0x491c2).
- Contraste con la baja de §92.3: deleteGroupUnit 0x49089 busca por
  `(s16)rec[+2]` (id de slot) y delega en removeUnitFromGroup
  (freeFlag=1); deleteUnit 0x4911d busca por `(s8)rec[0]` (tipo) y
  libera inline. Dos claves de baja distintas sobre el mismo registro.
- Verificación doble capstone: 4/4 bl (0x60d10 ×2, 0x23598, 0x46d64) y
  3/3 resolves pc-relative (0x794c4/0x79318/0x79420).

### §92.7 — Añádase (u383, 2026-12-16): cPtO 0x60d11 trazado insn a insn + censo

- **cPtO 0x60d11** (14 B, dynsym 623, exportada): `cPtO(v) =
  (s16)(__aeabi_idiv(v, 0x12))` — push {r3,lr}; `movs r1,#0x12`;
  `blx 0x6e9b8` (__aeabi_idiv, dynsym 12 / __divsi3 220 B);
  `sxth r0` (lsls #16 + asrs #16); pop. Conversión coordenada pixel →
  tile: división entera por 18 con signo. Cero estado.
- **Censo de callers: 182** (barrido BL/BLX por patrón) — pares
  (x,y) en todas las rutas del campo: movimiento (moveMap ×22,
  moveMapP/Sword, moveFieldUnitToTarget ×18, unitWarMove ×30,
  updateUnitMovingForward ×6, updateGamePlaying), altas/bajas
  (deleteGroupUnit+0x32/+0x42, deleteUnit+0x3c/+0x58 de §92.3/§92.6,
  deletePet, spawnMyUnit+0x106/+0x114, spawnMonster, setAllUnitPosition ×8,
  setDropItem*), combate (ACTION_ATTACK_commonAct, updateEnemyUnitCommon,
  updateBossUnit, getWallDirection) y consultas (searchUnitByPos,
  checkGatePos, checkNpcBox, checkDropObjOk, dropValidCheck, pushFootStep,
  drawNPCName, flyMeToTheMoon, runCutScene, runResult, checkAndDo).
  Las direcciones citadas arriba son muestra representativa; el barrido
  completo de los 182 sites es reproducible con el decodificador
  BL/BLX validado (5 BL + 2 BLX) sobre .text con target 0x60d10.
- Con §92.5+§92.6 queda cerrada la cadena espacial de la baja:
  rec(+0x92/+0x94) → cPtO (/18) → removeUnitPosition (celda 51×51).

### §92.8 — Añádase (u384, 2026-12-16): setAllUnitPosition 0x474a1 (320 B, dynsym 678) trazado — la ALTA espacial masiva, contra parte de §92.5/§92.6

- **setAllUnitPosition 0x474a1**, firma `(mapa)` — r0 = puntero al mapa
  (el mismo slot de §92.4/§92.5). Re-coloca TODOS los registros del campo
  en la rejilla de ocupación, leyendo counts/ptrs de los MISMOS slots de
  §92 (r4 = *(GOT ptrs 0x79318), r6 = *(GOT counts 0x794c4); resolves
  pc-relative verificados: lit 0x3200e @0x475d4 + pc @0x474b2 → 0x794c4).
- Flujo:
  1. **Grupo 2** (fila r4+0x140, j = 0..counts[2]-1): para cada rec →
     `setUnitMapObjPosition(mapa, cPtO((s16)rec[+0x92]), cPtO((s16)rec[+0x94]), (s8)rec[0], 1)`
     (bl 0x235d0 @0x474ee; **setUnitMapObjPosition 0x235d1**, 84 B,
     dynsym 584 — la ESCRITORA de celda, contra parte exacta de
     removeUnitPosition: bounds + celda = x*0x33+y+0x4728, byte +4 = tipo).
  2. **Grupo 1** (fila r4+0xA0, j = 0..counts[1]-1): idéntico
     (bl 0x235d0 @0x4753e).
  3. **Héroe (grupo 0 = ptrs[0])**: `bl checkGatePos 0x47364 @0x4754e`
     (checkGatePos 0x47365, 316 B, dynsym 1404 — resultado DESCARTADO,
     llamada por efectos laterales); luego si `(s16)rec[+0x92] >= 0` →
     `dropUnit(mapa, cPtO(x), cPtO(y), (s8)rec[0], 1)` (bl 0x238cc
     @0x4759e; **dropUnit 0x238cd**, 592 B, dynsym 590); si x < 0 →
     coordenadas de RESERVA = centro del mapa:
     `dropUnit(mapa, (s8)mapa[0x5155]>>1, (s8)mapa[0x5156]>>1, rec[0], 1)`
     (lits 0x5155/0x5156 @0x475d8/dc — mismas dims de §92.5). Tras el
     drop: `putEvent(mapa, 2, 0, cPtO(x), cPtO(y))` (bl 0x245dc @0x475c6;
     **putEvent 0x245dd**, 100 B, dynsym 629).
- **Censo de callers: 3** — runCutScene+0x53a (bl @0x25802),
  updateGamePlaying+0xfc (bl @0x55814), createEventBoss+0xc8
  (bl @0x5c014). La reconstrucción completa de la rejilla de ocupación se
  dispara al (re)entrar en campo (cutscene, frame de juego, spawn de boss).
- Cadena espacial COMPLETA del campo: ALTA=setAllUnitPosition →
  setUnitMapObjPosition/dropUnit/putEvent; BAJA=deleteGroupUnit/
  deleteUnit → removeUnitPosition; conversión cPtO (/18) común. Layout de
  la rejilla (0x4728 + x*0x33 + y, dims @0x5155/56, tipo @celda+4) es el
  mismo en las 4 funciones.

### §92.9 — Añádase (u385, 2026-12-16): setUnitMapObjPosition 0x235d1 (84 B, dynsym 584) trazado insn a insn — precisión sobre §92.8

- Firma `(mapa, x, y, tipo, flag)` — 5.º arg en stack ([sp+0x10]; el `1`
  que setAllUnitPosition apila en @0x474e6/0x47536/0x4757c). Flujo:
  1. `w = (s8)mapa[0x5155]` (lit @0x23618); `if (x >= w) return 0`;
  2. `h = (s8)mapa[0x5156]` (lit @0x2361c); `if (y >= h) return 0`;
  3. **si flag == 0**: exige celda VACÍA — `cell = mapa + x*0x33 + y +
     0x4728`; `if ((s8)cell[4] != 0xFF) return 0` (ldrb+adds #1+bne
     @0x235f8-0x23600). Con flag != 0 (como en setAllUnitPosition) la
     escritura es FORZADA, sobrescribe lo que haya;
  4. escribe `cell[4] = (u8)tipo` (strb r3,[r2,#4] @0x23610) y
     `return 1`.
- Mismo layout exacto que removeUnitPosition §92.5 (celda x*0x33+y+0x4728,
  byte +4, dims @0x5155/56, 0xFF=vacía) — pareja de escritura/borrado
  confirmada insn a insn. CORRECCIÓN menor a §92.8: la llamada de
  setAllUnitPosition usa flag=1 (forzada), no consulta el estado previo.
- Verificación doble: literales 0x5155/0x5156/0x4728 en pools
  @0x23618/0x2361c/0x23620; strides y offsets idénticos a §92.5.

### §92.10 — Añádase (u386, 2026-12-16): putEvent 0x245dd (100 B, dynsym 629) trazado insn a insn — anillo de eventos del mapa

- Firma `(mapa, ev, a2, x, y)` — r0=mapa, r1=ev, r2=a2, r3=x, 5.º arg en
  stack = y ([sp+0x10]; setAllUnitPosition apila y' @0x475be). Flujo:
  1. contador de anillo `u32 @mapa+0x5370` (lit 0x5370 @0x24624):
     `++`; si `> 0x27` (39) → wrap a 0 (str @0x245ee) — 40 slots;
  2. slot = `mapa + idx*0xC + 0x5470` (stride 0xC, lit 0x5470 @0x24628);
     stores u16 EXACTOS (todos `strh reg,[base+k,#6]`, es decir en
     mapa+0x5476 + k): +0x5476=ev (r1), +0x5478=a2 (r2), +0x547A=a2>>8
     (asrs #8 @0x24608), +0x547C=x (r3), +0x547E=y (r5), +0x5480=y>>8
     (asrs #8 @0x2461a). Región total: mapa+0x5470..0x5670 (40×0xC).
- En la llamada de setAllUnitPosition (§92.8): putEvent(mapa, 2, 0,
  cPtO(x), cPtO(y)) → evento tipo 2 en la posición tile del héroe.
- **Censo de callers: 39** (barrido BL/BLX por patrón) — productores de
  eventos de campo: gamePlayingPaint ×8, updateGamePlaying ×5, unitWarMove
  ×3, updateBossUnit ×2, checkAndDo ×2, normalHitUnit ×2, skillHitUnit ×2,
  gameMenuPaint ×3, y single: checkRunCutScene, updateEventPlayTime,
  dialogTouch, dialogKeyPressed, setEventPopup, drawWarStat, updateDrawWar,
  getRewardFromTarget, ACTION_ATTACK_commonAct, updateEnemyUnitCommon,
  updateOurLeader, checkMoreFieldSpawn, setAllUnitPosition+0x126.
- La cadena espacial del campo queda totalmente trazada: §92.5 (baja
  celda) + §92.6 (baja registro por id) + §92.8 (alta masiva) + §92.9
  (escritora de celda) + §92.10 (eventos) — todas sobre el mismo bloque
  de estado del mapa (rejilla 0x4728, dims 0x5155/56, contador 0x5370,
  eventos 0x5470).

### §92.11 — Añádase (u387, 2026-12-16): checkGatePos 0x47365 (316 B, dynsym 1404) — trazo a nivel de flujo (cabo suelto de §92.8)

- Llamada desde setAllUnitPosition @0x4754e con r0 = ptrs[0] (héroe),
  resultado DESCARTADO. Resolves pc-relative verificados: mapa via GOT
  0x79420 (lit 0x3209c @0x47488 + pc @0x47380), ptrs via GOT 0x79318
  (lit 0x31f74 @0x4748c + pc @0x473a0), tabla estática de gates en
  .rodata @0x7785C (lit 0x304d0 @0x47484 + pc @0x4736c, +0x1c; 7 words
  copiados a stack @0x47374-0x4737c), segunda tabla via GOT 0x7999C
  (lit 0x325ce @0x47490 + pc @0x473ca).
- Flujo verificado: x = cPtO((s16)rec[+0x92]) (bl @0x47388), y =
  cPtO((s16)rec[+0x94]) (bl @0x47396); `bl checkPositionMoveO 0x23728
  @0x473b8` (mapa, x, y, rec[0], 1; **checkPositionMoveO 0x23729**, 232 B,
  dynsym 588 — misma familia de posiciones del mapa que
  set/removeUnitMapObjPosition). Si retorna 0, O si la celda u16
  `mapa + (x*0x33+y+0x196C)*2 + 2` (rejilla u16 paralela, stride de fila
  0x66, lit 0x196c @0x47494) == 0xC8 (200) → recorre la tabla de gates
  copiada al stack (ldm r5!,{r2} @0x473ec, índices ×2 sobre tabla de
  bytes, offsets s8 + delta) comparando contra (x,y); si la celda != 0xC8
  → salida @0x47480.
- Lectura: checkGatePos = detector de "héroe sobre gate" para el frame de
  reposicionamiento; en setAllUnitPosition se invoca por efectos
  laterales (el retorno no se usa). **PENDIENTE anotado**: trazo
  insn-a-insn del cuerpo del bucle de gates (0x473ec..0x4747f) y de
  checkPositionMoveO 0x23729 (232 B) — no bloqueante para §92.

### §92.12 — Añádase (u388, 2026-12-16): checkPositionMoveO 0x23729 (232 B, dynsym 588) trazado insn a insn — CIERRA el PENDIENTE de §92.11

- Firma `(mapa, x, y, tipo, flag)` (flag byte en [sp+0x28], leído
  @0x23730). Flujo:
  1. `if (y < 0 || x < 0) return 0` (@0x23734/0x23738);
  2. bounds contra dims de §92.5: `x >= (s8)mapa[0x5155] → return flag`
     (lit 0x5155 @0x23800), `y >= (s8)mapa[0x5156] → return flag`
     (lit 0x5156 @0x23804);
  3. `occ = (s8)cell[4]` con cell = mapa + x*0x33 + y + 0x4728 (lit
     0x4728 @0x23808) @0x2375e;
  4. r5 = *(GOT) con resolve 0x2376c + 0x55bf0 = **0x7935C = base del
     pool de unidades (§92: 0x1119fc)** (lit 0x55bf0 @0x2380c);
  5. si occ NO es 0x7F ni negativo: usa `tipo` como ÍNDICE de pool —
     rec = pool + tipo*0x1E0 (stride 0x1E0 de §92; r3*15<<5
     @0x23778-0x2377c) + 0xA4; si `(s16)rec[+2] == 1` (unidad viva) exige
     INTERIOR estricto: x>0, y>0, x<w-1, y<h-1 (si falla → return 0 /
     flag);
  6. si `(s8)(pool + tipo*0x1E0)[0x12] == 6` (@0x237b0, byte +0x12 del
     record) → salta la comprobación de celda; si no: byte
     `mapa + x*0x33 + y + 0xD` (@0x237c4, SIN offset 0x4728 — 2.ª rejilla
     de bytes, debe ser 0);
  7. veredicto por celda de ocupación @0x237d0-0x237f8: occ == 0xFF
     (vacía) → return 1; occ == tipo (la celda es SUYA) → return 1;
     occ == 0x7F → return 0; otro ocupante: rec2 = pool + occ*0x1E0 +
     0xA4; si `(s16)rec2[+2] == 2` → return 0; si no →
     `return flag ? 1 : 0` (sbcs @0x237f6).
- En setAllUnitPosition (flag=1) y checkGatePos (flag=1): las celdas
  ocupadas por unidad en estado != 2 se permiten. Las tres rejillas del
  mapa quedan censadas: ocupación u8 @+0x4728 (byte +4), auxiliar u8
  @+0xD (byte directo, debe ser 0), u16 @+0x32D8 (marca 0xC8, §92.11) —
  dims comunes (s8)@0x5155/0x5156, stride fila 0x33.

### §92.13 — Añádase (u389, 2026-12-16): dropUnit 0x238cd (592 B, dynsym 590) — trazo de flujo con llamadas clave verificadas

- Firma `(mapa, x, y, tipo, flag)` (flag byte @sp+0x58). Flujo:
  1. rec = pool + tipo*0x1E0 — resolve 0x238e2 + 0x55a7a (lit @0x23b18) =
     **0x7935C (base pool, §92)** @0x238d8-0x238e6; guardado @sp+0x2C;
  2. si flag != 0 → `bl setUnitStatus 0x58df0 @0x238f4` (rec, 0;
     **setUnitStatus 0x58df1**, 220 B, dynsym 369) — reset de estado;
  3. `bl checkPositionMoveO 0x23728 @0x23904` (mapa, x, y, tipo,
     **flag=0** — estricto, §92.12). Si pasa:
     `bl setUnitObjPosition 0x58d94 @0x23912` (rec, x, y; 30 B,
     dynsym 591) + `bl setUnitMapObjPosition 0x235d0 @0x239b0` (mapa, x,
     y, tipo, 0) → **return 1**;
  4. si NO pasa: búsqueda en ventana adyacente — dos bucles espejo
     (0x2396e.. y 0x239d8.., unidos por b @0x23b10) que prueban
     candidatos (offset ±[sp+0x18] sobre y y sobre x, bounds u16 y±1 /
     x±1 preparados @0x23922-0x23944): por candidato,
     `bl checkPositionMoveO @0x2398c` (flag=0); al primero que pasa →
     `bl setUnitObjPosition @0x239a0` + `bl setUnitMapObjPosition
     @0x239b0` → return 1. Agotada la ventana → **return 0**
     (movs r0,#0 @0x23b12).
- Es decir: dropUnit intenta colocar la unidad del pool (índice=tipo) en
  (x,y); si está bloqueada, busca la celda libre más próxima en la
  ventana 3×3 y la coloca ahí; setUnitMapObjPosition con flag=0 solo
  escribe si la celda está vacía (§92.9) — coherente. En
  setAllUnitPosition (§92.8) el flag=1 apilado es el arg de
  setUnitStatus (reset), no el de las celdas.
- Nivel: llamadas, resolves y veredictos verificados con cites; los dos
  bucles espejo trazados a nivel de flujo (sin insn-a-insn completo de
  0x23922..0x23b10) — suficiente para el contrato de alta; PENDIENTE
  fino anotado si se necesita el orden exacto de la ventana.

### §92.14 — Añádase (u390, 2026-12-16): searchUnitByPos 0x49221 (76 B, dynsym 1444) trazado insn a insn — consulta lineal del pool

- Firma `(x, y)` → devuelve el RECORD del pool en la tile o 0. Flujo:
  r3 = *(GOT @0x4922c+0x30130 lit @0x49268 = **0x7935C, base pool**);
  r5 = pool + 0x92 (campo x del rec 0). Loop i = 0..0x27 (40 slots):
  `if (cPtO((s16)*rec_x) == x && cPtO((s16)*rec_y) == y) → return
  pool + i*0x1E0` (r4*15<<5 @0x4925a-0x49260; bls cPtO @0x49238/0x49244);
  avance r5 += 0xE1+0xFF = **0x1E0** (stride de §92 confirmado aquí
  también) @0x4924c/0x49250. Agotado → movs r0,#0 @0x49256.
- Búsqueda lineal SIN orden (primer match por posición); completa la
  familia de consultas espaciales junto a checkGatePos/checkPositionMoveO
  (§92.11/§92.12) — todas sobre el pool 0x7935C/0x1119fc y la conversión
  cPtO (/18).

### §92.15 — Añádase (u391, 2026-12-16): setUnitObjPosition 0x58d95 (30 B) + cOtP 0x60d05 (12 B) trazados — la inversa de cPtO

- **cOtP 0x60d05** (12 B, dynsym 379, exportada): `cOtP(t) =
  (s16)(t*0x12 + 9)` (muls #0x12 @0x60d06, adds #9 @0x60d08, sxth).
  Inversa EXACTA de cPtO (§92.7): pixel = tile*18 + 9 (centro de tile);
  ida y vuelta: cPtO(cOtP(t)) = t (para t >= 0), cPtO(p) = p/18.
- **setUnitObjPosition 0x58d95** (30 B, dynsym 591): `(rec, x, y)` →
  `rec[+0x92] = (s16)cOtP(x)` (strh @0x58da4) y `rec[+0x94] =
  (s16)cOtP(y)` (strh @0x58dae) — escribe coords PIXEL en el record
  (los campos +0x92/+0x94 que deleteUnit/deleteGroupUnit/setAllUnitPosition
  convierten de vuelta con cPtO). bls cOtP @0x58d9c/0x58da8.
- Simetría cerrada del contrato espacial: rec guarda pixels (cOtP), el
  mapa/juego consulta tiles (cPtO). Con §92.4-§92.15 el subsistema de
  posiciones del campo está trazado al 100% a nivel de contrato
  (13 funciones dynsym + 3 rejillas + anillo de eventos).

### §92.16 — Añádase (u392, 2026-12-16): auto-auditoría consolidada §92.4-§92.15 — 18/18 CONFORME

Re-lectura byte-level con capstone de 18 citas representativas del bloque
§92.4-§92.15 (bls, stores y strides citados): 0x254bc/0x271ee (callers de
deleteGroupUnit), 0x235be-0x235c0 (limpia 0xFF removeUnitPosition),
0x4918a/0x49190 (cadena deleteUnit), 0x60d12 (cPtO /0x12), 0x474ee/
0x4753e/0x475c6 (setAllUnitPosition), 0x23610 (escritor de celda),
0x245e4-0x245f0 (contador anillo wrap >0x27), 0x473b8/0x23904/0x239b0
(checkPositionMoveO ×3), 0x237c4 (rejilla aux +0xD), 0x4924c (stride
0x1E0 searchUnitByPos), 0x58da4 (strh rec+0x92), 0x60d06 (cOtP *0x12+9).
**18/18 CONFORME, 0 divergencias** (primera pasada reportó 6 falsos
positivos por formato del separador en el comparador; normalizado).

## §93 u393 — setUnitStatus 0x58df1 (220 B, dynsym 369) trazado insn a insn — máquina de estados del record de unidad

- Firma `(rec, status)`. Campos del record que toca: status byte
  **+0x96**, contador u16 **+0xAC**, campo u32 **+0x14**, aux byte
  **+0xC9**, espejo byte **+0xCA**, timer u32 **+0xCC**, destino u32
  **+0xD0**.
- Flujo: `old = (s8)rec[+0x96]`; si `old != status` → `rec[+0xAC] = 0`
  (strh @0x58e06); `rec[+0x96] = (u8)status` @0x58e08. Switch:
  - **status ∈ {4, 0xB}** (@0x58e20): `bl isHeroUnit 0x58d49 @0x58e22`
    (32 B, dynsym 667); si es héroe → `*(u8*)(*(GOT 0x793A0)) = 0`
    (GOT → 0x110A0D, flag global de héroe; strb @0x58e32). Re-lee
    status: si `== 4 && (s8)rec[+0x12] == 0xA` →
    `bl decideRunByRandomRate 0x6bb81(0x5A) @0x58e4c` (84 B, dynsym 1639;
    prob. 90); si retorna != 0 → `rec[+0x14] = 0` @0x58e56.
  - **status == 5** (@0x58e5a): si `(s16)rec[+0xAC] != 0` → fuera; aux =
    (s8)rec[+0xC9]; si aux == 2 o == 4 → fuera; `rec[+0xCA] = aux`
    (guarda) @0x58e7c; `*(u32*)(rec+0xD0) = *(u32*)(rec+0xCC)` (copia
    timer) @0x58e80-0x58e84. Si `aux <= 7`: máscara `1 << aux`:
    bit ∈ 0xB9 (bits 0,1,3,4,5,7) → `rec[+0xC9] = 4` y
    `rec[+0xCC] = 0xFFFFFF` (@0x58ea4/0x58eaa); bit ∈ 0x6 (bits 1,2) →
    `rec[+0xC9] = 2` y `rec[+0xCC] = 0xA` (@0x58e9c/0x58ea0+0x58eaa);
    resto → fuera.
  - **status == 0x2D (45)** (@0x58eae): si `rec[+0xCC] == 0xFFFFFF` →
    `rec[+0xC9] = 0` (fin de estado largo) @0x58ebe.
  - **default** → epílogo @0x58ec0.
- Uso en la cadena de alta (§92.13): dropUnit llama setUnitStatus(rec, 0)
  para reset cuando flag != 0 — por la tabla, status 0 va al default
  (solo escribe +0x96 y limpia +0xAC si cambió).
- Verificación doble: bls 0x58d49/0x6bb81 y GOT 0x793A0 → 0x110A0D
  verificados; lit 0xFFFFFF @0x58ec8; dynsym 667/1639.

### §93.1 — Añádase (u394, 2026-12-16): isHeroUnit 0x58d49 (32 B, dynsym 667) trazado + censo

- `isHeroUnit(rec) = ((s8)rec[0] == (s8)(*ptrs)[0])` — compara el tipo
  del record contra el tipo del HÉROE (ptrs[0], grupo 0 de §92): GOT
  resolve 0x58d50 + 0x205c8 (lit @0x58d64) = **0x79318 (slot ptrs)**,
  `ldr r3,[r3]; ldrb r3,[r3]` @0x58d4e-0x58d56. Comparación con idiom
  `subs + rsbs + adcs` @0x58d5c-0x58d60 → return 1/0. Sin estado.
- **Censo de callers: 22** — runCutScene ×2, normalHitUnit ×4,
  skillHitUnit ×3, updateMovingToEnemyPos, updateChaseEnemyPos,
  updateGolemCanonPos, attackEnemyUsingSkill, useSkill ×2,
  setSkillAffectedBuff, setSkillBuff, getPlusAbilityByBuf,
  setUnitStatus+0x32 (§93), moveMap+0x30, getSetNameDefineIdx, levelUp.
  Criterio de "héroe" transversal del juego = tipo == ptrs[0][0].

### §93.2 — Añádase (u395, 2026-12-16): levelUp 0x5fca5 (164 B, dynsym 1943) trazado insn a insn

- Solo héroe: `bl isHeroUnit @0x5fca8`; si no → fuera. Tope:
  `(s16)rec[+0x90] > 0xC7` (199) → fuera (cap nivel 200) @0x5fcba.
- EXP: `rec[+0x88] -= rec[+0x8C]` (u32; si < 0 → 0) @0x5fca-0x5fcd2;
  `rec[+0x90] = newLvl = lvl+1` (strh @0x5fcde).
- EXP requerida siguiente (str @rec+0x8C @0x5fd18):
  - newLvl <= 20: `newLvl * (9*(newLvl+1) + 11)` (lsls #3 + adds + adds
    #0xB + muls @0x5fcee-0x5fcf4);
  - 21..29: `(newLvl>>1) * newLvl * (newLvl+1)` (@0x5fcf8-0x5fd02);
  - >= 30: `(s16)(newLvl*(newLvl+1) / 3) + 0xFA0` (__aeabi_idiv ÷3
    @0x5fd08 + adds 0xFA0 @0x5fd16; cPtO-family idiv GOT 0x6e9b8).
- Puntos: `rec[+0xC0] += 2` @0x5fd24, `rec[+0xC4] += 1` @0x5fd2a.
- `bl resetMyStat 0x5d175 @0x5fd2c` (**resetMyStat 0x5d175, 9984 B,
  dynsym 756** — recalcula stats del héroe).
- Refresh: `rec[+0x1C] = rec[+0x20]` y `rec[+0x24] = rec[+0x28]`
  (actuales = nuevos máximos) @0x5fd30-0x5fd38.
- Global: `*(u16*)(*(GOT 0x79A88 → 0x10FEE2)) = 0x12` @0x5fd3e-0x5fd40
  (u16 global ← 18; exacto, semántica de display no inferida).

### §93.3 — Añádase (u396, 2026-12-16): censo de callers de setUnitStatus 0x58df1 — 78 sites, única escritora del byte +0x96

- **78 callers** (barrido BL/BLX por patrón) en 42 funciones: combate
  (normalHitUnit ×6, skillHitUnit ×5, updateEnemyUnitCommon ×5,
  updateBossUnit ×6, hitSwordAttack, ACTION_ATTACK_commonAct,
  updateMissile, updateEnemyParty, updateOurUnit ×3, unitWarMove ×3,
  updateOurLeader ×2, updateCombo, searchSwordUnitAttack, useSkill,
  setBladeSkillEffect, spawnMyUnit, spawnMonster, destroyMonster,
  updateGamePlaying, checkMoreFieldSpawn ×2, gamePlayingPaint ×2,
  getRewardFromTarget), input (fieldKeyPressed, virtualPadTouch,
  virtualPad4iPadTouch, gamePlayingPressTouch ×2, gemShopTouch,
  gameMenuPaint ×3), ciclo de escena (runCutScene ×4, runResult ×2,
  drawCutScene, handleReadData ×2, setGamePlayStatus, freePig/CashDungeon,
  goBackTownHero ×2, pushFootStep ×2, dropUnit §92.13, resetCardEffect,
  setBaseWeaponEffect, resetGrenade, handleGameOverUseItem).
- setUnitStatus es la ÚNICA escritora del byte de estado +0x96 vía esta
  puerta central (78 sites); ningún caller escribe +0x96 directamente
  según el contrato §93 (escrituras directas quedan PENDIENTES de censo
  byte-pattern si el COORD lo pide). Lista completa arriba; reproducible
  con el decodificador validado target 0x58df0.

## §94 u397 — setGamePlayStatus 0x22851 (52 B, dynsym 370) trazado insn a insn — estado global de juego

- Firma `(status)`. Flujo: `*(u32*)(*(GOT 0x793D0 → 0x106758)) = status`
  (str @0x2285a; puntero global al estado de juego en .data) y
  `*(u8*)(*(GOT 0x793D4 → 0x10EA41)) = 0x19` (strb @0x22862; byte global
  ← 25). Si `status == 4` (entrar a jugar): `bl setUnitStatus 0x58df0
  @0x22872` con r0 = `ptrs[0]` (héroe, GOT 0x79318 de §92) y r1 = 0 —
  reset del estado del héroe al cambiar a juego.
- Resolves pc-relative con regla CONFIRMADA: `add rX, pc` usa pc =
  insn+4 SIN enmascarar bit1 (0x2285a+0x56b76 = 0x793D0 alineado ✓; mismo
  criterio ya usado en §92.8 para 0x474b6+0x3200e = 0x794c4). Las GOTs
  0x793D0/0x793D4 son slots nuevos (no de §92): estado global de juego
  en 0x106758 (u32) y byte 0x10EA41.
- Nota: función contigua 0x22885 (máquina mayor con bls a 0x60399,
  initGamePlaying 0x536c9, setGamePlayStatus(2), 0x4a8c5) quedó vista en
  el dump — PENDIENTE anotado para bloque de flujo de partida.

### §94.1 — Añádase (u398, 2026-12-16): setLoadType 0x22885 (176 B, dynsym 445) trazado a nivel de flujo — CIERRA el PENDIENTE de §94

- Firma `(type)`, type 0..3 (u8; > 3 → `setGamePlayStatus(3)` y fuera
  @0x22914). Flujo común: byte @*(GOT 0x793D8) = 0, `*(GOT 0x793CC) ←
  type` (str @0x22896). Saltos por tabla `__gnu_thumb1_case_uqi`
  (bl @0x2289c) según type:
  - **casos 0/1** (0x228ac y 0x228d4): byte @*(GOT 0x793E0) = 1 →
    `bl freeOpenImgs 0x60399` (52 B, dynsym 446) →
    `bl initGamePlaying 0x536c9` (§92) → rama 1 añade
    `bl clearFieldAllUnit 0x47a55(1)` (100 B, dynsym 448) +
    `bl clearAllUiEffects 0x4b4b5` (28 B, dynsym 449) +
    `bl freeObject 0x47331` (52 B, dynsym 450) → `setGamePlayStatus(2)`
    → `bl setGameStatusGamePlaying 0x4a8c5(0)` (364 B, dynsym 371) →
    rama 2 añade `bl setGameReadyStatus 0x479e1(1)` (16 B, dynsym 451) y
    byte @*(GOT 0x793E4) = 1.
  - **caso 2** (0x2290c): byte @*(GOT 0x793DC) = 6 →
    `setGamePlayStatus(3)`.
- Lectura: setLoadType = arranque de partida por tipo (0..3): limpia
  imgs/unidades/efectos/objetos, initGamePlaying, y pasa a estado 2
  (carga) o 3. Bytes de tipo en *(0x793CC/D8/DC/E0/E4). Los GOT offsets
  se resuelven contra r4 = 0x79EB4 con desplazamientos negativos
  (0xfffff5xx): 0x793CC/D8/DC/E0/E4.

### §94.2 — Añádase (u399, 2026-12-16): setGameStatusGamePlaying 0x4a8c5 (364 B, dynsym 371) — tabla de casos exacta + trazo de flujo

- Dispatcher del estado "jugando" con `__gnu_thumb1_case_uqi` (bl
  @0x4a8f4, arg u8 0..0xC). Tabla cruda @0x4a8F8..0x4A904 (13 bytes,
  target = fin_tabla + byte, &~1) — EXTRAÍDA EXACTA:
  case 0→0x4A922, 1→0x4A90E, 2→0x4A974, 3/4/6/7/8/9→0x4A90C, 5→0x4A944,
  10→0x4A93E, 11→0x4A94E, 12→0x4A966.
- Entrada: lee dos bytes de estado previos vía r4 = 0x79EB4 (base de la
  ventana de GOTs negativos; resolve 0x4a8d0 + 0x2f5e4 lit @0x4a9e4):
  offsets 0xfffff4c0/0xfffff4c4 → GOTs **0x79374/0x79378**; si el
  1.º es 0 o 2 fuerza r5=1 @0x4a8e0. Escribe el nuevo estado en el
  primer byte (strb @0x4a906) y salta por tabla.
- Casos (nivel de flujo): comparten el patrón "escribir N bytes globales
  vía GOTs 0x793xx/0x796xx/0x79Axx y salir" — case 1
  (@0x4a90c): byte=1, byte @*(GOT 0x79368, offset 0xfffff4b4) = 8,
  byte @*(0x793E0) = 0, u32 @*(0x79A10) = 1, byte @*(0x79698) = 0,
  `bl 0x6c279` → fin; case 0 (@0x4a922) variante con otros valores;
  case 10 (@0x4a93e) variante con byte = 0. Cases 2/5/11/12
  (@0x4a974/0x4a944/0x4a94e/0x4a966) — PENDIENTE fino: insn-a-insn por
  caso (no bloqueante: la puerta setLoadType→setGamePlayStatus ya cubre
  el flujo de partida de §94.1).
- Mismo mecanismo de ventana GOT negativa que §94.1 (r4=0x79EB4).

### §94.3 — Añádase (u400, 2026-12-16): setGameReadyStatus 0x479e1 (16 B) + freeObject 0x47331 (52 B) trazados insn a insn

- **setGameReadyStatus 0x479e1** (16 B, dynsym 451): setter de 1 byte —
  `*(u8*)(*(GOT 0x799B0 → 0x1101E0)) = arg` (resolve 0x479e6+0x31fca
  lit @0x479ec). Global "ready" en 0x1101E0.
- **freeObject 0x47331** (52 B, dynsym 450): libera la tabla de objetos
  del mapa — base = *(GOT 0x79478 → **0x110F08**) (resolve
  0x4733a+0x3213e lit @0x4735c); loop i = 0..0x90 (**145 objetos**,
  stride **0x10 B**): `if (*(u32*)(obj + i*0x10 + 4) != 0) → bl
  freeImageGameObject 0x45e15` (20 B, dynsym 1346) @0x47344; al final
  `*(u32*)(*(GOT 0x79458 → 0x10670C)) = 0` (resolve
  0x47356+0x32102 lit @0x47360) — el MISMO slot que returnUnitToPool
  limpia (§92: "*(slot 0x79458)=0"), corroborando que 0x10670C es el
  contador/puntero compartido de slots activos.
- Layout tabla de objetos: 145 × 16 B en 0x110F08, campo +4 = handle
  vivo. freeObject es el barrido de limpieza llamado por setLoadType
  (§94.1).

### §94.4 — Añádase (u401, 2026-12-16): familia de limpieza trazada — freeImageGameObject 0x45e15 (20 B), freeOpenImgs 0x60399 (52 B), clearAllUiEffects 0x4b4b5 (28 B), clearFieldAllUnit 0x47a55 (100 B)

- **freeImageGameObject 0x45e15** (20 B, dynsym 1346): si
  `*(u32*)(obj+4) != 0` → `bl GL_DestroyTexture 0x6cc85` (A-V23) y
  `obj[+4] = 0`. PRECISA §94.3: el campo +4 de la tabla de objetos
  (0x110F08, 145×0x10) es un HANDLE DE TEXTURA GL, no un handle genérico.
- **freeOpenImgs 0x60399** (52 B, dynsym 446): base = *(GOT 0x79664 →
  0x11C798) (resolve 0x603a4+0x192c0 lit @0x603c4); loop 8 punteros
  (step 4, hasta 0x1C): si *p != 0 → GL_DestroyTexture + *p = 0; al
  final `*(u32*)(*(GOT 0x79458 → 0x10670C)) = 0` (resolve
  0x603c0+0x19098 lit @0x603c8) — 2.º escritor del slot compartido
  0x10670C (además de freeObject §94.3 y returnUnitToPool §92).
- **clearAllUiEffects 0x4b4b5** (28 B, dynsym 449): secuencia fija de 5:
  `bl initDamagePrint 0x46b81` (32 B, dynsym 1369) →
  `bl clearMissile 0x4b495` (32 B, dynsym 1508) →
  `bl setShake(0,0) 0x48125` (48 B, dynsym 676) →
  `bl releaseAll 0x66b81` (el de BRAVO B-F1) →
  `bl releaseAllSkillObjects 0x6b929` (76 B, dynsym 1511).
- **clearFieldAllUnit 0x47a55** (100 B, dynsym 448): `flag = (arg >= 1)`
  (sbcs @0x47a5a). Para g = 0..2 sobre ptrs/counts de §92 (GOTs
  0x79318/0x794C4, fila stride 0xA0): **grupos 1 y 2 SIEMPRE**; grupo 0
  (héroe) SOLO si flag: por j en 0..counts[g]-1 →
  `bl returnUnitToPool 0x46d65(ptrs[g*40+j])` @0x47a7a, luego
  `counts[g] = 0` (strb @0x47a96). Final: `*(u32*)(*(GOT 0x79984 →
  0x110020)) = 0` (resolve 0x47aa8+0x31edc lit @0x47ab4).
- El set de limpieza de setLoadType (§94.1) queda al 100% trazado:
  freeOpenImgs (texturas abiertas), initGamePlaying (§92),
  clearFieldAllUnit (registro de campo), clearAllUiEffects (5 limpiadoras
  UI/efectos), freeObject (objetos/texturas del mapa).

### §94.5 — Añádase (u402, 2026-12-16): checkAndDo 0x4ea19 (304 B, dynsym 1602) trazado insn a insn — intento de acción del héroe

- `rec = ptrs[0]` (héroe; GOT 0x79318, resolve 0x4ea24+0x2a8f4);
  tabla de direcciones = *(GOT 0x79490) (lit 0x2aa68 @0x4eb2c, resolve
  0x4ea28); r7 = 0 (retorno por defecto).
- Flujo: x=cPtO((s16)rec[+0x92]), y=cPtO((s16)rec[+0x94]) (bls
  @0x4ea34/0x4ea42); `dir = (s8)rec[+0x97]`; deltas de tabla 2 bytes/
  entrada — dx = (s8)tabla[dir*2] (@0x4ea5c; capstone confirma lsls #1
  en AMBOS reads, 0x4ea5a y 0x4ea82), dy = (s8)tabla[dir*2+1]
  (@0x4ea86); destino tx = tile_x + dx, ty = tile_y + dy con bounds
  (>= 0 y < (s8)mapa[0x5155]/[0x5156], fails → return 0);
- `bl handleLootDropItem 0x4e9b1 @0x4eaa6` (104 B, dynsym 1601; args =
  pixels rec+0x92/0x94) — si retorna != 0 → return 0 (loot gestionado);
- celda destino (mapa + tx*0x33 + ty + 0x4728, byte +4): si occupant en
  estado 2 → `putEvent(mapa, 1, 1, tx, ty)` @0x4eae8 y return 1; si
  celda Libre (0x7F/0xFF) → lee rejilla u16 de gates (offset 0x196C,
  §92.11): si == 0xFFFF → return 0; si no → `putEvent(mapa, 2, 2, tx,
  ty)` @0x4eb12 y `bl runEvent 0x276e1(mapa) @0x4eb18` (**runEvent
  0x276e1, 60 B, dynsym 767 — el CONSUMIDOR del anillo de eventos de
  §92.10**); return (result >= 1).
- Cierra el ciclo de eventos: productores (39 sites §92.10) → anillo
  @mapa+0x5470 → runEvent 0x276e1 (PENDIENTE fino: su insn-a-insn).

### §94.6 — Añádase (u403, 2026-12-16): runEvent 0x276e1 (60 B, dynsym 767) trazado insn a insn — CIERRA el ciclo de eventos

- Firma `(mapa)`. Doble cursor del anillo de §92.10: **lectura u32
  @mapa+0x536C** (runEvent), **escritura u32 @mapa+0x5370** (putEvent).
- Flujo: r7 = 0; loop: si `read_idx != write_idx` (@0x2770c): read_idx++
  con wrap > 0x27 → 0 (@0x276ec-0x276f6, mismo módulo 40 que putEvent);
  `r0 = bl runEventOneLine 0x275b9(mapa, read_idx)` (296 B, dynsym 766)
  @0x276fe — el despachador del evento en el slot leído; si retorna
  != 0 → r7 = 1. Al vaciarse el anillo → return r7 (1 si algún evento
  tuvo efecto).
- Ciclo de eventos COMPLETO y cerrado: 39 productores (§92.10) →
  putEvent (escritor @0x5370, slots 40×0xC @0x5470) → runEvent (lector
  @0x536C) → runEventOneLine 0x275b9 por slot (PENDIENTE fino: su
  insn-a-insn, 296 B).

### §94.7 — Añádase (u404, 2026-12-16): runEventOneLine 0x275b9 (296 B, dynsym 766) trazado a nivel de flujo con matching exacto

- Firma `(mapa, idx)`. `*(u32)(mapa+0x5374) = 0` (contador de limpiados
  @0x275c0). Slot de evento = mapa + idx*0xC + 0x5470.
- Registro de manejadores: base = *(GOT 0x79494 → **0x106A36**), entries
  stride **0x100 B**, count u32 @**mapa+0x5368**; cada entry tiene 6 s16
  que se comparan EXACTOS con los 6 campos del evento (mismos offsets que
  §92.10): entry[0]==ev(+0x5476), entry[2]==a2(+0x5478),
  entry[4]==a2>>8(+0x547A), entry[6]==x(+0x547C), entry[8]==y(+0x547E),
  entry[0xA]==y>>8(+0x5480). Cualquier mismatch → siguiente entry.
- Match total → `bl checkEvent 0x24891(mapa, i, 1)` (**1200 B**,
  dynsym 633) @0x2765e; si retorna != 0: `*(u16*)(mapa +
  (mapa[0x5374] + 0x29BC)*2) = 0` @0x27672 (limpia u16 en array
  @mapa+0x5378.., índice acumulado) y `mapa[0x5374]++` @0x27674.
- Retorno implícito: r7=1 solo se usa en runEvent (§94.6) vía su propio
  bl; runEventOneLine retorna por pop con r0 sin asignar en el path
  visto — el valor útil es el efecto lateral (limpieza + checkEvent).
- Cadena completa: putEvent (6 campos) ↔ registro de manejadores
  (6 campos, stride 0x100, base 0x106A36) ↔ checkEvent 0x24891 (1200 B —
  PENDIENTE fino: su insn-a-insn).

### §94.8 — Añádase (u405, 2026-12-16): censos de cierre del bloque de flujo — runEvent (4), setGamePlayStatus (110), setLoadType (6)

- **runEvent 0x276e1: 4 callers** — checkAndDo+0x100 (§94.5) y
  updateGamePlaying ×3 (+0x17e/+0x450/+0x48a): el anillo de eventos se
  bombea desde el frame de juego y desde la acción del héroe.
- **setGamePlayStatus 0x22851: 110 callers** — runResult ×14,
  gameMenuPaint ×19, touch/key de todos los menús in-game (skillTree,
  itemInven, equip, shop, forge ×6, miniMap, warpGate, stash, lostMemory,
  select, cashShop, gemShop, powerDungeon, dungeonMenu, loadGame),
  handleReadData ×2, loadData ×2, virtualPad ×8, fieldKeyPressed ×3,
  gamePlayingPaint ×4, updateGamePlaying, goBackTownHero, useItem ×3,
  loadList, loadTempGemFile, shareLoadData, startGameInit, updateLoad ×2,
  freePig/CashDungeonInfo, handleGameOverUseItem, changeInGameMenu,
  drawProcessItem ×2, setLoadType ×3 (§94.1). Es la puerta ÚNICA del
  estado global 0x106758 (§94).
- **setLoadType 0x22885: 6 callers** — drawOddyArtsLogo+0x7c (arranque),
  loadGameTouch+0x82, loadGameKey+0xa4, selectHeroTouch+0x11c,
  selectWeaponKey+0xda, gameMenuPaint+0x2bc. La partida SOLO arranca por
  estos 6 sites (logo, carga de partida, selección de héroe/arma, menú).

### §94.9 — Añádase (u406/A-V26, 2026-12-16): auto-auditoría §93-§94 — 15/15 CONFORME

Re-lectura capstone de 15 citas de §93/§94 (stores de §93, bls
isHeroUnit/decideRunByRandomRate/resetMyStat/setUnitStatus, stores de
§94, loop del anillo §94.6, checkEvent §94.7): 14 verbatim CONFORME +
1 con expectativa mal formada en el comparador (`str r3,[r4,#0?]` vs real
`str r3,[r4,r1]` — coincide con lo documentado, mapa[0x5374]++ con
r1=0x5374). **0 divergencias reales.**

## §95 u407 — startGameInit 0x22935 (204 B, dynsym 456) trazado insn a insn — arranque de la app

- Secuencia (todas las identidades dynsym): `bl setLocaleType 0x1cdb9`
  (108 B) → `bl getLocaleType 0x1cc61` (20 B) → `*(u8*)(*(GOT 0x793E8))
  = locale` @0x22946 → `setDeviceType(3) 0x6c0a1` (16 B) @0x2294a →
  ceros en *(GOT 0x793EC) y *(GOT 0x793F0)+4 (u32 ×3) @0x22954-0x2295c →
  `bl GRP_Init 0x697b5` (424 B, dynsym 458) @0x2295e →
  `*(u32)(*(GOT 0x793F4)) = getVibLevel()` (0x58c7d, 4 B) @0x2296c →
  `*(u32)(*(GOT 0x793F8)) = 0x96` (150) @0x22972 →
  `*(u8*)(*(GOT 0x793FC)) = 1` @0x2297a →
  `setPhoneInfo 0x60199` (2 B) + `initGameNetworkFile 0x6b499` (16 B) +
  `initFunction 0x225b1` (656 B, dynsym 389) + `initSound 0x5888d`
  (188 B) + `loadOption 0x4f0d5` (304 B).
- Menú inicial: `bl setGameStatusGameMenu 0x29ead` (652 B, dynsym 210)
  @0x22998 con r0 = locale (si locale != 1 → r0 = 4); luego
  `setGamePlayStatus(1)` @0x2299e.
- Chequeo de gem-data: `MC_fsIsExist("bladex.png")` @0x229a8 (filename
  literal .rodata @0x7592F — resolve 0x229aa+0x52f85); r4 = *(GOT
  0x79400); si NO existe → `loadGemDataFromFile 0x4d511` (200 B) +
  `loadTempGemFile 0x4d5d9` (144 B), y si el valor leído != *(u32)r4 →
  `*(u32)r4 = r5; saveGemData 0x4cf0d (12 B);
  showGemDataChangeWarning 0x6c0c5` (20 B, dynsym 468); si existe →
  `*(u32)r4 = 0; saveGemData(0)`. ("bladex.png" = marcador de fichero de
  gemas, no imagen: existencia controla la (re)carga.)
- Ventana GOT de §95: r4 = 0x79EB4 (misma base que §94.1/§94.2), offsets
  negativos 0xfffff5xx → GOTs 0x793E8..0x79400.

## §96 u408 — setGameStatusGameMenu 0x29ead (652 B, dynsym 210) trazado insn a insn — despacho por locale del menú inicial

- Prólogo @0x29eac: `push {r0, r1, r2, r4, r5, lr}`; r4 = 0x79EB4 (lit
  0x4FFFC @0x2A0E4 + `add r4, pc` @0x29EB4, pc=0x29EB8) — misma ventana
  GOT que §94.1/§94.2/§95, offsets negativos 0xfffff35c..0xfffff800.
- r3 = r0 (locale) @0x29EB2; `*(u32*)(*(GOT 0x7969C→0x10EDEC)) = locale`
  @0x29EB6-0x29EB8 (global del menú, .bss); `*(u32*)(*(GOT
  0x79660→0x10EDE8)) = 0xFFFFFFFF` @0x29EBC-0x29EC4 (rsbs r2,#0);
  `*(u8*)(*(GOT 0x796A0→0x10EDF0)) = 0xFF` @0x29EC6-0x29ECA.
- Rango: `subs r0, #1` @0x29EBC; `cmp r0, #0x16` @0x29ECC; `bls
  dispatch` — índice de tabla = locale−1 ∈ [0,22]; fuera de rango → pop
  @0x2A0E2.
- Dispatch: `bl __gnu_thumb1_case_uhi 0x6E9A4` (20 B, dynsym 348)
  @0x29ED2. Helper disasemblado completo @0x6E9A4-0x6E9B6: `lsls r0,#1`
  dentro del helper (índice×2) → `ldrh r1,[base+2i]` → `add lr, 2*valor`
  → target = 0x29ED6 + 2×halfword. NO es case_uqi (regla nueva: identificar
  el helper por dynsym antes de aplicar la regla de tabla).
- Tabla de 23 halfwords @0x29ED6..0x2A003, extraída byte a byte exacta
  (0017 0106 001C 0027 0106 0034 004C 0072 0072 0072 0072 0084 0106 0106
  0106 0098 0106 0106 00AC 00C4 00DB 00DB 00F1). Mapa locale→target:
  1→0x29F04, 2→default, 3→0x29F0E, 4→0x29F24, 5→default, 6→0x29F3E,
  7→0x29F6E, 8..11→0x29FBA, 12→0x29FDE, 13..15→default, 16→0x2A006,
  17..18→default, 19→0x2A02E, 20→0x2A05E, 21..22→0x2A08C, 23→0x2A0B8.
  Default = pop @0x2A0E2.
- Locale 1 @0x29F04: r1 = "res/img/open/open_3.png" (.rodata @0x75C43,
  lit 0x4BD35+pc@0x29F0A) → cae al tramo común 0x29F2C: `bl createImage
  0x60280` (8 B, dynsym 580) con r2=0 @0x29F2C; `*(u16*)(*(GOT
  0x79658→0x11C5CA)) = 0` @0x29F30-0x29F36; `bl setLogoStatus 0x28D90`
  (16 B) @0x29F38; exit.
- Locale 3 @0x29F0E: r1 = "res/img/tmp/logo2.png" (.rodata @0x75C71, lit
  0x4BD43+pc@0x29F14) → `bl createImage(r2=1)` @0x29F16; u16 @0x11C5CA=0;
  exit (sin setLogoStatus).
- Locale 4 @0x29F24: r1 = "res/img/tmp/logo2.png" → `bl createImage(r2=0)`
  @0x29F2C; u16=0; setLogoStatus; exit.
- Locale 6 @0x29F3E: `bl setPopupType(0) 0x29E14` (152 B) @0x29F40; `bl
  GRP_SetScaleType(0) 0x6927C` (16 B) @0x29F46; si `*(u8)(*(GOT
  0x79344→0x10673E)) != 0` @0x29F4A-0x29F50 → `bl BGM_StopMusic 0x6C124`
  (16 B) @0x29F54 + `bl play(0,1) 0x58A20` (116 B) @0x29F5C; `*(u8)(*(GOT
  0x7925C→0x10EDF1)) = 0` @0x29F60-0x29F66; `bl setProcessTime 0x61D9C`
  (24 B) @0x29F68; exit.
- Locale 7 @0x29F6E (red): byte @0x10EDF1 = 0; 3 s16 @0x110A22 (GOT
  0x79278) offsets 0/2/4 — si ALGUNO ≥ 0 → byte @0x10EDF1 = 1
  @0x29F7E-0x29F94; byte @0x10EA5E (GOT 0x796A4) = 0 @0x29F96-0x29F9C;
  `bl getStartDataP 0x6B3A0` (12 B) @0x29F9E; si `*(u8)r0 != 0` → exit;
  si no, segundo `bl getStartDataP` @0x29FAA, `*(u8)r0 = 1`
  @0x29FAE-0x29FB0; `bl connectNetwork(0) 0x6B67A` (32 B) @0x29FB4; exit.
- Locales 8..11 @0x29FBA: byte @0x10EDF1 = 0 y byte @0x10EDE0 (GOT
  0x79238) = 0 @0x29FBA-0x29FC6; si locale == 9 (`cmp r3, #9` — r3 =
  locale preservado del prólogo; case_uhi preserva r2/r3) → byte @0x10EDF1
  = `*(u8)(*(GOT 0x7927C→0x110A20))` @0x29FCC-0x29FD2; byte @0x10EA5D
  (GOT 0x796A8) = 1 @0x29FD4-0x29FDA; exit.
- Locale 12 @0x29FDE (caja ranking): r0 = `*(u32)(*(GOT
  0x7920C→0x1EC180)) − 0x118` (0x8C<<1); r1 = `*(u32)(*(GOT
  0x79210→0x1EC188)) − 0x78`; r2=0x118, r3=0xF0; `bl
  setBoxUIInfo 0x28CD0` (36 B) @0x29FF4; `bl getBoxUIInfo 0x28CF4` (12 B)
  @0x29FF8; [sp]=5, r1=0xDC, r2=0x1C → `b 0x2A054`: `bl
  setButtonUIInfoByBoxInfo 0x28D2C` (56 B) @0x2A054 (0xDC, 0x1C, 0xF0,
  [sp]=5); `bl setMyRankingInfo 0x1DD34` (576 B) @0x2A058; exit.
  (0x1EC188 recibe un valor >>1 de GL_SetCurrentBuffer @0x6E212 y un
  valor >>2 en initScreenSize — cadena *arg1 →>1→ 0x1EC19C →>1→
  0x1EC188, ver A-V27 §97.1; 0x1EC180 = word .bss de la misma familia de
  pantalla, sin nombre.)
- Locale 16 @0x2A006: r0 = W−0x67, r1 = H−0x54; setBoxUIInfo(r0, r1,
  0xCF, 0xC2) + getBoxUIInfo @0x2A01A-0x2A01E; [sp]=8, r1=0x93, r2=0x20,
  r3=3 → `b 0x2A0B2`: setButtonUIInfoByBoxInfo(0x93, 0x20, 3, [sp]=8)
  @0x2A0B2; exit.
- Locale 19 @0x2A02E: mismo box (W−0x67, H−0x54, 0xCF, 0xC2); [sp]=7,
  r1=0xC1, r2=0x10, r3=4 → `b 0x2A054`: setButtonUIInfoByBoxInfo(0xC1,
  0x10, 4, [sp]=7) @0x2A054 + setMyRankingInfo @0x2A058; exit.
- Locale 20 @0x2A05E: `bl setSelectIndex(0) 0x28D70` (16 B) @0x2A060;
  mismo box; [sp]=3, r1=0xC1, r2=0xE, r3=7 → `b 0x2A0B2`:
  setButtonUIInfoByBoxInfo(0xC1, 0xE, 7, [sp]=3); exit.
- Locales 21..22 @0x2A08C: mismo box; [sp]=0x25, r1=0xA7, r2=0x34, r3=2 →
  `b 0x2A0B2`: setButtonUIInfoByBoxInfo(0xA7, 0x34, 2, [sp]=0x25); exit.
- Locale 23 @0x2A0B8 (alta de unidad de menú): byte @0x10E998 (GOT
  0x796AC) = 0; byte @0x7D110 (.data, GOT 0x796B0) = 0; `bl
  loadDialogHeadImg 0x4A0B8` (72 B) @0x2A0C6; `bl addNewUnit(0,0)
  0x46DF8` (192 B) @0x2A0CE → r0 = rec; `*(u32)(*(GOT
  0x796B4→0x10EA94)) = rec` @0x2A0D2-0x2A0D6; rec[0xC9] = 0 y rec[0x82] =
  0 @0x2A0D8-0x2A0E0; exit.
- Exit único @0x2A0E2: `pop {r0, r1, r2, r4, r5, pc}`. Pool de literales
  0x2A0E4..0x2A138 (23 palabras).
- Enlace §95: startGameInit llama con r0 = 1 (locale==1) o 4 → solo los
  casos locale 1 (open_3.png) y 4 (logo2.png) son alcanzables desde el
  arranque; el resto de casos los alcanzan otros callers del menú
  (gameMenuPaint etc., §94.8).

## §97 u409 — updateLoad 0x22b91 (380 B, dynsym 489) trazado insn a insn — máquina de estados de carga (loadType 0 y 3)

- Prólogo @0x22B90: `push {r3, r4, r5, r6, r7, lr}`; `bl getLoadType
  0x22840` (16 B) @0x22B92 → r0 = loadType; r4 = 0x79EB4 (lit
  0x57316 @0x22CD0 + `add r4, pc` @0x22B9A, pc=0x22B9E) — misma ventana
  GOT §94-§96; r6 = `*(GOT 0x793D8→0x10674C)` @0x22B9C = puntero al byte
  de fase de carga.
- Switch exterior sobre loadType @0x22B9E-0x22BA8: 0 → 0x22BAA; 3 →
  0x22C6A; cualquier otro → exit 0x22CC8 SIN tocar nada.
- Exit común @0x22CC8-0x22CCE: `ldrb r3, [r6]` → `adds r3, #1` → `strb
  [r6]` — la fase de carga *(u8*)0x10674C se incrementa en CADA llamada
  (tick de la máquina de estados) — y `pop {r3, r4, r5, r6, r7, pc}`.
  Pool de literales 0x22CD0..0x22D08 (15 palabras).
- loadType 0 @0x22BAA: r0 = `(s8)*r6` (fase); `subs r0, #1; cmp r0, #7;
  bls` → dispatch; fuera de rango → exit. Índice = fase−1 ∈ [0,7].
  Dispatch: `bl __gnu_thumb1_case_uqi 0x6E990` (18 B) @0x22BB6; helper
  disasemblado completo @0x6E990-0x6E9A0 (ldrb índice, target = base +
  2×byte, lr = base|1 — regla "fin_tabla" del §94.2 REFINADA: la base es
  el INICIO de tabla, lr apunta ahí, target = inicio + 2×byte). Tabla de
  8 bytes @0x22BBA..0x22BC1 (04 10 36 3B 3E 7E 7B 51), targets = 0x22BBA
  + 2×byte: fase 1→0x22BC2, 2→0x22BDA, 3→0x22C26, 4→0x22C30, 5→0x22C36,
  6→0x22CB6, 7→0x22CB0, 8→0x22C5C.
- Fase 1 @0x22BC2: `bl createTempBuffer(*(GOT 0x7941C→0x1D649C), 0x384)
  0x6E280` (188 B) @0x22BCC (0xE1<<2 = 0x384 = 900); `bl newGameMap(*(GOT
  0x79420→0x116508), ...) 0x23510` (136 B) @0x22BD4 (0x116508 = bss mapa,
  ya visto §92); exit.
- Fase 2 @0x22BDA: `*(u16*)(*(GOT 0x79424→0x110B00)) = 0` @0x22BE0-0x22BE4
  (rsbs r2,#0 → -1 en r2); 3 halfwords -1 en @0x110A22+0/2/4 (GOT
  0x79278 — MISMA tabla de 3 s16 que §96 locale 7) @0x22BE6-0x22BEE;
  `*(u32)(*(GOT 0x79428→0x11094C)) = 0` @0x22BF0-0x22BF6; 4 stores de
  layout: `*(GOT 0x7942C→0x110948) = *(u32)(*(GOT 0x79200→0x1EC18C)) −
  0x64` @0x22BF8-0x22C04; `*(GOT 0x79430→0x110944) = 0x32` @0x22C06-0x22C0E;
  `*(GOT 0x79434→0x110940) = *(u32)(0x1EC18C) − 0x3E` @0x22C0A-0x22C14;
  `*(GOT 0x79438→0x11093C) = *(u32)(*(GOT 0x791F8→0x1EC190)) − 0x64`
  @0x22C16-0x22C22 (0x1EC18C/0x1EC190 = familia SCR* de pantalla según
  u-BM5.28 de BRAVO); exit.
- Fase 3 @0x22C26: `bl loadOption 0x4F0D4` @0x22C26 + `bl loadList
  0x49ACC` (364 B) @0x22C2A; exit.
- Fase 4 @0x22C30: `bl loadBaseImg 0x60288` (204 B) @0x22C30; exit.
- Fase 5 @0x22C36: bucle 40× (r5 = 0..0x27): r4 = `*(GOT
  0x7935C→0x1119FC) + r5*0x1E0` ((r5<<4)−r5)<<5 verificado @0x22C3C-0x22C42
  — pool de unidades stride 0x1E0 (coherente §92.14); `bl newGameUnit(r4,
  (s8)r5) 0x58C80` (88 B) @0x22C4A; `bl returnUnitToPool(r4, 0) 0x46D64`
  (92 B) @0x22C52; exit al agotar.
- Fase 6 @0x22CB6: `bl loadOpenImgs 0x60354` (68 B) @0x22CB6; exit.
- Fase 7 @0x22CB0: `bl initGamePlaying(1) 0x536C8` (1082 B) @0x22CB0; exit.
- Fase 8 @0x22C5C: `bl setGameStatusGameMenu(6) 0x29EAC` @0x22C5E + `bl
  setGamePlayStatus(1) 0x22850` @0x22C64; exit.
- loadType 3 @0x22C6A: r0 = `(s8)*r6`; `subs #1; cmp #5; bhi exit` →
  índice = fase−1 ∈ [0,5]. Dispatch: `bl case_uqi` @0x22C74; tabla de 6
  bytes @0x22C78..0x22C7D (03 0E 17 1C 1F 22), targets = 0x22C78 + 2×byte:
  fase 1→0x22C7E, 2→0x22C94, 3→0x22CA6, 4→0x22CB0, 5→0x22CB6, 6→0x22CBC.
- Fase 1 @0x22C7E: `bl freeAllEffectImages 0x66E84` (56 B) @0x22C7E; r0 =
  `*(u32)(*(GOT 0x79318→0x11181C))` @0x22C82-0x22C86; `bl
  initUnitAllBuffInfo 0x569A0` (22 B) @0x22C88; `bl clearFieldAllUnit(1)
  0x47A54` (100 B, §94.4) @0x22C8E; exit.
- Fase 2 @0x22C94: `bl resetCutSceneAlphaEffect 0x466A4` (28 B) @0x22C94;
  `bl checkAndRemoveWarUnitToTarget 0x47088` (56 B) @0x22C98; `bl
  clearMapTile(*(GOT 0x79420→0x116508)) 0x23300` (88 B) @0x22CA0; exit.
- Fase 3 @0x22CA6: `bl freeObject(1) 0x47330` (52 B, §94.3) @0x22CA6; `bl
  freeGamePlayingImgs 0x606B8` (28 B) @0x22CAA; exit.
- Fase 4 @0x22CB0: `bl initGamePlaying(1) 0x536C8` (1082 B) @0x22CB0; exit.
- Fase 5 @0x22CB6: `bl loadOpenImgs 0x60354` (68 B) @0x22CB6; exit.
- Fase 6 @0x22CBC: `bl setGamePlayStatus(1) 0x22850` @0x22CBE; `bl
  setGameStatusGameMenu(6) 0x29EAC` @0x22CC4 (orden INVERSA a la de
  loadType 0 fase 8 — verificado en el dump); exit.
- Enlace §94.1: setLoadType escribe el loadType que esta máquina consume
  por getLoadType; la fase avanza 1 por llamada a updateLoad (tick), y el
  progreso real de carga ocurre fase a fase. Caller de updateLoad en el
  bucle de juego (gameMenuPaint/loadGame*, §94.8).

### §97.1 — A-V27 (u410, 2026-12-16): cross de u-BM5.28 de BRAVO — targets de stores desplazados

Método de BRAVO VERIFICADO contra el ELF (asrs #1 ×3 ✓, dos escritores de
0x1EC188 ✓), pero las citas de targets tienen desplazamiento de slot GOT:

- initScreenSize 0x1B1F5 (base r5 = 0x79EB4, lit 0x5ECB2@0x1B2C8 +
  pc@0x1B1FE): stores verificados insn a insn — @0x1B206 → *(GOT
  0x791F4→0x1EC1A0) = arg1; @0x1B20E → *(GOT 0x791F8→0x1EC190) = arg1;
  @0x1B2B8 → *(GOT 0x791FC→0x1EC19C) = *(arg1) >> 1 (asrs @0x1B2B6 ✓);
  @0x1B2C4 → *(GOT 0x79210→0x1EC188) = *(0x1EC19C) >> 1 (asrs @0x1B2C2 ✓).
  BRAVO citó 0x1B2B8→0x1EC188 y 0x1B2C4→0x1EC184: AMBOS desplazados (van
  a 0x1EC19C y 0x1EC188). Los slots son 0x791FC y 0x79210, no 0x791F8.
- GL_SetCurrentBuffer: asrs r2,#1 @0x6E20A ✓; str @0x6E212 → *(GOT
  0x79210→0x1EC188) ✓. BRAVO citó 0x6E20C→0x1EC188 (esa insn escribe r1
  en *(r0), target no resuelto aquí) y 0x6E212→0x1EC184 (va a 0x1EC188).
- Consecuencia: 0x1EC184 NO tiene escritor verificado en las ventanas
  citadas → el nombre g_nHalfScreenHeight=0x1EC184 queda SIN demostrar
  por esa evidencia. Verificado: 0x1EC19C = X>>1 y 0x1EC188 = X>>2 en
  initScreenSize (X = *arg1); 0x1EC188 = Y>>1 en GL_SetCurrentBuffer.
  La parte del censo de LECTORES (161/161 words de pool) no se re-verifica
  aquí (método de barrido, plausible); el hipótesis de spawn ±half/2
  (0x684B4) queda coherente con 0x1EC188 = mitad-de-mitad.
- Acción: REPORTE a BRAVO con las 3 citas corregidas; doc §97.1.

### §97.2 — A-V28 (u411, 2026-12-16): auto-auditoría §96/§97 — 17/17 CONFORME

Re-lectura capstone de 17 citas (push/add r4,pc/str locale/subs/cmp/bls,
bl case_uhi/createImage/setLogoStatus, cmp r3,#9, bl addNewUnit + stores
rec[0xC9]/rec[0x82], exit fase++ ldrb/adds/strb, bl case_uqi, bucle
newGameUnit + adds r5, bl initGamePlaying, setGameStatusGameMenu(6) en
loadType 0 fase 8 y orden INVERSA en loadType 3 fase 6): 17 verbatim
CONFORME. **0 divergencias.**

## §98 u412 — censo de callers de setGameStatusGameMenu 0x29ead — 11 bl en 9 funciones (todas de red/menú)

Barrido BL por patrón de bytes sobre .text (0x1B058..0x718CC), decodificador
validado contra 3 sites conocidos (0x22998 = startGameInit §95;
0x22C5E/0x22CC4 = updateLoad §97):

| bl site | función que encierra |
|---|---|
| 0x1D94E | communityListKey+0xAE (0x1D8A0, 228 B) |
| 0x1DB7E | networkMenuKey+0x7A (0x1DB04, 200 B) |
| 0x1E748 | serverRankingInfoKey+0x5C (0x1E6EC, 116 B) |
| 0x1E9DE | uploadSaveDataKey+0x7A (0x1E964, 168 B) |
| 0x1EC8C | downloadSaveDataKey+0x7C (0x1EC10, 168 B) |
| 0x2111E | myRankingInfoKey+0x3A (0x210E4, 88 B) |
| 0x214C8 | handleReadData+0x168 (0x21360, 4656 B) |
| 0x215AE | handleReadData+0x24E (0x21360, 4656 B) |
| 0x22998 | startGameInit+0x64 (§95) |
| 0x22C5E | updateLoad+0xCE (§97, loadType 0 fase 8) |
| 0x22CC4 | updateLoad+0x134 (§97, loadType 3 fase 6) |

Lectura: las 6 funciones Key de red/ranking/save-data y handleReadData
(2 sites) cubren los casos de red/ranking del switch §96; startGameInit y
updateLoad cubren los locales 1/4 y 6. PENDIENTE fino: valor r0 (locale)
exacto que pasa cada site de red. updateLoad y getLoadType: 0 bl directos
→ se invocan por puntero (dynsym exportadas, bucle del engine).

### §98.1 — u413: locale (r0) exacto en los 8 sites de red de §98 — todo coherente con el mapa §96

Leído insn a insn el setup inmediato de cada bl:

| bl site | locale (r0) | caso §96 que activa |
|---|---|---|
| 0x1D94E communityListKey | 7 (movs @0x1D94C) | red: connectNetwork |
| 0x1DB7E networkMenuKey | 21 o 22 (@0x1DB7A/@0x1DB7C, 2 paths) | caja botones [sp]=0x25 |
| 0x1E748 serverRankingInfoKey | 19 (@0x1E746) | caja + setMyRankingInfo |
| 0x1E9DE uploadSaveDataKey | 16 (@0x1E9DC) | caja ranking [sp]=8 |
| 0x1EC8C downloadSaveDataKey | 16 (@0x1EC8A) | caja ranking [sp]=8 |
| 0x2111E myRankingInfoKey | 16 (@0x2111C) | caja ranking [sp]=8 |
| 0x214C8 handleReadData | 16 (@0x214C6) | caja ranking [sp]=8 |
| 0x215AE handleReadData | 20 (@0x215AC) | setSelectIndex + caja [sp]=3 |

Notas: los sites de upload/download también preparan movs r0,#0x1B (23,
alta de unidad) con salto que BYPASSA el bl — camino alternativo que usa
otro site de llamada no censado aquí (PENDIENTE fino menor). Ninguna
función de red usa los locales 1/4 (logo) ni 6 (popup): el mapa §96 queda
cerrado por los dos extremos (despacho y callers).

### §98.2 — u414: getLoadType 0x22841 (16 B) trazado + PENDIENTE de §98.1 resuelto (los bypass son play(), no menú)

- getLoadType 0x22841 (16 B) insn a insn: `ldr r3, lit 0x56B86
  @0x2284C` + `add r3, pc @0x22842` (pc=0x22846) → GOT 0x793CC; `ldr r3,
  [r3]` → *(GOT 0x793CC→0x106750) (puntero .bss al loadType u32); `ldr
  r0, [r3]` → devuelve **loadType** (par con setLoadType §94.1, que
  escribe el mismo puntero vía GOT 0x793D0→0x106758... ojo: setLoadType
  usaba GOT 0x793D0; aquí el slot es 0x793CC→0x106750 — punteros
  distintos apuntando a words vecinas de .bss; PENDIENTE fino: confirmar
  cuál de las dos words es el loadType canónico — la usada por
  getLoadType es 0x106750).
- Bypass de §98.1 RESUELTO: en uploadSaveDataKey, el camino `movs
  r0,#0x1B @0x1E9D8; b 0x1E9EA` aterriza en `movs r1,#0; bl play 0x58A20`
  @0x1E9EC → **play(27, 0)** (efecto de sonido, id 27), NO otra llamada
  al menú. Análogo en downloadSaveDataKey: b 0x1EC98 → `movs r1,#0; bl
  play` @0x1EC9A con r0 = 0x1B (27) (y camino vecino movs r0,#0x1C @0x1EC96
  → play(28,0)). No hay sites de setGameStatusGameMenu ocultos: el censo
  §98 (11 bl) es EXACTO.

### §98.3 — u415: PENDIENTE de §98.2 resuelto — loadType canónico = *(u32*)0x106750 (GOT 0x793CC)

setLoadType 0x22885 (base r4 = 0x79EB4, lit 0x57624@0x2291C + pc@0x2288C)
verificado en su prólogo:

- @0x2288E-0x22890: `r3 = *(GOT 0xfffff524 → 0x793D8 → 0x10674C)`; `strb
  r2(0), [r3]` → **setLoadType RESETA la fase de carga** *(u8*)0x10674C =
  0 al fijar un loadType nuevo — cierre perfecto del ciclo con updateLoad
  §97 (que la incrementa por tick).
- @0x22894-0x22896: `r3 = *(GOT 0xfffff518 → 0x793CC)`; `str r0, [r3]` →
  **loadType = *(u32*)0x106750**. getLoadType (§98.2) lee exactamente esa
  word: la canónica. La nota de §98.2 sobre GOT 0x793D0→0x106758 era el
  slot de setGamePlayStatus (estado de juego, global vecina) — sin
  conflicto, dos globals distintas.
- Después: `cmp r0, #3; bhi skip; bl case_uqi` (§94.1 ya trazado).

### §98.4 — u416/A-V29: auto-auditoría §98-§98.3 — 9/9 CONFORME + último bypass cerrado

Re-lectura capstone de 9 citas (sites bl 0x1D94E/0x1DB7E/0x1E748/0x1E9DE/
0x215AE con sus movs r0 exactos, getLoadType 0x22840-0x22846, bypass play
0x1E9E8-0x1E9EC, setLoadType strb fase/str loadType): 9/9 verbatim
CONFORME. **0 divergencias.**

Bypass de communityListKey @0x1D95C verificado: `movs r1,#0; bl play
0x58A20` @0x1D95E con r0 = 0x1B (27) preservado — el mismo patrón
play(27,0) de upload/download. Los 3 "movs r0,#0x1B" con bypass son
efectos de sonido, no llamadas al menú. **Censo §98 (11 bl) EXACTO,
PENDIENTES de §98.1 cerrados en su totalidad.**

### §98.5 — u417: familia locale trazada — setLocaleType 0x1CDB9 (108 B) + getLocaleType 0x1CC61 (20 B); matiza el despacho §96

- getLocaleType 0x1CC61 (20 B, dynsym) insn a insn: `ldr r3, lit
  0x5C5B6@0x1CC70` + `add r3, pc @0x1CC62` (pc=0x1CC66) → **GOT
  0x7921C**; `ldr r3,[r3]` → ptr .bss **0x202628**; `ldrb r0,[r3]` +
  sign-extend (lsls/asrs #0x18) → devuelve **(s8)locale** del byte
  *(u8*)0x202628.
- setLocaleType 0x1CDB9 (108 B, dynsym) insn a insn: `bl getLanguageCode
  0x1CDAC` (10 B, dynsym) → r0 = string del idioma del sistema; cadena de
  4 strcmp (blx 0x1AD1C — PLT strcmp) contra literales .rodata pc-relative:
  "ko_KR" (0x74BEB) / "ko" (0x74BF1) → r3=1; "ja_JP" (0x74BF4) / "ja"
  (0x74BFA) → r3=2; resto r3=0. `strb r3, [*(GOT 0x7921C)]` — MISMA
  global byte *(u8*)0x202628 (corrección de primera redacción: dije
  0x791EC/0x202620 por error de aritmética; corregido con re-cálculo
  antes de pushear). `blx free 0x1ACEC` del string; pop.
- Enum locale real = {0: otros, 1: KOREANO, 2: JAPONÉS} — SOLO 3 valores.
  El switch de 23 casos de §96 (índice locale−1) NO consume este enum
  directamente en la mayoría de sus casos: startGameInit §95 pasa
  r0 = 1 (locale==1, coreano) o 4 (resto), y los 8 sites de red §98.1
  pasan constantes 7/16/19/20/21/22/23 como **ids de pantalla del menú**,
  no locales de idioma. El caso 6 (popup) viene de updateLoad (§97).
  Matización documental: el parámetro de setGameStatusGameMenu es un id
  de pantalla del menú (rango 1..23 diseñado sobre la tabla de locales),
  no el enum de idioma salvo en el arranque.

### §98.6 — u418/A-V30: CORRECCIÓN del censo §98 — decodificador BL con sign-extension bug; re-censo exacto: 39 bl en 32 fns

- BUG (u412): el decodificador BL de esta mañana sign-extendía mal el
  offset de 25 bits (restaba 1<<24 en vez de 1<<25) → los bl hacia ATRÁS
  producían targets corruptos y se perdían. El censo §98 (11 bl) solo
  capturó callers hacia adelante.
- RE-CENSO con decodificador corregido (validado contra §95/§97):
  **setGameStatusGameMenu 0x29EAD = 39 bl en 32 funciones.** Los 11 sites
  de §98/§98.1 (y sus locales r0) siguen correctos como subconjunto;
  añadir: rankingInfoTouch+0x52 (0x2A18A), mainMenuHelpKey+0x64
  (0x2A210), mainMenuHelpTouch+0xBC (0x2A2F4), mainMenuKey+0x90
  (0x2A3B4), mainMenuTouch+0x62/0x92 (0x2A432/0x2A462), gameTitleKey+0x18
  (0x2A4C4), gameTitleTouch+0x12 (0x2A4E2), drawPublishLogo+0x2D6
  (0x2A7BE), drawViolence+0x5A (0x2A84A), loadGameTouch+0xB4 (0x2B450),
  newGameTouch+0x5E/0xB2 (0x2B4EE/0x2B542), loadGameKey+0xAE (0x2B62E),
  newGameKey+0x88/0xB4 (0x2B6F0/0x2B71C), changeInGameMenu+0x84A
  (0x2D3FA), optionDataKey+0x12A (0x2D78A),
  inGameMenuQuestBookTouch+0x124 (0x33D78), selectHeroTouch+0x15C
  (0x3A90C), selectWeaponKey+0x106 (0x3AA3E), openPaint+0xE4/0x2DE
  (0x40DB0/0x40FAA), loadList+0x102 (0x49BCE), loadTempGemFile+0x5C
  (0x4D634), shareLoadData+0x62 (0x4D6CA), loadData+0x1EA/0x216
  (0x4DB9A/0x4DBC6). PENDIENTE fino: r0 de cada site nuevo.
- Cadenas de llamada cerradas: updateGame2+0x2A → updateLoad (tick del
  engine); getLoadType SOLO desde updateLoad+0x2; setLocaleType y
  getLocaleType SOLO desde startGameInit+0x2/+0x6; getLanguageCode SOLO
  desde setLocaleType+0x2. (El claim §98 de "updateLoad/getLoadType sin
  bl directos" queda RETIRADO: los había, hacia atrás.)
- Verificación de censos previos de la jornada (re-medidos HOY con el
  decodificador corregido — todos EXACTOS, no estaban afectados porque
  usaron otro método): setGamePlayStatus 110 ✓ (2 fwd/108 back),
  setLoadType 6 ✓, runEvent 4 ✓, setUnitStatus 78 ✓ (67/11), cPtO 182 ✓
  (182/0), removeUnitPosition 13 ✓, deleteGroupUnit 2 ✓. NUEVOS censos
  exactos: setUnitMapObjPosition 10, checkPositionMoveO 43, dropUnit 13,
  deleteUnit 13.

### §98.7 — u419: re-censo de verificación con decodificador corregido — todos los censos previos de §92-§94 CONFIRMADOS

putEvent 39 ✓, setAllUnitPosition 3 ✓, isHeroUnit 22 ✓ (los tres con
conteo previo documentado). Nuevos censos exactos: searchUnitByPos 3,
checkAndDo 1, levelUp 1, runEventOneLine 1, setUnitObjPosition 7,
checkGatePos 1, setGameStatusGamePlaying 70. **Ningún censo de §92-§94
diverge: el bug del decodificador quedó confinado al censo de u412
(hoy).** Total jornada: 11 unidades (u408-u419) + 5 auditorías
(A-V27..A-V30 + §97.2), todo en docs/c05_fase2_retrazado.md §96-§98.7.

## §99 u420 — PENDIENTE fino de §98.6 cerrado: r0 (id de pantalla) de los 28 sites nuevos de bl setGameStatusGameMenu 0x29EAD

Método: decodificador BL (sign-ext 1<<25, el corregido de §98.6) validado
site a site — los 28 targets = **0x29EAC** (dirección de salto Thumb;
0x29EAD es la dirección dynsym con bit0 de convenio). Última escritura de
r0 previa a cada bl, leída insn a insn con capstone
(`tools/c05_u420_r0_sites.py`); auditoría independiente byte-cruda de los
27 movs (`tools/c05_u420_tablas_auditoria.py`): **27/27 CONFORME**.

| bl site | función | r0 | insn (dirección citada) |
|---|---|---|---|
| 0x2A18A | rankingInfoTouch+0x52 | 7 | movs r0,#7 @0x2A188 |
| 0x2A210 | mainMenuHelpKey+0x64 | 7 | movs r0,#7 @0x2A20E |
| 0x2A2F4 | mainMenuHelpTouch+0xBC | 7 | movs r0,#7 @0x2A2F2 |
| 0x2A3B4 | mainMenuKey+0x90 | TABLA (ver §99.1) | ldrb r0,[r3,r2] @0x2A3AA (idx≤4); camino alterno movs r0,#6 @0x2A3B2, alcanzado por b @0x2A34E y @0x2A35A |
| 0x2A432 | mainMenuTouch+0x62 | TABLA (ver §99.1) | ldrsb r0,[r3,r6] @0x2A430 |
| 0x2A462 | mainMenuTouch+0x92 | 6 | movs r0,#6 @0x2A460 (rect hit de closePointToRect) |
| 0x2A4C4 | gameTitleKey+0x18 | 7 | movs r0,#7 @0x2A4C2 (tras play(0x1c,0) @0x2A4BE si gate *(u8*)GOT != 0) |
| 0x2A4E2 | gameTitleTouch+0x12 | 7 | movs r0,#7 @0x2A4E0 (tras bl readyTouchPress 0x22D61 @0x2A4D2; bne @0x2A4D8 salta el bl → bl solo si ret==0) |
| 0x2A7BE | drawPublishLogo+0x2D6 | 4 | movs r0,#4 @0x2A7BC (tras bl freeTmpImgs 0x6066D @0x2A7B8) |
| 0x2A84A | drawViolence+0x5A | 4 | movs r0,#4 @0x2A848 (cmp r0,r5; beq skip) |
| 0x2B450 | loadGameTouch+0xB4 | 7 | movs r0,#7 @0x2B44E (rect hit) |
| 0x2B4EE | newGameTouch+0x5E | 23 | movs r0,#0x17 @0x2B4EC (camino (s16)slot==0 → alta) |
| 0x2B542 | newGameTouch+0xB2 | 7 | movs r0,#7 @0x2B540 (rect hit) |
| 0x2B62E | loadGameKey+0xAE | 7 | movs r0,#7 @0x2B62C; el vecino movs r0,#0x1B @0x2B628 va con b 0x2B63C que SALTA el bl (patrón play(27), §98.2) |
| 0x2B6F0 | newGameKey+0x88 | 23 | movs r0,#0x17 @0x2B6EE (mismo patrón (s16)slot==0) |
| 0x2B71C | newGameKey+0xB4 | 7 | movs r0,#7 @0x2B71A; el vecino movs r0,#0x1B; movs r1,#0; b 0x2B72A @0x2B714-18 salta el bl (play(27,0)) |
| 0x2D3FA | changeInGameMenu+0x84A | **24** | movs r0,#0x18 @0x2D3F8 (tras bl setGamePlayStatus 0x22851 con r0=1 @0x2D3F4) |
| 0x2D78A | optionDataKey+0x12A | 7 | movs r0,#7 @0x2D788 (rama *(u32*)GOT==1) |
| 0x33D78 | inGameMenuQuestBookTouch+0x124 | 4 | movs r0,#4 @0x33D76 (rect 0x28 hit) |
| 0x3A90C | selectHeroTouch+0x15C | 8 | movs r0,#8 @0x3A90A |
| 0x3AA3E | selectWeaponKey+0x106 | 8 | movs r0,#8 @0x3AA3C |
| 0x40DB0 | openPaint+0xE4 | 23 | movs r0,#0x17 @0x40DAE (gate *(s8)GOT==0) |
| 0x40FAA | openPaint+0x2DE | **12 (o ret−0xC)** | movs r0,#0xC @0x40FA8 si (u8)(getPopupNextStepType 0x277E9() − 0xC) ≤ 1; si no, r0 = (u8)(ret − 0xC) |
| 0x49BCE | loadList+0x102 | **24** | movs r0,#0x18 @0x49BCC (tras setGamePlayStatus(1) @0x49BC8) |
| 0x4D634 | loadTempGemFile+0x5C | **24** | movs r0,#0x18 @0x4D632 (tras setGamePlayStatus(1) @0x4D62E) |
| 0x4D6CA | shareLoadData+0x62 | **24** | movs r0,#0x18 @0x4D6C8 (tras setGamePlayStatus(1) @0x4D6C4) |
| 0x4DB9A | loadData+0x1EA | **24** | movs r0,#0x18 @0x4DB98 (tras setGamePlayStatus(1) @0x4DB94) |
| 0x4DBC6 | loadData+0x216 | **24** | movs r0,#0x18 @0x4DBC4 (tras setGamePlayStatus(1) @0x4DBC0) |

### §99.1 — las dos lecturas de tabla son UNA misma zona de datos del menú principal

- mainMenuKey @0x2A3B4: `ldr r3,[pc,#0x24] @0x2A3A4` (literal
  **0x4D3B2 @0x2A3CC**) + `add r3,pc @0x2A3A6` (pc=0x2A3AA) +
  `adds r3,#0x2C` → base **0x77788**; `ldrb r0,[r3,r2] @0x2A3AA` con
  idx≤4 (cmp r2,#4; bhi @0x2A3A0-02). Tabla 0x77788[0..4] =
  **{8, 9, 10, 11, 12}** (bytes leídos del .so).
- mainMenuTouch @0x2A432: `ldr r3,[pc,#0x7c] @0x2A426` (literal
  **0x4D32C @0x2A4A4**) + `add r3,pc @0x2A42C` (pc=0x2A430) +
  `adds r3,#0x31` → base **0x7778D** = 0x77788+5 (SOLAPA con la tabla de
  key: mismo bloque de datos); `ldrsb r0,[r3,r6] @0x2A430` con
  r6=(u8)idx. Tabla 0x7778D[0..7] = **{8, 9, 10, 11, 12, 0x30, 0x31,
  0x32}**. Los 5 primeros bytes coinciden byte a byte con la de key —
  un único mapa botón→pantalla del menú principal, leído con strides
  distintos.
- Los ids 0x30..0x32 (48..50) de los botones touch 5..7 quedan FUERA del
  rango del despacho §96 (id−1 ≤ 22): ver §99.2.

### §99.2 — HALLAZGO: 6 sites pasan id 24 y 3 ids de tabla pasan 24+ — rango del despacho §96 cerrado por arriba

El despacho §96 valida `subs r0,#1; cmp r0,#0x16; bls` → ids válidos
[1..23]. **Id 24 (0x18) = 23 tras restar → bls NO toma → pop @0x2A0E2.**
Los 6 sites que pasan 24 (changeInGameMenu+0x84A, loadList+0x102,
loadTempGemFile+0x5C, shareLoadData+0x62, loadData+0x1EA/0x216) y los
botones touch 5..7 del menú (ids 48..50) NO ejecutan NINGÚN caso del
switch: la llamada queda como **no-op parcial** — el prólogo §96 SÍ corre
(globals *(u32*)0x10EDEC = id, *(u32*)0x10EDE8 = 0xFFFFFFFF,
*(u8*)0x10EDF0 = 0xFF) y solo el despacho se salta. En los 6 sites de
carga, el trabajo real lo hace el `bl setGamePlayStatus 0x22851` con
r0=1 inmediatamente antes (patrón: setGamePlayStatus(1) +
setGameStatusGameMenu(24) residual). Ids VÁLIDOS usados por los sites
nuevos: {4, 6, 7, 8, 12, 23} + tabla {8..12}.

### §99.3 — lectura del mapa (cruce con §96, sin inferencias no citadas)

- 4 → logo2.png + setLogoStatus (§96 locale 4): drawPublishLogo y
  drawViolence vuelven al logo por esa puerta.
- 6 → popup (setPopupType(0), §96 locale 6): mainMenu (Key camino alterno
  @0x2A34E/@0x2A35A + Touch rect hit @0x2A460).
- 7 → red/connectNetwork (§96 locale 7): rankingInfoTouch, help
  (Key/Touch), gameTitle (Key/Touch), loadGameTouch/Key, optionDataKey
  (rama *GOT==1), newGameTouch/Key (rect hit), downloadSaveDataKey-like.
- 8 → estados simples (§96 locales 8..11: bytes 0x10EDF1/0x10EDE0/0x10EA5D):
  selectHeroTouch, selectWeaponKey, botón 0 de ambas tablas del menú.
- 12 → caja ranking (§96 locale 12): openPaint+0x2DE
  (getPopupNextStepType − 0xC ∈ {0,1}).
- 23 → alta de unidad (§96 locale 23: loadDialogHeadImg + addNewUnit(0,0)):
  newGameTouch/Key con slot (s16)==0, openPaint+0xE4.
- 9..11 (tabla, botones 1..3 del menú) → rama §96 locales 8..11.

## §100 u421 — casos 2/5/11/12 de setGameStatusGamePlaying 0x4a8c5 insn a insn — PENDIENTE de §94.2 cerrado + 2 CORRECCIONES de regla case_uqi

### §100.0 — la regla del helper, medida en el propio binario (corrige §94.1 y §94.2)

`__gnu_thumb1_case_uqi 0x6E991` (20 B, 0x6E990..0x6E9A0) desensamblado
completo: `push {r1}; mov r1,lr; lsrs r1,#1; lsls r1,#1` (lr alineado),
`ldrb r1,[r1,r0]` (byte de la tabla EN lr&~1 + idx), `lsls r1,#1`,
`add lr,r1`, `pop {r1}; bx lr`. **target = lr + 2·tabla[idx], con lr =
retorno del bl = inicio de la tabla** (no fin_tabla+byte). La regla ya
estaba enunciada y bien aplicada en §u165 (línea "Jumptable uqi @0x5bd80
resuelto con el helper... target = (lr&~1) + 2*tabla") y en stripItemInven
(paintGame2 §u-jt, u283, strip: verificados HOY, todos correctos). §94.1 y
§94.2 usaron "fin_tabla + byte" → mapeos desplazados. Correcciones abajo
(estilo u-BM5.58: corrección honesta).

### §100.1 — setGameStatusGamePlaying 0x4a8c5: tabla correcta + casos insn a insn

Prólogo (0x4A8C4..0x4A8F4): r4 = 0x79EB4 (lit 0x2F5E4 @0x4A9E4 + `add
r4,pc` @0x4A8CC, pc=0x4A8D0); **r5 = arg**; r6 = *(u32*)(*(GOT 0x79A0C →
**0x10FDC8**)); **r1 = *(GOT 0x79374 → 0x110F01)** (byte de estado 1) con
r0 = *(u8*)0x110F01; **r2 = *(GOT 0x79378 → 0x110F00)** (byte de estado 2)
con r3 = *(u8*)0x110F00; si (s8)r0 ∉ {0,2} → r3 = r0 (prev). Rango: `cmp
r5,#0xC; bhi 0x4A906`. Dispatch: bl case_uqi @0x4A8F4 → lr = tabla
@0x4A8F8 = `1d 09 70 07 07 40 07 07 07 07 3a 4a 62` (13 bytes, leídos del
.so). Targets correctos (0x4A8F8 + 2·b):

| case | target | bloque |
|---|---|---|
| 0 | 0x4A932 | estado 0 (abajo) |
| 1 | 0x4A90A | estado 1 (abajo) |
| 2 | 0x4A9D8 | estado 2 + loadDialogBuffer |
| 3,4,6,7,8,9 | 0x4A906 | común "solo registra" |
| 5 | 0x4A978 | estado 5 + play(12,0) |
| 10 | 0x4A96C | estado 10 (con re-dispatch si *(u32*)0x10FDC8==3) |
| 11 | 0x4A98C | estado 11 + 2 createImage + play(9,1) |
| 12 | 0x4A9BC | estado 12 (apaga bytes de menú) |
| >12 (bhi) | 0x4A906 | mismo común que 3,4,6..9 |

- **Común @0x4A906** (cases 3,4,6..9 y >12): `strb r5,[r1]` →
  *(u8*)0x110F01 = arg @0x4A906; `b 0x4A974`: `strb r3,[r2]` →
  *(u8*)0x110F00 = r3 @0x4A974; pop @0x4A9E2. SOLO registra el estado.
- **Case 1 @0x4A90A**: *(u8*)0x110F00 = r3 @0x4A90A; *(u8*)0x110F01 = 1
  @0x4A910; *(u8*)0x110F05 = 8 @0x4A916 (slot 0x79368); *(u8*)0x10674A = 0
  @0x4A91E (slot 0x793E0); *(u32*)0x11C41C = 1 @0x4A924 (slot 0x79A10);
  *(u8*)0x11C3FA = 0 @0x4A92A (slot 0x79698); `bl GL_SetFontType 0x6C279`
  con r0=1 @0x4A92C; end. (El flujo de §94.2 case 1 era correcto; globals
  ahora resueltas.)
- **Case 0 @0x4A932**: *(u8*)0x110F00 = r3 @0x4A932; *(u8*)0x110F01 = 0
  @0x4A938; *(u8*)0x10674B = 8 @0x4A93E (slot 0x793DC); *(u8*)0x10674C = 0
  @0x4A944 (slot 0x793D8 — LA fase de carga de §98.3, reset); `bl
  BGM_StopMusic 0x6C125` @0x4A946 + `bl stop 0x58B49` @0x4A94A (audio
  fuera); *(u32*)0x11C3FC = -1 @0x4A958 (slot 0x79A14, rsbs);
  *(u8*)0x1066E8 = `bl getRandom 0x6BAF5(0x42)` @0x4A95A-62 (slot 0x79404);
  `bl setGameReadyStatus 0x479E1(2)` @0x4A966; end.
- **Case 10 @0x4A96C**: `movs r0,#0xA`; `cmp r6,#3; beq 0x4A8E0` → si
  *(u32*)0x10FDC8 == 3: re-dispatch con r5=1 (@0x4A8E0 movs r5,#1 → cae al
  chequeo (s8)r0 ∉{0,2} con r0=10 → r3=10 → case 1 con estado 1). Si no:
  *(u8*)0x110F01 = 10 @0x4A972; *(u8*)0x110F00 = r3 @0x4A974; end.
- **Case 5 @0x4A978**: *(u8*)0x110F00 = r3 @0x4A978; *(u8*)0x110F01 = 5
  @0x4A97E; *(u32*)0x110A34 = 0x1E @0x4A986 (slot 0x79394); `bl play
  0x58A21(0xC, 0)` @0x4A9B6 (vía b 0x4A98A→0x4A9B6 con r1=0); end.
- **Case 11 @0x4A98C**: *(u8*)0x110F00 = r3 @0x4A98C; *(u8*)0x110F01 = 11
  @0x4A992; *(u32*)0x10EDE4 = 0 @0x4A99A (slot 0x79A18); `bl createImage
  0x60281(ptr *(GOT 0x7965C → 0x11C5CC), str @0x76FCC)` @0x4A9A4 (lit
  0x2C62A @0x4AA1C + pc@0x4A9A2) y `bl createImage(ptr+4, str @0x76FE1)`
  @0x4A9AE (lit 0x2C631 @0x4AA24 + pc@0x4A9B0; r4 re-usado como ptr); `bl
  play 0x58A21(9, 1)` @0x4A9B6; end.
- **Case 12 @0x4A9BC**: *(u8*)0x110F00 = r3 @0x4A9BC; *(u8*)0x110F01 = 12
  @0x4A9C2; *(u8*)0x10EDF1 = 0 @0x4A9C8 (slot 0x7925C — el mismo byte que
  §96 locale 6/7 tocan); *(u8*)0x10EDF2 = 0 @0x4A9CE (slot 0x79A1C);
  *(u32*)0x10EDE4 = 0 @0x4A9D4 (slot 0x79A18); end.
- **Case 2 @0x4A9D8**: *(u8*)0x110F01 = 2 @0x4A9DA; *(u8*)0x110F00 = r3
  @0x4A9DC; `bl loadDialogBuffer 0x4A77D` @0x4A9DE; end.

### §100.2 — CORRECCIÓN §94.1: numeración de casos de setLoadType 0x22885

Con la regla correcta (tabla @0x228A0 = `02 06 1a 36`, lr = 0x228A0):
case 0 → **0x228A4**, case 1 → **0x228AC**, case 2 → **0x228D4**, case 3
→ **0x2290C** (bhi >3 → 0x22914 ✓). §94.1 llamó "casos 0/1" a lo que son
**cases 1 y 2**, y "caso 2" al **case 3**; el case 0 real quedó sin
describir. Contenido insn a insn (globals resueltas):

- **Case 0 @0x228A4** (NUEVO): *(u8*)0x10674B = 8 @0x22912 (slot 0x793DC,
  vía b 0x228AA→0x22912) + `bl setGamePlayStatus 0x22851(3)` @0x22916; pop.
- **Case 1 @0x228AC** (era "caso 0" en §94.1): *(u8*)0x10674A = 1
  @0x228B2 (slot 0x793E0); bl freeOpenImgs 0x60399; bl initGamePlaying
  0x536C9; setGamePlayStatus(2); setGameStatusGamePlaying(0) 0x4A8C5;
  *(u8*)0x10674B = 7 @0x228D0; setGameReadyStatus(0) @0x22900 (vía b
  0x228D2→0x22900); *(u8*)0x106738 = 1 @0x22908 (slot 0x793E4); pop.
- **Case 2 @0x228D4** (era "caso 1"): igual al case 1 pero AÑADE
  clearFieldAllUnit 0x47A55 + clearAllUiEffects 0x4B4B5 + freeObject
  0x47331 tras initGamePlaying, y setGameReadyStatus(**1**) @0x22900
  (r5=1 preservado). Coincide con la "rama 2" de §94.1.
- **Case 3 @0x2290C** (era "caso 2"): *(u8*)0x10674B = 6 @0x22912 (slot
  0x793DC) + setGamePlayStatus(3); pop.
- Lectura corregida: el byte **0x10674B** es un sub-modo {6,7,8} escrito
  por setLoadType (cases 3/1/0) y por setGameStatusGamePlaying case 0
  (=8); el case 0 de setLoadType NO pasa por initGamePlaying.

### §100.3 — verificación (oráculo del censo)

Script `tools/c05_u421_audit.py`: bytes crudos de las 2 tablas
(0x4A8F8/0x228A0), helper 0x6E990 (10 halfwords), targets computados y 14
insn clave byte a byte → **TODO CONFORME**; además re-verifica que las 6
otras tablas case_uqi/uhi citadas en el doc (strip 0x5f8fe/0x5f9da, boss
0x5bd80, paintGame2 0x22ede, u283 0x60888, §96 0x29ED6 case_uhi) producen
los targets que el doc ya registra (regla bien aplicada allí).

## §101 u422 — checkEvent 0x24891 (1200 B, 0x24890..0x24D30, dynsym 633) insn a insn — el evaluador de condiciones del ciclo de eventos (cierra el PENDIENTE de §94.7)

### §101.1 — estructura general

Firma observada `checkEvent(arg0, entryIdx, arg2)` (runEventOneLine §94.7
llama con (mapa, i, 1)). Prólogo @0x24890: r4 = 0x79EB4 (lit 0x55614
@0x24B44 + pc @0x2489C); arg0 → [sp,#4]; arg2 → [sp,#0x10];
**base = *(GOT 0x79494 → 0x106A36)** (el registro de manejadores de
§94.7); r3 = base + entryIdx*0x100; **count (s16) @entrada+0xC** →
[sp,#0x14]; contadores [sp,#8]=0; punteros por sub-condición k (stride
**0x14 B**): sp[0] = entrada+0x12+k*0x14, r5 = entrada+0x1E+k*0x14,
r6 = entrada+0x18+k*0x14. Layout de entrada (0x100 B), consistente con
§94.7: [0x00..0x0A] 6 s16 de matching contra el evento
(0x5476/78/7A/7C/7E/80), [0x0C] count s16, [0x10...] sub-condiciones:
**+0x00 s16 tipo, +0x02 u16 valor/índice, +0x08 s16 campoA (op),
+0x0E s16 campoB**.

Bucle @0x24D12-0x248C4: mientras k < count; avance @0x24D02 (k++,
punteros +0x14). **Convención de retorno**: 0x24D1C r7=1 (count agotado:
TODAS las sub-condiciones pasaron) → return 1; 0x24D20 r7=0 (condición
no cumplida) → return 0; salidas directas a 0x24D22 con r7 residual
(documentadas por bloque abajo). runEventOneLine dispara con ret != 0.

### §101.2 — switch de tipo (uhi @0x248D8, lr del bl @0x248D4) y tipos activos

Guard: (s16 tipo @sub+0x10) − 3 ≤ 0x1F (tipos 0x03..0x22), bl case_uhi.
Tabla 32 halfwords leída del .so: `0043 0020 0215 006c 0215 014e 0215
0215 0215 0215 0215 0215 0215 0215 0084 01a5 0215 0215 0215 01ce 0215
0215 01fa 00a4 00b2 0215 0215 0215 0215 0215 0215 01e4` (target =
0x248D8 + 2·h; 0x215 = 0x24D02 = "avanzar como si pasara"). Tipos con
lógica: 3→0x2495E, 4→0x24918, 6→0x249B0, 8→0x24B74, 0x11→0x249E0,
0x12→0x24C22, 0x16→0x24C74, 0x19→0x24CCC, 0x1A→0x24A20, 0x1B→0x24A3C,
0x22→0x24CA0; los 21 restantes → 0x24D02.

Operadores (seis colas compartidas): 0x24C50 `<` (blt→avanza), 0x24C56
`≤` (ble→avanza), 0x24C5C `>` (bgt→avanza), 0x24C62 `≥` (bge→avanza),
0x24C68 `==` (beq→avanza), 0x24C6E `≠` (bne→avanza); en cada una, el
caso contrario cae a 0x24D20 (return 0). Tablas uqi por switch (todas
leídas del .so, target = lr + 2·byte):

| switch (bl) | lr | bytes | ops 0..5 |
|---|---|---|---|
| @0x2493C (tipo 4) | 0x24940 | `03 05 0d 0b 09 07` | ==,≠,≥,>,≤,< vía trampolines 0x24946..0x2495A (r3 = (s16)tabla[0x110C6E][u16], cfr §101.3) |
| @0x24976 (tipo 3) | 0x2497A | `03 07 17 13 0f 0b` | ==,≠,≤,<,≥,> vía 0x24980..0x249A8 (r2 = (s16)tabla[0x110DAE][u16]) |
| @0x24B8C (tipo 8) | 0x24B90 | `06 b9 b9 b9 13 b9 b9 b9 b9 b9 28 36` (12 entradas, idx = u16 evento ≤ 0xB) | op0→0x24B9C; op4→0x24BB6; op10→0x24BE0 (isRecipeAll); op11→0x24BFC (isCardAll); resto→0x24D02 |
| @0x24BAE | 0x24BB2 | `52 4f 58 55` | ≤,<,≥,> |
| @0x24C46 (tipos 6/0x12) | 0x24C4A | `0f 12 0c 09 06 03` | ==,≠,≥,>,≤,< |

### §101.3 — los once tipos, insn a insn

- **Tipo 4 @0x24918**: r2 = getStatusValue 0x2471D(arg0, s16 campoB)
  [sp+4]; u16 = ldrh [sp[0]] (sub+0x02); op = s16 campoA ≤ 5; r3 =
  (s16)*(u16*)(*(GOT 0x79498 → **0x110C6E**) + u16*2) @0x24946 (tabla de
  constantes s16 indexada por el evento); comparar r3 vs r2 con op
  (tabla @0x24940).
- **Tipo 3 @0x2495E**: op = campoA ≤ 5; u16 = ldrh [sp[0]]; r2 =
  (s16)*(u16*)(*(GOT 0x7949C → **0x110DAE**) + u16*2) @0x24980; r3 =
  s16 campoB (RAW, sin getStatusValue); comparar con op (tabla
  @0x2497A).
- **Tipo 6 @0x249B0**: r0 = s16 [sp[0]] → `bl searchItemFromInven
  0x6295D` @0x249B6; si != 0: [sp,#0xC] = ldrh [r0,#2] (u16 del ítem);
  r2 = getStatusValue(arg0, campoB); op = campoA ≤ 5; r3 = (s16)[sp,#0xC];
  comparar (tabla @0x24C4A). Si el ítem no existe, [sp,#0xC] queda 0.
- **Tipo 0x11 @0x249E0**: `bl getCurrentTime 0x47D29`; r7 =
  *(u32*)(*(GOT 0x794A0 → **0x10FFF0**) + 0xC) @0x249EE; r0 =
  getStatusValue(arg0, campoB); campoA ∈ {2,4,5}: **2** → pasa si
  r7 ≥ r0 @0x24A18-1E; **4** → pasa si r7 ≤ r0 @0x24A10-14; **5** → pasa
  si r7 < r0 @0x24A08-0C; otro campoA → 0x24D02 (avanza).
- **Tipo 0x12 @0x24C22**: r7 = ldrh [sp[0]] (u16 ≤ 0xB por guard beq/bhi
  @0x24C36); r2 = getStatusValue(arg0, campoB); op = campoA ≤ 5; r3 =
  *(u32*)(*(GOT 0x794B4 → **0x11BBC4**) + r7*4) @0x24C44 (tabla de
  punteros/valores u32); comparar r3 vs r2 (tabla @0x24C4A).
- **Tipo 0x16 @0x24C74**: r2 = getStatusValue(arg0, campoB) con patrón
  doble llamada: `movs r2,#1` @0x24C7E tras la 1.ª llamada; si ret==0 →
  r2 queda 1 (@0x24C82 beq 0x24C90); si ret!=0 → 2.ª llamada (resultado
  descartado) y `movs r2,#0` @0x24C8E. CampoA (ldrsh [r6]) debe ser 0
  (@0x24C98-9A: cmp #0; bne→0x24D02 avanza); u16 = ldrh [sp[0]]
  sign-ext; r3 = *(u8*)(*(GOT 0x794B8 → **0x110C50**) + (s16)u16)
  @0x24CFC (cola común 0x24CF6); @0x24CFE: r3 == r2 → avanza; r3 != r2 →
  0x24D22 con r7 = campoA = 0 → return 0.
- **Tipo 0x19 @0x24CCC**: MISMA estructura que 0x16 (patrón doble llamada
  con r2=1/0 @0x24CD6-E6; campoA == 0 exigido @0x24CF0-2; cola común
  0x24CF6) pero la tabla de bytes es *(GOT 0x794C0 → **0x10E9A5**)
  @0x24CF4 (0x16 usa 0x110C50). Iguales → avanza; distintas → return 0.
- **Tipo 0x1A @0x24A20**: si campoA != 0 → avanza (0x24D02) sin mirar
  nada; si campoA == 0: r2 = s16 [sp[0]]; r3 = (s8)*(u8*)(*(GOT 0x794A4 →
  **0x11C5A1**)) @0x24A34; @0x24CFE: iguales → avanza; distintas →
  0x24D22 con r7 = 0 (campoA) → return 0.
- **Tipo 0x1B @0x24A3C**: r0 = getStatusValue(arg0, campoB); r7 = s16
  [sp[0]] (selector 0/1/2, otro → 0x24D02); arg2 ([sp,#0x10]) debe ser
  != 0; campoA ∈ {2,5}:
  - sel 0, campoA 5 @0x24A70: r3 = (s8)*(u8*)(*(GOT 0x792F8 →
    **0x123B48**)) − (s8)*(u8*)(*(GOT 0x792E4 → **0x123B49**)); r0 > r3 →
    avanza; si no → 0x24D22 con r7=0.
  - sel 0, campoA 2 @0x24A8C: igual pero r0 ≤ r3 → avanza; si no →
    `movs r1,#6; bl putNewAlert 0x4B351(6)` @0x24AA6-AC y 0x24D22
    (r7=0).
  - sel 1, campoA 5 @0x24AC4: r2 = (s8)*(u8*)(*(GOT 0x794A8 →
    **0x122E06**)); cae al tramo común 0x24B0E con tabla *(GOT 0x794AC →
    **0x122E07**): r3 = (s8)*[0x122E07] − r2; r0 ≤ r3 → avanza; si no →
    `movs r1,#0xD; bl putNewAlert(0xD)` @0x24AEA-BC → 0x24D20 (return 0).
  - sel 1, campoA 2 @0x24AD0: r0 > (s8)*[0x122E07] − (s8)*[0x122E06] →
    avanza; si no → putNewAlert(0xD) @0x24AEA → 0x24D20.
  - sel 2, campoA 5 @0x24B04: r2 = (s8)*(u8*)(*(GOT 0x79310 →
    **0x120644**)); r3 = (s8)*(u8*)(*(GOT 0x794B0 → **0x120645**)) − r2;
    r0 ≤ r3 → avanza; si no → 0x24D22 (r7=2).
  - sel 2, campoA 2 @0x24B20: r0 > r3 → avanza; si no →
    `movs r1,#0xC; bl putNewAlert(0xC)` @0x24B3A-3C → 0x24D20.
- **Tipo 0x22 @0x24CA0**: campoA (ldrsh [r6]) != 0 → avanza (@0x24CA4-6:
  cmp #0; bne→0x24D02); campoA == 0: r7 = u16 [sp[0]] (@0x24CAA); r7==0 →
  r3 = *(u8*)(*(GOT 0x794BC → **0x1164FC**)) @0x24CB4: byte == 0 → avanza
  (@0x24CB8 beq→0x24D02); byte != 0 → 0x24D22 con r7=0 → return 0;
  r7==1 → r7 = *(u8*)0x1164FC @0x24CC4: byte != 0 → avanza (@0x24CC8
  bne→0x24D02); byte == 0 → 0x24D22 con r7 = 0 (byte) → return 0; otro
  r7 → avanza.
- **Tipo 8 @0x24B74**: r3 = getStatusValue(arg0, campoB); u16 =
  ldrh [sp[0]] ≤ 0xB (guard @0x24B86-8A); switch uqi 12 entradas (tabla
  @0x24B90, idx = u16):
  - **op 0** @0x24B9C: idx2 = campoA − 2, exigido ≤ 3 (@0x24BA0-A4
    subs/cmp/bls; otro → avanza); r2 = *(u32*)(*(GOT 0x79380 →
    **0x110AEC**)) @0x24BAC (valor de comparación, leído de la global);
    switch uqi 4 entradas (tabla @0x24BB2, **idx = idx2 = campoA−2**):
    0→≤, 1→<, 2→≥, 3→> comparando r3 (getStatusValue) vs r2.
  - **op 4** @0x24BB6: campoA ∈ {2,5} (otro → avanza): ==2 → r2 =
    (s16)*(u16*)(*(u32*)(*(GOT 0x79318 → **0x11181C**)) + 0x90)
    @0x24BD2-DE y comparación ≤ (@0x24BDE b 0x24C56: avanza si r3 ≤ r2);
    ==5 → mismo r2 @0x24BC4-D0 y comparación > (@0x24BD0 b 0x24C5C:
    avanza si r3 > r2).
  - **op 10** @0x24BE0: campoA ∈ {0,1}: 0 → `bl isRecipeAll 0x64FC1`
    @0x24BF0 → 0x24C10: ret != 0 → avanza; ret == 0 → r7=0 → return 0;
    1 → ídem → 0x24C1C: ret == 0 → avanza; ret != 0 → 0x24D20 (return 0).
  - **op 11** @0x24BFC: campoA ∈ {0,1}: 0 → `bl isCardAll 0x64FDD`
    @0x24C0C → 0x24C10 (ret != 0 → avanza); 1 → ídem → 0x24C1C (ret==0 →
    avanza).
  - **ops 1-3, 5-9** → 0x24D02 (avanzan sin condición).

### §101.4 — cierre del ciclo de eventos y verificación

Cadena completa documentada: putEvent (§92.10, 39 productores) → anillo
@mapa+0x5470 → runEvent 0x276E1 (§94.6) → runEventOneLine 0x275B9
(§94.7, matching 6 s16 + checkEvent) → **checkEvent 0x24891 (esta
sección)**: sub-condiciones con getStatusValue/searchItemFromInven/
getCurrentTime/isRecipeAll/isCardAll/putNewAlert y 4 tablas de datos
(0x110C6E, 0x110DAE, 0x11BBC4, 0x123B48/49, 0x122E06/07, 0x120644/45,
0x1164FC, 0x110C50, 0x11C5A1, 0x110AEC, 0x11181C+0x90, 0x10FFF0+0xC).
Oráculo: `tools/c05_u422_audit.py` — tabla uhi 32 h + 4 tablas uqi +
targets + 12 insn clave, byte a byte contra el .so.

## §102 u-D3 (DELTA) — optionDataKey 0x2d661 (188 B, 0x2d660..0x2d713, dynsym) insn a insn + erratas del port optionsmenu_key

Re-trazado capstone + literales GOT resueltos via ancla r4 = 0x2d66c + 0x4c848
= 0x79eb4 (ldr r4,[pc,#0x150] @0x2d662 lit @0x2d7b4; add r4,pc @0x2d668) y
R_ARM_RELATIVE de .rel.dyn (addend = palabra en el slot). Cola Fase 2 [C05]
Banda 2 flujo options (reclamo AVISOS 02:05 UTC).

- **Gate** @0x2d66a-72: r3 = *(u8*)*(GOT 0x79254 = 0x1066f8) (draw_flag del
  popup, globals.md fila 0x1066f8): si == 0 → return SIN procesar la tecla.
  El port NO modela este gate (su optionsmenu_key sale con key == 0):
  adaptacion del menu extendido del port (paginas PORT/KEYS sin equivalente
  asm) — PENDIENTE decidir con COORD si el gate se cablea al estado de
  popup del port.
- **Switch de tecla (r0)** @0x2d674-0x2d6b8 (r0 = key, s32):
  - -1 y 0x32 → 0x2d6bc cursor ARRIBA: c = (c == 0) ? 3 : c - 1 (wrap fijo
    0..3, NO n filas del port).
  - -2 y 0x38 → 0x2d6c8 cursor ABAJO: c = (c == 3) ? 0 : c + 1.
  - -3 y 0x34 → 0x2d6da CONFIRMO PLANO: switch case_uqi 0x6e990 (bl
    @0x2d6e4, tabla @0x2d6e8 = 10 1a 02 04) sobre cursor (ldrsb, bhi return
    si > 3): cursor 0 → toggle *(u8*)0x106749 (GOT 0x79330); 1 → toggle
    0x10e99a (GOT 0x79340); 2 → toggle 0x10673e (GOT 0x79344); 3 → toggle
    0x10673d (GOT 0x79348). SIN llamadas de audio en NINGUN caso.
  - -5, -4, 0x35 y 0x36 → 0x2d6f4 AJUSTE (mismo toggle + efectos): switch
    case_uqi (bl @0x2d6fe, tabla @0x2d702 = 03 0d 0f 2d 35) sobre cursor
    (bhi return si > 4 — hay 5 filas en el original): cursor 0 → 0x2d708
    toggle 0x106749; 1 → 0x2d71c toggle 0x10e99a; 2 → 0x2d720 toggle
    0x10673e + efectos: si quedó 0 → bl 0x6c124 @0x2d756 (BGM_StopMusic);
    si quedó != 0 → si (s8)*(u8*)0x10ea41 (GOT 0x793d4) == 9 @0x2d738: r0 =
    (s16)*(0xbe2d6 + 0x24 * (s16)*(u16*)0x110efe (GOT 0x79324)) — tabla de
    tracks; sino r0 = 0; bl play(r0, 1) 0x58a20 @0x2d7ac; 3 → 0x2d75c toggle
    0x10673d: si quedó 0 → return; sino bl play(0x1b, 0) @0x2d7ac (vía
    0x2d7aa); 4 → 0x2d76c toggle 0x106739 (GOT 0x79358; globals.md: gate 1
    del bloque final del paso 8 del loader).
  - -0x10 y 0x30 → 0x2d778 BACK: r3 = *(u32*)*(GOT 0x793d0 = 0x106758)
    (gamePlayStatus): si == 1 → bl setGameStatusGameMenu(7) 0x29eac
    @0x2d78a y *cursor = 2; si == 4 → bl 0x2cbb0(7, 0) @0x2d798 y
    *(u8*)0x10ea3e (GOT 0x796f0) = 1; luego SIEMPRE bl saveOption 0x49914
    @0x2d7a4 y bl play(0x1c, 0) 0x58a20 @0x2d7ac.
  - otra tecla → return.

**Erratas del port (port/src/optionsmenu.c optionsmenu_key, pagina GAME,
contra este trazado):**

1. Teclas -3/0x34 NO existentes en el port: el asm tiene CONFIRMO PLANO
   (toggles sin audio) distinto del ajuste con efectos. El port usa -5/0x35
   (con audio) como unica via de toggle: jugar -3/0x34 en el binario NO
   dispara audio; en el port si.
2. Teclas 0x36/-4 no aceptadas como ajuste (el asm las iguala a 0x35/-5).
3. Wrap de cursor: asm fijo 0..3 (up 0->3, down 3->0); el port usa n filas
   de la pagina (extension documentada del menu del port — las paginas
   PORT/KEYS no existen en el binario).
4. Fila 4 del asm (solo via 0x35/0x36) togglea 0x106739; el port la usa
   como salto a pagina PORT (extension).
5. Gate del popup draw_flag 0x1066f8 no modelado (ver arriba).
6. BACK: asm ramifica por gamePlayStatus (1 → setGameStatusGameMenu(7) +
   cursor=2; 4 → 0x2cbb0(7,0) + *(u8*)0x10ea3e = 1) y SIEMPRE saveOption +
   play(0x1c); el port unifica en pending=1 + settings_save + play(0x1c)
   (adaptacion, mismo efecto observable en la rebanada del port).

Estado (u-D5, jornada 2): trazado y erratas DOCUMENTADOS y ERRATAS 1-2
CORREGIDAS en el port: optionsmenu_key ahora ramifica la pagina GAME por
asm — -3/0x34 = confirmo PLANO sin audio (opt_activate_plain: toggles filas
0..3, fila 4 no-op) y -5/-4/0x35/0x36 = ajuste con efectos (opt_activate).
Golden espejo state-machine: tests/optionskey_golden.c + optionskey_test.py
(8 casos x2 configs, stubs enlazados de audio/settings/strtable, espejo
Python independiente del switch del asm). NOTA nueva errata detectada al
portear: el play(track,1) del ajuste fila 2 va en el asm condicionado a
(s8)0x10ea41==9; el port lo reproduce incondicional (0x10ea41 no existe en
el port) — adaptacion documentada, cierto en el contexto options. PREGUNTA
ref: rayapp.c — rayapp mapea flechas SA_LEFT/SA_RIGHT a -3/-4 (OPT_KEY_*);
con la correccion, en la pagina GAME esas teclas siguen el asm (plano/
ajuste); si el COORD prefiere otro mapeo de flechas, es de su carril.

## §103 (u-D4) — createChangePaletteImage @0x601d4 — trazado insn a insn (capstone, 0x601d4..0x6027e)

Firma real: `createChangePaletteImage(res_map r0, res_png r1, palId r2)`.
El recurso r1 es el PNG (de el salen PLTE_POS/PLTE_COUNT); r0 es el MAPA de
paletas. Los 10 callers (0x436ee, 0x438ee, 0x43aec, 0x43d0a, 0x43f48,
0x44168, 0x44384, 0x445c4, 0x447ea, 0x44a08) pasan dos buffers con rutas
sprintf-cadas (sp+0x6c y sp+0x2c) y el id de variante (ldrsb/ldrsh del slot).

Flujo:
- 0x601d8-0x601e2: r4=0; r5=res_map; r6=palId; r0=res_png;
  sp[8]=sp[0xc]=0 (out-params de FILE_GetResourceData).
- 0x601e4 `cmp r2,r4; bge`: palId < 0 → 0x601e8 `bl 0x1b490`
  JNI_CreateImage(r0=res_png, r1=res_png) — r1 llega sin reasignar (quirk
  del compilador; r1 = res_png desde la entrada) — y return r0 @0x6027c.
  Imagen SIN cambiar paleta.
- 0x601f0 `bl 0x6c20c` FILE_GetResourceData(res_png, &sp[8]) → resultado
  (handle) a sp[4] @0x601f8.
- 0x601fa `bl 0x6c20c` FILE_GetResourceData(res_map, &sp[0xc]) → resultado
  descartado.
- 0x60200 `bl 0x6bec0` PNG_Get_PLTE_POS(png) → r5. Walk de chunks desde 8:
  type en pos+4..7 comparado byte a byte ('P','L','T','E'); siguiente =
  pos + PNG_ReadInt(png,pos) + 12 (helper 0x6bea8).
- 0x6020a `bl 0x6befc` PNG_Get_PLTE_COUNT(png, pos) → r7 =
  PNG_ReadInt(png,pos)/3 con __aeabi_idiv (CON signo) 0x6e9b8: devuelve
  Nº de colores, no bytes.
- 0x60212-0x6021a: r0 = map; n = (s8)map[4] (ldrsb) → ip; r3 = map.
- Loop 0x6021e..0x6023c (k = r4): id = (s8)map[5+5k]; sin match → k+1 y
  r3 += 5; con match → off = UTIL_ByteToInt(map, 5k+6) @0x60230 `bl
  0x6bd74` y break. Sin match global → off = 0 @0x6023e (quirk: copia
  desde el header del mapa).
- 0x60240-0x60250 `blx 0x1ad04` memcpy(png + pos + 8, map + off, 3*count)
  — 3*count = longitud del chunk PLTE en bytes.
- 0x60254 `bl 0x6bf3c` PNG_Write_CRC(png, pos): crc32 zlib (0x6bf0c, tabla)
  sobre type+data, escrito BE (0x6be94) en png+pos+8+len.
- 0x6025c-0x60260 `bl 0x1b698` JNI_CreateDataImage(png, sp[4]=handle) → r4.
- 0x60264-0x6026a: `movs r1,#0; bl 0x6bd74` UTIL_ByteToInt(map, 0) con
  resultado DESCARTADO (código muerto observable del asm; la función es
  pura: sin efecto).
- 0x6026e/0x60274 `bl 0x6bfc4` MC_knlFree(map); MC_knlFree(png); return r4.

Dynsym verificado (bit Thumb): 0x1b491 JNI_CreateImage, 0x1b699
JNI_CreateDataImage, 0x6c20d FILE_GetResourceData, 0x6bec1
PNG_Get_PLTE_POS, 0x6befd PNG_Get_PLTE_Count, 0x6bf3d PNG_Write_CRC,
0x6bd75 UTIL_ByteToInt, 0x6bfc5 MC_knlFree, 0x6bea9 PNG_ReadInt.
PNG_ReadInt 0x6bea8 == UTIL_ByteToInt 0x6bd74: codigo identico byte a byte
(BE32 con PRIMER byte con signo).

Port: `atlas_create_change_palette_image` (port/src/atlas.c) 1:1 con env
AtlasPalEnv (hooks JNI). Golden: tests/changepal_golden.c +
tests/changepal_test.py (4 casos x2 configs, espejo Python independiente
con zlib.crc32). Errata corregida: la cita previa "@0x701d4" en atlas.c
eran las columnas ELF/Ghidra cruzadas (0x601d4 ELF / 0x701d4 Ghidra).
La rutina host load_png_with_variant de atlas_load_variant usa el MISMO
layout de mapa, ahora verificado insn a insn.

## §104 (u-D6) — paintGame2 @0x22ec4 + paintGame @0x230e4 — trazado insn a insn (capstone)

paintGame2 (0x22ec4..0x22f6a):
- 0x22ec6: ancla r4 = *(0x22f6c) + 0x22ed2 = 0x79eb4 (pc SIN align-down,
  mismo metodo §102; verificado: los 5 slots cogen R_ARM_RELATIVE=23 en
  direcciones PARES).
- 0x22ecc-0x22ed8: r0 = *(u32*)*(GOT 0x793d0 -> 0x106758) (gamePlayStatus);
  r0 -= 1; cmp #3; bhi default; switch case_uqi 0x6e990 con tabla
  @0x22ede = 26 02 05 08 (target = tabla + 2*byte):
  - playStatus 1 (idx 0, 0x26 -> 0x22f2a): bl openPaint 0x40ccc.
  - playStatus 2 (idx 1, 0x02 -> 0x22ee2): bl gamePlayingPaint 0x55f80.
  - playStatus 3 (idx 2, 0x05 -> 0x22ee8): bl drawLoadStatus 0x22a00.
  - playStatus 4 (idx 3, 0x08 -> 0x22eee): arbol sobre r3 = (s8)*(u8*)
    *(GOT 0x793d4 -> 0x10ea41) — NO gameMenuStatus (errata de la cabecera
    vieja de boot.h; el gate (s8)0x10ea41==9 del BGM en §102 usa el MISMO
    global): gameMenuPaint 0x420b8 si el byte ∈ {0,1,2,4,5,0x15,0x1b,
    0x1d,0x21,0x22} (arbol 0x22eee..0x22f24: ==0x15 directo; <0 -> playing;
    0..2 -> menu; 3 -> r2=-1 -> playing; 4/5 -> menu; 0x16..0x1a/0x1c ->
    playing; 0x1b -> menu; 0x1d -> menu; >0x1d: byte-0x21 <= 1 ->
    0x21/0x22 menu, resto playing), gamePlayingPaint 0x55f80 en los demas.
  - default (playStatus 0 o >4): sin pintor.
- 0x22f2e: bl drawFrontScreenEffect 0x67a04 SIEMPRE (todas las rutas).
- 0x22f32-0x22f46: r3 = *(u8*)*(GOT 0x7943c -> 0x106701) (fade byte); si
  !=0 decrementa; strb SIEMPRE; si queda 0 (o ya era 0) -> *(u8*)*(GOT
  0x7940c -> 0x106700) = 0.
- 0x22f4e-0x22f5c: *(u8*)*(GOT 0x79440 -> 0x110004) = 1 SIEMPRE;
  *(u8*)*(GOT 0x79254 -> 0x1066f8) = 0 SIEMPRE (el popup draw_flag que
  gatea optionDataKey §102).
- 0x22f5e-0x22f66: bl drawTouchEffect 0x22e6c; bl initTouchEvent 0x22e50;
  bl play2 0x58b64; pop.

paintGame (0x230e4..0x230fe): push; bl paintGame2 0x22ec4; r3 = *(u8*)*
(lit 0x23100 + 0x230f0 = GOT 0x79450 -> 0x10fedc); si !=0: =0 y bl
spawnMyUnit 0x5b898; pop.

Dynsym: 0x40ccd openPaint, 0x55f81 gamePlayingPaint, 0x22a01
drawLoadStatus, 0x420b9 gameMenuPaint, 0x67a05 drawFrontScreenEffect,
0x22e6d drawTouchEffect, 0x22e51 initTouchEvent, 0x58b65 play2, 0x5b899
spawnMyUnit, 0x6e991 __gnu_thumb1_case_uqi.

Port (u-D6): boot_paint_game2 / boot_paint_game en port/src/boot.c con
BootPaintState (globals mapeados a campos) + BootPaintEnv (hooks de los 9
painters); boot_frame mantiene su rebanada contextual (playStatus 3 ->
draw_load_status, resto open_paint: adaptacion documentada del arranque).
Golden: tests/paintgame_golden.c + tests/paintgame_test.py (11 casos x2
configs: 5 rutas del switch + arbol 0x10ea41 7/3/0x15 + default + fade
1/3 + spawn on/off; espejo Python independiente).

## §105 (u-D7) — GameMainInit @0x23098 — re-trazado + golden espejo

GameMainInit (0x23098..0x230c6): push {r3,lr}; 4 pares ldr-lit/add r3,pc
(pc SIN align-down: lits 0x230c8/0x230cc/0x230d0/0x230d4 con bases
0x2309c/0x230a4/0x230ac/0x230b4 -> GOT 0x791f8/0x79200/0x791f4/0x791fc,
contenido del .got verificado por reloc: SCRWIDTH 0x1ec190, SCRHEIGHT
0x1ec18c, REAL_LCD_WIDTH 0x1ec1a0, REAL_LCD_HEIGHT 0x1ec19c); r0..r3 =
*(u32*) de cada uno; bl GL_Init 0x6c7b0 (0x230ba); bl GL_FontInit 0x6c2b8
(0x230be); bl startGameInit 0x22934 (0x230c2); pop.

startGameInit @0x22934 (re-verificado insn a insn): setLocaleType 0x1cdb8
(strb del retorno en global @0x22946, via GOT); setDeviceType(3) 0x6c0a0;
cero de contadores; GRP_Init 0x697b4; getVibLevel 0x58c7c; 0x96=150 y
byte 1 a globals (0x22966-0x2297a); setPhoneInfo 0x60198;
initGameNetworkFile 0x6b498; initFunction 0x225b0; initSound 0x5888c;
loadOption 0x4f0d4; ldrb del locale + cmp #1: ==1 -> setGameStatusGameMenu(1) 0x29eac, resto -> r0=4 y setGameStatusGameMenu(4); movs
r0,#1; bl setGamePlayStatus 0x22850; MC_fsIsExist 0x6c00e con string
.rodata (pc-rel 0x229a2). Los init de dispositivo/red no son observables
en host (adaptacion, igual que boot_init u96).

Entre GameMainInit y paintGame: updateGame @0x230d8 = updateTimeCount
0x22d40 + updateGame2 0x22d0c (nombres por dynsym; ya citado en boot.h).

Port (u-D7): boot_game_main_init en port/src/boot.c con GameMainInitState
(4 dimensiones + locale + game_menu_status + game_play_status) y
GameMainInitEnv (hooks gl_init/gl_font_init); slice observable de
startGameInit inline (boot_set_locale_type + menu 1/4 + play 1).
Golden: tests/gamemaininit_golden.c + tests/gamemaininit_test.py — 4
casos (ko->menu 1, ja->2/menu 4, en->0/menu 4, sizes con dims no
default), espejo Python independiente. 4/4 OK (stubs de audio embebidos
en el driver, sin dependencias de /tmp).

## §106 (u-D8) — drawMainMenuOption @0x2d8bc — trazado insn a insn + golden espejo

drawMainMenuOption (0x2d8bc..0x2d92c):
- 0x2d8be-c8: drawGameUIWidthBox 0x61964 con (r0=0, r1=0x14, r2=0x96,
  r3=0, [sp]=0x11) — 5º argumento en pila (0x2d8c6 str r3,[sp]).
- 0x2d8ce-d0: GRP_SetColor 0x69228 con literal absoluto @0x2d930 =
  0x94a6c4 (sin pc-rel; ya definido como OPT_COL_TITLE en optionsmenu.c).
- 0x2d8d4-d6: GL_SetFontType 0x6c278(3); 0x2d8da-e4: GL_DrawString
  0x6c414("Y_STR_2" .rodata 0x75dd3 via lit 0x2d934 + pc 0x2d8e8, 0x4b,
  0x1e, r3=4); 0x2d8e8-ea: GL_SetFontType(2); 0x2d8ee: drawCancelButton
  0x60bdc.
- 0x2d8f2-fc: gate ldrb sobre GOT 0x796a8 -> optionMenuDepth 0x10ea5d
  (dynsym con nombre): ==1 -> continua; !=1 -> pop 0x2d92c.
- Rama depth==1 (0x2d8fe-28):
  - drawOptionData 0x2944c(r0 = *(u32*)0x1ec188 (CX, GOT 0x79210) - 0x8c,
    r1 = *(u32*)0x1ec184 (CY, GOT 0x79214) - 0x54, r2 = (s8)*(u8*)
    0x10edf1 (GOT 0x7925c, ldrsb @0x2d910 CON signo)).
  - 0x2d920-28: adds r0,r4 (r4 = EL PUNTERO 0x10edf1, no el valor) ->
    optionDataTouch 0x2d7e8 y optionDataKey 0x2d660 reciben &global.
- Pool de literales 0x2d92e-0x2d962; siguiente funcion @0x2d978.

Port (u-D8): opt_paint_main_menu_1to1 en port/src/optionsmenu.c con
OptMainMenu1State (depth/cx/cy/loader_arg) + OptMainMenu1Env (hooks de
las 8 llamadas). optionsmenu_paint (la pantalla real) sigue siendo
adaptacion con layout ajustado por el usuario — esta replica es el
espejo 1:1 del ELF para el golden.
Golden: tests/optmainmenu_golden.c + tests/optmainmenu_test.py — 3
casos x2 configs (depth1 completo con offsets 480-0x8c/320-0x54,
depth0 early-exit, neg_arg 0xfb -> -5 por el ldrsb; stubs embebidos),
espejo Python independiente. 6/6 OK.

## §107 (u-D9) — drawNewGame @0x3af70 — trazado insn a insn + golden espejo

drawNewGame (0x3af70..0x3b050):
- Titulo identico a drawMainMenuOption §106: drawGameUIWidthBox
  (0,0x14,0x96,0,[sp]=0x11) 0x61964; GRP_SetColor(0x94a6c4, literal
  @0x3b054); GL_SetFontType(3); GL_DrawString("KEY_STR_0" via lit
  0x3b058 + pc 0x3af9a, 0x4b, 0x1e, 4); GL_SetFontType(2).
- Ancla: r4 = *(0x3b05c) + 0x3afac = 0x79eb4 — la MISMA base GOT que
  paintGame2 §104; los offsets [r4, lit] son NEGATIVOS (sign-extend:
  0xfffff35c = -0xca4 etc.). Los slots con pc=+0x100 dan globals
  equivocados (cardInvenMaxSize etc.); verificado con el pc correcto:
  CX 0x1ec188 (GOT 0x79210), CY 0x1ec184 (0x79214), savePos 0x110a22
  (0x79278), 0x10edf1 (0x7925c), baseImg 0x11c7b4 (0x792bc).
- Bucle 3 slots (r6 = i 0..2, r5 = y = CY-0x71, +0x54 por iter):
  drawGameUIBox 0x61670(CX-0xa0, y, 0x140, 0x50, [sp]=0, [sp+4]=0);
  GRP_SetColor(0xffffff, literal @0x3b068); r3 = ldrsh [savePos + i*2]
  (0x3afe6): != -1 -> drawSaveSlot 0x3ad84(CX, y+0xc, (s8)i) 0x3aff6;
  == -1 -> GL_DrawString("Empty" via lit 0x3b070 + pc 0x3b006, CX,
  y+0x28, 4) 0x3b008.
- Bucle resaltado (r5 = i 0..2, r6 = y = CY-0x2b, +0x54 por iter):
  ldrb r3,[0x10edf1] RELEIDO cada iteracion (0x3b026); si i == ese byte:
  GRP_DrawImage 0x6964a(r0 = *(u32*)(baseImg + 0x18) (0x3b034),
  r1 = CX-0x74 ([sp,0xc] = (CX-0xa0)+0x2d-1), r2 = y, [sp]=0) 0x3b03a.
- drawCancelButton 0x60bdc (0x3b04a); pop. Pool 0x3b052-0x3b078.

Port (u-D9): mainmenu_paint_new_game_1to1 en port/src/mainmenu.c con
MainMenuNewGameState (cx/cy/save_pos[3]/p_10edf1 puntero por la
relectura/base_img) + MainMenuNewGameEnv (hooks de las 8 llamadas).
Golden: tests/newgame_golden.c + tests/newgame_test.py — 3 casos x2
configs (full 3 slots, empty1 con -1 -> Empty, hl2; ASAN limpio tras
dar a base_img un struct con img en +0x18), espejo Python independiente.
6/6 OK.

## §108 (u-D10, WIP) — BGM_PlayMusic @0x6c0fe + BGM_PauseMusic @0x6c106

BGM_PlayMusic (0x6c0fe..0x6c104): push {r3,lr}; bl JNI_StartBGMSound
0x1c470 (0x6c100); pop. JNI_StartBGMSound (0x1c470..): wrapper JNI
(vtable +0x10 del env, string, r7 = 0xe2*2 = 0x1c4) — no observable en
host; el arranque real del BGM en el port es audio_play_bgm.
BGM_PauseMusic (0x6c106..0x6c108): bx lr — NO-OP puro (el asm no toca
ningun global).
0x6c168 = BGM_GetSoundNumber (no PauseMusic; filas cruzadas de la
columna Ghidra ya resueltas en la matriz): getter de m_nBGMSoundNumber
0x1ea138 (GOT 0x79e58), ya con golden soundq.
Port (u-D10): audio_bgm_play_music_1to1 (hook JNI) + audio_bgm_pause_
music_1to1 (no-op) en port/src/audio.c; golden WIP tests/bgmpause_*
(no ejecutable sin RAYLIB_HOME — ver ESTADO-BRAVO u-D10).

## §109 (u-D11) — clúster GL_CreateTextTexture @0x6cb58 / GL_CreateMultiTextTexture @0x6cb9c / helper packColorFields @0x6cb1c — trazado insn a insn + golden espejo

GL_CreateTextTexture (0x6cb58..0x6cb8e, Thumb, capstone fresco):
push {r4,r5,r6,lr}; r6=r0, r4=r1, r5=r2. Tres literales GOT (pc-relative
@0x6cb5a/68/70) -> r0/r1/r2 = *gotA/*gotB/*gotC; bl 0x6cb1c. Luego
r2=r5, r1=r0, r0=r4 -> bl 0x1b748; r1=r0, r0=r6 -> bl 0x6c8a8; pop.
Forward de 3 args: pack -> tex1(arg1, pack, arg2) -> tex2(arg0, tex1).
GL_CreateMultiTextTexture (0x6cb9c..0x6cbde): push {r0,r1,r2,r4,r5,r6,r7,lr}
(32 B de stack); r7=r0, r4=r1, r5=r2, r6=r3. Mismo 0x6cb1c(*gotA,*gotB,
*gotC). luego [sp]=3 (constante) y [sp+4]=[sp+0x20] = 7o arg del caller
(recountado tras los 8 regs apilados); r2=r5, r1=r0, r0=r4, r3=r6 ->
bl 0x1b808 (7 args); r1=r0, r0=r7 -> bl 0x6c8a8; pop {r1,r2,r3,r4,r5,r6,r7,pc}.
Forward de 7 args con constante 3 y el arg de stack re-enviada.

Helper packColorFields (0x6cb1c..0x6cb50): r6=r0, r4=r1, r0=r2;
tres cadenas JNI (ldr r1, lit; blx 0x6f5cc; blx 0x6f9c0) con r0 = objeto
(f3, f2, f1 en ese orden) devuelven los campos int. r5=f3; r4=f2<<8
@0x6cb3e; r4=r5|r4 @0x6cb4a; r0=f1<<16 @0x6cb4c; r0=r0|r4 @0x6cb4e.
Resultado: (f1<<16)|(f2<<8)|f3 en 32 bits SIN mascaras de 8 bits —
quirk 1:1: desbordes de f1/f2/f3 se OR-an a bits altos (OR, no suma;
verificado en golden or_mezcla: 1,0x100,0x10000 -> 0x00010000).

0x1b748/0x1b808: cadenas JNI (env vtable +0x10, slot 0xe2*2=0x1c4) con
path de error r0=4 @0x1acc8 — middleware no observable en host.
0x6c8a8: creacion de textura GL con strings de error .rodata — middleware
no observable en host. El port sustituye el render de texto del sistema
Android por fuente propia (mainmenu.h/selecthero.h, sustituciones ya
documentadas); NO se portean estas cadenas JNI/GL.

Port (u-D11): uitext_pack_color_fields en port/src/uitext.c/.h — recibe
los tres campos ya leidos; el pack es identico 1:1.
Golden: tests/texturecluster_golden.c + tests/texturecluster_test.py —
10 casos x2 configs (-O2 y ASAN+UBSan), espejo Python independiente:
20/20 OK. Cubre colores planos + desbordes (g/b/r) + OR-mezcla.
Filas matriz 0x6cb58/0x6cb9c: wrappers exteriores declarados no
observables en host (sustitucion documentada), el golden cubre el
helper 0x6cb1c que si es portable.

## §110 (u-D12, doc) — GL_DrawMultiString @0x6c4f4: NO portable en host (hallazgo, sin port)

Trazado parcial capstone fresco 0x6c4f4..0x6c5a0 (u-D12, jornada 3):
push {r4,r5,r6,r7,lr}; sub sp,0x34; guarda r3@[sp+0x20], r1@[sp+0x28],
r2@[sp+0x2c]; bl 0x6c288 -> r7 (indice de fuente); bl 0x1cc74 (get
string) -> ldrb primer byte; si 0 -> cola 0x6c5d0. Indice de tabla:
r6 = r7*0x101; r6 = r6*2 + r7 = r7*0x203; r6 *= 4 -> r7*0x80c
(record de 0x80c bytes); r3 = tabla + r6 + 0xc. Si el string no vacio:
blx 0x1ad1c/0x1ad28 (cadenas JNI) y bl 0x6cb9c (GL_CreateMultiTextTexture
@0x6cb9c, §109) con computacion de avance por metricas (ldrb [r5],
rsbs/adcs/subs, muls por [sp+0x48] y [sp+0x20]). Cola: bl 0x6cc84/
0x6cc9a/0x6cc9e (middleware de textura) + 0x6ce88 con literal 0xfc<<0x16.

Conclusion: la funcion DELEGA el render y el wrap en 0x6cb9c y en
cadenas JNI/GL (0x1ad1c/0x1ad28/0x6cc84/0x6cc9a/0x6cc9e) — middleware no
observable en host, igual que §109. El port sustituye el wrap por
partir por palabras (~30 caracteres, max 5 lineas, selecthero.h) —
sustitucion ya documentada. NO se portea 1:1 en host; lo que queda
PENDIENTE es la evidencia del lado Java (classes.dex) si COORD quiere
verificar el wrap real del sistema. Sin port, sin golden: unidad
documental honesta.
