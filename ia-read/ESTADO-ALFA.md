# ESTADO - lane ALFA (open-aurum)

Unidad actual: u60 COMPLETADA - attackEnemyUsingSkill @0x67418 PORTADA
(combat.c). Ultima funcion FALTANTE de mi carril Fase 0: carril sin
FALTANTEs. combat_attack_enemy_using_skill(env, benv, req): req +4 skill,
+8 idx pool 0x8935c, +0xc dir byte, +0x20 px, +0x24 py; detail = 1 heroe /
(s8)((u8)base[skill]+(u8)add[skill]) con slots 0x897ec/0x895ec; mult
(s16@+6 de skill_tbl0x12 0x89bf8) -> px/py += mult*(s8)dir_tbl[dir*2/+1];
shape 0 -> setHitNewPos (swap w/h dir 2/6 + centrado); modo u16@+0xe 0 ->
searchCloseTargetInsideRange + skillHitUnit + flyMeToTheMoon; modo 1 ->
shape 0 = attackEnemyInRect / shape 1 = attackEnemyInCircle con r=w.
Slot 0x89bf8 es R_ARM_RELATIVE sin addend (runtime): skill.c (u46) lo
mapea a SKILL_DESC_TABLE @ELF 0xd9a66; con la tabla real ninguna fila
activa modo 0/1 (u16@+0xe: 0xffff x112, 0x0101 x9, 0xff01 x4, 0x0100 x3
en 128 filas) - el golden ejercita las ramas con filas sinteticas (flag
t12=) y anade un caso negativo con la fila real 1 (todo 0xff). Sin
callers directos (no existe bl 0x57418 en .text): llamada por puntero de
funcion/despachador. Golden: op aeu + flags t12=/auidx=/adir=, 8 casos
(55-60). Hallazgo del golden: searchCloseTargetInsideRange devuelve
units + charIdx*0x1e0 (best = u[0], no el pool-idx escaneado) - quirk
1:1 del asm; los casos deben alinear charIdx con pool-idx. Suite dorada
0 FALLA. make all + make rayapp: 0 warnings. Matriz: 580 portadas,
363 con golden.

Siguiente: Fase 0 - auditar estado real fila a fila del resto de
subsistemas sin-golden (UNIDADES 36, PAPERDOLL 20; LOOP 21 es del
COORD).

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
