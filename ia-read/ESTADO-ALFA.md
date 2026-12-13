# ESTADO - lane ALFA (open-aurum)

Unidad actual: u59 COMPLETADA - resetGrenade @0x4b9d8 y
setCanUseSkillMap @0x4f3e0 PORTADAs (zone). zone.c: zone_reset_grenade
(A[0]=0, A[0x24]=0, setUnitStatus(*lider,0,env=NULL seguro en status 0),
flag=0; slots 0x799ac/0x79318/0x79364) y zone_set_can_use_skill_map
(excepciones 0x5c/0x2b/0x44/0x18/0x6e y rango 0xdd..0xe3 -> 1; si no,
record MAP_DATA +0x24: 3 shorts +2/+4/+6 < 0 -> 0, si no 1; out slot
0x79afc). Hooks reset_grenade/set_can_use_skill_map RETIRADOS del env
(precedente u57/u58: codigo de juego -> llamada directa); los stubs
h_scus/h_gr se quitan del driver y los pasos 7/8 del golden ejercitan
las funciones reales (arrays md del driver agrandados a 256 records:
habia OOB latente con cur=9). Golden: ops rg/scus + seeds
gr0/gr24/gflag/cus/ust/uac + linea R del dump; 5 casos nuevos (S11/S12),
20 checks OK. Suite dorada: 0 FALLA. make all + make rayapp: 0 warnings.
Matriz: 579 portadas, 362 con golden. Mi carril de Fase 0 sin FALTANTEs.

Siguiente: Fase 0 - auditar estado real fila a fila del resto de
subsistemas sin-golden (UNIDADES 36, PAPERDOLL 20; LOOP 21 es del
COORD). attackEnemyUsingSkill @0x67418 (fila 214) es FALTANTE:
candidato natural con las tablas de detalle enemigo ya resueltas
(0x897ec/0x895ec).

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
