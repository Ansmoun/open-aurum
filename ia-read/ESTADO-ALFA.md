# ESTADO - lane ALFA (open-aurum)

Unidad actual: u56 COMPLETADA - golden de searchSwordUnitAttack
@0x5bef0. Driver CLI `combo` op `swa` + flags gate=/uc=/ui=/u= en
port/src/main.c (precedente u47-u49, ops de driver para goldens);
espejo Python en tests/combo_test.py (7 casos nuevos 38-44, 44 en
total): caja de ataque con setHitNewPos @0x673e8 (w=0x36/h=0x48
intercambiadas si dir 2/6), fallback de rango cuadrado
(CHAR_DATA[cls*0x1a+4], clase 0 = 50), getTargetDirectionU, y side
effects: setUnitStatus(u,2) + setCombo + sword_queue_byte(0x89370)=0
+ sword_active(0x89a70)=1. Suite dorada: 0 FALLA. make all +
make rayapp: 0 warnings. Matriz regenerada: 574 portadas, 354 con
golden (COMBATE/SKILLS queda sin huecos de golden: 0).

Siguiente: Fase 0 - hooks sin implementar de mi carril (deuda del
port, pseudocodigo en extracted/pdc/): attackEnemyInCircle @0x631bc,
attackEnemyInRect @0x632e0, createAttackEffect @0x32fec,
resetGrenade @0x4b9d8, setCanUseSkillMap @0x5f3e0. Despues auditar
estado real fila a fila del resto de subsistemas sin-golden
(UNIDADES 36, PAPERDOLL 20; LOOP 21 es del COORD).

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
