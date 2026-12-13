# ESTADO - lane ALFA (open-aurum)

Unidad actual: Fase 0 - auditoria de las filas sin golden de COMBATE/
SKILLS: 6 falsas PORTADAs corregidas a FALTANTE en SUBSISTEMAS.md
(attackEnemyInCircle/Rect, createAttackEffect, resetGrenade,
setCanUseSkillMap: hook declarado sin implementacion; warKeyFire:
emulado parcial en rayapp, deuda M2b). Solo searchSwordUnitAttack
@0x5bef0 esta implementada de verdad y sin golden -> golden en curso.

Siguiente: golden de searchSwordUnitAttack (u56); despues, hooks sin
implementar = deuda del port (atacar los de mi carril: hooks de
combat/zone); resto de subsistemas sin-golden: auditar estado real
fila a fila como en COMBATE/SKILLS.

Bloqueos: ninguno. warKeyFire vive en rayapp.c (del COORD): el hueco
queda anotado, no lo toco.

Sesion: 2026-12-13, inicio 01:17 UTC, tope 08:47 UTC (protocolo v1:
modo cierre 06:17, push obligatorio 08:37).

Rama: agent/alfa.
