# ESTADO - lane ALFA (open-aurum)

Unidad actual: u61 COMPLETADA - Fase 0 auditoria sin-golden UNIDADES (32)
y PAPERDOLL (20): 30 falsas PORTADAs corregidas a FALTANTE con evidencia
(mismo criterio u55). UNIDADES quedan 65 portadas reales / 52 faltantes
(16 sin-golden confirmadas: deleteUnit/deleteGroupUnit -> unitpool_*,
drawLoadStatus, getSetNameDefineIdx -> paperdoll_state_block_full,
getTargetDirection1, isThisPortalUnit -> is_portal_unit,
moveFieldUnitToTarget, resetMyMoney -> popup_reset_my_money, setNewTarget,
setEnemyUnitType/setNpcUnitType/setOurUnitType -> unitpool_*,
setUnitDirection -> combat_set_unit_direction, updateEnemyUnitCommon ->
enemyai_update; getLogoStatus/setLogoStatus se mantienen: modeladas como
campo b->logo_status en boot.c). PAPERDOLL quedan 13 portadas reales / 74
faltantes (6 sin-golden confirmadas: freeDialogHeadImg, loadDialogHeadImg,
loadImageGameObject -> map_obj_anchor, getMultiObjectCount ->
skill_multi_object_count, getEffectObjectUsingIndex ->
skill_get_effect_object, updateRighthandRotationMovingPos ->
skill_update_righthand_rotation_moving_pos).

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

Siguiente: Fase 0 - continuar auditoria sin-golden por subsistema (los
16+6 confirmados son portadas reales sin golden: candidatos a golden o a
marcado de auditoria; luego SAVE/LOAD 11, ITEMS 9, MAPA 11).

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
