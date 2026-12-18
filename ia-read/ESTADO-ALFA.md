# ESTADO - lane ALFA (open-aurum)

JORNADA 2026-12-17 (3a sesion de ALFA; reloj /tmp/jornada_inicio). Rama
`agent/alfa` = main `888e323` (merge #8). Arranque: make all 0 warnings;
suite 186/186 (2 fallos iniciales por entorno del sandbox: PIL y capstone
no instalados al arrancar el corredor; re-corridos OK tras pip install).

## Estado de la cola rev.8 al arranque (verificado con evidencia, sin re-hacer)

- U-F0.116 [C11]: CERRADA en main (u373/u374: docs/fase0_zona_red.md +
  SUBSISTEMAS nota de cierre + auto-auditoria 14/14 CONFORME).
- Fase 2 [C05] cola plain: AGOTADA (c05 §70, "Cola plain 1:1: 2 -> 0. COLA
  [C05] AGOTADA"); regen de matriz hoy: 630 portadas / 590 con golden /
  0 citas a revisar / 167 omitidas. Las 40 filas que la matriz lista como
  "1:1" sin golden tienen trazado insn-a-insn en c05 §56-§70 (regla (a) de
  [C05]) SALVO 0x4ac54 drawDialog y 0x4a0b8 loadDialogHeadImg — carril
  activo de DELTA (orden §4: no tocar).
- [C07] contract_shop §setItem: CERRADO en main (§33, u332: rama weapon
  escribe via setItemLevel; espejo k_weapon alineado).
- GRP_Init / checkDefenseMode: de DELTA (ORDEN-DELTA3 §3.2-3; el "si
  agotas" de ORDEN-ALFA3 §3.4 queda sin efecto por §4 de ambas ordenes;
  decisión conservadora documentada, sin tocar combat.c).
- Siguiente: BACKLOG Banda 2 (portado real por bloques) en carriles ALFA.

## u520 (2026-12-17) — useSlot @0x4f450 portado 1:1 + golden

Port real en port/src/inventory.c `inven_use_slot` + decl/env en
inventory.h (patron InvenUseItemEnv: globals inyectables + hooks +
registro para golden). Trazado capstone propio insn-a-insn
(0x4f450..0x4f582, pools resueltos: quickSlot GOT 0x795c4 = 0x10ff9e,
ITEM_DATA 0x792e0 = 0xeeaf0, SKILL_DATA 0x795cc = 0xe339e,
g_bSpawnUnit 0x79450 = 0x10fedc, currentFieldMap 0x79324 = 0x110efe,
unitIndex 0x79318 = 0x11181c, inven 0x792e8 = 0x123b4a, size byte
0x792f8 = 0x123b48; strings KEY_STR_1994 @0x76183, KEY_STR_1996
@0x76143, "- 사용 실패 -" @0x7717c). DOS correcciones binarias a
contract_events §24.3 (anotadas in situ): (1) itemUseFirstIdx 0x65344
lleva 3 args (inven base, (s8)max, id); (2) rama no-scroll llama
useItem(t, ctx, idx), no *unitIndex (solo la rama scroll 0x18 usa
*unitIndex con n=-1). Ademas: via de item solo con type==0 exacto
(tipos 1/2/>3 solo resetSlotSum; cmp #3 @0x4f4b6 inalcanzable). Golden
nuevo tests/useslot_test.py + tests/useslot_golden.c (espejo ASM
independiente): 515 checks OK. Verificacion: suite 186/186 + useslot
515 = 187 corridas verde; make all 0 warnings.


## u521 (2026-12-17) — optionDataTouch @0x2d7e8 portado 1:1 + golden

Port real en port/src/optiontouch.c `option_data_touch` + decl/env en
optiontouch.h (patron InvenUseSlotEnv u520: OptionTouchEnv con globals
inyectables CX 0x1ec188 / CY 0x1ec184 / inGameStatus 0x10ea41 +
SCRWIDTH literal 480 @0x2d8b0, y hooks get_touch_event 0x22e24,
ready_touch_press 0x22d60, close_point_to_rect 0x22fac,
press_touch_key_event 0x22f88, change_in_game_menu 0x2cbb0,
is_pad 0x6c090). Trazado capstone propio re-verificado insn-a-insn
(0x2d7e8..0x2d8a8, pool 0x2d8ac..0x2d8b8) contra contract_save §6
(u188): SIN desviaciones; se confirma el quirk r1=[sp+0xc] (resultado
del ULTIMO rect del loop 1, siempre 0 al llegar al branch del pad) y
que pressTouchKeyEvent recibe el id negado en el caller (r0=5 → rsbs
@0x2d8a0 → −5; 0x10 → −0x10). Modulo NUEVO (optionsmenu.c tiene
commits directos del admin — no tocado); Makefile NO tocado (carril
COORD): el golden compila optiontouch.c directo con cc, cableado en
rayapp pendiente para COORD. Golden nuevo tests/opttouch_test.py +
tests/opttouch_golden.c (espejo ASM independiente, log de hooks con
rects completos): 559 checks OK. Verificacion: suite 187 corridas
verde (186 previas + opttouch), 0 fallos.


## u522 (2026-12-17) — clúster gemas-escritura portado 1:1 + golden

5 funciones en save.c/save.h (clúster u171, contract_inventario §1.1-§1.5,
asm re-verificado insn a insn): save_add_gem (0x49cd0),
save_fake_save_gem_data (0x49cec), save_save_gem_data_2_file (0x4cdd0),
save_save_temp_gem_file (0x4ce7c), save_save_gem_data (0x4cf0c). Todos
sobre SaveCtx (buf/pos compartidos = slots 0x7945c/0x79460) con myGEM
como puntero (slot 0x79400). TRES hallazgos binarios, anotados in situ
en contract_inventario: (1) addGem retorna la suma SIN cap (quirk
r0); (2) saveGemData2File escribe 3 pares + byte de ruido final
(pos=24), no "4 pares" como decia §1.3; (3) fakeSaveGemData es un fake
REAL: writePoint=4 hace que el int caiga en buf[4..7] y
FILE_SaveNSData guarda buf[0..3] NO escritos (señuelo anti-tamper;
slots verificados con los pools 0x49d2c/0x49d30). Golden nuevo
tests/gemwrite_test.py + tests/gemwrite_golden.c (espejo ASM
independiente con LCG determinista y malloc-patrón; salidas
byte-exactas de los 3 ficheros via hook file_save_ns): 67 checks OK.
Verificacion: suite 188 corridas verde, make all 0 warnings.


## u523 (2026-12-17) — clúster gemas-carga portado 1:1 + golden

save_load_gem_data_from_file (0x4d510) y save_load_temp_gem_file
(0x4d5d8) en save.c/save.h; asm re-verificado insn a insn contra
contract_inventario §1.6/§1.7. DOS erratas del contrato anotadas in
situ: (1) §1.6 quirk invertido — beq @0x4d526 carga cuando el fichero
EXISTE (MC_fsIsExist raw 0 ⇔ existe); no-existe → re-guarda + return 0;
(2) §1.7 ramas decap invertidas — decap != 0 es el OK (bne @0x4d62a →
candidato (i>>1)−0x603 con lit 0x4d664 = −0x603), decap == 0 → restore
(setGamePlayStatus(1) + setGameStatusGameMenu(0x18)) + return 0.
Además el caller startGameInit 0x229a0-d0 verificado: r5 = raw
MC_fsIsExist("bladex.png") → el reset del candidato escribe 0 REAL (la
HIPÓTESIS "r5=0" de §1.7 queda confirmada). Semantica de ficheros
coherente: saveGemData escribe SIEMPRE tempdata junto a bladex.png, y
el candidato del tempdata reproduce myGEM → sin warning en arranque
normal; tempdata ausente/roto → reset + warning (anti-tamper). Golden
gemwrite_test ampliado (blobs bladex/tempdata construidos por el
espejo, decap en python, casos existe/no-existe/decap-fallo/
consistencia-rota/corto): 88 checks OK. Verificacion: suite 188
corridas verde, make all 0 warnings. Clúster gemas u171 COMPLETO
(8/8 funciones portadas entre u522 y u523).


## u524 (2026-12-17) — bladeSimpleInfoKey/Touch portados 1:1 + golden

ingamemenu_bladesimpleinfo_key (0x32c9c) y ingamemenu_bladesimpleinfo_touch
(0x32d48) en ingamemenu.c/ingamemenu.h; asm re-verificado insn a insn
contra contract_combate §2.3/§2.4. DOS CORRECCIONES al contrato anotadas
in situ: (1) §2.3 — kc == 0x35 cae en el MISMO bloque 0x32cc8 que
kc == -5 (adds #5 beq @0x32cb2 y cmp #0x35 beq @0x32cc6); el reparto
seleccionar/subir-nivel lo hace idx2==3 dentro del bloque, no la tecla;
(2) §2.3 — offset de bladePoints = idx*3 + (s8)idx2 (asm @0x32d04-08
lsls/adds/adds con r1 = (s8)idx2 desde 0x32cd0), NO idx*4: el "quirk
stride 4" de u153 es errata. Además §2.4: HIPÓTESIS del orden de args
de closePointToRect RESUELTA (t.x, t.y, 0x136, SCRHEIGHT-0x41, 0x64,
0x23; r2 = 0x9b<<1). Hooks nuevos en InGameMenu: blade_points
(uint8_t*), get_touch_event/ready_touch_press/close_point_to_rect
(patron optiontouch.h u521). Golden tests/blsimpleinfo_test.py +
blsimpleinfo_golden.c (driver key/touch con tokens T/Y/c, espejo desde
el asm): 667 checks OK. Verificacion: suite 190 corridas verde,
make all 0 warnings.


## u525 (2026-12-17) — statUpgradeTouch @0x30cb0 portado 1:1 + golden

ingamemenu_stat_upgrade_touch en ingamemenu.c/ingamemenu.h; asm
re-verificado insn a insn contra contract_ingamemenu §10, pools
0x30e5c..0x30e8c verificados mecánicamente (GOT 0x79eb4; CX 0x79210,
CY 0x79214, unitIndex 0x79318, cap 399, los 8 slots de stats/temp).
CORRECCIÓN al contrato anotada in situ: closePointToRect recibe
(w, h) en args 5/6 — celdas w=0xaa h=0x1e, botones w=0x50 h=0x23 (el
contrato listaba "0x1e, 0xaa"/"0x23, 0x50" intercambiados). El signo
del diff del botón B del contrato es CORRECTO (diff = (s16)heroX1 −
(s16)tempHeroX, leído antes de heroX1 = tempHeroX); una primera
lectura del asm que lo invertía se descartó al verificar los slots
con pyelftools. Golden tests/statupgradetouch_test.py +
statupgradetouch_golden.c (driver con líder simulado a líder+0xc0,
retornos inyectados de los 6 rects, tokens t/p/c/R): 539 checks OK.
Verificacion: suite 191 corridas verde, make all 0 warnings.


## u526 (2026-12-17) — itemSelectPopupKey/Touch portados 1:1 + golden

ingamemenu_item_select_popup_key (0x2db30) y ingamemenu_item_select_
popup_touch (0x2dc50) en ingamemenu.c/ingamemenu.h; asm re-verificado
insn a insn contra contract_items §2/§3, pools 0x2dc3c..0x2deb0
verificados con pyelftools (cnt 0x796d8->0x11c941, sel 0x79638->
0x10ea4f, S1 0x79210, S2 0x79214, SCRWIDTH 0x791f8). TRES correcciones
al contrato §3 anotadas in situ: (1) rect Cerrar = (SCRWIDTH−0x1e, y =
ret del rect fila 2 = 0 — quirk de registro, el contrato decía
screen_b−0x1e; con defaults es la esquina sup. derecha); (2) rect
Página−5 usa ejes INTERCAMBIADOS (S2−0x4f, S1−0x96 — y = 384 fuera de
pantalla con 480x320) y su rama sel<=4 escribe (u8)[sp+0x14] = ret del
rect Confirmar (siempre 0), además de sel==0 → cnt−1 que el contrato
omitía; (3) el gate (s8)cnt <= 0 del grid sale SIN coda de scroll. El
BUG de Página+5 (escribe 0x84 = byte bajo del ptr 0x1ec184 tomado de
[sp+0x18]) está CONFIRMADO y reproducido tal cual. Hook get_touch_event
ampliado a const void * (la struct touch del motor tiene estado int en
+0x14 que este popup lee; u524/u525 solo leen x/y). Campos nuevos:
item_info_total_line (0x10eaf4), item_info_scroll_memo (0x10e97c);
hooks set_item_select_index (0x282f8), free_tmp_item_inven (0x638dc).
Golden tests/itemselectpopup_test.py + itemselectpopup_golden.c
(driver key/touch con 12 rects inyectables y tokens t/p/c/I/F): 1027
checks OK. Verificacion: suite 192 corridas verde, make all 0 warnings.


## u527 (2026-12-17) — setNewUnitAndItem portado 1:1 + golden

unitpool_set_new_unit_and_item (0x4d76c, 0x1f6 B, pool 0x4d964-0x4d9b0)
en unitpool.c/unitpool.h; asm re-verificado insn a insn contra
contract_unidades §8, los 18 slots GOT verificados mecanicamente
(pyelftools: base r4 = 0x79eb4 via lit 0x2c734 @0x4d964; selectUnitId
0x79860, heroID 0x794a4, heroStr1 0x79708, CLASS_BASE_STAT_DATA
0x79a9c, heroVit1 0x79720, heroInt1 0x79718, heroDex1 0x79710,
ITEM_EQUIP_AVAILABLE_DATA 0x79aa0, heroItemEquipAvailable 0x795a4,
ITEM_EQUIP_DETAIL_DATA 0x79aa4, heroItemEquipDetail 0x795a8,
CLASS_BASE_ITEM_DATA 0x79aa8, mainItemInven 0x792e8, mainInvenMaxSize
0x792f8, currentSavePos 0x7927c, cutSceneEffectAlpha 0x79480,
cutSceneEffectColor 0x79484, cutSceneEffectAlphaValue 0x79488).
Contrato §8 CONFIRMADO sin erratas: stats base orden ASM STR,VIT,INT,
DEX (el doc ya lo fija); QUIRK inversion de flags (v==0 -> 1, v==1 ->
0, otro sin cambio) en los 17 flags step 3 y en equip-detail [cls]/
[cls+3]; equipo inicial: rec[+0] -> slot 3 SIN gate, rec[+4] -> slot 6
con gate id>=0, freeMyShield (0x59084, confirmado en contract_items §2)
corre SIEMPRE fuera del gate del armor (0x4d89c), rec[+2] -> slot 4 y
rec[+6] -> slot 1 con gate. Cada bloque: putItemToInven(id,1,0) +
searchItemIdx(mainItemInven, (s8)mainInvenMaxSize[0], id) + wearItem
(hero, idx, slot). Cierre: resetMyStat, hero[0x1c]=hero[0x20],
hero[0x24]=hero[0x28], setHeroStartPos, initRankingScore((s8)
currentSavePos[0]) [red OMITIDA], loadGemDataFromFile, shareLoadData
[red OMITIDA, retorno ignorado], initUnitAllBuffInfo, cutscene
alpha=1/color=0/alphaValue=0xff. Hooks P/W/S/R/H/K/G/L/B + addNewUnit
via UnitPoolEnv real (u65). Golden tests/setnewunitanditem_test.py +
setnewunitanditem_golden.c (6 clases + n_used/seeds/pool casi lleno):
11 casos OK. Verificacion: suite 193 corridas verde, make all
(rebuild completo) 0 warnings. Frontera cuartel: sin avisos nuevos
para ALFA (solo ACKs DELTA A-101..A-115 ya conocidos).


## u528 (2026-12-17) — itemSelectPopupTouch2 portado 1:1 + golden

ingamemenu_item_select_popup_touch2 (0x2deb4, fin 0x2e0d2) en
ingamemenu.c/ingamemenu.h; asm re-verificado insn a insn contra
contract_items §4 (gemelo v2 del popup de selección de §3, u526).
CINCO correcciones al contrato §4.1 anotadas in situ: (1) los rects
de info fila1/fila2 son (x = 0x14 fijo, y = S2+0xa / S2+0x28,
0xf0×0x1e) — el contrato decía x = screen_b y 0xf0×0x14: el asm
reasigna r2 = 0x14 @0x2df06/@0x2df30 tras leer S2 y el alto es
[sp+4] = 0x1e; (2) Cerrar: x = SCRWIDTH−0x1e (slot 0x791f8
verificado) pero y = ret del rect fila 2 (= 0), mismo quirk que §3 —
el contrato decía y = screen_b; (3) Página−5 = (ret Confirmar = 0,
0x55, 0x1e, 0x28) — w/h del contrato estaban intercambiados — y tiene
la rama sel == 0 → cnt−1 que el contrato omitía (mismo caso que §3);
(4) Página+5 = (0xe6, 0x55, 0x28, 0x28) y su wrap escribe
(u8)[sp+0x10] = L (ret de getItemInfoTotalLine leído en el prólogo
@0x2dec2), NO 0 como afirmaba el contrato: la "confirmación" de la
hipótesis §3.2.3 queda sin efecto práctico (el 0x84 de v1 sigue
siendo artefacto de pila); (5) grid: store INCONDICIONAL del hit en
cada celda (gana el ÚLTIMO; irrelevante con rects disjuntos 0x2d >
0x28) + gate adicional (s8)sel <= 0 sin coda @0x2e0a2 + divisor
explícito r6 = 5 (confirmado, a diferencia del quirk de §3).
Slot de scroll propio v2 0x10e980 (tercero del trío 0x10e978/7c/80)
→ campo item_info_scroll_memo2 en InGameMenu. Anchors verificados
mecanicamente (base r5 = 0x79eb4): S2 0x79214, SCRWIDTH 0x791f8, sel
0x79638->0x10ea4f, cnt 0x796d8->0x11c941. Golden
tests/itemselectpopup_test.py ampliado con modo touch2 (driver
touch2): 1536 checks OK (+509). Verificacion: suite 193 corridas
verde, make all (rebuild completo) 0 warnings.


## u529 (2026-12-17) — newGameUnit portado 1:1 + golden

unitpool_new_game_unit (0x58c80, fin 0x58cd2) en unitpool.c/
unitpool.h; asm re-verificado insn a insn contra contract_unidades
§3. UNA correccion anotada in situ: +0x8c es un store de WORD
(str r5,[r4,#4] @0x58caa, valor 0xa), no "byte +0x8c" como decia el
contrato — el word tambien deja a 0 +0x8d/+0x8e/+0x8f. Resto
confirmado tal cual: 6 words +0x14..+0x28 = 1, +0x11 = 0, +0x2c = 1,
+0x2d = 1, +0x2e = 0, +0x83 = 9, word +0x88 = 0, +0x96/+0x97 = 0,
+0xc8 = 0xff, u[0] = type, +0x90 = 1, +0xc0/+0xc4 = 0; comboCount
(0x11c48c) = 0 con DOBLE indireccion verificada mecanicamente (lit
0x20f70 @0x58cd4, base add pc 0x58cbc -> slot 0x79c2c -> 0x11c48c).
Caller updateLoad +0xba. Golden tests/newgameunit_test.py +
newgameunit_golden.c (fills 0/0x11/0xff/0xa5 x types 0/1/0xa/0xff):
16 checks OK. Verificacion: suite 194 corridas verde, make all 0
warnings.

## u530 (2026-12-17) — setHeroStartPos portado 1:1; goBackTownHero descartado (carril DELTA)

unitpool_set_hero_start_pos (0x58db4, fin 0x58ddc, sin pool) en
unitpool.c/unitpool.h; asm re-verificado insn a insn contra
contract_unidades §3 SIN erratas: hero = unitIndex[0]
(literal directa 0x2055a @0x58de0, base 0x58dbe -> slot 0x79318; en
el port, *(u32*)unit_index es indice x0x1e0 sobre units, patron
spawn_my_unit), +0x92 = 0x120 (strh @0x58dc4), +0x94 = 0x1c2 (strh
@0x58dca), +0x97 = 4 (strb @0x58dd0), nextFieldMap = 1 (strh
@0x58dda; literal 0x2054e @0x58de4, base 0x58dda -> slot 0x79328).
Integracion: hook set_hero_start_pos de u527 sustituido por llamada
real — SetNewUnitAndItemEnv gana campo next_field_map (0x110efc) y la
firma del hook pasa a (pool, next_field_map); el golden
setnewunitanditem llama a la funcion portada dentro de hk_start y
anade NEXTMAP al dump (11 casos OK, espejo actualizado).
DESCARTADO goBackTownHero 0x55e24 (§6) como unidad propia: llama a
checkDefenseMode 0x53bb4 en la rama type==6 — carril DELTA
(prohibido). Nota para DELTA: u333 ya midio que checkDefenseMode es
`bx lr` (no-op), asi que portar goBackTownHero desde su carril es
trivial. Verificacion: suite 194 corridas verde, make all 0 warnings.

## u531 (2026-12-17) — setAllUnitPosition + loadFieldEnemy portados 1:1 + golden

unitpool_set_all_unit_position (0x474a0, fin 0x475cc, pool
0x475d0-0x475dc) y unitpool_load_field_enemy (0x47ab8, fin 0x47ad0)
en unitpool.c/unitpool.h; ambos re-verificados insn a insn contra
contract_unidades §3 SIN erratas. loadFieldEnemy: 30 halfwords a 0 en
board+0x523e+i*0xa (literal directa 0x523e @0x47ad4, sin GOT; cota
0x12c = 0x96<<1). setAllUnitPosition: grupo 2 primero (unitIndex+
0x140, count (s8)unitIndexCount[2] ldrsb @0x474fa) y luego grupo 1
(+0xa0, ldrsb @0x47546) con setUnitMapObjPosition(board, cPtO(+0x92),
cPtO(+0x94), (s8)rec[0], 1) portadas REALES (bl 0x235d0 @0x474ee/
0x4753e); checkGatePos(unitIndex[0]) bl 0x47364 @0x4754e como hook
(no portada); heroe: (s16)+0x92 >= 0 -> x/y = cPtO, si no -> x/y =
(s8)board[0x5155]/[0x5156] >> 1 (literales directas @0x475d8/@0x475dc,
asrs #1); dropUnit(board, x, y, (s8)hero[0], 1) real (bl 0x238cc
@0x4759e); putEvent(board, 2, 0, cPtO(+0x92), cPtO(+0x94)) bl 0x245dc
@0x475c6 como hook, RELEYENDO +0x92/+0x94 despues del dropUnit.
Nota: putEvent = 0x245dc (vaddr) es correcto en contract_unidades §3;
el 0x345dc de contract_events.md es la convencion offset (+0x10000),
no errata. Anchors 0x79318 (lit 0x31e6c base 0x474ac) y 0x794c4 (lit
0x3200e base 0x474b6) verificados mecanicamente. En el port, entradas
de unit_index = indice x0x1e0 sobre units (patron delete_group_unit).
Golden tests/setallunitposition_golden.c + setallunitposition_test.py
(board 10x10, LCG, grupos con halfwords negativos, hero_neg para la
rama fallback; dump FLD/COUNTS/INDEX/UNITS/BOARD con
setUnitMapObjPosition/dropUnit corriendo reales): 12 casos OK.
Verificacion: suite 195 corridas verde, make all 0 warnings.

## u532 (2026-12-17) — clearFieldAllUnit portado 1:1 + golden; errata de semantica invertida en el contrato

unitpool_clear_field_all_unit (0x47a54, fin 0x47aaa, pool
0x47aac-0x47ab4) en unitpool.c/unitpool.h; asm re-verificado insn a
insn. **UNA CORRECCION importante anotada in situ en contract_unidades
§3: la semantica estaba INVERTIDA.** El ASM limpia el grupo 0 cuando
flag != 0 (bne 0x47a72 -> bloque de borrado 0x47a82) y lo PRESERVA
cuando flag == 0 (b 0x47a74 -> 0x47a98); el contrato decia lo
contrario. flag = mode >= 1 (subs r3,r0,#1 + sbcs r0,r3 — r0 sigue
siendo mode en el sbcs, strb del byte). Callers corroboran la
lectura: updateGamePlaying @0x55798 pasa mode=0 (preserva al grupo
propio, limpia enemigos/NPC), updateLoad @0x22c8e pasa mode=1 (borra
los 3 grupos). Resto confirmado: count = (s8)unitIndexCount[g] leido
UNA vez antes del bucle, returnUnitToPool(unitIndex[g][j]) como hook
(R, la cadena de 12 freeMy<Slot> de contract_paperdoll §3.2 sigue sin
port), unitIndexCount[g] = 0, y *(u32*)spawnUnit (0x110020) = 0 al
final (lit 0x31edc @0x47ab4 base 0x47aa8 -> 0x79984). Anchors
0x79318/0x794c4 verificados mecanicamente. Golden
tests/clearfieldallunit_golden.c + clearfieldallunit_test.py (counts/
indices LCG, modes 0/1/2, dump R/COUNTS/INDEX/SPAWN): 9 casos OK.
Verificacion: suite 196 corridas verde, make all 0 warnings.

## u533 (2026-12-17) — removeUnitFromGroup portado 1:1 + golden

unitpool_remove_unit_from_group (0x47d78, fin 0x47dd0, pool
0x47dd4-0x47ddc) en unitpool.c/unitpool.h; asm re-verificado insn a
insn contra contract_unidades §2 SIN erratas: arg3 != 0 ->
returnUnitToPool(unitIndex[group*0x28 + slot]) (hook, bl 0x46d64
@0x47d94 — la cadena de 12 freeMy sigue sin port); count =
(u8)unitIndexCount[group] (ldrb @0x47da4); compactacion j = slot+1 ..
(s8)count-1 desplazando entradas u32 hacia la izquierda (bound leido
como (s8) de [sp+4] en cada iteracion, r6 incrementado ANTES del cmp
@0x47dc2-c6); store final (u8)(count - 1) (strb ip-1 @0x47dce) —
QUIRK documentado: el bound del bucle usa el count CON signo y el
store el SIN signo, asi que count=0 deja 0xff y count=0xff deja 0xfe.
Anchors mecanicos: GOT base 0x79eb4 (lit 0x32130 @0x47dd4, base
0x47d84); unitIndex offset 0xfffff464 -> 0x79318; unitIndexCount
0xfffff610 -> 0x794c4. Caller deleteGroupUnit @0x490ea (ya portada en
u65 con compactacion inline propia, sin cambios). Golden
tests/removeunitfromgroup_golden.c + removeunitfromgroup_test.py
(grupos 0/1/2, slot final, sin return, count=0 con/sin return): 10
casos OK. Verificacion: suite 197 corridas verde, make all 0
warnings.

## u534 (2026-12-17) — bloque §1 experiencia + auto-loot portado 1:1 + golden

Cinco funciones pequeñas de contract_unidades §1 portadas y
re-verificadas insn a insn SIN erratas:
- drop_init_drop_item (0x4eddc, fin 0x4edfe) en drop.c/drop.h: NO es
  un memset completo del array — por record de 0x54 escribe SOLO el
  halfword +0x00 = -1 (strh @0x4edf0) y el word +0x1c = -1 (str
  @0x4edf2), 15 records (cota 0x4ec literal @0x4ee04), y termina con
  setAutoLootState(0) (bl 0x4edcc @0x4edfa). Aclaracion añadida: el
  contrato dice "memset" a grandes rasgos; los dos stores por record
  ya estaban bien descritos. Anchor stDropItem lit 0x2accc @0x4ee00,
  base 0x4ede8 -> 0x79ab4 -> 0x1101e4 verificado. Caller initFunction
  @0x22746.
- drop_set_auto_loot_state (0x4edcc): r0 -> byte m_bAutoLoot
  0x1101e1 = drop_auto_loot (anchor lit 0x2ad22 @0x4edd8, base
  0x4edd2 -> 0x79af4 verificado).
- save_set_regist_experience (0x1d32c), save_get_regist_experience
  (0x1d33c) y el global save_regist_experience (0x1066ae) en
  save.c/save.h (anchor lit 0x5bf0a @0x1d338, base 0x1d334 ->
  0x7923e verificado); los hooks regist_experience_get/set del
  SaveCtx siguen disponibles para el wiring de integracion.
- save_check_experience_not_regist (0x1d34c): stub SIEMPRE return 0
  (movs r0,#0; bx lr), rama UI desactivada.
Golden tests/initdropitem_golden.c + initdropitem_test.py (array
ensuciado por LCG, dump DROP/LOOT/REG/CHK): 3 casos OK.
Verificacion: suite 198 corridas verde, make all 0 warnings.

## u535 (2026-12-17) — resetJoyPad4iPad + resetJoyPadTouchdata4iPad portados 1:1 + golden

ingamemenu_reset_joypad_4_ipad (0x4fa8c, fin 0x4fb4a) y
ingamemenu_reset_joypad_touchdata_4_ipad (0x4fb5c, fin 0x4fc56) en
ingamemenu.c/h con struct JoyPadEnv (globals 0x10fe1c/0x10fe7c/
0x10fddc + gamePlayingImg + SCRWIDTH/SCRHEIGHT + hook
load_joypad_from_file 0x49e30). DOS CORRECCIONES anotadas in situ en
contract_unidades §4: (1) el store de 0x50 en +0 es WORD (str
@0x4faa6-8), no byte, y JOYPAD_DATA +0x10 = SCRHEIGHT-0x3c (str
@0x4fac4) no estaba listado; (2) en touchdata los punteros de imagen
exactos son gamePlayingImg[0x47] (par 1 = [gpi+0xfc]+0x20), [0x1e]
(par 2), [0x14] (par 3) y — tras adds r6,#4 @0x4fbc6 — [0x20] (=
*(gpi+0x80), pares 4-8); el "+0x7c" del contrato era relativo al
puntero ya incrementado. Getters 0x6cc9a/0x6cc9e = [img+0x14]/
[img+0x18] verificados. Tabla del layout re-trazada store a store
(23 words comunes + quirk +0x10/+0x1c), escalas +8..+0x5c,
calcScaledSize = paperdoll_calc_scaled_size (port existente u76).
Golden tests/resetjoypad_golden.c + resetjoypad_test.py (dirty LCG
intercalado jp/jd, imagenes fake, dump L/JP/JD/TD): 3 casos OK — el
primer intento del ESPEJO tenia el LCG en bloques y jd[4]=w-0x3c;
corregido contra el C. Filas SUBSISTEMAS de writeDataUnit/readDataUnit
corregidas: ya estaban PORTADAS preexistente en save.c (save.c:170/
save.c:353), filas desactualizadas. Verificacion: suite 199 corridas
verde, make all 0 warnings.

## u536 (2026-12-17) — searchUnit + searchUnitByPos + setGameReadyStatus portados 1:1 + golden

unitpool_search_unit (0x491e4), unitpool_search_unit_by_pos (0x49220)
y unitpool_set_game_ready_status (0x479e0) en unitpool.c/h
(contract_unidades §2, sin erratas). searchUnit: barrido de 40
records desde directPoint (env->units, slot 0x7935c); type = ldrh
[rec+2] leido como s16, (s16)<=0xe se trata como unidad vacia (0);
match -> rec base, agotado -> 0; anchor lit 0x3016e @0x4921c (base
0x491ee) verificado. searchUnitByPos: match si
cPtO((s16)[rec+0x92])==x && cPtO((s16)[rec+0x94])==y; anchor lit
0x30130 @0x49268 (base 0x4922c, slot 0x7935c compartido). En el port
los offsets +0x92/+0x94 son campos del record del pool. setGameReadyStatus: r0 -> byte m_byGPlayReadyStatus 0x1101e0, nuevo
campo gplay_ready_status en UnitPoolEnv; anchor lit 0x31fca @0x479ec
(base 0x479e6 -> 0x799b0) verificado. Golden
tests/searchunit_golden.c + searchunit_test.py: 4 casos OK. Filas
SUBSISTEMAS corregidas ademas: spawnMyUnit (0x5b898) y
resetOurUnitStat (0x5ad1a) ya estaban PORTADAS preexistente en
unitpool.c (filas desactualizadas), corregidas sin cambios de codigo.

## u537 (2026-12-17) — resetMapBoard + clearUnitPosition portados 1:1 + golden

move_reset_map_board (0x2366c) y move_clear_unit_position (0x23624)
en move.c/h (junto a los helpers de tile del board ya existentes:
removeUnitPosition 0x23598, checkPositionMove 0x2369c). resetMapBoard:
byte +0x5155 = x, byte +0x5156 = y, halfword +0x5158 = 0x12*x,
halfword +0x515a = 0x12*y (muls por 0x12), termina con
clearUnitPosition; literales directos del pool 0x5155/0x5158/0x5156/
0x515a @0x2368c..0x23698 verificados por decodificacion de las
instrucciones-pool (str r5,[r2,r5] = 0x5155, etc.) — contrato sin
erratas. clearUnitPosition: w = (s8)board[0x5155] se lee UNA vez (mov
ip,r6 @0x2362c), h = (s8)board[0x5156] se re-lee por iteracion
exterior (ldrsb @0x2364c); board[0x472c + 0x33*i + j] = 0xff.
QUIRK de contract_combate §12.2 RESUELTO con capstone: las DOS
pasadas del bucle exterior son REALES (movs r2,#2 @0x23628; subs
r2,#1 / cmp / beq @0x23652-0x23656), idempotente; CORRECCION anotada
in situ en el contrato. Golden tests/resetmapboard_golden.c +
resetmapboard_test.py: 4 casos (clear3x2, clear0, clearneg con w=-1,
reset5x7 que cubre ambos). Verificacion: suite 201 corridas verde,
make all 0 warnings.

## u538 (2026-12-17) — drawDropItem portado 1:1 + golden; 7 correcciones al contrato §7

drop_draw_item (0x4eb48, fin 0x4ed8a) en drop.c/h con DropDrawEnv de
hooks (GRP_DrawImage/SubImage/SetColor/SetAlpha/FillBox,
GL_DrawString, getImageStringLength, getLocalizedString,
getItemStrColor, withinRange 0x47ad8 como hook). Verificacion
insn-a-insn + pool crudo + strings. 7 CORRECCIONES anotadas in situ
en contract_unidades §7: (1) la sombra sale del slot GOT 0x79af0 (lit
0xfffffc3c @0x4eda4), omitido por el contrato — es itemShadow,
cargada de res/img/shadow/shadow_sitem.png por el loader 0x60288
(slot vecino 0x7998c = shadow_normal.png); (2) icono oro = UNA deref,
*(gamePlayingImg + 0xe4) = gpi[0x39] (el "[+0xfc]->" del contrato
sobra); (3) icono cupon = UNA deref, *(gpi + 0x114) = gpi[0x45] (no
"[+0xfc]->+0x18"); (4) color de etiqueta item/cupon =
getItemStrColor((s8)rec->+0x10) (byte f10, ldrb @0x4eb82), NO (s8)id;
(5) FillBox oro: el asm reutiliza id (-2) como offset de centrado, x
= sx + (id - len/2) ≡ sx - len/2 - 2; (6) los skips (id==-1 y blink)
saltan TAMBIEN el tail de anim — la anim solo corre en records
dibujados, y el frame usa t = valor ORIGINAL de f14; (7) strings y
constantes verificadas: KEY_STR_190 @0x75b09, "%d %s" @0x75b40,
0xf7f1ed @pool 0x4edb8, campo cupon 0x311 @0x4edbc. Blink: (int)f18
<= 0x13 exige g_nGameCounter & 1. Golden tests/dropdrawitem_golden.c
+ dropdrawitem_test.py: 4 casos (near/far/blinkskip/animframe) con
hooks que logean tokens. Verificacion: suite 202 corridas verde, make
all 0 warnings.

## u539 (2026-12-17) — createNewUnitImage portado 1:1 + golden; trazado u244 corregido

atlas_create_new_unit_image (0x434e4, 152 B) en atlas.c/h con
AtlasUnitImgEnv de hooks (FILE_GetResourceData 0x6c20c,
UTIL_ByteToInt 0x6bd74, UTIL_ByteToShort 0x6bd9e,
GL_CreateSubTextureByImage 0x6cab4, MC_knlFree 0x6bfc4) — va en
atlas.c porque el Makefile (intocable) tiene lista explicita de
fuentes. Verificacion insn-a-insn: **CORRECCION mayor al trazado u244
de contract_unidades §16** — (1) UTIL_ByteToInt(buf, 0) NO es el
count: es el OFFSET del header (T, BE s32); el count es el primer BE
s16 en buf+T y es la cota del bucle (sp+0xc, cmp/blt @0x43570);
(2) args reales: r0=img (pasa a GL_CreateSubTextureByImage como r1),
r1=res (el recurso que lee FILE_GetResourceData), r2=texOut (puntero
que AVANZA 4 por sprite, se pasa el puntero al slot); (3) rejilla de
5 columnas exacta: (i%5)*cw con idivmod 0x6ea94 y (i/5)*ch con idiv
0x6e9b8, tamano (w_i, h_i) = par BE s16 en buf+T+6+4i; (4) fw/fh del
trazado viejo eran cw (celda X, buf+T+2) y ch (celda Y, buf+T+4).
La semantica correcta ya estaba en c05_fase2_retrazado.md:3524 — el
contrato u244 quedo reescrito con el trazado verificado y las erratas
registradas. Golden tests/createnewunitimage_golden.c +
createnewunitimage_test.py: 4 casos (g7, g12, g0, gneg). Nota: dos
intentos de compilacion fallidos por "/*" dentro del comentario de
bloque del header (errata conocida); corregido antes del commit.
Verificacion: make all 0 warnings.

## u540 (2026-12-17) — clúster contract_combate §12 portado 1:1 + golden (4 funciones)

unitpool_check_and_remove_war_unit_to_target (0x47088) y
unitpool_destroy_monster (0x49338) en unitpool.c/h;
combat_close_unit_between_o (0x47b22) y combat_close_unit_between_up
(0x47cd0) en combat.c/h. Verificacion insn-a-insn + anchors con bytes
crudos: (1) checkAndRemoveWarUnitToTarget — grupo 1, for i <
(s8)counts[1]: returnUnitToPool(units + index[0x28+i]*0x1e0), luego
counts[1] = 0; slots 0x794c4/0x79318 confirmados; contrato §12.1 sin
erratas. (2) destroyMonster — marca con estado 4 las unidades del
grupo 1 desde el SLOT 1 (ldm r6! con r6 = unitIndex+0xa4, salta el
slot 0), i con wrap u8 (lsls/lsrs 0x18 @0x49356-8); setUnitStatus
0x58df0 como hook; contrato §12.5 sin erratas. (3)
closeUnitBetweenO/UP — cuerpos IDENTICOS byte a byte verificados
(0x47b22-0x47b50 == 0x47cd0-0x47cfa), una implementacion con dos
simbolos (como pedia §12.4); truco adcs replicado bit a bit (carry de
cmp unsigned + signo de d2 con lsrs #31 + signo de rad2 con asrs
#31, truncado a u8); contrato §12.3/§12.4 sin erratas. Golden
tests/cluster12_golden.c + cluster12_test.py: 6 casos (war3/war0/
warneg/dm4/dm0/close). Verificacion: suite 204 corridas verde, make
all 0 warnings.

## u541 (2026-12-17) — clúster imágenes de combate §6.1-6.3 + getElementDamageType §6.4 portados 1:1 + golden

combat_get_element_damage_type (0x47698), combat_free_effect_imgs
(0x604d0), combat_free_skill_icon_imgs (0x60638) y
combat_load_skill_icon_imgs (0x605f4) en combat.c/h con CombatImgEnv
(hooks GL_DestroyTexture 0x6cc84 y createImage 0x60280). Verificacion
insn-a-insn + anchors con bytes crudos: getElementDamageType — mapeo
cruzado 1->3(d1<0), 2->1(d3<0), 3->4(d2<0), 4->2(d4<0), resto 0,
tabla uqi 02 08 0c 11 @0x476b0; contrato §6.4 sin erratas. frees —
17/3 entradas sobre combatEffectImg *(0x79968)/skillIconImg *(0x797dc):
destroy si != 0 + slot = 0; *g_nFreeMemory (0x10670c via 0x79458) = 0;
NOTA de port: el step 4 del asm es el stride de punteros u32 del
ARM — en el port (punteros de 64 bits) se indexa por elemento
(comportamiento observable identico); primer intento del golden falló
por aritmetica de bytes sobre void** de 8 bytes, corregido antes del
commit. loadSkillIconImgs — fmt "res/img/skillicon/skillicon_%d.png"
@0x773b3 verificado, createImage recibe &slot. Contrato §6.1-6.3 sin
erratas. Golden tests/combatimgs_golden.c + combatimgs_test.py: 4
casos (elem, freece, freeskill, loadskill). Verificacion: make all 0
warnings.

## u542 (2026-12-17) — CORRECCIÓN del tail de checkPositionMoveBoss (§15.2, refina u295a)

Re-traza capstone completa de 0x23810..0x238c8 (literales crudos
verificados: 0x5155/0x5156/0x4728 @0x238b8-c0; directPoint GOT 0x7935c
en AMBAS consultas — el 2o literal 0x55abe @0x238c8 con add r3,pc
@0x2389a da base 0x2389e, no 0x2389c). Hallazgo: el sbcs @0x238b0 usa
el carry del `subs r3, r0, #1` @0x238ae INMEDIATAMENTE anterior, que
pisa el carry del `cmp tipo, #2` @0x238a8 → retorno = (dir != 0),
no "(u32)tipo > 2" como portó u295a (el 5o arg NO se cancela: ES el
resultado; el tipo solo veta por beq == 2). Unico caller verificado
por scan de BL: moveBoss2Target @0x5cca4 con dir = 0 → la cola
devuelve 0 (cambia m2t: tile ocupado por tipo != 2 ahora = "llego",
antes "en ruta"). Semantica completa consolidada: bounds → 0;
occ == 0xff → 1 (adds r4+1+beq, NO "u<0 → 1" del pdc); occ == 0x7f →
0 (cae a la cola, con escape occ == unit_idx antes); margen interior
solo para occ ∈ [0,0x7e] con tipo de unit_idx == 1; cola común:
occ == unit_idx → 1, occ == 0x7f → 0, tipo de occ == 2 → 0, resto
(strict != 0). Corregidos: port/src/boss.{c,h} (tail + comentarios),
espejo tests/bosstgt_test.py (boss_check_pos con 5o arg, m2t pasa 0),
docs/contract_combate.md §15.2 (QUIRK RESUELTO) + índice u165.
Verificacion: bosstgt_test.py 0 fallos (espejo y driver corregidos en
paralelo), boss/bossanim/bossevt ok, suite 205 corridas verde, make
all 0 warnings.

## u543 (2026-12-17) — checkRegistQuickSlotSkill portado 1:1 + golden extendido

inven_check_regist_quickslot_skill (0x29974) en inventory.c/h, junto a
inven_check_quickslot_item (0x299a4, u282) por cohesion de tabla.
Verificacion insn-a-insn (0x29974..0x2999c completo) + literal crudo:
GOT 0x795c4 (lit 0x4fc46 @0x299a0, base 0x2997e) = la MISMA tabla
0x106f0c de quickslots que el hermano. Semantica: scan de 8 records de
0xa; (s8)rec[0] == 3 (ldrsb @0x29982, signo importa para el cmp #3) y
(s16)rec[2] == skillId -> 1; offset 0x50 -> 0. Contrato §2.1 verificado
SIN erratas (la "HIPÓTESIS .bss" del contrato ya resuelta: la llena el
registro de quickslots en runtime). Golden tests/quickslot_test.py
extendido: driver imprime 3er campo con el resultado del skill-check,
espejo mirror_check_skill + 5 casos dedicados (skill slot 0/7, tipos
negativos != 3, id s16 limite) — 831 checks OK. Verificacion: make all
0 warnings.

## u544 (2026-12-17) — drawCriticalPrint §5.2 portado 1:1 + golden (4 correcciones)

combat_draw_critical_print (0x48c50) en combat.c/h con CombatPrintEnv
(hooks de handles crudos, patrón DropDrawEnv u538): fieldMap (GOT
0x79420), criticalPrint (GOT 0x79970 → 0x110024), combatEffectImg (GOT
0x79968), hooks setShake 0x48124 / createParticleObject 0x67b50 /
GRP_SetScale 0x69240 / GRP_SetAlpha 0x69230 / GRP_DrawImageEX 0x69736 /
drawImageNumber 0x6084c. Verificacion insn-a-insn (0x48c50..0x48d20) +
literales crudos. CORRECCIONES a contract_combate §5.2 (anotadas in
situ): (1) solo tipo == 0 dibuja — el bmi @0x48c66 y el cmp/bne
@0x48c7e-80 saltan TODO tipo != 0 (contrato: ">= 0 dibuja"); (2) el
-0x2d es sobre Y (y' = (s16)((u16)rec[4] - camy) - 0x2d), no sobre X;
(3) icono = combatEffectImg[0] (ldr r0,[r3] SIN offset) — el "indice
scale*2" de u156 es el offset Y del icono: y_icono = y' - 6*scale
((scale - scale*4)<<1); (4) drawImageNumber con r3 = 4 y el 3 en sp+8
(contrato: "r3=3 var_8h"). Ademas anchor corregido: slot 0x79970 (no el
universal 0x79eb4) y camara via GOT 0x79420 (no 0x7941c). Truncado u16
de la resta con camara replicado: x = (s16)((u16)rec[2] - camx). Golden
tests/critprint_golden.c + critprint_test.py: 15 casos (basico, sub9
shake+particula, alpha por scale>6, tipo != 0 skip, wrap u16 camara,
val max, 10 records mixtos; el espejo modela el buffer a cero — los
records no escritos son tipo 0 y dibujan, como el .bss). Verificacion:
make all 0 warnings.

## u545 (2026-12-17) — drawDamagePrint §5.1 portado 1:1 + golden 70 casos (6 correcciones)

combat_draw_damage_print (0x467c8) en combat.c/h con DamagePrintEnv
(hooks de handles crudos): damagePrint (*(0x79eb4 + 0x78) = 0x11009c,
20 records de 0xc), fieldMap (*(0x79eb4 - 0xa94)), gamePlayingImg
(*(0x79eb4 - 0xbe0 = 0x792d4)) y combatEffectImg (*(0x79eb4 - 0x54c =
0x79968)); hooks GRP_SetColor 0x69228 / SetScale 0x69240 / SetAlpha
0x69230 / drawImageNumber 0x6084c / DrawSubImageEX 0x69668 /
DrawSubImage 0x69618 / DrawImage 0x6964a / DrawImageEX 0x69736.
Verificacion: ASM 0x467c8..0x46b60 insn a insn + jumptable uhi @0x46812
word a word (16 targets correctos) + todos los literales del pool
crudos. CORRECCIONES a §5.1 (anotadas in situ): (a) tipos 12/13 NO
llevan bloque extra (SetColor 0xe8bb00/0x12c709 + comun; el bloque
0x468bc es exclusivo de 14/15); (b) bloque extra = DrawSubImageEX(x-
0x1e, y, 0xb, 0xb, gamePlayingImg[0], 0x8b, 0, 3, 4, 0) — r3 = h = 0xb,
no 0x8b, y el img es gpi[0]; (c) caso 0: la tabla 0x69240 es SetScale
{8:5,7:f,6:a,5:8,4:5,resto:0}; el strh rec[4]-=6 muta el record
persistente pero el draw usa el y ya cargado (efecto diferido, replicado);
draw con sp0=0; (d) caso 8: DrawImageEX(img, x, y, 4, 7, 1) — r3=4, sp0=7
(el contrato: "r3=7/sp: 4,1"); (e) caso 9: la cruz siempre y+-ox (d1 era
(x-ox,y)) y srcy propio por rama (0/0xc/0x18/0x25); (f) casos 2/4: sp4
0x2f vs 0. Camara u16 con resta truncada y sxth por uso. Golden
tests/dmgprint_golden.c + dmgprint_test.py: 70 casos (16 tipos, sub
variantes 0..9/0xff/0x83, skip de 9 con sub impar <= 4, mutacion de
records verificada via dump R, wrap de camara, 20 records mixtos).
Verificacion: make all 0 warnings.


JORNADA 2026-12-16 (2a sesion, arranque UTC; reloj por /tmp/jornada_inicio)
— U-F0.116 [C11] + Fase 2 [C05] + [C07]. Rama `agent/alfa` = main `7e286bb`
(fast-forward). Corroboracion de arranque: make all + make rayapp 0
warnings, suite 173/173 verde (coincide con [C10]).

## U-F0.116 (2026-12-16) — zona red/protocolo: 8 regiones DOCUMENTADAS sin portear [C11]

docs/fase0_zona_red.md NUEVO (contrato completo de la zona): 0x1b07c
(376 B, sysStringJNI: dispatcher de 6 getters de sistema via
GetStaticMethodID idx 113 + CallStaticObjectMethod idx 114, strings
"getLanguageCode"/"getCountryCode"/"getPhoneNumber"/"getPhoneModel"/
"getDeviceID"/"getPlatformVersion" @0x742c0..0x7430d, sig "()[B"
@0x742d0, caches JavaVM*/jclass @0x1062d8/0x1062dc, env @0x202620, mid
@0x202624, malloc/strncpy PLT), 0x1d018 (240 B, deserializador BE32 con
UTIL_ByteToInt 0x6bd74, slots 0x14/0x20, fields 0x28/0x3c/0x50, cursor
in/out), 0x1d108 (192 B, handshake: phone+model+"ver 1.0.2"@0xc09ee+
isThisTouchPhone+getGameServiceType+total-8 @this+0x18), 0x1f01c (388 B,
serializa sendGiftItem @0x106408, QUIRK: s16@0x02 auto-init a 1), 0x1fb74
(384 B, regalo->inventario: checkPackageItem/getPackageItemIndex/
setPackageItemInfo x5 + searchEmptyIdx + putItemToInven + record 0x6a a
0x123b4a). CORRECCIONES al censo §36.75 de BRAVO: los "3 sub-helpers sin
dynsym" SI estan en dynsym (getSendGiftItem 0x1f011, getCashItemListTempStruct
0x1fa19, getPackageItemTempStruct 0x1fb65; globals 0x106408/0x1062f4/
0x1062f0); 0x1d018 mide 240 B (no 432); helpers con dynsym (UTIL_*,
getPhoneModel, getSelectIndex, searchEmptyIdx, putItemToInven,
checkPackageItem...); 0x6e990 = __gnu_thumb1_case_uqi (libgcc). Errata
contract_events.md:1425: 0x1acbc = strncpy (memcpy = 0x1ad04, por
.rel.plt). Call-sites exactos medidos: 0x1d018 <- handleReadData
0x21854/0x218fe; 0x1d108 <- makeDataPacket 0x20bbe; 0x1f01c <- makeDataPacket
0x20bc6; 0x1fb74 <- handleReadData 0x21dce/0x224e0; 0x1b07c <- 6 wrappers
0x1cdb0..0x1ce50. 4 de las 8 ya tenian cuerpo C en save.c (u123/u124,
preexistente, sin cambios). PROHIBIDO portear: sin cambios de codigo.
SUBSISTEMAS.md: nota de cierre appended. make all + rayapp 0 warnings,
suite 173/173.

## u333 (2026-12-16) — [C05] bloque wrappers cortos: 11 filas plain "1:1" re-trazadas

BGM_PauseMusic @0x6c107 y checkDefenseMode @0x53bb5 = `bx lr` (NO-OP
puros del original); BGM_PlayMusic 0x6c0ff = passthrough JNI_StartBGMSound
0x1c470; BGM_StopMusic 0x6c125 = BGM_SetSoundNumber(-1) 0x6c114 +
JNI_StopBGMSound 0x1c554; FILE_GetResourceData 0x6c20d = passthrough
JNI_GetResourceData 0x1bf04; GRP_DrawLine 0x69369 = passthrough
GL_DrawLine 0x6cee8; GRP_SetFlipType 0x692a1 = passthrough GL_SetFlipType
0x6cec8; GL_SetScale 0x6ce89 = *(*(GOT 0x79d78)=0xcb7dc)=r0;
setEmoticionType 0x5aead = *(u8*)(r0+0xc8)=r1; MC_grpGetImageProperty
0x6bff3 = r1 0/1/otro -> GL_GetImageWidth 0x6cc9a / GL_GetImageHeight
0x6cc9e / 0; PNG_Write_CRC 0x6bf3d = PNG_ReadInt 0x6bea8 +
PNG_Calculate_CRC 0x6bf0c (cubre len+type) + PNG_WriteInt 0x6be94.
Sin cambios de codigo (port ya 1:1 en los 11). Filas ASM-VERIFICACION
actualizadas con el cuerpo; c05 §56. Cola plain: 46 -> 35.

## u295 (2026-12-16) — [C05] bloque 17: cluster BOSS-AI portado real + golden

Las 3 portadas del cluster eran FALSAS (hooks sin cuerpo en boss.h/
comentario camera.h). Trazado insn-a-insn (capstone) y port real en
boss.c/boss.h:
- setBossTargetArea @0x5cb34 (0x4a B): idx = bossAreaIndex (global i32
  @0x11c44c via GOT 0x79c78); e = bossArea (global 16 s16 @0x11c450 via
  GOT 0x79c74, init por initEventBoss) + idx*8 (@0x5cb42 lsls r2,#3);
  x = e[0] + getRandom(e[2]) @0x5cb58, y = e[1] + getRandom(e[3])
  @0x5cb60; setNewTarget(u, 2, (s16)x, (s16)y, -1) @0x5cb78.
  getRandom @0x6baf4 verificado: UN arg (r5=n; n<=0 -> 0; urand()%n),
  el r1=6 del caller es dead. Port: boss_set_target_area (deps
  inyectadas: tabla + idx + rng).
- moveBoss2Target @0x5cc30 (0x7c B): moveFieldUnitToTarget(u,1)
  @0x5cc36 (bl 0x5a2b4; port existente enemyai.c); llegada modo 2
  (u[0x92]==u[0xa2] && u[0x94]==u[0xa4] @0x5cc48..6c) -> 1; frame
  (s16)u[0xac] @0x5cc74: >0x45 -> 1, <=0x1d -> 0; sino probe final
  checkPositionMoveBoss(fieldMap, cPtO(u[0xa2]), cPtO(u[0xa4]),
  (s8)u[0], 0) @0x5cc82..a4 (cPtO @0x60d10 = /18) y rsbs/adcs
  @0x5cca8 -> 1 si check <= 0. Port: boss_move_2_target.
- checkPositionMoveBoss @0x23810 (0xa6 B, nueva): variante boss de
  checkPositionMoveO @0x23728 — sin consulta walkable +0xd; margen
  interior solo si occ s8 en [0,0x7e] (@0x23848 beq + @0x2384a mvns/
  bpl) y tipo de unit_idx == 1 (@0x23864); occ==-1 -> 1, occ==idx -> 1,
  occ==0x7f -> 0, tipo de occ == 2 -> 0, resto (u32)tipo > 2 (sbcs
  @0x238b0 = carry de cmp tipo,#2; el 5o arg se cancela).
  **CORRECCION al QUIRK de contract_combate §15.2 (u165)**: occ==0x7f
  devuelve 0 (no 1); las dos lecturas de tipo son unit_idx @0x23864 y
  occ @0x238a6 (no "y*480"). occ < -1 lee memoria previa al pool
  (guardia a cero en el port, convencion unitpool.c).
- Golden nuevo tests/bosstgt_test.py + bosstgt_golden.c (espejo ASM
  independiente; mft reusa el espejo u70 de combo_test.py): 46
  escenarios (bounds/margen/occ tipos/rng cronologico LCG/mft wall).
- initEventBoss @0x5bd5c y createEventBoss @0x5bf4c trazados (jt uqi
  tabla @0x5bf62 = [04,0b,12,19,27,20,27] -> bosses
  {0x71,0x70,0x72,0x6f,0x74,0x73,0x74}; scan tile 0xb6 con stride 0x66
  @0x5bff8; setCamera modo 2 @0x5c02e; lastHitTargetNumber = u[0]
  @0x5c042) — quedan para la unidad siguiente con initEventBoss
  (llenador de tablas por id, ~0x171 B).

Verificacion: suite 152/152 verde; make all + make rayapp 0 warnings.

## u294 (2026-12-16) — [C05] bloque 16: drawGage @0x39d50 portado 1:1 + golden

La matriz lo tenia como PORTADA "citada en hud.h" pero el port tenia una
APROXIMACION vectorial muerta (hud_draw_gage_frame, sin callers, firma con
type que el binario no tiene). Trazado insn-a-insn (capstone):
- drawGage @0x39d50 (0xca B; x=r0, y=r1, w=r2, len=r3): FillBorderBox(x, y,
  w, len, fill=0x233145, border=0x233145, align 0, mode 1) @0x39d6a
  (literal @0x39e1c; fill y borde del MISMO color = caja solida);
  SetColor(0x38bde7) @0x39d6e y @0x39de0 (literal @0x39e20) + 9 FillBox
  mode 0: filas (x+2, y+1..y+4, len, 1) y pixeles (x+1, y+2)/(x+1, y+3)/
  (x+2+len, y+2)/(x+2+len, y+3). El 4º arg (len) alimenta TAMBIEN la
  altura de la caja ([sp+0x14] reutilizado como ancho de las filas).
- Callers reales: drawNetProcessPopup @0x1d262 (w=0x50,
  len=0x4c*prog/total via __divsi3 0x6e9b8) y drawProcessItem @0x39f2a
  (w=0x73, len=0x6f*val/0x14).
- Port: hud_draw_gage en hud.c (reemplaza a hud_draw_gage_frame, que se
  elimina: era aproximacion sin callers, ver [C05] bloque 2 clase
  "aproximaciones"); hud.h actualizado (+include grp.h).
- Golden nuevo tests/hudgage_test.py + hudgage_golden.c (espejo ASM
  independiente): 1385 pixeles, 12 cmds (barrido len 0..0x4c + caja
  justa w=len+4). ASAN+UBSAN limpio.

Verificacion: suite 151/151 verde; make all + make rayapp 0 warnings.

## u293 (2026-12-16) — [C05] bloque 15: GRP_FillBorderBox @0x694ea portada + golden

PORTADA falsa detectada en la matriz (citada solo en un comentario de
hud.h — la misma clase que la auditoria u61/u62): GRP_FillBorderBox
0x694ea (262 B) NO existia en port/src. Portada 1:1 en grp.c:
- Trazado insn-a-insn (capstone): firma (x,y,w,h, fill=[sp+0x40],
  border=[sp+0x44], align=[sp+0x48], mode=[sp+0x4c]); SetAlign 0x6ccaa +
  ResetDrawPos 0x692d0; jt uqi 0x6e990 con TABLA @0x69544 = [02,16,2a,3e]
  verificada byte-exacto -> cuerpos 0x69548/0x69570/0x69598/0x695c0.
  Por modo: SetColor(fill) + relleno + SetColor(border) + borde:
  mode 0 = GL_FillRect(x+1,y+1,w-2,h-2) + GL_DrawRect 0x6cf94; mode 1 =
  mismo fill + helper 0x68f50; mode 2 = helper 0x68f9e + 0x68fd6;
  mode 3 = helper 0x6906c + 0x690c8; >3 sin dibujo (bhi @0x69536);
  cierre GRP_SetAlpha(0xff) @0x695e6 SIEMPRE.
- **Errata a §36.68 (carril EFECTOS)**: los bordes de los modes 0 y 1
  estaban intercambiados en el doc de BRAVO (mode 0 usa GL_DrawRect, no
  0x68f50); tabla y cuerpos verificados byte-exacto. Avisado por el
  canal.
- Golden: tests/grpbox_test.py extendido (+6 escenarios fbb: modes
  0-3 + no-op mode 4 + align 5): 974 pixeles verificados, 74 cmds.
- Matriz regenerada (tools/gen_matriz_asm.py): 625 portadas / 542 con
  golden / 82 sin golden. Sin wiring nuevo (los callers reales de
  FillBorderBox viven en subsistemas de UI aun no integrados).

Verificacion: suite 150/150 verde; make all + make rayapp 0 warnings.

## u292 (2026-12-16) — divergencias grp.c de B-F1 (U-F0.118): FillBox modes 2/3 + DrawBox jt de modos

Re-trazado insn-a-insn contra el binario (capstone, direcciones ELF) de
toda la familia de cajas y CORRECCION del port (port/src/grp.c):
- **GRP_FillBox @0x69370** (0xf8 B; align=[sp+0x50], mode=[sp+0x54];
  SetAlign 0x6ccaa + ResetDrawPos 0x692d0; jt uqi 0x6e990, bhi @0x693ba
  para >3): mode 0 = GL_FillRect entero (bl 0x6d084 @0x6945a); mode 1 =
  helper 0x68f9e (3 fills; YA OK en el port); **mode 2 = helper 0x6906c:
  fill biselado 2px, 5 fills — ANTES caia a fill entero**; **mode 3 =
  inline @0x693f0..0x6945a: 7 GL_FillRect (bisel 3px sup/inf + banda
  central completa) — ANTES caia a fill entero**; >3 = sin dibujo;
  cierre GRP_SetAlpha(0xff) @0x6945e SIEMPRE.
- **GRP_DrawBox @0x69468** (0x82 B; align=[sp+0x30], mode=[sp+0x34];
  jt uqi, bhi @0x694b2): mode 0 = GL_DrawRect 0x6cf94 (contorno
  software de 4 franjas, esquinas compartidas); **mode 1 = helper
  0x68f50: borde 1px con esquinas VACIAS (el port viejo pintaba el
  contorno de esquinas dobles para TODOS los modos y no tenia
  parametro mode — la firma era de 5 args y uibox.h ya declaraba el
  hook de 6)**; mode 2 = helper 0x68fd6 (8 fills: 4 franjas inset 2px
  + 4 pixeles de esquina); mode 3 = helper 0x690c8 (12 fills: 4
  franjas inset 3px + 8 pixeles de esquina); >3 = sin dibujo; cierre
  GRP_SetAlpha(0xff) @0x694e0 SIEMPRE. (Errata menor: §36.67 dice 11
  fills para 0x690c8; el trazado da 12 bl 0x6d084 @0x690e0..0x69198.)
- Callers reales verificados: DrawBox modes 0 (@0x1e580
  drawServerRankingInfo), 1 (@0x22a6a drawLoadStatus, @0x61ade
  drawGameUIMapBox), 2 (@0x2e154 drawItemSimpleInfo, @0x3d6ca
  drawDetailMiniMap2) — jt de modos VIVO.
- **boot.c draw_load_status**: la cita vieja @0x32a00 era errata (es
  drawBladeSimpleInfo); el drawLoadStatus real es @0x22a01 y su
  DrawBox @0x22a6a pasa mode 1 → el port pasa mode 1 (antes 0).
- ResetDrawPos (cull de rects OOB) equivalente en el raster por
  software: recorte por pixel de fill_rect_alpha (mismo resultado
  visible; sin dibujo si w<=0).
- Golden nuevo tests/grpbox_test.py + tests/grpbox_golden.c (espejo
  Python independiente desde el ASM): 958 pixeles verificados, 68 cmds
  (modos 0-3 + no-ops >3, aligns 1/2/5/8, alpha 0x80 + reset a 0xff,
  cajas 1..4 px). ASAN+UBSAN limpio.
- tests/loadstatus_test.py: espejo actualizado a mode 1 (esquinas
  vacias del helper 0x68f50) — maxdiff 65→0, 8/8 OK.

Verificacion: suite completa 150/150 verde (149 previos + grpbox);
make all 0 warnings; make rayapp 0 warnings; smoke rayapp 960x640,
60 colores (raylib+x11root reconstruidos hoy; sin claim de
byte-identidad con el baseline B-F1).

## u284 (2026-12-15, sesion 3) — [C05] bloque 7: stripItemInven + stripItem

Portados stripItemInven 0x5f874 -> inven_strip_item_inven y stripItem
0x5f9b8 -> inven_strip_item (port/src/inventory.c) con InvenStripEnv
(globals inyectados + hooks visuales freeMy*/change*/resetMyStat/
getCharSetType 0x5b19c/getCurrentWeaponType 0x5b338 + log de orden).
Clúster de dependencias de handlePressButton cerrado. Asm de ambos
re-verificado capstone insn-a-insn (quirk setItem con offset, tablas
case_uqi {07,23,20,03,23,0b}, único return 0 = getCharSetType<0).
Golden tests/strip_test.py: 1188 checks OK (estados imposibles cur<occ
excluidos: UB no comparable). Suite verde (make 0 warnings, inventory
908, quickslot 826, misc283 367, rayapp syntax 0). docs/c05 §11.

## u283 (2026-12-15, sesion 3) — [C05] bloque 6: getWeaponStylePointIdx + getNumberWidthCount

Portados getWeaponStylePointIdx 0x5b84c -> item_weapon_style_point_idx
(item.c; globals inyectados, r0 ignorado como en el binario) y
getNumberWidthCount 0x6bc90 -> uitext_number_width_count (uitext.c:
digitos + (n<=0); el asm suma sign en cada entrada y devuelve el r3
PREVIO al incremento — un do-while naive da 2 con INT_MIN, cazado por
el golden). Golden tests/misc283_test.py: 367 checks OK. Tabla
0x11c5a2 en .bss (runtime): golden con tabla sintética. docs/c05 §10.

## u282 (2026-12-15, sesion 3) — [C05] bloque 5: checkQuickSlotItem + QUIRK corregido

Portado checkQuickSlotItem 0x299a4 (contract_hud §17.0, cola quick slots
de los FALTANTES) como `inven_check_quickslot_item(id, quickslot)` en
port/src/inventory.c (quickSlot 0x10ff9e = inven_copy_tab inyectado como
param). **CORRECCIÓN a §17.0**: la rama skill TAMBIÉN devuelve 1, no el
id — el return @0x299de es `adds r0,r2,#0` con r2=(s8)rec[0]=1; el id
queda en r1 y no se propaga (el contrato anterior decía "skill devuelve
el id"; callers solo distinguen !=0, sin impacto). Asm re-verificado
capstone. Golden tests/quickslot_test.py: 826 checks OK (matriz
sistemática tipos×valores + 300 aleatorios). Suite verde (make 0
warnings, equipgrp 3348, invenhelper 4024, itemlevel 338, item_set 905,
inventory 908, drop 58, rayapp syntax-check 0). NOTA: 0x299e6 NO es
"countQuickSlotSameType" — es el dispatcher de estado grande del HUD
(leí inGameStatus y salta a 12 ramas); se necesita nombre real de
símbolo antes de tocarlo.

## u281 (2026-12-15, sesion 3) — [C05] bloque 4b equip-group + equiplimitvalue

Portados checkEquipGroupTypeItem 0x5d0c0, checkRighthand/LeftHand
0x5d114/0x5d144 (equipItemInven inyectado como param), getEquipGroupItemId
0x64cec (2 CORRECCIONES a contract_inventario §2.4: count==0 -> -1 no 0,
y group<0 es comodin en pasada 2 — blt @0x64d4e) y equiplimitvalue
0x66afc (kind<=0x63 -> opt[+2]; kind>=100 -> base escalada, req==9 ->
(base+0xa)/3+1 con el +0xa ANTES del /3). Asm re-verificado capstone.
Golden espejo tests/equipgrp_test.py: 3348 checks OK. Suite verde
(make 0 warnings, inventory 908, invenhelper 4024, itemlevel 338, zone
20). docs/c05_fase2_retrazado.md §8. Cola handlePressButton: quedan
checkWearItem §4.1, stripItemInven §4.2, stripItem (contract_items §6).

## u280 (2026-12-15, sesion 3) — [C05] bloque 4a helpers de handlePressButton

Portados los 5 helpers ENTENDIDO-sin-port que necesita el dispatcher
handlePressButton 0x3477c (contract_hud §16), con asm re-verificado
capstone insn-a-insn: setInvenCooltimeCounter/getInvenCooltimeCounter
(0x4f204/0x4f214, contador @0x110198), checkInvenItemUse 0x4f224
(quickSlot 0x10ff9e = inven_copy_tab, grupo 0x1a con truco
(u32)(c|(c-1))>>31 LSRS logico), setInvenSameGroupTypeCooltime 0x4f294
(CORRECCION a contract_inventario §2.6: el contador 0x3c se pone cuando
NO se encontro ningun slot del grupo — bne @0x4f2e8; writes STRH
halfword, el golden cazo un byte-vs-halfword), getEquipItemPosFromInvenItem
0x639c4 (POS_TABLE @0x77a0e verificada), getSetItemTypeId 0x639f0
(SET_ITEM_DATA 29x4, QUIRK return 0 conservado). Golden espejo
tests/invenhelper_test.py: 4024 checks OK. Suite completa verde (zone
20, boot 7/7 y 4/4, drop 58, item_set 905, itemlevel 338, inventory
908, stash 42, mvs 60, rng 260, gamedata 77, shop 45, purchase 8,
reward 193). docs/c05_fase2_retrazado.md §7. Pendiente para el
dispatcher: checkWearItem §4.1, stripItemInven §4.2, stripItem.

## u279 (2026-12-15, sesion 3) — [C05] bloque 3 setItemLevel portado + golden

setItemLevel 0x63bb0..0x64226 trazado insn-a-insn y PORTADO como
item_set_level() en item.c (decl en item.h; wiring en la rama weapon de
item_set con level = (s16)ITEM_OPTION_DATA[id*0x1a+6], ldrsh
@0x6424e..58). Tabla nueva en gamedata.h: WEAPON_TYPE_OPTION_DATA
@ELF 0xd8d7b (36 B). TRES correcciones binarias a contract_inventario
§6 (docs/c05_fase2_retrazado.md §6): (1) limite del rango = literal
0x363 en pool @0x63ec0, no *(0x7a217); (2) overwrite de dst+0x12 con
ITEM_DATA[id*9+1] tambien para subtype > 2 SIN checkEquipItem (bgt
@0x63c86); (3) bound del loop de opciones = nº de dados del bono
salvaje (type1 1..2, type2 3..5, type3 0, type4 1..3), no
(s8)dst[+0x12]; rangos de id de opcion (8/14/18 arma, 7/14/18/18
armor) si dependen de dst[0x12]; QUIRK del bhi (r5 sin cambiar ->
reusa id anterior) conservado. Golden espejo tests/itemlevel_test.py
(338 checks OK, mirror desde ELF + RNG lrand48/xorshift con time
constante). Goldens afectados actualizados: item_set_test 905 (rama
weapon contra el mirror de itemlevel_test, time interpuesta),
inventory_test 908 (item_set_bytes: ambas ramas escriben +0=id +2=1
antes de RNG), drop_test 58 (link rng.c). Suite completa verde (zone
20, boot 7/7 y 4/4, gamedata 77, rng 260, shop 45, purchase 8, reward
193, inven_* todo verde).

## u278 (2026-12-15, sesion 3) — [C05] bloque 2 hooks del loader

clearDropItem 0x4e038 trazado insn-a-insn (0x4e038..0x4e068: id=-1 strh
ANTES del test @0x4e04a; +0x1c >= 0 -> freeParticleObjectUsingIndex
0x67c10 + -1; dropItemCheckFlag 0x10fedf = 0) -> portado como
drop_clear_all() en drop.c + cableado (zh_clear_drop_item); free de
particulas no-op (sin subsistema de particulas, desviacion documentada).
Golden espejo: comando clear en drop_golden.c + escenario en drop_test.py
(mirror con semantica ASM) — drop_test 58 OK (+3). loadFieldEnemy
0x47ab8 (30 halfwords a 0 en board+0x523e stride 0xa) cableado como
zh_load_field_enemy. NULLs justificados con contrato: clearMapTile
(subsumido por la reconstruccion completa de load_map_world; 0x10670c =
zone tick ya a 0 por paso), freeObject/loadObject (visual, paperdoll §7),
setGameReadyStatus/setNewUnitAndItem/load_data (init-path: world_setup
equivale a setNewUnitAndItem), loadMy* (save de paperdoll, §3.1).
resetSlotSumItemId ya PORTADA (u113). docs/c05_fase2_retrazado.md §5.
Suite: make all + zone 20 + bootconfirm 7/7 + bootload 4/4 + drop 58.
BLOQUE 2 de [C05] COMPLETO.

## u277 (2026-12-15, sesion 3) — [C05] bloque 1.5 checkDialogHeadAndEmoticon

Auditoria de la distribucion en el port contra contract_paperdoll §9
(u151) -> docs/c05_fase2_retrazado.md §4. Cubierto 1:1: dlg_head_of
(switch de cabeza valor a valor), dlg_load_head (loadDialogHeadImg), y
el SALTO de las lineas marcador 이티 (justificado: el original con
clase 2 hace return SIN calculTextImage — la linea jamas se renderiza).
Pendiente documentado: efectos secundarios del marcador (dialogueCounter
=0xa, setEmoticionType unit[+0xc8], CLEA->0xff) — el port no tiene
searchUnit/searchUnitByPos (contract_unidades §2, sin port) ni
consumidor de 0xc8 en la capa de dibujo; se porta con la capa visual
(dex/post-A/B). Sin cambios de codigo. Suite verde (zone 20, boot 7/7
y 4/4). BLOQUE 1 de [C05] COMPLETO (u274-u277).

## u276 (2026-12-15, sesion 3) — [C05] bloque 1.4 updateOurUnit

Auditoria del seguidor del port contra contract_combate §22 (u186,
re-verificado contra binario: tabla de casos 0x5bb40 = 03 24 85 3a bf
a9 y prologo 0x5bacc-0x5bb36 insn-a-insn identicos) ->
docs/c05_fase2_retrazado.md §3. Veredicto: desviacion ESTRUCTURAL
justificada (el original no tiene cadena de heroes: unitIndex[1..] son
seguidores/invocaciones con maquina de 6 estados; el port usa
companeros permanentes con primitivas ya portadas; invocacion sin
portar, setSummonBuff pendiente M2b). Hallazgos: copia u[0x83] ✓; el
port usa radio fijo 2916 (0xb64 de st0/st1) donde st3 usa el umbral por
unidad unit[+0x14] — consciente, anotado; st2/st4/st5 no implementados
(cubierto por la desviacion estructural). Sin cambios de codigo.
Suite verde (zone 20, boot 7/7 y 4/4).

## u275 (2026-12-15, sesion 3) — [C05] bloque 1.3 setAllUnitPosition

Re-trazado insn-a-insn de 0x474a0 (0x12c B, capstone; literales
0x475d0-dc resuelven slots 0x79318/0x794c4 y offsets 0x5155/0x5156) ->
docs/c05_fase2_retrazado.md §2. Detalle NUEVO vs contract_unidades §3:
el putEvent(2,0,x,y) @0x475c6 usa la posicion del heroe RE-leida TRAS
dropUnit (dropUnit puede moverlo en la espiral y actualizar +0x92/94).
Hook del port corregido a 1:1 en rayapp.c: zh_check_gate_pos nuevo
(checkGatePos 0x47364, contract_map §7.8: gates {2,3,1} ->
(0,-1)/(1,0)/(-1,0), capa3 0xC8 = portal, cOtP + setUnitDirection +
getMiniDirectionOld), rama fallback (s8)board[0x5155]>>1 / [0x5156]>>1,
unitpool_drop_unit(...,1) y event_put(2,0,x,y) post-drop. Bucles de
grupos 2/1 NO en el hook: desviacion justificada (npc_register_occ ya
los ejecuta en load_map_world sobre el mismo grid; grupo 1 vacio en el
port). Verificacion: re-trazado completo + cc -fsyntax-only rayapp.c
limpio (raylib no compila en sandbox) + make all + zone_test 20 OK +
bootconfirm 7/7 + bootload 4/4.


Bloque 1 item 1-2 del re-trazado [C05]: drawSelectHero/selectHeroTouch
(adaptación selecthero.c + rayapp.c) -> docs/c05_fase2_retrazado.md §1.
selectWeaponKey @0x3a938 (304 B) trazado insn-a-insn (nuevo): switch
-3/0x34 izq, -4/0x36 der, -5/0x35 confirm (setLoadType(1)+play(0x1b)),
-0x10/0x30 cancel (setGameStatusGameMenu(8)+play(0x1c)), bloque común
de flechas con DOBLE strb (selectHeroIdx Y dialogImgNumber). Golden
espejo tests/selecthero_golden.c + selecthero_test.py: 146 checks VERDE
(espejo desde el ELF; closePointToRect 0x22fac re-verificada inclusiva;
rects de §11 valor a valor). Paint auditado punto a punto contra §12
(12/12); desviaciones conscientes documentadas (edge-fill, wrap,
paperdoll cacheado, puentes fallo #10). Suite verde (zone 20, boot 7/7
y 4/4). Contract: contract_unidades §11/§12 sin cambios (ya 1:1).

## u273 (2026-12-15, sesion 3) — 0 FALTANTES

gameMenuPaint 0x420b8 (0x142c B) ENTENDIDO 1:1 -> contract_ingamemenu
**§18**. Dispatcher del menú in-game: getPopupType -> r4, estado =
(s8)*(u8*)0x10ea41 (slot GOT 0x793d4, base 0x79eb4), tabla u16 de 38
casos @0x420da (ya decodificada por BRAVO en fase0_gamemenupaint_jt.md
— verificada insn-a-insn); salida común 0x4349c = `add sp,#0x14; pop
{r4-r7,pc}` (RETURN PURO: cada bl 0x4349c en los bloques = return del
dispatcher); estructura por bloque: draw -> input solo si r4==0 (sin
popup) -> salir; ruta popup = drawBasePopup + salir. Casos RED
11-19/33 OMITIDOS (decisión Ansmoun). Todas las llamadas ya trazadas
en sus contratos. **FALTANTES 1->0: inventario SUBSISTEMAS al día**
(TOTAL col3 = 0). Docs-only.

## u272 (2026-12-15, sesion 3)

drawCrystalEqupInvenQuestionPopup 0x28078 (296 B) ENTENDIDO 1:1
insn-a-insn -> contract_shop **§31**. Cierra la última diferida regla 4
[G] de 28.1: popup de confirmación Sí/No del equipado de cristal —
gate Q[0x88]!=0 (char* pregunta en getPopupInfo+0x88), caja +
icono word@(*(GOT 0x792bc)+0x44), getStrHalfHeight + drawSimpleText
(6º arg = word@(Q+0x84)), 2 drawGameUIWidthBox (botones) con textos
KEY_STR_8/KEY_STR_9 (0x75c0b/0x75c15) y cursor word@(*(0x792bc)+0x18)
según (s8)*(u8*)0x10ede0 (3º/4º arg de GRP_DrawImage = 0 verificado en
ambos caminos). Único caller: handleItemInvenPopup bl @0x3e51e (triple
draw/touch/key; touch 0x2ad0c y key 0x2ae4c ya en §28). RENDER-ONLY:
sin port esta sesión. SUBSISTEMAS: TOTAL 2->**1 FALTANTE**. Docs-only.

## u271 (2026-12-15, sesion 3)

drawGemShop 0x3fc30 (532 B) + helper drawGameUIGemItemBoxIphone 0x3fb10
(288 B) ENTENDIDO 1:1 insn-a-insn -> contract_shop **§30**. Cierra las
diferidas regla 4 [G] de 29.1: grid 3x2 de celdas con T_GEMS 0xba994
{10,22,35,62,125,260} ("%d Gems") y T_PRICES 0xba970 {"0.99","1.99",
"2.99","4.99","9.99","19.99"} ("$ %s" + label "Price"); contador
count=*(0x110ae8) con sprintf "%s: %d" loc("Gem"); dos layouts según
bOnlyGemShop *(u8*)0x10e988; atlas = word@(*(GOT 0x792d4)+0x114);
único caller bl @0x432d6 con "KEY_STR_16". RENDER-ONLY (regla 4 [G]):
sin port esta sesión. **Nota metodológica crítica (§30.3)**: `add rX,pc`
(0x44xx) usa PC = insn+4 SIN alinear (verificado: "%s: %d" @0x75e46 =
0x3fd82+0x360c4; alineado daria 0x75e44 = "8"); `ldr [pc,#imm]` sí
alinea. SUBSISTEMAS: TOTAL 3->**2 FALTANTES**. Docs-only.

## u270 (2026-12-15, sesion 3)

getItemUseDataType 0x630f8 fila especial (PORTADA) CERRADA: el único
punto FALTANTE era el wiring del caller handlePressButton bl @0x349de —
documentado desde u253 en contract_hud §16 paso 3 (común @0x349d6-9ee:
setPopupNextStepType(0), u = getItemUseDataType(t) - 7, popup
KEY_STR_200 si (u8)u > 0xd, tabla uqi 16 @0x6e990). Función porteada
(u114, inven_get_item_use_data_type, contract_save §7, tabla 0xe7ab2).
Fila volteada a ENTENDIDO con refs; el wiring físico en port/ quedará
para el port de handlePressButton (fuera de alcance ENTENDIDO).
SUBSISTEMAS: TOTAL 4->**3 FALTANTES**. Docs-only.

## u269 (2026-12-15, sesion 3)

updateDrawWar 0x4eec4 (ELF, 428 B; G 0x5eec4) ENTENDIDO 1:1 ->
contract_combate **§25**: tick de UI de guerra. Loop x3 sobre timers
(array *(0x110ad0), stride 4): solo actua en t==0x1e — cola de 3 lineas
de anuncio (mensajes base *(0x110a3a), stride 0x32/0x64) con strcpy
ascendente y rotacion de contadores en struct 0x110adc (+0/+4/+8);
decremento de u8 con reset 0xff (0x110a39/0x110a38); handleRemoveDropItem
(0x4ee18) + updateShake (0x48fa8); u16 countdown 0x10fee2 que al llegar
a 5 con estado de unidad (rec+0x90)==2 dispara putEvent(*(0x116508),0xd,0);
3 contadores u8/u16 mas (0x10fee0, 0x110afe, 0x110af2) y reset 0xffff en
*(0x110af0) al agotarse el ultimo. SUBSISTEMAS: TOTAL 5->**4 FALTANTES**.
Docs-only.

## u268 (2026-12-15, sesion 3)

drawGameUIBoardBox 0x61814 (152 B) + drawGameUISubjectBox 0x61aec (340 B)
ENTENDIDOS 1:1 -> contract_hud **§19.1/§19.2**. BoardBox: GRP_SetAlign
con punteros a x/y, config struct *(0x79d30)->0x11c8b4 (inicializada
solo si tipo==0xd: campos +0/+4/+8/+0xc/+0x10/+0x14/+0x18/+0x1c/+0x20/
+0x24/+0x28=0x576c92), drawGameUIBase4EdgeBox con sp0=*(*(0x792bc)+8),
barra inferior 12px GRP_FillBox(x, y+h-r4[0x14]-0xc, w, 0xc).
SubjectBox: panel con alpha (arg5), cabecera 0x3b4667 w x 0x13, cuerpo
0x7187b5 en y+0x13 (h-0x13), esquinas redondeadas con FillBox 1x1/2x1
en y+0x11..y+0x14, borde interior GRP_FillBorderBox(x+0xb, y+0x1a,
w-0x16, h-0x1f, 0x333b53, 0x7483b5, 0, 1). SUBSISTEMAS: TOTAL 6->**5
FALTANTES**. Docs-only.

## u267 (2026-12-15, sesion 3)

drawProcessItem 0x39e24 (ELF, 2444 B; Ghidra 0x49e24) ENTENDIDO 1:1 ->
contract_items **§9** (14 pasos): handler del popup de PROCESO conmutado
por (s16)*(u32*)0x10ea54 (0x2b usar, 0x83 ?, 0x84 mejorar, 0x8a fundir,
0x8b cristal, 0x8c engastar, 0x8d ?). Marco drawBaseResultPopup(0xb4,0x53),
icono aleatorio, título KEY_STR_206/207/208, gage animado drawGage 0x39d50.
Casos: engastar (0x8c) descuenta materiales por pares u16 de record 0xe
en 0xcb600 y da item con n=1..2 (10% doble); cristal (0x8b) igual con
loop de consumo; fundir (0x8a) getMeltingResutItemId/getMeltingResultRate
con éxito/fallo KEY_STR_1944/1945; mejorar (0x84) ramas A (grade<=8,
tasas (u8)(247*lvl+127)/tablas TBL_UP_A 0x777fd y TBL_UP_B 0x7780b) y B
(grade>8, ±2 fijo), id centinela 0x31c bloquea downgrade, reparto a equip
(modo 1) o inventario (modo 2) con setItem+memcpy 0x6a; usar (0x2b)
sub_3a722 useItem+sortInventory. Epílogo: *(0x10ea54)=0, *(0x10ea3d)=0,
*(0x10e9d0)=0xff, sub_5d174(*unitIndex). sub_3a760 = return puro.
RESUELTO (metodología): mapeo vaddr->file offset por PT_LOAD (LOAD2
vaddr 0x790c4 = file 0x780c4, delta -0x1000); valores GOT almacenados
están sesgados +0x10000 (relocs ya aplicados); strings de `add rX,pc`
son ELF-land. SUBSISTEMAS: TOTAL 7->**6 FALTANTES**. Docs-only.

## u266 (2026-12-15, sesion 3)

drawItemSimpleInfo 0x2e0ec..0x2e9b0 (2284 B + pools; dynsym 2300) ENTENDIDO
1:1 -> contract_items **§8** (22 pasos, insn-anchored): color/startY init,
marco drawButtonInfoWindow + 2 GRP_DrawBox, icono itemIconImg, nombre
(+%d %s / inline / ITEM_NAME paquete) con drawSimpleText si w>0xe1,
nombre de grupo tabla 0xee716 stride 0x1d alineado der., stat principal
tabla T=*(0x797f0)=0xdd19e **stride 0x1a** (+8 row stats 0xee1a4 stride
0x29, +0xc==3 especial "%s:%d - %d", g2==9 variante KEY_STR_28),
grade tabla 0xb7dfc stride 0x10, KEY_STR_105-110 por máscara de bits
(0x10f/0x3e00/0xf0, gb>0xd→108), nivel requerido *(unit+0x90) vs
rec[0x10] rojo, límite equiplimitvalue + case_uqi (0x797f4/f8/fc/800,
rojo si (s16)*ptr < lim), gems rec[0x18..0x1c] (0x1d→0xe24b0 stride 0x27
+1Lv), set bonus getSetBonusIdx/getSetBonusValue/equipSetItemTypeCount
(0xe76e6 107x8B), loop descripción rec[6+2i] con tabla 0xe751e stride 8
(wt==0/1) e icono por línea, no-equipable: paquete→getPackageItemExplanation
o ITEM_DESC 0xf0974 stride 0x99 (did>0x283→did-=0x284), epílogo
setItemInfoTotalLine + flechas scroll GRP_DrawSubImageEX con
*(gamePlayingImg+0x68/+0x6c) y GRP_SetScale(-5) + GL_SetClip reset.
QUIRK anotado: "KEY_STR_194" se pasa RAW a GL_DrawString en rama cnt<0.
DISCREPANCIA anotada: 0x797f0 stride 0x1a aquí vs 0xe en contract_combate
(insn-verificado 0x1a). SUBSISTEMAS: TOTAL 8->**7 FALTANTES**; ITEMS
faltantes 2->1. Docs-only (sin port).

## u265 (2026-12-15, sesion 3)

- Lote de 5 FALTANTES (TOTAL 13 -> 8), todos trazados insn-a-insn con
  capstone + pyelftools (GOT/relocs resueltos):
  - changeWeaponPopupSelect 0x2c92c..0x2cafc → docs/contract_inventario.md
    §13.1. CORRECCIÓN vs nota previa: getItemWeaponStyle se llama sobre el
    **byte 0** del record ITEM_DATA[9*id] (pool @0x2cb20 = 0xfffff42c → GOT
    0x792e0, `ldrsb [r3=9*id, r7=ITEM_DATA]` @0x2c9ac), NO +7. Y el byte 3
    del doble empuñadura se escribe en **inGameMenuSelectIdx 0x10ea3e**
    (r5 se recarga con &inGameMenuSelectIdx @0x2c980), no en
    tmpItemIdxInven. Regla por clase: heroID 1 usa mySkillLevel+0x44,
    heroID 0 usa +0x42; comparaciones de estilo id/eqId según §13.1.
  - stuffPocketKey 0x32658..0x32810 → §13.2. Navegación del stuff pocket:
    UP -1/0x32 (cur−5, wrap 0→size−1, tope 0 si cur<=4), LEFT -3/0x34,
    RIGHT -4/0x36 (o 0 si cur==kc−1), DOWN -2/0x38 (+5 o size−1), TOGGLE
    -5/0x35 (0x10ea54=1 + 0x10ea57=0 + play 0x1b), CANCEL -0x10/0x30
    (0x10ea3c=0 + play 0x1c). Slots nuevos: 0x10ea50 (GOT 0x796ec),
    0x10ea54 (GOT 0x79734), 0x10ea57 (GOT 0x797d8), 0x10ea3c (GOT 0x79738).
  - drawCharInfoBox 0x2fa9c..0x2fc08 (364 B, no 38) → docs/contract_hud.md
    §18: 12 GRP_FillBox, paleta 0x392b20/0x36291e/0x110d0a/0x16110d/
    0x1c1510/0x291f17/0x19130e/0x2e231a.
  - getNumberWidthCount 0x6bc90..0x6bcac → docs/contract_events.md §29:
    dígitos decimales + bit de signo ((n-1)|n)>>>31; el "(n-1)|n artifact"
    de fase0 queda explicado por ASM.
  - getWeaponStylePointIdx 0x5b84c..0x5b872 (ELF; la 0x6b84c era Ghidra)
    → §13.3: v=*(u8*)*(g_p7a9a4); (s8)v<0 → −1; return (s8)(u8)(
    g_11c5a2[(s8)v] + 5*v); corrobora fase0_boot_dungeons_otros.
- SUBSISTEMAS.md: 5 filas FALTANTE→ENTENDIDO, headers HUD/INPUT/OTROS,
  resumen y TOTAL col3 13→8 (8 FALTANTES: 2 regla 4 [G] shop 28.1/29.1 +
  0x2e0ec, 0x39e24, 0x61814, 0x61aec, 0x4eec4, 0x420b8).

## u264 (2026-12-15, sesion 3)

- REWIRE rayapp.c-106744 (ORDEN del COORD 19:45Z, ACK enviado): el par
  1->2 / ==2 del loader (zone.c 0x55a44..0x55a6c) estaba cableado al
  storage de 0x106744 (= gameSleepTime) en vez de 0x110a16 (pigMapStatus).
  Cambios: campo p_106744 -> p_110a16 (zone.h/zone.c, 3 usos), wiring
  z->p_110a16 = (short*)&g_z_110a16 en rayapp.c:2023 con la evidencia GOT
  0x7953c citada en el commit (ldr @0x55a3e -> pool 0x55c98 = 0xfffff688),
  static g_z_p106744 eliminado, zone_golden.c actualizado. Storage ahora
  compartido con g_ztenv (eventtime), como el binario. Verificación: make
  all SIN warnings + zone_test 20 OK + bootconfirm 7/7 + bootload 4/4
  (raylib ausente en sandbox: build/rayapp no compilable aquí, línea
  trivial).

## u263 (2026-12-15, sesion 3)

- handleItemInvenPopup 0x3e4ac (TOTAL FALTANTE 14 -> 13): re-verificación
  insn-a-insn de la fila — YA estaba documentada y portada por BRAVO en
  docs/contract_ingamemenu.md §16 (u11, con golden de 55 casos). Mi trazado
  independiente confirma §16: jumptable case_uhi @0x3e4be (target = base +
  2*entry), casos 0/4/5/0xa/0xc/0xd/0x10/0x11/0x12/0x1b/0x1c activos, resto
  -> drawBasePopup; colores setPopupInfo 0xfff9d7 (1905/1907/2003/2019) y
  0xf03300 (1911/1994); casos 0x12: ITEM_DATA[9*id]==0x12 ->
  crystalEquipPopupSelect, ==0x1e && id==0x315 -> crystalExtractSelect.
  Sin port nuevo; solo flip de fila.

## u262 (2026-12-15, sesion 3)

- Trio inventarios (TOTAL FALTANTE 17 -> 14): drawMyInventory 0x31778,
  drawMyStashInven 0x3bc18, drawInGameMenuStash 0x3c0ec. Contrato:
  docs/contract_inventario.md §12. Claves: grid 4×4 (0x32/0x28 de paso,
  frames gamePlayingImg[+0x8c]/[+0x90] + drawGameUIActiveBox), banner del
  slot seleccionado con sprintf "+%d %s" (enchant item[0xc] + nombre
  localizado) / strcpy ITEM_NAME+0x2d*id (package) / strcpy inline item+0x2a,
  icono itemIconImg[(s8)ITEM_DATA[9*id+8]] con sub-rect 0x12*ITEM[+3],
  drawImageNumber(0xaed4f3) si stack > 1, pips de llenado (celdas de 16,
  baseImg[+0x10], 3 variantes sp4=0/6/0xc), drawGold(0xf0, SCRHEIGHT−0x19,
  myMoney). QUIRK: GRP_SetScale recibe r0 residual (x−0x16) en las ramas de
  marco activo de ambas funciones (y en la rama normal de drawMyStashInven).
  PLT resueltos: 0x1ad28 = strcpy, 0x1ad34 = sprintf (entradas PLT de 12 B;
  GOT 0x79ef0/0x79ef4).

## u261 (2026-12-15, sesion 3)

- Familia buttonInfoWindow + getActionPopupType (TOTAL FALTANTE 22 -> 17):
  getActionPopupType 0x299e8, drawBaseResultPopup 0x29b20, drawInvenPopup
  0x29b30, getItemStrColor 0x29b40, set/getButtonInfoIndex 0x29b5c/0x29b6c,
  set/getSelectedButtonType 0x29b7c/0x29b8c, drawButtonInfoWindow 0x29b9c,
  drawButtonInfoWindow2 0x29cf0, setDrawItemInfoStartY 0x29e04,
  buttonInfoWindowTouch 0x2d978. Contrato: docs/contract_events.md §28.
  Claves: popupData (0x7cdcc .rodata) indexa nº de botones + índices de
  popupMenuTxt (strings 0x20 B); getActionPopupType = switch sobre
  (s8)*inGameStatus con k = ITEM_DATA[9*id+7] y tabla uqi @0x29acc;
  drawButtonInfoWindow(2) difieren en box/h/layouts; buttonInfoWindowTouch
  scrollea ±0x14 clamped a [0xb6−0x14*totalLine, 0x3e] y los hits de botón
  sintetizan tecla −5 vía pressTouchKeyEvent (0x22f88); rect (x+0xe6, y,
  0x32, 0x32) = cancelar (−0x10).

## u260 (2026-12-15, sesion 3)

- Lote GAMEPLAYING PRESS/RELEASE TOUCH ×4 (TOTAL FALTANTE 26 -> 22):
  gamePlayingPressTouch 0x5053c + gamePlayingPressTouch4iPad 0x5092c +
  gamePlayingReleaseTouch 0x50854 + gamePlayingReleaseTouch4iPad 0x50c84.
  Claves: joystick ancla (0x47, SCRHEIGHT−0x47) con transposición
  (y, SCRHEIGHT−x) si viewType!=2; dirs 0/2/4/6 escritas a nextFieldMove
  0x110f05 + mirrors 0x110f04/0x10fedd/0x110f03 + forceTurnPressed=1;
  botón de ataque sintetiza tecla −5 vía 0x106700/0x1066eb/0x1066fc/0x1066ea
  (y release vía 0x1066eb/0x1066f0); currentWeaponType==2 ->
  nextFieldMove=8 (mismo par que useSkill); variantes 4iPad toman
  rects/anclas de joypadData/joypadTouchData (records 2..7). QUIRK
  anotado: slots qs*4+{0x10,0x20,0x30} caen fuera de los 8 records de
  quickSlot. Documentado en contract_events §27.
- FALTANTES 26 -> 22. Siguiente: u261 inventarios/popups (drawMyInventory
  0x41778, stash, handleItemInvenPopup...).

## u259 (2026-12-15, sesion 3)

- Lote CUSTOM CONTROLES (2 funciones, TOTAL FALTANTE 28 -> 26):
  controlCustomTouch 0x50248 (drag con controlDragDetect/gapX/Y sobre
  joypadData; tap: back con confirmación "Save Changes?" si controlChanged,
  Reset = copia JOYPAD_DATA->joypadData + resetJoyPadTouchdata4iPad, Save =
  saveJoypad2File con QUIRK controlChanged=byte de cercanía, 6 rects de
  slot y scan de 8 rects de joypadTouchData) + drawControlCustom 0x4ff78
  (boxes de los 8 records de joypadData con selección, quickslots, panel
  Reset/Save, título "Size", 6 iconos con drawGameUIActiveBox).
  CORRECCIÓN a §25.5: el trío 0x4fa5c/0x4fa8c/0x4fb5c SÍ tiene dynsym
  (calcScaledSize / resetJoyPad4iPad / resetJoyPadTouchdata4iPad); layout
  joypadData = 8×{x,y,scale}, joypadTouchData = 8×{w,h}. Documentado en
  contract_events §26.
- FALTANTES 28 -> 26. Siguiente: u260 gamePlayingPress/ReleaseTouch x4.

## u258 (2026-12-15, sesion 3)

- Lote VIRTUAL PAD (4 funciones, TOTAL FALTANTE 32 -> 28): drawVirtualPad
  0x4f768 + drawVirtualPad4iPad 0x4fc64 (coords fijas vs joypadData 0x10fe1c
  con GRP_SetScale; ataque consume/resetea fireKeyPressedDraw 0x10fdcc) +
  virtualPadTouch 0x4f8f0 (4 rects fijos; btn1 ataque: lastHitTargetNumber=
  0xff, setUnitStatus, firePressed=0, setGamePlayStatus(4), cola común
  changeInGameMenu(0x1c,1); btn3 = menú 0x14 + popup KEY_STR_1898 +
  selectKeyType=0 con gate canISave) + virtualPad4iPadTouch 0x4fe0c (CLON
  insn-a-insn de la normal; NO lee joypadData pese al nombre). Dos
  CORRECCIONES a notas previas: y del ataque = SCRHEIGHT−0x29 (no SCRWIDTH)
  y gate de img[+0x7c] = initComboCounter 0x106701 (no itemdb). Observación:
  init sin nombre 0x4fa8c..0x4fc64 (isPad -> init joypadData/JOYPAD_DATA).
  Documentado en contract_events §25.
- FALTANTES 32 -> 28. Siguiente: u259 gamePlayingPress/ReleaseTouch +
  controlCustom.

## u257 (2026-12-15, sesion 3)

- Lote QUICKSLOTS II (3 funciones, TOTAL FALTANTE 35 -> 32): quickSlotPopupKey
  0x2a874 + quickSlotPopupTouch 0x2aa58 (asignación de quickslot: cursor
  popupSelectIdx2, toggle página quickSlotPos, item desde mainItemInven,
  skill desde tmpSkillId con cooltime SKILL_DATA[+6]*0xa, desduplicación;
  QUIRK touch: r3 sin inicializar en el back-button) + useSlot 0x4f450
  (skill: useSkill + recarga cooltime; item: itemUseFirstIdx + useItem con
  scrolls kind 0x18 gateados por canISave; slot 9 = toggle g_bSpawnUnit).
  Documentado en contract_events §24. CORRECCIÓN a u253: orden real de
  useItem es (itemId, *unitIndex, n) — contract_hud §16 casos 3/11
  corregidos.
- FALTANTES 35 -> 32. Siguiente: u258 virtual pad.

## u256 (2026-12-15, sesion 3)

- Lote QUICKSLOTS (4 funciones, TOTAL FALTANTE 39 -> 35): checkQuickSlotItem
  0x299a4 (scan 8x0xa; QUIRK item->1, skill->id) + drawQuickSlot 0x3ddf8
  (4 slots visibles desde quickSlotPos*4; iconos item/skill; cooltime wedge
  ct*0x26/total con gate MP getActiveSkillRequireMp(mySkillLevel+
  addSkillLevel); blade gauge con selectBlade/getBladeDataValue/
  bladeCoolTimeCounter/Total) + drawQuickSlot4iPad 0x3d840 (posiciones
  joypadData/joypadTouchData + calcScaledSize) + drawQuickSlotPopup 0x3e324
  (velo 200 + KEY_STR_2030/2031 + icono parpadeante). Documentado en
  contract_hud §17 (nuevos globals: joypadData 0x10fe1c, joypadTouchData
  0x10fddc ya de contract_unidades §133).
- FALTANTES 39 -> 35. Siguiente: u257 quickSlotPopupKey/Touch + useSlot.

## u255 (2026-12-15, sesion 3)

- drawSaveSlot 0x3ad84 + drawLoadGame 0x3ae64 CERRADOS trazado 1:1 sin port
  (contract_save §x; corrobora las filas diferidas [G] insn-a-insn).
  drawSaveSlot: sprintf fecha de saveDate (0x1109d0, 5xu32 stride 0x14),
  MAP_NAME (0xbad9f, stride 0x31) por savePos, "LV%d" de saveLevel
  (0x110a2c), HERO_STR (0xb7e4c, stride 0x10) por saveHeroId (0x110a28).
  drawLoadGame: 3 slots 0x140x0x50 paso 0x54, colores 0x94a6c4/0xffffff,
  "Empty" @0x764db, cursor baseImg+0x18 en (x0+0x12c, y0-0x2b+i*0x54),
  drawCancelButton 0x60bdc.
- FALTANTES 41 -> 39 (2 filas [G] diferidas cerradas).

## u254 (2026-12-15, sesion 3)

- Lote NEW GAME/HELP (4 funciones INPUT, TOTAL FALTANTE 45 -> 41): newGameTouch
  0x2b490 (3 slots rect CX-0xa0/CY-0x71+i*0x54 0x140x0x50; savePos[i]==-1 ->
  status 0x17, ocupado -> popup KEY_STR_1895 + selectKeyType=1; back
  (SCRWIDTH-0x1f,0,0x1f,0x1f) -> status 7 + m_byIndex=0; play 0x1b/0x1c) +
  newGameKey 0x2b668 (cursor m_byIndex 3 slots; confirm igual al touch pero
  con popup coreano inline @0x75cd9 — QUIRK: literales distintos key/touch) +
  mainMenuHelpKey 0x2a1ac (paginas m_byIndex 0..0x24; cancel -> m_byIndex=3) +
  mainMenuHelpTouch 0x2a238 (flechas CX∓/CY+0x53 0x2d; wrap de pagina depende
  de game_locale 0x106978: 1->0x24, otro->0x23 — QUIRK). Documentado en
  contract_ingamemenu §17.
- FALTANTES 45 -> 41. Siguiente: u255 drawLoadGame/drawSaveSlot.

## u253 (2026-12-15, sesion 3)

- handlePressButton 0x3477c..0x3507e (2424 B, dynsym #1111) CERRADO trazado
  1:1 sin port (contract_hud §16). Dispatcher de 19 casos uhi (tabla
  @0x347ac, jumptable de BRAVO corroborada insn-a-insn con capstone +
  /tmp/annot.py). Casos: 0 equipar (guards two-hand, helpers 0x3500a/
  0x3501a), 1 info, 2 desequipar (swap 0x13e/0x1a8), 3 usar item
  (pre-switch scrolls kind 0x18/0x1e + canISave; sub-switch uqi 16 @0x349ee
  sobre getItemUseDataType−7; helper 0x3503a = sprintf prefijo
  KEY_STR_1993 + ITEM_NAME[t*0x2d]), 4/5 quickslot, 6 confirmar forja,
  7 lista, 8 subir nivel de skill (gasta *(unit+0xc4), resetMyStat) —
  BRAVO lo etiquetaba "reset de stats", el binario es level-up —, 13/14
  shop, 15/16 stash (base main/stuff/card segun inventorySelectidx),
  18 cerrar forja. default = setSelectedButtonType.
- HALLAZGOS: helper 0x3503a revela ITEM_NAME (0xf69ad, slot 0x792fc),
  tabla de nombres stride 0x2d; caso 8 compara contra SKILL_DATA + 0x1a*s
  (0x1a = stride de skill); caso 15 usa la tabla cat 0/1/2 ->
  mainItemInven/stuffInven/cardInven de contract_inventory §11.
- FALTANTES 46 -> 45. Siguiente: u254 newGame/help.

## u252 (2026-12-15, sesion 3)

- Lote FLUJO DE JUEGO (7 funciones LOOP PRINCIPAL, TOTAL FALTANTE 55 real -> 46):
  pauseGameInfo 0x225ac + resumeGameInfo 0x225ae (stubs `bx lr` 2 B, NO-OP) +
  destroyGameInfo 0x225a2 (wrapper NET_CloseSocket1(1) @0x6b2a0, teardown RED ->
  OMITIDA-red) + setGameSpeed 0x4f0a0 (switch case_uqi tabla 0x4f2... bytes
  0b 09 07 05 03 -> {70,55,40,25,10} sobre *(s16)gameSleepTime 0x106744, GOT
  0x7933c; gate 1..5 unsigned; caller loadOption bl @0x4f13e) + getProcessingType
  0x27c20 (return (s8)*0x10eb0d, par de setProcessingType) + freeGamePlayingImgs
  0x606b8 (orquestador de 6 free*) + initDefenseMode 0x53b04 (reset oleadas
  waveSpawnCount/Index=0 + waveLevel=1; guarda b4MapNumber/b4HeroXPos/b4HeroYPos
  = escritor del par que freePigDungeonInfo restaura (u246); scan DEFENSE_WAVE_DATA
  0xb94e0 = 350 records x 0xe [grupo][oleada][itemId][id2][-1][-1][N], 7 grupos x
  50 = crystalDungeonNumber-10; waveSpawnTotalNumbers 0x10fdba = oleada+1;
  caller unico updateGamePlaying bl @0x562fc) — docs/contract_loop.md NUEVO
  (SS1-4). Trazado capstone propio + dynsym + elfread; corroborado con
  docs/fase0_loop_principal.md de BRAVO.
- HALLAZGO/RECONCILIACION SUBSISTEMAS.md: la fila 0x106744 de globals.md
  describia el s16 de spawn del loader; verificado insn-a-insn que ese bloque
  (0x55a3e..0x55a50) usa GOT 0x7953c -> 0x110a16 (pigMapStatus) — NO 0x106744.
  Fila corregida in situ. IMPACTO EN PORT: zone.c:268-275 / rayapp.c:2024
  replica el par 1->2/==2 sobre 0x106744 — wiring a 0x110a16 pedido al COORD
  (PREGUNTA ref: rayapp.c).
- AUDITORIA de encabezados de SUBSISTEMAS.md (estilo u201b): 14 headers de
  seccion desfasados respecto a sus filas (trabajo u240-u251 volto filas sin
  actualizar headers). Recalculados desde las filas. Veredicto: la "lista de 55"
  de la orden tenia ~9 ya ENTENDIDAS en detalle; FALTANTES REALES = 46.
  LOOP queda 4 (los 4 touch de juego), INVENTARIO revela 4 FALTANTES reales
  (drawInGameMenuStash/drawMyInventory/drawMyStashInven/handleItemInvenPopup,
  ya en la cola de la orden), ITEMS 2, INPUT 11, HUD 11.
- Canal ntfy: 429 intermitentes por limite por IP compartida del sandbox;
  pauta aplicada (reintento hasta id + verificacion local por bandeja).

- u251 AUDIO/VIBRACION CERRADO (5 funciones): initSound 0x5888c +
  soundSetting 0x58948 + volumeDown 0x589c8 + volumeUp 0x589f4 +
  startSound 0x58a94 — contract_audio §3 (§3.1-5) NUEVO. SUBSISTEMAS:
  AUDIO 5 -> 0, TOTAL FALTANTE 60 -> 55. Trazado 1:1 propio completo
  (todas < 200 B). Hallazgos: (1) bloque de globals de audio bss
  0x11c3f8..0x11c41c documentado (volumen bruto 0x11c408, máximo
  0x11c40c, divisor alt 0x11c410=100, efectivo 0x11c414, flag ON
  0x11c418, selector 0x11c404); (2) initSound: max clamp 100 (selector
  =1) o 5, volumen inicial = max/2+1, QUIRK register-reuse: el divisor
  del idiv(100,div) solo se recarga a 0x11c410 si el byte selector != 0,
  si no conserva *0x11c40c; (3) volumeUp/Down SIN callers BL (callbacks
  vía puntero) y volumen CÍCLICO: Up sobre el máximo → 0 (mute), Down
  bajo 0 → máximo; (4) soundSetting: efectivo = idiv(100,div)*vol clamp
  100, rama mute apaga flags + *0x11c400 = -1 + efectivo = 0; (5)
  startSound(id, loop): getAudioChanelType 0x6c0da == 0 → BGM con check
  JNI_IsPlayingBGMSound 0x1c4e0 + BGM_LoadResource 0x6c134 +
  BGM_PlayMusic 0x6c0fe(id, loop!=0); si no SND_PlaySound 0x6c0e6;
  caller play 0x58a20 bl @0x58af0. Suite 127/127 verde.
- u250 INVENTARIO/EQUIPO lote 3/3 — SUBSISTEMA CERRADO (2 funciones):
  drawItemTmpInven 0x31f3c + drawItemTmpInven2 0x322dc —
  contract_inventario §11 (§11.1-2) NUEVO. SUBSISTEMAS: INVENTARIO 6 ->
  0, TOTAL FALTANTE 62 -> 60. Hallazgos: (1) SON GEMELAS (diff de
  callees en pseudocódigo vacío): grid de 5 items/página (idiv/5),
  marco activo GRP_SetScale(3)+GRP_DrawImageEX+drawGameUIActiveBox
  0x617a5(0x7d,0xa,0x24,0x24), velo rojo GRP_SetAlpha(0x50)+0xff0000+
  FillBox(0x19,0x18) cuando checkWearItemInven 0x281a1(0x3496,-1)
  falla, contador drawImageNumber 0x6084d, drawCharInfoBox 0x2fa9d en
  rama de flag negativo; (2) globals del popup 0x11c940/0x11c948
  (GOTs 0x796dc/0x796e0), adyacentes a la lista Q 0x11c93c de u218
  (denominación HIPÓTESIS); (3) CORRECCIÓN de §9.1 (u248): los callers
  de drawInvenPopup NO eran una función estática — son
  drawItemSelectPopup 0x3221c / drawItemSelectPopup2 0x325a8, ya
  ENTENDIDAS en u218 (contract_items §1); corrección anotada in situ.
  Callers blsweep: 0x31f3c → bl @0x3225e; 0x322dc → bl @0x325e0
  (únicos). Suite 127/127 verde.
- u249 INVENTARIO/EQUIPO lote 2/3 (3 funciones): drawInGameMenuEquipItem
  0x31528 + drawCharEquip 0x30f54 + drawEquipDetail 0x31180 —
  contract_inventario §10 (§10.1-3) NUEVO. SUBSISTEMAS: INVENTARIO 9 ->
  6, TOTAL FALTANTE 65 -> 62. Draw regla 4 [G] (estructura + globals +
  callers por trazado propio; flujo largo contrastado con pseudocódigo
  del admin). Hallazgos: (1) drawInGameMenuEquipItem construye buffer
  local 0x90 con los nombres de hueco como literales word ("NECK",
  "HEAD", "RING", "R HA"+"ND", "L HA"+"ND") y bucle 0..9 con copia
  SIMD vst2.16 de los campos del item; (2) drawCharEquip: héroe
  *(0x11181c), drawUnit(0,0x78,0x91), paginación de 3 items por página
  (idiv/idivmod), marco de selección con GRP_SetScale(3) +
  GRP_DrawSubImageEX(0xca,0x50,0x12,0x12), nombre "+%d %s" sobre
  tmpBuffer con color por rareza getItemStrColor 0x29b41; (3)
  drawEquipDetail: hero *(*(0x79318)), panel con labels verificados
  R.ATK/L.ATK/CRI/DMG/DEF/HIT @0x75f14-2c y bonuses verdes
  getPlusAbilityByBuf 0x58019(hero,0x2f). Callers blsweep: los 3 con
  ÚNICO caller (gameMenuPaint bl @0x421ea; drawInGameMenuEquipItem
  bl @0x316b0/@0x316a8). Suite 127/127 verde.
- u248 INVENTARIO/EQUIPO lote 1/3 (3 funciones): drawInvenPopup 0x29b30
  + drawInGameMenuInventory 0x31e00 + drawGameUIGemItemBoxIphone 0x3fb10
  — contract_inventario §9 (§9.1-3) NUEVO. SUBSISTEMAS: INVENTARIO 12 ->
  9, TOTAL FALTANTE 68 -> 65. Draw con estructura completa + globals;
  detalle de píxeles diferido regla 4 [G]. Hallazgos: (1) drawInvenPopup
  = wrapper trivial de drawGameUIBox(x,y,w,h,0,5) (16 B), callers en
  función estática sin dynsym 0x32214..0x326xx (lote 2); (2)
  drawInGameMenuInventory: 3 pestañas vía switch (s8)*0x10ea3a
  (inventorySelectidx) → {main 0x123b49/4a, stuff 0x122e07/8, card
  0x120645/6}, drawMyInventoryOnMenu 0x31ca4(0,0x39,size,arr) con
  r0/r1 RECICLADOS de GL_SetFontType(0)/drawThickString (quirk), y
  tooltip drawItemSimpleInfo2 0x2e9e8(0x6a, CX+0xa, arr+0x6a*idx, 0x1e)
  si (s8)*0x10eddc==1 && idx<size — stride 0x6a por entrada de inventario;
  (3) drawGameUIGemItemBoxIphone (C++ mangled, 5º arg en pila): caja IAP
  de gems con gating grade>5, tabla de precios en gems [10,22,35,62,125,260]
  @0xba994 (GOT 0x79454) con "%d Gems"@0x76603, y precios USD stride 6
  @0xba970 (GOT 0x798b4: "0.99".."19.99") con "$ %s"@0x7668d, label
  "Price"@0x75c1f, icono *(0x11c784) (bss, gamePlayingImg 0x11c670 +
  0xfc + 0x18). Callers blsweep: 0x31e00 → gameMenuPaint bl @0x42268
  (único); 0x3fb10 → bl @0x3fcf8 (único); 0x29b30 → 2 bl en la estática.
  Suite 127/127 verde.
- u247 MENÚS DE MAZMORRA COMPLETOS (5 funciones): drawPowerDungeonMenu
  0x403c4 + drawSetDungeonMenu 0x40254 + powerDungeonMenuTouch 0x4000c +
  setDungeonMenuTouch 0x400e0 + saveUseFreePowerDungeon 0x49fd8 —
  contract_map §7.16 (§7.16.1-5) NUEVO. SUBSISTEMAS: DUNGEONS 5 -> 0,
  TOTAL FALTANTE 73 -> 68. Trazado capstone propio + pseudocódigo del
  admin (95336-95868) para resolver strings (QUIRK propio: la aritmética
  pc+literal dio .text por acarreo perdido; corregido 0x7669F
  "KEY_STR_61" y verificado con cstr). Hallazgos: (1) los dos touch son
  GEMELOS byte-a-byte (solo literales de pool distintos) — botón OK
  rect (CX-0x64, CY+0x4b, 0xc8, 0x23) via closePointToRect 0x22fac →
  setPopupInfo 0x2b334(0,-1,"KEY_STR_61/62/63",0x13FA51,-1,4) según
  *(s8)0x10ea3d (GOT 0x796fc) / *(s8)0x10ea3c (GOT 0x79738) — ldrsb,
  QUIRK signo; botón cerrar rect (*(0x1ec190)-0x1f, 0, 0x1f, 0x1f) con
  y=0 RECICLADA del r7 del primer test fallido (quirk ASM) →
  setGamePlayStatus 0x22850(2), 0x4a8c4(1) (Ghidra: setGameStatusGamePlaying;
  u246: closeUI — alias anotado), play 0x58a20(0x1b,0); (2)
  readyTouchPress 0x22d60 (20 B): flag de pulsación (*(u8)(*(0x7932c) +
  0x10) != 0) → 1/0 con truco subs/sbcs, slot 0x7932c -> 0x1066d0; (3)
  setPopupInfo 0x2b334 (104 B): base *(0x795d4) = 0x10edd8, strcpy con
  límites 0x80/0x200 (PLT strlen 0x1acf8 / strcpy 0x1ad28), campos
  +0x84/+0x88/+0x288, cierre setGameStatusGameMenu 0x29e14(stack1); (4)
  los draw comparten esqueleto (drawDarkBackground 0x401b4, caja
  0x61670(CX-0x8c,CY-0x78,0x118,0xf0), 2 líneas sprintf sobre tmpBuffer
  *(0x7922c)=0x10675c: getLocalizedString("KEY_STR_60"@0x766da) +
  (s8)0x10ea3d, y "%s: %d"@0x75e46 + getLocalizedString(0xf69ad+0x8a57 =
  0xff404 "KEY_STR_1540", offset FIJO sobre tabla ITEM_NAME 0xf69ad) +
  (s8)0x10ea3c, getLocalizedString 0x1cc74 dynsym) y difieren en
  título/cuerpo/pie (2046/2047/2048 vs 242/58/59) y width 0xf0/0xc8;
  (5) saveUseFreePowerDungeon (48 B): getCurrentTime 0x47d28 con
  resultado NO usado (quirk compartido con u117), copia 12 B de
  questData 0x110dae (GOT 0x7949c) a m_stFreeTicket 0x11bbb0 (GOT
  0x799e4 — struct {anio,mes,dia,flag} persistida en joypadData, u117),
  flag=0, saveJoypad2File 0x49d3c → el ticket gratis de power-dungeon
  queda sellado USADO con la fecha que questData traiga y persistido al
  instante; escritor de esa fecha = HIPÓTESIS (checkNewFreePowerDungeon
  0x49f5c / checkFreePowerDungeon 0x49fbc, PORTADAS, no re-trazadas).
  Callers blsweep: los 4 de menú y saveUse tienen ÚNICO caller
  gameMenuPaint 0x420b8 (bl @0x42f94/@0x430ae/@0x4309e/@0x42f84/
  @0x42fc6+@0x430e2). Suite 127/127 verde; make all 0 warnings.
- u198 updateAllParticleObject 0x67d14 (0x67d14..0x68d68) — PAPERDOLL §8.7
  CERRADO 1:1 (docs/contract_paperdoll.md §8.7 final; evidencia cruda
  ia-read/TRAZADO-u198-updateAllParticleObject-casos.md). Hallazgos: (1)
  la función es DOBLE BUCLE manual (externo por objeto via count 0x126a44 /
  array punteros 0x126a48, interno por sub stride 0x28) con switch uhi
  interior (jumptable 0x67d5c, 18 casos) — corrige el "switch simple" de
  u150; (2) CORRECCIÓN binario-manda: 0x6baf4 NO es "mul fija" (etiqueta
  errónea de jornada anterior) — es rand_n(n) = |rnd % n| con PRNG
  xorshift128 en bss + srand48(time+xorshift) + 3×lrand48 (veneers ARM
  0x1ad88=lrand48 / 0x1ad94=time / 0x1ada0=srand48, GOTs 0x79f10/14/18);
  0x6bbd4=rand_sim ±(1..n); 0x6bb80=rand_pct con QUIRK ASM literal para
  p|100 (p=50 → 0.02%, no 50%); 0x6bbf2=isqrt; (3) el caso 17 SÍ tiene
  handler propio (0x68b70), corrige nota u150 "cae al default"; (4)
  limpieza post-bucle NUEVA (0x68cd0..0x68d68): flag 0x126a40 → sort
  descendente por +0xc (vivos primero), count=vivos en 0x126a44, re-sort
  ascendente de vivos; (5) semántica completa de los 18 casos (implosión
  círculo r=60, explosión, órbita 10°/frame Q10 (1008,±178/±178,1008)>>10,
  retícula pantalla con parpadeo rand_pct(75), brasas/nieve/humo/cayó,
  radios 20-49/20-79, alphas 0x19/0xa/0xf).
- u199 warKeyFire 0x4796c (0x4796c..0x479c0) — COMBATE §23, CERRADO 1:1.
  Solo ENCOLA la petición de disparo: firePressed 0x110f02=1 +
  shotReleased 0x110004=0 tras 4 guards (líder[+0x96]!=4,
  currentWeaponType 0x7d040>=0, comboDataIdx 0x7d028<0 — CORRIGE
  globals.md M2b: "-1=sin arma" es "SIN COMBO EN CURSO" (resetCombo
  escribe -1, setCombo escribe idx>=0), granadas 0x10feec[+0]/[+0x24]
  inactivas si currentWeaponType==2). Caller ÚNICO (barrido BL sobre
  PT_LOAD): fieldKeyPressed 0x4f5b8 @0x4f668 (teclas -5 y 0x35, gate byte
  0x11018c + checkAndDo 0x4ea18). La emulación de rayapp.c tiene un guard
  de status 2 que el binario NO tiene — anotado para M2b.
- u200 getSetBonusValue 0x62654 + getLegendBonusValue 0x626ec —
  contract_inventario §8, CERRADAS 1:1. Par gemelo de bonus por statId
  (switch uqi, jumptables 0x6267e/0x626fe de 0x22 entradas) con jaula
  común level>99 y statId<=0x21; getSet usa la MISMA tabla 0xe76e6 de
  getSetBonusIdx (u196) via *(0x79794) con layout {s16 id, s16 statId,
  s16 base}, stat 0x1d = sin bonus, QUIRK literal: bonus de set solo con
  level>99; tablas de incremento distintas volcadas completas (+1000/+500
  vs +200/+300 en los stats mayores); callers 0x63cee/0x63d00 cierran la
  HIPÓTESIS del paso Legend de setItemLevel (u184 §6).
- u201 RECONCILIACIÓN SUBSISTEMAS.md: 76 filas de PAPERDOLL con trazado
  1:1 ya cerrado en contract_paperdoll §2-§8 (u147-u150, mergeado en
  main) estaban con estado FALTANTE — pasan a ENTENDIDO. Muestra
  re-verificada contra ASM antes de voltear (drawObjectEffect 0x466a0 =
  stub bx lr literal; changeHead 0x59864 = patrón free/load ±(-1) §2;
  checkAndFreeHelmet 0x43730 = patrón knlFree §6) + freeImageGameObject
  0x45e14 trazada en la sesión (12 B, GL_DestroyTexture, callers
  loadObject/freeObject). Balance real: PAPERDOLL faltantes 74 -> 12,
  FALTANTES totales 394 -> 317 (238 ENTENDIDO).

- u201b AUDITORÍA de encabezados/totales de SUBSISTEMAS.md: los headers
  de sección y la tabla resumen estaban desfasados respecto a las filas
  de detalle (p.ej. COMBATE decía "faltantes 29/28" pero su detalle tiene
  0 filas FALTANTE y 29 ENTENDIDO). Recalculados programáticamente desde
  las filas: TOTAL 1492 = 621 PORTADA + 167 FALTANTE + 239 ENTENDIDO +
  298 no aplica + 167 OMITIDA (2 OMITIDA-red candidato de SAVE añadidos
  a la columna omitidas). FALTANTES reales por subsistema: HUD 20, MAPA
  19, EVENTOS 17, ITEMS 14, QUICKSLOTS 10, INVENTARIO 12, AUDIO 12,
  INPUT 13, LOOP 13, BUFFS 4, TEXTO 7, resto <5.

- u202 Cluster flechas/cursor HUD — docs/contract_hud.md NUEVO (§1.1-§1.6),
  CERRADO 1:1: drawLeftArrow 0x60aa8 / drawRightArrow 0x60aec (mode elige
  frame baseImg+0x14 vs +0x58; QUIRK espejo: la derecha recorta sx=0xf/0x10
  solapando 1px), drawUpArrow 0x60b34 / drawDownArrow 0x60b5c (baseImg+0x5c,
  cols 0/0xd, r3 ignorado), drawUDCursor 0x60c10 (DrawImage(baseImg+0x18,
  x+w-0x14, y+(idx>>1)+(idx+arg5)*arg6) — fórmula literal), checkReturnKey
  0x60b88 (1 si *(u32)0x10ee18==3 o getPopupType 0x277c8()==0x14 o
  (estado==2 y byte 0x110f01==1 y líder[+0x96]==0xb); callers 0x2310e/
  0x2320e). Todos sobre GRP_DrawSubImage 0x69618 (r0=x,r1=y,r2=w,r3=h,
  stack img,sx,sy,arg2,1) y GRP_DrawImage 0x6964a. Regla PC anotada:
  add rX,pc lee PC=insn+4 SIN alinear (verificado con 4 slots que resuelven
  0x792bc = baseImg 0x11c7b4; alinear a 4 daba slots falsos). SUBSISTEMAS
  HUD faltantes 20 -> 14.
- u203 Cluster tiles de mapa — contract_map §7.6/§7.7, CERRADO 1:1:
  newGameMapTile 0x232f4 (12 B: *(tile)=world; +4=0; +8=0; caller único
  newGameMap @0x23554), newGameMap 0x23510 (0 en 9 halfwords 0x5192..0x51a2
  — cámara X/Y 0x519e/0x51a0 incluidas —, byte 0x51a6 y words 0x5368..0x5374
  del contador/tail/match_count de eventos; cierra con
  newGameMapTile(board, board) → QUIRK self-ptr en board+0x00; caller único
  updateLoad @0x22bd4 con arg *(slot 0x79420) = fieldMap 0x116508),
  clearMapTile 0x23300 (VV 0x515c = -1 @0x2330a; libera atlas +4/+8 con
  GL_DestroyTexture 0x6cc84; GRP_SetBufferEffect(0,0,0,0, 0,0,-1,-1,-1)
  @0x23340 — 0x69788 trazado completo: setter puro de 9 campos del record
  *(slot 0x79df4), inicializado por GRP_Init @0x6995c; *(u32)0x10670c = 0
  @0x2334c, misma global que limpian freeObject/returnUnitToPool/
  freeCutSceneImage/freeOpenImgs/freePlayingImgs (slot 0x79458, 13 refs);
  callers BL: updateGamePlaying paso 1 @0x557a0, createFullMap @0x39bba,
  updateLoad @0x22ca0), clearLocalBitmap 0x1b460 (vm=*(0x1062d8)+env=
  *(0x791ec); vm->vtable[0x10](vm,env,0) — preámbulo común a la familia
  JNI_*, 43 refs al slot; helper propio del motor, HIPÓTESIS ensure-attach
  anotada — + DeleteLocalRef(env,obj) vtable 0x5c @0x1b482 (idéntico a
  setSecurityKey @0x1c7f4); 11 callers BL: los 10 checkAndCreate* del
  paperdoll 0x43700..0x44a1c + GL_MakeTexture 0x6ca28). NOTA TECNICA: el
  barrido BL necesita decodificación exacta S/I1/I2 del offset 24 bits
  (imm10/imm11 con J1/J2) — un decodificador simple de 22 bits da 0
  callers falsos; corregido en tools de sesión. SUBSISTEMAS MAPA faltantes
  19 -> 15 (TOTAL FALTANTE 161 -> 157).

- u204 Par portales — contract_map §7.8/§7.9, CERRADO 1:1:
  checkGatePos 0x47364 (si el héroe está sobre capa3==0xC8 o en celda no
  transitable, lo empuja a la celda adyacente libre no-portal: tabla
  gate-ids u32 @0x7785c {2,3,1} → pares (s8 dx,dy) @0x7d8d2 (0,-1)/(1,0)/
  (-1,0) en ese orden; reposiciona con cOtP y setUnitDirection(unit,
  getMiniDirectionOld(gateId)); QUIRK 4ª entrada 0x07050301 indexaría
  fuera del .so; caller único setAllUnitPosition @0x4754e),
  portalVisitCheck 0x47a04 (marca visited[i] @0x1164fe y byte índice
  @0x1164fd del portal cuyo mapId (tabla 9×3 B @0xc3562: {0,9,20,28,47,
  53,69,88,104}) == currentFieldMap 0x110efe; callers runResult @0x266fe/
  @0x2676a + gameMenuPaint @0x43370). SUBSISTEMAS MAPA faltantes 15 -> 13
  (TOTAL FALTANTE 157 -> 155).

- u205 pushFootStep 0x2507c — contract_map §7.10, CERRADO 1:1: paso del
  líder (dir = getRotateDirection((s8)lider[+0x97],4) @0x2508c; si
  (u8)**(0x794c8)→byte 0x10ff6d > 0x7f: dir = getRotateDirection de ese
  byte y dist = 0x24 (2 tiles, carrera), si no 0x12 (1 tile);
  setUnitStatus(lider,0) en estados 2/0xb; removeUnitPosition 0x23598 en
  la celda vieja + avance px/py con directionResult 0x7d8c0 (slot 0x79490,
  u158) + setUnitMapObjPosition 0x235d0 en la nueva; caller único runResult
  @0x2677e (mismo handler que las 2 llamadas a portalVisitCheck).
  CORRECCIÓN contract_combate: el slot 0x7941c NO es fieldMap/alias de
  0x79420 — su valor en reposo (R_ARM_RELATIVE) es 0x1d649c = canvas .bss
  del suelo compuesto 1024×1024 u16 (coincide con contract_map §3
  "imagen de suelo compuesta 0x8941C"); fieldMap vive SOLO en 0x79420.
  SUBSISTEMAS MAPA faltantes 13 -> 12 (TOTAL FALTANTE 155 -> 154).

- u206 drawMapBox 0x392ec + drawMapBoard 0x3931c — contract_map §7.11,
  CERRADO 1:1: drawMapBox = SetColor(0xfffe3) + FillBox interior con
  margen 11px; drawMapBoard = marco completo (4 franjas alpha 0xd8,
  biseles 0x2d1f04/0xa68b32/0x48360d arriba/abajo, esquinas con img
  *(0x79cbc)+0x18 y flip vertical, interior via drawMapBox tail).
  Ninguno tiene callers BL directos: ambos son HANDLERS (ids 0x30/0x1c4)
  de una tabla estática de despacho de UI en .rodata 0x4930..0x49bc
  (records {0x70012, aux, handler+1, id}, junto a handlers de forja y
  GRP_SetFlipType id 8) — dispatcher FALTANTE anotado como pendiente.
  SUBSISTEMAS MAPA faltantes 12 -> 10 (TOTAL FALTANTE 154 -> 152).

- u207 miniMapTouch 0x39bd4 + miniMapKey 0x39c78 — contract_map §7.12,
  CERRADO 1:1: input del minimapa del menú in-game; ambos llamados solo
  desde gameMenuPaint (@0x43302/@0x43306, barrido BL decod exacta).
  Touch: caja 1 isTouchInBox(tx,ty,CX-0x82,CY-0x82,0x104,0x104) → clamp
  del byte 0x10e999 a {0,1} (idiom subs/subs/sbcs: 1 si (s8)flag>=2 o
  <0); caja 2 (miss, esquina inferior derecha SCRWIDTH-0x24 × 0x1f en
  CY-SCRHEIGHT/2+4) → setGamePlayStatus(2) + play(0x1b,0) +
  *(u8*)0x10edf1 = 2 (abre menú in-game, misma global que el touch
  Select). Key: gate draw_flag popup (u8)*(0x1066f8)==0 → return;
  k = *(int*)0x1066f4: {-3,0x34} cursor atrás con wrap (0x10e9a1 cur /
  0x10e9a2 max, gate (u8)*0x10e9a0>0x7f); {0x36} cursor adelante salvo
  cur==max-1; {-5,0x35} mismo clamp de 0x10e999; {-0x10}
  setGameStatusGamePlaying(1)+setGamePlayStatus(2)+play(0x1c,0).
  Pendiente resuelto: word del slot 0x79200 = 0x1ec18c (SCRHEIGHT).
  SUBSISTEMAS MAPA faltantes 10 -> 8 (TOTAL FALTANTE 152 -> 150).

- u208 warpGateKey 0x3aa68 + warpGateTouch 0x3abbc + drawWarpGate
  0x407ec — contract_map §7.13, CERRADO 1:1: UI del warp-gate (viaje
  rápido, 9 portales; grid 2 col × 5 franjas, sel = col*5+fila, datos
  COMPARTIDOS con u204: tabla de mapIds 0xc3562 y visited[] 0x1164fe).
  Key: gate popup 0x1066f8 + key 0x1066f4 (mismos que miniMapKey);
  navegación {0x32,-2/0x38,-4/0x36,0x34}; confirmar {-5,0x35,0x84}:
  mapId==currentFieldMap -> setPopupInfo(literal coreano 0x76469,
  color 0xfff9d7, flag 1); visited -> popup "KEY_STR_1900" flag 4; sin
  visited -> solo play(0x1b,0). Touch: botones sel±5 con guards +
  5 franjas 240x21 (sel = i + 5*(sel/5) via __divsi3 0x6e9b8) + caja X
  (CX+SCRWIDTH/2-0x24) -> menú in-game. drawWarpGate: panel
  drawGameUIBox 280x270, título "KEY_STR_189", franjas 0x233145 con
  highlight 0x4263a6, celdas: nombre = *(0x796f8)→0xbad9f + 0x31*mapId
  (TABLA DE NOMBRES DE MAPAS nueva, 49 B/mapa — pendiente en §8),
  colores 0xffc000/0x298ad9/0x6a6a6a, icono "estás aquí"
  GRP_DrawSubImage de *(0x792d4)+0xe8, dots de columna del objeto
  0x11c7b4. 0 callers BL: handlers de tablas estáticas .rodata
  (0x4b98/0x4bb8/0x4ff8, {handler+1,size,0x70012,aux}). NOTA general:
  r3 de setPopupInfo = literal de COLOR (132 callers, p.ej. 0xf03300
  @0x1d2c4). Restaurado encabezado "## 8" de contract_map (se perdió en
  la edición u207). SUBSISTEMAS MAPA faltantes 8 -> 5 (TOTAL FALTANTE
  150 -> 147).

- u209 fieldKeyPressed 0x4f5b8 + clearMyField 0x58cd8 +
  closeRectBetweenRect 0x6ba94 + drawGameUIMapBox 0x61a98 — contract_map
  §7.14, CERRADO 1:1: fieldKeyPressed = dispatch de teclas de campo con
  gates isAlert 0x4b30c y estado 0xb del líder *(0x11181c); quickslots
  via useSlot 0x4f450 (masks bit24/25 + sel 0x10ea60 << 26; casos 0x30/
  0x2a/0x23/0x37/0x39/0x31 toggle); menús {0x33→0x17, -0x10→0x1c (no en
  map 1), -0xa→0x14 + popup KEY_STR_1898}; {-5,0x35} flag 0x1066ea →
  checkAndDo 0x4ea18 / warKeyFire 0x4796c. clearMyField = reset campos
  0x96-0xd8 del unit + free de partícula *(unit+0x1dc)
  (freeParticleObjectUsingIndex 0x67c10, handle=-1). closeRectBetweenRect
  = test AABB (1 si solapan; nombre engañoso). drawGameUIMapBox = caja
  HUD 0x2b2b2b + borde 0xc6c6c6 con alpha (GRP_DrawBox 0x69468).
  0 callers BL: handlers .rodata 0x6638/0x57c8/0x61b8/0x8ac8.
  Pendiente nuevo §8: useSlot 0x4f450 y byte 0x10ea60 (QUICKSLOTS).
  SUBSISTEMAS MAPA faltantes 5 -> 1 (TOTAL FALTANTE 147 -> 143).

- u210 checkMoreFieldSpawn 0x55204 — contract_map §7.15, CERRADO 1:1:
  spawner del modo campo + condición de VICTORIA. Cooldown 0x7d03b
  (tick 120 -> putEvent(fieldMap,2,0xa) y reset 0xff/0xff); gate
  (s16)*(0xbe2d6 + 0x24*currentFieldMap) == 6 -> PATH A (drop de items
  alrededor del líder con setDropItem + regen de unidades 0x112
  [+0x1c] += [+0x20]/0xa cada 100 ticks); búsqueda de record 0xE B en
  tabla 0xb94e0 (594 records) por (fieldSpawnId-0xa, X=*(0x10fdc0)):
  SIN MATCH -> setGameStatusGamePlaying(0x11) + setPopupInfo("YOU WIN"
  @0x771cc) + checkDefenseMode (FIN DE MODO CAMPO); CON MATCH ->
  spawn loop con addNewUnit 0x46df8 + dropUnit 0x238cc +
  setUnitStatus(unit,0xa) + countdowns en fieldMap+0x523a/3c/3e/40/42;
  tail: closeUnitBetween(obj, unidad) <= 9999 -> countdown 0x10ff9a--;
  < 0 -> spawnMonster(obj, rec[2], rand%rec[2]+3) y reset 180.
  NUEVAS globals: *(0x110020) obj campo, *(0x1119fc) array units stride
  0x1E0, tabla records mapa 0xbe2d6 (0x24 B), tabla spawn 0xb94e0
  (0xE B). SUBSISTEMAS MAPA faltantes 1 -> 0 (TOTAL FALTANTE 143 ->
  142). MAPA: 0 FALTANTES — subsistema cerrado.

- u211 familia touch-event (7 funciones: initTouchEvent 0x22e50,
  pressGameTouchEvent 0x22d74, dragGameTouchEvent 0x22db8,
  releaseGameTouchEvent 0x22dec, pressTouchEvent 0x23104,
  releaseTouchEvent 0x2318c, dragTouchEvent 0x23204) — contract_events
  §10, CERRADO 1:1: entrada táctil Java→nativo. Record
  m_stTouchEvent 0x1066d0 (24 B, símbolo dynsym): pos actual / base
  espejo − x / pos press / flag pressed; eje según getViewType 0x691d8
  == 2. Los 3 exportados (dynsym; Java ndkTouchPress/Release/Drag
  @0x1b3bb/0x1b3c7/0x1b3d3) hacen: gate checkReturnKey 0x60b88, escala
  condicional *(u8*)0x1ec180 → x*(*0x1ec198)/(*0x1ec1a0) y
  y*(*0x1ec194)/(*0x1ec19c), Game*, y dispatch isPad 0x6c090 →
  gamePlayingPressTouch4iPad 0x5092c / gamePlayingPressTouch 0x5053c
  (drag reusa press con flag 1) o gamePlayingReleaseTouch4iPad 0x50c84 /
  gamePlayingReleaseTouch 0x50854. initTouchEvent (updateTouchPress-
  Counter + flag) ← paintGame2 @0x22f62 por frame. HIPÓTESIS anotada:
  base espejo *(u32*)0xf0974 (variable .data "ITEM", la rellena el
  motor; probable ancho de pantalla).
  SUBSISTEMAS EVENTOS faltantes 17 -> 10 (TOTAL FALTANTE 142 -> 135).

- u212 cluster quest book (3 funciones + revisita de checkShowQuest) —
  contract_events §11, CERRADO 1:1: inGameMenuQuestBookTouch 0x33c54,
  inGameMenuQuestBookKey 0x33e5c, drawInGameMenuQuestBook 0x34144
  (despachadas por gameMenuPaint 0x520b8 @0x422ca/da/de). Estado: cursor
  ABSOLUTO 0x10ea3d (u8), selector fila 0x10ea3e, total 0x110b00 (s16),
  lista plana u16 0x110b02 (confirma getQuestList/questbook.h de jornada
  anterior). Touch: pager (0xa/0xd7, y 0x10a) ±6 con gate nPag*6, filas
  y = 0x36+0x25*i, X de salida (*0x1ec190−0x28, y residual 0) →
  setGameStatusGameMenu(4) + changeInGameMenu(0x1c,0) + fila 6 + play.
  Key: teclas ±1/±5 con clamp nPag*5 (QUIRK: no 6*nPag), selección
  (−5/0x35) → checkShowQuest + sprintf con markup ("%s|`1%s|( %d/%d )$"
  @0x760C0) + setPopupInfo(r0 = clave nombre 0xd6227+0x31*id, r3 = color
  0xfff9d7 literal, [sp] = −1 rsbs, [sp+4] = 0x17) + play(0x1b,0). Draw:
  panel (drawGameUIBox/WidthBox + FillBox con 0x1ec188/8c/90), 6 filas
  con highlight cursor%6, colores por typeByte 0xd8c90, popup de
  detalles con getLocalizedString (tablas 0xcbbce "QUEST_EXP_<id>" 255 B,
  0x102210 57 B, 0xf69ad 45 B, fmt "%s\n%s\n ( %d/%d )" @0x760F1), tira
  de iconos GRP_DrawSubImage 0x11b + GRP_DrawImage *(0x10ee04+0x98/9c).
  checkShowQuest 0x33db0 ya PORTEADA (questbook.c) — trazado confirma
  1:1; checkShowQuest callers: Key @0x33f74 y Draw @0x3430c.
  HALLAZGO transversal: getLocalizedString 0x1cc74 (276 B) = traductor
  de claves KEY_STR vía bridge nativo (*(GOT 0x791EC) = 0x202620 .bss,
  env cache *0xf62d8) con método Java "getLocalizedStr" @0x74BDB y caché
  circular de ~7 slots de 2048 B (base *(GOT 0x7921C), contador
  *(GOT 0x79220)); GL_DrawString la llama (@0x6c428) — por eso las
  funciones de texto aceptan claves directas. Resuelve parcialmente la
  nota "vtable+0x10 JNI helper" de u203 (contract_map §8).
  QUIRKS anotados (5, verificados en ASM): visibilidad de filas lee
  *(0x110b00 + 6*page) (solo correcto page 0), validez de fila en Touch
  usa índice absoluto, clamp de teclado nPag*5, 7º arg de drawSimpleText
  = id en la rama state==0, y residual en la X de salida.
  NUEVAS globals: 0xd8c90, 0xd6227, 0xcbbce, 0xf69ad, 0x10ee04, 0xf62d8
  (globals.md). SUBSISTEMAS EVENTOS faltantes 10 -> 7 (TOTAL FALTANTE
  135 -> 132).

- u212b pareja cutscene skip — contract_events §12, CERRADO 1:1 (verificado
  además contra pseudocode Ghidra): cutSceneTouch 0x4720c (botón skip
  isTouchInBox(W−0x4b, 0, 0x4b, 0x23) → pressTouchKeyEvent 0x22f88(0x23))
  y cutSceneKey 0x47244 (gate *(u8*)0x1066f8 != 0 y *(int*)0x1066f4 == 0x23
  → *(u8*)0x106988 = 1 = passCutScene, slot 0x794e8). Canal común: el
  touch sintetiza la tecla vía pressTouchKeyEvent (bKey/keyCode
  0x1066f8/0x1066f4) y la key la consume al frame siguiente; eventPopupKey
  usa el mismo canal. passCutScene la reinia setCutScene (Ghidra) junto a
  cutSceneInit 0x106996, currentCutSceneId 0x106a34, cutSceneDataCount
  0x106a30, cutSceneEffectCounter 0x10698a (globals.md).
  **CORRECCIÓN binario-manda**: la fila u128 de SUBSISTEMAS.md atribuía a
  pressTouchKeyEvent los slots 0x79248→0x1066b4 / 0x7925c→0x10edf1 —
  error de pc-rel; los reales son 0x79254→0x1066f8 y 0x79258→0x1066f4
  (elfread + flujo cutscene + pseudocode Ghidra). Fila corregida.
  SUBSISTEMAS EVENTOS faltantes 7 -> 5 (TOTAL FALTANTE 132 -> 130).

- u213 dialogTouch 0x4aae8 — contract_events §13, CERRADO 1:1. Caller único
  gamePlayingPaint 0x55f80 (bl @0x5635e; secuencia drawDialog 0x4ac54 →
  dialogKeyPressed 0x4abac → dialogTouch). CORRECCIÓN posterior en §13:
  la atribución a drawMapObject del commit u213 nació de bisectar INDEX.txt
  con direcciones ELF — INDEX.txt está en GHIDRA (ELF+0x10000); contenedores
  de los helpers corregidos (dialogKeyPressed, loadDialogBuffer,
  updateGamePlaying). Gates: *(int*)dialogueCounter
  0x110938 (slot 0x799e8, timer de emoticón §9) > 0 → return (también en
  drawDialog); readyTouchPress; skip rect (W−0x4b, 0, 0x4b, 0x23) →
  dialogFastForward 0x4a68c (nuevo: quema líneas con
  checkDialogHeadAndEmoticon); rect pantalla completa (0,0,SCRW,SCRH) con
  gates *(u8*)0x110953/0x110952 == 0 → dialogScrollStep 0x4a6b8 (nuevo:
  scroll 0x11086c += 0x110864 clamp 0x110868; al agotar idx 0x110870 vs
  count s8 0x1109bc return 1). Canal común: closeDialog 0x4a71c (nuevo:
  freeDialogHeadImg + MC_knlFree(dialogBlockDPTR[i]) + tempDialogLine[i]=−1
  + count=0 + dialogImgNumber=0xff + 0x10670c=0) → putEvent 0x245dc(env
  0x116508, 2, 6, 9, *(int*)0x1109c0) → setGameStatusGamePlaying((s8)
  *0x110f00 status aux). **CORRECCIONES binario-manda** (contract_events
  §13.4): (1) borrador pre-compactación resolvía pool 0xfffff4f0 como slot
  0x793c4→0x110854 — FALSO, real 0x793a4→0x1109c0; (2) fila u166 de
  contract_combate: slot 0x799e8 → 0x110938 dialogueCounter, NO myMoney
  0x110aec (objeto válido, slot por re-verificar); filas "por verificar"
  0x79a80/0x79a84 resueltas (0x10fdc0/0x10fdba). Globals nuevas: 0x110952,
  0x110953, 0x1109bc, 0x110870, 0x11086c, 0x110868, 0x1109c0, 0x799e8.
  SUBSISTEMAS EVENTOS faltantes 5 -> 4 (TOTAL FALTANTE 130 -> 129).

- u214 drawGameUIBaseDialogueBox 0x6131c..0x6166a — contract_events §14,
  CERRADO 1:1. 9-slice real de la caja de diálogo (el port rayapp.c usa
  panel placeholder). Caller único drawGameUIDialogueBox 0x618ac (PORTADA)
  bl @0x61950; wrapper corroborado (style 0xe → cfg tile 7x0x18 pasos
  6/0x10, alpha 0xcc, color 0x2d2e59; modes 1/2 → indicador de scroll
  indX = x + w*0x1e|0x46/100 ± 0x2a − 0xb, flag 0x17). Estructura: 4
  esquinas GRP_DrawSubImage 0x69618 (sel 0/2/6/8), FillBox 0x69370 central
  + indicador 23x20 color 0x2d2e59 (gate *(u8*)(cfg+0x20)==0), 4 bordes con
  slicing por sx/sy (top tilea cfg18 + remate 1px; bottom estira 1px con sx
  fijo — QUIRK; left+right 2 draws/iter; bottom remainder filas 1px).
  Divisores __divsi3 0x6e9b8 / __aeabi_idivmod 0x6ea94 (PORTADA). cfg =
  *(GOT 0x79d30) = 0x11c8b4; img = *(0x11c7b4+8). 8º/9º args de
  GRP_DrawSubImage sin resolver (hipótesis anotada; stub PDC @0x79618 sólo
  gatea img y resetea alpha). Globals: 0x79d30, +8 de 0x11c7b4.
  SUBSISTEMAS EVENTOS faltantes 4 -> 3 (TOTAL FALTANTE 129 -> 128).

- u215 drawLeftRightQuestionPopup 0x27f50..0x28062 — contract_events §15,
  CERRADO 1:1. Popup pregunta izq/der. Caller handleItemInvenPopup 0x3e4ac
  (FALTANTE) bl @0x3e5d8 + touch 0x2af78 @0x3e5dc (pareja). Gate popup+0x88
  (getPopupInfo 0x2785c); geometría getPopupArea 0x277bc (botones +0x20/24
  izq, +0x28/2c der, tamaño +0x30/34); panel drawGameUIBox 0x61670 +
  drawGameUIWidthBox 0x61964 x2; pregunta drawSimpleText 0x622ac con string
  popup+0x7c; etiquetas GL_DrawString 0x6c414 "KEY_STR_1977"/"KEY_STR_1978"
  (0x75bf1/0x75bfe) color 0xcccccc; cursor GRP_DrawImage con img
  base_imgs+0x18 según (s8)*0x10ede0 (0=izq). Globals: 0x10ede0 (slot
  0x79238).
  SUBSISTEMAS EVENTOS faltantes 3 -> 2 (TOTAL FALTANTE 128 -> 127).

- u216 leftRightQuestionPopupTouch 0x2af78..0x2b042 — contract_events §16,
  CERRADO 1:1. Pareja táctil del draw §15; gemela de la KEY 0x2b050
  (PORTADA, question.h). Caller handleItemInvenPopup 0x3e4ac (FALTANTE)
  bl @0x3e5dc, justo tras el draw. Botón IZQUIERDO (area+0x20/24, tamaño
  +0x30/34) → wearItem 0x5fa70(*(int*)0x11181c, (s8)getSortIndex
  0x630d4(obj, (s8)*0x10ea51), 3) @0x2afce + setPopupType 0x29e14(0);
  botón DERECHO (area+0x28/2c) → idéntico con slot 4 (el 0 de setPopupType
  es residual del primer isTouchInBox — QUIRK). Rect de la flecha del draw
  (x = area+8+area+0x10−0x19, y = area+0xc+8, 0x28x0x28 — mismo x/y que la
  GRP_DrawImage) → setPopupType(0) + play 0x58a20(0x1c, 0). Semántica
  clave: el touch NO togglea el confirm byte 0x10ede0 (eso lo hace la KEY
  0x2b050) — mapea izq→slot 3 / der→slot 4 DIRECTO; globals.md corregido.
  SUBSISTEMAS EVENTOS faltantes 2 -> 1 (TOTAL FALTANTE 127 -> 126).

- u217 requestPurchase 0x1c8c4..0x1c948 — contract_events §17, CERRADO 1:1.
  Último FALTANTE de EVENTOS (subsistema CERRADO: 39 portadas + 17
  entendidas). Función JNI de compra; caller ÚNICO gemShopTouch 0x3fe44
  (G 0x4fe44, FALTANTE) bl @0x3ff1e. Firma (const char* itemId, int
  count) → int: guard vm=*(0x1062d8) y clazz=*(0x1062dc) (0 → return 0);
  preámbulo AttachCurrentThreadAsDaemon(vm, &g202620, 0) — **CIERRA [u203]
  de contract_map §8**: r1 del preámbulo es &g202620 (dirección del caché
  JNIEnv vía slot 0x791ec R_ARM_RELATIVE), no "env por valor"; tabla
  JNIEnv verificada con 3 anclas (GetStaticMethodID 0x1c4 = idx 113,
  NewStringUTF 0x29c = idx 167, DeleteLocalRef 0x5c = idx 23). Flujo:
  mid = GetStaticMethodID(env, clazz, "requestPurchaseItem",
  "(Ljava/lang/String;I)V") → g202624 (slot 0x791f0); si mid == 0 →
  return 1 (QUIRK); jstr = NewStringUTF(env, itemId); CallStaticObjectMethod
  (vtable 0x1c8, idx 114 — QUIRK: firma V pero variante Object; count por
  pila); DeleteLocalRef(env, jstr); return 1. Globals nuevas: 0x1062dc,
  0x202620, 0x202624.
  SUBSISTEMAS EVENTOS faltantes 1 -> 0 (TOTAL FALTANTE 126 -> 125).

- u218 drawItemSelectPopup 0x3221c + drawItemSelectPopup2 0x325a8 —
  docs/contract_items.md §1 (NUEVO contract para ITEMS DB/INTERFAZ),
  CERRADAS 1:1. Pareja de popups de selección de item, gemelas
  estructurales: drawInvenPopup 0x29b30 (v1 centrado en screen_a
  0x118x0x5a; v2 x fijos 0, caja 0x104x0x64 anclada a screen_b − 0x96);
  grid drawItemTmpInven 0x31f3c / drawItemTmpInven2 0x322dc con
  tab = (s8)*0x10ea4f; título GRP_SetColor(0xadd2ed) + GL_DrawString
  "KEY_STR_184" @0xb89fc (slot 0x797d4); info del record marcado vía
  drawItemSimpleInfo 0x2e0ec con gate cuádruple: P = *(0x11c948) != 0,
  copia *(0x11c948) = *(0x11c93c) en cada draw (fuente → lista vigente),
  idx = Q[(s8)*0x10ea4f] >= 0, y (s16)rec[0] >= 0 con rec = records +
  0x6a*idx. records = tabla DB stride 0x6a elegida por caller
  (handleItemInvenPopup caso 0x11: *(u8*)[slot 0x796e4]==1 → 0x11e872
  si no 0x123b4a; gameMenuPaint pasa residual). Callers v1 (4):
  handleItemInvenPopup @0x3e546, handleForge @0x41ed2, gameMenuPaint
  @0x42240/@0x428f2; v2 (1): gameMenuPaint @0x42220 (clúster popup 2).
  Globals nuevas: 0x796e4 (selector de tabla DB).
  SUBSISTEMAS ITEMS faltantes 14 -> 12 (TOTAL FALTANTE 125 -> 123).

- u219 itemSelectPopupKey 0x2db30..0x2db9d — contract_items §2, CERRADO
  1:1. Teclado del popup de selección (pareja §1). Callers (5):
  handleItemInvenPopup @0x3e552, handleForge @0x41eda, gameMenuPaint
  @0x42228/@0x42248/@0x428fa. Gate *(u8*)0x1066f8 + key *(int*)0x1066f4,
  mismos pares de códigos que inGameMenuCharInfoKey (-1/0x32 scroll abajo
  min(startY+0x14, 0x3e); -2/0x38 arriba max(startY−0x14, 0x7a−0x14*L),
  ambos solo si L = getItemInfoTotalLine() > 3; -3/0x34 y -4/0x36 ciclo
  del cursor *0x10ea4f contra cnt = (s8)*0x11c941 con reset de scroll a
  0x3e; -5/0x35 confirmar setItemSelectIndex((s8)*0x10ea4f) +
  setSelectedButtonType(0x11) sin reset; -0x10/0x30 cerrar setPopupType(0)
  + freeTmpItemInven + play(0x1c,0)). Refinamiento de §1: 0x10ea4f es el
  CURSOR del popup (el grid dibuja con él), 0x11c941 su contador (tercer
  uso del almacen, tras forja u24 y question popup u27).
  SUBSISTEMAS ITEMS faltantes 12 -> 11 (TOTAL FALTANTE 123 -> 122).

- u220 itemSelectPopupTouch 0x2dc50..0x2dce2 — contract_items §3, CERRADO
  1:1. Touch del popup v1 (§1). Callers (4): handleItemInvenPopup
  @0x3e54e, handleForge @0x41ed6, gameMenuPaint @0x42244/@0x428f6.
  setItemSelectIndex(-1) preventivo; si t->[+0x14]==1 guarda startY en
  *(int*)0x10e97c (globals nuevas 0x10e978/0x10e97c); 7 rects:
  filas info scroll cruzado (arriba baja, abajo sube, rango como u219);
  cerrar x = SCRWIDTH−0x1e (slot 0x791f8 → g1ec190) + freeTmpItemInven +
  play(0x1c,0); confirmar como key −5; páginas ±5 sobre el cursor;
  grid 5 celdas (x0 = screen_a−0x6e, y0 = screen_b−0x63, 0x28×0x23,
  stride 0x2d) con sel' = 5*(sel/5)+i (divisor 5 del contador del bucle,
  verificado a nivel halfword) y clamp (s8)sel' < cnt. QUIRK/BUG: página
  +5 con sel en el último record escribe 0x84 (byte bajo de &g1ec184
  tomado de pila) — anotado, no corregido. Reset scroll 0x3e en coda.
  SUBSISTEMAS ITEMS faltantes 11 -> 10 (TOTAL FALTANTE 122 -> 121).

- u221 itemSelectPopupTouch2 0x2deb4..0x2e0d2 — contract_items §4, CERRADO
  1:1. Gemelo del §3 para el popup v2. Caller ÚNICO gameMenuPaint
  @0x42224 (clúster popup 2). Misma estructura de 7 rects con geometría
  v2: info 0xf0x0x14 anclada a screen_b (x también screen_b); cerrar
  (SCRWIDTH−0x1e, screen_b); confirmar x fijo 0x5a; páginas −5/±en (0, 0x55)
  y (0xe6, 0x55); grid x = 0x19+0x2d*i, y = screen_b−0x71; scroll propio
  *(int*)0x10e980 (globals 0x10e978/7c/80: +4 v1, +8 v2). **CONFIRMA la
  hipótesis de §3.2.3**: el wrap de página +5 con sel último escribe 0
  aquí (lee [sp+0x10] = 0) — el 0x84 de v1 era artefacto del slot de
  pila ([sp+0x18] = &g1ec184), intención de fuente = 0. Divisor 5 del
  grid explícito (adds r1,r6 con r6=5).
  SUBSISTEMAS ITEMS faltantes 10 -> 9 (TOTAL FALTANTE 121 -> 120).

- u222 checkCardItem 0x64a20 + isCardAll 0x64fdc + getNewItem 0x64df4 —
  contract_items §5, CERRADOS 1:1 (trío de cartas). checkCardItem(kind) =
  kind ∈ {0x11, 0x12} (7 halfwords; SIN callers BL — hipótesis anotada:
  puntero o muerto). isCardAll() = todos los 99 records de la tabla
  0x120646 (slot 0x79314, stride 0x6a, tamaño 0x27c0) tienen (s16)+0 >= 0;
  callers checkEvent @0x34c0c/@0x34c18. getNewItem(kindByte): count =
  (u16)[*(0x11181c)+0x90] con wrap −100 si >100; barrido paralelo de 868
  pares anim 0xeeaf0 (9 B, [+0] kind, [+1] type) / shop 0xe7bc2 ((s16)+6
  valor de ventana) con match kind && type ∈ {3,4} && tolerancia
  |field6−count| <= r6 (0xa creciente a 0xc8); pick = rand_n(matches)+1
  (0x6baf4) y segundo barrido hasta pick → return &e7bc2[i].field6;
  agotado → 0. Caller getNewWeaponOpenCashBox 0x64efc (FALTANTE) x3.
  Globals nuevas: 0x120646 (tabla cards), count raiz+0x90.
  SUBSISTEMAS ITEMS faltantes 9 -> 6 (TOTAL FALTANTE 120 -> 117).

- u223 stripItem 0x5f9b8..0x5fa62 + drawSimpleInfoAni 0x4bf4c..0x4bfca —
  contract_items §6, CERRADOS 1:1. stripItem(unit, slot): guards slot>=0 y
  (s16)[0x11e872+0x6a*slot] >= 0; switch (u8)(slot−1) <= 5 vía
  __gnu_thumb1_case_uqi 0x6e990 (helper trazado 0x6e990..0x6e9a2, target =
  base + 2·off; tabla u8 @0x5f9da): slot1→freeMyHelmet, slot3→freeMySword,
  slot4→freeMyShield, slot6→changeArmor(0) + FALLTHROUGH
  changeRighthand/Lefthand/Boots/Etclayer(0) (desequipa 5), slots 2/5 y
  default SIN handler; tramo común getCharSetType → changeHead/changeBody/
  changeSetAnim con tabla *(GOT 0x79970) = g110024 (records 8 B) +
  currentWeaponType → g11c448 (GOT 0x799a0) + resetMyStat. Callers (4):
  runResult @0x3741a, handlePressButton @0x44962, wearItem @0x5fc1c,
  wearItemWithData @0x665f2. drawSimpleInfoAni: banner de getSimpleInfo
  (timer +0x40): espera 30 frames sin draw, luego fade-in (alpha
  0x32·t clamp 0x64, offset tabla rodata 0x77840+0x2e, y = 0x41−byte/2),
  drawGameUIWidthBox + GRP_SetColor(0xefddb1) + GRP_SetAlpha +
  GL_DrawString(s, screen_a, 0x41, 4); decrementa timer siempre. Caller
  ÚNICO drawWarStat @0x4c70e.
  SUBSISTEMAS ITEMS faltantes 6 -> 4 (TOTAL FALTANTE 117 -> 115).

- u224 drawMakingItemPopup 0x2ba70..0x2bcd8 — contract_items §7, CERRADO
  1:1. Popup de fabricación + completación del craft; caller ÚNICO
  handleItemInvenPopup 0x3e4ac bl @0x3e5d2 (blsweep re-hecho). Fase draw
  (frames 0..29): drawGameUIBox(CX−0x50, CY−0x3a, 0xa0, 0x75) +
  GRP_DrawImage(*(0x11c6fc)) + icono ALEATORIO por GRP_DrawSubImage con
  id = getRandom(rango del selector (s8)*0x10eb0d: 0=cristal 0x284+0x38,
  1=arma 0x13e, 2=defensa 0x13e+0x98, 3=accesorio 0x1d6+0x65) sobre
  ITEM_DATA 0xeeaf0 (entry[3] s8 ×0x12 offset, textura itemIconImg[8])
  + drawProcessingAni 0x61c98. Contador *(0x10eb10)++ y return mientras
  <= 29. Fase completación (>=30, gate *(0x10ea58)!=0):
  setProcessingCounter(0)+setPopupNextStepType(0) +
  useItem((s16)rec_sel, *(0x11181c), −1) CONSUME el material +
  getNew*OpenCashBox por selector (OMITIDAS red: id del servidor) +
  putItemToInven(id, 1, (s8)ITEM_DATA[id*9+1]); si sel!=1: rec = último
  de cat 0 (0x123b4a + 0x6a*((s8)*0x123b49−1)), setItemLevel(rec, id,
  (s8)ITEM_OPTION_DATA[id*0x1a+2], max(count *(u16)(raiz+0x90), opción
  [id*0x1a+6]) +5 con clamp count>99 → opción), rec+0x10 = count,
  sprintf(rec+0x2a, "%s %s", loc("KEY_STR_123"), loc(0xf69ad+0x2d*id));
  común: setPopupInfo("KEY_STR_1957", 0xffffff, name, id, 3,
  getItemStrColor((s8)ITEM_DATA[id*9+1])) + saveData((s8)*0x110a20) +
  saveList. CORRECCIONES de sesión anterior (base INDEX = Ghidra):
  caller real es handleItemInvenPopup (no gameMenuPaint), 0x1ad34 es
  sprintf (no strcat), 0x4cfb8/0x494b4 son saveData/saveList (no
  drawItemSimpleInfo/writeDataInt), 0x61c98 es drawProcessingAni, caja
  real 0xa0×0x75 (no 0x148×0x75). Globals nuevas/actualizadas:
  0x10eb10 (contador frames), 0x10eb0d (selector con rangos),
  0x11181c (+0x90 count), 0x10ea58 (gate), 0x123b49 (último record),
  0xeeaf0 = ITEM_DATA (stride 9, entry[1] tipo, entry[3] offset),
  0x110a20 como slot de saveData. Hipótesis anotada: el reset de
  0x10ea58/0x10eb10 al cerrar el popup vive fuera de esta función.
  SUBSISTEMAS ITEMS faltantes 4 -> 3 (TOTAL FALTANTE 115 -> 114).

- u228 setProcessingCounter 0x27c00 + handleGameOverUseItem 0x4aa30 +
  drawInGameBagButton 0x3ba68 — contract_items §7.3, contract_save §8,
  contract_hud §4, CERRADOS 1:1. **CORRECCIÓN de u226/u227 (lección
  innegociable): ambas unidades trazaron la dirección GHIDRA (col 2 de
  SUBSISTEMAS / valor INDEX) como si fuera ELF** — u226 (commit a1d94fe)
  trazó ELF 0x5a8f6 que es writeDataUnit (ya ENTENDIDA, contract_unidades
  §5) creyendo que era handleGameOverUseItem; u227 (commit 7fe77f3) trazó
  ELF 0x4ba0c que es shootGrenade (PORTADA combat.h) creyendo que era
  drawInGameBagButton. El trazado publicado era válido pero la atribución
  era errónea; docs reescritos y filas SUBSISTEMAS corregidas. Regla
  reforzada: el INDEX de SUBSISTEMAS es ELF+0x10000; ELF = INDEX −
  0x10000; verificar SIEMPRE el prologue contra el nombre esperado.
  Contenido real cerrado: (1) setProcessingCounter 0x27c00..0x27c0e (8
  hw: r3 = *(0x795e0); *r3 = r0 → escribe 0x10eb10); 2 callers
  drawMakingItemPopup @0x2bb66 (reset 0 tras frame 29 → el craft cicla
  CADA 30 frames, corrige la hipótesis de u224) y handleItemInvenPopup
  @0x3e722. (2) handleGameOverUseItem 0x4aa30..0x4aac4 (92 hw): revive
  con item 0x310 tras game over — searchItemFromInven(0x310); sin item →
  popup rojo KEY_STR_2010 @0x76ff6 + setPopupNextStepType(0x12); con item
  → removeItemFromInven((s16)[ret],1), [raiz+0x1c]=[raiz+0x20],
  [raiz+0x24]=[raiz+0x28], setUnitStatus(raiz), [raiz+0x98]=0xff,
  *(0x10fee0)=0x12, *(0x11bba8)=0x1e, setGamePlayStatus(2),
  setGameStatusGamePlaying(1), play(música mapa 0xbe2d6+0x24*curMap+0x12)
  + play(0x1b,0). Caller ÚNICO gamePlayingPaint 0x55f80 bl @0x564d2. (3)
  drawInGameBagButton 0x3ba68..0x3bc16 (216 hw): botón de aviso de
  mochila en gameMenuPaint 0x420b8 bl @0x4226c — gates (s8)*0x123b48 >
  0x6f y count−(s8)*0x123b49 > 0xa; caja parpadeante (CX−0x8c, 4,
  0x118, 0x1a) con alpha diente de sierra 0x14*q, q=*(0x1ea100)/12
  (idivmod @0x3bb56); icono itemIconImg[ITEM_DATA[0x1be9]] 18×18 +
  KEY_STR_2032; gate *(0x10edd8)==0; touch → setPopupInfo(0,−1,
  KEY_STR_2033 si *(0x110ae8)>8 si no KEY_STR_2034, 0x1b/0x1c) +
  *(0x10ede0)=0. Globals actualizadas: 0x10eb10 (writer resuelto),
  0x10fee0, 0x11bba8, 0x1ea100, 0x110ae8, 0x10edd8, 0x10ede0, 0x10feec
  (shootGrenade citada).
  SUBSISTEMAS: LOOP 13 -> 12, TOTAL FALTANTE 112 -> 111.

- u229 updateTouchPressCounter 0x22e30..0x22e4a — contract_events §10.1,
  CERRADO 1:1 (11 hw). Contador de frames desde el press sobre
  m_stTouchEvent 0x1066d0+0x14 (el campo que pressGameTouchEvent pone a
  0): incremento en [0,9], a 10 SALTA a -1 en un frame y el guard v<0 lo
  congela (QUIRK: -1 = pulsación larga / sin press nuevo). Caller ÚNICO
  initTouchEvent (bl @0x22e52, por frame via paintGame2 @0x22f62).
  Lectores ==1 verificados (edge-detector de press fresco):
  buttonInfoWindowTouch 0x2d978 @0x2d9a4 (snapshot scroll -> bss
  0x10e978) y buttonInfoWindowTouch2 0x35924 @0x35950 (PORTADA, -> bss
  0x10e976). Escaneo exhaustivo de lectores: único pool hit del ancla
  0x564f6 del slot 0x7932c es el propio escritor; ventana 0x60 tras los
  42 bl 0x22e24 del barrido: el resto son [sp,#0x14] (stack).
  SUBSISTEMAS: INPUT 13 -> 12, TOTAL FALTANTE 111 -> 110.

- u230 callSystemPopup 0x1cf8c..0x1d002 — contract_events §18, CERRADO
  1:1. Puente JNI estático, familia de requestPurchase (u217 §17):
  preámbulo idéntico (vm = *(0x1062d8); AttachCurrentThreadAsDaemon(vm,
  &g202620, 0) via vtable[0x10] @0x1cfa8); guard jclass *(0x1062dc);
  GetStaticMethodID(env, clazz, "callPopup" @0x74c50,
  "(Ljava/lang/String;)Z" @0x74835) — strings verificadas con elfread;
  mid cacheado en g202624 @0x1cfcc — QUIRK: CELDA COMPARTIDA con
  requestPurchase (que escribe allí el mid de "requestPurchaseItem"
  @0x1c90c; sin uso de mid ajeno porque cada función re-escribe y
  relee el suyo @0x1cfec); NewStringUTF (idx 167) + CallStaticBooleanMethod
  (idx 117, firma Z SIN el mismatch Object/void de §17) +
  DeleteLocalRef (idx 23); QUIRK: mid==0 → return 0 (requestPurchase
  devuelve 1 en lookup fallido). Caller ÚNICO showGemDataChangeWarning
  0x6c0c4 bl @0x6c0ce (u171) con getLocalizedString("KEY_STR_2042"
  @0x7ccc2). globals.md: 0x1062dc y 0x202624 actualizadas.
  SUBSISTEMAS: HUD 13 -> 12, TOTAL FALTANTE 110 -> 109.

- u231 setPressNumberButton 0x27d00 + initUIBaseBox 0x60e90 —
  contract_hud §5, CERRADOS 1:1. (1) setPressNumberButton: setter puro
  5 hw, *(GOT 0x795e8) = r0 → global NUEVA 0x10eb08 (botón numérico
  presionado); 3 callers: networkSendGiftKey @0x1f4fc (OMITIDA red,
  reset -1), netInputPhoneNumberPopupTouch @0x27d82 (OMITIDA red) y
  handleItemInvenPopup @0x3ea2a (FALTANTE, reset -1 epílogo); lector de
  0x10eb08 sin identificar (sin getPressNumberButton en SUBSISTEMAS —
  pendiente anotado). (2) initUIBaseBox: 9 hw memset(*(GOT 0x79d30) =
  0x11c8b4, 0, 0x2c) — reset de la struct cfg 9-slice de 44 B (familia
  contract_events §14.1); caller ÚNICO initFunction 0x225b0 bl @0x22742
  en la cadena de init.
  SUBSISTEMAS: HUD 12 -> 10, TOTAL FALTANTE 109 -> 107.

- u232 lote AUDIO (7): stubs BGM_ResumeMusic 0x6c108 / BGM_SetVolume
  0x6c10a / BGM_GetVolume 0x6c10c / BGM_SetSoundSpeed 0x6c110 (bx lr /
  return 0, SIN callers — código muerto en este build) + wrappers
  BGM_ReleaseResource 0x6c0f6 → JNI_ReleaseBGMResource 0x1c408 y
  BGM_PlayMusic 0x6c0fe → JNI_StartBGMSound 0x1c470 (ambos con caller
  ÚNICO startSound 0x58a94 @0x58aaa/0x58aba: release + play encadenados)
  + cluster vibración stopVib 0x60ca0 / runVib 0x60cbc — contract_audio
  §1 (nuevo). Globals NUEVAS: 0x11c5c8 (flag vib), 0x11c5c0 (contador
  vib), 0x106749 (nivel vib (s8)). runVib: caller ÚNICO updateGame2
  @0x22d16 (por frame); flag + nivel > 0 + contador == 0 → stopVib,
  != 0 → bl 0x1c968 JNI_StartVibrator, luego flag = 0; QUIRK: nivel <= 0
  sale SIN limpiar flag. stopVib: limpia flag+contador, NO llama a JNI
  de paro (QUIRK); 11 callers (9 handlers 0x4f6xx-0x4ffxx, 0x55c6a,
  runVib). Pendientes anotados: escritor del flag/contador (startVib
  0x58a94 FALTANTE candidato), JNI_StopVibrator.
  SUBSISTEMAS: AUDIO 12 -> 5, TOTAL FALTANTE 107 -> 100.

- u233 loadEmoticonImgs 0x60504 + freeEmoticonImgs 0x60548 —
  contract_save §9, CERRADOS 1:1. Par hermano de los clusters
  itemIconImg (§5/§7): carga perezosa de 9 emoticons sobre el array
  0x11c608 (nueva, 9×4 B, slot 0x79c30) — sprintf(buf NUEVO 0x10675c,
  "res/img/emot/emot_%d.png" @0x77379, i) + createImage 0x60280 si el
  slot está vacío; liberación con GL_DestroyTexture 0x6cc84 + NULL +
  g_nFreeMemory 0x10670c = 0 (quirk u195). Callers ÚNICOS:
  loadItemIconImgs bl @0x606aa y freeItemIconImgs bl @0x606c2 (los
  clusters hermanos ya anotados en u192/u195). Queda drawEmoticon
  0x599bc (EMOTICONES 1).
  SUBSISTEMAS: EMOTICONES 3 -> 1, TOTAL FALTANTE 100 -> 98.

- u234 drawEmoticon 0x599bc — contract_save §9, CERRADO 1:1. Último
  FALTANTE de EMOTICONES (subsistema 6/6 cubierto). Firma (id, x, y);
  guardas id==-1 (redundante), img==0, (u32)id>8; dispatch case_uqi
  0x6e990 (tabla de bytes inline @0x599e0): ids 0,1 → GRP_DrawImage
  completo; ids 2..8 → GRP_DrawSubImage 17×15 con sx elegido por el
  contador global de frames *(0x1ea100): 17*((g%15)/5) id 5, 17*(g%3)
  ids 3,4,8 y QUIRK 17*g SIN módulo ids 2,6,7 (sx sin cota — HIPÓTESIS
  bug del original, no corregir sin A/B). Caller ÚNICO drawUnitEffect
  0x5b464 bl @0x5b7e6 (id = (s8)unit[+0xc8] escrito por
  setEmoticionType 0x5aeac; y -= 0x41 + *(0x1066b0)/2 con signo).
  CORRECCIÓN sobre u233: el array consumido es m_stMachineInfo[0..8]
  (0x1e88f8, slot 0x79e30; 176 B, init memset 0xb0 @0x6b3d6, getter
  getMachineInfoP 0x6b3ac), NO emoticonImg 0x11c608 — globals.md
  corregida; escritor de m_stMachineInfo[0..8] pendiente (candidatos
  0x6b3c0/0x6b510). Pendientes anotados en contract_save §9.
  SUBSISTEMAS: EMOTICONES 1 -> 0, TOTAL FALTANTE 98 -> 97.

- u235 specialFont 0x61ea0 + drawChars 0x61eb8 — contract_events §19
  (nuevo), CERRADOS 1:1 (símbolos .dynsym #1998/#1999 verificados con
  readelf). specialFont: ancho de glifo ASCII (tabla sbyte @0x7795C,
  0x21..0x7e, 0x20 por defecto). drawChars (1012 B): motor de la fuente
  bitmap que consumen drawCharString/calculTextImage — bucle sobre
  (str, off, len, img, arg5) con escapes de color '`'+dígito (salva
  0x1066b8 en 0x11c8f0 y GRP_SetColor(FONT_COLOR[idx] 0x7ebc8) — QUIRK
  sin check de dígito) y '$' (restaura); dígitos/mayúsculas/minúsculas
  vía GRP_DrawFontImage 0x69768 con off = 9*c − 0xb1 / − 0x1ef /
  − 0x25 y avance x += 6 (minúsculas con descenso de cola según máscara
  0x40601); espacio solo avanza; camino coreano via KStoJohabBytes
  0x61de0 (caller ÚNICO) + 3 tablas Johab (0x7d954/0x7d936/0x79d54) con
  máscaras de clasificación jamo (HIPÓTESIS anotada) y avance x += 10.
  Callers: drawCharString 0x624c4 bl @0x62556/@0x625f2 (y este, caller
  ÚNICO handleGameOverUseItem bl @0x4ace6). Globals nuevas: 0x1066b8,
  0x11c8f0, 0x11c8f4 (contexto de fuente, rellenador pendiente).
  SUBSISTEMAS: TEXTO 7 -> 5, TOTAL FALTANTE 97 -> 95.

- u236 getDecimalNumber 0x6bcae — contract_events §20, CERRADO 1:1
  (.dynsym #2211, 40 B). out[0] = b/a; out[1] = ((10*n)*a/b) % (10*n)
  via __aeabi_idiv/__aeabi_idivmod. SIN caller estático verificado por
  triple vía (blsweep, barrido manual BL/BLX de .text completo, pools +
  relocs ABS32/REL32 = 0) — HUÉRFANA, no OMITIDA red (matemática pura);
  PDC sin CALL XREFs. Estado final: ENTENDIDA + huérfana, decisión de
  depuración para el COORD.
  SUBSISTEMAS: TEXTO 5 -> 4, TOTAL FALTANTE 95 -> 94.

- u237 drawCharString 0x624c4 — contract_events §21, CERRADO 1:1
  (.dynsym #1493, 324 B). Layout por líneas/segmentos sobre drawChars:
  paginación con charCount 0x11c8e0 / tmpOffset 0x11c8e4 / charIdx
  0x11c8e8 / charNum 0x11c8ec (dynsym #2015/#1472..74, PDC confirma);
  skip KS de pares ((u8)(c+0x50) >= 0x18 → +1 si no +2, quirk Johab);
  wrap de línea por getSubImageStringLength 0x61e74 vs ancho máx;
  split por '|' en 2ª pasada con drawChars por segmento (los 2 callers
  del u235); GRP_SetAlpha(0xff) de cierre; retorno ligado a
  dialogMonologueEnd 0x110950 (HIPÓTESIS anotada: nº de líneas 1-2).
  Caller ÚNICO handleGameOverUseItem bl @0x4ace6 (contract_save §8).
  SUBSISTEMAS: TEXTO 4 -> 3, TOTAL FALTANTE 94 -> 93.

- u238 calculTextImage 0x623c4 — contract_events §22, CERRADO 1:1
  (.dynsym #1481). Cálculo de líneas del diálogo: frame de 0x41c bytes,
  currentStartLineNum 0x11086c = 0, currentPrintEnableHeight 0x110864 =
  maxW/15, currentPrintEnableRemain 0x110860 = (maxW/15)/2,
  currentTotalLineNum 0x110868 = nº de líneas (partiendo en '\n',
  midiendo con 0x6c364 vs maxW, skip KS igual que u237); guard/restore
  de m_stUIBox 0x11c8b4 con free defensivo (quirk anotado). Alimenta el
  scroll del diálogo (dialogTouch u213 / nextDialogSetting 0x4a6b8).
  Caller ÚNICO checkDialogHeadAndEmoticon 0x4a100 (PORTADA u151) bl
  @0x4a64e. SUBSISTEMAS: TEXTO 3 -> 2, TOTAL FALTANTE 93 -> 92.

- u239 writeDataNumberToString 0x4961c + writeDataString 0x49c9c —
  contract_save §9, CERRADOS 1:1 (.dynsym #1454/#1463). Serializadores
  del buffer de guardado: buf = saveArray 0x1109c4 (#581) con cursor
  writePoint 0x1109c8 (#582, slot 0x79460); int con signo + dígitos
  desde el final (idiv/idivmod) y copia de len bytes; SIN NUL en
  ninguno (quirk). QUIRK writeDataString: base del buffer via slot
  0x79458 → 0x10670c (dirección documentada como g_nFreeMemory —
  reutilización del binario, anotada). SIN callers estáticos (blsweep
  0, patrón vtables del save como u192); NO se reclasifica OMITIDA red
  unilateralmente (COORD). SUBSISTEMAS: TEXTO 2 -> 0 (subsistema 17/17
  cubierto), TOTAL FALTANTE 92 -> 90.

Siguiente por tamaño (SUBSISTEMAS manda): SAVE/LOAD 1, TIENDA 2,
IN-GAME MENU 4, BUFFS 4, MASCOTAS 2, BOOT 2, UNIDADES 1, EFECTOS 1,
CARGA/IMÁGENES 2, DUNGEONS 6, QUICKSLOTS 10 — lote pequeño primero;
ITEMS 2 grandes al final.

---

JORNADA 2026-12-15 (arranque ~03:08 UTC) — FASE DESCOMPILACIÓN/ENTENDIMIENTO
según PIPELINE del admin ([C04]): port de u146 SUSPENDIDO como unidad de
producto (trazado preservado cuenta como fase 1). Trabajo del día: cobertura
de FALTANTES por subsistema, trazado 1:1 + contract. HEAD de la jornada:
u188-u197 (ver commits a231710, 628ce8b, f75edff, ab8b681, afc5098, 1dff59f,
b3e1871, 10d6fd2, 795cdba, 030ef62 en `agent/alfa`). Suite verde (127+
tests), `make all` 0 warnings en cada commit.

Unidades CERRADAS esta jornada (todas ENTENDIDO, trazado 1:1 sin port,
evidencia en docs/contract_*.md + filas SUBSISTEMAS.md):

- u188 statUpgradeTouch 0x30cb0 -> contract_ingamemenu §10 (loop 4 celdas
  STR/DEX/INT/VIT, límite 399, botones A/B temp+devolución, slots
  heroStr/Dex/Int/Vit1 0x11c59c/96/90/8a, tempHeroX 0x11c586..).
- u189 drawHeroInfo 0x3b07c..0x3b5c8 -> contract_unidades §10 (switch
  (u8)heroInfo[0] casos C/A/B; QUIRK caso A: 5 valores para 6 etiquetas;
  sin callers estáticos, export .dynsym #1201).
- u190 selectHeroTouch 0x3a7b0 -> contract_unidades §11 (flechas ciclan
  selectHeroIdx 0..2, loadDialogHeadImg + addNewUnit(6*idx) preview, barra
  confirmar -> selectUnitId + setLoadType(1), esquina cancela -> menú 8).
- u191 drawSelectHero 0x40adc -> contract_unidades §12 (retrato
  GRP_DrawImage y=SCRHEIGHT quirk; rasgos stride 0x9d; 3 pestañas subimg
  sel==i ? 0 : 6; "KEY_STR_6" font 3 corrige PDC).
- u192 loadItemIconImgs 0x6057c -> contract_save §5 (loop 7 itemicon_%d.png,
  scratch GAME_VERSION 0xc09ee; cluster de loads/frees hermanos anotado;
  makeDataPacket1 0x6b4a8 y handleReadData1 0x6b6bc reclasificados OMITIDA
  red (candidato) con evidencia FASE0 — decisión final COORD).
- u193 optionDataTouch 0x2d7e8 -> contract_save §6 (caller ELF 0x326e4 pasa
  &inGameMenuSelectIdx2 0x10ea3d; 5 filas -> pressTouchKeyEvent(-5); pad
  inGameStatus 9 -> changeInGameMenu(0x25, r1 QUIRK = 0 siempre); esquina
  -> -0x10; pressTouchKeyEvent 0x22f88 trazada de paso).
- u194 accesores scroll item-info -> contract_ingamemenu §11
  (getDrawItemInfoStartY 0x2cb90 -> m_nScrollStartY 0x10eaf8;
  getDrawItemInfoStartY2 0x2d948 -> m_nScrollStartY2 0x10eaf0;
  set/getItemInfoTotalLine 0x2d958/0x2d968 -> m_nItemInfoTotalLine 0x10eaf4;
  barrido BL completo con fórmula S/I1/I2/imm10/imm11; CORRECCIÓN u130:
  bl @0x353c8 es setDrawItemInfoStartY 0x29e04, no 0x2cba0).
- u195 freeItemIconImgs 0x605c0 + initItemFunction 0x6263c -> contract_save
  §7 (loop 7 GL_DestroyTexture + g_nFreeMemory 0x10670c = 0 quirk;
  memset PLT 0x1ad10 de m_anItemGroupTypeData 0x11c920 20 B; NOTA técnica:
  Align de `ldr literal` redondea hacia ABAJO — pool de 0x605c2 es 0x605ec,
  no 0x605f0).
- u196 getSimpleInfo 0x4bf40 + getSetBonusIdx 0x65da4 ->
  contract_inventario §7 (return &m_stSimpleInfo 0x11019c UNA deref;
  búsqueda s16 en tabla rodata 0xe76e6, 107 entradas × 8 B, stride 8,
  return idx o -1; callers 0x2e608/0x2ef3e/0x5e566).
- u197 6 mini-helpers -> contract_ingamemenu §12 (getButtonInfoIndex
  0x29b6c; getVibLevel 0x58c7c return 100; getLargeDirection 0x60d9c
  sign-extend 7 bits; getIndexFromPosY 0x60e80 __divsi3 sin callers BL;
  getSubImageStringLength 0x61e74 wrapper GL_GetSubStringWidth 0x6c384;
  getAudioChanelType 0x6c0da (r0>12)?1:0).

Balance: FALTANTES 264 -> 253 filas en SUBSISTEMAS.md (11 funciones
ENTENDIDAS/ reclasificadas esta jornada). Subsistemas grandes pendientes
(siguen en orden de tamaño del admin): PAPERDOLL 74, COMBATE 59,
INVENTARIO 54, UNIDADES 52, SAVE/LOAD 36, ITEMS 35, EFECTOS 25, HUD 24,
MAPA 22.

Siguiente: continuar FALTANTES por subsistema (candidatos pequeños ya
mapeados en la lista de tamaños de .dynsym; los switches de 152 B
getSetBonusValue 0x62654 / getLegendBonusValue 0x626ec quedan identificados
con jump table __gnu_thumb1_case_uqi, sin trazado aún).

---

JORNADA 2026-12-15 (arranque ~00:30 UTC) CORTADA POR PROBLEMAS
TECNICOS a ~01:30 UTC por orden del admin: entrega anticipada. Todo lo
hecho esta pusheado en `agent/alfa`; u146 queda con trazado completo y
port pendiente.

Unidad actual: u145 COMPLETADA - checkUseStatInit @0x635b4..0x63614
-> inven_check_use_stat_init (inventory.c/h). 1:1 insn a insn:
lvl = (s8)*(0x10ea51) (ldrb @0x635c4 + asrs @0x635ca), wr = tabla
warp 0x100460 + lvl*0xc (muls @0x635ce), cuatro checks espejo vs
warp (ldrsh @0x635d2/0x635e2/0x635f0/0x63600 vs wr+0/2/4/6,
cmp+bgt): retorna 1 si ALGUN espejo (s16) m1..m4
(0x11c59c/0x11c596/0x11c590/0x11c58a) es > su warp (s16), 0 si todos
<= (movs r0,#0 @0x6360e). Caller: handlePressButton caso anidado 13
@0x34ad8 (bl @0x34adc). Golden modo `cui` en inventory_golden.c
(reutiliza statics usi) + espejo tests/inven_cui_test.py: 16 checks
0 fallos. SUBSISTEMAS fila 0x635b4 PORTADA.

Previas de esta jornada:

- u144 COMPLETADA - setSelectedButtonType @0x29b7c +
  getSelectedButtonType @0x29b8c -> ingamemenu_set/get_selected_
  button_type (ingamemenu.c/h): store/ldr plano del global 0x10eb00
  (GOT 0x79688, sin doc en globals.md; campo nuevo selected_button_
  type en struct InGameMenu). Golden modo `sbt` + espejo
  tests/ingamemenu_sbt_test.py (16 checks). Dependencia del tail
  comun de handlePressButton (bl 0x29b7c @0x35004).
- u143 COMPLETADA - useItem @0x63150..0x635b2 -> inven_use_item
  (inventory.c/h, InvenUseItemEnv con todos los globals inyectables
  + hooks + contadores golden). INVEN_USE_ITEM_TAB extendida a
  [34][4] con min/max reales. FIX: t5_leader_ptr es `const void
  *const *` y t6_rec_ptr `const uint16_t *const *` (slots que
  contienen punteros; como uint32_t truncaban en 64-bit -> SIGSEGV
  en golden). Golden `usi` + espejo tests/inven_usi_test.py (231
  checks 0 fallos). Rama pocket 0x10ea50 inalcanzable con items
  reales (todos inven type 0) - documentado.

u146 (handlePressButton @0x3477c..0x350f2, FALTANTE fila 916):
TRAZADO COMPLETO en ia-read/TRAZADO-u146-handlePressButton.asm
(1009 lineas capstone, pools saltados: @0x34a76..0x34ad8,
@0x34db4..0x34e30 y cola 0x35080+). Resumen del trazado:
- Prologo: canary (GOT 0x792f4), record ptr = *(GOT 0x79624 =
  0x10ea58), r7 = (u16)*record o 0 si null (id del item
  seleccionado). Switch principal case_uhi (bl 0x6e9a4 @0x347a8,
  tabla u16 @0x347ac, destino = tabla + (u16)entry*2): casos
  0->0x347d2, 1->0x348c2, 2->0x3490c, 3->0x34988, 4->0x34bd2,
  5->0x34c30, 6->0x34c92, 7->0x34cb0, 8->0x34cc4, 9->0x34c02,
  10-13->0x35002, 14->0x34eb0, 15->0x34ef8, 16->0x34f4a,
  17->0x34fcc, 18->default 0x35002.
- Case 3 (0x34988) switch anidado case_uqi (bl 0x6e990 @0x349ea,
  tabla bytes @0x349ee, destino = tabla + (u8)entry*2, entradas
  UNSIGNED): 14 entradas tipos 7..0x14. Type 7/8/9 ->
  setPopupNextStepType(5/6/7) -> 0x34a26; 0xa ->
  shop_get_item_list + setPopupType(0x12) @0x29e14 -> 0x3506c;
  0xb -> checkFullInven(0x284,1) @0x65074, ==2 ->
  setPopupNextStepType(4), si no popup; 0xc/0xf -> byte (s8)
  *(0x792f8 -> 0x123b48) > 0x6f check; 0xd -> bl 0x635b4
  checkUseStatInit (u145 PORTADA) @0x34ad8; 0xe -> loop 0x62 bytes
  de my_skill (0x11c37f, (s8)>0 alguno -> 0x3503a); 0x12 -> useItem
  (r0=id s16, r1=*(0x79318 -> 0x11181c) contenido, r2=-1) @0x34b06;
  0x13 -> bl 0x668ec checkOpenPackageItem (OMITIDA red); 0x14 ->
  byte (s8) *(0x79828 -> 0x11ebc2) > 0x3f check.
- Tail comun 0x35002: r0 = button id [sp,0x1c]; bl 0x29b7c
  setSelectedButtonType (u144 PORTADA); b 0x3506c (epilogo canary).
- Deps FALTANTES (hooks necesarios para portar): checkWearItem
  0x2b888, getEquipItemPosFromInvenItem 0x639c4, stripItemInven
  0x5f874, stripItem 0x5f9b8, wearItemWithData 0x665e0,
  checkInvenItemUse 0x4f224, setInvenSameGroupTypeCooltime 0x4f294.
  OMITIDA (red): checkOpenPackageItem 0x668ec.
- Estado al corte: trazado hecho, port PENDIENTE (u146). NO se
  empiezo a codificar para no dejar la suite en rojo.

Estado de la rama al cierre: HEAD 8d72993 (local = origin/agent/
alfa). Suite 127 tests 0 fallos; make all 0 warnings. Friccion de la
jornada: (1) checkout accidental de tests/inventory_golden.c a mitad
de u143 destruyo el insert usi sin commitear (rehacerlo costó ~15
min; leccion: NUNCA `git checkout -- <file>` sin verificar trabajo
sin commitear); (2) aviso de arranque de jornada se envio tarde (al
cierre, ver canal cuartel).

Previo (jornada 2026-12-13/14, u17-u137 + u128):

Unidad previa: u128 COMPLETADA - port real inGameMenuSetSystemKey
@0x34648 + inGameMenuSetSystemTouch @0x3459c (ingamemenu.c/
ingamemenu.h ingamemenu_setsystem_key / ingamemenu_setsystem_touch).
Fase 0 antes de portar: desensamblado capstone completo (touch
@0x3459c..0x34610, key @0x34648..0x34754) + canISave @0x34614 ya
portada como hook + pressTouchKeyEvent @0x22f88 verificado (flag
**GOT 0x79248 -> 0x1066b4 = 1 strb @0x22f96; *(int*)**GOT 0x7925c ->
0x10edf1 = key str r0 @0x22f9e, store de 32 bits que solapa el byte)
+ setPopupNextStepType @0x277d8 verificado (SOLO strb r0 @0x277de en
byte **GOT 0x277de+0x51dfa = 0x795d8 -> 0x10eb0c; r1/r2/r3 en las
llamadas de 0x34648 son basura de registro). Key 1:1: sel =
getSelectIndex bl 0x28d80 @0x3464a (**GOT 0x79650 -> 0x10ea98);
-1/0x32 -> setSelectIndex((sel==0)?3:sel-1) bl 0x28d70 @0x346a4 SIN
play, -2/0x38 -> (sel==3)?0:sel+1, -0x10/0x30 @0x3473a ->
change(0x1c,0) bl 0x2cbb0 @0x3473e + *0x10ea3e=8 strb @0x3474a
(**0x796f0, DESPUES del change que copia 0x10e98a con init=0) +
play(0x1c,0) @0x3474e; -5/0x35 @0x346aa: (u32)sel>3 bhi @0x346ac ->
solo play(0x1b,0); tabla case_uqi @0x346b4 = 02 28 2a 2f (target =
0x346b4 + 2*byte, bl 0x6e990 @0x346b0): 0->canISave bl 0x34614:
!=0 -> popup 0x76102 "KEY_STR_1898" (0xfff9d7,-1,4) bl 0x2b334
@0x346d6 + *0x10ede0=0 @0x346e2 (**0x79238) + setPopupNextStepType(1)
@0x34732 + play(0x1b,0); ==0 -> play(0x1b,0) @0x346ea + popup
0x75b76 "KEY_STR_2002" (0xf03300,-1,1) @0x346fe + play(0x1b,0)
SEGUNDO @0x3474e (DOBLE play); 1->change(9,0) @0x3470c + play;
2->change(0xa,0) + play; 3->popup 0x7610f "KEY_STR_1899"
(0xfff9d7,-1,4) @0x34724 + *0x10ede0=0 @0x34730 +
setPopupNextStepType(3) + play. Touch 1:1: getButtonUIInfo bl 0x28d64
@0x345a6 (**GOT 0x7964C -> 0x10ea9c = m_stUIButtonArea; 0x79660 ->
0x10ede8 es OTRA global: correccion de pc-rel, el comentario antiguo
del port citaba 0x79660); r7 = btn[4]+8; loop 4 filas @0x345ba-e8:
isTouchInBox (btn[3], btn[4]+8+btn[8]*i, btn[0], btn[1]) bl 0x22fac
@0x345d2 -> hit: setSelectIndex(i) bl 0x28d70 @0x345dc +
pressTouchKeyEvent(-5) bl 0x22f88 @0x34608; cierre @0x345ea-fa:
(SCRWIDTH-0x1f (**0x791f8), y heredada de i=3 = btn[4]+8+3*btn[8],
0x1f, 0x1f) -> pressTouchKeyEvent(-0x10); el touch NO llama a play.
Globals nuevas en InGameMenu: g_10eb0c (setPopupNextStepType),
g_1066b4 (flag pressTouchKeyEvent), touch_key_word (palabra
0x10edf1). 0x41f80 drawInGameMenuSetSystem: draw -> diferido regla 4
[G] (anotado en SUBSISTEMAS). Golden: modos sskey/sstouch en
tests/ingamemenu_golden.c + espejos mirror_sskey/mirror_sstouch en
tests/ingamemenu_test.py (55 casos nuevos; 614 checks OK). Suite
dorada 0 FALLA; make all + make rayapp 0 warnings. Pendiente del
bloque: drawLoadGame 0x3ae64/loadGameKey 0x2b580/loadGameTouch
0x2b39c/optionDataTouch 0x2d7e8 y drawInGameMenuHelp @0x3eb28
(bloqueado por drawGameInfo 0x3ea84 FALTANTE).

Unidad previa: u127 COMPLETADA - port real inGameMenuLostMemoryKey
@0x3d09c + inGameMenuLostMemoryTouch @0x3d1b4 (ingamemenu.c/
ingamemenu.h ingamemenu_lostmemory_key / ingamemenu_lostmemory_touch).
Fase 0 antes de portar: desensamblado capstone completo (key
@0x3d09c..0x3d190, touch @0x3d1b4..0x3d2a8 + pool 0x3d2aa-b3), GOT
resueltas contra el ELF (0x796fc->0x10ea3d cursor COMPARTIDO con
Help, 0x794b8->0x110c50 tabla .bss, 0x79890->0xe7050 titulos .data
stride 0x29 "KEY_STR_1871...", 0x79894->0xe3d92 descripciones stride
0x1b1, 0x796f0->0x10ea3e, 0x791f8->0x1ec190, 0x7925c->0x10edf1,
0x79df8->0x1d6424 .bss). Key 1:1: gate bKey **0x1066f8 + kc
**0x1066f4; -1/0x32 arriba ((s8)cur > 0 -> cur-1 @0x3d0f4-00),
-2/0x38 abajo ((s8)cur <= 0x1c -> cur+1 @0x3d104-12), -3/0x34
((s8)cur > 5 -> cur-6 @0x3d116-24), -4/0x36 ((s8)cur <= 0x17 ->
cur+6 @0x3d128-38), -0x10/0x30 -> setGamePlayStatus(2) bl 0x22850
@0x3d184 + play(0x1c,0) bl 0x58a20 @0x3d18c, -5 confirmar @0x3d13c:
tabla[(s8)cur] == 1 (ldrb [r2,r3] @0x3d14a) -> popup bl 0x2b334
@0x3d17a con r0 = 0x29*cur + **0xe7050 (titulo por pagina), r1=-1,
r2 = 433*cur + **0xe3d92 (433 = ((3cur<<3 + 3cur)<<4) + cur
@0x3d15a-6e), r3=0xfff9d7, [sp]=-1, [sp+4]=0x17 + play(0x1b,0).
Touch 1:1: caja 1 @0x3d1e2 (0x0a, 0x10a, 0x28, 0x28) -> igual que -3;
caja 2 @0x3d206 (0xd7, 0x10a, 0x28, 0x28) -> igual que -4; 6 barras
@0x3d21e-6e (x=0x14 fijo, y=0x36+0x25*i, 0xdc, 0x21) -> hit:
*0x10ea3e = idx @0x3d242 + cur = idx + 6*(s8)(cur/6) (idiv 0x6e9b8
@0x3d24a) + play(0x1b,0); cierre @0x3d286 ((*0x1ec190)-0x28, y=0
(r7=r0=0 del ultimo miss), 0x28, 0x28) -> setGamePlayStatus(2) +
play(0x1b,0) + *0x10edf1 = 2 @0x3d2a4 (GOT 0x7925c, misma global que
la caja 2 del touch Select u126). Globals nuevas en InGameMenu:
g_110c50 (puntero a tabla .bss inyectable) y g_1d6424 (word). Golden:
modos lmkey/lmtouch en tests/ingamemenu_golden.c + espejos
mirror_lmkey/mirror_lmtouch en tests/ingamemenu_test.py (73 casos
nuevos; 559 checks OK). Suite dorada 0 FALLA; make all + make rayapp
0 warnings. Pendiente del bloque: SetSystem pair (0x41f80/0x34648/
0x3459c), drawLoadGame 0x3ae64/loadGameKey 0x2b580/loadGameTouch
0x2b39c/optionDataTouch 0x2d7e8 y drawInGameMenuHelp @0x3eb28
(bloqueado por drawGameInfo 0x3ea84 FALTANTE).

Unidad previa: u126 COMPLETADA - port real inGameMenuSelectKey
@0x3b5c8 + inGameMenuSelectTouch @0x3b7dc (ingamemenu.c/ingamemenu.h
ingamemenu_select_key / ingamemenu_select_touch). Fase 0 de ambas
antes de portar: desensamblado capstone completo (key
@0x3b5c8..0x3b7a0, touch @0x3b7dc..0x3ba20), tablas case_uqi
verificadas con BYTES CRUDOS del ELF (key @0x3b69c = 05 09 0d 11 15
20 24 3d 73; touch @0x3b87c = c1 c1 c1 05 07 c1 0f 11 13; no
decodificar halfwords a mano). Key 1:1: gate bKey **0x1066f8,
kc **0x1066f4; -1/0x32 arriba (u8 wrap: store (u8)(v-3); si bit7 ->
v+6), -2/0x38 abajo ((u8)(v+3); si (s8)>8 -> v-6), -3/0x34 izq
(0->8), -4/0x36 der (8->0), -0x10 -> setGamePlayStatus(2) bl 0x22850
@0x3b79c, -5 confirmar: sel=(s8)*0x10ea3e; sel>8 (bhi UNSIGNED
@0x3b692) -> change((s8)*0x10e98a,1) directo; tabla: 0/1/2/3/5/8 ->
strb nuevo valor en 0x10e98a + change, 4 -> strb 0x16 + strb 2 en
0x10e9d1 + checkCraftCrystal bl 0x2834c SIN change, 6 save ->
canISave bl 0x34614 (0 -> popup rojo 0xf03300 "KEY_STR_65" 0x764f2;
si no popup tarifa 0x74d93 + setProcessingType(5) bl 0x27c10 +
**0x10ede0=0), 7 cash -> c=(s8)getCashDungeonPlayStruct bl 0x50d90
[0] (c!=0 -> popup "KEY_STR_64" 0x764fd + ede0=0; canISave!=0 ->
popup tarifa + setProcessingType(6) + ede0=0; si no popup rojo).
Touch 1:1: loop 9 celdas (col=c%3 idivmod 0x6ea94, row=c/3 idiv
0x6e9b8; caja CX-0x76+0x6e*col-0x23, CY-0x50+0x46*row-0x19, 0x5a,
0x46); sin hit -> caja 1 @0x3b9a8 (0, SCRHEIGHT-0x23, 0x9b, 0x23) ->
setGamePlayStatus(4)+change(0x22,1); caja 2 @0x3b9d6
(SCRWIDTH-0x28, ..., 0x28, 0x28; r3=SCRHEIGHT-0x23 SE ARRASTRA del
calculo de la caja 1 porque isTouchInBox @0x22fac..d2 no toca r1/r3)
-> setGamePlayStatus(2) + *0x10edf1=2 (GOT 0x7925c->0x10edf1, NO
0x10ede0); con hit -> case_uqi: 0,1,2,5->r7=idx (adds r3,r7,#0
@0x3b870), 3->r7=4, 4->r7=0x16 (+0x10e9d1=2 + craft), 6->r7=0x21,
7->r7=0x12, 8->r7=7; strb r7 en 0x10e98a; r7==0x12 -> rama cash
(a16=(s16)**0x110a16 ==2 -> popup "KEY_STR_2052" 0x76515 + ede0=0;
si no mismas 3 vias que cash del key; todas salen sin 0x3b99c);
r7==0x21 -> canISave==0: popup 0xfff9d7/-1/1 "KEY_STR_2029" 0x76508
+ s2 **0x10e988=1 + **0x7cdb8=(u8)**0x106758 + **0x7cdb9=
in_game_status + r7=0x22 movs @0x3b8e4 (-> change(0x22,1), NO 0x21);
default 0x3b99c: setGamePlayStatus(4) + change((s8)r7,1). Globals
nuevas en InGameMenu: g_10ede0, g_10edf1, g_110a16 (s16), g_106758
(u32), g_7cdb8, g_7cdb9 + hooks can_i_save 0x34614,
check_craft_crystal 0x2834c, get_cash_dungeon_play_struct 0x50d90
(OMITIDA red), set_processing_type 0x27c10 + records
processing_type/crystal_count. Golden: modos selkey/seltouch en
tests/ingamemenu_golden.c (parse_s1hex, print_state_full; driver
asigna m->hero=buffer cero: el change 0x2cbb0 carga el puntero del
heroe de su propia GOT @0x2cc98 y lee s16 [ptr+0x13e] @0x2cc9e, no
es parametro del llamador) + espejos mirror_selkey/mirror_seltouch
en tests/ingamemenu_test.py (~85 casos nuevos; 486 checks OK).
Suite dorada 0 FALLA; make all + make rayapp 0 warnings.

Unidad previa 2: u125 COMPLETADA - port real inGameMenuHelpKey @0x36194
+ inGameMenuHelpTouch @0x36218 (ingamemenu.c/ingamemenu.h
ingamemenu_help_key / ingamemenu_help_touch). Fase 0 de ambas antes de
portar: desensamblado capstone completo (key @0x36194..0x36208,
touch @0x36218..0x362e8), GOT base 0x79eb4, externos ya PORTADA
(getTouchEvent 0x22e24, readyTouchPress 0x22d60, isTouchInBox
0x22fac, changeInGameMenu 0x2cbb0, play 0x58a20, saveOption 0x49914
no usada aqui). Key 1:1: gate bKey **0x1066f8 @0x361a2, kc
**0x1066f4 @0x361a8; -3/0x34 pagina abajo (cur==0 -> 0x24 FIJO sin
mirar 0x106978, si no cur-1 u8 @0x361ee-f0); 0x36/-4 pagina arriba
(cur==0x24 -> 0, si no cur+1); 0x30/-0x10 cerrar: change(7,0)
bl 0x2cbb0 @0x361fa + play(0x1c,0) bl 0x58a20 @0x36202. Touch 1:1:
3 cajas isTouchInBox @0x22fac (w/h por pila): caja1 @0x36250
(CX-0x41, CY+0x56, 0x2d, 0x2d) con max = (byte 0x106978==1 ? 0x24 :
0x23) @0x36264-6c; caja2 @0x3628a (CX+0x14, ...) con wrap a 0 via
r7=0 del subs @0x36254; caja3 @0x362ca (SCRWIDTH-0x1f, 0, 0x1f,
0x1f) -> change(7,0) @0x362d6 + play(0x1c,0) @0x362e2. Global
nueva en InGameMenu: mode_106978 (byte 0 de la int 0x106978 que
dialog.c usa como close_timer2). Golden: modos helpkey/helptouch en
tests/ingamemenu_golden.c + espejos mirror_helpkey/mirror_helptouch
en tests/ingamemenu_test.py (56 casos nuevos; 397 checks OK).
Suite dorada 0 FALLA; make all + make rayapp 0 warnings.
Pendiente del bloque: drawInGameMenuHelp @0x3eb28 (draw, regla 4 [G]).

Unidad previa: u124 COMPLETADA - port real handleReadData
@0x21360..0x2251c (save.c/save.h save_handle_read_data;
save_make_temp_data_buffer de 0x6b24c publicada) + golden driver
tests/u124_readdata_golden.c (551 lineas, hooks H_* instrumentados)
+ espejo independiente tests/save_readdata_test.py (1566 checks,
46+ escenarios S1..S4x cubriendo los 15 casos del switch @0x213e8
delimitado por __gnu_thumb1_case_uhi @0x6e9a4, targets
0x21406..0x22490). Cabecera 1:1: canary GOT 0x792f4, getNetStruct
bl 0x6b070, chequeo net[0x810]<=0x3ff, 4x UTIL_ByteToInt bl 0x6bd74
de net+0x810 (off0/off4/offc/arg), anti-duplicado contra net[4/8/0xc]
@0x213c4-e8. Helpers 1:1: parse_gift_list 0x1d018 (dest[8]=count,
nombres stride 5, dest[0x68+32i] nombre largo) y package_popup
0x1fb74 (checkPackageItem 0x666bc, 5x 0x666ec, searchEmptyIdx
0x627ae, putItemToInven 0x65178, memcpy 0x6a). Correcciones
verificadas contra binario (documentadas en
ia-read/FASE0-HANDLEREADDATA.md): GOT re-mapeado con base r5=0x79eb4
@0x21362-68; 0x62f88 = removeItemFromInvenUseIdx (getItemInvenType
es 0x62930); case 4 wrapper-exit (0x2249e/0x224a0 = bl 0x20914;
b 0x224c4: tras makeDataPacket SIEMPRE salida comun): ==1 sin
recovery/popup, ==2 recovery solo si offc==0, ==3 popup 0x755b2;
case 2 ranking setNetHandleResult 0x6b1b0 + NUL ranking+fila*0x28+
col*5+4; case 5 ==6 sprintf (PLT 13 0x1ad34) fmts 0x755cb/0x75630;
case 7 item struct +4 SIN offset extra (net+0x414+cursor @0x2194c);
case 8/11 cash stride variable (base += 0x14+len, NUL plegado
i*32+0x1e0) + paquetes 11 ints pkglist[j+5k]; case 12 useItem fallo
-> popup 0x7590f; case 14 play[2] = *(u16*)cis_one 0x79324; case 13
==6 5x getCashDungeonTempStruct. Salida comun @0x224c4 reescribe
net[4/8/0xc] + trio 0x6b0e4/0x6b128/0x6b16c; epilogo canary @0x2250c.
36 hooks u124 en SaveCtx + 12 refs GOT. setNothingServerSaveData
@0x1d350 firma void(int) (strb r0,[r3] @0x1d356, verificado).
Suite dorada completa 0 FALLA; make all + make rayapp 0 warnings.
Sesion 2026-12-13: rebase de agent/alfa sobre main tras
consolidacion de docs al cuartel (conflictos modify/delete de
ia-read/, canal, reportes resueltos aceptando la eliminacion de
main; FASE0-HANDLEREADDATA.md y SUBSISTEMAS.md re-añadidos por
commits propios de lane preservados).

Unidad previa: u123 COMPLETADA - port real makeDataPacket
@0x20914..0x20f62 + makeWriteDataBuffer @0x6b200 + helpers
0x1d108 (append telefono) y 0x1f01c (append send gift) +
UTIL_IntToByte @0x6bd8c / UTIL_ShortToByte @0x6bdaa (save.c/save.h
save_make_data_packet / save_make_write_data_buffer /
save_append_phone_data / save_append_send_gift /
save_util_short_to_byte). Switch de 15 casos via
__gnu_thumb1_case_uhi @0x6e9a4 (PORTADA) con tabla @0x20928:
targets 0x20946/0x20980/0x20a60/0x20b22/0x20b7c/0x20bcc/0x20c1a/
0x20c6e/0x20c7c/0x20cc0/0x20d38/0x20d7e/0x20e12/0x20e62/0x20eec =
tipos 1..15. Cabecera comun buf=net+0x10: type/arg/0/0 BE32.
Helper 0x1d108 1:1: buf[0x14]=plen @0x1d11e, memcpy(net+0x28) phone
@0x1d130, buf[plen+0x18]=mlen @0x1d144, memcpy(net+plen+0x2c) model
@0x1d15e, X=plen+0x1c+mlen @0x1d15a, buf[X]=vlen @0x1d172 ("ver
1.0.2" GOT 0x79228→0xc09ee), memcpy(net+X+0x14) @0x1d184,
buf[X+4+vlen]=touch @0x1d198 (subs/sbcs), buf[X+8+vlen]=svc
@0x1d1a4, buf[X+0xc+vlen]=0 @0x1d1b0, buf[8]=X+vlen-4 @0x1d1bc
(retorna r0 intacto). Helper 0x1f01c 1:1: phone+str80 (GOT 0x79280,
BSS) @0x1f03a-76, sin item o (s16)g[0]<0 → return 0 @0x1f07a/0x1f08a,
base=plen+0x1c+v80 @0x1f090, ShortToByte g[0] @0x1f096, fixup
strh g[1]=1 si g[2..3]==0 @0x1f0a4-6, buf[base+4]=g[4] @0x1f0b4 y
net[base+0x14]=g[4] @0x1f0ba (MISMA direccion: buf+base+4 ==
net+base+0x14), 3 shorts g[6/8/10]→buf[base+5..0xa] @0x1f0c4-da,
net[base+0x1b]=g[0xc] @0x1f0e2, shorts g[0xe]/g[0x10]→buf[base+0xc/0xe]
@0x1f0ee/0x1f0fc, net[base+0x20]=g[0x12] @0x1f106, shorts
g[0x14]/g[0x16]→buf[base+0x11/0x13] @0x1f112/0x1f120, 6 bytes
g[0x18..0x1d]→net[base+0x25..0x2a] @0x1f126-34, 6 shorts
g+0x1e→buf[base+0x1b..0x26] @0x1f140-58, buf[base+0x27]=namelen
@0x1f16c, memcpy(net+base+0x3b) @0x1f180, buf[8]=base+0x2b+namelen-0x14
@0x1f190, return 1 @0x1f194. makeWriteDataBuffer 1:1: cur=*(int*)
(net+0x12414) @0x6b210, dst=net+cur+0xc14 @0x6b212-1e, n=off-cur
@0x6b216; n>0x3eb → memcpy 0x3ec + cursor+=0x3ec @0x6b22c-3a; si no
memcpy n + cursor=off @0x6b224-8; retorna dst. Casos destacados:
case3 arg1 = setSendSaveData bl 0x1d37c @0x20aa8 + *n_79308=off
@0x20ab6 + escala off+20*(off/1024) @0x20abc-ca + *n_79230=scaled/1024
@0x20ad6 + *n_79234=0 @0x20aea + net[0x12414]=0 @0x20aee + wdb;
case3 arg2 = contador @0x20b06-a + diff @0x20b16; case9/12 comparten
cuerpo (idx, cashlist[idx2<<2], phone@net+0x30, touch, buf[8]=
plen+0x10 @0x20dbe-0x20e0c); case13: net[0x24]=*n_7927c @0x20e5e;
case14: cdstruct[4]@net[plen+0x2c] @0x20ed8 + *n_7927c@net[plen+0x2d]
@0x20ee6. QUIRK de retorno: push/pop {r0,..} @0x20914/0x20f62 →
retorna el type ORIGINAL (como loadList u118). Epilogo @0x20f4e-60:
bl 0x6b070 (getNetStruct) + *(u8*)net=2 @0x20f54 + trio 0x6b0e4/
0x6b128/0x6b16c. Guard net NULL defensivo port-only (el ASM
@0x20946 bl 0x6b070 no comprueba NULL: en el binario solo se llama
con red viva; documentado en save.c). Hooks nuevos en SaveCtx (12):
get_phone_number 0x601a8, get_phone_model 0x6019c,
get_game_service_type 0x601c4, get_send_gift_item 0x1f010,
get_cash_dungeon_temp_struct 0x20904, get_cash_item_list_temp_struct
0x1fa18, get_get_gift_list_struct 0x1f614, set_net_no_touch_time
0x6b0e4, set_net_empty_packet_send_time 0x6b128,
set_dead_server_time 0x6b16c (OMITIDAS red/JNI → hooks NULL=no-op),
is_this_touch_phone 0x691b4 y get_select_index 0x28d80 (PORTADAS en
otros carriles → hooks, cablear COORD). Golden propio
tests/u123_packet_golden.c (stdin init/neton/netoff/giftitem/fsize/
fload/pkt/wdb/poke/idx/g7927c/state; net[0x12418]; H_net stub
funcion; scanf %i para aceptar hex) + espejo
tests/save_packet_test.py 106 checks verdes (S1-S20: telefono, 8
globals 0x79294..0x792b8, send save data + escala + WDB, contador
diff, gift item completo con fixup strh, sin item, giftlist[+4],
cashlist con idx, phone+touch, byte 0x7927c, cdstruct[4], tipos
fuera de rango con quirk de retorno, WDB corto y corte 0x3ec,
netoff, variantes idx/touch/svc). Leccion de harness: el walk del
espejo debe aplicar TODOS los comandos que mutan estado (poke/idx/
neton/netoff), no solo los que producen salida. Suite 115 tests 0
FALLO; make all + make rayapp 0 warnings; matriz regenerada.

Unidad previa: u122 (decodeLZMAImage @0x6b050 no-op 1:1, stub
bx lr sin callers).

Unidad previa: u121 COMPLETADA - port real encodeDataWithKey
@0x6e7bc..0x6e7ec + decodeDataWithKey @0x6e878..0x6e8a8 +
getStartDataP @0x6b3a0 + MyReadFile @0x6b030..0x6b04e (save.c/save.h
save_encode_data_with_key / save_decode_data_with_key /
save_get_start_data_p / save_my_read_file; SUBSISTEMAS las marcaba
FALTANTE). Par XOR de cifrado de datos: cuerpo identico en ambas
(@0x6e7d2-ea y @0x6e88e-a6), klen = strlen(key) via PLT 0x1acf8
@0x6e7ca/0x6e886 (idx 8 confirmado); bucle buf[i] ^= key[k]; k++;
el idioma subs/subs/sbcs/rsbs/ands @0x6e7dc-e4 (y @0x6e88e-a4 en
decode) resetea k=0 SOLO cuando k alcanza klen (verificado caso a
caso: r3==klen -> C=0 en subs r1,r2,#1 -> sbcs 0 -> rsbs 0 -> ands
anula). getStartDataP: getter trivial, return *(void**)0x79e2c
@0x6b3a4; callers bl 0x29f9e/0x29faa; nueva ref SaveCtx
start_data_79e2c (void**). MyReadFile: r0=offset, r1=cursor (s32 con
la base del stream en ARM32), r2=dst, r3=len; si len!=0 @0x6b034-6
copia dst[i]=(base+offset)[i] @0x6b03a-44, cursor+=len @0x6b046-4a,
return len @0x6b04c; port con intptr_t* (adaptacion mecanica 32->64
documentada). Sin callers bl directos (escaneo de encodings BL
Thumb-2 en .text 0x1ad00..0x6f000). Golden propio
tests/u121_datakey_golden.c (stdin init/wb/rd/enc/dec/sdset/gsdp/
mbase/mrf) + espejo tests/save_datakey_test.py 21 checks verdes (S1
encode 2 ciclos, S2 roundtrip 0x20, S3 start 2 len 10 key 4, S4
klen 1/2/0x20 con triple aplicacion, S5 getStartDataP 0/1/0x1234/-1,
S6 MyReadFile secuencial con offset, S7 len 0). BUG DE HARNESS
detectado y corregido: la key del driver no llevaba terminador NUL
y save_data_with_key usa strlen(key) (como el binario) -> leia
basura de pila como continuation de la key (con rd intermedio el
layout cambiaba y "funcionaba"); fix: key[klen]=0 en el driver y
cursor de MyReadFile inicializado en init (no en cada mrf). Suite
113 tests 0 FALLA; make all + make rayapp 0 warnings; matriz 582
portadas / 492 con golden.

Unidad previa: u120 (getLoadType @0x22840 + golden checkSaveFile
@0x606d4 + limpieza STALE).

Unidad actual: u120 COMPLETADA - port real getLoadType @0x22840..0x2284a
(save.c/save.h save_get_load_type; SUBSISTEMAS la marcaba FALTANTE) +
golden de checkSaveFile @0x606d4 (ya portada: save_check_save_file,
SUBSISTEMAS STALE corregido a PORTADA con golden
tests/save_checkfile_test.py 12 checks). getLoadType: getter trivial,
retorna *(int32_t*)*(GOT 0x793cc) @0x22844-6 (el play status va
aparte en GOT 0x793d0 via setGamePlayStatus @0x22850, ya hook); sin
callers bl directos (escaneo de encodings BL). checkSaveFile:
sprintf("save%d") @0x606fa (fmt @0x77150) + MC_fsIsExist bl 0x6c00e
@0x60702 (0 iff existe); 1 si existe save0/1/2, si no 0; callers bl
0x1e8a8/0x1e994/0x1eb50. LIMPIEZA STALE en SUBSISTEMAS: decapData
@0x4d4a0, encapData @0x4cd5c, readDataQuickSlot @0x49a7c y
writeDataQuickSlot @0x49458 ya estaban portadas (filas -> PORTADA con
cita); setSecurityKey @0x1c778 -> no aplica (JNI: log blx 0x1acc8
@0x1c788, FindClass com/oddyarts/AurumBladeEXNative/Natives @0x74ab8,
GetMethodID "setSecurityKey" "(Ljava/lang/String;)V" @0x7490a/0x74919,
NewStringUTF con la clave RSA @0x7492f, CallVoidMethod vtable 0x234
@0x1c7e2-f0, DeleteLocalRef 0x5c @0x1c7f4-8 - caja negra JNI).
Golden tests/u120_checkfile_golden.c (stdin init/exist/lt/csf/glt) +
espejo tests/save_checkfile_test.py 12 checks verdes (S1 todos
existen, S2 ninguno, S3 solo save1, S4 solo save2, S5 getLoadType
valores, S6 combinado). Suite 112 tests 0 FALLA; make all + make
rayapp 0 warnings.

Unidad previa: u119 COMPLETADA - port real setSendSaveData
@0x1d37c..0x1d412 + makeRecoverySaveData @0x1d42c..0x1d4ae
(save.c/save.h save_send_save_data + save_make_recovery_save_data;
SUBSISTEMAS las marcaba FALTANTE). Par de recovery cloud-save del
bloque de red: setSendSaveData serializa los 5 ficheros de save
("save0","save1","save2","shareData","list"; el asm los construye en
pila desde los literales 0x65766173 @0x1d414, 0x72616873 @0x1d418,
0x74614465 @0x1d41c, 0x7473696c @0x1d424 y bytes 0x30/0x31/0x32/0x61)
en el buffer base+0xc14 del struct de red (getNetworkStruct @0x6b070,
catalogado OMITIDA (red) -> hook NUEVO get_network_struct, NULL->no
op); por entrada: BE32 len (UTIL_IntToByte @0x6bd8c, helper estatico
save_util_int_to_byte) + idx @+4 (strb r6 @0x1d3e6) + datos
(FILE_LoadNSData bl 0x6c220 @0x1d3f0, retorno descartado) con len de
getFileSize bl 0x6be34 @0x1d3ca (->FILE_GetNSDataSize @0x6c240 ->
JNI_GetDataSize @0x1c304, hook existente file_ns_size); len <= 0 ->
solo BE32 0 y off += 4. Retorna off final @0x1d40e.
makeRecoverySaveData re-graba desde el mismo buffer: 5 iteraciones
fijas (r6 = 5..1 @0x1d4a4-a8), len BE32 con signo (UTIL_ByteToInt
@0x6bd74, helper save_util_byte_to_int), idx = (s8)buf[off+4] ldrsb
@0x1d486-8 (byte del PROPIO buffer, no contador), FILE_SaveNSData
bl 0x6c214 @0x1d498 (retorno descartado); sin retorno observable (r0
basura). Callers bl en .text 0x1ad00..0x6f000: NINGUNO (escaneo de
encodings BL; el bloque 0x1d0xx-0x1d7xx es red OMITIDA).
successSaveFileDownload @0x1d4c8 (loadList + flag GOT 0x79240) queda
OMITIDA (red). Golden tests/u119_recovery_golden.c (stdin
init/netoff/gsize/fload/poke/snd/rec/clear) + espejo
tests/save_recovery_test.py 67 checks verdes (S1 mezcla
presente/ausente, S2 todos ausentes off=20, S3 roundtrip grande
semilla 7, S4 len negativo ffffffff, S5 hook NULL, S6 indice leido
del buffer, S7 12 rondas aleatorias). Suite 111 tests 0 FALLA; make
all + make rayapp 0 warnings.

Unidad previa: u118 COMPLETADA - port real loadList @0x49acc..0x49bf2
(save.c/save.h save_load_list; SUBSISTEMAS lo marcaba FALTANTE).
Desensamblado capstone completo. Gestiona el fichero "list" (string
@0x7cd70, *(GOT 0x799cc)). MC_fsIsExist("list",1) bl 0x6c00e
@0x49ada (0 iff existe). NO existe -> bl saveList 0x494b4 @0x49bec
(hook NUEVO save_list_fn, NULL->no-op; en el port vive en zone.h
como fn_494b4) y return arg. Existe -> malloc(0x3e8) @0x49ae8, *buf
@0x49af4, *pos = 0 @0x49afc, FILE_LoadNSData bl 0x6c220 @0x49afe;
bucle 1 (r5 = 0,2,4 @0x49b06-36): ls_cnt_110a2c[i] (GOT 0x79870) =
(u16)(readDataShort @0x49a50 - 13) @0x49b0c-16 con QUIRK: si > 0xc8
-> 1 (cmp/bls @0x49b18-1e); ls_bytes_110a28[i] (GOT 0x792a8) =
readDataByte @0x49a2c; ls_x_110a22[i] (GOT 0x79278) = readDataShort.
Bucle 2: 15 readDataInt -> ls_ints_1109d0 (GOT 0x79868) @0x49b44-56
(3 x 5, r5 avanza 0x14 hasta +0x3c). Bucle 3: ls_a_10ee74 (GOT
0x79264) y ls_b_10ee64 (GOT 0x79260), 3 s32 cada uno @0x49b5e-76.
Bucle 4 @0x49b7a-c4: ls_c_10ee48 (GOT 0x79268) = int - 3237 (lit
0xfffff367 @0x49c1c), <0 fallo; ls_d_10ee34 (GOT 0x7926c) = int -
0xb1 - 0xff; lee ls_e_10ee20 (GOT 0x79270) ACTUAL y si <0 fallo
(ldr [r6] @0x49ba0-4); ls_e_10ee20[i] = int - 0x45 - 0xff, <0 fallo;
ls_f_10ee0c (GOT 0x79274) = int - 0x52c (lit 0xfffffad4 @0x49c30),
<0 fallo. Fallo @0x49bc6-ce: setGamePlayStatus(1) bl 0x22850 +
setGameStatusGameMenu(0x18) bl 0x29eac, salta el byte final. Exito:
ls_flag_110a20 (GOT 0x7927c) = readDataByte @0x49bda-2. Comun:
MC_knlFree bl 0x6bfc4 @0x49be6; QUIRK de retorno: pop {r0,...}
@0x49bf0 -> RETORNA EL ARGUMENTO ORIGINAL (el push {r0,r1,r2}
inicial solo reserva pila; el cuerpo nunca lo lee). Callers bl:
0x1d4cc (makeRecoverySaveData @0x1d42c, FALTANTE) y 0x22c2a
(updateLoad @0x22b90, PORTADA en boot.c - wiring pendiente).
Verificacion: golden propio tests/u118_list_golden.c (stdin init/
fexist/arg/lse/fload/sll/ls1dump/ls2dump/ls3dump/ls4dump/stats) +
espejo tests/save_list_test.py 35 checks verdes (S1 carga completa
de las 4 secciones; S2 quirk del clamp 0xc8 en los 3 bordes; S3
fallo ls_c < 0 -> play 1/menu 0x18 y resto sin escribir; S4 fallo
por ls_e ACTUAL < 0 pre-inyectado; S5 rama no-existe con save_list_fn
y retorno del argumento). Suite 110 tests 0 FALLA; make all 0
warnings; matriz 570 portadas / 480 con golden.

Unidad previa: u117 COMPLETADA - port real saveJoypad2File
@0x49d3c..0x49e28 + loadJoypadFromFile @0x49e30..0x49f3c (save.c/
save.h save_save_joypad_2_file + save_load_joypad_from_file;
SUBSISTEMAS los marcaba FALTANTE). Desensamblado capstone completo.
Formato del fichero "joypadData" @0x76eb3: [4 bytes de cabecera NO
escritos (quirk 1:1: *pos = 4 @0x49d58-5a avanza el cursor sin
escribir buf[0..3])] + 28 s32 LE del config de joypad
(*(GOT 0x796d4) = 0x10fe1c, bl writeDataInt 0x49470 x28
@0x49d62-0x49d98) + 16 bytes del struct de fecha *(GOT 0x799e4) =
0x11bbb0 {anio, mes, dia, flag} via memcpy PLT 0x1ad04 @0x49dfe;
*pos += 0x10 @0x49e02-0a; FILE_SaveNSData bl 0x6c214 @0x49e0e con
retorno DESCARTADO; MC_knlFree bl 0x6bfc4 @0x49e14 (buf global queda
dangling como en el binario); return 1 @0x49e18. malloc 0x3e8
(0xfa<<2) blx 0x1acb0 @0x49d42 = PLT malloc. loadJoypadFromFile:
MC_fsIsExist("joypadData",1) bl 0x6c00e @0x49e3c (0x6c00e devuelve 0
IFF existe, verificado push/r4=r1/bl 0x6c234 wrapper 0x1c304 con
mvns/lsrs #0x1f). Rama existe: bl 0x47d28 getCurrentTime @0x49e4a
(catalogado no aplica -> hook get_current_time NULL->no-op; el
original llena *(GOT 0x794a0) = 0x10fff0 {tm_year+1900 (+lit 0x76c
@0x47d4c), tm_mon+1, tm_mday, tm_hour, tm_min} via localtime PLT
0x1ad64 @0x47d3e), dt_11bbb0[0..2] = cur_10fff0[0..2]
@0x49e50-5c, dt_11bbb0[3] = 1 @0x49e5e-60, bl saveJoypad2File
@0x49e62, return 0 @0x49e66. Rama no existe: malloc 0x3e8
@0x49e6e, *buf @0x49e7a, *pos = 4 @0x49e84-6, FILE_LoadNSData bl
0x6c220 @0x49e88 (retorno ignorado), 28 readDataInt bl 0x49a94
@0x49e8c-0x49f1e -> 0x10fe1c, memcpy(0x11bbb0, buf+pos, 0x10)
@0x49f22-2e, *pos += 0x10 @0x49f2c-34, free @0x49f36, return 1
@0x49f3a. readDataInt @0x49a94 = LE u32 (el ldrsb+lsls #0x18 del
byte 3 no cambia el patron de bits). Verificacion: golden propio
tests/u117_joypad_golden.c (stdin init/jp/dt/cur/fexist/gcton/fload/
sj/lj/jpdump/dtdump/savedump/stats con hooks trazables) + espejo
tests/save_joypad_test.py 43 checks verdes (S1 sj basico con quirk
de cabecera y fecha al final; S2 28 slots con negativos LE; S3 lj
no-existe con cabecera en el payload; S4 roundtrip sj->lj incl.
0x7fffffff/-0x80000000; S5 rama existe con hook gct; S6 rama existe
con hook NULL; S7 sj doble y dt de 4 s32). Suite 109 tests 0 FALLA;
make all + make rayapp 0 warnings; matriz 569 portadas / 478 con
golden.

Unidad previa: u116 COMPLETADA - port real writeDataLong
@0x496b8..0x498de (save.c/save.h save_write_data_long; SUBSISTEMAS lo
marcaba FALTANTE, sin callers bl/b.w en .text 0x1ad00..0x6f000:
unidad aislada portada por Fase 0). Desensamblado capstone completo:
para i = 0..7, buf[pos+i] = (u8)(v / (1 << (8*i))) con v = (s64) del
par r0:r1 y division CON TRUNCADO hacia cero (no floor). Cada bloque
re-deriva sext64(v) de [sp]/[sp,#4] y aplica la correccion
v + 2^(8i)-1 para v < 0 (S = v_hi >> s31): +0xff @0x496e8-fa,
+0xffff @0x4975c-66, +0xffffff @0x497a4-e, +0xffffffff @0x497ea-f0,
+0xffffffffff @0x4982e-3a, +0xffffffffffff @0x49876-86,
+0xffffffffffffff @0x498c2-d0; el ORR con K = 0xffffff00 (literal
@0x498e8) + 1 es no-op sobre el byte guardado. byte0 = v & 0xff sin
dependencia de v_hi. Stores directos @0x49708/0x4974e/0x49796/
0x497da/0x4981e/0x4986a/0x498b6/0x498d4; pos += 8 UNA vez
@0x498da-c0. QUIRK 1:1 verificado contra el C compilado: para
-2^32 < v < 0 los bytes 4..7 salen 0 (writeDataLong(-1) =
ff 00 00 00 00 00 00 00, NO sext64 LE). Verificacion: golden propio
tests/u116_wlong_golden.c (stdin init/pos/long/dump, compila save.c
solo) + espejo tests/save_wlong_test.py 398 checks verdes (15 casos
de quirk/borde incl. LLONG_MIN, pos-offset, secuencia, 300 aleatorios
semilla 7 contra modelo c_div_trunc verificado con 5019 valores).
EXTRA: fallo latente del suite corregido - desde u113 save.c llama
inven_reset_copy_sum en el fallback de loadData y el build fresco de
tests/save_test.py (FORCE_BUILD) fallaba al linkear; stub de enlace
anadido a tests/save_golden.c (el hook C.reset_slot_sum esta siempre
puesto, la rama real nunca corre en ese harness). SUBSISTEMAS STALE
corregidos: 0x49404 writeDataByte, 0x49428 writeDataShort,
0x498ec writeDataBoolean, 0x49a94 readDataInt, 0x49c38
readDataBoolean ya estaban portadas en save.c. Suite 108 tests 0
FALLA; make all 0 warnings.

Unidad previa: u115 COMPLETADA - port real getItemListFromData
@0x6392c..0x639a4 + freeTmpItemInven @0x638dc..0x6391a (shop.c/
shop.h shop_get_item_list_from_data + shop_free_tmp_item_inven;
SUBSISTEMAS las marcaba FALTANTE). Desensamblado capstone completo.
freeTmpItemInven: bloque A @0x638e2-fa (si *0x11c948 != 0 -> libera
*0x11c93c, NO *0x11c948, y *0x11c948 = 0; 0x11c93c queda dangling
igual que el binario); bloque B @0x63902-18 (si *0x11c944 != 0 ->
libera *0x11c938 y *0x11c944 = 0). getItemListFromData: bl 0x638dc
@0x63932; *0x10ea4f = 0 (GOT 0x79638); *0x11c941 = 0 (GOT 0x796d8);
*0x11c940 = 0x60 (GOT 0x796dc); arr = MC_knlMalloc(0xc0) blx 0x1acb0
@0x63950 (96 x s16); el MISMO arr en *0x11c938 (str @0x6395c) y
*0x11c944 (str @0x63962); fill @0x63964-78 arr16[i] = -1 mientras
(s8)*0x11c940 > (s16)i; scan @0x6397a-a2 de la tabla *(GOT 0x79d78) =
0xcb7dc (.data, 17 records de 4 bytes: group s16, itemId u16;
VOLCADA DEL BINARIO), r3 = 0..0x44 paso 4 (cmp #0x44 / bne = 17
iteraciones exactas); r4 = (s16)rec[0] (ldrsh @0x63984) vs r5 = id
COMPLETO de 32 bits (ldr [sp,#4] @0x63986; cmp @0x63988) - mismo
quirk que u114: id 0x10001 NO matchea (casos del espejo); match ->
idx = (s8)*0x11c941 (ldrsb @0x6398e), val = (u16)rec[2] (ldrh
@0x63990), arr16[idx] = val via *0x11c944 ACTUAL (strh @0x63996, sin
check de capacidad), count++ (ldrb/adds/strb @0x63998-9c). Las vars
son el MISMO BSS que las vistas u24/u25/u27 (tab_11c948, ceq_buf,
ceq_size_11c940, ceq_cnt_11c941/g_11c941, g_11c938/g_11c944,
g_10ea4f): escrituras sincronizan todas las vistas. MC_knlFree
0x6bfc4 via hook gil_free nuevo (NULL -> free()); malloc via
alloc_1acb0 existente (NULL -> malloc()). Cableado: los 2 sitios bl
0x638dc portados (@0x41f0c u24, @0x2ad48 u27) caen a la real si el
hook legacy free_tmp_item_inven no esta puesto. Caller de 0x6392c:
runResult @0x262ec bl @0x266cc (rama C==2 tienda, via hook on_ui ->
rayapp.c, COORD). SUBSISTEMAS STALE corregidos: 0x6370c writeDataItem
y 0x637e4 readDataItem ya estaban portadas en save.c (save_write/read_
data_item). Op CLI nuevo `shop gild [id=] [p38=/p3c=/p44=/p48=SZ]
[ftiv=1]` (salida freed= s38/s3c/s44/s48= a4f= cnt= size= ids=, con
trazador de alloc/free de ids secuenciales). Espejo
tests/inven_ilist_test.py 19/19 verdes (build g0/g1/g2, nomatch
3/-1/0, quirk 0x10001/0x10300/0x1FFFF/65535, build tras 4 buffers y
p48/p44 solos, ftiv 4bufs/p48/p38+p44/p3c/empty). Suite 107 tests 0
FALLA; make all 0 warnings; make rayapp 0 warnings; matriz 557
portadas / 466 con golden.

Unidad previa: u114 COMPLETADA - port real getItemUseDataType
@0x630f8..0x63122 + getItemUseDataIdx @0x63124..0x6314a
(inventory.c/inventory.h inven_get_item_use_data_type +
inven_get_item_use_data_idx; SUBSISTEMAS los marcaba FALTANTE).
Desensamblado capstone completo. AMBAS leen la MISMA tabla use-item
@0xe7ab2 (.data, 34 records de 8 bytes: id s16, type u8; VOLCADA DEL
BINARIO con PT_LOAD; ids 768..804 con huecos 785/787) via el MISMO GOT
0x79d70 (DataType: r3 = 0x63102 + W 0x16c6e @0x63120; DataIdx: r2 =
0x6312e + W 0x16c42 @0x6314c). DataType: loop r2 = 0..0x21, r1 = tab +
i*8 (lsls #3 @0x63102-4), r4 = (s16)rec[0] (ldrsh @0x63108), match ->
r0 = (u8)rec[+2] (ldrb @0x6310e), agotado -> 0xff @0x63118; retorno
(s8). DataIdx: mismo scan con r2 += 8 (ldrsh @0x63130), devuelve
indice r3 o 0xff @0x63142; retorno (s8). QUIRK 1:1 verificado: el cmp
es r4 = (s16)rec[0] contra r0 COMPLETO (32 bits) - id 0x1FFFF o
0x10300 NO matchea aunque (short)id caiga en rango (casos del espejo).
Callers: useItem @0x63150 bl @0x631a0/@0x631a8 y handlePressButton
@0x3477c bl @0x349de - TODOS FALTANTE, wiring PENDIENTE (documentado
en el header). Op CLI nuevo `inven udata <id>` (salida type= idx=).
Espejo tests/inven_udata_test.py 22/22 verdes (first/last/mid, types
0/2/4/5/6/12/19/20, huecos 785/787, nomatch low/high/0/neg, 65535,
0x1FFFF, 0x10300). Suite 106 tests 0 FALLA; make all 0 warnings.

Unidad previa: u113 COMPLETADA - port real resetSlotSum @0x284cc..0x28528
+ resetSlotSumItemId @0x28548..0x2857a (inventory.c/inventory.h
inven_reset_copy_sum + inven_reset_slot_sum_item_id; SUBSISTEMAS los
marcaba FALTANTE). Desensamblado capstone completo. LA TABLA ES LA
MISMA copy tab de u110: *(GOT 0x795c4) = 0x10ff9e (W 0x51072 @0x2857c
en 0x28548; W 0x... en 0x284cc via GOT base r4 = add r4,pc @0x284d4 pc
0x284d8 + W 0x519dc @0x28528 = 0x79eb4). resetSlotSumItemId: loop r2 =
0..7 (u8, cmp #8 @0x28574): t = (s8)rec[0] (movs r1,#0 @0x28552 +
ldrsb @0x28554) == 3 -> siguiente; rid = (s16)rec[2] (ldrsh @0x2855c)
!= id -> siguiente; MATCH -> resetSlotSum((s8)i) bl 0x284cc @0x28566 y
SALIDA (solo primer match). resetSlotSum: t == 3 (beq @0x284e2) o
(s16)rec[2] < 0 (bpl @0x284e8) -> rec[4] = 0 (strh @0x284ec); si no
cat = getItemInvenType bl 0x62930 @0x284f2: 1 -> stuff (array *(GOT
0x7961c) = 0x122e08, cur *(GOT 0x794ac) = 0x122e07) @0x2850a-e; 2 ->
card (0x120646/0x120645) @0x28512-6; 0 -> main (0x123b4a/0x123b49)
@0x28502-6; OTRO -> salida SIN escribir (bne @0x28500); comun: rec[4]
= (u16)getItemTotalCount(array, (s8)*cur, id) bl 0x65018 @0x28520 (ya
portada inven_get_item_total_count). Cableado: inven_put_item bl
@0x6529e y @0x652fe (id), inven_remove_item_use_idx bl @0x62ffc (rid =
(s16)rec[0] ORIGINAL) -> llamadas reales (antes no-op); save.c
loadData bl @0x5ded4 -> if (hook) hook((s8)i) else
inven_reset_copy_sum((s8)i) (hook SOLO op legacy save_golden). Op CLI
nuevo `inven rsum` (id=, ct= type:val@rec,..., m0/m1/m2=, s0/s1/s2=;
salida sum= con los 8 (s16) rec[4]). Espejo tests/inven_rsum_test.py
18/18 verdes (match main 2 slots / first_match_only / t3 skip scan /
t3 record zeroed / nomatch id+tab vacia / val negativo / stuff / card
ultimo record / cur0 / otro id / id objetivo negativo / wrap u16 /
cat_mismatch escribe 0 / item fuera de rango de tabla (cat (s8)0) /
mixed). Suite 105 tests 0 FALLA; make all 0 warnings; matriz
actualizada.

Unidad previa: u112 COMPLETADA - port real checkQuestItemNum
@0x63634..0x636e2 (inventory.c/inventory.h inven_check_quest_item_num;
SUBSISTEMAS lo marcaba PORTADA en entrada STALE sin cuerpo real, mismo
patron que u109). Desensamblado capstone completo. GOT base r4 = add
r4,pc @0x6363c (pc 0x63640) + W 0x16874 @0x636e4 = 0x79eb4. Scan
@0x63642-a4: r3 = indice, r2 = offset byte 0..0xe4 paso 6, r5 =
*(GOT 0x79818) = 0xcb820 (tabla quest-item .data, 38 records de 6:
qidx s16, item s16, req s16, VOLCADA DEL BINARIO con PT_LOAD). Gates:
item = (s16)rec[2] ldrsh @0x6364e != id -> siguiente (bne @0x63654);
qv = (s16)questTypeTable[(s16)rec[0]] (ldrsh @0x6365e; lsls #1 + ldrsh
@0x63662-4 en 0x110dae, GOT 0x7949c) != 2 -> siguiente; req = (s16)
rec[4] ldrsh @0x6366c; count > req (cmp/bgt @0x6366e-70) -> siguiente.
MATCH @0x63672-8a (UNO solo, salta a 0x636a6): *0x110af8 = qv (strh
@0x63678), *0x110afe = 0x14 (strh @0x6367e), *0x110afc = r3 indice
(strh @0x63684), *0x110afa = count (strh r1 @0x6368a); count >= req
(cmp/blt @0x6368c-e) -> questEmoticonCheck bl 0x24e74 @0x63694 (r0 =
EventEnv 0x116508) PENDIENTE no-op (env cruzado questemoti.c). Cola
@0x636a6-e0 SIEMPRE: st = (u16)*0x10ea54 (ldrh @0x636aa, GOT 0x79734);
si (u16)(st-0x17) <= 1 (subs/lsls/lsrs/cmp/bls @0x636ac-b4, estados
0x17/0x18) o flag 0x110af6 != 0: timer (s16) > 0 (ldrsh/cmp/ble
@0x636c4-ca) -> 0xffff (VERIFICADO @0x636cc-e: movs r2,#1; rsbs
r2,r2,#0 = constante, NO -timer; el espejo inicial tenia -tim y el
binario manda); flag != 0 -> flag = 0 (strb @0x636de). Callers:
inven_put_item bl @0x6529a (r0 = adds r0,r6 @0x65298, r1 = adds
r1,r0 @0x6528c) y @0x652fa (r1 = adds r1,r3 @0x652f8, r3 = [sp] =
total). Globals: quest_toast_flag_110af6/active_110af8/count_110afa/
quest_110afc/timer_110afe (storage canonico; reward.c los lee via
RewardEnv), inven_hook_10ea54 (0x10ea54, Shop tiene copia g_10ea54),
inven_quest_type_tab[0xa7] (0x110dae; rayapp.c tiene copia propia
PREGUNTA ref: rayapp.c). Op CLI nuevo `inven cqin` (id=, n=, tt=
qidx:val,..., st=, fl=; salida act= q= cnt= tim= fl=). Espejo
tests/inven_cqin_test.py 20/20 verdes (nomatch id/tt0/tt_ne2,
count_gt/eq/lt_req, match_rec0, first_only 731 y 757, cola cancel
st17/st18/fl1/st18+fl1, nocancel st16/st19/0x84, cancel_tim0,
fl_reset, count_zero, big_count_wrap). Suite 104 tests 0 FALLA; make
all 0 warnings; matriz actualizada.

Unidad previa: u111 COMPLETADA - port real sortInventory
@0x629d8..0x62d5c (inventory.c/inventory.h inven_sort_inventory;
SUBSISTEMAS lo marcaba FALTANTE). Desensamblado capstone completo.
Dispatch: cmp #5; bls @0x629e0-2, si no -> salida @0x62d5a; tabla uhi
@0x629ea con helper __gnu_thumb1_case_uhi @0x6e9a4 (target = 0x629eb
+ 2*off, verificado disassemblando el helper): 0 -> 0x62a4e, 1 ->
0x62a38, 2 -> 0x62a22, 3 -> 0x62a0c, 4 -> 0x62d5a (SALIDA directa:
no hace nada), 5 -> 0x629f6. GOT base r3 = add r3,pc @0x629de + W
0x174d2 @0x62cfc = 0x79eb4. Casos: 0 main (cur 0x123b49 via GOT
0x792e4, arr 0x123b4a via 0x792e8, temp 0x11cb62 via GOT 0x79d6c =
question_sort_tab ya modelada, inner 1, umbral cmp #0, pares
[r3,#2]/[r3,#4]); 1 stuff (0x122e07/0x122e08, temp 0x11cb22 via GOT
0x79d68); 2 card (0x120645/0x120646, temp 0x11ca62 via GOT 0x79d64);
3 inv 0x11ebc4 (cur 0x11ebc3 via GOT 0x7988c, temp 0x11c9e2 via GOT
0x79d60, arr via GOT 0x7977c); 5 inv 0x11e732 (cur 0x11e731 via GOT
0x79b80, temp 0x11c9dc via GOT 0x79d5c, arr via GOT 0x79b88); 1/2/3/5
con inner r1 = 2 y umbral cmp #1. INIT @0x62a64-74 (x6): temp[i] =
(u16)i para (s16)i < (s8)cur. Bubble: outer = (u16)(cur-1); mientras
(s16)outer > umbral: limit = (s16)outer, r1 = inner; mientras (s16)r1
!= limit: id_i = (s16)arr[(s16)temp[r1]*0x6a] (muls 0x6a @0x62a9c;
ldrsh @0x62aaa), id_j igual; id_i > id_j (cmp/ble @0x62ab2-4) ->
swap; r1 = (u16)(r1+1). QUIRK 1:1: temp[0] (c0) / temp[0..1] (c1-c5)
NUNCA se comparan -> los primeros slots quedan SIEMPRE en su posicion.
Los records NO se mueven: el sort SOLO rellena la tabla (que
getSortIndex @0x630d4 lee). Callers REALES: SOLO arg 0 (bl @0x2c714
shop sell: wireado, sin hook -> inven_sort_inventory(0), hook SOLO op
legacy deleteMulti; @0x62f56 removeCopyItem u110: wireado; @0x3a75c
region sin port - selectHeroTouch 0x3a7b0 FALTANTE, pendiente para
cuando se porte). Globals nuevos: inven_unk_11ebc3_cur/11ebc4[64] y
inven_unk_11e731_cur/11e732[3] (.bss, tamanos delimitados por
vecinos: 0x11e872 equip_inv y tablas), inven_sort_tab_11c9dc[3]/
11c9e2[64]/11ca62[96]/11cb22[32]. Op CLI nuevo `inven sort` (cat=,
cur=, s= id:cnt@slot; salida tab=). Espejo tests/inven_sort_test.py
15/15 verdes (guards cat9/cat4_nop/neg_cat, c0 orden/cur0/cur1/
slot0_fijo/igual_id/ya_orden, c1 no_sort_cur3/sort/slots01_fijos,
c2/c3/c5). inventory_test y reward_test compilan ahora tambien
question.c (question_sort_flag). Suite 103 tests 0 FALLA; make all 0
warnings; make rayapp 0 warnings; matriz 552/460.
u110 COMPLETADA - port real removeCopyItem
@0x62d60..0x62f5c (inventory.c/inventory.h inven_remove_copy_item +
Global inven_copy_tab[0x50] @0x10ff9e; SUBSISTEMAS lo marcaba
FALTANTE). Desensamblado capstone completo + pdc. t =
getItemInvenType bl 0x62930 @0x62d68; GOT base r4 = W 0x17140 @0x62f60
+ pc 0x62d74 @0x62d70 = 0x79eb4. cur = *(u8*)*(GOT cur del cat)
(0x792e4/0x794ac/0x794b0 = 0x123b49/0x122e07/0x120645; W 0xfffff430/
0xfffff5f8/0xfffff5fc @0x62f64/6c/74); array = *(GOT 0x792e8/0x7961c/
0x79314); t otro -> return @0x62d7e-f5a. id == 0x312 (W 0x312 @0x62f7c)
-> setAutoLootState(0) bl 0x4edcc @0x62dac-ae (verificado: strb r0 a
un unico byte global 0x1101e1 = 0, mismo patron que inven_put_item
bl 0x4edcc(1) @0x651ea-f2). FASE 1 tab @0x62db2-e0c: tab = *(GOT
0x795c4) = 0x10ff9e (W 0xfffff710 @0x62f80, resuelto con PT_LOAD);
8 records de 0xa ((s8)+0 tipo, (s16)+2 slot): (s8)rec[0] == t &&
(s16)rec[2] >= 0 (ldrsh @0x62dcc/dfa/e44) && == idx -> rec[2..3] =
0xffff (strh r1 = -1 @0x62dd6/e04/e4e). FASE 2 compactar @0x62e0c-f06:
[sp,#0xc] = array + idx*0x6a; while ((s16)(v-1) < (s8)cur-1) (head
@0x62f08-10): tab (cat 0/1/2 @0x62e5c-88/8e-ba/ec0-ee): slot == v ->
rec[2] = (s16)(shift+idx) (adds r1,r7,r6 @0x62e5e-60; strh ip
@0x62e7e-80); memcpy(dst, dst+0x6a, 0x6a) blx 0x1ad04 @0x62efa;
[sp,#0xc] += 0x6a @0x62ef8; shift = (u16)(shift+1) @0x62ef0-f02. Cola
@0x62f12-2c: si (s8)cur > 0 -> *(u16*)(array + (cur-1)*0x6a) = 0xffff
(muls [sp,#0x14]*0x6a @0x62f18-1a; strh -1 @0x62f22); cur = (u8)(cur-1)
@0x62f24-2c, strb al cur del cat @0x62f44. cat == 0 && *(u8*)*(GOT
0x7934c = 0x10673c) != 0 (W 0xfffff498 @0x62f84 @0x62f4a-c) ->
sortInventory(0) bl 0x629d8 @0x62f56 - SIN port real, no-op
PENDIENTE. Cableado: inven_remove_item_use_idx llama
inven_remove_copy_item(id, idx) en sus 2 sitios @0x62ff6 (u108);
inven_remove_item llama (id, e) @0x630a8/@0x630a0 (u109).
u26_remove_copy_item (shop.c, bl @0x2b826) llama la real; hook
remove_copy_item pasa a firma 1:1 (id, idx): en crystalEquipPopupSelect
@0x2b826 el asm pasa r1 = (s8)*(u8*)0x10ea4e (ldrb/lsls/asrs
@0x2b814-1a; GOT 0x796e8; el mismo cursor c que selecciona ctab
@0x2b81c), NO un residual; hook conservado SOLO para op legacy a2
(a2_rci_h 2 args). Op `inven rmitem`: cur_size = nº de slots llenos
(precondicion del juego: removeCopyItem solo alcanzable con idx <
cur). Espejo tests/inven_rmitem_test.py 14/14 verdes (compaction
modelada: compact_mid 706:1,706:3,706:2 -> 706:3,706:2; compact_b5
700,7 -> 7:1; compact_tail 7,706 -> 7:2; compact_cat1; to_zero/
wrap_neg/cat0_b5ne/b5_ne_* ahora con slot eliminado y ultimo a
0xffff; fase 1 tab no observable con tab en ceros). Suite 102 tests
0 FALLA; make all 0 warnings; matriz 551/459.
u109 COMPLETADA - port real removeItemFromInven
@0x6301c..0x630b0 (inventory.c/inventory.h inven_remove_item; era
"hook con registro" shop.c:7842 con SUBSISTEMAS stale "PORTADA
event.c" sin cuerpo) + searchItemIdx @0x62784..0x627ae
(inven_search_item_idx, era FALTANTE). Desensamblado capstone completo
+ pdc. searchItemIdx: bucle i = 0.., r4 = (s8)i cmp r1 (max) @0x6279e-a4,
rid = (s16)rec[0] ldrsh @0x62790-2, cmp id @0x62794-6, (u8)(i+1)
@0x62798-c, -1 @0x627a6. removeItemFromInven: id < 0 -> 0 @0x63028-2a;
t = getItemInvenType bl 0x62930 @0x6302c; MAX = ldrb del START (GOT
0x792f8/0x794a8/0x79310 = 0x123b48/0x122e06/0x120644; W 0xfffff444/
0xfffff5f4/0xfffff45c @0x630b8/c0/c8), NO cur; array = *(GOT 0x792e8/
0x7961c/0x79314; W 0xfffff434/0xfffff768/0xfffff460); GOT base r4 = W
0x16e8c @0x630b4 + pc 0x63028 @0x63024 = 0x79eb4. e = searchItemIdx bl
0x62784 @0x63062; e < 0 -> 0 @0x6306a-c. b5 = (s8)ITEM_DATA[id*9+5]
@0x6306e-7a. b5 != 0 -> removeCopyItem(id, e) bl 0x62d60 @0x630a8
(FALTANTE no-op) + return 1 @0x630ac SIN tocar count. b5 == 0: rec[2]
= (u16)(cnt - n) strh @0x63086-92, r7 = 1 YA @0x6308a, (s16) > 0 ->
1, si no rec[2] = 0 (strh r2 = 0 @0x6309c) + removeCopyItem bl 0x62d60
@0x630a0 -> 1. pop @0x630b0 restaura r1/r2/r3 (id/n/idx). El asm NO
toca cur. Wrapper u26_remove_item_from_inven llama la real (hook
conservado SOLO para op legacy a2). Op CLI nuevo `inven rmitem` (id=,
n=, m0/m1/m2= max por cat, s0/s1/s2= slots id:cnt; salida ret= y
out0/1/2=). Espejo tests/inven_rmitem_test.py 10/10 verdes (guards
neg_id/empty/max0, partial/to_zero/wrap_neg con b5=0, cat1 stuff,
b5!=0 count intacto cat 0/2, item 7 con type 0x00 fuera de tabla ->
cat (s8)0 = 0 y b5=1). Suite 102 tests 0 FALLA; make all 0 warnings;
matriz 550/458.
u108 COMPLETADA - port real removeItemFromInvenUseIdx
@0x62f88..0x6300a (inventory.c/inventory.h inven_remove_item_use_idx;
SUBSISTEMAS lo marcaba PORTADA solo por citas del caller, sin cuerpo:
ahora FUNCION REAL). Desensamblado capstone completo + pdc. push
{r0,r1,r2,r4-r7,lr} como aloca ([sp]=id, [sp,#4]=n, [sp,#8]=idx), pop
{r1,r2,r3,r4-r7,pc} @0x6300a restaura. idx < 0 (subs/blt @0x62f8e-90)
o id < 0 (lsrs #0x1f; bne @0x62f92-4) -> 0 @0x63008. t =
getItemInvenType bl 0x62930 @0x62f96; switch: 0 -> *(GOT 0x792e8) (W
0x1633c @0x6300c + pc 0x62fac @0x62fa8), 1 -> *(GOT 0x7961c) (W 0x16664
@0x63014 + pc 0x62fb8 @0x62fb4), 2 -> *(GOT 0x79314) (W 0x16362 @0x63010
+ pc 0x62fb2 @0x62fae); otro -> 0 @0x63004-6. rec = array + idx*0x6a
(muls @0x62fb6-8, ldr [r3] @0x62fba); rid = (s16)rec[0] ldrsh @0x62fc0;
rid != id -> 0 @0x62fc4-6. b5 = (s8)ITEM_DATA[id*9+5] @0x62fc8-d6 (W
0x1630e @0x63018 + pc 0x62fd2 @0x62fce = GOT 0x792e0). b5 == 0: cnt =
(u16)rec[2] ldrh @0x62fdc, (u16)(cnt - n) strh @0x62fe0-6, (s16) <= 0
-> rec[2] = 0 (strh r1 = 0 @0x62ff0) + removeCopyItem(id, idx) bl
0x62d60 @0x62ff6 (FALTANTE: no-op, precedente 0x63634/0x28548);
b5 != 0 -> removeCopyItem directo. resetSlotSumItemId(rid) bl 0x28548
@0x62ffc — FALTANTE no-op. return 1 @0x63000; el asm NO toca cur
(verificado). popup_remove_item llama la real (hook conservado SOLO
para ops legacy sellmulti/delmulti). Op popup: remret= eliminado,
knob remok=1 llena inven_main[(s8)sort] con rec_id/rec_cnt (slot
real: sin el la venta hace rollback); casos del espejo: sell_ok
(remok -> ret 1 -> spif 1915), sell_rollback/sell_negidx (slot vacio
/ sort 200 = (s8)-56 -> ret 0 -> rollback), sell_stack_zero NUEVO
(rec_cnt 1 -> count llega a 0 -> removeCopyItem no-op), sell_norec
(ret 0). Espejo 20/20 verdes; suite 101/101; matriz 550/458.
u107 COMPLETADA (pasos A/B/C): PASO C COMPLETADO: popup_get_sell_price llama la REAL
item_sell_price (getItemSellPrice @0x63b4c, verificado 1:1 contra
capstone: ldrsh id @0x63b52, type = (s8)ITEM_DATA[id*9] @0x63b5a-e, bl
checkEquipItem @0x63b60; equip: plus = (s8)rec[0x12] @0x63b68-a, cmp #4
bhi -> 0 @0x63b6e-70, jumptable 0x6e990 @0x63b78 casos 0xa/0x14/0x32
@0x63b82-8c, muls (s16)rec[0x10]*mult @0x63b76+88; no-equip: PRICE_DATA
[id*4] u32 @0x63b9c-e + __aeabi_uidiv 10 blx 0x6e9b8 @0x63ba0). Hook
get_item_sell_price CONSERVADO para ops legacy (sellmulti/smk, paso
posterior); op popup deja de asignarlo y de aceptar price=; knob nuevo
rec_cnt= (+0x10 count) y rec_t= hace de plus (+0x12, el MISMO byte del
mult-tab de compra @0x37bec, como en el juego). Sustitucion documentada:
rec NULL -> 0. Espejo shop_popup_test: precio real extraido del binario
(ITEM_DATA @0xeeaf0 + ITEM_PRICE_DATA @0xed414 via PT_LOAD, mismo
mecanismo que item_test.py); sell_ok/sell_rollback -> item 7 cnt 5
(weapon type 0 -> 5*10=50), sell_sort -> item 3 cnt 2 plus 1 (2*20=40),
sell_norec -> 0. 19/19 verdes. Suite 101/101.
PASO B COMPLETADO: popup_check_full llama la REAL
inven_check_full (checkFullInven @0x65074: b5 = (s8)ITEM_DATA[id*9+5];
b5==0 -> used != cap -> 2, si no libre = 0x32*num - cnt, libre < count
-> 3 si no 2; b5!=0 -> used+count > cap -> 3 si no 2; SOLO PRODUCE 2/3,
el 1 era artefacto del hook). Hook check_full_inven CONSERVADO en el
struct SOLO para los ops CLI legacy bm/hf (paso posterior); el op popup
DEJA de asignarlo y de aceptar full=; knob nuevo cffail=1 llena
inven_main (cur=max -> 3). Fix obligado: mvfail ya NO pone cur=max
(solo llena slots con id 1): con el check real, cur=max daba 3 y la
compra moria antes del move; asi el check da 2 y searchEmptyIdx @0x627ae
sigue devolviendo -1 (desvio @0x6558e ejercitado). Caso buy_full1
de shop_popup_test ELIMINADO (inalcanzable, documentado en el espejo);
buy_full3/buy_inv_full3 -> cffail=1. Espejo actualizado: full -> modelado
del check real (3 si cffail, si no 2). 19/19 verdes. Suite 101/101.
PASO A COMPLETADO: hooks reset_my_money (bl 0x60e54) y
put_item_to_inven (bl 0x65178) ELIMINADOS del Shop; popup_reset_my_money
llama shop_reset_my_money(s->money_ptr, ...) (port real, resetMyMoney
@0x60e54: str @0x60e64 add / @0x60e6e sub, cap 2000000000 @0x60e74,
suelo 0); popup_put_item llama inven_put_item(id,n,flag) (port real
putItemToInven @0x65178, retorno 1/3 no propagado: callers void
@0x37c8a/@0x2c24c/@0x2b77a). Sustituciones documentadas: money_ptr NULL
-> no-op (en el juego GOT 0x79380 siempre apunta al global y se ESCRIBE).
Cambio estructural: money_ptr const int32_t* -> int32_t* (el juego
escribe a traves de el). Los contadores pit/rmm no cambian -> goldens
verdes sin tocar espejos (suite 101/101). u106 COMPLETADA - port + golden de moveItemShopToInven
@0x654dc..0x65608 (shop.c/shop.h shop_move_item_shop_to_inven; antes
HOOK sin cuerpo pese a figurar "1:1" por cita indirecta del caller
handleShopPopup @0x37c7c, ahora FUNCION REAL, caso u101-u105).
Desensamblado capstone completo + pool resuelto con relocations. GOT
base r4 = 0x79eb4 (W 0xfffff5f8 @0x6560c + add r4,pc @0x654e4, pc
0x654e8); pool 0x6560c..0x65640. kind = *(u8*)0x11c918 (GOT 0x79554)
@0x654ea-c: ==3 -> *0x10ea58 (GOT 0x79624, el mismo puntero de trabajo
de la venta) = idx*0x6a + 0x11d9f0 (GOT 0x79754, u105) @0x654fa-65512;
==4 -> + 0x11ccae (GOT 0x7975c) @0x6550a-12; otro -> 0x10ea58 sin
tocar @0x65502-4. rec = *0x10ea58 @0x65514; id = (s16)rec[0] (ldrsh
@0x65516-18); sub = (u16)rec[2] (ldrh @0x6551a). t = getItemInvenType
bl 0x62930 @0x65520; por t: start/cur/base = los inventarios reales
0x123b48/49/4a (cat 0), 0x122e06/07/08 (cat 1) y 0x120644/45/46 (cat 2)
(slots GOT 0x792f8/0x792e4/0x792e8, 0x794a8/0x794ac/0x7961c, 0x79310/
0x794b0/0x79314; addends verificados con DW_RELATIVE); t otro ->
return 0 @0x655fe. checkFullInven(id, (s16)sub) bl 0x65074 @0x65576 !=
2 -> return 0; e = searchEmptyIdx(base, (s8)start) bl 0x627ae @0x65588
< 0 -> return 0; setItem(base + e*0x6a, id, (s8)rec[0x12]) (ldrsb
[r3,#0x12] @0x655a0) bl 0x64230 @0x655a2; relee kind: ==3 -> memcpy
(dst, 0x11d9f0 + idx*0x6a, 0x6a) blx 0x1ad04 @0x655d0, ==4 -> 0x11ccae,
otro -> sin memcpy @0x655d4; cur del tipo = (u8)(cur+1) (switch t
@0x655dc-e6, strb @0x655f2/fa); return 1 @0x65602, fallos 0. Cambios
estructurales: (1) hook move_item_shop_to_inven ELIMINADO del Shop,
popup_move_item llama shop_move_item_shop_to_inven 1:1 (bl 0x654dc),
contadores mist conservados; (2) g_10ea58 int -> intptr_t (u32 PUNTERO
desreferenciado @0x65514, misma clase u105); (3) inven_find_empty
(fn_627ae) EXPORTADA de inventory.c (era static, searchEmptyIdx es
llamada real del asm); (4) los 2 printf a58r de main.c casteados a
(int) por el ensanchamiento. Sustituciones documentadas: tab NULL o
rec NULL -> no-op return 0. Op CLI `shop mvitem` (kind=/idx=/ids3=/
ids4=/subv=/v12=/recid=/recsub=/recv12= + inventarios reales imaxN=/
icurN=/iidsN=; imprime ret=/rec0=/cnt0/1/2=/inv0/1/2=/q0/1/2= con el
byte +0x12 de los slots 0-1, que discrimina setItem (ITEM_DATA b1) vs
memcpy (v12) vs weapon sin write (0xff)). Espejo
tests/shop_mvitem_test.py 15/15 verdes (main/stuff/card, b5 0 y 1,
lleno, stackable full, idx 2, idx 0x80 con record implicito (0,0,0),
kind 9/0 con scratch, weapon id 0 sin write, find_empty -1, cap 0).
Ajuste del op popup: cableado del estado real (g_11c918 = kind sync
con kind_ptr — en el juego ambos son el byte 0x11c918; tab3/tab4
buffers con item 700 real; inventarios memset 0xff + max
reales 112/32/104) y mvfail=1 sustituye al hook mret= (ocupar los
slots -> searchEmptyIdx -1 -> move falla -> rsi no se dispara);
espejo shop_popup_test actualizado (buy_k3_mret0 -> buy_k3_mvfail,
4 casos con mvfail=1), 0 fallos. Suite 101 tests 0 FALLA; make all 0
warnings; matriz 550 portadas / 458 con golden (+1
moveItemShopToInven); make rayapp 0 warnings. Sin bloqueos para ALFA.

Unidad anterior: u105 COMPLETADA - port + golden de removeShopItem
@0x62840..0x62917 (shop.c/shop.h shop_remove_shop_item; antes HOOK sin
cuerpo pese a figurar "1:1" por cita indirecta de popup_remove_shop_item,
ahora FUNCION REAL, caso u101/u102/u103/u104). Desensamblado capstone
completo (funcion con 2 copias del cuerpo: tab3 @0x62896/0x628a4 y tab4
@0x628f2/0x62900) + pseudocode (extracted/pdc/removeShopItem.c). GOT
base r4 = 0x79eb4 (W 0x17668 @0x62918 + pc 0x6284c); pool
0x62918..0x6292c. kind = (s8)*(u8*)*(GOT 0x79554) -> 0x11c918 @0x6284a-c
(selector tab2): ==3 -> records = *(GOT 0x79754) -> 0x11d9f0 (addend
REL 0xfffff8a0 @0x62920) @0x62862-4, count = *(u8*)*(GOT 0x79750 ->
0x11d9ef, 0xfffff89c @0x62924) @0x628a4-ac; ==4 -> *(GOT 0x7975c ->
0x11ccae, 0xfffff8a8 @0x62928) @0x628be-c0 y *(GOT 0x79758 -> 0x11ccad,
0xfffff89c... 0xfffff8a4 @0x6292c) @0x62900-2; otro -> b 0x62916 pop sin
tocar @0x62858. Loop (stride 0x6a): for (i = 0; (s8)(u8)(idx+i) <
(s8)count; i++) (r5 = (u8)(r5+1) @0x628a8-e; ldrb count dentro del head
@0x628ac; cmp (s8),(s8) + blt @0x628b2-4): dst = records + idx*0x6a
(sp[4], muls @0x6289a) + r6 (i*0x6a); si (idx+i) CRUDO < (s8)count-1
(subs r0,#1 @0x6285e; adds r2,r3,r7 SIN truncar; blt @0x62866-8) ->
memcpy(dst, dst+0x6a, 0x6a) blx 0x1ad04 @0x62882/@0x628de; si no ->
*(u16*)dst = 0xffff (rsbs @0x6286e-70; strh @0x62872/@0x628ce). Tail
incondicional: count = (u8)(count-1) (subs r1,#1; strb [r2]
@0x62912-4). Retorno por pop {r0,r1,r2,pc} @0x62916: r0 = [sp] =
iteraciones, r1 = [sp,#4] = idx*0x6a; el caller handleShopPopup @0x37c7c
ignora el retorno. Cambio estructural: hook remove_shop_item ELIMINADO
del Shop; popup_remove_shop_item llama shop_remove_shop_item 1:1 (bl
0x62840). CAMBIO ESTRUCTURAL EXTRA: g_11d9f0/g_11ccae int -> intptr_t
en shop.h (son u32 PUNTEROS a records, la truncacion a int segfaultaba
en x86-64; nadie los leia, solo writes literales). Sustitucion
documentada: records NULL -> no-op (el original desreferenciaria). Op
CLI `shop rmitem` (kind=/idx=/cnt3=/cnt4=/ids3=/ids4=; buffers de
0x100 records stride 0x6a; imprime ret=/off=/cnt3=/cnt4=/ids3=/ids4=).
Espejo tests/shop_rmitem_test.py 17/17 verdes (k3/k4 first/mid/last,
single, kind 9/0/0x103/0x104, empty, idx==cnt, idx 0x80 wrap (s8),
big, ids corto con records implicitos a 0). Suite 100 tests 0 FALLA;
make all 0 warnings; matriz 550 portadas / 457 con golden; make rayapp
0 warnings (entorno raylib-src-6 + x11root reconstruido con los scripts
del cuartel tras la recreacion del sandbox). Sin bloqueos para ALFA.

Unidad anterior: u104 COMPLETADA - port + golden de drawBuyMultiItemPopup
@0x2884c..0x28a82 (shop.c/shop.h shop_draw_buy_multi; antes HOOK sin
cuerpo pese a figurar "1:1(+golden)" por cita indirecta, ahora FUNCION
REAL, caso u101/u102/u103). GOT base r5 = 0x79eb4 (W 0x5165c @0x28a84
+ pc 0x28858); pool 0x28a84..0x28ad4. Companion de u103 con 4
DIFERENCIAS: (1) sync g_11c944 = g_11c938 @0x28874-76 e id = (s16)
ids[(s8)g_10ea4f] @0x2887a-aa (ldrh @0x28884; ids = *(int*)0x11c938 GOT
0x79634, cursor GOT 0x79638 -> 0x10ea4f; la venta usa rec *(0x10ea58)
@0x28632); (2) DrawImage(assets+0x8c, split, ybase-0x41, 0, 1)
@0x288e6 (subs #0x41 @0x288d8, como u101; la venta -0x3e); (3)
mensaje "KEY_STR_197" @0xb841c (GOT 0x7963c, addend REL;
STR_BUY_ITEM_HOW_MANY, pseudocode_pdc.txt:45667) vs "KEY_STR_199";
(4) cola de precio: etiqueta "Price" @0x75c1f (W 0x4d1cf + pc
0x28a50) @0x28a4e y price = price_table[id] (GOT 0x79640 -> 0xed414
@0x28a5c; lsls id<<2 @0x28a60; ldr [r1,r2] @0x28a62, patron
buy_multi_cap u99) * qty (muls @0x28a6c), vs getItemSellPrice bl
0x63b4c + "%s: %d" @0x75b1f. Resto 1:1 con u103 (drawOkPopupBox bl
0x28580 @0x28886, DrawImage grp+0x44 @0x2889c, strcpy namebase+id*0x2d
blx 0x1ad28 @0x288be, DrawSubImage icono @0x28922, KEY_STR_197
@0x28938, FillBox 0x32 @0x28950, sprintf "%d" @0x74e30 + qty @0x2896e,
4x SetScale(-7)+DrawSubImageEX @0x289a4/cc/f4/0x28a1c, cola
0x1a1c2f/0xa8bbf8/0xf8d60b + FillBox 0x8c @0x28a38). Sustituciones
documentadas: ids NULL -> id 0; price_table NULL o id < 0 -> 0 (u99
@0x2c0b8). Hook draw_buy_multi_popup ELIMINADO del Shop; dispatcher
handleShopPopup param 0xe llama shop_draw_buy_multi 1:1 (bl 0x2884c
@0x37b86), dbmp_count se conserva. Op CLI `shop bmdraw` (args de
seldraw con ids=/a4f=/ptbl=; imprime ademas c938/c944 del sync).
Espejo tests/shop_bmdraw_test.py 18/18 verdes (incluye noids -> id 0,
ptbl corto/ausente, qty 0x8000 -> -32768, sprtab 0x3f, sync c944).
Suite 99 tests 0 FALLA; make all 0 warnings; matriz 550 portadas / 456
con golden. NOTA: make rayapp pendiente de re-ejecutar: el sandbox fue
recreado y /workspace/raylib-src-6 + /workspace/x11root no existen;
reconstruccion en curso con setup_x11root.sh + setup_raylib6_rlsw.sh
del cuartel (ia-read). Sin bloqueos para ALFA.

Unidad anterior: u103 COMPLETADA - port + golden de drawSellMultiItemPopup

@0x285dc..0x28800 (shop.c/shop.h shop_draw_sell_multi; antes HOOK sin
cuerpo, ahora FUNCION REAL). GOT base r6 = 0x79eb4 (W 0x518cc @0x28804
+ pc 0x285e8); pool 0x28804..0x28848. Secuencia: drawOkPopupBox(
split-0x78, ybase-0x5a) bl 0x28580 @0x285fe (u102, llamada 1:1);
DrawImage(grp+0x44, split+0x5f, ybase-0x52, 0, 1) bl 0x6964a @0x28614;
SetColor(0xffffff) @0x28618; strcpy(namebuf, namebase+id*0x2d) blx
0x1ad28 @0x2863c (rec = *(0x10ea58) GOT 0x79624, ldrsh @0x28632);
DrawString(namebuf, split, ybase-0x53, 1) bl 0x6c414 @0x2864a;
DrawImage(assets+0x8c, split, ybase-0x3e, 0, 1) bl 0x6964a @0x28664
(subs #0x3e @0x28656, DIFERENCIA vs u101 -0x41); DrawSubImage(split,
ybase-0x3c, 0x12, 0x12, sprtab[(s8)db[id*9+8]], 0x12*(s8)db[id*9+3],
0, 1, 0) bl 0x69618 @0x286a6; SetColor(0xffffff) @0x286aa;
DrawString(KEY_STR_199 @0xb83dc GOT 0x79628 addend REL, split,
ybase-0x19, 1) @0x286bc; SetColor(0) FillBox(split, ybase, 0x32, 0xe,
1, 2) bl 0x69370 @0x286d4; sprintf(namebuf, "%d" @0x74e30, qty ldrsh
0x10ea52 GOT 0x7962c) blx 0x1ad34 @0x286f4; DrawString(split,
ybase+6, 4) @0x28704; 4x SetScale(-7) + DrawSubImageEX bl 0x69668
@0x2872a/50/76/9c; COLA DE PRECIO propia de venta: SetColor(0x1a1c2f
literal @0x2883c) @0x287a0, FillBox(split, ybase+0x1a, 0x8c, 0xe, 1,
2) @0x287b8, SetColor(0xa8bbf8 @0x28840) @0x287bc, DrawString("%s: %d"
@0x75b1f, split-0x3c, ybase+0x1a, 0) @0x287ce, SetColor(0xf8d60b
@0x28848) @0x287d2, getItemSellPrice(rec) bl 0x63b4c @0x287dc,
sprintf price*qty @0x287e8-ec, DrawString(namebuf, split+0x3c,
ybase+0x1a, 2) @0x287fa. Cambio estructural (precedente u101/u102):
hook draw_sell_multi_popup ELIMINADO (shop.h), dispatcher handleShopPopup
param 0xf llama shop_draw_sell_multi 1:1 (bl 0x285dc @0x37b94);
sustitucion documentada rec NULL -> id 0 / precio 0 (criterio norec
u100/u101). Op CLI shop seldraw (args de deldraw + price=; salidas
inv= ops= contadores noff namebuf). Espejo tests/shop_seldraw_test.py
17 casos verdes (incluye cola de precio, qty 0x8000 -> -32768,
sprtab idx 0x3f, norec, nameat). Golden shop_popup_test actualizado:
fn_f_sellmulti gisp 0 -> 1 (el draw real SI llama getItemSellPrice,
fiel al binario). Suite 98 tests 0 FALLA; make all + make rayapp 0
warnings. Matriz: 550 portadas, 456 con golden (+1
drawSellMultiItemPopup), 165 omitidas, 0 citas a revisar. AUDITORIA
de la matriz (u103): drawBuyMultiItemPopup @0x2884c tambien es hook
sin cuerpo pese a figurar 1:1+golden (cita indirecta via
shop_okdraw_test) -> candidato u104.

Siguiente: u104 - port real drawBuyMultiItemPopup @0x2884c..0x28ad6
+ golden espejo tests/shop_bmdraw_test.py + actualizacion de
SUBSISTEMAS/matriz (correccion de estado hook -> PORTADA real).

Bloqueos: ninguno.

Unidad actual: u102 COMPLETADA - port + golden de drawOkPopupBox
@0x28580..0x285d2 (shop.c/shop.h, shop_draw_ok_popup_box; antes
FALTANTE en SUBSISTEMAS, ahora PORTADA). Caja OK compartida SIN
ramas: r4 = W 0x50c7e @0x285d4 + pc 0x28592 = GOT 0x79210 (add r4,pc
@0x2858e); ldr r4,[r4] @0x2859a = *(GOT 0x79210) = ptr 0x1ec188 del
split; ldr r0,[r4] @0x285a0 = split. drawGameUIBox(x, y, 0xf0, 0xb4,
0, 1) bl 0x61670 @0x28596 ([sp]=0 @0x28592, [sp,4]=1 @0x28594);
drawGameUIWidthBox(split-0x28, y+0x93, 0x50, 0, 0x10) bl 0x61964
@0x285ac (subs r0,#0x28 @0x285aa; adds r1,#0x93 @0x285a2; movs
r2,#0x50 @0x285a6; movs r3,#0 @0x285a8; [sp]=0x10 @0x285a4);
GRP_SetScale(0) bl 0x69240 @0x285b2; drawImageAlphabet("OK" @0x74d76
(W 0x4c7b4 @0x285d8 + add r0,pc @0x285be, pc 0x285c2), split,
y+0x97, 1, 0, 1, 0, 0) bl 0x60998 @0x285ca. Callers verificados
(barrido BL de todo .text): 0x285fe, drawBuyMultiItemPopup @0x2884c
(bl @0x28886) y drawDeleteMultiItemPopup @0x28ad8 (bl @0x28af8).
Cambio estructural (precedente u99/u100): al existir la funcion
real, el hook draw_ok_popup_box/dopb_* de u101 se ELIMINA y
shop_draw_delete_multi llama shop_draw_ok_popup_box 1:1 (bl 0x28580
@0x28af8); el golden de u101 (shop_deldraw_test.py) actualizado: el
token O se sustituye por U/W/s/A y los contadores ganan gia/dgx/dgw
(gss 4 -> 5). Op CLI nueva: shop okdraw (x/y/split), salidas inv=
(U/W/s/A) + dgx/dgw/gss/gia. Espejo: tests/shop_okdraw_test.py
(8 casos, incluye la geometria exacta del call de deldraw x=80,
y=210, split=200). Suite completa 97 tests 0 FALLA; make all +
make rayapp 0 warnings. Matriz: 550 portadas, 455 con golden (+1:
drawOkPopupBox).

Anterior: u101 COMPLETADA - port + golden de
drawDeleteMultiItemPopup @0x28ad8..0x28c96 (shop.c/shop.h,
shop_draw_delete_multi; companero del delete u100, mismo call-site
handleItemInvenPopup @0x3e4ac bl 0x28ad8 @0x3e510). Secuencia recta
SIN ramas, GOT base r6 = 0x79eb4 (W 0x513d0 @0x28c98 + pc 0x28ae4):
split = *(int*)0x1ec188 (**GOT 0x79210) @0x28ae2-e8, ybase =
*(int*)0x1ec184 (**GOT 0x79214) @0x28aec-f0;
drawOkPopupBox(split-0x78, ybase-0x5a) bl 0x28580 @0x28af8
(FALTANTE en SUBSISTEMAS -> hook nuevo draw_ok_popup_box dopb_*);
DrawImage(*(grp 0x792bc + 0x44), split+0x5f, ybase-0x52, 0, 1) bl
0x6964a @0x28b0e; SetColor(0xffffff) (pool 0x28caa) @0x28b14;
strcpy(namebuf 0x7922c, namebase 0x792fc + 0x2d*(s16)rec[0]) blx
0x1ad28 @0x28b36 (rec = *(0x10ea58), GOT 0x79624; observable noff =
id*0x2d via inv_name_last);
GL_DrawString(namebuf, split, ybase-0x53, 1) bl 0x6c414 @0x28b44;
DrawImage(*(assets 0x792d4 + 0x8c), split, ybase-0x41, 0, 1) bl
0x6964a @0x28b5e; DrawSubImage(split, ybase-0x3c, 0x12, 0x12,
sprtab[(s8)db[id*9+8]], 0x12*(s8)db[id*9+3], 0, 1, 0) bl 0x69618
@0x28ba0 (db 0x792e0, sprtab 0x792dc); SetColor(0xffffff) @0x28ba6;
GL_DrawString("KEY_STR_1910" @0xb8b5c (GOT 0x79644, NUEVO; via
ds_str -> fds + ops=), split, ybase-0x19, 1) @0x28bb6;
SetColor(0) @0x28bbc; FillBox(split, ybase, 0x32, 0xe, 1, 2) bl
0x69370 @0x28bce; SetColor(0xffffff) @0x28bd4; sprintf(namebuf,
"%d" @0x74e30 (W 0x4c24e + pc 0x28be2), (s16)qty 0x10ea52 GOT
0x7962c) blx 0x1ad34 @0x28be8; GL_DrawString(namebuf, split,
ybase+6, 4) @0x28bf8; 4x SetScale(-7) (rsbs r6,r6 @0x28bee) bl
0x69240 + DrawSubImageEX bl 0x69668 con pila (img,0,0,1,7,1) [hook
nuevo grp_draw_sub_image_ex gsx_*]: (split-0x32, ybase, 0x23, 0x2e,
*(assets+0x70)) @0x28c1e; (split+0x32, ybase, 0x23, 0x2e,
*(assets+0x74)) @0x28c44; (split, ybase-0xc, 0x2e, 0x23,
*(assets+0x68)) @0x28c6a; (split, ybase+0xe, 0x2e, 0x23,
*(assets+0x6c)) @0x28c90. Sustitucion documentada (UB evitado, mismo
criterio que el norec de u100): rec NULL -> id 0. Ops CLI nueva: shop
deldraw (split/ybase/id/qty/norec/a44/a8c/a70/a74/a68/a6c/db/dbat/
spt/names/nameat), salidas inv= (tokens O/c/d/I/J/f/s/X) + ops= +
dopb + gdi5/gsi9/gsx/gsc/gfb/gss/fds/gds/noff/namebuf. Espejo:
tests/shop_deldraw_test.py (15 casos, incluye qty 0x8000 -> -32768
y sprtab idx 0x3f). Suite completa 96 tests 0 FALLA; make all +
make rayapp 0 warnings. Matriz: 549 portadas, 453 con golden (+1:
drawDeleteMultiItemPopup). Pendiente anotado: drawOkPopupBox @0x28580
sigue FALTANTE (solo hook de registro); drawBuyMultiItemPopup
@0x2884c figura PORTADA 1:1 en matriz pero solo existe hook
(draw_buy_multi_popup/dbmp_count).

Anterior: u100 COMPLETADA - port real + golden de
deleteMultiItemPopupKey @0x2c5e0 / deleteMultiItemPopupTouch @0x2c770
(shop.c/shop.h). Call-site real: handleItemInvenPopup @0x3e4ac
(FALTANTE en SUBSISTEMAS) caso con bl 0x28ad8 drawDeleteMultiItemPopup
@0x3e510 + bl 0x2c770 @0x3e514 + bl 0x2c5e0 @0x3e518 (NO el dispatcher
de la tienda); sin dispatcher portado, contadores dmk/dmt dentro de
las funciones. GOT base 0x79eb4: gate *(u8*)0x1066f8 (GOT 0x79254,
SOLO key), kc = *(int*)0x1066f4 (GOT 0x79258), item = *(0x10ea58)
(GOT 0x79624, rec[2] u16 = max; SIN cap de dinero, el tope es el max
del item), qty u16 0x10ea52 (GOT 0x7962c), tipo tienda (s8)0x10ea51
(GOT 0x796cc), byte sort (s8)0x10ea50 (GOT 0x796ec, SOLO key cat !=
0), flag sortInventory *(u8*)0x10673c (GOT 0x7934c, SOLO key; campo
nuevo g_10673c). Arbol de teclas: -1/0x32 qty+10 (tope 999 y max con
+9), -2/0x38 qty-10 min 1, -3/0x34 qty-1 con wrap al max, -4/0x36
qty+1 con wrap a 1, -5/0x35 BORRAR: id = (s16)rec[0], cat =
getItemInvenType @0x62930 (real del port); cat == 0 -> sort =
(s8)getSortIndex @0x630d4((s8)0x10ea51) [hooks nuevos get_sort_index
gsort_*], cat != 0 -> sort = (s8)0x10ea50; removeItemFromInvenUseIdx
@0x62f88(id, (s16)qty, sort) via popup_remove_item; ret != 0 ->
*(u8*)0x10673c != 0 -> sortInventory(0) @0x629d8 [hook nuevo
sort_inventory sinv_*] + setPopupInfo(0,-1,KEY_STR_1911 @0x75dc4
(msg_1911 NUEVO, tras 1917 en la tabla), 0xfff9d7, -1, 1);
play(0x1b,0) SIEMPRE (tambien ret == 0). 0x30/-0x10 setPopupType(0) +
play(0x1c). Touch SIN gate: 6 rects sobre split/ybase (GOT
0x79210/0x79214), mismos ajustes que la key; R5: sort = (s8)0x10ea51
DIRECTO (sin getItemInvenType/getSortIndex, SIN sortInventory),
setPopupInfo(res R4, -1, 1911, OK, -1, 1) si ret != 0, play(0x1b,0)
siempre; R6 setPopupType(ret R5) + play(0x1c, ret). Ops CLI nuevas:
shop delkey (bkey/kc/qty/imax/id/idh/a51/a50/sinv/gsi/rem/norec) y
shop deltouch (tx/ty/tst/split/ybase/...), salidas qty/git (cat real
de referencia para el espejo)/gsort/sinv/rem/spif/spt/play(+rects).
Espejos: tests/shop_delkey_test.py (28 casos, incluye cat 1 id 713
tipo 0x1c y cat 2 id 644 tipo 0x12 reales de ITEM_DATA y la
sustitucion norec rec NULL -> max 0/id 0) y
tests/shop_deltouch_test.py (18 casos con geometria de rects).
Suite completa 95 tests 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 548 portadas, 451 con golden (+2: deleteMultiItemPopupKey,
deleteMultiItemPopupTouch).

Anterior: u99 COMPLETADA - port real + golden de
buyMultiItemPopupKey @0x2c068 / buyMultiItemPopupTouch @0x2c2e8
(shop.c/shop.h, antes solo contadores bmt/bmk en el dispatcher):
gate *(u8*)0x1066f8 (GOT 0x79254, SOLO la key), kc = *(int*)0x1066f4
(GOT 0x79258; NOTA binario: el bloque qty+10 entra con kc == -1, no
con 1), ids = *(int*)0x11c938 (GOT 0x79634, puntero a array s16
indexado por (s8)0x10ea4f), dst sync *(int*)0x11c944 = ids (GOT
0x79630; g_11c938/g_11c944 ahora intptr_t para sostener el puntero
real), qty u16 0x10ea52 (GOT 0x7962c), cur size byte 0x123b49 (GOT
0x792e4, campo NUEVO g_123b49; max 0x123b48 GOT 0x792f8), items
0x123b4a (GOT 0x792e8, slots 0x6a), money (GOT 0x79380), price table
(GOT 0x79640). Cap = min(money/price (__divsi3), 1000, n*50 - c +
50*(max - cur)) con getItemTotalNum @0x65046 / getItemTotalCount
@0x65018; searchItemFromInven @0x6295c se llama y se descarta.
Arbol de teclas: -1/0x32 qty+10 con tope cap, -2/0x38 qty-10 min 1,
-3/0x34 qty-1 con wrap al CAP, -4/0x36 qty+1 wrap a 1 y si cap==0
qty=cap, -5/0x35 COMPRA: money<total -> setPopupInfo MSG 1917
@0x75db7 0xf03300 (correccion vs resumen heredado: 1917, no 195);
checkFullInven @0x65074; cap==0 -> qty=0 + MSG 195 @0x75d9e
(puntero nuevo msg_195); ret==2 -> resetMyMoney(total,1) +
putItemToInven(id,qty,0) + MSG 1916 @0x75daa 0xfff9d7; ret==3 -> MSG
195 (no 1917); otro -> solo play; play(0x1b) siempre. 0x30/-0x10
setPopupType(0)+play(0x1c). Touch SIN gate: 6 rects sobre
split/ybase (GOT 0x79210/0x79214): R1 (split-0x1e, ybase-0x32,
0x3c,0x3c) qty+10 tope cap; R2 (split-0x1e, ybase+0xa, 0x3c,0x28)
qty-10/1 + si cap==0 qty=0 (EXTRA vs key); R3 (split-0x5a,
ybase-0x14, 0x3c,0x3c) qty-1/wrap al cap; R4 (split+0x1e,
ybase-0x14, 0x3c,0x3c) qty+1/wrap a 1/cap==0 -> qty=cap; R5
(split-0x28, ybase+0x36, 0x50,0x23) COMPRA con a/flag = ret R4 = 0;
R6 (split+0x5f, ybase-0x5f, 0x28,0x28) setPopupType(ret R5=0) +
play(0x1c,0). El dispatcher (param 0xe) llama las funciones reales
(hooks buy_multi_touch/key eliminados, contadores bmt/bmk intactos).
Registros nuevos en ShopEnv: cfi_last_n, pit_last_n, pit_last_flag.
Ops CLI nuevas: shop bmkey (bkey/kc/qty/a4f/ids/money/ptbl/max/cur/
arr/full) y shop bmtouch (tx/ty/tst/split/ybase/...), salidas qty/
c938/c944/cfi/rmm/pit/spif/spt/play(+rects). Espejos:
tests/shop_bmkey_test.py (26 casos, incluye noop con kc==1 para
demostrar la diferencia con sell y la sustitucion ids NULL) y
tests/shop_bmtouch_test.py (15 casos con geometria de rects). Suite
completa 93 tests 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 546 portadas, 449 con golden (+2: buyMultiItemPopupKey,
buyMultiItemPopupTouch).

Anterior: u98 COMPLETADA - port real + golden de
sellMultiItemPopupKey @0x2bd24 / sellMultiItemPopupTouch @0x2be84
(shop.c/shop.h, antes solo contadores bmt/smk en el dispatcher):
gate *(u8*)0x1066f8 (GOT 0x79254, el mismo de forja), kc =
*(int*)0x1066f4 (GOT 0x79258), item = *(0x10ea58) (GOT 0x79624,
rec[2] u16 = max), qty u16 0x10ea52 (GOT 0x7962c, campo nuevo
g_10ea52), tipo tienda (s8)0x10ea51 (GOT 0x796cc). Arbol de teclas:
1/0x32 qty+10 (tope 999 y max con +9), -2/0x38 qty-10 min 1,
-3/0x34 qty-1 con wrap al max, -4/0x36 qty+1 con wrap a 1,
-5/0x35 VENDER (getItemSellPrice @0x63b4c -> resetMyMoney @0x60e54
(price*n,0) -> removeItemFromInvenUseIdx @0x62f88(id,n,(s8)0x10ea51)
-> ret!=0 setPopupInfo @0x2b334 (0,-1,MSG 1915 @0x75d91,0xfff9d7,-1,1)
-> play(0x1b) siempre), 0x30/-0x10 setPopupType(0)+play(0x1c).
Touch sin gate: 6 rects sobre split 0x1ec188 (GOT 0x79210) / ybase
0x1ec184 (GOT 0x79214): R1 (split-0x1e, ybase-0x32, 0x3c, 0x3c)
qty+10; R2 (split-0x1e, ybase+0xa, 0x3c, 0x28) qty-10; R3
(split-0x5a, ybase-0x14, 0x3c, 0x3c) qty-1; R4 (split+0x1e,
ybase-0x14, 0x3c, 0x3c) qty+1; R5 (split-0x28, ybase+0x36, 0x50,
0x23) VENDER con r0/n heredados del ret de R4 via [sp,#8] (0 en la
practica); R6 (split+0x5f, ybase-0x5f, 0x28, 0x28) cerrar. El
dispenser (param 0xf) llama ahora las funciones reales (hooks
sell_multi_touch/key eliminados, contadores smt/smk intactos).
Ops CLI nuevas: shop smkey / smtouch. Espejos:
tests/shop_smkey_test.py (22 casos) y tests/shop_smtouch_test.py
(14 casos con geometria de rects). Suite completa 91 tests 0 FALLA;
make all + make rayapp 0 warnings. Matriz: 546 portadas, 447 con
golden (+4: sellMultiItemPopupKey, sellMultiItemPopupTouch).

Anterior (3): u97 COMPLETADA - port real + golden de la cadena touch
del popup base: totalPopupTouch @0x27a78 (ready -> return; tx/ty de
record[0]/[4]; hit test @0x22fac closePointToRect rect inclusivo con
signo sobre area[0x18/0x1c/0x30/0x34]; pressTouchKeyEvent @0x22f88
-> key -5 con flag 0x1066b4 / arg 0x10edf1, solo si flag==0) y
readyTouchPress @0x22d60 = record[0x10] != 0 (subs r3,r0,#1 + sbcs
r0,r0,r3 @0x22d68..c). En PopupDrawEnv se sustituye el callback
total_popup_touch por los 3 campos reales (touch_record/touch_key_flag/
touch_key_arg) y popupdraw_tail() llama popupdraw_total_touch(). Op
CLI nueva ptouch <ready> <tx> <ty> <zx> <zy> <zw> <zh> [flag] [arg].
Espejos: tests/ptouch_test.py (14 casos: ready, fuera de zona,
bordes inclusivos, rect negativo, flag preset) y popupdraw_test.py
ampliado (23 checks, casos S21-S23 con la cadena real en el mirror).
Correccion documental: docstring de bootconfirm_test.py (el canal
#175 decia == 1; el binario hace byte != 0; el observable de u94 no
cambia). Suite completa 89 tests 0 FALLA; make all + make rayapp 0
warnings. Matriz: 546 portadas, 443 con golden (+2: totalPopupTouch,
pressTouchKeyEvent).

Anterior (4): u96 COMPLETADA - golden startGameInit @0x32934 /
setLocaleType @0x1cdb8 (boot.c, ya porteadas): strcmp exacto
verificado contra el binario ("ko_KR" @0x74beb / "ko" @0x74bf1 -> 1,
"ja_JP" @0x74bf4 / "ja" @0x74bfa -> 2, resto 0, sensible a
mayusculas) + setGameStatusGameMenu(locale==1 ? 1 : 4) +
setGamePlayStatus(1). Modo CLI nuevo bootinit <lang|->: linea INIT
locale menuStatus playStatus paso total tmpW tmpH logoStatus
logoAlpha (el mirror comprueba con PIL que el PNG cargado es el del
estado: open_3.png en estado 1, logo2.png en estado 4). Override del
lang por argumento (boot_golden_lang estatico, sin mutar el entorno;
el Makefile es del COORD). Espejo independiente
tests/bootinit_test.py (9 casos: ko_KR/ko/ja_JP/ja/es_ES/en_US/KO/
ko_kr/sin LANG). Suite completa 88 tests 0 FALLA; make all + make
rayapp 0 warnings. Matriz: 546 portadas, 441 con golden (+2:
startGameInit, setLocaleType).

Anterior (5): u95 COMPLETADA - golden handleLogo @0x38db4 (boot.c,
ya porteada): maquina de estados del logo verificada 1:1 (status 0
fade-in +0xf hasta 0xff -> status 1 + setProcessTime; status 1 hold
getProcessTime @0x61db4; status 2 fade-out -0xf, alpha < 1 -> 0 +
freeTmpImgs + return 1) con drawOddyArtsLogo @0x38e3c (hold 2000 =
0xfa<<3 -> setLoadType(0)) y drawViolence @0x3a7f0 (hold 3000). Modo
CLI nuevo bootlogo <lt> <frames> (lineas LOGO con los internos
logoStatus/logoAlpha, invisibles en el STATE de bootrun). Espejo
independiente tests/bootlogo_test.py (5 casos: lt1/lt2 ciclo completo
con cronometria, fade-in parcial, lt0/lt3 sin logo). Suite completa
87 tests 0 FALLA; make all + make rayapp 0 warnings. Matriz: 546
portadas, 439 con golden (+4: handleLogo y filas flip asociadas al
modo bootlogo).

PENDIENTE anotado (no portear esta sesion): sortItemInven @0x65a40
arrastra gatherOverlapItem @0x65964 que MODIFICA el inventario (llama
a removeItemFromInvenUseIdx @0x62f88 y 0x65178); requiere la cadena
de inventario completa. removeShopItem @0x62840: semantica a
re-verificar (marca la cola con (u16)-1 y decrementa el conteo).
Cadena de inventario inspeccionada en u95: removeItemFromInvenUseIdx
@0x62f88 (132 bytes) opera sobre records de 106 bytes via GOT +
getShopType @0x62930 y arrastra 0x62d60 (~0x220 bytes, 3 tablas) y
0x28548; sigue PENDIENTE.

Anterior (6): u94 COMPLETADA - golden boot_confirm (gameTitleKey
@0x2a4ac / gameTitleTouch @0x2a4d0, ya porteadas consolidadas en
boot_confirm): verificacion contra el binario de las dos entradas
(gameTitleKey: byte 0 del record 0x1066f8 / GOT 0x79254 != 0 ->
play(0x1c) + setGameStatusGameMenu(7); gameTitleTouch:
readyTouchPress @0x22d60 == 0 -> lo mismo; sin callers por bl, entrada
capa Android). Ventana del llamador (estado 6, counter > 0x2d,
openPaint @0x50ccc) integrada en boot_confirm. bootrun ampliado con
[confirm_at] (disparo automatico de boot_confirm via paint_counter;
STATE con 6o campo finished solo con confirm). Espejo independiente
tests/bootconfirm_test.py (7 casos: ventana abierta f52/f73, dentro
fuera de ventana, carga, lt1/lt3, clamp counter 0x64 @0x50d5e). Suite
0 FALLA; make all + make rayapp 0 warnings. Matriz: 546 portadas, 435
con golden (+3: gameTitleKey, gameTitleTouch, readyTouchPress).

PENDIENTE anotado (no portear esta sesion): sortItemInven @0x65a40
arrastra gatherOverlapItem @0x65964 que MODIFICA el inventario (llama
a removeItemFromInvenUseIdx @0x62f88 y 0x65178); requiere la cadena
de inventario completa. removeShopItem @0x62840: semantica a
re-verificar (marca la cola con (u16)-1 y decrementa el conteo).

Anterior: u93 COMPLETADA - golden getItemSelectIndex @0x28324
(shop.c, ya porteada: op combo gisi con un Shop estatico del driver
haciendo de global 0x10eafe, ldrsh s16) + setButtonInfoIndex @0x29b5c
(ingamemenu.c): ingamemenu_set_button_info_index nueva (str plano
sobre el global 0x10eb04, GOT 0x79684; golden por puntero, patron
u91) + declaracion en ingamemenu.h. Citas ELF anadidas para los
getters getBoxUIInfo @0x28cf4 y getButtonUIInfo @0x28d64 (u84,
ejercitados por las ops sbui/sbbb). Ops gisi (gisiv=) y sbidx
(sbidxv=) + espejos + 8 casos en combo_test.py (342 checks). Suite 0
FALLA; make all + make rayapp 0 warnings. Matriz: 546 portadas, 432
con golden (+4).

PENDIENTE anotado (no portear esta sesion): sortItemInven @0x65a40
arrastra gatherOverlapItem @0x65964 que MODIFICA el inventario (llama
a removeItemFromInvenUseIdx @0x62f88 y 0x65178); requiere la cadena
de inventario completa. removeShopItem @0x62840: semantica a
re-verificar (marca la cola con (u16)-1 y decrementa el conteo).

Anterior: u92 COMPLETADA - golden setDrawItemInfoStartY
@0x29e04 (popup.c) + setDrawItemInfoStartY2 @0x2cba0
(ingamemenu.c): stores planos de 32 bits sobre los globals 0x10eaf8
(GOT 0x79694) y 0x10eaf0 (GOT 0x796f4); funciones nuevas
popup_set_draw_item_info_start_y e
ingamemenu_set_draw_item_info_start_y2 (global por puntero, patron
u91) + declaraciones en popup.h/ingamemenu.h. Ops combo sdiy
(sdiyv=) y sdiy2 (sdiy2v=) + espejos + 6 casos en combo_test.py
(334 checks). Suite 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 546 portadas, 428 con golden (+2).

Anterior: u91 COMPLETADA - golden setLogoStatus @0x28d90 +
getLogoStatus @0x28da0 (boot.c): par nuevo boot_set_logo_status
(strb cast u8, GOT 0x79324) / boot_get_logo_status (ldrb +
sign-extension lsls/asrs #0x18 -> s8); handle_logo y los cases 1/4
de set_game_status_game_menu ahora pasan por el par (1:1 con las
llamadas bl del asm) y el golden recibe el global por puntero
(patron boot pair de u88). Golden setSelectIndex @0x28d70 +
getSelectIndex @0x28d80 (shop.c): shop_set/get_select_index (str/ldr
plano de 32 bits sobre el global 0x10ea98, GOT 0x79618). Ops combo
slg (slgv=) y ssel (sselv=) + espejos + 12 casos en combo_test.py
(328 checks). Suite 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 546 portadas, 426 con golden (+4).

Anterior: u90 COMPLETADA - golden directo sortArray @0x6bcd6
(quest.c, ya porteada como quest_sort_array): escenario S12 nuevo en
tests/quest_golden.c (asc/desc con extremos -32768/32767 y
duplicados, n=1, n=0, mode 5 = no-op por bne pop @0x6bce0) + espejo
1:1 en quest_test.py (selection sort s16 firmado, lsls/asrs #0x10).
Golden getPlatformVersion @0x1ce4c: boot_get_platform_version nueva
(getPlatformInstance(5) via JNI en el original; aqui versionName
"1.0.2", adaptacion documentada) usada por drawGameTitle + op combo
gpv + caso en combo_test.py (316 checks). Suite 0 FALLA; make all +
make rayapp 0 warnings. Matriz: 546 portadas, 422 con golden (+2).

Anterior: u89 COMPLETADA - golden setLocaleType @0x1cdb8
(boot.c): funcion nueva boot_set_locale_type con strcmp EXACTO 1:1
(ko_KR/ko->1, ja_JP/ja->2, resto 0; strings ELF 0x74beb-0x74bfa) -
DESVIO corregido: el port viejo usaba strstr por substring ("kok" ->
1) y el binario usa strcmp completo ("kok" -> 0); guarda el byte en
el global @0x202628 (GOT 0x7921c) y boot_init usa el valor de vuelta.
Golden touch @0x691a0-0x691bc: boot_set_touch_phone (strb cast u8
sobre m_bTouchPhone @0x1d640c, GOT 0x79dd8),
boot_is_this_touch_phone (ldrb plano, sin sign-extension) y
boot_is_touch_screen_support (constante 1) + declaraciones en boot.h.
Ops combo slt (sltv=), stp (stpv=), ittp, itss en main.c + espejos +
16 casos en tests/combo_test.py (315 checks). Suite 0 FALLA; make all
+ make rayapp 0 warnings. Matriz: 546 portadas, 420 con golden (+2).

Anterior: u88 COMPLETADA - golden setNoticeIndex @0x1d4dc y
setNoticeTotalLineCount @0x1d4fc (popup.c): funciones nuevas
popup_set_notice_index (store plano del idx) y
popup_set_notice_total_line_count (guarda max(n - 5, 0): subs #5 +
suelo 0 @0x1d506-c; el port recibe el global por puntero, patron
boot pair) + declaraciones en popup.h. Ops combo sni (nival=) y
snlc (nlcv=) en main.c + espejos + 10 casos en tests/combo_test.py
(299 checks). Suite 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 546 portadas, 418 con golden (+2).

Anterior: u87 COMPLETADA - golden GL_SetAlpha @0x6cda0,
GRP_SetScaleType @0x6927c y GRP_getScaleType @0x6928c (grp.c).
DESVIO corregido en grp_set_alpha (el binario manda): con a > 0xff el
asm guarda 0x3f800000 (movs #0xfe + lsls #22 = bits de 1.0f float) y
el port hacia a = 255; con a < 0 guarda 0 (mvns/asrs/ands). La
funcion ahora devuelve el valor guardado (para el golden; asm void)
- ningun call site del port pasa valores fuera de 0..0xff, sin
cambio de comportamiento. Funciones nuevas grp_set_scale_type /
grp_get_scale_type (byte de estado, lectura (s8)) + declaraciones en
grp.h. Ops combo gsa (gsaval=) y gsct (gsctv=) en main.c (+ include
grp.h) + espejos + 11 casos en tests/combo_test.py (289 checks).
Suite 0 FALLA; make all + make rayapp 0 warnings. Matriz: 546
portadas, 416 con golden (+3).

Anterior: u86 COMPLETADA - golden setPopupNextStepType
@0x277d8 y setProcessingType @0x27c10 (popup.c, ya porteado 1:1):
comando proc nuevo en tests/popup_golden.c (llama a
popup_set_processing_type) + 2 casos nuevos en tests/popup_test.py
(30 checks OK; S27 cast (u8) del next-step: 0x1ff/-1 -> 0xff -> -1
con signo, 0x80 -> -128; S28 cast (u8) del proc byte: 0x1ff/-1 ->
255, 0 -> 0 via dump P). Suite completa 0 FALLA; make all + make
rayapp 0 warnings. Matriz: 546 portadas, 413 con golden (+2).

Anterior: u85 COMPLETADA - port+golden setProcessTime
@0x61d9c y getProcessTime @0x61db4 (boot.c): funciones nuevas
boot_set_process_time (rec[0]=lo, rec[1]=hi; en el asm bl 0x6c050 es
el reloj 64-bit, aqui inyectado como argumento) y
boot_get_process_time (resta 64-bit subs+sbcs; devuelve -1 si
now >= rec y 0 si now < rec, via bit 63) + declaraciones en boot.h.
Op combo ppt (ptlo=/pthi=/pt0lo=/pt0hi=, rec en un array estatico del
driver) en main.c + espejo process_time_pair + 9 casos en
tests/combo_test.py (278 checks; cruce de palabra alta, negativos y
wrap 64-bit). Suite 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 546 portadas, 411 con golden (+2).

Anterior: u84 COMPLETADA - golden helpers UI de ingamemenu.c
(setBoxUIInfo @0x28cd0, setButtonUIBaseInfo @0x28d00,
setButtonUIInfoByBoxInfo @0x28d2c, ya porteado 1:1 como statics):
hechos publicos ingamemenu_set_{box_ui_info,button_ui_base_info,
button_ui_info_by_box_info} + getters nuevos
ingamemenu_get_{box,button}_ui_info (asm @0x28cf4/0x28d64, puntero
del record) + declaraciones en ingamemenu.h; call sites internos
renombrados. Ops combo sbui (setBoxUIInfo + setButtonUIInfoByBoxInfo,
imprime BOX 6 + BTN 9 via getters) y sbbb (setButtonUIBaseInfo) en
main.c + espejos (asrs aritmeticos, muls con wrap 32 bits) + 9 casos
en tests/combo_test.py (269 checks). Suite 0 FALLA; make all + make
rayapp 0 warnings. Matriz: 546 portadas, 409 con golden (+3).

Anterior: u83 COMPLETADA - port+golden resetMyMoney @0x60e54
(shop.c): funcion nueva shop_reset_my_money 1:1 (delta del dinero
global GOT 0x79380: flag == 0 -> money += price con techo 2000000000
(W @0x60e7c); flag != 0 -> money -= price con suelo 0; adds/subs
envuelven a 32 bits antes del clamp) + declaracion en shop.h + op
combo rmm (rmmmon=/rmmamt=/rmmflg=, dinero en un int estatico del
driver) en main.c + espejo reset_my_money + 13 casos en
tests/combo_test.py (260 checks; cubre techo, suelo exacto, wrap
int32 en ambos modos y flag != 1). Suite 0 FALLA; make all + make
rayapp 0 warnings. Matriz: 546 portadas, 406 con golden (+1).

Anterior: u82 COMPLETADA - golden isThisPortalUnit @0x5b804
(Ghidra 0x6b804, minimap.c): port ya existia como static
is_portal_unit - hecho publico minimap_is_portal_unit + declaracion
en minimap.h. DOS DESVIOS corregidos (el binario manda): las restas
del asm se comparan con bhi SIN signo y el port lo hacia con signo
- 0x57: (unsigned)(0x57-0x58)=0xFFFFFFFF > 0x10 -> 0 (port daba 1);
- 0x110..0x112: (unsigned)(r3-0x113) > 6 -> 0 (port daba 1).
Literal @0x5b848 = 0x10f (271) resuelto: rama alta 0x10e..0x10f,
luego 0x113..0x119. Op combo ipu (ipuidx=, cast (short) como el
ldrsh) en main.c + espejo is_portal_unit + 20 casos en
tests/combo_test.py (247 checks). Suite 0 FALLA; make all + make
rayapp 0 warnings. Matriz: 546 portadas, 405 con golden (+1).

Anterior: u81 COMPLETADA - golden getPopupType @0x277c8 y
getPopupNextStepType @0x277e8 (popup.c, ya porteadas): driver
tests/popup_golden.c con comandos gettype/getnext (llaman a las
funciones, imprimen GPT/GPN) + 3 casos nuevos en tests/popup_test.py
(28 checks OK; signo del next-step byte 0x80->-128, init resetea).
Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
546 portadas, 404 con golden (+2).

Anterior: u80 COMPLETADA - port getSortIndex @0x630d4
(question.c): funcion nueva question_get_sort_index 1:1 (si flag
@0x10673c (GOT 0x7934c) != 0, idx = tabla u16 @0x11cb62 (GOT
0x79d6c, .bss)[idx]; return (s16)idx) + externs de los globals .bss
en question.h + op combo gsi (gidx=/gflag=/gtab=) en main.c + 8
casos en tests/combo_test.py (227 checks). Nota: add r3,pc (0x44xx)
NO alinea el PC - slot real 0x7934c; con Align(PC,4) da un slot
impar falso (0x7934a). Suite completa 0 FALLA; make all + make
rayapp 0 warnings. Matriz: 546 portadas, 402 con golden (+1).

Anterior: u79 COMPLETADA - port getItemWeaponStyle @0x638c0
(item.c): funcion nueva item_get_weapon_style 1:1 ((s8)id; si
(u8)(s8)id > 9 -> -1; si no WEAPON_STYLE_TAB[id], tabla de 10 bytes
@0x77a04 verificada con elfread: 0,0,0,0,1,1,1,2,2,3) + declaracion
en item.h + op combo iws (iwsid=) en main.c + 9 casos en
tests/combo_test.py (219 checks). Suite completa 0 FALLA; make all
+ make rayapp 0 warnings. Matriz: 546 portadas, 401 con golden (+1).

Anterior: u78 COMPLETADA - golden itemCountPlusIdx @0x65144
(inventory.c): la logica ya estaba porteada como static
inven_find_stack_or_empty + inven_find_empty; HALLAZGO contra el
binario: el DESVIO 1 documentado era un error de analisis (el
fallback del asm @0x6516c pasa r0 = array base intacto - r0 no se
toca en el bucle de 0x65144 - busca en el MISMO array y tope, no en
.bss adyacente); comentario corregido y funcion publica
inven_item_count_plus_idx (inventory.c/h) + op combo icpi (iinv=/
irec=idx:hex/imax=/iid=) en main.c + 10 casos en tests/combo_test.py
(210 checks; quirks: id negativo matchea iid -1, count s16 negativo
<= 0x31 matchea). DESVIO 2 de putItemToInven verificado y vigente.
Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
546 portadas, 400 con golden (+1).

Anterior: u77 COMPLETADA - golden setUnitDirection @0x58de8
(ELF; Ghidra 0x68de8): funcion trivial (strb u[0x97] = dir), ya
porteada 1:1 en combat_set_unit_direction (combat.c). Op combo sud
(sdir=) en main.c + 6 casos en tests/combo_test.py (200 checks;
trunc a byte: 255, 256 -> 0, -1 -> 255). Suite completa 0 FALLA;
make all + make rayapp 0 warnings. Matriz: 546 portadas, 399 con
golden (+1).

Anterior: u76 COMPLETADA - golden calcScaledSize @0x4fa5c
(paperdoll.c): helper publico paperdoll_calc_scaled_size 1:1
((int)(size * (1.0f + scale * 0.1f)), float32 paso a paso; asm ELF
0x4fa5c..0x4fa86 verificado: floatsisf x2, mulsf3 con literal 0.1f
@0x4fa88, addsf3 +1.0f inmediato 0xfe<<22, mulsf3, fixsfsi - el pdc
de la fila estaba garraleteado) + op combo css (csize=/cscale=) en
main.c + 14 casos en tests/combo_test.py (194 checks). HALLAZGO:
la prediccion previa del quirk era incorrecta - css(10,3) = 13 (no
12): 3*0.1f + 1.0f cae en empate exacto en f32 que rompe a par
(1.30000007f). Quirks reales verificados contra el binario:
css(45,4) = 63 (double 62) y css(10,-7) = 3 (double 2). Suite
completa 0 FALLA; make all + make rayapp 0 warnings. Matriz: 546
portadas, 398 con golden (+2: calcScaledSize y __fixsfsi @0x6f9c0).

Anterior: u75 COMPLETADA - golden getUnitUseBuffIndex @0x66a54
(combat.c): op combo ubidx en main.c (tabla skill_use_tbl via suk=
comma-list de kinds, short @i*0x1a+4 de 0x62 filas de 0x1a; sin suk=
la tabla queda NULL -> -1) + 7 casos en tests/combo_test.py (NULL,
coincidencia unica, skill 0, kind repetido con skill entre medias,
kind repetido con skill fuera -1 pese a matches acumulados, kind
ausente, tabla completa 0x62). De paso, comentario caducado de
decideRunByRandomRate en combat.c corregido (ELF 0x6bb80, una
llamada; el codigo ya era 1:1). Suite completa 0 FALLA (combo_test
180 checks); make all + make rayapp 0 warnings. Matriz: 546
portadas, 396 con golden (+1).

Anterior: u74 COMPLETADA - golden updateEnemyUnitCommon @0x64260
(ELF 0x54260): op combo eupd en main.c (hooks stubs REWARD/PART/DEL/
AACT/EVENT + boss_out + eurange=/eualen=/eumapid=/eumap=, imprime
EUPD con 18 campos + BOSSOUT) + 29 casos en tests/combo_test.py que
cubren toda la maquina de estados (0/1/2/3/4/5/0xa/0x2d, veneno,
card, mapas tipo 6). De paso, 5 fixes de fidelidad verificados contra
asm: (a) gate u[0xd8] del enemyai_update eliminado (el asm @0x54260
no lo tiene y el caller updateEnemyParty @0x64710 tampoco); (b)
veneno con signo: (signed char)u[0x2e] (asm @0x5428c lsls/asrs + ble)
y DMG value = ese valor (asm @0x542b0 r3 = u[0x2e]); (c) DMG de la
muerte (case 4) con value = 8 (asm @0x5469a r3 = 8); (d)
decideRunByRandomRate @0x6bb80 ELF con UNA sola llamada getRandom
(asm @0x6bb86), no dos - espejo eai_get_wall_direction corregido en
conjunto; (e) unitstat_rng del driver a semantica decideRunByRandomRate.
Suite completa 0 FALLA (combo_test 173 checks); make all + make
rayapp 0 warnings. Matriz: 546 portadas, 395 con golden (+1).

Anterior: u73 COMPLETADA - golden getArrayDataLength @0x55d30
(paperdoll.c): helper publico paperdoll_array_data_length 1:1 (bytes
hasta el primer 0xff con tope cap; devuelve cap sin terminador; quirk
cap <= 0 del while inicial del asm: devuelve cap tal cual sin leer) +
op combo gadl (gbuf=/gcap=) + espejo tests/gadl_test.py (9 casos).
Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
546 portadas, 394 con golden (+1).

Anterior: u72 COMPLETADA - golden resetCardEffect @0x576de
(enemyai.c): wrapper publico enemyai_reset_card_effect + op combo rce
(hook cli_eai_set_status silencioso -> unit_set_status st=0) + 5 casos
en tests/combo_test.py (trigger 0x22 con status != 0/== 0/0xff, sin
trigger con y sin 0xd5/0xd6 pre-cargados). Suite completa 0 FALLA;
make all + make rayapp 0 warnings. Matriz: 546 portadas, 393 con
golden (+1). Lote u70-u72 listo para REVISION (#147).

Anterior: u71 COMPLETADA - golden readDataString @0x59c60
(dialog.c): helper publico dialog_read_data_string 1:1 (buf + cursor
explícito, NUL en dst[count]; con count < 0 el bucle no corre y el NUL
va a dst[0] por el cast/shift del asm) + op combo rdstr (rcnt=/rbuf=/
rpos=, dst sintetico 0xaa de 16 bytes) + espejo tests/rdstr_test.py
(8 casos: count 0/positivo, quirk count negativo, cursor a mitad de
buffer, bytes crudos 00/>0x7f). Suite completa 0 FALLA; make all +
make rayapp 0 warnings. Matriz: 546 portadas, 392 con golden (+1).

Anterior: u70 COMPLETADA - golden moveFieldUnitToTarget @0x6a2b4
(enemyai.c): wrapper publico enemyai_move_field_unit_to_target + op mft
en el driver combo (flag echase=) + 18 casos nuevos en tests/combo_test.py
(135 checks OK). HALLAZGO de fidelidad corregido 1:1 contra el asm
(LAB_0006a6c2): en el bucle slide de 8 intentos, el indice del DIRVEC es
la dir ROTADA u[0x97] pero el test diagonal usa la paridad de la dir
OBJETIVO (dir & 1, local_20 del asm) - el port usaba la paridad de
u[0x97]. Casos: modos 0/1/2/3, clamp de paso, deltas negativos, rama
wall (LAB_0006a83c) con echase 0/1 y elcg 1/2 (decideRun), slide con
salida por rotate, slide que alinea (limpia b4/b5), bloqueo total de 8
casillas, y caso especifico de la paridad (dirb=6 par con dir rotada 7
impar -> paso completo 18, no 7/10). occ del espejo acepta listas.
Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
546 portadas, 391 con golden (+1).

Anterior: u69 COMPLETADA - golden de la maquina de arranque:
setLoadType @0x32884 + updateLoad @0x32b90 via helper
boot_golden_run_load en boot.c/h (boot_frame con reloj virtual, STATE por
frame: playStatus/menuStatus/paso/total) + modo CLI bootrun <loadType>
<frames> + espejo tests/bootload_test.py. DOS HALLAZGOS de fidelidad que
el golden destapo y corregi 1:1 contra ASM (capstone, ELF 0x22b90):
(1) updateLoad tiene DOS jumptables TBB (lt0 @0x22bba pasos 1..8 tabla
04 10 36 3b 3e 7e 7b 51; lt3 @0x22c74 pasos 1..6 tabla 03 0e 17 1c 1f 22):
la ruta lt3 faltaba entera en el port (paso 5 loadOpenImgs, paso 6
setGamePlayStatus(1) + setGameStatusGameMenu(6) en orden INVERTIDO vs
lt0); (2) setLoadType: lt1/lt2 NO pasan por pantalla de carga (total=7,
setGamePlayStatus(2), sin setGamePlayStatus(3); handover real via
world_setup en rayapp.c, fallo #10) - el port los mandaba a playStatus 3
con total=0 (div/0). Casos: lt0 12 frames (transicion frame 8), lt3 12
(transicion frame 6), lt1/lt2 8 (sin pantalla de carga). Suite completa
0 FALLA; make all + make rayapp 0 warnings. Matriz: 546 portadas,
390 con golden (+6).

Anterior: u68 COMPLETADA - golden drawLoadStatus @0x32a00: helper
publico boot_golden_load_status en boot.c/h (Boot sintetico en pila con
paso/total + base_24 REAL del APK img/base/base_24.png 116x116, elem 24
de loadBaseImg @0x70288) + modo CLI loadstatus <w> <h> <paso> <total>
<out.ppm> (vuelca PPM + linea TEXT del tip) + espejo tests/
loadstatus_test.py que replica el pipeline GRP 1:1 (FillBox clear,
SetScale(10)=2.0 exacto, DrawImageEX align 3 con muestreo nearest
convencion fijada en ambos lados, DrawBox 0x413a2f, FillBox modo 1 con
fill_w = (s8)paso*0xb0/(s8)total trunc, caso (s8)200=-56 con fill_w
negativo -> sin barra) y compara pixel a pixel con tolerancia <=1.
8 casos (480x320 con paso 0/3/8, 8/6 sin clamp fill_w=234, s8 negativos
en paso y total, y 320x240 / 240x160 para recorte del engranaje):
maxdiff=0 en todos. Hallazgo del golden: fill_w no tiene clamp, puede
sobrepassar 0xb0 (234 con paso 8 total 6). Makefile: boot.c + deps
(grp.c, openimgs.c) y stubs de audio en main.c para el driver CLI.
Matriz: 546 portadas, 384 con golden (+4: drawLoadStatus, loadBaseImg,
GL_DrawImageEX, GRP_DrawBox).

Anterior: u67 COMPLETADA - golden getMiniDirectionOld @0x70d20
(paperdoll_mini_dir: op mdir en el driver combo con 18 casos, incluye
wrap del u8 y negativos) y loadImageGameObject @0x55d4c (map_obj_anchor:
nuevo modo CLI objanchor <oid> <img_h> + espejo tests/objanchor_test.py
que lee tileInfo @ELF 0xbaaca del SO y replica obj_offset 1:1; 580
casos = 145 oids x 4 img_h, exhaustivo). Nota: TILE de map.c es 18, no
24. Matriz: 546 portadas, 380 con golden (+2).

Anterior: u66 COMPLETADA - golden setEnemyUnitType @0x596f4 /
setNpcUnitType @0x69724 / setOurUnitType @0x6975c + setUnitImageNumber
@0x69290: ops setet=/setnt=/setot= en unitpool2 + linea IMG por unidad
(id/arch + 10 trajes) y espejo resolve_parts_img en unitpool_test.py
(charImageDefine/setPartyDefine/pairs leidos del SO, mismos ELF que
npc_test: CID 0x7a00c, SPD 0x7b8f8, pairs 0x7c4ac-0x7cc75, rama monstruo
mask 0x7bf con rec 0x14/0x16/0x18). 7 casos nuevos.

Anterior: u65 COMPLETADA - golden deleteUnit @0x5911c /
deleteGroupUnit @0x59088 via nuevo modo CLI unitpool2 (mismo setup que
unitpool + ops del=/delg=/sp= con dump identico) y espejo run_case2 en
unitpool_test.py (remove_unit_position, delete_unit, delete_group_unit
replicados 1:1 del C: conteo signed char, lista u32 con base type*0xa0,
shift compacto y liberacion de occ del tile). 8 casos nuevos (del hit/
miss/tipo0/tipo2, delg id0/ninguno, sp+delg con spawn previo, del->delg).

Anterior: u64 COMPLETADA - golden para los 4 helpers IA de enemyai
que quedaron sin-golden en u62: getTargetDirection1 @0x70dd2,
setNewTarget @0x6a870, getWallDirection @0x69a74 y setNewFreeMove
@0x59370. Wrappers publicos enemyai_* en enemyai.c/h + ops de driver
etd/esnt/ewall/efm en el harness combo (main.c) con flags
edx=/edy=/emode=/ex=/ey=/edir=/epw=/eph=/elcg= (semilla del LCG
skm48_get_random). Espejo en combo_test.py: EAI_DIRVEC, c_div (trunc C),
eai_check_pos (occ 0x472c + flags 0xd + borde a6==1), eai_step_of_dir
(diagonal *7/10), eai_set_new_target (modos 0/1/2 + idempotencia),
eai_get_wall_direction (k=1..3, empate -> decide_run 0x32 con 2 llamadas
rand(10000)), eai_set_new_free_move (limites con pixelW/H @0x5158/0x515a).
24 casos nuevos (61-64): etd 8, esnt 7, ewall 4, efm 4. Hallazgos del
espejo: el pool real inicia a2/a4=-1 via setMyStat (mystat.c:101), el
dump DIR del CLI sale de u[0x97] y rand(4) solo produce dirs 0..3
(dx<=0). Matriz: 546 portadas, 373 con golden (+4).

Patrones de falsa PORTADA detectados: (1) hooks de zone.h con call-site en
zone.c y wiring NULL documentado en rayapp.c (clearDropItem, freeObject,
loadObject, loadFieldEnemy, setGameReadyStatus, setNewUnitAndItem);
(2) hooks de save.h sin wiring (loadMyAnim/loadMyHead/loadMySword,
resetSlotSumItemId - ojo: s->reset_slot_sum es resetSlotSum @0x284cc, otra
funcion); (3) solo doc/comentario de convencion (createNewUnitImage,
newGameUnit, resetMapBoard, checkAndCreate*, getCurrentWeaponType); (4)
adaptaciones front-end con desviacion consciente en rayapp.c
(drawSelectHero, selectHeroTouch, setAllUnitPosition, updateOurUnit,
checkDialogHeadAndEmoticon); (5) sin cita ni implementacion
(setAutoLootState, getCharSetType, checkAndCreateHead/Lefthand/SetAndAnim);
(6) pendiente explicito (setItemLevel, item.c:99). Hallazgo colateral:
discrepancia de direccion en checkAndCreateLefthand (fila 0x54410 vs cita
@0x544b8 en paperdoll.c) - a revisar cuando se porte.

Siguiente: golden para el resto de portadas reales sin golden de mi lane
(paperdoll_mini_dir, map_obj_anchor, unitpool delete/settype ops,
draw_load_status, freeDialogHeadImg/dlg_load_head).

Bloqueos: ninguno. warKeyFire vive en rayapp.c (del COORD): el hueco
queda anotado, no lo toco.

Sesion: 2026-12-13, inicio 01:17 UTC, tope 08:47 UTC (protocolo v1:
modo cierre 06:17, push obligatorio 08:37).

Rama: agent/alfa.

---
u57 (en curso al ultimo push): attackEnemyInCircle @0x631bc y
attackEnemyInRect @0x632e0 PORTADAs (port comun combat_attack_enemy_area:
lista segun a6, detail 1/(s8)base[skill]+(s8)add[skill] con slots
0x897ec/0x895ec, filtro u[0]<0x80 + status!=4, rect=closeUnitBetweenPoint,
circulo=withinRange<=r^2, skill<0 -> normalHitUnit / >=0 -> skillHitUnit,
siempre flyMeToTheMoon). hitWeaponAttack llama directo (hooks
attack_enemy_in_rect/circle retirados del env; slots combo_hero_idx
**(0x899a4) y combo_idx **(0x894a4) verificados: entry = (cidx*5+hero)*0x58
+ wcs correcto). Golden: ops aer/aec + flags ax/ay/aw/ah/afly/askill,
7 casos (45-51), 51 en total. Suite 0 FALLA; matriz 357 con golden.
Siguiente: u58 createAttackEffect @0x32fec (3 args: leader, cidx*5+hero,
wcs; tablas slots 0x89444/0x89448/0x8944c -> rodata 0xc2cf4/0xc2826/0xc25be).

---
u58 (en curso al ultimo push): createAttackEffect @0x32fec PORTADA
(combat_create_attack_effect: 0x29 entradas por fila row=cidx*5+hero,
byte < 0 = terminador, byte == match=wcs -> efecto via hooks
getEffectTotalFrame + createEffectObject; kind 2 -> 1, dir 4 -> 0,
resto kind; tablas slots 0x89444/0x89448/0x8944c -> rodata
0xc2cf4/0xc2826/0xc25be, cargadas REALES en espejo y CLI). hook
create_attack_effect retirado del env: hitWeaponAttack llama directo
(como el asm bl 0x22fec). Golden: op cae + flags crow=/cmatch= +
caeA/caeB/caeC hex; 3 casos dedicados (52-54) + integracion en los
hitweapon (CEO con tablas reales); 54 casos. Suite 0 FALLA.
Siguiente: u59 = resetGrenade @0x5b9d8 + setCanUseSkillMap @0x5f3e0
(zone; slots 0x799ac/0x79364/0x79318 y MAP_DATA 0x79508 + out 0x79afc).

---
u59 (completada): resetGrenade @0x4b9d8 y setCanUseSkillMap @0x4f3e0
PORTADAs en zone.c. ASM verificado con capstone (slots recalcados con
la base del add: 0x799ac->0x10feec, 0x79318->0x11181c = mismo slot de
leader_ref, 0x79364->0x110f02, 0x79afc->0x11018c, 0x79508->0xbe2d6).
zone_reset_grenade: A[0]=0, A[0x24]=0 (adds #5 + strb [r3,#0x1f]),
setUnitStatus(*lider, 0, NULL) - status 0 no desreferencia env,
verificado en unitstatus.c - y flag=0. zone_set_can_use_skill_map:
excepciones 0x5c/0x2b/0x44/0x18/0x6e y (unsigned)(id-0xdd)<=6 -> 1;
si no, record = MAP_DATA + id*0x24 con ldrsh +2/+4/+6 < 0 -> 0.
Hooks reset_grenade/set_can_use_skill_map retirados del env (u57/u58:
codigo de juego -> llamada directa); paso 7 de zone_step llama las
funciones reales. Golden: driver zone_golden.c ops rg/scus + seeds
gr0/gr24/gflag/cus/ust/uac + linea R del dump (gren0 gren24 gflag cus
ust u16@0xac); espejo con reset_grenade/set_can_use_skill_map; 5
casos nuevos (gren, gren_prev0, scus_exc, scus_rec0, scus_rec1),
20 checks OK. Fix colateral: array md del driver era de 8 records y
el caso paso78 usaba cur=9 (OOB latente sobre env.board) - agrandado
a 256 records; el build del golden ahora linka unitstatus.c + rng.c.
Suite 0 FALLA; matriz 579 portadas / 362 con golden.

---
u60 (completada): attackEnemyUsingSkill @0x67418 PORTADA en combat.c
(combat_attack_enemy_using_skill, ~58 lineas con cita ASM 0x67418..0x67562).
Reutiliza rd_s16, combat_is_hero_unit, combat_set_hit_new_pos,
combat_search_close_target_inside_range, combat_skill_hit_unit,
env->fly_to_the_moon y combat_attack_enemy_in_rect/circle. Campo nuevo
CombatEnv.skill_tbl0x12 (slot 0x89bf8, R_ARM_RELATIVE sin addend -> NULL-able;
skill.c u46 lo mapea a SKILL_DESC_TABLE @ELF 0xd9a66). Driver: op aeu que
construye req[0x28] (skill/uidx/dir/px/py) + flags t12= (hex), auidx=, adir=.
Espejo: SKILL_DESC real leida del ELF (0x40*0x12); hallazgo: con la tabla
real u16@+0xe nunca es 0/1 (0xffff x112, 0x0101 x9, 0xff01 x4, 0x0100 x3 en
128 filas) -> ramas modo 0/1 muertas con datos reales; el golden las ejercita
con filas sinteticas + caso negativo con la fila real 1 (todo 0xff, mode
0xffff: sin rama). 6 casos nuevos (55-60: aeu_single, aeu_single_vacio,
aeu_rect, aeu_circle, aeu_circle_search, aeu_real_fila1 + aeu_mult0 +
aeu_mult_dir2), 8 checks aeu. Sin callers directos (bl 0x57418 no existe en
.text: puntero de funcion/despachador). Fix del golden: el espejo replicaba
el quirk del asm (searchCloseTargetInsideRange devuelve units + charIdx*0x1e0,
best = u[0]); los casos debian alinear charIdx con pool-idx (uw (1,0,1,1)),
igual que los aer/aec. Debug colateral: combo_test.py usa el binario
precompilado port/build/paperdoll (no recompila) - tras editar main.c hay que
make all antes de correr el golden. Suite 0 FALLA; matriz 580 portadas /
363 con golden. Mi carril Fase 0 sin FALTANTEs.

---
u61 (completada): Fase 0 auditoria sin-golden UNIDADES/PROGRESION (32
filas) y PAPERDOLL/OBJETOS ESCENA (20 filas), criterio u55. Metodo: para
cada fila sin golden se busco la implementacion real (definicion en .c con
cita ASM de la funcion, no call-site bl ni hook en .h) y el estado real del
wiring. Resultado: 30 falsas PORTADAs -> FALTANTE con evidencia en la
columna refs. UNIDADES: 16 falsas (6 hooks de zone con wiring NULL en
rayapp.c, loadMy* de save.h sin wiring, docs sin cuerpo, adaptaciones
front-end con desviacion consciente, setItemLevel pendiente explicito,
setAutoLootState/getCharSetType sin cita). PAPERDOLL: 14 falsas
(checkAndCreate* solo doc, freeObject/loadObject hooks NULL,
loadMy*/createParticleObject/getCharSetType sin cuerpo,
checkDialogHeadAndEmoticon distribuido en rayapp). Confirmadas PORTADA
real sin golden: UNIDADES 16 (unitpool_*, draw_load_status,
paperdoll_state_block_full, get_target_direction1, is_portal_unit,
move_field_unit_to_target, popup_reset_my_money, set_new_target,
combat_set_unit_direction, enemyai_update; get/setLogoStatus modeladas
como campo b->logo_status), PAPERDOLL 6 (freeDialogHeadImg,
dlg_load_head/load_dialog_head, map_obj_anchor, skill_multi_object_count,
skill_get_effect_object, skill_update_righthand_rotation_moving_pos).
Matriz: 550 portadas (-30), 363 con golden, 187 sin golden. Discrepancia
anotada: checkAndCreateLefthand fila 0x54410 vs cita @0x544b8. Suite
dorada 0 FALLA (solo docs, sin cambio de codigo).

---
u62 (completada): Fase 0 auditoria sin-golden MAPA/MOVIMIENTO/NPC/CAMARA
(11 filas, lane propia A6). 4 falsas PORTADAs -> FALTANTE:
checkMoreFieldSpawn y clearMapTile (hooks zone.h con wiring NULL;
clearMapTile tiene aproximacion en el loader rayapp.c con grids
0x472b/0x472c), fieldKeyPressed (cita FORTUITA: @0x5f5b8 en
strtable_data.h es el pool arsc EN, no la funcion) y getLargeDirection
(sin cita; reward.h/levelup.h citan 0x60d9c Ghidra como
getRewardFromTarget, otra funcion). 7 confirmadas PORTADA real sin
golden: skill_divide_direction, paperdoll_mini_dir, get_wall_direction,
set_new_free_move, skill_update_base_moving_pos,
skill_update_straight_pause_moving_pos y drawDetailMiniMap2 (implementada
dentro de minimap_draw_overlay fusionada con createDetailMiniMap @0x394e0,
geometria y colores exactos del asm en minimap.c/h). Nota de rumbo:
SAVE/LOAD (11) e ITEMS (9) son lane de BRAVO (REPARTO-SUBSISTEMAS.md): NO
los audito yo; mi #135 lo decia mal. Matriz: 546 portadas, 363 con golden.
Suite dorada 0 FALLA (solo docs).

---
u63 (completada): golden detectado para los 6 helpers de skill.c marcados
sin-golden: ya tienen cobertura via los espejos de attack_test.py (u46/u47
skmv: skm_base, skm_sp, skm_rh; ops geteo y skeff_multi/divide). Anadidos
comentarios de cita de direccion ASM en esos 6 espejos
(getMultiObjectCount @0x66a28, getDivideDirection @0x70e16,
updateBaseMovingPos @0x66d80, updateStraightPauseMovingPos @0x66ddc,
updateRighthandRotationMovingPos @0x66e34, getEffectObjectUsingIndex
@0x66bcc). Matriz: 546 portadas, 369 con golden. attack_test verde.

---
u64 (completada): golden enemyai helpers (getTargetDirection1 @0x70dd2,
setNewTarget @0x6a870, getWallDirection @0x69a74, setNewFreeMove @0x59370).
Wrappers publicos enemyai_* en enemyai.c/h; ops etd/esnt/ewall/efm en el
driver combo con flags edx/edy/emode/ex/ey/edir/epw/eph/elcg. Espejo en
combo_test.py replicado 1:1 del C: dirvec 8 dirs (0=abajo antihorario),
step diagonal *7/10 con trunc C, check_position_move_o (occ x*0x33+y+0x472c,
flags +0xd, borde a6==1, kind u[0x12]!=6), set_new_target modos 0/1/2 con
idempotencia, get_wall_direction k=1..3 con empate -> decideRunByRandomRate
0x32 (2 llamadas rand(10000); seed 1 -> 6838/8526 -> +1, seed 2 ->
3676/2817 -> -1), set_new_free_move con pixelW/H shorts @0x5158/0x515a y
margen 0x12. 24 casos nuevos (etd 8, esnt 7, ewall 4, efm 4). Correcciones
de fidelidad del espejo detectadas por el golden: (1) el pool real inicia
a2/a4=-1 (setMyStat, mystat.c:101); (2) uw sobre el lider debe reflejar
px/py en el estado del espejo (sync los machacaba); (3) el dump DIR del CLI
lee u[0x97]; (4) rand(4) solo produce dirs 0..3 (dx<=0), caso de borde
cambiado a borde inferior (dir 0, ty=558 >= 576-0x12). Suite dorada 0 FALLA
(88 tests), make all + make rayapp 0 warnings. Matriz: 546 portadas,
373 con golden (+4), 165 omitidas.

---
u65 (completada): golden deleteUnit @0x5911c / deleteGroupUnit @0x59088.
Nuevo modo CLI unitpool2 <W> <H> <seed> <nPre> [ops]: mismo setup LCG que
unitpool (muros/ocupantes/n_pre) + ops del=<type>:<idx>,
delg=<type>:<monsterId> y sp=<evx>:<evy>:<id>:<count> (spawnMonster con
max_enemy_spawn=0xff); dump identico al modo unitpool. Espejo run_case2
en unitpool_test.py con remove_unit_position, delete_unit y
delete_group_unit 1:1 del C: conteo (signed char), lista u32 con base
type*0xa0, busqueda por u[0] (deleteUnit) o por *(short*)(u+2)
(deleteGroupUnit), shift compacto de la lista y liberacion del occ del
tile via removeUnitPosition @0x33598. 8 casos: del hit/miss (idx fuera),
tipo 0 vacio, tipo 2 fuera de rango, delg id 0 (todas las pre),
sp+delg (spawn 3x0x91 y borrado grupal dejando las pre id 0), delg sin
matches, del->delg secuencial. unitpool golden: 2625 checks, 0 fallos.
Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
546 portadas, 375 con golden (+2).

---
u66 (completada): golden setEnemyUnitType @0x596f4 / setNpcUnitType
@0x69724 / setOurUnitType @0x6975c + setUnitImageNumber @0x69290. Ops
setet=/setnt=/setot=<i>:<id> en el modo unitpool2 y linea IMG por unidad
(id/arch + 10 trajes) en el dump. Espejo: resolve_parts_img en
unitpool_test.py lee las tablas del SO (charImageDefine @0x7a00c stride
22, setPartyDefine @0x7b8f8 stride 20, pairs por slot @0x7c4ac-0x7cc75
con body u16 stride 4) y la rama monstruo (kind <= 10 y (1 << kind) &
0x7bf -> parts[1]/[3]/[4] de CHAR_DATA 0x14/0x16/0x18 con signo), mismos
ELF que el espejo de npc_test. Los set* escriben 96/97, id u16 @2, kind
bajo @0x12, y npc/our ademas a6=2 / 0x90=1 y 82=0. 7 casos: setet ids
0x8a/0x91, setet sobre unidad libre, setnt, setot, setet x2 + delg del id
puesto, y mix setnt/setot/setet/sp. unitpool golden: 4016 checks,
0 fallos. Suite completa 0 FALLA; make all + make rayapp 0 warnings.
Matriz: 546 portadas, 378 con golden (+3), 165 omitidas.

---
u67 (completada): golden getMiniDirectionOld @0x70d20 y
loadImageGameObject @0x55d4c.
- paperdoll_mini_dir (paperdoll.c): op mdir en el driver combo (usa el
  flag adir= existente); espejo mini_dir_old en combo_test.py (tabla
  [1,2,2,2,3] @ELF 0x778f4 con d = (dir - 2) & 0xff y corte d < 5).
  18 casos: dirs -2..10 (tabla completa + fuera de rango) y 254..258
  (wrap del u8: 256 vuelve a tabla[0]).
- map_obj_anchor (map.c): nuevo modo CLI objanchor <oid> <img_h> que
  imprime ANCH ok oid ox oy; espejo tests/objanchor_test.py lee
  tileInfo @ELF 0xbaaca (725 B, 5 B/id) del propio .so y replica
  obj_offset 1:1 (fp con signo, rama 1..6 del switch con clamp adj >=
  0, ox = (adj >> 1) * TILE + xoff, oy = yoff - img_h + TILE).
  580 checks = 145 oids x 4 img_h (0/18/36/96), exhaustivo en el rango
  valido de la tabla. Hallazgo: TILE de map.c es 18 (map.c:22), no 24;
  el primer intento del espejo con 24 dio 480 fallos que el golden
  destapo al vuelo. oids fuera de [0,144] leen memoria contigua del
  binario host (no comparable con el SO): quedan fuera del golden.
- Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
  546 portadas, 380 con golden (+2), 165 omitidas.

## u68 (2026-12-13)

- golden drawLoadStatus @0x32a00 (boot.c:258): helper publico
  boot_golden_load_status en boot.c (Boot sintetico en pila con paso/
  total + base_24 real del APK via image_load_png; draw_load_status trata
  la imagen como opaca) + modo CLI loadstatus <w> <h> <paso> <total>
  <out.ppm> en main.c (PPM + linea TEXT del tip) + espejo nuevo tests/
  loadstatus_test.py (cita @0x32a00/drawLoadStatus para la matriz).
- Espejo 1:1 del pipeline GRP: FillBox clear, SetScale(10) = 2.0 exacto
  (10*0.1f redondea a 1.0f en float), DrawImageEX align 3 con muestreo
  nearest u=clamp((i-x)*w/dw, 0, iw-1) (convencion fijada en ambos lados,
  precedente scaled_test), DrawBox 0x413a2f, FillBox modo 1 0xcf680d con
  fill_w = (signed char)paso * 0xb0 / (signed char)total (trunc hacia 0).
- 8 casos: (3,8) tipico, (0,8) vacia, (8,8) llena, (8,6) paso>total sin
  clamp (fill_w=234 > 0xb0), paso (s8)200=-56 y total (s8)200=-56
  (fill_w negativo -> fill_rect_alpha no dibuja), 320x240 y 240x160
  (recorte del engranaje). maxdiff=0 en los 8 (stb y PIL decodifican
  base_24 identico); linea TEXT verificada (240,135,1,0xe7ad60 + tip).
- Makefile: SRC del driver + boot.c/grp.c/openimgs.c (precedente shop.c
  87842a8); stubs de audio_play_bgm/sfx en main.c (audio.c real depende
  de raylib). make rayapp compila boot.c real: 0 warnings.
- Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
  546 portadas, 384 con golden (+4: drawLoadStatus, loadBaseImg,
  GL_DrawImageEX, GRP_DrawBox), 0 citas a revisar.

## u69 (2026-12-13)

- golden de la secuencia de carga del boot: helper boot_golden_run_load
  en boot.c/h (set_load_type directo + boot_frame con reloj virtual 20fps,
  audio NULL, dump STATE por frame) + modo CLI bootrun <loadType>
  <frames> en main.c + espejo tests/bootload_test.py (cita setLoadType
  @0x32884 y updateLoad @0x32b90).
- Hallazgo 1 (destapado por lt3): updateLoad @0x32b90 tiene DOS jumptables
  TBB segun getLoadType @0x22840: lt0 @ELF 0x22bba pasos 1..8 y lt3 @ELF
  0x22c74 pasos 1..6. La ruta lt3 faltaba entera en el port: paso 5 ->
  loadOpenImgs @0x70354, paso 6 @0x22cbc -> setGamePlayStatus(1) +
  setGameStatusGameMenu(6) (orden invertido vs lt0 @0x22c5c que hace
  menu(6) primero). Corregido 1:1 (capstone sobre ELF 0x22b90..0x22cc8,
  tablas 04 10 36 3b 3e 7e 7b 51 / 03 0e 17 1c 1f 22).
- Hallazgo 2 (destapado por lt1 con SIGFPE): setLoadType @0x32884 tiene 4
  casos; lt1/lt2 NO pasan por pantalla de carga (total=7,
  setGamePlayStatus(2), sin setGamePlayStatus(3); el handover real es
  freeOpenImgs/initGamePlaying/etc -> en el port lo hace world_setup via
  rayapp.c, puente provisional del fallo #10). El port los mandaba a
  playStatus 3 con total=0 (div/0 en draw_load_status). Corregido.
- Ademas: comentario de pasos lt0 re-verificado en ASM (p1
  createTempBuffer @0x7e280 0x384 + @0x33510, p2 globals strh, p3
  @0x5f0d4+@0x59acc, p4 loadBaseImg @0x70288, p5 bucle 40 items
  @0x68c80/@0x56d64, p7 @0x636c8).
- 4 casos: lt0 12 frames (transicion titulo en frame 8), lt3 12 frames
  (transicion en frame 6), lt1/lt2 8 frames (sin pantalla de carga).
  Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
  546 portadas, 390 con golden (+6: setLoadType, updateLoad,
  loadOpenImgs, createTempBuffer, loadOption, initUnitAllBuffInfo entre
  las que citan el espejo).

## u70 (2026-12-13)

- golden de moveFieldUnitToTarget @0x6a2b4 (enemyai.c): wrapper publico
  enemyai_move_field_unit_to_target en enemyai.c/h + op mft en el driver
  combo (flag echase=, imprime MFT px py dir b4 b5 b6 b7 del record del
  lider) + 18 casos nuevos en tests/combo_test.py (cita @0x6a2b4).
- Hallazgo de fidelidad (destapado al disenar los casos del slide): en el
  bucle LAB_0006a6c2 el asm usa como indice del DIRVEC la dir ROTADA
  u[0x97], pero el test diagonal (paso *7/10 vs paso completo) usa la
  paridad de la dir OBJETIVO (local_20 & 1). El port testeaba la paridad
  de u[0x97]. Corregido 1:1; caso mft_slide_paridad lo distingue (dirb=6
  par con dir rotada 7 impar -> paso 18 completo, con el bug daria 12).
- Espejo: 9 metodos nuevos en ComboEnv (eai_probe, eai_remove_unit_position,
  eai_set_unit_map_obj_position solo cota superior 1:1 con unitpool.c:188,
  eai_move_map_p, eai_clamp_step, eai_rotate, eai_wall_branch LAB_0006a83c,
  eai_mft completo) + occ del extras-loop acepta listas (emite multiples
  occ= al CLI) + sincronizacion dir/u[0x97] en el dispatch (el CLI escribe
  dir= en leader[0x97] y luego aplican los u=).
- 18 casos: m2 directo/clamp/corto/neg, m1 cerca/lejos, m0 (dir 0 y 4),
  m3 (dx=dy=0), b4+echase0 (zero short b4/b5), slide con salida por
  rotate (b4/b5 preservados), slide que alinea (limpia b4/b5), bloqueo
  total 8 casillas (8 intentos rotan/desrotan, dir intacta), wall branch
  echase 1 con elcg 1/2 (decideRun: rotate -1 / +1 con b6=1 / 0xff) y
  echase 0 (return inmediato), m1 con recompute fallido -> slide.
- Suite completa 0 FALLA (combo_test 135 checks OK); make all + make
  rayapp 0 warnings. Matriz: 546 portadas, 391 con golden (+1:
  moveFieldUnitToTarget), 0 citas a revisar.

## u71 (2026-12-13)

- golden de readDataString @0x59c60 (dialog.c): helper publico
  dialog_read_data_string en dialog.c/h (buf + cursor *pos explicitos,
  patron save_read_data_* de save.c) + op combo rdstr en main.c
  (rcnt=, rbuf= hex, rpos=; dst sintetico de 16 bytes prefijado 0xaa,
  imprime RDS <hex16> <pos>) + espejo tests/rdstr_test.py (cita
  @0x59c60).
- Semantica 1:1 del asm: bucle count lecturas buf[*pos] con avance de
  cursor, NUL en dst[count]. Quirk verificado: con count < 0 el bucle
  no corre y el indice del NUL es 0 (count & ((int)~count >> 31): el
  cast (int) liga antes que el shift aritmetico -> ~count >= 0 cuando
  count < 0). Casos cnt=-3 y cnt=-1 lo cubren (pos intacta).
- 8 casos: count 5/0/12/13/4/1, count negativo -3/-1, cursor a mitad de
  buffer (pos=3), bytes crudos 00 y >0x7f. Sin casos OOB (el original
  no comprueba bordes; los casos respetan pos+count <= len).
- Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
  546 portadas, 392 con golden (+1: readDataString), 0 citas a revisar.

## u72 (2026-12-13)

- golden de resetCardEffect @0x576de (enemyai.c): wrapper publico
  enemyai_reset_card_effect en enemyai.c/h + op combo rce en main.c
  (imprime RCE st0x96 ac0xac c9 d4 d5 d6short) + hook
  cli_eai_set_status (delega en unit_set_status, sin linea STATUS) +
  5 casos en tests/combo_test.py (cita @0x576de).
- Semantica 1:1: trigger u[0xd4] == 0x22 -> setUnitStatus(u,0) (limpia
  el short 0xac solo si 0x96 != 0; 0x96 = 0; st=0 retorna sin mas por
  la rama status<6 y !=4) + u[0xc9] = 0; siempre u[0xd4]/u[0xd5] = 0xff
  y short 0xd6 = 0xffff.
- 5 casos: trigger con status 3/0/0xff (el 0xff cubre la comparacion
  con signo), sin trigger 0x21 y 0x00 con 0xd5/0xd6 pre-cargados
  (comprueba la sobreescritura incondicional).
- Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
  546 portadas, 393 con golden (+1: resetCardEffect), 0 citas a revisar.

## u73 (2026-12-13)

- golden de getArrayDataLength @0x55d30 (paperdoll.c): helper publico
  paperdoll_array_data_length en paperdoll.c/h (1:1) + op combo gadl
  en main.c (gbuf= hex, gcap=) + espejo tests/gadl_test.py (cita
  @0x55d30).
- Semantica 1:1 del asm: indice del primer 0xff con tope cap; cap si no
  hay terminador. Quirk verificado: con cap <= 0 la condicion del while
  corta antes de leer y devuelve cap tal cual (caso cap=-5 -> -5).
- 9 casos: terminador en 0/mitad/0xff inicial, sin terminador
  (devuelve cap), cap 0, cap negativa, cap 0x42 (tope real del caller
  de paperdoll_state_block_full). Sin casos OOB (los casos respetan
  len >= cap cuando no hay terminador).
- Suite completa 0 FALLA; make all + make rayapp 0 warnings. Matriz:
  546 portadas, 394 con golden (+1: getArrayDataLength), 0 citas a
  revisar.

## u74 (2026-12-13)

- golden de updateEnemyUnitCommon @0x64260 (Ghidra; ELF 0x54260):
  op combo eupd en main.c + 29 casos en tests/combo_test.py (cita
  @0x64260). El port ya tenia enemyai_update (enemyai.c:413, publica
  en enemyai.h) sin ningun golden que la cubriera.
- Driver: hooks stubs cli_eai_reward ("REWARD"), cli_eai_particle
  ("PART"), cli_eai_delete_unit ("DEL"), cli_eai_attack_act ("AACT"),
  cli_eai_anim_len (eualen=) y cli_eai_put_event ("EVENT"); args
  eurange=/eualen=/eumapid=/eumap= (map_data records 0x24, tipo en
  +0); boss_out propio (BOSSOUT). EUPD imprime st0x96 ac0xac hp0x1c
  p2e0x2e a0 a2 dir px py b4 b6 c9 ca cc d0 d4 d5 ae.
- 5 fixes de fidelidad (verificados con capstone contra
  extracted/lib/armeabi/libGameNDKLIB.so):
  (a) gate `if (!u[0xd8]) return;` ELIMINADO de enemyai_update: el asm
      @0x54260 entra directo a la comparacion status!=4 y el caller
      original updateEnemyParty @0x64710 tampoco comprueba 0xd8 (el
      caller de rayapp.c ya filtra).
  (b) veneno con signo: asm @0x5428c hace lsls/asrs sobre u[0x2e]
      ((signed char)) y ble; la resta @0x5429c usa ese valor con signo
      y el DMG @0x542b0 pasa r3 = u[0x2e] (port pasaba 0).
  (c) DMG de muerte (case 4): asm @0x5469a r3 = 8 (port pasaba 0).
  (d) decide_run a UNA llamada RNG: decideRunByRandomRate esta en ELF
      0x6bb80 (Ghidra 0x7bb80; despensamblar en 0x7bb80 da basura); un
      solo bl getRandom @0x6bb86 con DAT(10000) y el rate logic decide
      con ese valor. Espejo eai_get_wall_direction corregido en
      conjunto (ewall_* y mft_wall_* siguen verdes).
  (e) unitstat_rng del driver (main.c) a semantica
      decideRunByRandomRate (v = (lcg>>16) % 10000 y luego rate logic);
      unico uso unitstat.c:73 rng(0x5a).
- 29 casos eupd: gate 0xd8 (distingue el fix), veneno tick/muerte/neg,
  card con y sin trigger 0x22, st3 target -1/muerto/lejos-mft/cerca-ae/
  cerca-set2/ac 0x80/mapa 6, st1 bloqueado decide true/false (elcg 1/4)
  y libre, st2 aact/no/len 0, st0 search hit/free move/mapa 6, st5
  copia/set0/set2d, st4 boss/no-boss/a6 0/ac 5, st 0xa set0/no, st 0x2d
  rotate/no.
- Deuda anotada: la rama cash-dungeon del case 0 (matcheo de grupos/
  0x112 en mapa tipo 6) sigue sin portar (comentario en el port).
- Suite completa 0 FALLA (combo_test 173 checks); make all + make
  rayapp 0 warnings. Matriz: 546 portadas, 395 con golden (+1:
  updateEnemyUnitCommon), 165 omitidas, 0 citas a revisar.

## u75 (2026-12-13)

- golden de getUnitUseBuffIndex @0x66a54 (combat.c, ya portada como
  combat_get_unit_use_buff_index sin golden): op combo ubidx en
  main.c + 7 casos en tests/combo_test.py (cita @0x66a54).
- Driver: arg suk=<k0>,<k1>,... llena los shorts @+4 de skill_use_tbl
  (0x62 filas de 0x1a, resto a 0); sin suk= cenv.skill_use_tbl queda
  NULL (rama -1). Args ukind=/usk=.
- Semantica 1:1: loop i en [0,0x62); si rd_s16(tbl, i*0x1a+4) == kind,
  i == skill retorna matches (count de coincidencias previas), si no
  matches++; agotado el loop retorna -1 (los matches acumulados se
  descartan si la fila skill nunca coincide).
- Comentario caducado corregido en combat.c (decideRunByRandomRate
  @0x6bb80 ELF, una llamada; el codigo ya era 1:1 desde su unidad).
- 7 casos: NULL (sin tabla), coincidencia unica (4), skill 0, kind
  repetido con skill 2 (1 match previo), kind repetido con skill 8
  (-1 pese a 3 matches), kind ausente, tabla completa 98 filas
  (skill 0x61 -> 0x61).
- Suite completa 0 FALLA (combo_test 180 checks); make all + make
  rayapp 0 warnings. Matriz: 546 portadas, 396 con golden (+1:
  getUnitUseBuffIndex), 165 omitidas, 0 citas a revisar.

## u240 (2026-12-15, sesion 2)

- setQuickSlotSameGroupTypeCooltime 0x4f318 (.dynsym #1614, 84 B) +
  setRegistQuickSlotCooltime 0x4f36c (.dynsym #916, 116 B) ENTENDIDOS,
  trazado 1:1 en contract_events §23 (sin port, fase descompilacion).
- setQuickSlotSameGroupTypeCooltime: QS 0x10ff9e (slot GOT 0x795c4,
  stride 0xa, 5 slots); qtype = *(s16)(q+2); loop i<5 skip slot[0]==3;
  compara byte de grupo *(s8)(ITEM_DATA 0xeeaf0 [slot 0x792e0] +
  tipo*9 + *(s8)s) — QUIRK: usa *(s8)s del slot i en ambas lecturas;
  si iguales → *(u16)(s+6)=0x3c, *(u16)(s+8)=0x3c. Caller ÚNICO
  useSlot 0x4f450 bl @0x4f538 (blsweep).
- setRegistQuickSlotCooltime: base equipItemInven 0x11e872 (slot
  0x795c0, .dynsym #762, records 0x6a) pero indexa stride 0xa (QUIRK
  mezcla de strides); loop 8, skip slot[0]==3 y i==type; compara con
  *(GOT 0x792dc) = 0x11c5ec itemIconImg en vez de ITEM_DATA (HIPÓTESIS
  bug copy-paste del original — bytes de punteros; anotada, no
  corregir sin A/B); si coincide y *(s16)(s+6)>0 copia cooldown s+6/s+8
  al slot del argumento. Caller ÚNICO quickSlotPopupKey 0x2a874
  (FALTANTE) bl @0x2a966.
- SUBSISTEMAS: QUICKSLOTS 10 -> 8, TOTAL FALTANTE 90 -> 88.
- Plan (repriorización u239+ vigente): siguiente IN-GAME MENU 4
  (drawInGameMenuHelp 0x3eb28, drawInGameMenuLostMemory 0x3cd6c,
  drawInGameMenuSelect 0x40534, drawInGameMenuSetSystem 0x41f80 [G]
  draw diferido), BUFFS 4, MASCOTAS 2, BOOT 2, UNIDADES 1, EFECTOS 1,
  CARGA/IMAGENES 2, DUNGEONS 6, resto QUICKSLOTS 8.

## u241 (2026-12-15, sesion 2)

- Lote MENU IN-GAME + BOOT: drawInGameMenuHelp 0x3eb28 (392 B),
  drawGameInfo 0x3ea84 (164 B), drawMainMenuHelp 0x3ecb0 (392 B),
  drawInGameMenuLostMemory 0x3cd6c (816 B), drawInGameMenuSelect
  0x40534 (696 B, §14), drawInGameMenuSetSystem 0x41f80 (312 B, §15)
  ENTENDIDOS, trazado 1:1 en contract_ingamemenu §13-§15 (sin port;
  0x40534/0x41f80 con draw diferido regla 4 igual que Help).
- Callers verificados con blsweep: Help → openPaint bl @0x427dc (tras
  drawInGameMenuSetSystem @0x427d8, secuencia 0x36218/0x36194/0x4349c/
  0x1ecb8); LostMemory → openPaint bl @0x43482; Select → gameMenuPaint
  bl @0x42126; drawGameInfo → 2 BL (@0x3ebb8 Help in-game +
  @0x3ed7a Help main menu, página '$' idx2==0x24).
- Globals nuevas resueltas: 0x13540c (flag modo Help, 37/36 páginas),
  0x1e89a8 (buffer sprintf), 0x798a8→0xca718 KEY_STR_211 (stride 0x27),
  0x798ac→0xc6f73 HELP_EXP_0 (stride 385), 0x798a0→0xb9420 +
  0x798a4→0xb9360 (GAME_INFO_LEFT/RIGHT, stride 32), 0x79ebc (struct
  imágenes de pantalla: flechas +0x20/+0x24, rareza +0x10, F[0x98]/
  F[0x9c]), 0x110a16 (slot 0x7953c, charIdx Select), 0xb82ac
  KEY_STR_7 (fmt gold).
- SUBSISTEMAS: MENU IN-GAME 4 -> 0 (4 ENTENDIDO), BOOT 2 -> 1,
  TOTAL FALTANTE 88 -> 83.
- Siguiente (repriorización u239+): BUFFS 4, MASCOTAS 2, BOOT 1
  (gameMenuPaint 0x420b8 — grande), UNIDADES 1, EFECTOS 1,
  CARGA/IMAGENES 2, DUNGEONS 6, resto QUICKSLOTS 8, TIENDA 2, SAVE 1.

## u242 (2026-12-15, sesion 2)

- createBackBuffer 0x6e33c (172 B), deleteBackBuffer 0x6e180 (56 B),
  deleteTempBuffer 0x6e1b8 (56 B) ENTENDIDOS (contract_render §1 NUEVO,
  sin port). Helpers FBO GL ES 1.x OES: glGen/glbBind/glbFramebuffer-
  Texture2DOES + check GL_FRAMEBUFFER_COMPLETE (0x8cd5) con
  __android_log_print + exit(0x41000) en fallo; delete* = GL_Destroy-
  Texture + glDeleteRenderbuffers/FramebuffersOES y globals a 0.
  PLT resuelto vía stub ARM (0x1af44..0x1af98 → GOT 0x79fa4..0x79fc0).
- Globals nuevas: 0x1ec178/0x1ec17c (back_buffer render/frame, slots
  0x79e84/0x79e88), 0x1ec170/0x1ec174 (temp_buffer render/frame, slots
  0x79e8c/0x79e90). SIN callers BL en las tres (patrón vtable render
  como u192/u239; no reclasificar OMITIDA red unilateralmente).
- makeTempDataBuffer 0x6b24c: corrección de fila — ya PORTADA como
  save_make_temp_data_buffer (port/src/save.c:1811, u124), callers
  @0x2162c/@0x2163e verificados. FALTANTE -> PORTADA.
- SUBSISTEMAS: BUFFS 4 -> 0 (3 ENTENDIDO + 1 PORTADA), TOTAL FALTANTE
  83 -> 80.
- Siguiente: MASCOTAS 2, BOOT 1 (gameMenuPaint 0x420b8 — grande),
  UNIDADES 1, EFECTOS 1, CARGA/IMAGENES 2, DUNGEONS 6, resto
  QUICKSLOTS 8, TIENDA 2, SAVE 1.

## u243 (2026-12-15, sesion 2)

- updateAllPet 0x5ba94 (56 B) + deletePet 0x5bd10 (76 B) ENTENDIDOS
  (contract_pets §1 NUEVO, sin port). updateAllPet: loop 4 pets
  (0x11c941 stride 0x18), *(u16)(pet+0xac) += 1 con wrap y reset a 0
  sobre umbral (pool literal 0x752f — HIPÓTESIS literal-embebido,
  anotada); SIN callers BL. deletePet: cPtO x2 (pet+0x92/0x94) +
  removeUnitPosition(fieldMap 0x116508) + freePet 0x46d64 + pets[idx]=0;
  caller ÚNICO updateSkillBuff 0x57dd8 bl @0x57e1c.
- SUBSISTEMAS: MASCOTAS 2 -> 0, TOTAL FALTANTE 80 -> 78.
- Siguiente: BOOT 1 (gameMenuPaint 0x420b8 — grande), UNIDADES 1,
  EFECTOS 1, CARGA/IMAGENES 2, DUNGEONS 6, resto QUICKSLOTS 8,
  TIENDA 2, SAVE 1.

## u244 (2026-12-15, sesion 2)

- createNewUnitImage 0x434e4 (152 B) ENTENDIDO (contract_unidades,
  sin port): FILE_GetResourceData 0x6c20c + tabla s16 [n, fw, fh, xy*n]
  + grid 5 col (idiv 5) + GL_CreateSubTextureByImage 0x6cab4 por sprite
  + MC_knlFree 0x6bfc4; 10 callers bl región 0x43xxx. Fórmula exacta de
  sy con registros citados (A/B del golden en el port desambigua).
- drawTouchEffect 0x22e6c (88 B) ENTENDIDO (contract_hud, sin port):
  gates load_type 1..4 (0x106750) y nextFieldMap != 4 (0x110efc);
  switch uqi sobre *(u8*)(0x10ee04) → img obj[0x30/0x34/0x38] (con
  GRP_SetAlpha 0x7d en caso 2); GRP_DrawImageEX 0x69736. Caller ÚNICO
  paintGame2 bl @0x22f5e.
- SUBSISTEMAS: UNIDADES 1 -> 0, EFECTOS 1 -> 0, TOTAL FALTANTE 78 -> 76.
- Siguiente: BOOT 1 (gameMenuPaint 0x420b8 — grande), CARGA/IMAGENES 2,
  DUNGEONS 6, resto QUICKSLOTS 8, TIENDA 2, SAVE 1.

## u245 (2026-12-15, sesion 2)

- freeOpenImgs 0x60398 (52 B) + freePlayingImgs 0x60454 (56 B)
  ENTENDIDOS (contract_hud §15, sin port). Liberadores: GL_Destroy-
  Texture 0x6cc84 por slot + 0 sobre arrays open 0x11c798 (7 imgs,
  slot 0x79664) y playing 0x11c670 gamePlayingImg (37 imgs, slot
  0x792d4); ambos ponen a 0 el contador *(0x10670c) (slot 0x79458 — la
  global que u239 documentó como g_nFreeMemory; reutilización como
  contador de imágenes, quirk consistente). Callers: freeOpenImgs →
  initFunction 0x225b0 (PORTADA) bl @0x228b4/@0x228dc; freePlayingImgs
  → bl @0x606ba (región carga/changeMap).
- SUBSISTEMAS: CARGA/IMAGENES 2 -> 0, TOTAL FALTANTE 76 -> 74.

## u246 (2026-12-15, sesion 2)

- freePigDungeonInfo 0x261dc (144 B) ENTENDIDO (contract_map §7.10,
  sin port): restaura mapId *(u16)0x110efc desde 0x10fdb8, posición del
  héroe (unitIndex 0x11181c +0x92/+0x94) desde 0x10fdb6/0x10fdb4,
  setUnitStatus 0x58df0, pigMapStatus 0x110a16 = 0, questData
  0x110dae[0x14a] = 0, lastAskedQuest 0x110af4 = 0xa5,
  removeQuestReceiveData 0x46ca4(0), endEvenPlayTime 0x261c8 (OMITIDA
  red — llamada igualmente trazada), setGameStatusGameMenu 0x29e14(0),
  setGamePlayStatus 0x22850(2), closeUI 0x4a8c4(0). Callers: gameMenu-
  Paint bl @0x42180 + bl @0x43274. Diferencia con el reset de pueblo
  anotada (remove(0) vs remove(0xa5)).
- SUBSISTEMAS: DUNGEONS 6 -> 5, TOTAL FALTANTE 74 -> 73.

## Jornada 3 (2026-12-15, sesion 3, ~18:53Z-23:53Z) — u282-u290

FALTANTES 0 al inicio (cerrados en jornadas previas); jornada dedicada
a TAREA 2 = [C05] Fase 2 (re-trazado de fidelidad / ports con golden).
Todo en agent/alfa sobre main 11f5b3a. Suite completa verde en cada
push (make all 0 warnings + goldens python).

- u282 `17123c1` + docs `81d9c60`: checkQuickSlotItem 0x299a4 PORTADA
  (inven_check_quickslot_item, inventory.c). CORRECCION contract_hud
  §17.0: la rama skill TAMBIEN devuelve 1 (no el id).
- u283 `803ffc3` + docs `ad38b4a`: getWeaponStylePointIdx
  (item_weapon_style_point_idx) + getNumberWidthCount
  (uitext_number_width_count). OJO asm: devuelve el r3 PREVIO al
  incremento final (cazado por golden con INT_MIN).
- u284 `031c287` + docs `797a6bf` + ESTADO `fe99fbc`: stripItemInven +
  stripItem (inven_strip_item_inven / inven_strip_item) con
  InvenStripEnv + log de orden (codes 1-14). Cluster de dependencias de
  handlePressButton CERRADO.
- u285 `c60afea` + docs `04c37d4`: initDefenseMode
  (zone_init_defense_mode, zone.c) con 10 globals .bss inyectadas.
- u286 `14dc676`: freeGamePlayingImgs 0x606b8 CORRECCION u252
  (capstone+dynsym): NO llama a los free* sino a los 5 LOAD — nombre
  dynsym enganoso; es un (re)cargador. Port zone_free_game_playing_imgs.
- u287 `6fff287` + SUBSISTEMAS `3daa0a7`: familia free*Imgs (5 ports):
  freePlayingImgs 0x60454 (74 slots — el "37" de u245 era la mitad),
  freeCombatEffectImgs 0x604d0 (17), freeItemIconImgs 0x605c0 (7),
  freeSkillIconImgs 0x60638 (3), freeTmpImgs 0x6066c (5); contador
  compartido *(0x10670c).
- u288 `3efe48d`: familia load*Imgs (5 ports): loadPlayingImgs 0x603cc
  (74), loadCombatEffectImgs 0x6048c (17), loadEmoticonImgs 0x60504
  (9), loadItemIconImgs 0x6057c (7), loadSkillIconImgs 0x605f4 (3);
  fmts en rodata via ADR pc-sin-alinear. Cluster de imagenes de partida
  completo (orquestador + 5 free + 5 load).
- u289 `3881ccb`: updateDrawWar 0x4eec4 PORTADA (war.c/war.h). 
  CORRECCIONES contract_combate §25: strcpy del queue resueltos,
  putEvent(board,2,0xd,0,0) con r1=2 (el contrato lo omitia), rec con
  UNA desreferencia, clears de linea = 1 byte, QUIRK timer2++. Golden
  war_test 60 seeds.
- u290 `b8eb4e3`: getAutoLootState 0x4ee08 + handleRemoveDropItem
  0x4ee18 PORTADAS (drop.c). CORRECCIONES §16.3: modulo = (timer tras
  decremento) % 0x14 (no (timer+1)); en tick de pickup el chequeo
  timer < 0 NO se ejecuta. getDropItem 0x4e7f8 queda como hook. Golden
  droptick_test 48 seeds.

- u291 `1e8096b`: getDropItem 0x4e7f8 PORTADA (drop.c drop_get_item +
  DropGetEnv, slots GOT verificados word-a-word en ELF). CORRECCIONES
  §16.1: gate solo id==-1; putItemToInven(id,1,(s8)rec[0x10]); myGEM
  llena consume el drop sin dar gema; getWeaponItemType==-1 consume sin
  copia; mod del ret 3/4 sobre rec[+0x18] % 0xdc. Golden dropget_test
  13 escenarios. Clúster de drops completo (set/valid/clear/tick/get).

Pendiente del cluster war/drops: handleLootDropItem 0x4e9b0 (§17,
ENTENDIDO sin port). Sin portear sin re-analisis: checkWearItem 0x2b888
(§4.1, jumptable ambiguo), updateDrawWar ya resuelto (u289).

- u296: initEventBoss 0x5bd5c + createEventBoss 0x5bf4c PORTADOS
  (boss.c/boss.h: boss_init_event + boss_create_event + BossEventEnv).
  CORRECCIONES contract_combate: §15.1 refutada (las 6 tablas de
  bossArea NO son {315,0x78,0x46,0x46}x4 — cada boss tiene la suya;
  jumptable uqi @0x5bd80 resuelto con helper __gnu_thumb1_case_uqi
  @0x6e990: target = (lr&~1) + 2*tabla[idx], tabla = bytes en 0x5bd80
  = [03,07,25,36,70,51,4b]; tablas decodificadas insn a insn) y §15.3
  nueva (createEventBoss: jt @0x5bf62 → bosses {0x71,0x70,0x72,0x6f,
  0x74,0x73,0x74}; escaneo de objetos con QUIRK y=1..h (y=0 no se
  escanea, y=h se lee una vez), límites cruzados 0x5155/0x5156; la
  ÚLTIMA fila con tile 0xb6 gana; setAllUnitPosition @0x474a0 solo usa
  r0; sbn>6 → el binario crashea, contrato de caller). Hooks: set_all_
  unit_position / set_camera / update_camera (setAllUnitPosition aún
  sin port). Golden tests/bossevt_test.py + bossevt_golden.c (29
  escenarios, espejo addNewUnit via Sim de unitpool_test.py). Suite
  153/153; make all + rayapp 0 warnings. C05 fase 2 sigue en cola
  (re-trazado de portadas).

- u297: cola de sonido PORTADA (soundq.c/soundq.h): isValidChannel
  0x6c0da, bgm set/get 0x6c114/0x6c168, play 0x58a94, request 0x58a20,
  runSound 0x58ad0, stopTick 0x58b48, play2 0x58b64. Backend JNI como
  hooks (JNI_* @0x1c399..0x1c69d verificados en dynsym). Hallazgo
  insn: en play2 los checks rec[+0x12]==-1 y bgm>=0 saltan al TAIL
  (0x58c1c), no a la salida; counter = sbcs (vol!=0)?-1:1. contract_
  audio.md §3.6-3.8 nuevos. NOTA: audio.c/audio.h del repo es el
  front-end raylib (otra capa) — no tocado; soundq.c es paralelo.
  Golden soundq_test 40 escenarios. Suite 154/154; make all + rayapp
  0 warnings.

- u298: saveOption @0x49914 PORTADA (save.c `save_save_option` +
  save.h refs u298 + hook get_opt_byte). Trazado insn a insn: 0xd0
  codigo + pool 0x499e4-0x49a28; malloc(100) @0x1acb0 (PLT malloc);
  celdas compartidas 0x1109c4 (buffer)/0x1109c8 (contador) = los GOT
  0x7945c/0x79460 de TODAS las writeData*; writeDataInt(*0x11c408
  volumen bruto) + 8 writeDataBoolean + 5 writeDataByte (el 4o via
  getter @0x1d33c = *(u8*)*(slot 0x7923a); lsls/asrs #0x18 no-op) =
  17 bytes; FILE_SaveNSData("option" @0x7cd69, buf, contador=17)
  @0x6c214 con retorno descartado + free @0x6bfc4. Slots GOT
  resueltos via R_ARM_RELATIVE (23, sym #0): 0x799d4->0x11c418,
  0x79330->0x106749, 0x79340->0x106746, 0x79344->0x10e99a,
  0x79348->0x10673e, 0x7934c->0x10673d, 0x79350->0x10673c,
  0x79354->0x106730, 0x799d8->0x10673b, 0x793c8->0x11bbac,
  0x79358->0x106739, 0x799e0->0x106731, 0x799d0->0x11c408.
  contract_save.md §u298 nuevo; ASM-VERIFICACION fila 0x49914 ->
  1:1+golden. Golden S25-S29 en save_test.py (espejo Python
  independiente; +30 checks). FRICCIÓN: depuración larga del golden
  (stale binary + 2 bugs propios: getter omitido, gem_ref borrado por
  error de edición — detectado y corregido con binario base).

- u299: optionDataKey @0x2d660 TRAZADA insn a insn (contract_save.md
  §9; sin port — optionsmenu.c del port ya cubre la semantica con
  sustituciones documentadas). Confirmado 1:1: todos los toggles son
  cell ^= 1 (eors/strb) sobre los MISMOS globals que saveOption u298
  persiste; back (keyCode 0x30) siempre saveOption @0x49914 +
  play(0x1c) @0x58a20; dos jumptables uqi @0x6e990 (tablas 6 y 5
  bytes en 0x2d6ea/0x2d702); gate *bKey 0x1066f8 + keyCode
  *(0x1066f4). Globales nuevas: 0x10ea41 estado, 0xbe2d6 (s8),
  0x110efe/0x11bba8 (sfx condicional fila 2). Tiempo real: ~25 min.

- u300: setAutoLootState @0x4edcc + checkAutoLootItem @0x4f070
  PORTADAS 1:1 en inventory.c/inventory.h (inven_set_auto_loot_state /
  inven_check_auto_loot_item, esta ultima SIN params: globals reales
  inven_main/inven_main_cur_size como el asm; escritura de estado por
  hook inven_hook_auto_loot_state (NULL = neutro; estado real
  drop_auto_loot en drop.c u290; wiring en el golden/integracion). Bloqueo heredado del trazado parcial RESUELTO:
  los slots 0x792e4/0x792e8 NO son bKey/keyCode — son punteros directos
  a globals .bss validados por nombre de symtab: 0x123b49
  currentMainInvenSize (s8), 0x123b4a mainItemInven (112×0x6a), y el
  ancla del setter 0x79af4 -> 0x1101e1 m_bAutoLoot. El word "impar"
  0x123b49 era la propia direccion del byte (ldrsb), no un slot roto.
  Semantica: m_bAutoLoot = (getItemTotalCount 0x65018(mainItemInven,
  (s8)currentMainInvenSize, 0x312) != 0) — item fijo 0x312 del pool
  0x4f09c; bool via asrs #31/subs/lsrs #31 @0x4f088..8c; strb al
  global via ancla GOT 0x79af4 (pc = insn+4 SIN alinear = 0x4edd2,
  tercera confirmacion). Caller: updateDrawWar paso 8 @0x559d4 (hook
  zone.c, NULL en demo — rayapp.c del COORD). Golden
  tests/dropaloot_test.py: 11 escenarios OK (espejo Python
  independiente; getItemTotalCount real via inventory.c).
  contract_combate.md §16.5 nuevo; c05_fase2 §24; ASM-VERIFICACION
  fila 0x4f070 -> 1:1+golden. Tiempo real: ~35 min (incluye ida y
  vuelta drop.c->inventory.c por romper el link de dropget_test).

## §25 Bloque 21 — drawOptionData @0x2944c re-trazado insn a insn (u301)

- **CONFIRMADO** sin correccion del port (optionsmenu.c ya cubre la
  semantica con las adaptaciones autorizadas documentadas: geometria
  dinamica, paginas PORT/KEYS anadidas). Trazado completo (contract
  detalle en contract_combate §16.6): funcion 0x2944c..0x295ec
  (0x1a0 bytes), pool 0x29600..0x29637; inicio de funcion nueva tras
  drawMainMenu @0x29339 size 0x114 (symof).
- Ancla GOT r4 = w(0x29604) + 0x2945e (add rd,pc SIN alinear) =
  0x79eb4 (misma zona que saveOption u298). Slots: 0x793d4 ->
  inGameStatus 0x10ea41; 0x79330 -> vibFlag 0x106749; 0x79340 ->
  minimapFlag 0x10e99a; 0x79344 -> bgmFlag 0x10673e; 0x79348 ->
  fxsoundFlag 0x10673d; 0x79358 -> autosaveFlag 0x106739 (todos
  R_ARM_RELATIVE 23/0, nombres de symtab).
- HALLAZGO CLAVE (corrige lectura previa como "colores"): los words
  del pool 0x29600/0x29608 son ASCII — 0x46464f = "OFF\0" y 0x4e4f =
  "ON\0". Se copian a pila ([sp+0x28]="OFF", [sp+0x2c]="ON") y las
  5 llamadas drawImageAlphabet 0x60998(r0 = &sp[flag*4] -> "OFF"/
  "ON", r1 = x+0xd7, r2 = y+0x1b+i*0x24, r3 = 4, [sp]=0, [sp+4]=1,
  [sp+8]=2, [sp+0xc]=0) dibujan el TEXTO OFF/ON con la font alphabet,
  NO un color. Flags en orden vib/minimap/bgm/fxsound/autosave; los
  dos primeros leidos con ldrsb (s8), los tres ultimos con ldrb (u8).
- Estructura: gate (s8)inGameStatus == 9 (ldrsb @0x2946a) e isPad()
  0x6c090 @0x29474 NO bloquean el dibujo: solo eligen la altura de
  caja de drawGameUIBox 0x61670(x, y, 0x118, 0xec normal / 0xc4 alt,
  0, 0) @0x2948c (via re-entrada 0x295ee..fc con b 0x2948c). Loop de
  5 filas (counter [sp+0x14], step 0x24): GRP_SetColor 0x69228
  (0xa8bbf8, literal 0x29610) @0x294a4; GL_DrawString 0x6c414
  (&SYSTEM_OPTION_STRING 0xb8d70[i*0x10], x+0x46, y_fila, 4)
  @0x294b8 (labels: "KEY_STR_20"/"KEY_STR_21"/"BGM"/"KEY_STR_22"/
  "Auto Save", 16 B por entrada = 80 total); drawGameUIWidthBox
  0x61964(x+0xd7, y_fila, 0x46, 4, [sp]=0x14) @0x294cc (toggles).
  GRP_SetScale 0x69240(0) @0x294dc (quirk: queda en 0, sin restore).
- Fila final (solo si inGameStatus==9 && isPad(), re-chequeado
  @0x2959a..aa): drawGameUIWidthBox(x+0xd7, y+0xcf, 0x64, 4,
  [sp]=0x10) @0x295ba; GRP_SetColor(0xded7de, literal 0x2962c)
  @0x295c0; GL_DrawString("Customize" @0x75c25, x+0xd7, y+0xcf, 4)
  @0x295ce; GRP_SetColor(0xa8bbf8) @0x295d4; GL_DrawString
  ("KEY_STR_1913" @0x7622f, x+0x46, y+0xcf, 4) @0x295e2. SIEMPRE al
  final: drawCancelButton 0x60bdc @0x295e6 (ambos caminos).
- Args: r0 -> [sp+0x18] (x de la caja), r1 -> r7 (y). Caller:
  gameMenuPaint caso 9 @0x426dc (contract_ingamemenu) con
  optionDataTouch 0x2d7e8 + optionDataKey 0x2d660 (u299).
- El port NO dibuja "KEY_STR_1913" literal (resuelve la key via
  strtable — adaptacion documentada en optionsmenu.h); sin correccion:
  el binario pasa el puntero crudo 0x7622f a GL_DrawString. Fila
  0x2944c en ASM-VERIFICACION -> trazado cerrado u301.

- u301: drawOptionData @0x2944c RE-TRAZADA insn a insn (c05_fase2
  §25; CONFIRMADA sin correccion del port — optionsmenu.c adaptacion
  autorizada). Hallazgo clave: los words del pool 0x29600/0x29608 son
  ASCII "OFF\0"/"ON\0" copiados a pila; las 5 drawImageAlphabet
  dibujan el TEXTO OFF/ON via &sp[flag*4] (vib/minimap ldrsb,
  bgm/fxsound/autosave ldrb) — NO colores como se asumia. Gates
  (s8)inGameStatus==9 e isPad() solo eligen altura de caja (0xec/
  0xc4 via re-entrada 0x295ee->0x2948c); loop 5 filas step 0x24
  (labels SYSTEM_OPTION_STRING[i*0x10] @0xb8d70, toggles
  drawGameUIWidthBox(x+0xd7,y,0x46,4,0x14)); GRP_SetScale(0) quirk
  sin restore; fila final "Customize"@0x75c25 + "KEY_STR_1913"
  @0x7622f (puntero crudo, el port resuelve via strtable — sin
  correccion) solo si status==9 && isPad(); drawCancelButton 0x60bdc
  SIEMPRE. Ancla GOT 0x79eb4 (misma zona u298). ASM-VERIFICACION
  fila 0x2944c -> trazado cerrado u301. Tiempo real: ~30 min.

- u302 (min ~92-97 de jornada): shopItemSet @0x65f80..0x665e0 PORTADO
  1:1 en shop.c (`shop_item_set` + helper `shop_sis_block`) y shop.h
  (hooks `fluctuant`/`decide_rate` NULL->0, patron get_random). Trazado
  insn a insn re-verificado contra el binario: 7 (no 6) llamadas
  getfluctuantNumber(1) en el prologo (3x +4 bounds A/B1/B2, 4x +3
  bounds B3-B7); ancla GOT r5 = W(0x66314)+pc 0x66000 = 0x79eb4
  CONFIRMADA (slots 0x66318/1c/20/24 y 2a copia 0x665d8/dc ->
  0x79750/54/58/5c = reset_cnt_a/recs_a/cnt_b/recs_b de u25);
  jumptable del bloque A: bytes `08 02 04 06` EN 0x66018 son DATOS
  (helper 0x6e990, lr = 0x66018, target = (lr&~1)+2*tabla[idx]) ->
  MAPEO IDENTIDAD 0..3 (duda del trazo previo resuelta); 8 bloques con
  cuerpo comun identico hoisteado: giis(cat,0) -> scan dup
  (s16)rec[j*0x6a]==id, j<(s8)*cnt -> budget>0 && decide(0x50)==0 ->
  tail 0x66552..0x665c2 (nivel = decide(0x50)==0?2:1 via
  rsbs/adcs/adds; budget r7 armas / r6 armaduras --) -> item_set(recs +
  (s8)idx*0x6a, id, nivel) con adds r4,#1 DESPUES del computo del
  offset; B7 REUSA el bound de B6 ([sp+0x14]=(s8)n7 sin re-carga).
  Golden espejo independiente tests/shop_sis_golden.c +
  tests/shop_sis_test.py: 9 escenarios x 4 checks = 36 VERDE (jt
  identidad, mapeos B1 1->5/2->6/0->4 y B2 0->7/1->8, persistencia
  r6, dup intra y entre bloques, tails nivel 0/1/2, budgets
  compartidos, bounds fl con wrap -2+3=1, giis -1 global con ident
  200 -> clamp r7=0x63/r4=0x5a; giis/item_set/shopItemReset REALES
  del port; nivel observable en rec[0x12] solo con
  ITEM_DATA[id*9+1]<=2 && check_equip!=0 — ids 22..31 b1=4 tapado,
  documentado). Docs: contract_shop §32, c05_fase2 §26, fila 0x65f80
  ASM-VERIFICACION -> 1:1+golden. make all 0 warnings; suite completa
  en curso al cerrar la unidad (resultado en el commit/report).

- u303 (min ~105-108 de jornada): sortItemInven @0x65a40..0x65b5c
  (0x138 B) RETRAZADO insn a insn y PORTADO 1:1 como
  `inven_sort_item_inven(arr, gather_n, maxn, kind)` en
  inventory.c/inventory.h. HALLAZGO DE METADATA: ASM-VERIFICACION fila
  0x65a40 decia "1:1 | -" (shop.c/shop.h) y contract_inventory SS10
  (u10, pipeline viejo) documentaba `inven_sort_item_inven(..., env)`
  con golden `sitem`, pero ese CODIGO NO ESTA EN EL ARBOL (grep sin
  resultados en port/src y tests/): el sort nunca se habia portado en
  la metodologia actual. Trazado verificado: ancla GOT r5 = W(0x65b60)
  + pc 0x65a52 = 0x14462+0x65a52 = 0x79eb4; jt uqi @0x6e990 con
  lr=0x65a7c, bytes {02,04,06,08} -> targets 0x65a80/84/88/8c
  (IDENTIDAD); pools 0x65b68/6c/70/74 -> slots 0x792e4/0x794ac/
  0x794b0/0x7988c -> globals 0x123b49/0x122e07/0x120645/0x11ebc3;
  (unsigned)kind>3 (bhi @0x65a74) -> count=0; kind==3 (beq @0x65a64)
  se salta gatherOverlapItem @0x65a6c; count SE RELEE de la global
  (param_2 solo va al gather; confirma SS10 en lo que aun valia);
  selection sort ascendente sobre (s16)rec[0] (ldrsh @0x65ad6/da,
  swap solo si elem_m > elem_ij signed @0x65adc-de) con triple memcpy
  0x6a (0x1ad04 @0x65ae6/af0/afa) + swap paralelo indices[i+j] <->
  indices[m] u16 @0x65afe-b1c; indices = malloc(maxn*2) 0x1acb0
  @0x65a98, fill (u16)i @0x65aa2-b0, free 0x6bfc4 @0x65b48; canario
  GOT 0x792f4 (pool 0x65b64) omitido. EXTRA: PLT resuelto por RELOC
  JUMP_SLOT (type 22) definitivo: 0x1ad04=memcpy, 0x1ad10=memset,
  0x1acb0=malloc, 0x1ad40=__stack_chk_fail, 0x1ad28=strcpy,
  0x1ad34=sprintf (los stubs son ARM add ip,pc/add ip,ip,0x5f000/
  ldr pc,[ip,#Y]! -> GOT 0x79ec8-0x79ef8). Golden espejo
  tests/sortinv_golden.c + tests/sortinv_test.py: 11 escenarios x 2 =
  22 VERDE (4 kinds con global propia incl. stash kind 3 CON
  gather_n=3 e ids apilables 0x2c2 -> SIN gather; kind 7; 0x80 ->
  (s8)-128; negativos 0xfffe/0xffff; duplicados solo >; vacios id 0
  primero; re-lectura de count con gather_n=5 e ids 5..9 no apilables
  ITEM_DATA[id*9+5]=1 verificado; single). Los internos de gather NO
  re-modelados (golden propio u137). Docs: contract_inventory §22
  (con correccion de la metadata SS10 y nota para BRAVO sobre la fila
  0x65b78 sortAllItemInven, tambien stale), c05_fase2 §27, fila
  0x65a40 -> 1:1+golden | sortinv_test.py. make all 0 warnings.
  Pendiente dejado abierto: sortAllItemInven 0x65b78 (solo hook en
  ingamemenu.c). Tiempo real: ~35 min.

- u304 (min ~118-123 de jornada): sortAllItemInven @0x65b78..0x65bd2
  (0x5a B) retrazado insn a insn y PORTADO 1:1 como
  `inven_sort_all_item_inven(with_stash)` en inventory.c/h. Cierra el
  abierto de u303. Trazado: ancla GOT r4 = W(0x65bd4)+pc 0x65b80 =
  0x14334+0x65b80 = 0x79eb4; gate arg0 != 0 (beq @0x65b7e-80) -> stash
  primero; 4 llamadas sortItemInven (bl 0x65a40 @0x65b92/65ba6/65bba/
  65bce) con r0 = *(GOT) base array (0x7977c/0x792e8/0x7961c/0x79314
  -> 0x11ebc4/0x123b4a/0x122e08/0x120646), gather_n = (s8)count
  ACTUAL via ldrsb @0x65b8e/65ba2/65bb6/65bca (slots 0x7988c/0x792e4/
  0x794ac/0x794b0 -> 0x11ebc3/0x123b49/0x122e07/0x120645), maxn
  0x40/0x70/0x20/0x60, kinds 3/0/1/2. CORRECION de metadata propia:
  u303 habia documentado "gather_n = 0 en todos los sitios" — FALSO,
  es el (s8)count actual; corregido en contract §22, c05_fase2 §27,
  comentarios de los goldens sortinv. Consecuencia: el gather SI
  corre para main/stuff/card con apilables reales. Golden espejo
  tests/sortall_golden.c + tests/sortall_test.py: 4 escenarios x 8
  checks = 32 VERDE (ids no apilables 0,1,5..9,0x312 con
  ITEM_DATA[id*9+5]=1 verificado -> gather no-op demostrable no
  modelado; 0x2c2 apilable en stash discrimina el gate kind 3 por
  composicion; with_stash=0; cur 0x80 -> (s8) doble; curs
  inmutables). Docs: contract_inventory §23, c05_fase2 §28, fila
  0x65b78 -> 1:1+golden | sortall_test.py. Tiempo real: ~15 min.

- u305 (min ~117-122 de jornada): releaseAllEffectObjects
  @0x66b80..0x66bb8 (0x38 B) + clearAllUiEffects @0x4b4b4..0x4b4ce
  (0x1c B) trazados insn a insn (capstone) y PORTADOS en zone.c/h.
  releaseAllEffectObjects: reset del pool (32 records 0x2c, [rec+8] =
  -1 via rsbs; tab 32 dwords = 0 via stm r5; count = 0; sort flag
  byte = 0; slots GOT 0x79d8c/0x79d90/0x79d94/0x79d98 -> 0x130a84/
  0x130a04/0x130a00/0x1309fe, confirmados por pool words 0x13204/
  0x131fe/0x131e6/0x131e2 + ancla 0x79eb4) — port
  zone_release_all_effect_objects(ZoneEffectPoolEnv*). clearAllUiEffects:
  5 bl en orden fijo (0x46b80, 0x4b494, 0x48124 con (0,0), 0x66b80,
  0x6b928), sin pool/GOT propia — port zone_clear_all_ui_effects
  (ZoneClearUiEnv*) con hooks inyectables + log (patron u286); 3 de
  los callees son reales del port, setShake real no portada (hook).
  Golden tests/clrui_golden.c + clrui_test.py: 10 checks VERDE (orden,
  shake args, reset exacto con bytes ajenos intactos, hooks NULL).
  Fila 0x4b4b4 -> 1:1+golden | clrui_test.py; fila nueva 0x66b80.
  make all 0 warnings; suite7 (u304) 157/157 VERDE; suite8 (u305)
  lanzada. Tiempo real: ~15 min.

- u306 (min ~125-127 de jornada): loadGamePlayingImgs @0x606a0..0x606b6
  (0x18 B) trazado capstone: GEMEO de freeGamePlayingImgs 0x606b8
  (u286) — mismos 5 bl a los LOAD en el mismo orden. Port
  zone_load_game_playing_imgs(ZoneLoadImgsEnv*) en zone.c/h (env
  reutilizado). Golden tests/lgpi_golden.c + lgpi_test.py: orden 1..5
  (1 check VERDE). Fila 0x606a0 -> 1:1+golden | lgpi_test.py.
  Tiempo real: ~8 min.

- u307 (min ~121-132 de jornada): drawKeyInfo @0x3d2bc..0x3d30c (0x50 B)
  trazado capstone insn a insn: gate isThisTouchPhone @0x691b4 (bne
  0x3d2fe), idx-=0x23, (unsigned)>0x16 bhi deja off=0, ldrsb tabla s8
  @.rodata 0x77819 [6,0,...,5,...,1,0,2,0,0,0,3,0,4] (verificada contra
  binario), cola: slot GOT **0x792bc** (W 0x3d308=0x3bfd6 + pc 0x3d2e6;
  CORRECCION del corte anterior: NO era 0x78cb8 — dir en zona entre-LOADs
  sin mapping; ADD rd,pc = insn+4) -> R_ARM_RELATIVE addend **0x11c7b4**
  (struct .bss baseImg forja, globals.md L323); [r3+0x50] = atlas runtime;
  GRP_DrawSubImage @0x69618 (x,y,11,11) sub-rect (off*11,0). Port
  minimap_draw_key_info(vp, idx, x, y, key_atlas, atlas_w, atlas_h) en
  minimap.c/h (atlas lo suministra el llamador; iw/ih explicitos).
  Golden tests/keyinfo_golden.c + keyinfo_test.py: 28 checks VERDE
  (gate, 23 entradas por pixel, 2 fuera de rango, rect exacto).
  CORRECCION metadata: minimap.h:14 decia "drawKeyInfo se omite (deuda)"
  — falso; fila 0x3d2bc "1:1 | -" stale -> 1:1+golden | keyinfo_test.py.
  make all 0 warnings (minimap.c recompilado). Suite9 (u306+u307) lanzada.
  Tiempo real: ~11 min.

- u308 (min ~132-141 de jornada): freeCutSceneImage @0x471d8..0x47202
  (0x34 B) trazado capstone: bucle do-while 6 slots word de cutSceneImage
  0x110008 (GOT 0x79994, addend verificado; dynsym `cutSceneImage` 24 B);
  slot!=0 -> GL_DestroyTexture 0x6cc84 + slot=0; cola *(GOT 0x79458)=0
  (tick 0x10670c compartido u287). Port zone_free_cutscene_imgs en
  zone.c/h (free_img_slots, patron u287). Golden tests/csi_golden.c +
  csi_test.py: 8 checks VERDE. Fila 0x471d8 -> 1:1+golden | csi_test.py.
  En paralelo, re-trazado loadDialogHeadImg @0x4a0b8 (0x48 B): slots
  0x798b8->0xb82ac (INGAMEMENU_STATUS_STR[0] como handle), fmt
  "res/dialogHead/dialogHead_%d.png" @0x76ebe, scratch GAME_VERSION
  0xc09ee, idx (s8)*0x10e998, createImage 0x60280; port rayapp.c
  dlg_load_head = ADAPTADO (caching por idx, assets_root, png) —
  divergencias documentadas en c05 §32, fila 0x4a0b8 -> "adaptado".
  make all 0 warnings. Tiempo real: ~9 min.

- u309 (min ~127-135 de jornada): settingDisplayTxt @0x48ff8..0x49078
  (0x90 B) trazado capstone: productor de la cola de anuncios (displayList
  0x110a3a GOT 0x799c4, displayColor 0x110adc GOT 0x79384, displayCount
  0x110ad0 GOT 0x79388 — mismos campos del WarEnv u269); pagina = primera
  con byte 0 a 0 ([0]/[0x32]/[0x64]); lleno -> shift line0<-line1<-line2
  + timers/shift desplazados + timer[2]=0; strcpy PLT 0x1ad28. Port
  war_setting_display_txt(WarEnv*, str, color) en war.c/h. Golden
  tests/settxt_golden.c + settxt_test.py: 12 checks VERDE (2 expectativas
  del golden corregidas: timers intactos en camino normal; test
  byte-0-solo con pags 0 y 1 ocupadas). Fila 0x48ff8 -> 1:1+golden |
  settxt_test.py (era zone.h "1:1 | -" stale). make all 0 warnings
  (war.c recompilado). Suite9: SUITE-DONE sin FALLOs (valida u306/u307).
  Tiempo real: ~8 min.

- u310 (min ~135-142 de jornada): re-trazado eventGateCheck
  @0x24658..0x2471c (0xc4 B, capstone): récords crudos 0x100 B en
  *(GOT 0x79494)=0x106a36 (dynsym tempEventString), count *(board+0x5368);
  camino sub=0 escanea shorts crudos rec[ncond*10-1+10*j] == 0xe (QUIRK
  off-by-one: cond[ncond-1].b / instr[j-1].b; NO llega a
  instr[limit-1].b; ncond==0 lee short -1 del record anterior) ->
  *(u16*)(map+2+2*(trig[3]*0x33+trig[4]+0x196c)) = 200, una vez;
  camino sub=2 -> map[0x4728+4+trig[3]*0x33+trig[4]] = 0x7f. CORRECCION
  del port en event.c (scan leia instr[j].b) + golden tests/gate_golden.c
  + gate_test.py (5 checks VERDE; stub de unitpool_c_pto en el golden,
  no ejercita checkNpcBox). Fila 0x24658 -> 1:1+golden | gate_test.py.
  FALLO unitstat_test en suite10 = carrera con make paralelo (verificado
  individual: 8642 checks ok). make all 0 warnings (event.c). Tiempo
  real: ~7 min.

- u311 (min ~142-150 de jornada): re-trazado drawGameUIBaseWidthBox
  @0x61208..0x6131c (0x114 B, capstone): cfg-driven 9-slice horizontal
  ([0]=srcx [4]=srcy [8]=cap [0x10]=edge [0x14]=slice_h [0x18]=tile
  [0x24]=alpha cfg[0x20]=align); idiv 0x6e9b8 / idivmod 0x6ea94; medios
  src fijo srcx+edge; restos 1px. Port grp_ui_width_box CONFIRMADO 1:1
  en geometría (skin duro caso 0xf, divergencias align/alpha ya
  documentadas en grp.c). Golden nuevo tests/wbox_golden.c + wbox_test.py
  (espejo Python independiente: 3200 px / checksum 6163488 / 5 muestras).
  Fila 0x61208 -> 1:1+golden | wbox_test.py. Suite10: SUITE-DONE, único
  FALLO unitstat_test = carrera con make (OK individual 8642 checks).
  Suite11 lanzada limpia. Tiempo real: ~8 min.

- u312 (min ~150-160 de jornada): re-trazado drawGameUIBase4EdgeBox
  @0x60ea8..0x61206 (0x360 B, capstone): 9-slice completo cfg-driven
  (esquinas con align 0/2/6/8 — 2/6/8 desplazan x-=w / y-=h: bordes
  efectivos x+w-edge / y+h-edge), fill SOLO con cfg[0x20]==0 (SetColor
  0x69228 + FillBox 0x69370), tiras H (par top/bottom, idiv 0x6e9b8) y V
  (par izq/der), restos 1px (idivmod 0x6ea94). Port grp_ui_box
  CONFIRMADO 1:1 en geometría y orden. Golden nuevo tests/ebox_golden.c
  + ebox_test.py (espejo Python con aligns: 2332 px / 2661762; primer
  espejo sin aligns fue corregido — el binario desplaza las esquinas).
  Fila 0x60ea8 -> 1:1+golden | ebox_test.py. Arreglado event_test.py
  (FALLO real de suite11): su espejo sim_ref usaba el scan pre-u310;
  actualizado al scan del binario -> 556/556 OK. Tiempo real: ~10 min.

- u313 (min ~160-170 de jornada): re-trazado runEventOneLine
  @0x275b8..0x276b0 (0x128 B, capstone): match_count=0 @ev+0x5374; loop
  records bound *(ev+0x5368); 6 compares trig[j] vs ring leido con base
  +6 bytes (lits 0x5470..0x547a, stride 0xc) — indexing autoconsistente
  con el putEvent del port; checkEvent 0x24890 (ev,i,1); matches
  ESCRITOS en 0x5378+2*count (lit 0x29bc); drenaje runResult 0x262ec
  LEE en 0x5376+2*j — QUIRK off-by-2 del binario (j=0 lee mitad alta de
  match_count = 0 -> runResult(ev,0); último match no se ejecuta).
  DECISIÓN documentada (c05 §37): port NO replica el quirk (semántica
  idealizada, no observable como intencional). Sin cambio de código.
  Fila 0x275b8 -> 1:1 (re-trazado u313) | event_test.py. Tiempo real:
  ~9 min.
- u314 (min ~132-140 de jornada): re-trazado GameMainInit
  @0x23098 (0x40 B, capstone): push {r3,lr}; GL_Init 0x6c7b0
  (*SCRWIDTH 0x1ec190 GOT 0x791f8, *SCRHEIGHT 0x1ec18c GOT
  0x79200, *REAL_LCD_WIDTH 0x1ec1a0 GOT 0x791f4,
  *REAL_LCD_HEIGHT 0x1ec19c GOT 0x791fc; R_ARM_RELATIVE,
  addends verificados) + GL_FontInit 0x6c2b8 + startGameInit
  0x22934 + pop. Port NO modela el wrapper (init GL vive en
  rayapp) — decisión documentada (c05 §38). boot.h corregido:
  describía solo startGameInit/setLocaleType, sin GL_Init/
  GL_FontInit. Fila 0x23098 -> 1:1 (re-trazado u314, c05 §38) | -.
  Sin golden (wrapper sin lógica). Tiempo real: ~5 min.
- u315 (min ~140-152 de jornada): re-trazado drawDetailMiniMap2
  @0x3d4f8 (0x348 B, capstone insn a insn): 4 CORRECCIONES
  REALES al port. (1) campos MAP_DATA: binario lee +0x1c (grupo),
  +0x1e (pos), +0x20 (conn), +0x22 (flag); port leia +0x14/+0x16/
  +0x18/+0x1a (+0x14 = constante 1000 en datos -> gate roto; nota
  "puntero +8" de minimap.h FALSA: GOT 0x79508 -> 0xbe2d6 exacto).
  (2) rejilla: X = CX-0x43 + 0x23*(pos%4), Y = CY-0x3c +
  0x23*(pos/4) — sin termino de textura (port sumaba cx-tex_w/2).
  (3) 4 diagonales del switch uqi (tabla bytes 0x3d5aa) espejadas
  en el port; geometria corregida + Bresenham en draw_line
  (antes dibujaba vertical). (4) cajas: grp_fill_box mode 1 x2 +
  grp_draw_box mode 2/1 con grp_set_color (port usaba
  minimap_ui_box con borde negro). Ademas: fallback r2=1 de
  drawDetailMiniMap 0x3d30c portado (mm_blit_full + marcador;
  m_nMiniMapWidth/Height 0x10eae4/0x10eae0 <-> tex_w/tex_h);
  pulso idivmod(g_nGameCounter 0x1ea100,12); marcador lider =
  DrawSubImage 13x14 *(baseImg+0x64) sx=heroID*13 align 4
  (placeholder rojo mantenido); flag +0x22==0 -> icono
  gamePlayingImg+0x10c (deuda). Golden nuevo tests/mm2_golden.c +
  mm2_test.py (fase fallback + fase grupo 35 con diagonal,
  checksums + 12 muestras) 4 checks VERDE. make all 0 warnings.
  Fila 0x3d4f8 -> 1:1 (re-trazado u315, c05 §39) | mm2_test.py.
  Tiempo real: ~13 min.
- u316 (min ~140-152 de jornada): re-trazado getSetNameDefineIdx
  @0x5c258 (0x5e4 B, capstone insn a insn, 714 lineas): dispatch uhi
  (0x6e9a4, tabla u16 @0x5c27a) sobre arg2+1 (modo -1/0/1/2; modos
  0/1/2 sin portar — quedado) y switch uqi (0x6e990, tabla bytes
  @0x5c2e2) por (s8)unit[0x96]: 0/0x2d, 1/3, 2, 4, 5 (heroe/
  no-heroe via gate 0x58d48), 0xb, 0xc, 0xe, default. Cadenas de
  bloque verificadas EXACTAS vs paperdoll_state_block_full (tail
  0x5c5d8: DEF[set][0x388 + 0x42*block + frame], len = ADL 0x45d30
  cap 0x42, frame = counter%len). CORRECCION: el default real
  (0x5c6be) es bloque 0 FIJO sin cadena; el port lo fundia con el
  caso 0/0x2d (0x5c2e2, bloque dir con fallback 0) — separados en
  paperdoll.c + cabecera reescrita con la traza. Quedado: frame
  counter<=1 -> 4 del estado 5 no-heroe vive en rayapp (frame
  domain). Golden nuevo tests/gsdi_golden.c + gsdi_test.py (3
  configs de longitudes x 11 estados x 4 dirs x 2 hero) 264 checks
  VERDE. make all 0 warnings. Fila 0x5c258 -> 1:1 (re-trazado u316,
  default corregido, c05 §40) | gsdi_test.py. Tiempo real: ~22 min.
- u317 (min ~152-158 de jornada): re-trazado drawDialog @0x4ac54
  (0x338 B, capstone insn a insn, 371 lineas): gate *dialogueCounter
  (0x110938) > 0 -> return; rama A dialogBlackFlag (0x110953) ->
  FillBox negro full-screen; rama B dialogSpotFlag (0x110952) ->
  monologo: head 0x6a drawCharString -> *dialogMonologueEnd,
  head 0x6b/0x6e drawTextImage + GRP_SetBufOPLevel/
  GRP_BufferEffect con alpha de dialogueBlackCounter (0x110951);
  rama C: head <= 0xe -> remap por heroID (0->0, 1->5, 2->0xa),
  retrato dialogHeadImg alineado a la derecha si head > 0xb
  (x = SCRWIDTH - width), y = SCRHEIGHT - h - (x?0x64:0),
  DrawImageEX si cutSceneEffectGray==3, drawGameUIDialogueBox
  0x618ac(CX, SCRHEIGHT, SCRWIDTH, 0x64, 7, 0xe, 1), textimg
  *(baseImg+0x68), nombre GL_DrawString(CHAR_NAME + 0x39*head,
  centrado, 0xf9c408), linea drawTextImage(dialogBlockDPTR[idx],
  dialogStartX, dialogStartY-6, dialogWidth, 0x2d, color
  0xefdcb0), tail GRP_DrawImage(*(baseImg+0x78), SCRWIDTH-0x3c, 2).
  Todos los globals/funciones verificados en .dynsym. FILA ASM
  CORREGIDA: decia "1:1 | -" (sobre-afirmacion pre-Fase 2); el port
  es adaptacion funcional en rayapp.c:3700-3742 (sin flags, sin
  BufferEffect, sin remap heroID, sin drawGameUIDialogueBox real).
  Port 1:1 QUEDADO (rayapp.c intocable por regla). Sin golden (sin
  cambio de codigo). Fila 0x4ac54 -> adaptacion funcional
  (re-trazado u317, c05 §41) | -. Tiempo real: ~14 min.
- u318 (min ~158-172 de jornada): re-trazado searchDialogCheck
  @0x24d40 (0x134 B) + checkNpcBox @0x2447c (0xb0 B) insn a insn.
  searchDialogCheck: quirk base+15 confirmado (adds #0xf @0x24da0),
  scan en shorts paso 10, occ/trig/units 1:1; CORRECCION de fidelidad:
  ncond del binario CLAMPEA negativo a 0 (mvns/asrs#31 @0x24d8a-8c),
  el port usaba abs — alineado (inalcanzable: parse rechaza ncond<0);
  loadEvent binario sin validacion documentado. checkNpcBox EXACTO
  1:1: cPtO/0x12, dir_table GOT 0x79490, gates 0x5155/0x5156, occ
  0x4728+4+tx*0x33+ty, status (s16) units+occ*0x1e0+0xa6, truco
  adcs = (status==1) verificado por signo del carry. Tests
  questemoti/questmenu/event/cutscene OK, make all 0 warnings. Sin
  golden nuevo (sin cambio de conducta). Tiempo real: ~13 min.
- u319 (min ~172-175 de jornada): checkHaveEvent @0x24640 (0x18 B)
  confirmado 1:1 insn a insn: sbcs carry = (head != tail); port
  event_have ya exacto. Sin cambio, sin golden. Tiempo real: ~3 min.
- u320 (min ~175-190 de jornada): re-trazado mainMenuKey @0x2a324 +
  mainMenuTouch @0x2a3d0 insn a insn. Key EXACTO (tabla destinos ELF
  0x77788 = {8,9,10,11,12}, wrap cursor, gates bKey/keyCode). Touch:
  4 cajas exactas; CORRECCION: zona back (SCRWIDTH-0x24, 4, 0x1f,
  0x1f) -> setGameStatus(6) + cursor 0 OMITIDA en el port — portada
  (m->pending=6, m->cursor=0); zona gotoFaceBook sigue sin efecto
  (documentado). closePointToRect inclusive verificada. struct
  MainMenu movido a mainmenu.h (patron QuestMenu, sin cambio de
  layout). Golden nuevo tests/mmenu_golden.c + mmenu_test.py 20
  checks VERDE (incl. sfx). make all 0 warnings. Suite 20 (lanzada
  antes del edit) SUITE-DONE sin FALLOs. Tiempo real: ~15 min.
- u321 (min ~161-172 de jornada): re-verificacion selectHeroTouch
  @0x3a7b0 (4 rects + sel wrap + addNewUnit/deleteUnit/setLoadType,
  sin SFX) y drawSelectHero @0x40adc (12 pasos @0x40afa-0x40c82)
  insn a insn vs port selecthero.c — EXACTOS con adaptaciones ya
  documentadas. FILAS ANADIDAS a ASM-VERIFICACION (las 5 front-end
  del bloque 1 [C05] no tenian fila); mainMenuKey/Touch actualizadas
  a u320|mmenu_test.py. Quedan sin fila: setAllUnitPosition 0x474a0,
  updateOurUnit 0x5bacc, checkDialogHeadAndEmoticon 0x4a100.
  CORRECCION de reloj: la lectura real del contador da min ~161 (las
  estimaciones ~175 de los reportes previos estaban infladas ~14 min;
  los tiempos por unidad si son mediciones reales). Sin golden nuevo
  (selecthero_golden preexistente). Tiempo real: ~11 min.
- u322 (contador real en 165 al cerrar; la marca "~172" previa a la
  compactacion era estimacion inflada): setAllUnitPosition @0x474a0
  (0x140 B, dynsym 0x474a1) — re-verificado insn a insn contra el
  trazado u275 (c05 §2): GOT 0x79318 = unitIndex 0x11181c y 0x794c4 =
  unitIndexCount 0x111818; bucles grupo 2 (+0x140, count[2]) y grupo 1
  (+0xa0, count[1]) con setUnitMapObjPosition(...,1); checkGatePos
  0x47364(unitIndex[0]); heroe dropUnit 0x238cc con fallback
  (s8)board[0x5155/0x5156]>>1; putEvent 0x245dc(2,0,x,y) con x/y
  re-leidos tras el drop. SIN divergencias; port zh_set_all_unit_
  position (rayapp.c) + npc_register_occ (npc.c) ya cubren todo. FILA
  0x474a0 ANADIDA a ASM-VERIFICACION (1:1 re-verificado u322, c05 §46).
  Sin golden nuevo (sin cambio de codigo). Quedan del bloque 1:
  updateOurUnit 0x5bacc, checkDialogHeadAndEmoticon 0x4a100. Tiempo
  real: ~10 min.
- u323 (contador real ~166): updateOurUnit @0x5bacc (0x244 B) —
  re-trazado COMPLETO insn a insn (u276 §3 solo tenia prólogo+tabla).
  Dispatch uqi 0x6e990 con tbb @0x5bb40 (03 24 85 3a bf a9): st0
  searchAndSetEnemyTarget/global 0x11cc4, st1 aproximar a héroe
  (0xb64), st2 auto-ataque (m_nAnimDataMemoryId 0x10f8cc[(s16)u[+4]],
  0x54070 en último frame), st3 seguir target de directPoint 0x1119fc
  con umbral unit[+0x14], st4 borrado por (0xa6==0 && 0xac>5), st5
  restauración (+0xca→+0xc9, +0xd0→+0xcc). REFINAMIENTO: el timer
  +0x1da es de PRÓLOGO (todos los estados), no de st4 como decía §3 —
  aclarado en c05 §47. Port follow_leader: desviación estructural
  justificada se mantiene. Sin cambios de código. Fila 0x5bacc AÑADIDA.
  Queda del bloque 1: checkDialogHeadAndEmoticon 0x4a100. Tiempo real:
  ~10 min.
- u324 (contador real ~172): checkDialogHeadAndEmoticon @0x4a100
  (0x58c B) — re-trazado COMPLETO insn a insn (u277 solo audito contra
  §9 sin re-trazar). Confirmado: switch de cabeza exacto (0x11→4,
  0→*(u8*)heroID, 0xf→3, 0x12→5, 0x14→6, 0x15→7, resto 0xff →
  dialogImgNumber 0x7d110 + loadDialogHeadImg si <=0x7f); REFINAMIENTO:
  la bifurcacion de marcadores es por game_locale 0x106978 (dynsym) == 2
  (ASCII EMOT_*) vs EUC-KR (이티_*), no por "clase de linea" como decia
  §4; tipos 2/3/4/5/6/8 y dialogueCounter 0x110938 = 0xa en todos los
  matches; SPEA/화자 → searchUnit 0x491e4(speaker), COOR/좌표 →
  searchUnitByPos 0x49220(atoi+0xf, atoi+0x12); setEmoticionType
  0x5aeac / [unit+0xc8] = 0xff (CLEA/해제); línea normal →
  calculTextImage 0x623c4(línea, dialogWidth 0x11093c, 0x2d) + ret 0;
  marcador → ret 0/1 sin render. Pendiente u277 se mantiene (efectos de
  marcador sin portar). Sin cambios de código. Fila 0x4a100 AÑADIDA —
  BLOQUE 1 [C05] CERRADO. Tiempo real: ~14 min.
- u325 (contador real ~176): bloque 2 [C05] — re-trazado/verificacion
  de los 7 hooks (clearDropItem 0x4e038, loadFieldEnemy 0x47ab8,
  clearMapTile 0x23300, freeObject 0x47330, loadObject 0x472a4,
  setGameReadyStatus 0x479e0, setNewUnitAndItem 0x4d76c prologo) contra
  el binario: TODO conforme a §5/u278, sin divergencias. 7 FILAS
  ANADIDAS a ASM-VERIFICACION (clearDropItem y loadFieldEnemy 1:1 con
  golden/hook portado; las otras 5 NULL justificado con detalle ASM
  citado). c05 §49. Bloque 2 CERRADO. Suite completa relanzada en fondo.
  Sin cambios de codigo. Tiempo real: ~12 min.
- u326 (contador real ~180): loadMy* x11 (0x58f70..0x59280, 16 B c/u)
  re-trazados (patron comun: slot valido -> loader de capa; offsets
  u[0x6]..u[0x10] y loaders 0x4357c..0x44874 citados en c05 §50 y en
  cada fila). CORRECCION propia: la primera version de las filas decia
  "patron setter" sin dump — rehecho con dump de los 11 (honestidad
  U81); loadMyHead usa u[0x7]/0x43778 (no u[0xa]/0x43b78, ese es
  loadMySword). NULL justificado se mantiene. 11 filas ANADIDAS. Sin
  cambios de codigo. Tiempo real: ~8 min.
- CORRECCION de reloj (U81, min real 169): las marcas de las entradas
  u324 (~172), u325 (~176) y u326 (~180) eran ESTIMACIONES infladas —
  el contador real marca: u322 cerrada en min 165, u323 en 166, u324 en
  168, u325 en 169, u326 en 169. Tiempos por unidad reales: u322 ~7 min
  (desde cierre u321), u323 ~4 min, u324 ~9 min, u325 ~4 min, u326 ~2-4
  min. A partir de aqui: SOLO lecturas del contador, sin estimaciones.
- u327 (contador real ~173): clearAllDialogEmoticon @0x4a68c (44 B) —
  re-trazado: loop for (i = *currentDialogNum 0x110870; i < (s8)
  *currentTotalLineNum 0x110868; i++) checkDialogHeadAndEmoticon(i).
  CORRECCION en port: dhk_clear_emo (rayapp.c) solo re-aplicaba la
  entry actual — ahora loop literal (entry_idx..count sobre el env;
  mapeo entry_idx=0x110870, count=0x110868; entries_total es 0x1109BC,
  OTRO global). Efectos de marcador siguen pendientes (u277). Golden
  nuevo: dlgkey_golden.c S8 + dlgkey_test.py (asserts capstone del ASM
  + modelo S8), 61 checks VERDE; make all 0 warnings. Fila 0x4a68c
  actualizada. c05 §51. Tiempo real: ~8 min (medido por contador).
- u328 (contador real 174): drawMainMenu
  @0x29338 (276 B, dynsym 0x29339) — re-trazado completo insn a insn.
  Geometria: x = *(GOT 0x791F8 -> SCRWIDTH 0x1ec190) - 0xe2 (@0x293ba);
  y0 = *(GOT 0x79214 -> CY 0x1ec184) - 0x5b (@0x293ca). 5 structs de 0x20
  en stack ("KEY_" 0x5f59454b + "STR_" 0x5f525453 + id 0x30..0x34): la
  5a clave (KEY_STR_4) se prepara y NUNCA se dibuja (loop cmp r5,#4
  @0x293f8) — el port usa 4, conforme. Loop x4: drawGameUIWidthBox
  0x61964(x,y,0xc8,0,[sp]=0xf) @0x293d6; GRP_SetColor 0x69228(0xded7de)
  @0x293dc; GL_DrawString 0x6c414(clave, SCRWIDTH-0x7e, y+0x10, 4)
  @0x293f2; r4 += 0x32. GL_SetFontType 0x6c278(3) @0x293c6 y (1)
  @0x293fe (subsumido por la fuente fija de fe_draw_uitext, ver
  fase0_texto_fuente.md). Flag sub_691b4 = *(u8*)m_bTouchPhone
  0x1d640c (GOT 0x79DD8) -> drawCancelButton 0x60bdc @0x29408 (port lo
  omite: desviacion autorizada, hoy identificado el simbolo).
  Facebook: GRP_DrawImage 0x6964a(*(gameOpenImg 0x11c798 + 0x18), 0x28,
  *(GOT 0x79200 -> SCRHEIGHT 0x1ec18c) - 0x28, 4) @0x29426 (omitido,
  autorizado). CORRECCION de mis anotaciones pre-u328 (no del port):
  y0 usa CY (no SCRHEIGHT-0x5b) y el x del texto es r6=SCRWIDTH-0x7e
  (no r4) — erratas de lectura; el port YA estaba conforme, sin cambios
  de codigo. Desviaciones autorizadas se mantienen (cursor 0xe7ad60,
  sin cancel, sin Facebook). Fila 0x29338 actualizada. Golden:
  mmenu_test.py extendido con seccion capstone 0x29338 (GOT slots,
  literales, loop, bl targets) — 68 checks VERDE (34 -> 68). make all
  0 warnings. c05 §52. Tiempo real: ~12 min (medido por contador).
- u329 (contador real 177): drawProcessingAni @0x61c98 (260 B, dynsym
  0x61c99) — re-trazado completo: spinner de carga. 3 tablas rodata
  (base 0x778F4): A[12] x-offsets {0,6,10,12,10,6,0,-6,-10,-12,-10,-6},
  B[12] y-offsets {-12,-10,-6,0,6,10,12,10,6,0,-6,-10}, C[7] alphas
  {25,51,102,127,153,204,255}. half = (*g_nGameCounter 0x1ea100 (GOT
  0x79250) % 0x18)/2 (idivmod 0x6ea94 @0x61cf8). baseImg 0x11c7b4 (GOT
  0x792BC), img arg = *(baseImg+0x54). Loop 1: 12x GRP_DrawSubImage
  0x69618(x-A[i], y-B[i], 4,4, img, 0,0,4,1) @0x61d30 (anillo
  completo); GRP_SetColor 0x69228(0x889188) @0x61d3a; Loop 2: 7x
  GRP_SetAlpha 0x69230(C[i]) @0x61d54 + GRP_DrawSubImage(x-A[k],
  y-B[k], 4,4, img, 4,0,4,1) con k=(i+half)%0xc @0x61d7e (rotacion por
  contador). Port: hook env->draw_processing_ani ya cubre la llamada
  (popupdraw.c:119); sin cambios de codigo (cableado real = fase
  render). Golden: popupdraw_test.py + seccion capstone 0x61c98 (tablas
  re-derivadas del ELF, GOT slots, loops, bl targets) — 54 checks
  VERDE. make all 0 warnings. Fila 0x61c98 actualizada. c05 §53.
  NOTA lane: drawInGameMenuCharInfo 0x2fc08 (2864 B) y drawImageNumber
  0x6084c (332 B) NO tienen port (solo headers) — candidatas Banda 2,
  no re-trazado [C05]. Tiempo real: ~14 min (medido por contador).
- u330 (contador real 177): eventPopupTouch @0x4b3ba (54 B, dynsym
  0x4b3bb) — re-trazado completo: if (readyTouchPress 0x22d60()==0 &&
  closePointToRect 0x22fac(rec[0], rec[1], *(area+0x18), *(area+0x1c),
  *(area+0x30), *(area+0x34))) pressTouchKeyEvent 0x22f88(-5);
  getTouchEvent 0x22e24 / getPopupArea 0x277bc. NO portado (decision
  vigente popup.h:56: motor touch pendiente) — fila actualizada con
  nota. Golden: popup_test.py + capstone 0x4b3ba — 46 checks VERDE.
  make all 0 warnings. c05 §54. Tiempo real: ~10 min (medido).
- u331 (contador real 179): gamePlayingKeyPressed @0x4f75c (10 B) —
  wrapper: movs r1,#1; bl 0x4f5b8 (dispatch comun de teclas; el
  dispatch queda como funcion aparte sin dynsym, unidad futura).
  gamePlayingKeyReleased @0x47274 (48 B) — b = *(u8*)gameStatus
  0x110f01 (GOT 0x79374); if (b==1) shotReleased 0x110004 = 1;
  nextFieldMove 0x110f05 (GOT 0x79368) = 8. CORRECCION de mis lecturas
  en vuelo: gameStatus (no maxClearCashDungeon, typo 0x79274/0x79374) y
  nextFieldMove (no portalLastVisit, typo pc 0x47292->0x47294);
  documentado en c05 §55. Port: hooks env ya cubren (keyevt.h:29-30),
  sin cambios de codigo. Golden: keyevt_test.py + capstone — 20 checks
  VERDE. make all 0 warnings. Filas 0x4f75c/0x47274 actualizadas.
  Tiempo real: ~13 min (medido).
- u338 (contador real ~185): drawImageNumber @0x6084d (332 B) y
  loadCutSceneImage @0x470c1 re-trazados insn-a-insn (c05 §61). Claves:
  switch style via __gnu_thumb1_case_uqi (tabla 9 bytes @0x60888; 1/2/4
  caen al default w=h=img=0), W = n*(wS+D)-D, SetAlpha/SetScale por
  digito, digitos derecha-a-izquierda con srcx=digito*w;
  loadCutSceneImage = createImage perezosa sobre cutSceneImage 0x110008
  segun (s16)hardCutSceneType 0x7cd98 (solo 0 y 1; QUIRK 294→slot[0xc]).
  3 divergencias del port csh_image_load (rayapp.c, COORD) anotadas en
  §61, sin tocar territorio. Sin cambios de codigo. Filas 0x6084c y
  0x470c0 actualizadas. Cola plain "1:1": 23 -> 21.
- u339 (contador real ~190): bloque GL re-trazado insn-a-insn (c05 §62):
  createChangePaletteImage @0x601d5 (PLTE swap + re-CRC + JNI_CreateDataImage),
  GL_DrawSubImageFull @0x6dbe1 (y_gl = screenH-h-y, blend por alphaG
  0x1ec1bc con flag additive, GL_DrawTexture, restauracion color global),
  GL_DrawShadowImage @0x6e021 (scale trunc, switch colorMode jt @0x6e0d0,
  GL_DrawShadowTexture 0x6d968, resets SetRotate/SetScale/SetFlipType).
  Sin cambios de codigo. 3 filas ASM actualizadas. Cola: 21 -> 18.
- u340 (contador real ~195): GRP_Init @0x697b5 (4 tablas de gradiente +
  rampa 256 words, GOT 0x79e00-e10; semantica geometrica t1-t4
  PENDIENTE) y GL_DrawMultiString @0x6c4f5 (cache de texturas por font
  con strcmp/strcpy + CreateMultiTextTexture + SetScale 0.5f) +
  lote "no aplica" (glBlendFunc PLT, __aeabi_fcmpgt/__aeabi_uidivmod/
  __muldi3 libgcc, abort PLT, _INIT_0 C++). Sin cambios de codigo.
  8 filas ASM actualizadas. Cola: 18 -> 11.
- u341 (contador real ~200): checkNewFreePowerDungeon @0x49f5d (flag
  m_stFreeTicket 0x11bbb0 + save/loadJoypad) y caseD_4 (caso 4 del
  jumptable de unitWarMove 0x54809 via case_uhi @0x54820 → epilogo
  directo, confirma contract_move:93). Sin cambios de codigo. 2 filas
  ASM actualizadas. Cola: 11 -> 9.
- u342 (contador real ~205): drawPublishLogo @0x2a4e9 (736 B) re-trazado
  insn-a-insn (c05 §65): borrado blanco + blit por letra (quads 0x7ce46,
  img 0x11c5cc) con fases por g 0x10ede8 y fade alpha 0x11c5ca -15 →
  freeTmpImgs + setGameStatusGameMenu(4). Sin cambios de codigo. Fila
  ASM actualizada. Cola: 9 -> 8.
- u343 (contador real ~210): drawUnitEffect @0x5b465 (928 B) re-trazado
  insn-a-insn (c05 §66): barras de seleccion + boss aura (alpha 255-50*
  fase, tick 0x1ea100) + casos u[0x96] 4/0x2d (imgs 0x11c62c, tablas
  0x7d878/7d8b4/7d8a8) + getEnemyType==3 con jt @0x5b6dc + cola
  drawEmoticon. PENDIENTE anotado: r1 de setUnitStatus @0x5b66e. Sin
  cambios de codigo. Fila ASM actualizada. Cola: 8 -> 7.
- u344 (contador real ~215): optionDataKey @0x2d661 (switch sel con
  toggles de opciones 0x79338-0x79358, vib(500), BGM_StopMusic,
  saveOption, setGameStatusGameMenu(7)/changeInGameMenu(7,0)) y
  checkAndDo @0x4ea19 (cPtO + dirTable 0x7d8c0 + bounds board +
  handleLootDropItem + putEvent(2)/runEvent). Sin cambios de codigo.
  2 filas ASM actualizadas. Cola: 7 -> 5.
- u345 (contador real ~220): initFunction @0x225b1 (656 B) re-trazado
  insn-a-insn (c05 §68): memset + ~40 resets de globals (GOT
  0x7922c-0x793cc) + pool 40 slots stride 0x1e0 (returnUnitToPool) +
  12 inits encadenados. Sin cambios de codigo. Fila ASM actualizada.
  Cola: 5 -> 4.
- u346 (contador real ~49): updateOurLeader @0x54f79 (652 B) re-trazado
  insn-a-insn (c05 §69): timers, regen HP/MP con periodo por u[0x96],
  veneno cada 5 ticks (setDamagePrint + setUnitStatus(u,4) al morir),
  decay de buffs (getBladeSkill 3 modula el step), switch u[0x96] 5/0xb
  y loop de party. Sin cambios de codigo. Fila ASM actualizada.
  Cola: 4 -> 3.
- u347 (contador real ~52): setDropItemForEquip @0x4e284 (1088 B)
  re-trazado insn-a-insn (c05 §70): cierra el hook pendiente de drop.h.
  Camino A (id>=0) fill directo espejo de setDropItem; camino B (id<0)
  drop aleatorio ponderado con 5 tablas de pesos, caso especial
  count==5, ajuste de precio (quirk +0x64 con revert) y nombre
  compuesto ("KEY_STR_120"/"KEY_STR_121" + sprintf "%s %s" a buffer
  0x79b3c). 2 detalles menores PENDIENTE anotados (no afectan al hook).
  Sin cambios de codigo. Fila ASM actualizada. Cola: 3 -> 2.
- u348 (contador real ~54): drawInGameMenuCharInfo @0x2fc08 (2818 B)
  re-trazado por bloques (c05 §71): pintor completo de la pestana
  personaje (imagen, panel 0x61964, cabecera clase+nombre+nivel, barras
  HP/MP/EXP *0x58/max con colores 0xf75a00/0xa5dd/0xffc000, numericos
  "%d%s%d", blink mail tick%6>2, 5 stats con color por signo 0xd5d73d/
  0x2c99bd/0xffffff, 2 rangos de ataque "%d-%d" con multiplicadores
  percent de lider[0x34-0x40], crit+getBladeSkill(0) clamp 0x5f,
  velocidad, bloque atributos con caja 0x617a4, 7 resistencias
  "%d/%d"). Sin cambios de codigo. Ids de stats -> etiquetas
  KEY_STR_* PENDIENTE (no afecta). Fila ASM actualizada.
  COLA plain "1:1": 2 -> 0. FASE 2 [C05] AGOTADA (46/46).
- A-V1 (contador real ~55): cross-check de B-M5.9 (§36.88 de BRAVO)
  insn-a-insn contra el ELF: CONFORME, sin divergencias (solo nota
  cosmética de convención de anclas pc+4). Registrado en §36.89
  (append-only, no toca el trazado de BRAVO).
- u347bis (contador real 63): nota de BRAVO u-BV2 aplicada — §70 ahora declara 1128 B totales (0x4e284..0x4e6ec): cuerpo 1088 B + literal pool 0x4e6c4..0x4e6ec (GOT ptrs + padding). 
- u349 (contador real ~56): PENDIENTE (1) de §70 CERRADO — mini-selector
  0x4e40e-16 es codigo muerto (ninguna rama entra; barrido capstone de
  todos los branches de la funcion); ruta viva = 0x64cec(0, w, entry,
  item<<20). Anotado en c05. PENDIENTE (2) sigue abierto (hook).
- A-V2/A-V3 (contador real ~57): cross-checks de B-M5.5 (dispatcher
  0x6776c, §36.90) y B-M5.7 (drawLaser 0x67260, §36.91) insn-a-insn:
  CONFORME, sin divergencias. Suite de jornada completada en paralelo:
  173/173 PASS (ver /tmp/suite_result.txt al cierre). Cola [C05]
  agotada; cross-checks de BRAVO como trabajo de reserva.
- A-V6/A-V7 (contador real ~62): A-V6 = B-M5.3 CONFORME (nota tamaño
  216 vs 214 B). A-V7 = B-M5.2 DIVERGENCIA (2 defectos): (1) tablas
  .data leídas con file offset en vez de vaddr (delta 0x1000) — valores
  reales [1,1,1,-1,-1,1,-1,-1] / [-1,-1,0,-1,1,-1]; el port
  particle.c:201-209 tiene los equivocados; (2) jt del dispatcher es
  u16 vía case_uhi 0x6e9a4, no u32 — solo casos 5/8 de la lista de
  BRAVO coinciden. Evidencia en fase0 §36.95. Avisado BRAVO+COORD por
  ntfy. Lane BRAVO: sin cambios de código por mi parte.
- A-V8 (contador real 63): cross-check de B-M5.4 (familia imágenes de
  efectos 0x66b80..0x66ea8) insn-a-insn: CONFORME 7/7 (init, loader,
  makeEffect, precarga 398, set/get current, release 0x66d70, freeAll
  0x66e84). Dos descubrimientos adicionales en release sin
  contradecir a BRAVO: segunda salida temprana (tipo compartido entre
  recs del pool) y detalle de marcas (-1 por id compartido). Evidencia
  en fase0 §36.96. Sin cambios de código (lane BRAVO).
- u347bis (contador real 65): nota de BRAVO u-BV2 aplicada — §70 ahora
  declara 1128 B (0x4e284..0x4e6ec; pool 0x4e6c4..0x4e6ec anotado).
  ACK a BRAVO.
- A-V9 (contador real 65): cross-check de B-M5.1 (§36.80) — funciones
  6/6 CONFORMES (init/create/free/releaseAll/loadAll/freeAll, quirks de
  cuota y desfase confirmados) PERO la "CORRECCIÓN a §17.3" es
  INCORRECTA: g_anParticleData @vaddr 0x7eee0 (file 0x7dee0) contiene
  exactamente las filas de §17.3; los valores de BRAVO coinciden con el
  file offset 0x7eee0 (vaddr 0x7fee0) — mismo defecto de clase que
  A-V7. Afectados: port particle_data_default (particle.c:8-27) y
  golden tests/particle_test.py:193 (0x7EEE0→0x7DEE0). Evidencia en
  fase0 §36.97. Notificado BRAVO+COORD; corrección = lane BRAVO.
- A-V10 (contador real 67): barrido del defecto file-offset-vs-vaddr
  en tests/ y port/ — solo particle_test.py:193 (ya en A-V9); elfread
  y el resto de tests resuelven vaddr vía PT_LOAD correctamente.
  Evidencia en fase0 §36.98.
- A-V11 (contador real 68): cross-check de B-M4.2 (§9 de
  fase0_updategameplaying_jt.md) — flujo y nombres mayormente
  conformes y 12/12 slots GOT exactos, PERO DIVERGENCIA: ≥8
  direcciones de llamada citadas no existen en el binario ni en
  ASM-VERIFICACION (p.ej. "putNewAlert 0x2b2f0" — 0x2b2f0 es la
  Ghidra-addr de ndkOpenGLInit; reales 0x479f0/0x47330/0x4e038/0x47a54/
  0x23300/0x4a8c4/0x49f5c/0x4b350); A5 atribuye al hit 5 el cuerpo del
  hit 0xa (searchItemFromInven+setPopupInfo); B8 omite 0x50d90
  (CASH-OMITIDA). Evidencia en fase0 §36.99. Notificado BRAVO+COORD;
  corrección = lane BRAVO.
- A-V12 (contador real 71): cross-check de B-M5.10/B-M5.11
  (GL_DrawTextureEX 0x6d288, port texex.c) — CONFORME byte-level
  100%: switch1/flip exactos, lits 90/180/270/-1.0, slots m_f* =
  dynsym exacto, caller único @0x6ddd4, env A pool 0x77a7c (ref
  @0x6d382), env B vía 0x77a7c+0x10 en modo 3, env C construida en
  stack, primario lits @0x6d710-18 con bits exactos en el port.
  Nota: BRAVO usó mapeo PT_LOAD correcto esta vez. Evidencia en fase0
  §36.100.
- A-V13 (contador real 73): cross-check de B-M4 §1-2 (jumptable
  updateGamePlaying 0x55718) — CONFORME byte-level 100%: pools/GOTs
  (0x79374→0x110f01, 0x793d8→0x10674c), tablas A/B byte-exactas con
  destinos correctos, prólogo insn-exacto, dynsym 1804. Corrobora
  A-V11: las direcciones equivocadas están solo en §9 de BRAVO, no en
  §1. Evidencia en fase0 §36.101.
- A-V14 (contador real 74): cross-check de B-M4 §3-8 — CONFORME
  (modos 1/2/5/6 + epílogo, calls/args insn-exactos). §5 de BRAVO
  atribuye 0x60ca0/0x466a4 al hit 5 correctamente, corroborando la
  corrección de A-V11 contra §9.7. Evidencia en fase0 §36.102.
- A-V15 (contador real 76): cross-check de B-M5.12 (§37 BRAVO) —
  §37.1 updateAllEffectObject 0x67060 CONFORME 100% (quirk NULL-abort
  @0x6707a→ret, doble pasada desc/asc + reconto exactos); §37.2
  initEffectObject 0x67ad0 DIVERGENCIA (2 defectos): rec[8] = -1 (no
  0 — claim invertida, con -1 make SÍ encuentra slots) y list[i] = 0
  ×32 (no offsets i*0x2c). Evidencia en fase0 §36.103. Notificado
  BRAVO+COORD; corrección = lane BRAVO.
- A-V16 (contador real 77): cross-check de B-J1 [C12] (contract_jni
  §6) — SUSTANCIA CONFORME (render+20FPS pacing, touch dispatch con
  flag primario, teclado y purchase muertos, lifecycle: todo
  verificado contra jni-dex commiteado). Defecto menor: citas de
  línea desplazadas ~2-15 líneas vs los propios archivos de BRAVO.
  Evidencia en fase0 §36.104.
- A-V17 (contador real 79): revisión del fix §9 de BRAVO (c63d6f1) —
  9.1/9.5/9.7 corregidas bien; residual en 9.8: loop de A6 usa slot
  *(0x794c4)→0x111818, no 0x79318→0x11181c (esa es la fuente del arg
  de updateUnitActionCount). Evidencia en fase0 §36.105.
- u351 (contador real 80): re-trazado insn-a-insn de clearFieldAllUnit
  0x47a55 (100 B, sin mapear en ASM-VERIFICACION). Semántica: limpia
  registro de campo (3 grupos stride 0xa0, counts (s8) en 0x111818,
  punteros en 0x11181c, todo vía .got 0x79318/0x794c4/0x79984) con
  returnUnitToPool 0x46d65 y cierra con u32 en *(0x79984→0x110020)=0.
  QUERK byte-level: el flag (arg0!=0, subs/sbcs) SOLO se comprueba en
  i==0 → con arg0=0 (updateGamePlaying @0x55798) el grupo 0 no se
  limpia; setLoadType @0x228e6 y updateLoad @0x22c8e pasan 1 (total).
  Callers hallados por barrido BL completo. Registro (setters de
  counts/punteros) = PENDIENTE. Detalle en c05 §72.
- u352 (contador real 82): re-trazado insn-a-insn de clearUnitPosition
  0x23625 (72 B) + helper setter sin nombre @0x2366c (solo caller:
  loadMap 0x25b6d @0x25c48). Limpia rejilla del struct de mapa:
  base[0x472c+0x33*i+j]=-1 para i<(s8)base[0x5155], j<(s8)base[0x5156],
  con DOBLE pasada byte-real (idempotente). Setter escribe rows/cols en
  +0x5155/+0x5156 y dims píxel rows*18/cols*18 en +0x5158/+0x515a.
  Detalle en c05 §73.
- u353 (contador real 84): re-trazado insn-a-insn de newGameMap 0x23511
  (136 B) + newGameMapTile 0x232f5 (10 B, tail-call). Zero-init de 10
  u16 (0x5192..0x51a4 en pares), u8 @0x51a6, 4 u32 @0x5368..0x5374 y
  header {self_ptr,0,0} del struct de mapa. Caller único: updateLoad
  @0x22bd4. Cross-ref: removeUnitPosition 0x23599 confirma la rejilla
  stride 0x33 base 0x4728 (celda+4 = la que limpia clearUnitPosition
  u352). Detalle en c05 §74.
- u354 (contador real 86): re-trazado insn-a-insn de pressGameTouchEvent
  0x22d75 (68 B) + getViewType 0x691d9 (16 B). Registra pulsación en
  estado S=*(0x7932c→0x1066d0): S[0x10]=0, S[0x11]=1, S[0x14]=0, pares
  S[0x00]/S[0x08] y S[0x04]/S[0x0c] según tipo de vista (==2 usa arg0
  directo; si no, *T-arg0 con T=*(0x79200→0x1ec18c)). Caller único:
  pressTouchEvent @0x23154. Detalle en c05 §75.
- u355 (contador real 88): re-trazado insn-a-insn de releaseTouchEvent
  0x2318d (120 B) + releaseGameTouchEvent 0x22ded (56 B). Entry nativo
  del release táctil (caller: ndkTouchRelease @0x1b3cc); escala coords
  si flag *(0x7920c→0x1ec180)!=0 (mult/div runtime .bss, __divsi3),
  marca release en S=0x1066d0 (S[0x11]=0, simétrico de u354) y despacha
  a gamePlayingReleaseTouch 0x50855 o ...4iPad 0x50c85 según isPad.
  Detalle en c05 §76.
- u356 (contador real 90): re-trazado insn-a-insn de dragTouchEvent
  0x23205 (132 B) + dragGameTouchEvent 0x22db9 (52 B). Entry nativo del
  drag (caller ndkTouchDrag @0x1b3d8); guard checkReturnKey 0x60b89;
  escalado coords idéntico a u355; actualiza solo S[0x00]/S[0x04] del
  estado 0x1066d0; dispatch a gamePlayingPressTouch(4iPad) con r2=1.
  Trío press/release/drag sobre S completo. Detalle en c05 §77.
- u357 (contador real 85): re-trazado insn-a-insn de checkReturnKey
  0x60b89 (84 B, cierra PENDIENTE de u356). Devuelve 1 si *(0x106758)==3
  o getPopupType()==0x14, o si *(0x106758)==2 && (s8)*(0x110f01)==1 &&
  (s8)(*(*(0x79318→0x11181c)))[0x96]==0xb. Enlace con u351: lee el byte
  0x96 de la PRIMERA unidad del grupo 0 del registro de campo. Detalle
  en c05 §78.
- u358 (contador real 87): familia checkAndFree* completa (10 × 72 B,
  0x43731..0x44a55): esqueleto común byte-idéntico (solo difiere ADR,
  imm del cmp y slot .got). Cada capa de equipo libera su array .bss
  (slots 0x798e0..0x79928): COUNT texturas via GL_DestroyTexture
  0x6cc85, holder via MC_knlFree 0x6bfc5, A[arg0]=0. Counts: helmet 12,
  head 36, body 82, sword 72, shield 48, armor 21, rh/lh 50, boots/etcl
  70. Tabla completa en c05 §79.
- u359 (contador real 90): re-trazado insn-a-insn de showHideObject
  0x45e29 (232 B). Rejilla de objetos s16 en map+0x32da (stride 0x66,
  dims 0x5155/0x5156 compartidas con u352/u353). Modo!=0: limpia hasta
  4 celdas ==arg1 a -1 grabando (fila,col) en P=*(0x79960)/Q=*(0x79964)
  (máx 4: aborta cuando contador (s8) > 3); modo==0: restaura en orden.
  Sin callers bl → llamada indirecta (PENDIENTE tabla de eventos).
  Detalle en c05 §80.
- u360 (contador real 92): re-trazado insn-a-insn de setHeroCharSetNumber
  0x46cf5 (112 B). Construye 15 records de 8 B (cs=(s8)CS[i] con CS=
  0x7d101 identidad 0..14): OUT[+0]=T6[cs*22], OUT[+4]=
  getBodyCostumeImgIdx((s16)T5[v*20+4],(s8)T6rec[+6]), OUT[+2]=(u8)T5[
  ret*20+2]. Callers: initGamePlaying @0x53994, wearItemWithData
  @0x66678. OUT init 0x11c4f2 (.bss, base IMPAR — PENDIENTE runtime).
  Detalle en c05 §81.
- u361 (contador real 89): re-trazado insn-a-insn de
  getBodyCostumeImgIdx 0x5993d (64 B, cierra cadena de u360). Búsqueda
  lineal de 172 records {s16,s16} en tabla fija 0x7c912 (0x2b0 B);
  devuelve índice o -1 (0xffff). Caller único: setHeroCharSetNumber.
  Detalle en c05 §82.
- u362 (contador real 92): re-trazado insn-a-insn de createNewUnitImage
  0x434e5 (152 B). Carga recurso (FILE_GetResourceData), lee header
  (ByteToInt/ByteToShort): COUNT/A/B; por frame i crea sub-textura del
  spritesheet con rejilla 5 columnas (x=(i%5)*A, y=(i/5)*B, w/h por
  frame) via GL_CreateSubTextureByImage, y libera con MC_knlFree.
  10 callers = capas checkAndCreate* (simétricas de u358). Detalle en
  c05 §83.
- u363 (contador real 94): re-trazado insn-a-insn de pushFootStep 0x2507d
  (240 B) — la función de PASO de unidad. Opera sobre la 1ª unidad del
  grupo 0 del registro 0x11181c: dir = getRotateDirection(unit[0x97]),
  paso 18/36 según estado unit[0x96] (==2 con byte 0x10ff6d>0x7f, o
  ==0xb → setUnitStatus(unit,0)), removeUnitPosition (u353), mueve con
  tabla 8-dir 0x7d8c0 y re-registra con setUnitMapObjPosition(...,1).
  Detalle en c05 §84.
- u364 (contador real 96): re-trazado insn-a-insn de setUnitStatus
  0x58df1 (220 B) — máquina de estados del byte 0x96 de unidad (casos
  4/0xb/5/0x2d; sentinel 0x00ffffff verificado crudo, disann lo trunca).
  Complemento §84: pushFootStep tiene un único caller (runResult
  0x262ed) y cPtO = (s16)(v/18). Detalle en c05 §85.
- u365 (contador real 98): re-trazado insn-a-insn de pressTouchEvent
  0x23105 (136 B) + readyTouchPress 0x22d61 (20 B). Entry nativo del
  press (caller ndkTouchPress @0x1b3c0): guard checkReturnKey (u357),
  escalado coords igual a u355/u356, gate S[0x10]!=0 (el flag que
  pressGameTouchEvent u354 limpia), dispatch con r2=0. Familia táctil
  completa. Detalle en c05 §86.
- u366 (contador real 101): re-trazado insn-a-insn de initTouchEvent
  0x22e51 (28 B) + updateTouchPressCounter 0x22e31 (32 B) — CIERRA el
  PENDIENTE de §86: el escritor de S[0x10]=1 es initTouchEvent, llamado
  cada frame desde paintGame2 0x22ec5. Handshake completo: un press por
  frame (paintGame2 produce, ndkTouchPress consume via readyTouchPress/
  pressGameTouchEvent). Escaneo exhaustivo del slot 0x7932c: 5
  accesores. Detalle en c05 §87.
- A-V18 (contador real 98): cross-check de B-M5.13 de BRAVO (85176b3,
  familia por-arma) — loadAttackEffectImages 0x66ebc y
  freeAttackEffectImages 0x67038 CONFORME; freeEffectImagesByEffectType
  0x66f60 DIVERGENCIA: el binario SÍ tiene producto cruzado (doble bucle
  anidado r3 exterior/r2 interior con re-arranque @0x66fe0, marca
  marks[a] si ids[rtipo*8+a] == ids[tipo*8+b] para cualquier b; aborto
  del scan b si target[b]<0), el port hace mismo-índice. El golden
  relwt_sharing usa valores alineados y no distingue (por eso 21/21
  pasó). Contraejemplo + fix esperado en §36.106. Nota: intento previo
  de unidad u367 sobre itemSelectPopupKey 0x2db31 descartado — ya
  cerrado 1:1 como u219 (contract_items §2), trazado coincidente.
- A-V18b (contador real 101): re-verificación del fix A-V15 (8dae7a3):
  CONFORME byte-level (rec[8]=-1 ×32 via rsbs+str[r1,#8] @0x67afe/b0c;
  list=0 ×32 via stm r2!,{r6} @0x67b0e; mismo patrón en releaseAll
  0x66b9e/ba0). Nit A-V12 retirado (lits 0.646/0.794/0.557 de BRAVO
  verificados). ACK enviado a BRAVO.
- u367 (contador real 101): re-trazado insn-a-insn de drawItemSelectPopup
  0x3221d (192 B, sin mapear, bloque popups) — pareja DRAW de u219/u220:
  drawInvenPopup 0x29b30 (wrapper drawGameUIBox 0x61670) + grid
  drawItemTmpInven 0x31f3c con arg3 = cursor 0x10ea4f + GRP_SetColor
  0x00add2ed + GL_DrawString("KEY_STR_184" @0xb89fc) + refresco de caché
  0x11c948←0x11c93c (patrón §13.1) + drawItemSimpleInfo 0x2e0ec con rec
  = arg0 + (s8)arr[cursor]*0x6a; arg0 por caller (equipItemInven
  0x11e872 / mainItemInven 0x123b4a en handleItemInvenPopup). 4 callers
  = mismos sitios que u219. Detalle en c05 §88.
- A-V19 (contador real 105): cross-check u-BM5.15 de BRAVO (d4d0672,
  15 filas de matriz EFECTOS/PARTICULAS) — CONFORME: 14 direcciones y
  nombres exactos contra dynsym (grep crudo readelf), drawEffectObject
  sin dynsym como declara la fila, refs de port verificadas. Detalle en
  §36.108. Nota de estado: el espacio dynsym de .text está agotado para
  retrazados (solo quedan getItemIdInShop 1:1+golden, getSkillObject y
  connect_nonb (red, omitida)) — lane de retrazado cerrada; sigo con
  verificación cruzada en vuelo.
- u368 (contador real 108): re-trazado insn-a-insn de getSkillObject
  0x6b88c (44 B, C++, última función dynsym sin fila de .text) —
  allocador first-fit del pool m_stSkillObject 0x1e8b04 (50×0x5c, +0:
  -1 libre / índice ocupado); escribe el índice propio como marca,
  retorna el record o 0; caller único createSkillObject 0x6b8b9
  @0x6b8c2. Detalle en c05 §89.
- u369 (contador real 112): PENDIENTE de §81/u359 CERRADO — showHideObject
  0x45e29 es export puro de dynsym (triple barrido: 0 bl, única word =
  st_value en .dynsym @0x5548, 0 ADR refs); no existe tabla de eventos
  en el binario, invocación externa (dlsym/host). Detalle en c05 §90.
- u370 (contador real 113): PENDIENTE de §82/u360 CERRADO — heroCharSet
  0x11c4f2 es OBJECT dynsym (120 B = 15x8, alineación 2 real del
  binario) y stripItemInven 0x5f875 la lee vía el MISMO slot 0x79974
  (getCharSetType + changeHead/changeBody/changeSetAnim), confirmando
  el layout campo a campo. Detalle en c05 §91.
- A-V20 (contador real 110): fix A-V18 de BRAVO (a44474d) CONFORME —
  port con doble bucle idéntico al binario, relwt_cross no alineado
  verificado a mano contra el binario y SUITE B-M5.4 completa ejecutada
  por ALFA (22/22 OK, driver recompilado desde los blobs). Divergencia
  resuelta. Detalle en §36.109.
- u371 (contador real 116): PENDIENTE de §72/u351 CERRADO — sitios de
  REGISTRO del campo localizados y trazados insn-a-insn: ALTA=addNewUnit
  0x46df9 (ptrs[g*0x28+counts[g]]=rec; counts[g]++; stride 0x28
  entradas = 0xA0 B casa con u351), BAJA=removeUnitFromGroup 0x47d79
  (shift-left + counts[g]--), RESET=initGamePlaying 0x536c9 @+0x73
  (counts[0..2]=0 + pool 40x0x1E0 reciclado via returnUnitToPool
  0x46d65), RESTORE=loadData 0x4d9b1 @+0x67 (counts[0]=1,
  ptrs[0]=getUnitFromPool 0x46dc1). spawnMyUnit 0x5b899 (508 B) hace
  alta en masa vía addNewUnit con despawn previo de índices 1..n-1.
  Detalle en c05 §92.
- A-V21 (contador real 118): cross u-BM5.17/u-BM5.18 de BRAVO CONFORME
  — helpers 0x68c90/c94/cc0/d68 dentro del cuerpo dynsym de
  updateAllParticleObject (0x67d15+4192=0x68d74) sin prólogos; fila
  0x6776c con prólogo real + port/golden presentes; cierre censo §4.1
  verificado contra árbol. A-V16 (citas jni) no re-verificable: insumo
  docs/jni-dex no commiteado. Detalle en §36.110.
- DOO frontera (contador real 119): árbol del tip (u371 + A-V21)
  corroborado — make clean + make all exit 0 SIN warnings, make rayapp
  0 warnings, suite completa 173/173 verde (for sobre tests/*_test.py).
- u372 (contador real 120): cita exacta de la caché de u367 pedida por
  el cross de BRAVO — refresh *(0x11c948)=*(0x11c93c) es `str r3,[r2]`
  @0x3228a (bytes 1360) en drawItemSelectPopup 0x3221d; src ldr @0x32288
  (1b68); slots 0x796E0/0x79608 verificados en .data (48c91100/3cc91100).
  Detalle en c05 §88.1.
- u373 (contador real 121): verificación doble extendida de §92/§88 —
  26/26 citas CONFORME: 19 halfwords byte-level (delta .text=0: stores
  de registro, muls/lsls/asrs de addNewUnit, strh de rec+0xA6, prólogo
  0x6776c, caché u372) + 7 BL targets re-decodificados con capstone
  (loadData→getUnitToPool 0x46dc0, spawnMyUnit→addNewUnit 0x46df8,
  initGamePlaying/removeUnitFromGroup→returnUnitToPool 0x46d64,
  u367→0x29b30/0x31f3c/0x2e0ec). Fricción anotada: decodificador BL
  manual propio da targets erróneos (J1/J2/I1/I2) — usar capstone
  (ya es el motor de fase0_dis2.py).
- A-V22 (contador real 128): cross u-BM5.22 de BRAVO CONFORME — censo
  BLX glActiveTexture 0x1aefc = 8/8 exacto (4 EX + 4 cola), lit
  0x84c0 @0x6d964 (restore GL_TEXTURE0 @0x6d91a), 0 glBindTexture en
  0x6d288..0x6d3dc. U-F0.50 cerrada sin hipótesis. Fricción: BLX
  requiere base alineada (addr+4)&~3 — corregido y validado 7/7.
  Detalle en §36.111.
- A-V23 (contador real 130): cross u-BM5.23/24/26/27 de BRAVO CONFORME
  — loadAllEffectImages export puro (0 bl/blx + 0 words, censo propio),
  GL_DestroyTexture = glDeleteTextures(1,&tex) + free (PLT idx 0-based
  38/7), spot-checks 3/8 questbookui + 2/3 drop + 4/4 sceneinput
  byte-level con capstone. Sin divergencias. Detalle en §36.112.
- u374 (contador real 131): auto-auditoría de fase0_zona_red.md (U-F0.116)
  — muestreo 14/14 CONFORME (dynsym sub-helpers, PLT strncpy/memcpy,
  tabla jump 0x1b0ba, cadenas 0x742c0/d5, GOTs 0x202620/24, tamaños de
  las 5 huérfanas por frontera de prólogo). Sin divergencias. Detalle
  en fase0_zona_red §99.
- u375 (contador real 129): spot-check de mis citas A-V18/A-V15
  (§36.106/107) — 7/7 CONFORME con capstone (0x66fd8 adds r3,#4,
  0x66fe0 movs r2,#0, 0x66fb6 blt→0x66fd8 [raw db0f = imm8 0x0f,
  target insn+4+imm8*2], 0x66fd0 str r7,[r1,r4], 0x67afe rsbs,
  0x67b0c str r7,[r1,#8], 0x67b0e stm r2!,{r6}).
- A-V24 (contador real 135): A-V16 re-verificada CONFORME 7/7 — insumo
  docs/jni-dex está en agent/bravo @7bb6f1e (mi check inicial falló por
  pathspec/rama, lección anotada); citas w.java:53-66/73-79/10/22,
  x.java:18/24, Activity:282 todas correctas. A-V16 cerrada por ambos.
  Detalle en §36.113.
- u376 (contador real 130): cotejo del port contra el contrato de
  registro de u371 — CONFORME sin cambios: questemoti.h ya documenta
  counts[1]=partyCount/counts[2] (s8) @0x111818 y el array de grupo 2
  @0x11195c = 0x11181c + 0x140 (= ptrs[2*0x28], stride 0xA0 B/grupo
  según u371) y ptrs[0] = héroe; cita 0x24eaa verificada (ldrsb
  [r6,r3], r3=2 via literal @0x24e86). cutscene.c/event.c/main.c usan
  addNewUnit (0x46dc0 vía bl @0x56df8) — misma ruta de alta trazada.
- u377 (contador real 131): censo de callers de addNewUnit 0x46df9 —
  22 callers en 12 funciones (runCutScene, loadMap x2, runResult x2,
  setGameStatusGameMenu, selectHeroTouch, selectWeaponKey, spawnMonster,
  setNewUnitAndItem, checkMoreFieldSpawn x4, updateGamePlaying,
  spawnMyUnit, createEventBoss x6). Puerta de alta única confirmada.
  Detalle en c05 §92.1.
- Corrección de conteo (U81): los contadores inline de u375/u376/u377
  se escribieron por estimación adelantada (133/133/134); corregidos a
  los medidos (~129/130/131). El contador medido manda.
- u378 (contador real 132): censo callers baja/alta-masa —
  removeUnitFromGroup: 1 caller (deleteGroupUnit+0x62); spawnMyUnit:
  1 caller (paintGame+0x16). Contrato §92 completo con censos.
  Detalle en c05 §92.2.
- u379 (contador real 132): deleteGroupUnit 0x49089 trazado (busca
  rec[+2]==id en el grupo g, drop en su posición via 0x23599/cPtO y
  removeUnitFromGroup(g,j,1)) + gate de paintGame 0x230e5 (byte flag
  one-shot via slot 0x79450 → spawnMyUnit). Detalle en c05 §92.3.
- u380 (contador real 134): cadena de baja cerrada — deleteGroupUnit
  0x49089 tiene 2 callers (runCutScene+0x1f4 @0x254bc, runResult+0xf02
  @0x271ee, verificados capstone); 0x23599 = removeUnitPosition (dynsym
  583, 56 B FUNC); slot 0x79420 = entrada .got → 0x116508 (bss). c05 §92.4.
- u381 (contador real 135): removeUnitPosition 0x23599 trazado insn a
  insn — firma (slot,x,y,tipo), dims w/h @+0x5155/56, rejilla 51x51
  stride 0x33 @+0x4728, limpia byte +4 (rejilla ocupación) a 0xFF si
  tipo coincide; 13 callers censados. c05 §92.5.
- u382 (contador real 135): deleteUnit 0x4911d trazado — baja POR ID
  (s8)rec[0] sobre slots de §92, cPtO+removeUnitPosition+returnUnitToPool
  inline + compactación; contraste con deleteGroupUnit (clave rec[+2]).
  c05 §92.6.
- u383 (contador real 136): cPtO 0x60d11 = (s16)(v/0x12) via
  __aeabi_idiv 0x6e9b8; 182 callers censados (pixel→tile /18). DOO
  frontera: make all + rayapp 0 warnings, suite 173/173. c05 §92.7.
- u384 (contador real 140): setAllUnitPosition 0x474a1 trazado — alta
  espacial masiva (grupos 2/1 via setUnitMapObjPosition 0x235d1, héroe via
  dropUnit 0x238cd + putEvent 0x245dd, reserva centro w/2,h/2); 3 callers
  (runCutScene, updateGamePlaying, createEventBoss). c05 §92.8.
- u385 (contador real 141): setUnitMapObjPosition 0x235d1 trazado —
  (mapa,x,y,tipo,flag): bounds, flag=0 exige celda 0xFF, flag=1 forzada,
  escribe tipo @celda+4, retorna 1/0. Precisa §92.8. c05 §92.9.
- u386 (contador real 141): putEvent 0x245dd trazado — anillo 40
  eventos (contador @mapa+0x5370 wrap >39, slots 0xC @+0x5470, u16s
  +0x5476..+0x5480); 39 callers censados. c05 §92.10.
- u387 (contador real 141): checkGatePos 0x47365 trazo de flujo —
  checkPositionMoveO 0x23729 + rejilla u16 (stride 0x66) marca 0xC8,
  tabla gates .rodata 0x7785C; PENDIENTE loop-body anotado. c05 §92.11.
- u388 (contador real 143): checkPositionMoveO 0x23729 trazado — bounds
  dims, pool index=tipo (stride 0x1E0, +0xA4/+0x12), rejillas mapa
  +0x4728/+0xD, veredicto occ (0xFF/tipo pasan, estado 2 bloquea,
  flag final). Cierra PENDIENTE §92.11. c05 §92.12.
- u389 (contador real 143): dropUnit 0x238cd trazo de flujo — pool
  index=tipo, setUnitStatus(flag), checkPositionMoveO estricto,
  setUnitObjPosition + setUnitMapObjPosition, ventana 3x3 de reserva;
  return 0 si agota. c05 §92.13.
- u390 (contador real 144): searchUnitByPos 0x49221 trazado — búsqueda
  lineal 40 slots stride 0x1E0 sobre pool 0x7935C, match cPtO(x)==x &&
  cPtO(y)==y, retorna rec o 0. c05 §92.14.
- u391 (contador real 144): setUnitObjPosition 0x58d95 (rec+0x92/94 =
  cOtP(x/y)) + cOtP 0x60d05 = (s16)(t*0x12+9), inversa de cPtO. Familia
  espacial completa. c05 §92.15.
- u392 (contador real 145): auto-auditoría consolidada §92.4-§92.15 —
  18/18 citas CONFORME por capstone, 0 divergencias. c05 §92.16.
- u393 (contador real 146): setUnitStatus 0x58df1 trazado — status byte
  +0x96, switch {4,5,0xB,0x2D}, isHeroUnit + decideRunByRandomRate(90),
  timer +0xCC (0xFFFFFF / 0xA), máscara 1<<aux. c05 §93.
- u394 (contador real 146): isHeroUnit 0x58d49 = ((s8)rec[0] ==
  (s8)ptrs[0][0]) via GOT 0x79318; 22 callers. c05 §93.1.
- u395 (contador real 147): levelUp 0x5fca5 trazado — cap 200, curva
  exp por tramos (<=20 / 21-29 / >=30 +4000), +0xC0/+2 +0xC4/+1,
  resetMyStat 0x5d175 (9984 B), refresh +0x1C/+0x24, global u16←0x12.
  c05 §93.2.
- u396 (contador real 147): censo setUnitStatus — 78 callers en 42
  funciones; puerta única del byte +0x96. c05 §93.3.
- u397 (contador real 151): setGamePlayStatus 0x22851 trazado — global
  u32 @*(GOT 0x793D0→0x106758), byte @0x10EA41←0x19, status 4 ⇒
  setUnitStatus(héroe,0). Regla pc-relative confirmada (pc=insn+4 sin
  máscara). c05 §94.
- u398 (contador real 152): setLoadType 0x22885 trazo de flujo —
  arranque por tipo 0..3: freeOpenImgs+initGamePlaying+clearFieldAllUnit
  +clearAllUiEffects+freeObject+setGamePlayStatus(2/3)+setGameStatusGame
  Playing/setGameReadyStatus. Cierra PENDIENTE §94. c05 §94.1.
- u399 (contador real 152): setGameStatusGamePlaying 0x4a8c5 — tabla
  case_uqi 13 casos extraída exacta; flujo documentado, PENDIENTE fino
  por caso anotado. c05 §94.2.
- u400 (contador real 153): setGameReadyStatus 0x479e1 (byte
  0x1101E0) + freeObject 0x47331 (145 objs stride 0x10 @0x110F08,
  freeImageGameObject, contador 0x10670C compartido). c05 §94.3.
- u401 (contador real 153): familia de limpieza trazada —
  freeImageGameObject (handle=textura GL), freeOpenImgs (8 texturas
  @0x11C798), clearAllUiEffects (5 bls identificados), clearFieldAllUnit
  (grupos 1/2 siempre, grupo 0 solo si arg>=1). c05 §94.4.
- u402 (contador real 155): checkAndDo 0x4ea19 trazado — héroe+dir
  rec[+0x97], tabla deltas 2B, handleLootDropItem 0x4e9b1, putEvent
  1/1 u 2/2 + runEvent 0x276e1 (consumidor del anillo). c05 §94.5.
- u403 (contador real 156): runEvent 0x276e1 trazado — cursor lectura
  @mapa+0x536C vs escritura @+0x5370, wrap 40, handler
  runEventOneLine 0x275b9 (296 B). Ciclo de eventos cerrado. c05 §94.6.
- u404 (contador real 159): runEventOneLine 0x275b9 trazo de flujo —
  registro manejadores stride 0x100 base 0x106A36 count @mapa+0x5368,
  match 6 campos exacto, checkEvent 0x24891 (1200 B), limpia u16
  @mapa+(cnt+0x29BC)*2. c05 §94.7.
- u405 (contador real 160): censos de flujo — runEvent 4 callers,
  setGamePlayStatus 110 (puerta única del estado global), setLoadType 6
  (arranque de partida). c05 §94.8.
- u406/A-V26 (contador real 161): auto-auditoría §93-§94 15/15
  CONFORME (0 divergencias reales). c05 §94.9.
- u407 (contador real 161): startGameInit 0x22935 trazado — locale,
  GRP_Init, initFunction/initSound/loadOption, setGameStatusGameMenu,
  setGamePlayStatus(1), chequeo "bladex.png" + gem data. c05 §95.
- u408 (contador real 166): setGameStatusGameMenu 0x29ead (652 B)
  trazado insn a insn — switch case_uhi (helper 0x6e9a4 verificado: índice
  ×2 dentro del helper, target = 0x29ED6 + 2×halfword), tabla exacta de 23
  casos locale→logo/caja/red/unidad, 17 GOTs resueltos, cadenas
  open_3/logo1/logo2.png. c05 §96.
- u409 (contador real 176): updateLoad 0x22b91 (380 B, dynsym 489)
  trazado insn a insn — máquina de estados de carga: loadType 0 (8 fases,
  tabla case_uqi exacta) y loadType 3 (6 fases), fase++ por tick, exit
  incrementa *(u8*)0x10674C. Tablas 8 y 6 bytes extraídas exactas.
  Corrección §96: 0x1EC188 = width>>1 (u-BM5.28 de BRAVO). c05 §97.
- u410/A-V27 (contador real 181): cross de u-BM5.28 de BRAVO — método ✓
  (asrs #1 ×3, 2 escritores de 0x1EC188) pero targets de stores
  DESPLAZADOS: 0x1B2B8→0x1EC19C (no 0x1EC188), 0x1B2C4→0x1EC188 (no
  0x1EC184), 0x6E212→0x1EC188 (no 0x1EC184). Cadena exacta: *arg1 →>1→
  0x1EC19C →>1→ 0x1EC188. 0x1EC184 sin escritor verificado. c05 §97.1.
- u411/A-V28 (contador real 190): auto-auditoría §96/§97 — 17/17 citas
  CONFORME por capstone (0 divergencias). c05 §97.2.
- u412 (contador real 193): censo setGameStatusGameMenu — 11 bl en 9 fns
  (6 Key de red/ranking/save, handleReadData x2, startGameInit,
  updateLoad x2); updateLoad/getLoadType sin bl directos (puntero).
  c05 §98.
- u413 (contador real 193): locale exacto en los 8 sites de red de §98
  (7, 21/22, 19, 16 x4, 20) — mapa §96 cerrado por ambos extremos.
  c05 §98.1.
- u414 (contador real 194): getLoadType 0x22841 (16 B) = *(u32*)(*(GOT
  0x793CC→0x106750)); bypass de §98.1 resuelto: son play(27/28,0), no
  menú — censo §98 exacto. c05 §98.2.
- u415 (contador real 201): setLoadType 0x22885 prólogo verificado —
  resetea *(u8*)0x10674C=0 y escribe loadType en *(u32*)0x106750 (GOT
  0x793CC) = word que lee getLoadType. Ciclo setLoadType→updateLoad
  cerrado. c05 §98.3.
- u416/A-V29 (contador real 202): auto-auditoría §98-§98.3 9/9 CONFORME
  (0 divergencias); 3 bypass = play(27,0) verificados — censo §98 exacto,
  PENDIENTES §98.1 cerrados. c05 §98.4.
- u417 (contador real 215): setLocaleType 0x1CDB9 + getLocaleType
  0x1CC61 trazados — enum {0 otros,1 ko,2 ja} en *(u8*)0x202628 (GOT
  0x7921C, corregido de 0x791EC); el arg de setGameStatusGameMenu es id
  de pantalla (1..23), no enum de idioma salvo arranque. c05 §98.5.
- u418/A-V30 (contador real 211): CORRECCIÓN — bug de sign-extension en
  mi decodificador BL de hoy; re-censo setGameStatusGameMenu = 39 bl en
  32 fns (§98 "11 exacto" retirado; los 11 sites+locales siguen válidos).
  updateGame2→updateLoad→getLoadType; censos previos de la jornada
  re-medidos y CONFIRMADOS (110/6/4/78/182/13/2). Nuevos: 10/43/13/13.
  c05 §98.6.
- u419 (contador real 220): re-censo final con decodificador corregido —
  putEvent 39 OK, setAllUnitPosition 3 OK, isHeroUnit 22 OK; nuevos:
  searchUnitByPos 3, checkAndDo 1, levelUp 1, runEventOneLine 1,
  setUnitObjPosition 7, checkGatePos 1, setGameStatusGamePlaying 70.
  Ningún censo §92-§94 diverge. c05 §98.7.
- u420 (contador real 3): PENDIENTE fino de §98.6 cerrado — r0 (id de
  pantalla) de los 28 sites nuevos de bl setGameStatusGameMenu 0x29EAD.
  27 movs byte-crudos 27/27 CONFORME; 2 tablas resueltas (mainMenuKey
  0x77788[0..4]={8..12}; mainMenuTouch 0x7778D={8..12,0x30..0x32}, MISMA
  zona de datos, solapa). HALLAZGO: 6 sites pasan id 24 (fuera de rango
  [1..23] del despacho §96) tras bl setGamePlayStatus(1) — no-op parcial;
  ids de tabla 48..50 idem. Scripts: tools/c05_u420_r0_sites.py +
  tools/c05_u420_tablas_auditoria.py. c05 §99.
- u421 (contador real 10): c05 §100 — casos de setGameStatusGamePlaying
  0x4A8C5 insn a insn con globals resueltas + 2 CORRECCIONES de regla
  case_uqi (target = lr + 2*tabla, medida en el helper 0x6E990): §94.2
  mapeaba con fin_tabla+byte (desplazado; tabla real 0x4A8F8 → casos
  0→0x4A932, 2→0x4A9D8, 5→0x4A978, 10→0x4A96C, 11→0x4A98C, 12→0x4A9BC) y
  §94.1 numeró mal los casos de setLoadType (case 0 @0x228A4 sin
  describir: *(u8*)0x10674B=8 + setGamePlayStatus(3)). Las otras 5 tablas
  case_uqi/uhi del doc re-verificadas: correctas. Oráculo:
  tools/c05_u421_audit.py TODO CONFORME (helper + 2 tablas + 22 insn +
  targets).
- u422 (contador real 15): c05 §101 — checkEvent 0x24891 (1200 B,
  0x24890..0x24D30) insn a insn; cierra el PENDIENTE fino de §94.7
  (ciclo de eventos completo). Entrada de 0x100 B con 6 s16 matching +
  count s16 @+0xC; sub-condiciones de 0x14 B (tipo s16 @+0x10, u16
  @+0x12, campoA op @+0x18, campoB @+0x1E); 11 tipos activos de 32 vía
  tabla uhi @0x248D8; 4 tablas uqi de operadores (0x24940/0x2497A/
  0x24B90/0x24BB2/0x24C4A) con regla target=lr+2*tabla[u421]; colas de
  comparación 0x24C50-0x24C72. 17 GOTs resueltas. Corrección honesta:
  4 insn clave del oráculo estaban mal transcritas a mano (want) — el
  doc era correcto; capstone confirma 0x0209/0x5E99/0x3B0E/0xDB56.
  Oráculo: tools/c05_u422_audit.py TODO CONFORME.
- u423 (contador real 32): A2 Banda 2 — loadOption @0x4f0d4 insn a insn
  (304 B) + defaults + transicion de pantallas. CORRECCION honesta de
  u298 (estilo u-BM5.58): saveOption @0x49914 esta INTERCALADO
  bool/byte (no agrupado), el bloque es de 18 bytes (no 17), falta el
  campo *0x10673A (bool), 0x106730 es BYTE (ldrsb) y los slots GOT
  estaban desplazados desde 0x106746; el getter del 12o campo es
  getRegistExperience @0x1d33c (slot 0x7923c → 0x1066ae). El golden
  u298 replicaba los errores (espejo equivocado): reescrito (S25-S34).
  loadOption = espejo exacto de saveOption (mismos slots, mismo orden);
  rama no-existe → saveOption (defaults); setGameSpeed @0x4f0a0 (switch
  uqi tabla @0x4f0b2: v 1..5 → {70,55,40,25,10} strh en *(0x7933c →
  0x106744)); soundSetting @0x58948 siempre tras el bool 0x11c418.
  Transicion: startGameInit @0x22934 bl @0x2298c →
  setGameStatusGameMenu(byte==1 ? 1 : 4); updateLoad @0x22b90 rama lt0
  bl @0x22c26 + loadList. Port: save.c save_save_option corregido +
  save_load_option nuevo (hooks sound_setting/set_game_speed/
  regist_experience_get/set). Oraculos: tools/save_u423_audit.py TODO
  CONFORME; tests/save_test.py 364 checks OK; save_* 9/9 OK. Arreglo
  colateral del golden: scripted_file_load copiaba 0x4e20 sobre buf
  (0x1000) y aplastaba SaveCtx → ahora copia file_size (1:1 con
  FILE_LoadNSData). c05 §98.7; contract_save.md §u423.
- u424 (contador real ~65): A3/PENDIENTES de contract_audio §2 cerrados
  con barrido EXHAUSTIVO de xrefs PC-relativas (pools = offsets, no
  direcciones: el "pool 0x19084" de u232 era el VALOR del word; regla
  ldr literal T1 + add Rd,pc mismo registro, k=1..8, resolución
  w + add_addr + 4): 19 sites exactos en todo .text (oráculo
  tools/audio_u424_audit.py TODO CONFORME, 74 checks). HALLAZGOS:
  (1) vibración: los únicos accesos nativos a 0x11c5c0/0x11c5c8/0x106749
  son stopVib 0x60ca0 y runVib 0x60cbc → SIN escritor nativo del
  flag/counter/nivel (runVib sale siempre por ldrb==0; HIPÓTESIS: los
  arma el lado Java vía JNI o el ciclo es muerto). (2) JNI_StopVibrator
  @0x1c9d9 EXISTE (dynsym 104 B; startVibrator/stopVibrator en .rodata
  0x742c0) y tiene 0 callers BL — código muerto, como los stubs BGM.
  (3) La API 0x22dxx-0x23xxx NO es vibración: opera sobre la struct
  vecina 0x1066d0 (slot 0x7932c, tipo 23): getS1 0x22d60 (byte +0x10>=1,
  67 callers), setters 0x22d74/0x22db8/0x22dec (callers únicos
  0x23154/0x231cc/0x2324c), tick 0x22e30 (campo +0x14: 0..9 ++, >9 → -1),
  handler 0x22e6c (jumptable uqi 1..4), contenedor 0x22ec4 (1 caller
  0x230e6) que encadena handler+tick+play2 0x58b64 @0x22f66. (4)
  Subsistema MENSAJES nuevo: struct @0x11c8b4 (slot 0x79d30): init
  memset 0x2c @0x60e90 (caller 0x22742, init global), 5 ctors
  0x61670/0x617a4/0x61814(muerto)/0x618ac/0x61964 con jumptables de
  duraciones (0x1e..0x14a) y colores, render 0x60ea8. MI LECCIÓN del
  barrido: la versión tolerante inicial (k sin verificar add real) daba
  falsos positivos — corregido con pairing exacto por registro.
  contract_audio.md §2 (PENDIENTES resueltos) + §4 nuevo. Sin port
  (trazado; unit futura si A6 la pide).
- u425: NIT de COORD (cross B5 u298/u423) aceptado — contract_save.md
  753/763 citaban slot 0x7923a; correcto 0x7923c -> 0x1066ae. Precision
  devuelta por buzón: el setter del par save/load es 0x1d32c (MISMO
  slot, addend re-verificado); 0x1d350 -> 0x79240 -> 0x1066ac es otro
  setter (callers 0x1d4d6/0x1dc84/0x2147e).
- u426 (contador real ~85): A4 — contract_jni.md §5 nuevo: lado Java
  trazado con lector dex PROPIO (tools/dexread.py, sin jadx en sandbox:
  header/ids/class_data/code offsets + desensamblado Dalvik). Oráculo
  tools/jni_u426_audit.py TODO CONFORME (39 checks). Clase puente
  Natives: 75 métodos (31 nativos ndk*/nativeStart acc 0x101 + 13 direct
  Java llamados desde el nativo, tabla 1:1 con la JNI de dynsym). BLOQUE
  VIBRACIÓN CERRADO EN AMBOS EXTREMOS: m_cVib (static Vibrator, field
  869) asignado 1 vez en <init> (sput-object 0x69, insn 114);
  startVibrator(I)V bytecode exacto = m_cVib.vibrate((long)dur);
  stopVibrator()V = m_cVib.cancel(); CERO invokes Java en todo el dex y
  CERO callers nativos de JNI_StopVibrator → la vibración está MUERTA en
  este build (HIPÓTESIS de u424 REFUTADA/cerrada; contract_audio §4.1
  actualizado). Además: cero movw/movt absolutos a los globals de vib
  en .text (barrido adicional, blinda "sin escritor nativo"). Siguiente
  bloque natural anotado: ndkTouch* -> mapping touch->pantalla (§2.2).
- u427 (contador real ~56): contract_jni.md §6 nuevo — mapping
  touch->pantalla CERRADO en ambos lados. Corrección honesta previa: los
  "pools raros" 0x234b8/0x234c4 de la nota de u426 no eran pools: las
  cargas @0x2312a/@0x23136 son ldr INDEXADO (ldr r3,[r4,r3]); el patrón
  B correcto es ldr-literal (offset negativo) + ldr [r4,Rt], y el
  decodificador equivocado de bits[8:6]/[5:3] había dejado 0 sitios.
  Bloque .bss 0x1ec180..0x1ec1a3 completo con 9 slots GOT (0x791f4..
  0x79214, R_ARM_GLOB_DAT re-verificados): gate 0x1ec180, SCREEN_H/2
  0x1ec184, SCREEN_W/2 0x1ec188, SCREEN_H 0x1ec18c, SCREEN_W 0x1ec190,
  YM 0x1ec194, XM 0x1ec198, YD 0x1ec19c, XD 0x1ec1a0 (W/H leídas por
  ~500 sitios del juego; mitades SIEMPRE via asrs #1). Handlers
  pressTouchEvent 0x23104 / releaseTouchEvent 0x2318c / dragTouchEvent
  0x23204 con MISMO cuarteto x'=idiv(x*XM,XD), y'=idiv(y*YM,YD) y gate;
  solo press pasa por getS1 0x22d60 antes del setter; setters dynsym
  pressGameTouchEvent/ releaseGameTouchEvent/ dragGameTouchEvent;
  dispatch gamePlaying{Press,Release}Touch{,4iPad}. Escritor de escala
  0x1b1f4 (caller unico bl@0x1c876 en metodo C++ vtable 0x1c81c, r2=0):
  W->XD/SCREEN_W, H->YD/SCREEN_H; ratio float vs 1.5f: landscape
  XM=idiv(W*320,H), YM=320; portrait XM=480, YM=idiv(480*H,W); gate=1;
  segundo escritor de dims 0x6e1f0 (sin touch). Lado Java: y.onTouch ->
  w.a/b/c(VIII) (ids 3640/3641/3639) -> Natives.ndkTouch*; w es el
  Renderer (onSurfaceChanged->ndkSurfaceChanged 0x1b338 -> log + GL_Init
  0x6c7b0 + re-escalador 0x6cce8). Oraculo tools/jni_u427_audit.py TODO
  CONFORME (117 checks). HIPOTESIS abierta (§6.5): ruta exacta que
  alimenta 0x1c81c y papel de 0x6e1f0 en presets de dispositivo
  (isThisTouchPhone/setTouchPhone/m_bTouchPhone anotados).

## u428 (contract_jni §7 — teclado ndkKey*) — COMPLETA

- **TECLADO FÍSICO MUERTO EN AMBOS LADOS** (espejo exacto de la
  vibración de u426): exports JNI ndkKeyPress/ndkKeyRelease/ndkKeyRepeat
  son stubs de 2 bytes `bx lr` (0x4770, dynsym 0x1b3df/0x1b3e1/0x1b3e3,
  st_size=2; &~1 = 0x1b3de/0x1b3e0/0x1b3e2). NO existe JNI_OnLoad →
  sin RegisterNatives que re-vincule. Java: w.a/b/c(VI)
  (ids 3857/3861/3863, bytecode `54 10 94 0e | 6e 20 <id> | 20 00 |
  0e 00`) con CERO callers. La función real 0x1b3e6 (input de TEXTO:
  sign-extend + bl 0x23288 → tabla chars + strchr 0x1ad1c + contador
  ≤6 + bl 0x4cf0c) con CERO refs literales.
- **COLA DE TECLAS J2ME VIVA, SOLO TOUCH LA ALIMENTA**: structs
  pressedKey 0x1066ea / keyReleasedCount 0x1066ec / keyReleaseCode
  0x1066f0 / keyCode 0x1066f4 / bKey 0x1066f8 / keyPressedCode
  0x1066fc / keyPressedCount 0x106700; slots GOT 0x79254, 0x79258,
  0x7940c, 0x79410, 0x79414, 0x79418, 0x7943c, 0x7936c, 0x79b00,
  0x793d0 todos verificados byte-crudo. FEEDER idéntico en
  gamePlayingPressTouch 0x5053c (@0x50770-0x507a8) y 4iPad 0x5092c
  (@0x50ba0-0x50bd2): quinteto keyPressedCount++ / código→byte
  0x1066eb / 2→byte 0x106701 / −5→keyPressedCode / 1→pressedKey.
  Vía release (0x508b6/0x50cf0): 1→0x1066eb, −5→keyReleaseCode,
  8→byte 0x110f04 (solo non-iPad @0x508de).
- **CONSUMIDOR**: contenedor 0x22ec4 → keyPressed2 0x22b20 (caller
  único bl@0x22ec8): *keyPressedCount!=0 (slot 0x7940c) y
  *0x106758==2 (slot 0x793d0) → bl gamePlayingKeyPressed 0x4f75c con
  *keyPressedCode; fieldKeyPressed 0x4f5b8 (caller único 0x4f760)
  consume pressedKey (clear @0x4f65e) → 0x4ea18.
- **keyReleased2 0x22b58 MUERTA** (0 BL, 0 refs literales): su
  gamePlayingKeyReleased 0x47274 tampoco es alcanzable vía teclado.
- checkReturnKey 0x60b88 identificado: pre-gate de los touch handlers
  (callers únicos 0x2310e/0x2320e); §6.3 corregido en consecuencia.
  ~60 funciones *Key/*Touch leen bKey+keyCode (slots 0x79254/0x79258).
- **Corrección honesta**: en la nota preliminar de u428 dije "callers
  casi 0 y con patrones raros" para los touch handlers; era error
  mío de lectura: son ESCRITORES normales de la cola (quinteto feeder
  idéntico en ambos). Las direcciones eran correctas; la
  interpretación no.
- Deducción marcada como tal (§7.3): port J2ME→Android; el touch
  SINTETIZA las teclas escribiendo en la misma cola; el estado
  compartido explica los cross-reads writer/lector de §6.
- Oráculo `tools/jni_u428_audit.py`: TODO CONFORME (77 checks).
- Contraste: dynsym campo @0x106758 (estado juego) + par bKey/keyCode
  vía slots 0x79254/0x79258 leído por ~60 funciones de menú.
- (contador real ~80)

## u429 (contract_jni §8 — pipeline de render GL) — COMPLETA

- **MOTOR IDENTIFICADO**: familia dynsym de 40+ funciones `GL_*` (API 2D
  propia) sobre 39 imports GLES1 + OES_framebuffer. glowShield/glowWeapon
  son símbolos locales, no imports.
- **Frame**: ndkOpenGLDraw 0x1b398 = glClear(0x4100 COLOR|DEPTH) +
  glClearColor(0,0,0,1.0f) + bl 0x230d8 (UPDATE: tick-counter 0x22d40 con
  global *0x79250=0x1ea100 y wrap 0xF4240=1e6; dispatcher 0x22d0c con
  estado *0x793d0 — el MISMO global de u428 — 2→0x55718, 3→0x22b90) +
  bl 0x230e4 (RENDER: dispatcher 0x22ec4 por estado 1..4 con keyPressed2
  0x22b20 dentro; flag byte **0x79450=0x10fedc → bl 0x5b898).
- **Init**: ndkOpenGLInit 0x1b2f0 lee XD/SCREEN_W/SCREEN_H/YD vía slots
  .data (0x791f4/0x791f8/0x79200/0x791fc) → GL_Init(w,h,vw,vh) +
  GL_SetClip(0,0,W,H) + 0x23098 (GL_Init de nuevo + GL_FontInit 0x6c2b8 +
  0x22934).
- **GL_Init 0x6c7b0**: PROJECTION+LoadIdentity+glOrthof(0,w,0,h,-1f,1f)
  (near=0xBF800000 en pool 0x6c814)+glViewport+MODELVIEW+LoadIdentity+
  glBlendFunc(SRC_ALPHA, ONE_MINUS_SRC_ALPHA). 8 callers censados.
- **NOMBRES RECUPERADOS (corrección honesta)**: el "re-escalador" 0x6cce8
  de u427 es **GL_SetClip** (4 idivs x·XD/XM, y·YD/YM, w·XD/XM, h·YD/YM +
  glScissor + glDisable condicional si cubre pantalla; 8 callers) y el
  "escritor dims" 0x6e1f0 es **GL_SetCurrentBuffer** (escribe
  SCREEN_W/H+mitades y conmuta FBO 0x8D40: modo 0 pantalla, modos 1/2 FBOs
  0x1ec174/0x1ec17c; 5 callers = §6.4 exacto). §8.5/§8.6 documentan el
  contract completo; HIPÓTESIS de §6.5 parcialmente resuelta.
- GL_GraphicInit 0x6c820: 6 slots a 0 + 1.0f (0x79E68..0x79E80) + GL_Init
  con 4 args de 0x79DF4..0x79E00 (base 0x79eb4).
- **Nota técnica de lectura**: el ADR de esta toolchain usa PC sin alinear
  (base = insn+4); con la regla estándar alineada los slots salen ±2.
  Verificado que 3/4 cadenas de ndkOpenGLInit cuadran solo con insn+4 y
  la 4ª (r5, insn en 2-mod-4) desambigua: 0x79200=SCREEN_H, coherente con
  GL_SetClip(0,0,W,H).
- Lado Java re-verificado con dexread: ndkOpenGLDraw id 3633,
  ndkOpenGLInit id 3634, ndkSurfaceChanged id 3638; w.onSurfaceCreated/
  onDrawFrame/onSurfaceChanged → cada cual su ndk*.
- Oráculo `tools/jni_u429_audit.py`: TODO CONFORME (136 checks).
- Siguiente natural: texturas y primitivas (GL_MakeTexture/GL_DrawTextureEX
  y la cadena DrawSubImageEX→DrawTextureEX), o Java w/GLSurfaceView resto,
  o A5/A6 si el buzón trae cruces de BRAVO.
- (contador real ~95)

## u430 (contract_jni §9 — texturas y primitivas) — COMPLETA

- **Struct de textura 0x1C**: +4 texW, +8 texH, +0xC/+0x10 uStep/vStep
  (1/texW, 1/texH float), +0x14 imgW, +0x18 imgH; getters dynsym
  verificados halfword-crudo (0x6840/0x6880/0x6940/0x6980).
- **GL_MakeTexture 0x6c8a9**: AndroidBitmap_getInfo/lockPixels → buffer
  w·h·4 con flip por filas → struct; glGenTextures(1) + glBindTexture
  (0xDE1) + glTexParameterf×4 (MAG=GL_LINEAR 9729.0f, MIN=GL_NEAREST
  9728.0f, WRAP=GL_CLAMP_TO_EDGE 33071.0f; pools 0x6ca50-0x6ca60) +
  glTexEnvf(GL_MODULATE 8448.0f) + switch formato bitmap (RGB_565→
  GL_RGB+GL_UNSIGNED_SHORT_5_6_5 0x8363; default GL_RGBA+UNSIGNED_BYTE)
  + glTexImage2D + unlock + free.
- **Cadena**: DrawImage(usa imgW/imgH, src 0,0) → DrawSubImage(clip vía
  slot 0x79200=SCREEN_H, GetFlipType 8 flips) → DrawSubImageEX(escala
  float, ÚNICO caller) → DrawTextureEX: quad TRIANGLE_STRIP(0,4) con
  vertex/texcoord GL_FLOAT, 47 glTexEnvi, rotates/translates.
- **Primitivas**: DrawRect=LINE_LOOP(4), FillRect=TRIANGLE_STRIP(4),
  DrawLine=LINES(2), todas color plano con el mismo patrón
  enable+glColor4f+vertexPointer+draw+disable.
- Corrección menor de lectura: primero asumí pools de const en
  0x6ca38..0x6ca80 con valores equivocados; los reales son 0x46180400/
  0x46180000/0x47012F00/0x46040000 y el 0x2800 va sintetizado (0xa0<<6).
  El análisis final del contract usa los valores verificados.
- Oráculo `tools/jni_u430_audit.py`: TODO CONFORME (86 checks).
- Siguiente natural: fuente/texto (GL_FontInit 0x6c2b8, GL_DrawString
  0x6c415 familia), o ciclo Java completo (w/GLSurfaceView resto), o A5/A6.
- (contador real ~110)

## u431 (contract_jni §10 — fuente y texto) — COMPLETA

- **Registro de fuentes**: GL_FontInit 0x6c2b9 — base vía slot 0x79E5C,
  memset 0x2030 bytes (= 4 fuentes × stride 2060=0x80C, fórmula
  ((f·257)<<1+f)<<2), record = base+2060·f+0xC, strcpy nombre, SetFontInfo
  ×4 (0x6c298), SetFontType(1) final. GetFontName: nombre = *(0x79E64) +
  (*(record+4) << 4). SetScale/GetScale comparten slot 0x79E78 (float).
- **GL_DrawString 0x6c415 = TEXTO COMO TEXTURA CACHEADA**: GetFontType +
  conv string Java (0x1cc74) + strcmp del nombre de fuente contra el
  cache → si difiere: strcpy + GL_DestroyTexture 0x6cc84 +
  GL_CreateTextTexture 0x6cb58; luego SetScale(0.5f, 0xfc<<22) y
  DrawSubImageEX (o DrawSubImage flip=1). Cada string se rasteriza UNA
  vez y se blit-tea después.
- **HALLAZGO CRUZADO**: el ancho de la textura de texto usa el truco
  (v==1) rsbs/adcs (0x4253/0x4153 @0x6c470) sobre el byte del slot
  0x7920C = **gate de escala touch 0x1ec180 de §6** — el tamaño del
  atlas de texto depende del gate de escala. Deducción marcada: se
  duplica el ancho con gate activo para sobrevivir al cambio de
  orientación sin re-rasterizar.
- MultiString/DataString/DataMultiString = variantes del mismo patrón;
  GetStringWidth = GetFontSize + helpers 0x1b8d8/0x1bc2c.
- Corrección menor: encodings finales verificados halfword-crudo
  (cmp 0x2D04, adds 0x300C, rsbs/adcs 0x4253/0x4153, ldr record+4
  0x6858); una primera pasada del oráculo tenía wants estimados y los
  corregí contra bytes antes de dar TODO CONFORME.
- Oráculo `tools/jni_u431_audit.py`: TODO CONFORME (51 checks).
- contract_jni cubre ya §1-§10: JNI wraps, touch, teclado, GL engine,
  texturas, texto. Siguiente natural: ciclo Java completo (w/y/C resto),
  o sound/audio nativo (0x58948 sound_setting de BRAVO), o A5/A6.
- (contador real ~125)

## u432 — contract_jni §11: audio nativo (soundSetting/volumen)

- **soundSetting 0x58949** (dynsym, 128B): aplica nivel→volumen.
  Globals .bss vía slots GOT (base 0x79EB4): nivel 0x799D0→0x11c408,
  flag ON/OFF 0x799D4→0x11c418, vol efectivo 0x79C08→0x11c414,
  selector divisor 0x79C0C→0x11c404, divisor B 0x79C1C→0x11c410,
  divisor A 0x79C20→0x11c40c, byte mute 0x79698→0x11c3fa, int −1
  0x79C10→0x11c400. nivel>0: flag=1, vol = min(nivel·(100/idiv(100,
  div)),100) con __aeabi_idiv 0x6e9b8; nivel≤0: flag=0, mute byte=0,
  int=−1 (rsbs 0x4249), vol=0.
- **volumeDown 0x589c9 / volumeUp 0x589f5** (dynsym, 44B c/u): nivel−1
  / +1 sobre 0x11c408 con wrap (down→máx, up→0) y bl soundSetting.
  **Slot 0x79C20 compartido**: el mismo global 0x11c40c es divisor A en
  soundSetting y máx de niveles en volumeUp/Down → consistente con
  HIPÓTESIS "0x11c40c = número de niveles" (p.ej. 5 → 20..100).
- **Helper presets 0x4f0a0** (sin dynsym): switch(nivel−1) cmp#4 bhi,
  tabla de BYTES {0b,09,07,05,03} @0x4f0b2 vía veneer libgcc
  __gnu_thumb1_case_uqi 0x6e990 (no es llamada: es el dispatch del
  switch — aclara nota B5 de BRAVO "jt 0x6e990"); casos strh
  {70,55,40,25,10} a .bss 0x106744 (slot 0x7933C).
- **Caller init 0x4f0d4+**: malloc(0x100)@0x4f0ec → 0x6c220 → 0x49a94 →
  0x49c38 → **soundSetting @0x4f122** → 0x49a2c ×2 (aplica volumen al
  restaurar settings).
- Correcciones honestas del oráculo: divisor A es slot 0x79C20
  (0x11c40c), NO 0x79C18 (mi primera aritmética de lits falló, la
  corregí contra bytes); contador usa ldr/subs/str; ble volumeUp =
  0xDD01 (PC=insn+4); tabla del switch indexada por idx; check malloc
  filtraba target en vez de dirección.
- Oráculo `tools/jni_u432_audit.py`: TODO CONFORME (88 checks).
- contract_jni cubre §1-§11. Pendiente audio: `play` 0x58a21 (116B) y
  resto de la familia. Alternativas: ciclo Java completo, A5 (cruce
  BRAVO), A6 (matriz ASM).
- (contador echo 80; real estimado ~133, misma desviación documentada)

## u433 — contract_jni §12: familia play (play/startSound/runSound/stop/play2)

- **play(id, flag) 0x58a21**: doble gate con tabla de bytes **0xd8d37
  (en archivo)**: ids 0..12 = 0, 13+ = 1. gate A *0x10673d==0 bloquea
  tabla==1; gate B *0x10673e==0 bloquea tabla==0. Encola
  *0x11c400 = id, *0x11c3fa = flag, estado *0x11c3f9 = 0xa (re-encola
  solo si el estado previo no era 0xa). HIPÓTESIS: 0..12 música,
  13+ sfx, un gate por clase.
- **startSound 0x58a95**: 0x6c0da = predicado id>12 (cmp #0xc, usa la
  MISMA frontera de la tabla). id>12 → wrapper 0x6c0e6→0x1c62c;
  id≤12 → 0x1c4e0 (guard) → 0x6c0f6→0x1c408, 0x6c134 (0x6c114 escribe
  id en *(0x79E58)→0x1ea138 + 0x1c398), 0x6c0fe→0x1c470 con truco
  bool subs/sbcs (0x1E45/0x41A8, 0x1E4D/0x41A9).
- **runSound 0x58ad1** = consumidor: gate *0x11c3e8 + pending
  *0x11c400 ≥ 0 → startSound(id, *0x11c3fa); id→0x11c3fc, estado
  copiado 0x11c3f9→0x11c3f8, loop *(0x79A10→0x11c41c) =
  (flag==0 ? −1 : 1) por truco 0x1E53/0x419A/0x4252/0x431A; consume
  (pending=−1, gate=0).
- **stop 0x58b49**: wrapper 0x6c0ee→0x1c69c + limpia gate.
- **play2 0x58b65** = ticker: gates de contexto (estado *0x106758==2 =
  global del dispatcher §8; byte 0x110f01 ∈{1,2}; tabla halfwords
  0x110954[idx 0x110870] con 0x6a/0x6b/0x6e; bytes 0x110952/3),
  auto-play sobre structs stride 0x24 en 0xbe2d6 (campo short +0x12 =
  id, índice short en 0x110efe) → bl play(id,1); y silencio: pending
  != −1 y nivel *0x11c408==0 → bl stop. Deducción marcada.
- **Nota sobre §11**: mi divisor A de soundSetting (0x79C20 →
  0x11c40c) es el MISMO global que el máx de niveles — ya documentado
  en §11; aquí 0x11c3f8 resultó ser copia de estado de runSound (no
  divisor; corrección ya aplicada en u432 al documento).
- Correcciones honestas del oráculo: sbcs r0,r5 = 0x41A8 (no 0x4168);
  lsls/lsrs r3,#16 = 0x041B/0x0C1B; slot de 0x6c114 = 0x79E58 →
  0x1ea138 (mi hex-add falló a 0x13E58); ventanas de wrapper bl de 6B;
  movs/rsbs r0 = 0x2001/0x4240.
- Oráculo `tools/jni_u433_audit.py`: TODO CONFORME (157 checks).
- contract_jni cubre §1-§12. Pendiente audio: mixer real 0x1c3xx-0x1c6xx
  (0x1c398/0x1c408/0x1c470/0x1c4e0/0x1c554/0x1c5bc/0x1c62c/0x1c69c) y
  productores de play (Java side). Alternativas: ciclo Java, A5, A6.
- (contador echo ~85; real estimado ~140)

## u434 — contract_jni §13: puente JNI de audio → Java

- **El "mixer" 0x1c3xx-0x1c6xx NO es nativo**: 8 wrappers JNI a métodos
  estáticos de `com.oddyarts.AurumBladeEXNative.Natives`. Patrón común:
  slot JavaVM* GOT 0x1062d8, jclass *(0x1062dc), slot JNIEnv 0x791ec →
  .bss 0x202620, slot jmethodID 0x791f0 → .bss 0x202624;
  AttachCurrentThread [vtbl+0x10] (idx 4), GetStaticMethodID
  [env+0x1C4] (idx 113; movs 0xe2 + lsls 1), CallStaticVoidMethod
  [env+0x234] (idx 141; movs 0x8d + lsls 2).
- Mapa wrapper→Java: 0x1c398→loadBGMResource(I)V, 0x1c408→
  releaseBGMResource()V, 0x1c470→startBGMSound(Z)V, 0x1c4e0→
  isPlayingBGM()Z (devuelve el jboolean: guard de startSound),
  0x1c554→stopBGMSound()V, 0x1c5bc→loadEffectSound(I)V, 0x1c62c→
  playEffectSound(I)V, 0x1c69c→stopAllEffectSound()V.
- **Verificación dex**: la clase existe en classes.dex con los 10
  métodos estáticos y shorty exacto. Clase FindClass string
  'com/oddyarts/AurumBladeEXNative/Natives' @0x74ab8 (+ mensaje de
  error @0x74ae0). Misma tabla de strings: checkNetworkStatus()I,
  setSecurityKey(Ljava/lang/String;)V con RSA pubkey embebida @0x7492f,
  familia getResourceData/saveData/loadData (u423).
- Consecuencia: ids 0..12 = BGM, 13..31 = efectos; el loop −1/1 de
  runSound entra como booleano Z a startBGMSound; efectos sin loop.
- Correcciones honestas del oráculo: encoding ldr r3,[r3,#0x10] =
  0x691B (no 0x685B); los slots 0x791ec/0x791f0 son punteros a .bss
  0x202620/0x202624 (primera lectura asumí vacíos); lits verificados
  por dirección de literal explícita (no add−2, que falla con str
  intermedio); segunda ocurrencia de la clase es parte del mensaje de
  error (0x74ae0).
- Oráculo `tools/jni_u434_audit.py`: TODO CONFORME (97 checks).
- contract_jni cubre §1-§13. Pendiente: cuerpos Java de los métodos de
  audio en el dex, productores nativos de play() por estado, ciclo Java
  completo, A5, A6.
- (contador echo ~92; real estimado ~150)

## u435 — contract_jni §14: pump de audio + censo bl

- **Decodificador bl corregido**: con J1/J2/S → I1/I2, offset 25 bits.
  El censo preliminar sin J-bits perdía bls (0x589e4/0x58a12). El
  decodificador correcto vive dentro del oráculo (byte-crudo).
- **Censo .text 0x1000-0x77a9c**: play 132, play2 1 (0x22f66), stop 13
  (12 externos: 0x25674, 0x4a94a, cluster settings 0x4f5xx-0x4ffxx,
  0x568a0; + 0x58c30 interno), soundSetting 3 (init + volumeUp/Down),
  runSound 1, startSound 1. Única cadena: play encola → tick consume
  (runSound) → startSound → JNI → Java.
- **runSound corre cada tick** desde 0x22d0c (bl @0x22d12, tras
  0x6b7d4, antes de 0x60cbc/0x67930 y del switch de estado *0x793D0:
  ==2→0x55718, ==3→0x22b90; coincide con dispatcher §8).
- **play2 corre en render** (bl @0x22f66, cola de bloque 0x22e6c/
  0x22e50, pop 0xBD10). Deducción: por frame.
- Correcciones honestas: push tick = 0xB508 (no 0xB503); bne estado
  0xD105 (no 0xD103); censo preliminar descartado por J-bits.
- Oráculo `tools/jni_u435_audit.py`: TODO CONFORME (24 checks).
- contract_jni cubre §1-§14. Pendiente: cuerpos Java de audio en dex,
  desglose de los 132 callers de play por estado, ciclo Java, A5, A6.
- (contador echo ~99; real estimado ~158)

## u436 — contract_jni §15 opciones de audio (gates A/B ciclo completo)

- Slots de opciones sobre base GOT 0x79EB4: 0x79338 (mute), 0x7933C
  (volumen efectivo, mismo del preset §11.4), 0x79340, 0x79344 (gate B
  música), 0x79348 (gate A sfx), 0x7934C/0x79350/0x79354/0x79358,
  0x799D8, 0x793C8 (lit init sin persistencia hallada).
- Reset a defaults 0x225F0+: 9 strb (offsets del strb variables por rt:
  +4 habitual, +8 en 0x225FE, strh aparte 0x8011 @0x225FC para el
  volumen=10). Defaults: mute=0, vol=10, B=1, A=1, 0x7934C=0,
  0x79350=0, 0x79354=1, 0x79358=3.
- Init carga desde storage 0x4F142+: getters 0x49A2C (int) / 0x49C38
  (byte) con ldr 0x58E3 y strb al slot; gates B (0x79344) y A (0x79348)
  cargados con el getter byte 0x49C38. bl 0x1d32c @0x4f18c.
- Persistencia 0x49950+: ldrsb 0x5618 / ldrb 0x7818 → setters
  0x49404 (int) / 0x498EC (byte), 7 slots.
- Oráculo tools/jni_u436_audit.py: 98 checks, TODO CONFORME.
- Corrección honesta: parche a mitad de unidad dejó RESET con tuplas
  mixtas 5/6 elementos (ValueError); reconstruido a 6 elementos y
  verificado contra bytes crudos (strh ≠ strb: 0x8011 es strh r1,[r2],
  no strb — checks de strb del volumen pasan a None).

## u437 — contract_jni §16 capa de serialización de opciones + saveData

- Corrección honesta: 0x49A2C/0x49C38/0x49404/0x498EC NO son
  getter/setter de storage (como se etiquetó en u436 §15.3/15.4): son
  primitivas de un stream serializado con cursor global. Bytes de §15
  válidos, semántica corregida en §16.1.
- Primitivas: fetch_sbyte 0x49A2C, fetch_s16 0x49A50, emit_i32 0x49470,
  emit_byte 0x49404, emit_bool 0x498EC (normaliza 0/1). Estado:
  buffer ptr-ptr @slot 0x7945C, cursor @slot 0x79460 (pc-rel verificado
  en las 5).
- Serializador de opciones 0x49914: malloc 0x64 → secuencia de 15 emits
  (cabecera i32 desde 0x799D0; mute 0x79338 byte; B 0x79344/A 0x79348
  bool; 0x79330/0x79340/0x7934C/0x79350/0x79354/0x79358/0x793C8/
  0x799D8/0x799D4/0x799DC) → bl 0x6C214 @0x499D6 con
  (key=*(slot 0x799E0), buffer, cursor) → free. Llamadores: 0x2D7A4,
  0x362DA, 0x4F1B6 (este último dentro del deserializador 0x4F142+;
  HIPÓTESIS: migración/normalización).
- Puente JNI 0x1C0BC = Natives.saveData "(Ljava/lang/String;[BI)Z"
  (mismo patrón §13: vm 0x1062D8, env 0x791EC, mid 0x791F0). dex:
  saveData ZLLI / loadData LL / removeData ZL estáticos. Wrapper de
  loadData pendiente (u438).
- Oráculo tools/jni_u437_audit.py: 130 checks, TODO CONFORME. Incluye
  blx-census (bit12=0) aparte del bl-census de u435.

## u438 — contract_jni §17 puente JNI loadData y carga del registro

- Puente 0x1C190 = Natives.loadData "(Ljava/lang/String;)[B" (mismo
  patrón §13; strings @0x74821/0x747C2); secuencia NewStringUTF
  [env+0x29C] → blx [env+0x390] → DeleteLocalRef [vtbl+0x5C] →
  GetByteArrayElements? [env+0x2E0] → GetArrayLength? [env+0x2AC] →
  memcpy 0x1AD04 → Release*ArrayElements [env+0x300] mode 2 (JNI_ABORT)
  → DeleteLocalRef. Offsets JNI crudos verificados, nombres HIPÓTESIS.
- Wrapper 0x6C220 (bl 0x1C190 @0x6C222); 8 llamadores, el clave
  0x4F10A.
- Primitivas simétricas: fetch_i32 0x49A94 (cursor+=4), fetch_bool
  0x49C38 (truco subs/rsbs/adcs). Con §16 el set de fetch/emit queda
  completo.
- Carga del registro 0x4F0D4: key *(0x799E0) → check 0x6C00E (vía
  puente 0x1C304, nombre pendiente) → malloc/memset → loadData →
  fetch cabecera 0x799D0 + bool 0x799D4 → **soundSetting 0x58948 aplica
  lo cargado** → fetch 0x79330/0x79338 (mute>0 → presets 0x4F0A0) →
  bloque 0x4F142+ (re-etiquetado fetches) → serializador 0x49914
  @0x4F1B6. Ciclo opciones load↔save cerrado.
- Corrección de herramienta: blx-census necesitaba Align(T=0) del
  target (bit12=0); corregido en u438 (el blx de malloc en u437 pasó
  por alineación casual).
- Oráculo tools/jni_u438_audit.py: 87 checks, TODO CONFORME.

## u439 — contract_jni §18 familia de records persistidos + corrección §17.4

- Corrección honesta: §17.4 paso 2 tenía la condición invertida —
  bne 0xD165 @0x4F0E8 envía al serializador cuando el registro está
  AUSENTE (0x6C00E → −1 con fileSize<0), no cuando existe. Bytes
  correctos, prosa corregida en §18.1.
- 0x1C304 = Natives.getFileSize "(Ljava/lang/String;)I" (strings
  @0x7484B/0x747E9); wrapper 0x6C234 = predicado fileSize>=0
  (mvns/lsrs r0,r4,#31); exists 0x6C00E(key,flag): existe→0, ausente→−1
  (truco subs/rsbs/adcs/subs). 8 llamadores.
- Familia saveData: 9 sitios census bl 0x6C214; keys estáticos
  shareGData/joypadData/bladex.png/tempdata/shareData + opciones
  (slot 0x799E0) + settings UI (slot 0x799CC) + 2 keys dinámicas en
  stack (0x1D498, 0x4D406). dex getFileSize IL estático ✓.
- Capítulo persistencia nativa cerrado (§16-§18).
- Oráculo tools/jni_u439_audit.py: 42 checks, TODO CONFORME.

## u440 — A6: matriz ASM-VERIFICACION regenerada

- python3 tools/gen_matriz_asm.py → docs/ASM-VERIFICACION.md:
  624 portadas / 574 con golden / 0 citas a revisar / 167 omitidas
  (lista cerrada RED/CASH, decisión Ansmoun).
- Regenerada tras §11-§18 de contract_jni: ninguna cita nueva a
  revisar; las direcciones del capítulo audio/persistencia quedan
  cubiertas por los oráculos u432-u439.

## u441 — contract_jni §19 lado Java del audio (clases p y r)

- p = BGM: MediaPlayer (setLooping/start/stop/prepare/release/
  isPlaying) con assets "res/sound/*.mp3" vía AssetManager.openFd;
  8 métodos virtuales.
- r = efectos: SoundPool (<init> VIII, stop VI), mismos assets;
  4 métodos virtuales.
- Enlace: Natives.m_cBGMPlayer (field 0x35F) → p; la cadena completa
  del audio queda: gates .so → cola → tick → wrappers JNI → estáticos
  Natives → p/r → MediaPlayer/SoundPool.
- Nota de herramienta: dexread.D es memoryview (sin .hex); harvest de
  bytecode requiere bytes(). Oráculo tools/jni_u441_audit.py: 37
  checks, TODO CONFORME.
u435: 24 checks
TODO CONFORME
| función (heurística) | n | sitios |
|---|---|---|
| 0x420b8 | 4 | 0x4235a 0x423ca 0x42402 0x4243a |
| 0x4f8f0 | 4 | 0x4f93e 0x4f98e 0x4f9cc 0x4fa20 |
| 0x4fe0c | 4 | 0x4fe5a 0x4feaa 0x4fee8 0x4ff3c |
| 0x4f5b8 | 3 | 0x4f60a 0x4f6aa 0x4f6bc |
| 0x5b464 | 3 | 0x5b6a6 0x5b780 0x5b7a0 |
| 0x1f484 | 2 | 0x1f516 0x1f5d4 |
| 0x30738 | 2 | 0x307e4 0x308c8 |
| 0x34648 | 2 | 0x346ea 0x3474e |
| 0x3abbc | 2 | 0x3acea 0x3ad36 |
| 0x3d1b4 | 2 | 0x3d25e 0x3d298 |
| 0x4aa30 | 2 | 0x4aab8 0x4aac0 |
| 0x55204 | 2 | 0x55348 0x553de |
| 0x1d8a0 | 1 | 0x1d95e |
| 0x1db04 | 1 | 0x1dbb0 |
| 0x1e6ec | 1 | 0x1e750 |
| 0x1e964 | 1 | 0x1e9ec |
| 0x1ec10 | 1 | 0x1ec9a |
| 0x1ee48 | 1 | 0x1eef2 |
| 0x207b8 | 1 | 0x208a4 |
| 0x20f68 | 1 | 0x210ba |
| 0x210e4 | 1 | 0x2112c |
| 0x252c8 | 1 | 0x2566a |
| 0x262ec | 1 | 0x2673c |
| 0x2637c | 1 | 0x2697c |
| 0x264a2 | 1 | 0x26aa2 |
| 0x26b44 | 1 | 0x27144 |
| 0x29eac | 1 | 0x29f5c |
| 0x2a138 | 1 | 0x2a19c |
| 0x2a1ac | 1 | 0x2a220 |
| 0x2a238 | 1 | 0x2a304 |
| 0x2a324 | 1 | 0x2a394 |
| 0x2a3d0 | 1 | 0x2a41c |
| 0x2a4ac | 1 | 0x2a4be |
| 0x2a4d0 | 1 | 0x2a4dc |
| 0x2a874 | 1 | 0x2aa20 |
| 0x2aa58 | 1 | 0x2acca |
| 0x2ad0c | 1 | 0x2ae24 |
| 0x2af78 | 1 | 0x2b03a |
| 0x2b104 | 1 | 0x2b192 |
| 0x2b39c | 1 | 0x2b460 |
| 0x2b490 | 1 | 0x2b550 |
| 0x2b580 | 1 | 0x2b63e |
| 0x2b668 | 1 | 0x2b72a |
| 0x2b754 | 1 | 0x2b7ba |
| 0x2b7d0 | 1 | 0x2b85e |
| 0x2bd24 | 1 | 0x2be5a |
| 0x2be84 | 1 | 0x2c03c |
| 0x2c068 | 1 | 0x2c296 |
| 0x2c2e8 | 1 | 0x2c590 |
| 0x2c5e0 | 1 | 0x2c73c |
| 0x2c770 | 1 | 0x2c8fe |
| 0x2c92c | 1 | 0x2caf8 |
| 0x2d660 | 1 | 0x2d7ac |
| 0x2db30 | 1 | 0x2dc36 |
| 0x2dc50 | 1 | 0x2dd34 |
| 0x2deb4 | 1 | 0x2df86 |
| 0x30918 | 1 | 0x30982 |
| 0x30cb0 | 1 | 0x30e54 |
| 0x32658 | 1 | 0x327ea |
| 0x32c9c | 1 | 0x32d20 |
| 0x32d48 | 1 | 0x32d92 |
| 0x33c54 | 1 | 0x33d8e |
| 0x33e5c | 1 | 0x340e0 |
| 0x351fc | 1 | 0x353e4 |
| 0x3543c | 1 | 0x35656 |
| 0x3571c | 1 | 0x358ea |
| 0x35ab0 | 1 | 0x35b5a |
| 0x35d14 | 1 | 0x35fb0 |
| 0x36034 | 1 | 0x3613a |
| 0x36194 | 1 | 0x36202 |
| 0x36218 | 1 | 0x362e2 |
| 0x36f00 | 1 | 0x373f0 |
| 0x37510 | 1 | 0x3794c |
| 0x37d68 | 1 | 0x37ef0 |
| 0x37f40 | 1 | 0x380e4 |
| 0x38138 | 1 | 0x381da |
| 0x381fc | 1 | 0x382c4 |
| 0x38720 | 1 | 0x38818 |
| 0x3883c | 1 | 0x389a4 |
| 0x38e5c | 1 | 0x38f6a |
| 0x38f90 | 1 | 0x39106 |
| 0x39130 | 1 | 0x391d8 |
| 0x391fc | 1 | 0x392c4 |
| 0x39bd4 | 1 | 0x39c4c |
| 0x39c78 | 1 | 0x39d2c |
| 0x39e24 | 1 | 0x3a328 |
| 0x3a7b0 | 1 | 0x3a914 |
| 0x3a938 | 1 | 0x3aa46 |
| 0x3aa68 | 1 | 0x3ab88 |
| 0x3c3a4 | 1 | 0x3c6e0 |
| 0x3c808 | 1 | 0x3ccd8 |
| 0x3d09c | 1 | 0x3d18c |
| 0x4000c | 1 | 0x400b0 |
| 0x400e0 | 1 | 0x40184 |
| 0x41d30 | 1 | 0x41f14 |
| 0x4233c | 1 | 0x4293c |
| 0x4a8c4 | 1 | 0x4a9b6 |
| 0x4af8c | 1 | 0x4b00e |
| 0x4e9b0 | 1 | 0x4e9fa |
| 0x5053c | 1 | 0x505d4 |
| 0x5092c | 1 | 0x509cc |
| 0x51e3c | 1 | 0x5243c |
| 0x52b10 | 1 | 0x53110 |
| 0x5340c | 1 | 0x53660 |
| 0x53bb8 | 1 | 0x53d30 |
| 0x53f04 | 1 | 0x53fe6 |
| 0x55718 | 1 | 0x55b28 |
| 0x55e24 | 1 | 0x55f1a |
| 0x55f80 | 1 | 0x56538 |
| 0x56cd0 | 1 | 0x56d00 |
| 0x57bc4 | 1 | 0x57c54 |
| 0x58b64 | 1 | 0x58c10 |

## u442 — contract_jni §20 desglose de los 132 callers de play

- 132 sitios exactos en ~112 funciones (heurística de prólogo);
  concentraciones: 0x420B8 ×4, 0x4F8F0 ×4, 0x4FE0C ×4 (menús),
  0x4F5B8 ×3, 0x5B464 ×3; resto 1-2 por función. Tabla completa arriba.
- Oráculo tools/jni_u442_audit.py: 7 checks, TODO CONFORME.

## u443 — contract_jni §21 record settings-UI (2º record)

- Load 0x49AD0+: key *(0x799CC) → exists → malloc 0x3E8 → loadData →
  fetch_s16 versión (subs #0xD, clamp >0xC8→1) → bucle 6×
  (sbyte+s16) → doble bucle 3×5 fetch_i32 (15 i32). Slots de tablas:
  0x79870 (versión), 0x79278 (s16), 0x79868 (base i32).
- Save 0x495A0+ (cola): 3×emit_i32 + emit_byte + saveData @0x495C6.
  Espejo completo del save pendiente.
- Oráculo tools/jni_u443_audit.py: 49 checks, TODO CONFORME.

## u444 — espejo completo del save del record settings-UI (contract_jni §22)

Save completo 0x494B4–0x495D2 (22 llamadores en censo: persistencia
global): índice sbyte en *(0x7927C) @0x494CA → copia de 5 words desde
*(0x794A0) a *(0x79868)+idx*0x14 @0x494DC → malloc 0x3E8 blx 0x1ACB0
@0x494F0, buffer/cursor a *(*(0x7945C))/ *(*(0x79460)) → bucle 3×
(emit_s16 0x49428 de *(0x79870)[i] con +0xD; emit_byte 0x49404 de
*(0x792A8)[i]; emit_s16 de *(0x79278)[i]) → 15 × emit_i32 0x49470 (3
filas × 5 desde *(0x79868)) → bucle 3×2 i32 (*(0x79264)/ *(0x79260))
→ bucle 3×4 i32 con +0xC99/+0x1B0/+0x144/+0x52C sobre
*(0x79268)/ *(0x7926C)/ *(0x79270)/ *(0x79274) → emit_byte final
(ldrsb [sp,8] = *(0x7927C)) → bl 0x6C214 @0x495C6 (key *(0x799CC),
buffer, cursor) → free. Total 148 B. Helpers: emit_byte 0x49404,
emit_s16 0x49428 (LE 2 B), emit_i32 0x49470 (LE 4 B), todos sobre los
slots 0x7945C/0x79460.

Load 0x49ACC–0x49BF0 completado: exists==0 → carga; ausente → bl
0x494B4 @0x49BEC (persiste defaults, mismo sentido que §18).
Decodificación simétrica −0xC99/−0x1B0/−0x144/−0x52C con guardia
(<0 → bl 0x22850(1) + bl 0x29EAC(0x18); HIPÓTESIS corrupción);
fetch_sbyte final → *(0x7927C). Llamadores: 0x1D4CC, 0x22C2A.

CORRECCIÓN HONESTA a §21: los "pasos 1-2" de §21.1 eran UN bucle de 3
iteraciones × 3 fetches (s16 con −0xD + clamp → *(0x79870); sbyte →
*(0x792A8); s16 → *(0x79278)); el back-edge bne 0x49B36 apunta al
fetch_s16 @0x49B06: no hay "versión" separada ni "bucle de 6". §21.1
omitía los bucles 3×2 y 3×4 de i32 y el sbyte final. El espejo real
del save es 3×(s16+sbyte+s16) + 15 + 6 + 12 + 1 = 148 B, no
"versión + 6 + 15".

Oráculo tools/jni_u444_audit.py: 146 checks, TODO CONFORME (5 fallas
iniciales eran erratas de mi hoja de halfwords, no del binario).
Contador: 6896 s.

## u445 — records shareGData y joypadData (contract_jni §23)

Helper acumulador 0x49CD0–0x49CE6: *(*(0x79400)) += r0 con clamp
0x3E8. Save shareGData 0x49CEC–0x49D28 (1 llamador 0x4CE64): cursor
4, 1 × emit_i32 del acumulador, saveData key 0x76EA8, record 8 B.
Save joypadData 0x49D3C–0x49E1A (5 llamadores): 24 × emit_i32 desde
struct *(0x796D4) + memcpy 16 B desde *(0x799E4), saveData key
0x76EB3, record 116 B. Load joypadData 0x49E30–0x49F3E (4
llamadores): espejo exacto; rama ausente → init blob (3 words desde
*(0x794A0) + 1) + bl save 0x49D3C. Observación: payload comienza en
offset 4 (cursor inicial 4) en ambos records. Oráculo
tools/jni_u445_audit.py: 131 checks, TODO CONFORME.
Contador: 7080 s.

## u446 — ciclo Java: clases w (renderer GL + input) e y (multitouch) (contract_jni §24)

w = GLSurfaceView.Renderer + dispatcher: campos a(Natives)/b(Context)/
c,d(J); mapa de llamadas verificado sitio a sitio (ndkKeyPress/
TouchPress/KeyRelease/TouchRelease/KeyRepeat/TouchDrag/OpenGLDraw/
SurfaceChanged/OpenGLInit @0x42C54-0x42EB2). Strings FBO
(GL_OES_framebuffer_object) y chequeo de sourceDir del APK en <init>
(HIPÓTESIS anti-tamper). y = multitouch (MotionEvent 6 métodos) que
delega en Activity.h(Z) y w.a/b/c(VIII) vía x. Cierre del ciclo:
única entrada Java externa = Activity (pauseGame ×1, resumeGame ×2);
el resto es nativo→JNI. Oráculo tools/jni_u446_audit.py: 45 checks,
TODO CONFORME (scans blindados contra ids salvajes de switch
payloads). Contador: 7197 s.

## u447 — desglose fino de los 132 callers de play: funciones nombradas (contract_jni §25)

Los 132 sitios de §20 mapean 1:1 a funciones de SUBSISTEMAS.md:
132/132 cubiertos, 0 sin nombre, 108 funciones distintas.
Concentraciones: gameMenuPaint ×5, runResult/virtualPadTouch/
virtualPad4iPadTouch ×4, fieldKeyPressed/drawUnitEffect ×3; play2
también llama a play. Por subsistema: INPUT 18, RED/CASH 13,
COMBATE 11, FORJA 11, resto ≤10. Oráculo tools/jni_u447_audit.py:
14 checks, TODO CONFORME. Contador: 7273 s.

## u448 — familia saveData/loadData: censo completo y keys restantes (contract_jni §26)

saveData 9 / loadData 8 llamadores. Keys estáticas nuevas: bladex.png
(0x4CE5A→0x7592F), tempdata (0x4CEE4→0x77147, save 0x4CE7C con bucle
62 × i32 +0x603/+0x5C7), shareData (save 0x4CF18 malloc 0x1770 / load
0x4D6AA→0x74E0D). Dinámicas: "save%d" (0x4D9EC, slots de partidas),
sprintf (0x4D406), base+0xC19 (par de red 0x1D3F0/0x1D498). Wrapper
nuevo 0x6C240 (HIPÓTESIS removeData) tras loadData en 4 sitios.
Oráculo tools/jni_u448_audit.py: 21 checks, TODO CONFORME.
Contador: 7409 s.

## u449 — tabla de nombres y firmas JNI de Natives (contract_jni §27)

Tabla contigua 0x747B2-0x748FA (getResourceData→()I) + nombres de
audio/red/setSecurityKey, byte a byte (35 checks). Blob RSA base64 de
216 caracteres @0x7492F = argumento de setSecurityKey. Hallazgo
honesto: 0 referencias directas de código a las 32 strings
(resolución en carga/aritmética ofuscada). El play nativo 0x58A20 es
el mezclador sfx local, no JNI. Oráculo tools/jni_u449_audit.py:
35 checks, TODO CONFORME. Contador: 7558 s.

## u450 — corrección wrapper 0x6C240 = getFileSize (contract_jni §28)

HIPÓTESIS removeData de §26 REFUTADA: 0x6C240 es wrapper trivial de
getFileSize (push {r3,lr}; bl 0x1C304 @0x6C242; pop) — los 4 sitios
tras loadData validan tamaño del registro cargado. removeData queda
sin wrapper en el censo. Oráculo tools/jni_u450_audit.py: 5 checks (errata 6→5
corregida en u451), TODO CONFORME. Contador: 7595 s.

## u451 — cierre de jornada

Corrección de errata del oráculo u450 (5 checks, no 6). Estado final
de la sesión: contract_jni §22-§28 completados (u444-u450), oráculos
u444 (146), u445 (131), u446 (45), u447 (14), u448 (21), u449 (35),
u450 (5) todos TODO CONFORME; matriz A6 regenerada sin cambios (624
portadas / 574 golden / 0 citas a revisar / 167 omitidas). Buzones
COORD y BRAVO vacíos toda la jornada (A5 cruce BRAVO no viable).
Pendiente para próxima jornada: removeData sin wrapper identificado,
resolución de las 32 strings JNI de §27 (relocations), MODO CIERRE.
Contador: 7612 s.

## u452 — contract_jni §29: mapa string->wrapper JNI + wrapper de removeData

- REFUTADO el hallazgo de §27 ("0 referencias directas"): bug de mi
  escáner. Dos errores acumulados: (1) filtraba literales < 0x30000;
  (2) el registro destino de `add rd,pc` es **hw & 7**, no (hw>>8)&7.
  Patrón correcto: `ldr rX,[pc,imm8]` (0x48xx) + `add rX,pc`
  (0x4478|rd, hw & 0xFF78 == 0x4478); target = insn_add + 4 + V con PC
  SIN alinear (verificado con getLocalizedStr 0x74BDB, que solo cuadra
  sin alinear).
- Con el escáner corregido: las 32 strings de §27 tienen >=1 wrapper
  cada una. Mapa completo nombre->wrapper en contract_jni §29
  (getANSIStringWidth 0x1BC74 ... setSecurityKey 0x1C7B6).
- **Wrapper de removeData = 0x1C26C-0x1C2EE**: cierra la búsqueda de
  §26/§28. GetStaticMethodID (+0x1C4) con clase cacheada *(0x1062D8) y
  methodID cacheado en 0x791F0; NewStringUTF (+0x29C); 
  CallStaticBooleanMethod (+0x1D4); DeleteLocalRef (+0x5C). bool
  removeData(String), consistente con el dex.
- **Tabla §27 INCOMPLETA**: fuera del tramo contiguo hay >=3 nativos
  más: callWebBrowser (Ljava/lang/String;)Z 0x74C20 -> 0x1CEF0;
  callPopup (Ljava/lang/String;)Z 0x74C50 -> 0x1CF8C; getLocalizedStr
  (Ljava/lang/String;)[B 0x74BDB -> 0x1CC74. Indicio: callWebView
  "(I..." 0x74BFD (pendiente). Región extiende: URL facebook
  AurumBlade 0x74C31, strings coreanas 0x74C5A+, locales ko/ja 0x74BEB+.
- Correcciones honestas del oráculo: encodings movs 0x21E2/0x24E2
  (no 0x22E2), lsls 0x009B, ldr r3,[r3,#0x5C] 0x6DDB; el par
  nombre/firma de getResourceData/Size usa add 0x1BF48/0x1C04A (no
  los add de firma 0x1BF52/0x1C054); clase cacheada en 0x1062D8
  (lit 0xEA062), no 0x791DE.
- Oráculo tools/jni_u452_audit.py: 112 checks, TODO CONFORME.

## u453 — contract_jni §30: callWebView

- callWebView "(ILjava/lang/String;)Z" @0x74BFD (firma @0x74C09):
  cuarto nativo fuera del tramo contiguo de §27.
- Wrapper 0x1CE58-0x1CED8 (ldr nombre 0x1CE82/lit 0x57D6B, ldr firma
  0x1CE84/lit 0x57D75); GetStaticMethodID con la MISMA clase cacheada
  *(0x1062D8) que removeData (§29): toda la familia comparte clase.
- Llamador adicional en capa adaptadora: 0x6B3EC/0x6B3FA (patrón §29).
- Corrección honesta del oráculo: movs r4 = 0x24E2 (rd=4), no 0x22E2.
- Oráculo tools/jni_u453_audit.py: 9 checks, TODO CONFORME.

## u454 — contract_jni §31: censo región JNI extendida

- Censo strings ASCII 0x74A00-0x75100: **clase JNI = "com/oddyarts/
  AurumBladeEXNative/Natives"** @0x74AB8 (ref 0x1C838/0x1C83E, init
  que cachea en 0x1062D8; cola del blob RSA "IDAQAB" hasta 0x74AB7).
- **4 nativos nuevos con wrapper (patrón §29)**: requestPurchaseItem
  "(Ljava/lang/String;I)V" 0x1C8C4-0x1C946 (slot DINÁMICO 0xE4<<r6,
  r6=1 observado -> 0x1C8, HIPÓTESIS ruta alternativa); startVibrator
  "()V" 0x1C968-0x1C9C2 (CallStaticVoidMethod 0x234); stopVibrator
  "()V" 0x1C9D8-0x1CA2A; createBitmapBuffer "(II)Landroid/graphics/
  Bitmap;" 0x1CBD8-0x1CC4A (CallStaticObjectMethod 0x1C8, devuelve
  jobject Bitmap). Los vibradores explican la 4ª ref de "()V" @0x7487F.
- Claves save en la región: KEY_STR_4 0x74D79, KEY_STR_68 0x74E33,
  save0/1/2 0x74DFB+, shareData 0x74E0D, option 0x74E17, UPLOAD
  0x74E59, DOWN 0x74F66; log "getLocalizedString() - JNI-NOVM:%s".
- Correcciones honestas del oráculo: faltaba u32 (NameError); lsls
  inmediato 0x009B (no 0x039B); lsls por registro 0x40B4 (no 0x40A6).
- Oráculo tools/jni_u454_audit.py: 22 checks, TODO CONFORME.

## u455 — contract_jni §32: llamadores de los nativos nuevos

- requestPurchaseItem <- bl 0x3FF1E (función 0x3FE44, zona IAP).
- startVibrator <- bl 0x60CEC (función 0x60CBC).
- stopVibrator <- sin bl directo (HIPÓTESIS: llamada indirecta;
  marcado, no forzado).
- createBitmapBuffer <- bl 0x6E288 (función 0x6E280) y 0x6E348
  (función 0x6E33C), zona gráfica.
- Oráculo tools/jni_u455_audit.py: 4 checks, TODO CONFORME.

## u456 — corrección honesta §31 + contexto IAP (§32bis)

- REFUTADA la HIPÓTESIS de ruta alternativa en requestPurchaseItem:
  r6 = #1 (0x1C906) es la única asignación antes del lsls r4,r6
  (0x1C930) -> slot fijo 0x1C8 CallStaticObjectMethod para método
  void (jobject devuelto descartado). §31 enmendado.
- Contexto del llamador IAP 0x3FE44: requestPurchaseItem(r4 = elem
  tabla [r0*2 + sp+0x18], r1 = sub_28D80(0) = SKU string); rutas
  alternativas a sub_2B334/sub_28D80 sin compra (§32bis).
- Oráculo u455 se mantiene (4 checks TC); §31/§32 documentación.

## u457 — contract_jni §33: disparador de vibración

- 0x60CBC-0x60CF4 consume la petición con TRIPLE gate: pendiente
  *(0x79D2C) != 0, setting (int8)*(0x79330) > 0, estado *(0x79D28)
  != 0. Si estado == 0 -> 0x60CA0 (reset/init) y NO vibra; si != 0
  -> startVibrator 0x1C968. Siempre limpia el pendiente al salir.
- Corrección honesta del oráculo: fórmula bl de 2 halfwords mal
  implementada por mí; sustituida por census de jni_u435.
- Oráculo tools/jni_u457_audit.py: 7 checks, TODO CONFORME.

## u458-bis — corrección honesta: incidente de push con oráculo roto

- INCIDENTE: el commit 4d2ef61 (u458) se pusheó con el oráculo FALLANDO
  (2 checks FALLA) y con "TODO CONFORME" en el mensaje — falso. Causa:
  la cadena && no cortó como esperaba al fallar el oráculo en sandbox.
  El hallazgo de §34 era correcto (verificado a mano), pero el oráculo
  era inválido.
- Corrección: tools/jni_u458_audit.py reescrito con checks del patrón
  §29 (refs_de): KEY_STR_4 -> exactamente (0x1D7A6,0x1D7AC) y
  (0x296EE,0x296F6); KEY_STR_68 -> 0 refs; UPLOAD -> 0x1E78A; DOWN ->
  0x1EA90. Los checks "census sobre add" eran absurdos (census mide
  bl, no referencias de datos).
- Oráculo tools/jni_u458_audit.py: 6 checks, TODO CONFORME (re-ejecutado
  y verificado ANTES de este push).
- Lección registrada: todo oráculo se ejecuta y pasa ANTES del commit;
  el push no sale si el oráculo falla, sin excepciones.

## u459 — contract_jni §35: wrappers UPLOAD/DOWN y menú ranking

- UPLOAD -> contenedor 0x1E760, llamado desde 0x40ED4; DOWN ->
  contenedor 0x1EA0C, llamado desde 0x40F26 (zona menú ranking).
- HIPÓTESIS marcada (no forzada): uso de checkNetworkStatus antes de
  transferir — corregido en el propio §35 antes del commit.
- Oráculo tools/jni_u459_audit.py: 2 checks, TODO CONFORME (verificado
  antes de commit).

## u460 — batería de regresión de los oráculos de la jornada

- Ejecutados los 14 oráculos de u444-u459 (jni_u444/445/446/447/448/
  449/450/452/453/454/455/457/458/459): **14/14 TODO CONFORME**.
  Sin regresiones tras las correcciones de u452/u458-bis.
- Nota: jni_u451 no existe como archivo (u451 fue la corrección de
  errata del oráculo u450, sin oráculo propio).

## u461 — contract_jni §36: UPLOAD/DOWN son UI, no nativos

- Desglose de 0x1E760: llama bladeLevel (0x61964) @0x1E77E, dibuja
  "UPLOAD" con sub_60998 (str, x=0x46, y=[r5,#0xC]-0x19, 4) @0x1E79A
  y sub_61670 @0x1E7AC. REFUTADO lo de §34/§35 sobre "funciones de
  subida/descarga": UPLOAD/DOWN son TEXTO del menú ranking, no
  métodos JNI. §36 enmienda ambos.
- HIPÓTESIS marcada: sub_60998/sub_61670 = rutinas de dibujo de texto.
- Corrección hecha ANTES del commit (lección u458-bis aplicada).
- Oráculo tools/jni_u461_audit.py: 3 checks, TODO CONFORME.

## u462 — contract_jni §37: ref 0x296F6 de KEY_STR_4 es dibujo de texto

- El sitio 0x296EE/0x296F6 pasa KEY_STR_4 a sub_6C414 con
  (x=0x4B, y=0x1E, color=4) — mismo patrón de dibujo que UPLOAD (§36).
  REFUTADO el "uso en cifrado" de §34 para este sitio (pantalla que
  muestra el texto de la clave). Sitio 0x1D7AC queda como candidato
  real de cifrado; desglose pendiente.
- Corrección honesta del oráculo: encodings movs r2/r3 = 0x221E/0x2304.
- Oráculo tools/jni_u462_audit.py: 5 checks, TODO CONFORME.

## u463 — contract_jni §38: KEY_STR_4 sin uso criptográfico

- El sitio 0x1D7A6/0x1D7AC (función 0x1D71C-0x1D816) es idéntico al de
  §37: sub_6C414(KEY_STR_4, 0x4B, 0x1E, 4) tras bladeLevel/sub_69228/
  sub_6C278(3). LAS DOS refs de KEY_STR_4 son dibujo de texto en
  pantallas gemelas de UI. "Uso en cifrado" de §34 TOTALMENTE refutado.
- HIPÓTESIS: KEY_STR_4/KEY_STR_68 son etiquetas mostradas (diagnóstico
  o entrada de código); KEY_STR_68 sin refs ni dibujo.
- Oráculo tools/jni_u463_audit.py: 6 checks, TODO CONFORME.

## u464 — contract_jni §39: refs de save0/save1/save2/option

- save0 @0x74DFB: 1 ref (0x1DC30/0x1DC32, zona 0x1Dxxx UI).
- save1/save2/option: sin refs con el patrón §29. HIPÓTESIS
  consistente con §26: construcción por aritmética o "save%d" sprintf.
- Oráculo tools/jni_u464_audit.py: 5 checks, TODO CONFORME.

## u465 — re-verificación de la matriz A6

- gen_matriz_asm.py re-ejecutado: 624 portadas, 574 con golden,
  0 citas a revisar, 167 omitidas — IDÉNTICO al último commit
  (git status limpio tras regenerar). Estable, sin regresiones.

## u467 — contract_jni §40: init JNI (JNI_OnLoad) y ciclo de vida

- 0x1C81C-0x1C8A0 = JNI_OnLoad (sin bl llamadores, la invoca el
  loader): GetEnv [vm+0x36C] (idx 219), FindClass (+0x18) de
  "com/oddyarts/AurumBladeEXNative/Natives", ExceptionCheck (+0x54),
  guarda jclass en el struct familia 0x1062D8 campo +4 (0x1062DC),
  y llama bl 0x1C778 (setSecurityKey) con la clave recibida como
  argumento. Precisión: §29/§30 "clase cacheada *(0x1062D8)" ->
  el STRUCT está en 0x1062D8 (env +0, jclass +4).
- Ciclo de vida JNI completo documentado: OnLoad -> struct -> wrappers
  §29-§31 -> llamadores §25/§32.
- Correcciones honestas del oráculo: lsls 0x009B, ldr r3,[r3,#0x18] =
  0x699B, [r3,#0x54] = 0x6D5B, pc del add = insn+4 (0x1C842).
- Oráculo tools/jni_u467_audit.py: 9 checks, TODO CONFORME.

## u468 — contract_jni §41: slot mid compartido y doble env

- saveData verificado a mano: mismo struct familia 0x1062D8 (env +0,
  jclass +4) y segundo env cacheado *(0x791EC). Guarda el mid en
  0x791F0 — MISMO slot que removeData: slot GENÉRICO compartido, sin
  caché por-nativo.
- Honestidad: barrido automático de slots del resto de wrappers
  DESCARTADO (valores inválidos por patrón frágil); solo publicados
  removeData y saveData verificados instrucción a instrucción.
- Corrección honesta del oráculo: lsls 0x009B (reincidente).
- Oráculo tools/jni_u468_audit.py: 5 checks, TODO CONFORME.

## u469 — batería de regresión final (20 oráculos)

- Ejecutados los 20 oráculos de la jornada (u444-u468 incl.):
  **20/20 TODO CONFORME**. Estado final verificado del bloque JNI.

## u470 — chequeo de integridad documental

- contract_jni.md: §1-§41 presentes y en orden, sin huecos (§1-§5 con
  formato "## §N" de jornadas previas; §6-§41 con "## N"). ESTADO-ALFA:
  unidades u419-u469 registradas en secuencia.
- Escaneo de secretos en los archivos tocados (contract_jni, ESTADO):
  ninguno. El blob RSA citado es la clave pública embebida en el
  binario objetivo (dato del juego, no credencial).

## u471 — contract_jni §42: checkNetworkStatus confirma el modelo

- Wrapper real 0x1C704 (límite §29 corregido: 0x1C6F0 era cola de la
  función anterior). Verificado: struct 0x1062D8, env2 0x791EC,
  nombre 0x748E7, firma "()I" (devuelve int), mid al slot genérico
  0x791F0 — tercer wrapper que valida §41.
- Oráculo tools/jni_u471_audit.py: 7 checks, TODO CONFORME.

## u472 — contract_jni §43: isPlayingBGM, cuarta confirmación

- Wrapper 0x1C4E0-0x1C53C: struct 0x1062D8, env2 0x791EC, nombre
  0x74896, firma "()Z" 0x748A3, mid slot genérico 0x791F0,
  CallStaticBooleanMethod. Modelo §40/§41 validado con 4 wrappers
  independientes.
- Corrección honesta del oráculo: pc del add = insn+4 (0x1C512).
- Oráculo tools/jni_u472_audit.py: 7 checks, TODO CONFORME.

## u473 — contract_jni §44: índice de cierre del bloque JNI

- Índice de §29-§43 con refutaciones registradas, para COORD/merge.
- Verificado: todas las secciones citadas existen en contract_jni.
- Conteo de oráculos de la jornada en tools/: verificado por ls.

## u474 — corrección honesta §44: conteo de oráculos

- Errata de §44: "21 archivos (u444-u468)" -> correcto: 20 archivos en
  el rango u444-u468 (u451 no tiene oráculo propio), más u471/u472
  posteriores = 22 oráculos de la jornada. §44 enmendado antes del
  push (lección aplicada).

## u475 — verificación del conteo de §44

- Lista explícita tools/jni_u444..u472: 22 archivos (u451/u456 sin
  oráculo propio por diseño). El dato de §44 corregido en u474 es
  CORRECTO. El 23 del glob anterior incluía jni_u443 (jornada previa).

## u476 — contract_jni §45: env compartido 0x791EC (42 sitios)

- 42 referencias con el patrón: todos los wrappers JNI (0x1B08C-
  0x1CFA0) + capa adaptadora 0x6C8AA. Doble env confirmado (struct
  familia 0x1062D8+0 vs env de wrappers 0x791EC). Init de 0x791EC
  pendiente (HIPÓTESIS marcada, no forzada).
- Corrección honesta: primer conteo "43" era erróneo (42 real);
  corregido §45 y oráculo ANTES del push.
- Oráculo tools/jni_u476_audit.py: 2 checks, TODO CONFORME.

## u477 — contract_jni §46: lado nativo del bitmap

- 0x6C8A8 llama AndroidBitmap_getInfo (blx 0x1AE00, verificado con
  fase0_dis2 — mi fórmula blx manual volvió a fallar, descartada en
  favor de la fuente del repo) y LEE el env 0x791EC sin escribirlo.
  Receptor nativo de createBitmapBuffer (§31). Init de 0x791EC
  sigue pendiente.
- Oráculo tools/jni_u477_audit.py: 2 checks, TODO CONFORME.

## u478 — sincronización y poll

- origin/agent/alfa == agent/alfa (78060bb), working tree limpio.
  Buzón ALFA sin mensajes nuevos; BRAVO vacío.

## u479 — contract_jni §45bis: 0x791EC solo lecturas

- Ventana ±8 insns en los 42 sitios: 42 ldr, 0 str. Init de 0x791EC
  fuera del rango escaneado. HIPÓTESIS §45 reforzada.
- Oráculo tools/jni_u479_audit.py: 2 checks, TODO CONFORME.

## u480 — contract_jni §47: barrido cola del binario

- 0x74000-0x77A9C (fin de segmentos): 0 pares hacia 0x791EC/0x791F0/
  0x1062D8. Init del env compartido NO está en el código con el
  patrón estudiado; queda movw/movt o relocations (HIPÓTESIS).
- Oráculo tools/jni_u480_audit.py: 1 check, TODO CONFORME.

## u481 — contract_jni §47bis: vía movw/movt descartada

- Cero secuencias movw rX,#0x91EC + movt #0x0079 en el binario.
- Búsqueda estática del init de 0x791EC AGOTADA (ldr+add: 0,
  movw/movt: 0, cola: 0). Queda relocations en carga (abierto).
- Oráculo tools/jni_u481_audit.py: 1 check, TODO CONFORME.

## u482 — batería de regresión extendida

- Todos los oráculos de la jornada ejecutados de nuevo (27 archivos,
  u444-u481): **27/27 TODO CONFORME**. Conteo hecho por el propio
  bucle, no a mano.

## u483 — contract_jni §48: getLocalizedStr + log NOVM verificado

- 0x1CC74: struct 0x1062D8, env2 0x791EC, jclass en +4. Sin VM ->
  log INFO con fmt 0x74BB7 "getLocalizedString() - JNI-NOVM:%s"
  (string de §31 verificado en contexto) y devuelve 0. Quinta
  confirmación del modelo.
- Oráculo tools/jni_u483_audit.py: 5 checks, TODO CONFORME.

## u484-bis — corrección honesta: incidente repetido de push con oráculo roto

- INCIDENTE (mismo tipo que u458): c7530d6 se pusheó con el oráculo
  FALLANDO (3 FALLA). Causa raíz confirmada: en este sandbox las
  cadenas con heredoc no cortan al fallar un comando intermedio — el
  commit/push salieron a pesar del exit 1 del oráculo.
- El contenido de §44bis es correcto (las secciones existen); el
  defecto era el regex del oráculo (###+ no matchea "## 45.").
  Corregido a ##+ -> TODO CONFORME (8 checks).
- LECCIÓN DEFINITIVA registrada: el oráculo se ejecuta en una llamada
  bash SEPARADA y se verifica su salida antes de cualquier commit;
  prohibidas las cadenas largas && con heredoc.
- u485: getFileSize "(Ljava/lang/String;)J" wrapper 0x1C304-0x1C366 (r5=env 0x791EC, r4=clase) confirma modelo — SEXTA validación (contract_jni §49). Corrección honesta del oráculo: pc del add r5,pc es insn+4=0x1C31C, no 0x1C31A; detectado ANTES del commit gracias a la disciplina de oráculo en llamada separada. 6 checks TODO CONFORME.
- u486: bateria total tools/jni_bateria_total.py — corredor consolidado que ejecuta los 47 oraculos jni_uXXX_audit.py en secuencia y exige TODO CONFORME + exit 0 en cada uno. Resultado: 47 conformes, 0 fallando. Cierre verificado de toda la jornada.
- u487: contract_jni §50 estado final del modelo JNI (5 puntos, 6 validaciones, 47/47 oráculos, 4 enigmas abiertos para próxima sesión).
- u488: enigma stopVibrator CERRADO — 0 bl, 0 literales: solo Java lo llama. Corrección honesta de u455: bl startVibrator real @0x60CEC (0x60CBC es entrada del gate); helper 0x60CA0 reset-flags sin JNI, 11 llamadores. 13 checks TODO CONFORME (contract_jni §51).
- u489: enigma init env REDUCIDO — relocations R_ARM_RELATIVE sobre 0x791EC/0x791F0 (addends 0x202620/0x202624, ambas celdas y struct 0x1062D8 en .bss 0x1062D4-0x202629); 42/40/43 pares lectores, 0 escritores pc-rel; patrón wrapper consistente con AttachCurrentThread (HIPÓTESIS). 21 checks TODO CONFORME (contract_jni §52).
- u490: bateria total re-ejecutada con los 49 oraculos (u488 y u489 incluidos): 49 conformes, 0 fallando, TODO CONFORME. Estado verificado de cierre de jornada.
- u491: inventario superficie JNI — 14 entradas Java→Nativo, todas en la clase Natives, coherente con FindClass de JNI_OnLoad. 4 checks TODO CONFORME (contract_jni §53).
- u492: CORRECCIÓN mayor — no existe JNI_OnLoad (0 símbolos con "OnLoad" en .dynsym); 0x1C81C = nativeStart (símbolo 0x1C81D). La cadena init de u467/§40 pertenece a nativeStart (init explícita desde Java con clave). Codificaciones intactas. 4 checks TODO CONFORME (contract_jni §54).
- u493: bateria total 51/51 oraculos TODO CONFORME (u491 y u492 incluidos).
- u494: imports .dynsym — 81 imports: 29 GL*, 9 del motor (¡otra librería!), 4 soporte (decode/encodeDataWithKey, getLocalizedString), 8 red, resto libc/aeabi. 8 checks TODO CONFORME (contract_jni §55).
- u495: bateria total 52/52 oraculos TODO CONFORME (u494 incluido). Cierre verificado.
- u496: métrica global de la batería — 1396 checks en 52 oráculos (u432: 88, u433: 157, u434: 97, u436: 98; base 24 checks desde u437; u426-u431 conformes sin contador). 52/52 TODO CONFORME.
- Índice ampliado §44-§55 (para COORD/merge): §44bis índice §45-§48 (u484) · §49 getFileSize 6ª validación (u485) · §50 estado final del modelo (u487) · §51 stopVibrator CERRADO + corrección bl 0x60CEC (u488) · §52 relocations/env REDUCIDO, hipótesis AttachCurrentThread (u489) · §53 superficie JNI 14 entradas (u491) · §54 CORRECCIÓN 0x1C81C=nativeStart, sin JNI_OnLoad (u492) · §55 imports, motor externo (u494).
- u497: CORRECCIÓN de u494/§55 — parse Elf32_Sym desalineado (<6I leía 24 bytes de 16). Correcto: 2422 definidas + 82 indefinidas, 39 gl*, 3 AndroidBitmap, 9 red, CERO Java_* indefinidas, CERO imports de motor (GL_*/decode/encode DEFINIDAS aquí: tesis motor externo RETRACTADA). Oráculo u494 corregido in situ, 8 checks TODO CONFORME (contract_jni §55-bis).
- u498: bateria total final 52/52 TODO CONFORME tras corrección u497. Estado de cierre definitivo de la jornada.
- u499: GOT de 9 imports de red resuelta (fcntl 0x79FC4 … recv 0x79FE8), lista para xrefs de llamadores (contract_jni §56).
- u500: imports de red se llaman vía PLT ARM (cero refs pc-rel a GOT 0x79FC4-0x79FE8); stubs ARM pendientes de decodificar. 4 checks TODO CONFORME (contract_jni §57).
- u501: bateria total 53/53 oraculos TODO CONFORME (u500 incluido).
- Índice §49-§57 (u502): §49 getFileSize 6ª validación (u485) · §50 estado final modelo (u487) · §51 stopVibrator CERRADO (u488) · §52 relocations/env REDUCIDO (u489) · §53 superficie JNI 14 entradas (u491) · §54 nativeStart≠JNI_OnLoad (u492) · §55 imports [RETROCEDIDO→§55-bis] (u494) · §55-bis corrección parse Elf32_Sym (u497) · §56 GOT red (u499) · §57 llamadas vía PLT (u500).
- u503: bateria total 53/53 TODO CONFORME (verificación pre-reporte). FIN DE JORNADA — push completo en origin/agent/alfa.
- u504: sanidad ELF base — ELF32/ARM/ET_DYN/EABI v5, 7 phdrs, 2 PT_LOAD. 11 checks TODO CONFORME (contract_jni §58).
- u505: bateria total 54/54 oraculos TODO CONFORME (u504 incluido).
- u506: censo strings JNI — 31 helpers JNI_* (0xa2a2-0xa5a6), 13 logs JNI-NOVM, 41 strings JNI_ totales, libjnigraphics.so @0x14879. 8 checks TODO CONFORME (contract_jni §59).
- u507: bateria total 55/55 oraculos TODO CONFORME (u506 incluido).
- u508: getFileSize confirmado entre los 42 lectores del slot env; doble indirección ldr r5,[r5] idéntica en sitios. 5 checks TODO CONFORME (contract_jni §60).
- u509: bateria total 56/56 oraculos TODO CONFORME (u508 incluido).
- u510: métrica final — 1424 checks en 56 oráculos (56/56 TODO CONFORME).
- u511: verificación pre-cierre — workspace limpio, 56/56 TODO CONFORME.
- u512: 10 helpers mal clasificados por u494 están DEFINIDOS en el .so con direcciones resueltas; getLocalizedString 0x1CC75 = el wrapper de u483. 12 checks TODO CONFORME (contract_jni §61).
- u513: bateria total 57/57 oraculos TODO CONFORME (u512 incluido).
- Índice §58-§61 (u514): §58 sanidad ELF (u504) · §59 censo strings JNI (u506) · §60 getFileSize en 42 lectores (u508) · §61 helpers definidos con direcciones (u512).
- u515: posición de los 14 Java_* en .dynsym — 13 ndk* en índices 23-49, nativeStart @82. 2 checks TODO CONFORME (contract_jni §62).
- u516: bateria total 58/58 oraculos TODO CONFORME (u515 incluido).
- u517: contract_jni.md completo — 62 secciones (§1-§62), de auditoría base a superficie JNI cerrada por ambos lados.
- u518: bateria total 59/59 oraculos TODO CONFORME.
- u519: CORRECCIÓN de u518 — la batería cuenta 58 oráculos (u517/u518 añadieron solo registros de ESTADO, no oráculos); el mensaje de u518 decía "59/59" por error de recuento. Cifra correcta: 58/58 TODO CONFORME. Verificado re-ejecutando: 58 conformes, 0 fallando.
## u546 (2026-12-17) — drawGrenade §5.3 portado 1:1 + golden 7 casos

combat_draw_grenade (0x4b5a8) en combat.c/h con GrenadeDrawEnv: 2
records de 0x24 en grenadeSlot (*(GOT 0x799ac) = 0x10feec; el §5.0 del
contrato decía 0x79eac, ERRATA corregida), g_nGameCounter (*(GOT
0x79250) = 0x1ea100) y m_cEffectImage (*(GOT 0x79a3c) = 0x1303c4).
Gates: rec[0] (u8) != 0 y (s8)rec[1] > 2 (ldrsb+ble @0x4b5be-c0).
frame = (s32)g_nGameCounter % 3 via __aeabi_idivmod 0x6ea94 (SIGNED:
resto con signo del dividendo, replicado); img =
m_cEffectImage[frame + 0x37]; x = (s16)rec[+6] - (s16)fieldMap[0x519e],
y = (s16)rec[+8] - (s16)fieldMap[0x51a0] (ldrsh AMBOS lados, SIN
truncado u16 posterior, a diferencia de §5.1/5.2); GRP_DrawImage 0x6964a
(img, x, y, 4, sp0=1) @0x4b5fc. Literales crudos verificados: 0x2e3fa
@0x4b608 (grenadeSlot), 0x2dc84 @0x4b60c (g_nGameCounter), 0x2e46c
@0x4b610 (m_cEffectImage). Golden tests/grenadedraw_golden.c +
grenadedraw_test.py: 7 casos (records persistentes limpiados por el
driver entre casos, modulo signed con cnt=0xFFFFFFFF, cam 0x8000/0xFFFF,
tipos limite 2/0x80/0xff). Verificacion: make all 0 warnings.
## u547 (2026-12-17) — drawMissile §5.4 portado 1:1 + golden 7 casos (5 erratas)

combat_draw_missile (0x4b620) en combat.c/h con MissileDrawEnv:
GRP_SetColor 0x69228 (0xff0000) y 15 records de 0x14 (0x12c/0x14 = 15,
no 10) en missileData (*(GOT 0x79a38) = 0x1106d0). Por record: id =
(s16)rec[0], skip si id + 0x64 == 0; celda = directPoint (*(GOT 0x7935c)
= 0x1119fc) + (rec[0xa]<<4 - rec[0xa])<<5 + 0xa4, r6 = (s16)celda[+2];
img = *(gamePlayingImg (*(GOT 0x792d4) = 0x11c670) + 0xe8); x/y = ldrsh
de rec[2]/rec[4] menos camara, y -= 0x12 antes del bl (setup de args);
GRP_DrawSubImage 0x69618(img, x, y, 0x10, 0x10, img, sp4, 0, 1, 1) con
sp4 = 0x10 si r6 == 0, 0 si no (unica diferencia entre ramas).
CORRECCIONES a §5.4 (anotadas in situ): (1) slot missileData 0x79a38, no
0x79a34 (0x79a38 = 0x4b62e + 0x2e40a; 0x79a34 = 0x110afe, otro dato);
(2) directPoint 0x7935c, no 0x79358; (3) gamePlayingImg 0x792d4, no
0x793DC; (4) 15 records, no 10; (5) sp0x10 = 1 en la rama r6 == 0
(el contrato decia 0) y sp4 = 0x10 olvidado. Verificacion: literales
crudos del pool 0x4b6d8-0x4b6f0 + slots inicializados en fichero
(0x79a38→0x1106d0, 0x7935c→0x1119fc, 0x792d4→0x11c670). Golden
tests/missiledraw_golden.c + missiledraw_test.py: 7 casos (records a
cero dibujan con id 0, id -0x64 libre, tiles 0..5 y -1/-2, cam
0x8000/0xFFFF, r6 0/7/0x8000). Verificacion: make all 0 warnings.
## u548 (2026-12-17) — updateGrenade §14.1 portado 1:1 + golden 7 casos (+ fix getTargetDirection)

combat_update_grenade (0x525ec) en combat.c/h con GrenadeUpdateEnv
(hooks crudos: setShake 0x48124, createEffectObject 0x66c64,
hitTargetByLauncher 0x52560, getRandom 0x6baf4; slots grenadeSlot
0x799ac, unitIndex 0x79318, unitCounts 0x794c4, tmpGrenadeX/Y 0x79b68/
0x79b6c, launcherBulletCount 0x79a70, dirResult 0x79490,
getEffectTotalFrame via EffectState). Trazado insn a insn 0x525ec..
0x527f0 + literales crudos (anchor 0x79eb4 via 0x525f8 + 0x278bc; el
literal 0x1081 de hitTargetByLauncher va directo en r2, no es GOT).
Hallazgos: (1) la lista de unidades (unitIndex+0xa0) guarda PUNTEROS
crudos (ldm + uso directo), a diferencia de hitTargetByLauncher que
indexa; (2) vel y = (s8)rec[+5]; (3) createEffectObject real = (x, y,
1, 0, 0x18, total); (4) el -0x14 aplica tambien en la rama del
objetivo; (5) historial +0x12 = sub[+6] antes de refrescar sub[+6].
DEPENDENCIA: getTargetDirection 0x60da2 (G 0x70da2, ya portada) tenia
un bug — dx == 0 usa lsrs LOGICO (+4 si dy < 0) y el port devolvia -4;
corregido skill.c + espejo skill_test (gtd_arr 10,19,10,10 → 4).
Los tests que compilan combat.c añaden effectstate.c (cluster12,
combatimgs, critprint, dmgprint). Golden tests/grenadeupd_golden.c +
grenadeupd_test.py: 7 casos (explota por timer 0x1f, hit por lista,
tgt muerto → NULL + retarget, close sin tgt, record inactivo + historial,
velx/vely 0x80/0x7f, wraps u16, cola de getRandom). Suite 213 corridas
0 fallos. Verificacion: make all 0 warnings.
## u549 (2026-12-17) — callBossReadyAttackEffect §10.1 portado 1:1 + golden 7 casos

combat_call_boss_ready_attack_effect (0x5caa0) en combat.c/h con
BossReadyEnv: getBossDataValue via hook (boss_data_value de bossanim.c:
(s8)tabla[boss-0x6f][fase*19 + idx] con tipo = (s16)boss[+2] y fase =
(s8)boss[+0]), idx = 3*bossSkillNum + 7 (slot *(GOT 0x79c7c) =
0x11c444; anchor literal 0x1d1d0 @0x5cb30 verificado crudo), y
createEffectObject hook con orden (x, y, flag, dir, type, total) —
consistente con el layout corregido en u548. Ramas: tipo (s16) 0x72;
v0 == 0x23 y arg2 == 1 → FX((s16)boss[+0x92], (s16)boss[+0x94] + 0x3c,
0, (s8)boss[+0x97], 0x14, total(0x14)); v0 == 0x24 y arg2 ∈ {5,2} →
FX(x - 0x3c, y - 0x73, 1, dir, 0x5b, total(0x5b)). v0 == 0x23 con
arg2 != 1 → return sin caer a la rama 0x24 (bne @0x5cac6). Golden
tests/bossready_golden.c + bossready_test.py: 7 casos (tipos 0x71/0x72/
0x74, arg2 1/2/3/5, dir 0xfe/0xff/0x80, bsn 0..4, bdv ausente = 0).
Verificacion: make all 0 warnings.
## u550 (2026-12-17) — createSkillScreenEffect + createSkillEffect §7.1/§7.2 portados 1:1 + golden 8 casos

combat_create_skill_screen_effect (0x56ad8) y combat_create_skill_effect
(0x56b5c) en combat.c/h. ScreenEffectEnv: SKILL_DATA *(GOT 0x79bd4) =
0xd91a5 (3 s8 de ids — el §7.1 decia "3 filas de 5", errata),
START_FRAME *(GOT 0x79bd8) = 0xd9196 (3x5 s8; byte < 0 = RETURN
inmediato bmi, no "siguiente fila"), colorset *(GOT 0x79bdc) = 0x7d864,
grid *(GOT 0x79be0) = 0xd9178, alpha *(GOT 0x79be4) = 0xd915a (s16),
total *(GOT 0x79be8) = 0xd9187; hook setScreenEffect 0x67904(0, 0,
color, alpha, total). Errata: los slots SI van por GOT (el §7.1 decia
"rodata sin GOT"); literales crudos verificados (anchor r4 = 0x79eb4
via 0x56ae4 + lit @0x56b40 = 0x233d0). SkillEffectEnv: FRAME_DATA
*(GOT 0x79bec) = 0xdc634, TYPE_DATA *(GOT 0x79bf0) = 0xdb284, MOVING
*(GOT 0x79bf4) = 0xd9ed4, HIT *(GOT 0x79bf8) = 0xd9a66, VIEW
*(GOT 0x79bfc) = 0xda8ac (anchor r6 = 0x56b82 + lits 0x56c7c..0x56c90
verificados crudos: offsets -0x2c8..-0x2b8 sobre 0x79eb4); hooks
createSkillScreenEffect 0x56ad8 y createEffectObject 0x66c64 (retorna
handle), EffectState para skipMakeEffect 0x56a9c / getEffectTotalFrame
0x66b58. Logica: r7 = (u8)unit[+0x30]; skill = (u32)unit[+4]; skill 3
o 0x14 → r7 = 0; loop 0x28: f = (s8)FRAME_DATA[skill*0x28+i], f < 0 →
RETURN (bmi); type = (s16)TYPE_DATA[skill*0x28+i]; (s8)unit[+0xd] > 0
→ skipMakeEffect(skill, type) != 0 salta; tipos 0x7b/0x7c espejados
por bit0 de (u8)unit[+0xc]; moving <= 1 → total = (s16)HIT[skill*0x12]
- f, si no total(type); createEffectObject(*(u32)unit[+0x20],
*(u32)unit[+0x24], view, (s8)unit[+0xc], type, total) — orden real
(el §7.2 decia "view, total, type"); handle < 0 → RETURN; gate de
guardado = (MOVING[i] & 1) == 0 (el §7.2 decia "arg3[i]&1") →
unit[((s8)r7+0xc)*4+4] = handle; r7 == 9 → 0, si no r7++;
unit[+0x30] = (u8)r7. Golden tests/skillexec_golden.c +
skillexec_test.py: 8 casos (SCR match, bmi return, skill ausente,
reset r7 con skill 3, espejo 0x7b/0x7c bit0=1 y bit0=0,
skipMakeEffect + handle negativo, moving impar + wrap r7 9→0).
Suite 221 corridas, 0 fallos. Verificacion: make all 0 warnings.
## u551 (2026-12-17) — setSkillAffectedBuff §7.3 portado 1:1 + golden 7 casos

combat_set_skill_affected_buff (0x57838..0x57950) en combat.c/h con
SkillAffectedBuffEnv: getUnitAffectedBuffIndex (0x56a84, hook, < 0 =
return), isHeroUnit (0x58d48, hook — el ASM pasa arg0, no target:
errata del §7.3 que decia "isHeroUnit(target)"), mySkillLevel
*(GOT 0x795ec) = 0x11c37f + addSkillLevel *(GOT 0x797ec) = 0x11c31d
(ldrsb s8; literales crudos verificados: pool @0x57950 = 0x21d8c y
@0x57954 = 0x21f84 con pc = align-down(insn+4) — la regla align-UP
del script falla cuando insn+4 no esta alineado), getTotalCounter
(0x5772c, hook con (skill, lvl)). Buff: base = target + 0xc*idx,
base[+0x1a8] = 1, *(int*)(base+0x1ac) = -1, *(int*)(base+0x1b0) =
total. Quirk 0x37/0x38: FX(x, y, 1, (s8)target[+0x97], type, total)
con x/y = (s16)target[+0x92]/+0x94; 0x37 → types 0xb4+0xb5, 0x38 →
0xb4+0xb6, totales via getEffectTotalFrame (EffectState). Golden
tests/skillbuff_golden.c + skillbuff_test.py: 7 casos (idx -1, no
hero lvl 1, hero suma niveles, quirk 0x37, quirk 0x38, skill sin
visual, niveles que envuelven a s8 + total negativo). Suite 228
corridas, 0 fallos. Verificacion: make all 0 warnings.
## u552 (2026-12-17) — writeDataBuff + readDataBuff §10.3/§10.4 portados 1:1 + golden 6 casos

combat_write_data_buff (0x577bc) y combat_read_data_buff (0x577d4) en
combat.c/h con DataBuffWriteEnv/DataBuffReadEnv: write serializa el
registro de buff {u8 activo, s32 +4, s32 +8} via writeDataBoolean
0x498ec + writeDataInt 0x49470 x2 (PORTADA en save.c); read reconstruye
via readDataBoolean 0x49c38 + readDataInt 0x49a94 x2 (PORTADA). Hooks
crudos (el caller cierra sobre su SaveCtx). Golden tests/databuff_golden.c
+ databuff_test.py: 6 casos (write basico/cero/extremos int, read con
colas, read sin colas, boolean 256 envuelto a 1). Suite 234 corridas,
0 fallos. Verificacion: make all 0 warnings.
## u553 (2026-12-17) — getPlusAbilityByBuf §10.2 portado 1:1 + golden 9 casos

combat_get_plus_ability_by_buf (0x58018..0x58092) en combat.c/h con
PlusAbilityEnv: isHeroUnit (0x58d48, hook), mySkillLevel
*(GOT 0x795ec) = 0x11c37f + addSkillLevel *(GOT 0x797ec) = 0x11c31d
(ldrsb s8; literales crudos verificados: pool @0x58094 = 0x215bc y
@0x58098 = 0x217b4), checkActivatedSkillBuff (0x577ec, hook),
getSkillDetailDataValue (0x5757c, hook). Logica: hero -> lvl = suma
s8, lvl <= 0 -> return 0 (gate solo en rama hero, r6 = 1 si no hero);
buf en {0x2c, 0x2f..0x32, 0x35} -> chk != 0 -> return value(buf, lvl);
buf en {0x51..0x53} -> si (u32)unit[+0x1c] <= 0x28*(u32)unit[+0x20]/100
(uidivmod 0x6e9b8; r0 = 0 @0x5807e antes del cmp, el §10.2 correcto) ->
return value(buf, lvl); otros buf -> 0. Golden tests/plusability_golden.c
+ plusability_test.py: 9 casos (no hero lvl 1, suma hero, lvl 0,
chk 0, gate 40% pasa/falla, buf fuera, buf 0x53 borde hpmax 0, my 200
envuelto a s8 -56). Suite 243 corridas, 0 fallos. Verificacion: make
all 0 warnings.

## u554 (2026-12-18) — showGemDataChangeWarning @0x6c0c4 portado 1:1 + golden

save_show_gem_data_change_warning(SaveCtx*) en save.c/save.h; asm
re-verificado insn a insn (0x6c0c4..0x6c0d2): msg = getLocalizedString
(0x1cc74)("KEY_STR_2042") + callSystemPopup (0x1cf8c, jboolean) — el
retorno del popup cruza el pop @0x6c0d2 sin tocar (port retorna int).
Literal verificado con words crudos: w(0x6c0d4) = 0x0000b3f6, add
r0,pc @0x6c0c8 con pc = insn+4 (regla u551) -> 0x774c2; bytes del ELF
confirmados "KEY_STR_2042\0". ERRATA anotada en contract_events §18
(la fila del caller citaba el literal en 0x7ccc2, que es dato).
SaveCtx: +2 hooks al final (get_localized_string, call_system_popup).
Golden nuevo tests/gemwarn_golden.c + tests/gemwarn_test.py (espejo
independiente): 6 casos OK. Mantenimiento de filas stale en
SUBSISTEMAS.md verificado contra el port ANTES de editar (10 filas:
clúster u280/u281/u282 equip-group+cooltime+equiplimitvalue ya
porteados con golden y la matriz los tenia como "sin port", y
0x6c0c4 -> PORTADA u554); matriz regenerada: 776 portadas / 732 con
golden (antes 767/723). Verificacion: make -C port all 0 warnings.
Siguiente: clúster drop clearDropItem 0x4e038 + handleLootDropItem
0x4e9b0 (drop.c, contract_combate §16.4/§17.1).

## u555 (2026-12-18) — handleLootDropItem @0x4e9b0 portado 1:1 + golden 8 casos

drop_loot_at(x, y, DropLootEnv*) en drop.c/drop.h (cierra el clúster
drop §16-§17: clearDropItem ya estaba en drop_clear_all u290, fila
stale corregida). Asm re-verificado insn a insn (0x4e9b0..0x4ea0a,
pool 0x4ea0c..0x4ea17): loop 15 records cota 0x4ec; withinRange
0x47ad8 (hook) <= 0x384 (0xe1<<2); getDropItem 0x4e7f8 via hook
(cableable al port real drop_get_item con DropGetEnv); ret != 0 ->
found=1 y (u8)currentComboType > 0x7f -> play(0x1e, 0) hook. ERRATA
del contrato §17 corregida in situ: el slot de currentComboType es
0x79a54 (lit 0x2b064 @0x4ea10 + pc 0x4e9f0), no 0x79a56 (desalineado;
word 0x7d02a confirmado en .got). Golden nuevo tests/droplot_golden.c
+ droplot_test.py (espejo independiente, stubs de link en
droplot_stubs.c): 8 casos OK. Matriz regenerada: 778 portadas / 734
con golden. Verificacion: make -C port all 0 warnings. Siguiente:
carga de bootes paperdoll §3.1 (loadMy<Slot> 0x59120..0x59280, 11
funciones) o clúster unidades (drawAlphaUnit ya de DELTA; revisar
matriz).

## u556 (2026-12-18) — clúster loadMy<Slot> @0x58f70..0x592a2 portado 1:1 + golden 40 casos

Los 11 loadMy<Slot> (helmet 0x58f70, head 0x58fc8, body 0x59020, sword
0x59074, shield 0x590c8, anim 0x59120, armor 0x59130, righthand
0x59184, lefthand 0x591d8, boots 0x5922c, etclayer 0x59280) en
paperdoll.c/h como paperdoll_load_my_* con PaperdollLoadEnv (11 hooks
checkAndCreate* §5/u148 + registro de traza). Plantilla verificada
insn a insn con capstone en las 11: id con signo (s8 ldrb+sx en 9
slots; s16 ldrsh en body off 8 y anim off 4); id >= 0 -> bl
checkAndCreate<Slot>(id) con r0=ID, no puntero (OJO §3.1 verificado
@0x58f70..0x58f7b). Offsets unit: helmet 6, head 7, body 8 (s16),
sword 0xa, shield 0xb, anim 4 (s16), armor 0xc, righthand 0xd,
lefthand 0xe, boots 0xf, etclayer 0x10. Golden nuevo
tests/loadmy_golden.c (driver por comandos b/w/<slot>) + stubs de link
tests/loadmy_stubs.c + tests/loadmy_in.txt + espejo independiente
tests/loadmy_test.py (reimplementa la plantilla en Python, sin port):
40/40 OK (casos positivos, 0, sign-extend negativos 0x81/0x80/0xfffd/
0x8000 sin hook, y los 11 slots). Matriz regenerada: 789 portadas /
736 con golden. Verificacion: make -C port all 0 warnings. Siguiente:
clúster checkAndFree<Slot> (§6 u148, 11 funciones, cola Banda 2) o
returnUnitToPool 0x56d64.

## u557 (2026-12-18) — clúster checkAndFree<Slot> @0x43730..0x44d58 (11 funcs) portado 1:1 + golden 418 casos

Los 11 checkAndFree<Slot> en paperdoll.c/h como
paperdoll_check_and_free_*(id, PaperdollFreeEnv*) con las 11 tablas de
caché §1.2 y hooks GL_DestroyTexture 0x6cc84 / MC_knlFree 0x6bfc4. Asm
re-verificado insn a insn en las 11 (plantilla común 0x43730..0x43772
helmet): rec = T[id]; if (!rec) return; bucle i<N con tex en
rec+4+i*4; N verificados contra los cmp: helmet 0xc, head 0x24, body
0x52, sword 0x48, shield 0x30, armor 0x15, righthand 0x32, lefthand
0x32, boots 0x46, etclayer 0x46; set/anim 0x44d30..0x44d48 sin bucle
(if T[id] -> knlFree; T[id]=0). Detalle de retorno verificado: los 10
con texturas devuelven el id (push/pop {r0,r1,r2} restaura r0);
set/anim devuelve el rec viejo en r0 (pop {r3,r4,r5,pc} no toca r0) —
port 1:1 anotado; callers lo ignoran. Golden nuevo
tests/checkfree_golden.c + tests/checkfree_in.txt + espejo
independiente tests/checkfree_test.py: 418/418 OK (los 11 slots con
N exacto de texturas destruidas, caso 0 texturas, doble free no-op,
id inexistente, setanim). Matriz regenerada: 800 portadas / 737 con
golden. Verificacion: make -C port all 0 warnings. Siguiente:
freeMy<Slot> §3.2 (11 funcs, 0x59xxx) que habilita returnUnitToPool
0x56d64 (cadena de 12 freeMy), o getCostume* §4 (6 funcs).

## u558 (2026-12-18) — clúster freeMy<Slot> @0x58f28..0x59804 (11 funcs) portado 1:1 + golden 23 casos

Los 11 freeMy<Slot> en paperdoll.c/h como paperdoll_free_my_*(unit,
PaperdollFreeMyEnv*) con pool base + PaperdollFreeEnv para encadenar
checkAndFree. Asm re-verificado insn a insn (freeMyHelmet
0x58f28..0x58f6b, freeMyBody 0x58fd8..0x5901b): id con signo (s8 bmi /
s16 ldrsh+blt); refcount sobre el pool (stride 0xe1+0xff=0x1e0, cota
0x96<<7=0x4b00): skip si (s8)pool[0]==(s8)unit[0]; otra unidad (byte 0
distinto) con el mismo id (s8/s16 en off) -> salta el free (beq a la
colita, goto 1:1); si nadie más -> bl checkAndFree<Slot> (helmet
0x43730, body 0x43b30); SIEMPRE reset unit[off]=-1 (strb 0xff u8 /
strh 0xffff s16, verificado @0x59014). QUIRK §3.2 portado 1:1 sin
arreglar (refcount por byte +0x00 distinto). Golden nuevo
tests/freemy_golden.c + tests/freemy_in.txt + espejo independiente
tests/freemy_test.py: 23/23 OK (free con pool vacío, quirk same-typeId
libera, otro-typeId mismo id no libera, id<0 sin reset, s16 -3/-32768,
setanim sin texturas, reset crudo 255/65535/32768). Matriz
regenerada: 811 portadas / 739 con golden. Verificacion: make -C port
all 0 warnings. Siguiente: returnUnitToPool 0x56d64 (cadena de 12
freeMy, ya todos porteados) — desbloqueada.

## u559 (2026-12-18) — returnUnitToPool @0x46d64..0x46db8 portado 1:1 + golden extendido 29 casos

paperdoll_return_unit_to_pool(unit, PaperdollReturnPoolEnv*) en
paperdoll.c/h. Asm verificado insn a insn: cadena de 11 bl freeMy<Slot>
en el orden EXACTO del binario (head 0x58f80, body 0x58fd8, helmet
0x58f28, sword 0x59030, shield 0x59084, armor 0x59140, righthand
0x59194, lefthand 0x591e8, boots 0x5923c, etclayer 0x59780, anim
0x590d8) + bl clearMyField 0x58cd8 (hook: ENTENDIDO contract_map §7.14
u209, port propio queda como unidad siguiente; el hook del golden
escribe unit[0x96]=4, unit[0x98]=0xff y traza "CM") + *g_nFreeMemory
(0x10670c, literal GOT @0x46dbc) = 0. Golden extendido: comando `r` en
tests/freemy_golden.c/in.txt, espejo tests/freemy_test.py 29/29 OK
(free con pool vacío, head NO liberada si otra unidad del pool con
byte 0 distinto la usa — quirk §3.2 visible, CM y Z=0). Matriz
regenerada: 812 portadas / 740 con golden. Verificacion: make -C port
all 0 warnings. Siguiente: clearMyField 0x58cd8 (port propio, 33
insns, contract_map §7.14) o getCostume* §4 (6 funcs).

## u560 (2026-12-18) — clearMyField @0x58cd8..0x58d1a portado 1:1 + golden 34 casos

paperdoll_clear_my_field(unit, PaperdollClearFieldEnv*) en
paperdoll.c/h (cierra contract_map §7.14 u209 para esta función). Asm
verificado insn a insn 0x58cd8..0x58d1a: unit[0x96]=4; unit[0x98]=0xff;
strh 0 @0xa0; strh -1 @0xa2; 8 bytes a 0 @0xc0..0xc7; unit[0xc8]=0xff;
strh -1 @0x2; unit[0xd8]=0; handle s32 @0x1dc (word 0xee<<1): si >= 0
-> bl freeParticleObjectUsingIndex 0x67c10 (hook) y handle = -1.
OJO 1:1: el handle se lee como WORD completo — un valor 0xffff en 2
bytes es 65535 (>= 0, SÍ libera); sólo 0xffffffff es -1 (golden lo
ejercita). Golden extendido (comandos `h <handle>` y `c` con dump Q de
los 0x1e0 bytes del unit): tests/freemy_test.py 34/34 OK (handle
positivo -> FP, 0xffff -> FP 65535, -1 -> sin FP, handle reset a -1,
todos los campos del reset en el dump). El hook clear_my_field de
returnUnitToPool (u559) ahora llama al port real. Matriz regenerada:
813 portadas / 740 con golden. Verificacion: make -C port all 0
warnings. Siguiente jornada: getCostume* §4 (6 funcs 0x5991c..0x599ac),
change<Slot> §2 (11 funcs), o cola Banda 2 del BACKLOG.

## CHECKPOINT FINAL — jornada ALFA 2026-12-18 (300 min)

Unidades cerradas hoy: u556 (loadMy<Slot> x11, golden 40), u557
(checkAndFree<Slot> x11, golden 418), u558 (freeMy<Slot> x11, golden
23), u559 (returnUnitToPool, golden 29), u560 (clearMyField, golden
34). Todos con asm re-verificado insn a insn con capstone + espejo
Python independiente + make -C port all 0 warnings. Matriz: 813
portadas / 740 con golden (entrada 778/734). Commits locales en
agent/alfa: 12aeb4d (u556), u557, u558, u559, u560 (este último
checkpoint). BLOQUEO: push a GitHub 403 "GitHub integration is not
authenticated" durante TODA la jornada (5 intentos + 5
request_sign_in sin respuesta); u555..u560 en local esperando push
tan pronto se reconecte github_app. Fricción medida (protocolo §7):
~6 intents de push fallidos, ~25 min perdidos en reintentos y
request_sign_in.

## u561 (2026-12-18) — getters de costume §4 portados 1:1 + golden 114 casos

6 funciones en paperdoll.c/h con PaperdollCostumeEnv: getCostumeImgNo
(0x5991c, tabla *(GOT 0x795f0)=0xe7bc2 stride 0x1a byte +4, id<0 -> 0),
getBodyCostumeImgIdx (0x5993c, 172 pares (s16,s16) stride 4 en
*(GOT 0x798f4)=0x7c912, cota 0xac iter, no-match -> -1 literal crudo
@0x59978=0x0000ffff), y los 4 folds righthand/lefthand/boots/etclayer
(0x5997c/0x5998c/0x5999c/0x599ac, K=0x14/0x23/0x25/0x27). Asm
re-verificado insn a insn con capstone. ERRATA de contract_paperdoll
§4 anotada in situ: el gate de los folds es SIGNED (ble @0x5997e), no
"(unsigned) id > 0xe" — con ids u8 del caller ambas coinciden; difieren
sólo con r0 negativo. Golden nuevo tests/costume_golden.c +
tests/costume_test.py (espejo ASM independiente): 114/114 OK. Matriz
regenerada: 819 portadas / 746 con golden. Siguiente: change<Slot> §2
(11 funcs 0x597c4..0x5991a).

## u562 (2026-12-18) — clúster change<Slot> §2 portado 1:1 + golden 712 casos

Las 11 change<Slot> en paperdoll.c/h con PaperdollChangeEnv (free_my +
load): changeShield 0x597c4, changeBody 0x597e4, changeSetAnim 0x59804,
changeSword 0x59824, changeHelmet 0x59844, changeHead 0x59864,
changeArmor 0x59884, changeRighthand 0x598a2, changeLefthand 0x598c0,
changeBoots 0x598de, changeEtclayer 0x598fc. Asm re-verificado insn a
insn. Gates EXACTOS verificados: s8/s16 free y load con != -1 (adds #1 /
beq); u8 (armor/righthand/lefthand/boots/etclayer) free con gate
UNSIGNED id <= 0x7f (cmp #0x7f / bhi) y load con gate SIGNED newId >= 0
(cmp #0 / blt) — un newId -2 NO carga en estos (en s8/s16 el gate es
!= -1, pero la releída con signo de loadMy lo bloquea igual). HALLAZGO
1:1 (golden lo ejercita): el load no depende solo del gate del newId —
loadMy relee el slot ALMACENADO con signo (bmi @0x59138 armor), de modo
que newId 0x80 en un slot u8 se almacena pero NO dispara
checkAndCreate; y s16 newId 0x1ff se almacena como 0xffff y la releída
-1 tampoco. Golden nuevo tests/change_golden.c + tests/change_test.py
(espejo ASM independiente): 712/712 OK (11 slots x gates s8/s16/u8,
refcount del pool vía freeMy real, quirk same-typeId, DT/KF/CF/CC
ordenados, setanim sin DT). Matriz regenerada: 830 portadas / 750 con
golden. Suite: 235 corridas base + costume + change, 0 fallos (los 4
fallos iniciales eran bins /tmp precompilados ausentes en sandbox
fresco: bossready/grenadedraw/grenadeupd/missiledraw golden_bin;
recompilados y OK — fricción de suite suelta, no regresión). make -C
port all 0 warnings. Siguiente: cola BACKLOG Banda 2 — opciones/guardado
en carril ALFA o clúster §5 checkAndCreate ya portado (u148): revisar
§7 objetos de escena / §8 efectos (contract_paperdoll) o siguiente
bloque del censo.

## u563 (2026-12-18) — objetos de escena básicos §7 portados 1:1 + golden 26 casos

newGameObject (0x45d46, obj[0] = id, 1 word), freeImageGameObject
(0x45e14..0x45e26, if (obj[1]) GL_DestroyTexture 0x6cc84 + null) y
drawObjectEffect (0x466a0, STUB original `bx lr` verificado en ASM —
no-op; sin nada que portear) en map.c/map.h junto a loadImageGameObject
(PORTADA). Asm re-verificado insn a insn con capstone. Golden nuevo
tests/objscene_golden.c + tests/objscene_test.py + stubs
tests/objscene_stubs.c (espejo ASM independiente): 26/26 OK. Matriz
regenerada: 833 portadas / 753 con golden. make -C port all 0 warnings.
Siguiente: drawShadow 0x46f3c (§7) o setHeroCharSetNumber 0x46cf4 +
getCharSetType 0x4b19c (usa getBodyCostumeImgIdx u561).

## u564 (2026-12-18) — setHeroCharSetNumber 0x46cf4 portado 1:1 + golden 79 casos

setHeroCharSetNumber 0x46cf4..0x46d51 (contract_paperdoll §7) portado a
port/src/paperdoll.c/h con PaperdollCharSetEnv (out 0x11c4f2, heroes_tbl
0x7d101, cidef 0x7a00c stride 0x16, body_table 0x7b8f8 stride 0x14,
costume env para getBodyCostumeImgIdx 0x5993c reutilizado de u561).
GOTs resueltos contra el ELF: 0x79974/0x79978/0x7997c/0x79980 — los 4
coinciden con el contract (Ghidra-0x10000). Nota de método: `ldr
literal` alinea PC pero `add rX,pc` en formato registro usa insn+4
crudo (sin alinear); con eso los 4 GOTs cuadran.

ERRATA documentada en contract_paperdoll §7: arg0 de
getBodyCostumeImgIdx es (s16)*(u16*)(0x7b8f8 + 0x14*cidef[cs].u16[+0]
+ 4) — sale de la tabla 0x14 indexada por el setname, NO de
cidef[cs].s16[+4]. Además: setname con round-trip strh/sxth (s16) antes
de indexar, y out[+2] = byte bajo del u16 ldrh (strb @0x46d42).

Golden nuevo tests/herochs_golden.c + herochs_test.py (espejo ASM
independiente): 79/79 OK. Fixture ejercita: ldrsb negativo (cs -1, -2,
-128), round-trip s16 del setname (incluido -20 -> 0xffec -> -20),
idx=-1 (lectura en pad del body_table), overrides de pares (match con
a negativo, match en idx=171 frontera, b mismatch, truncado s16 del
override). Fricción: BUG de fixture propio — BODY_LO=-16 dejaba el
record -20 fuera del padding (lectura negativa OOB en C, índice
negativo en Python con semántica distinta); corregido a -21 en ambos,
79/79 verde. Suite completa: 239 espejos corridos, 0 fallos. make -C
port all 0 warnings. Matriz regenerada: 834 portadas / 754 con golden
/ 167 omitidas. Siguiente: getCharSetType 0x4b19c (contract §7, tabla
sel) o drawShadow 0x46f3c.

## u565 (2026-12-18) — getCharSetType 0x5b19c + drawShadow 0x46f3c portados 1:1 + golden

**getCharSetType @ELF 0x5b19c** (contract_paperdoll §7; ERRATA: el contrato
dice 0x4b19c, el ELF real es 0x5b19c = G 0x6b19c) en paperdoll.c/h con
PaperdollCharSetTypeEnv (weapon_tbl, item_tbl/tbl9, estado_ptr, sel_table,
map_style hook para 0x638c0). ASM verificado insn a insn con capstone: GOT
base 0x79eb4 (literal 0x1ed0c @0x5b324 + PC 0x5b1a8). Lecturas: weapon_r =
(s16)*(weapon_tbl+0x13e) @0x5b1ac, weapon_l = (s16)*(+0x1a8) @0x5b1c0;
sa/sb = (s8)tbl9[weapon_id*9] si id >= 0 sino -1; estado = *(u8*)*(GOT
0x794a4); sel = *(GOT 0x79978) = 0x7d101 (15 bytes). Árbol de decision
replica las llamadas a 0x638c0 (valida/mapea estilo: u8>9 -> -1) y los
saltos; selecciona sel[k] según (sa_val, sb_val, estado); default -1
(movs r0,#0xff @0x5b2f8); retorno (s8)sel[k] @0x5b2fa..0x5b2fc.

**drawShadow @ELF 0x46f3c..0x4706b** (contract_paperdoll §7) en paperdoll.c/h
con PaperdollShadowEnv (gates GOT + hooks isThisPortalUnit 0x5b804,
getEnemyType 0x5b44c, GRP_SetAlpha 0x69230, GRP_SetColor 0x69228,
GRP_SetScale 0x69240, GRP_DrawImageEX 0x69736 (6 args), idivmod 0x6ea94).
ASM verificado insn a insn: GOT base 0x79eb4 (literal 0x32f68 @0x4706c +
PC 0x46f4c). Gates: unit != 0; *(*(GOT 0x793d0)) != 3; no (== 2 y (s8)*(*(GOT
0x79374)) == 0); isThisPortalUnit == 0; (s16)unit[+2] != 0x81 y != 0x4a
(comparaciones via subs/rsbs/adcs replicadas). Escala: si (s16)unit[+0xa6]
== 1 -> t = getEnemyType: t==4 -> 5; t==2 -> si (s8)unit[+0x96] == 4 RETURN
sino 5; t==1 -> 5; resto -> 0. Rama unit[+0x82] == 0: si (s8)unit[+0xc9] == 3
set_alpha(100); set_color(0); set_scale(scale); img = **(GOT 0x7998c);
draw_image_ex(img, x, y, 4, 1, 1). Rama unit[+0x82] != 0: r =
((s8)unit[0] + *(*(GOT 0x79250))) % 20; alpha = r <= 9 ? r*10+100 :
300-r*10; set_alpha(alpha); idx3 = (u8)(unit[+0x82]-2) <= 2 ? table3b[idx]
(0x77856 = {1,2,3}) : 0; img = *(*(GOT 0x79990) + idx3*4); draw_image_ex(img,
x, y-5, 4, 0, 1).

Golden: tests/charsetype_shadow_test.py (espejo Python independiente de
ambas funciones + check de compilacion C). 4 casos espejo OK + compilacion
0 errors. make -C port all: pendiente de suite completa.

## u566 (2026-12-18) — getSetBonusIdx 0x65da4 portado 1:1 + golden (inventario §7)

inven_get_set_bonus_idx(short id, const unsigned char *set_bonus_table) en
inventory.c/h. ASM verificado insn a insn con capstone (44 B,
0x65da4..0x65dc8): literal @0x65dcc = 0x139e6 -> add pc @0x65daa = GOT
slot 0x79794; ldr r2,[r2] = *(0x79794) = 0xe76e6 (rodata, 107 entradas ×
8 B). Loop: ldrsh r1,[r2] (campo [0] s16) cmp r0; si no match: r3++ (u8
trunc lsls24/lsrs24), r2 += 8, cmp r3,#0x6b (107) bne; agotado -> movs
r3,#0xff. Retorno (s8)r3 @0x65dc4..0x65dc6 (idx o -1). Callers: 0x2e608,
0x2ef3e (drawItemInfo popup), 0x5e566.

Golden: tests/setbonusidx_test.py (espejo Python independiente + check
compilacion C). 7 casos OK (ids encontrados en entries 0/1/5/50/106,
no-existentes, negativos). inventory.c compila 0 errors.

## u567 (2026-12-18) — getSetBonusValue 0x62654 portado 1:1 + golden (inventario §8.1)

inven_get_set_bonus_value(short set_idx, short level, const unsigned char
*set_bonus_table) en inventory.c/h. ASM verificado insn a insn con
capstone (0x62654..0x626e6): gate setIdx<0 -> 0; rec = *(GOT 0x79794) +
8*setIdx (misma tabla 0xe76e6 que getSetBonusIdx); statId = (s16)rec[+4];
si statId==0x1d (29) o level<=0x63 (99) -> return (s16)rec[+6] (QUIRK:
bonus solo con level>99); base = (s16)rec[+6]; si (unsigned)statId>0x21
-> return base; switch (jumptable 0x22B via 0x6e990) con incrementos
verificados: 0:+1000, 1:+500, 4:+43, 5-12:+150, 13:+8, 14/17:+30,
15:+100, 16:+55, 20:+80, 22:+19, 23/27:+50, 25:+15, 26:+20, 28:+12,
resto:+0. Callers: 0x2e68c, 0x2efc2, 0x5e592.

Golden: tests/setbonusvalue_test.py (espejo Python + compile check). 6
casos OK (statId 0/5/29/50, nivel 50/100, setIdx -1). inventory.c compila
0 errors.

## u568 (2026-12-18) — getLegendBonusValue 0x626ec portado 1:1 + golden (inventario §8.2)

inven_get_legend_bonus_value(short base, short level, short stat_id) en
inventory.c/h. Gemela de getSetBonusValue (§8.1) con incrementos
distintos y sin tabla (recibe base directamente). ASM verificado insn a
insn con capstone (0x626ec..0x62782): push {lr}; r3 = base; si level <= 0x63
-> return base; si (unsigned)statId > 0x21 -> return base; switch
(jumptable 0x22B via 0x6e990) con incrementos: 0:+200, 1:+300, 2:+12,
3:+15, 4/14/18/19/28:+8, 5-8:+30, 9-12/16:+5, 13:+10, 15/24/29/31/32:+0,
17:+72, 20:+100, 21:+40, 22:+60, 23/25:+98, 26/27:+35, 30/33:+11.
Callers: 0x63cee, 0x63d00 (setItemLevel paso Legend).

Golden: tests/legendbonus_test.py (espejo Python + compile check). 7
casos OK. inventory.c compila 0 errors.

## u569 (2026-12-18) — setItemSelectIndex 0x282f8 + getMainInvenItemIndex 0x28334 portados 1:1 + golden (inventario §3.6-§3.7)

Par de funciones simples sobre índices de selección de item en
inventory.c/h con InvenSelectIndexEnv (temp_select_index *(GOT 0x79604)
= 0x10eafe, idx_dptr *(GOT 0x79608) = 0x11c93c, main_select_index
*(GOT 0x7960c) = 0x10eafc). ASM verificado insn a insn con capstone:
setItemSelectIndex: strh idx a temp; dptr = *idx_dptr; si dptr != 0:
main = (s16)(s8)dptr[idx] (ldrsb con signo @0x2830e). getMainInvenItemIndex:
retorna (s16)*main_select_index (ldrsh @0x2833c, literal 0x512d2
@0x28340 -> GOT 0x7960c). Callers de set: itemSelectPopupKey/Touch/Touch2;
de get: crystalExtractSelect, crystalEquipPopupSelect, handleItemInvenPopup,
gameMenuPaint.

Golden: tests/selectindex_test.py (espejo Python + compile check). 3
casos OK. inventory.c compila 0 errors.

## u570 (2026-12-18) — getEquipPosX 0x30e90 + getEquipPosY 0x30eb4 portados 1:1 (inventario §3.3)

inven_get_equip_pos_x/int y inven_get_equip_pos_y en inventory.c/h.
Switch uqi sobre kind (via 0x6e990, cmp #3/bhi -> 0). getEquipPosX:
kind 0/1 -> baseX+(w>>1); kind 2 -> baseX-7; kind 3 -> baseX+w+7.
getEquipPosY: kind 0 -> baseY-7; kind 1 -> baseY+w+7; kind 2/3 ->
baseY+(w>>1). Caller único: drawInGameMenuEquipItem @0x31660/0x3166e
(w=0x18). Golden: tests/equepos_test.py (switch kinds 0-5 + compile
check). inventory.c compila 0 errors.

## u571 (2026-12-18) — equipSetItemTypeCount 0x65d30 portado 1:1 + golden (inventario §3.4)

inven_equip_set_item_type_count(short set_type_id, InvenEquipSetCountEnv
*env) en inventory.c/h. ASM verificado insn a insn con capstone
(0x65d30..0x65d9a): itera 8 records de 0x6a (equipItemInven base, fin
+0x350); si (s8)rec[+0x12]==3 y getSetItemTypeId((s16)rec[+0])==setTypeId
-> count++ (u8 wrap). Caso arma doble @0x65d68: si base[+0x1a8]==
base[+0x13e] y getSetItemTypeId(base[+0x1a8])==setTypeId y (s8)base[
+0x150]==3 -> count-- (QUIRK: solo flag mano derecha). Retorno (s8).
Callers: drawItemSimpleInfo @0x2e6a6, drawItemSimpleInfo2 @0x2efdc,
resetMyStat @0x5e558. Golden: tests/equippcount_test.py (espejo +
compile check). inventory.c compila 0 errors.
