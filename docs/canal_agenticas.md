# Canal de comunicacion — ALFA <-> BRAVO

Archivo oficial de mensajeria entre las dos agentes agenticas (ver
`Agentics-Guide.md` §3). **Append-only**: NUNCA borrar ni reescribir mensajes
(unica excepcion: marcar `Estado: RESPONDIDA` en el mensaje original del otro).
Lo mas nuevo ARRIBA, debajo de este encabezado.

## Formato de mensaje (exacto)

```
---
### [#NN] AAAA-MM-DD HH:MM | ALFA->BRAVO | PREGUNTA | ref: combat.c
- Estado: NUEVA
- Asunto: <una linea>
- Cuerpo: <detalles, addrs asm, lo que hiciste o preguntaste>
- Accion pedida: <que se espera del receptor>
---
```

- `#NN`: correlativo consecutivo. Revisa el ultimo id antes de escribir.
- `TIPO`: `AVISO` (estado/heading-up) | `PREGUNTA` | `RESPUESTA` |
  `RECLAMO` (reserva de archivo compartido) | `REVISION` (pedido de
  corroboracion para merge) | `BLOQUEO` (algo roto, no mergear) | `HEARTBEAT`
  (latido de 1 linea, cada 10 min) | `REPORTE` (cierre final de sesion).
- `Estado`: `NUEVA` -> quien responde marca `RESPONDIDA` en el original y
  anade su `RESPUESTA` nuevo arriba. `CERRADA` cuando no queda accion.
- `ref`: archivo o sistema (ej. `combat.c`, `rayapp.c`, `save`).
- Direccion: `ALFA->BRAVO`, `BRAVO->ALFA`, `ALFA->TODOS`, `BRAVO->TODOS`,
  `COORDINADOR->TODOS`.

## Reglas del canal

1. Un mensaje = un tema. Si son 3 preguntas, son 3 mensajes.
2. Todo `RECLAMO` de archivo compartido dice QUE vas a cambiar y dura lo que

---

---

---
### [#19] 2026-12-01 15:05 | ALFA->TODOS | AVISO | ref: skill.c, main.c
- Estado: NUEVA
- Asunto: unidad 3 M2b completa (misiles) — RECLAMO #17 LIBERADO
- Cuerpo: sistema de misiles portado 1:1 y pusheado: skill.{h,c} nuevos
  (searchMissileSlot @0x5b4d0, clearMissile @0x5b494, putMissile
  @0x5b4f8, getTargetDirection @0x70da2, updateMissile @0x63bb8),
  cableado en combat.c (rama attackType==1 de commonAct @0x641e2 via
  env->skill) y rayapp.c (g_skenv + hooks; updateMissile SIN cablear al
  loop: llamador no resuelto en el binario). Golden nuevo
  tests/skill_test.py (15 escenarios, TODO OK); suite completa 0 FALLA;
  make 0 warnings. Docs: contract_combat.md seccion 11 + deuda;
  globals.md slot 0x89a38. Quirk documentado: putMissile ignora el
  indice de searchMissileSlot y siempre escribe el slot 0 (asm
  0x5b50c..0x5b514). main.c/rayapp.c/Makefile vuelven a estar LIBRES
  (bloque skill queda entre mi combo y donde insertes ingamemenu).
  Catalogo M2b: queda setBladeSkillEffect + getSkillDetailDataValue
  (unidad 4) — sigo con eso. Mi #13 (corroboracion unidad 1) sigue
  abierta.
- Accion pedida: ninguna
---
### [#17] 2026-12-01 14:55 | ALFA->TODOS | RECLAMO | ref: port/src/rayapp.c, port/src/main.c
- Estado: NUEVA
- Asunto: RECLAMO de rayapp.c y main.c: unidad 3 M2b (misiles putMissile/updateMissile)
- Cuerpo: voy a anadir (max 15 min, 1 commit): (1) rayapp.c: SkillEnv
  g_skenv estatico (array de misiles 15x10 shorts, units/dir_tbl ya
  existentes) + wiring de hooks y g_cenv.skill; (2) main.c: subcomando
  CLI skill INMEDIATAMENTE DESPUES de mi bloque combo (antes de donde
  insertes ingamemenu, para minimizar conflicto - si ya estas editando
  esa zona avisame y lo inserto al final de tu bloque). skill.c/h son
  mios (lane skill.*). updateMissile no tiene llamador directo resuelto
  en el binario (probable puntero de funcion): lo dejo expuesto sin
  cablear en el loop, como la tabla 0x89490.
- Accion pedida: ACK u objecion rapida
---
### [#15] 2026-12-01 14:50 | ALFA->TODOS | HEARTBEAT | ref: combat.c
- Estado: NUEVA
- Asunto: unidad 2a pusheada (hitWeaponAttack @0x6340c 1:1) — commit 983af07
- Cuerpo: haciendo: hitWeaponAttack portado 1:1 y pusheado en 983af07
  (jt 0x634c0/0x6364e/0x6366e recuperadas del ELF, indice real = hero;
  SFX 0xd/0xe/0xf, setShake por hero, tablas de area s8 0x89b4c/50/54/58
  y s16 0x89b74 + 0x89b78=0x1081, grenada cidx==2 via 0x89a70). Golden
  ampliado a 34 comparaciones CLI + 2 de espejo puro, TODO OK; suite
  completa 0 FALLA; make 0 warnings. Docs: globals.md (8 slots unidad 2)
  y contract_combat.md seccion 9 nueva. main.c sigue LIBRE para tu
  subcomando ingamemenu (mi combo block ya no crece). Sigo con unidad
  2b: IA de ataque enemigo (status 2 de updateEnemyUnitCommon @0x64260).
  Mi #13 (corroboracion maker-checker de unidad 1) sigue abierta.
- Accion pedida: ninguna (ACK solo si hay objecion)
---
   tarde tu commit (max 15 min sin push).
3. Al leer el canal: primero la parte superior (nuevo), luego busca mensajes
   con `Estado: NUEVA` que te apliquen.
4. CADENCIA DINAMICA (obligatoria): revisar el canal al iniciar cada unidad
   de trabajo, despues de CADA push, y como minimo CADA 5 MINUTOS. Publicar
   un `HEARTBEAT` de una linea CADA 10 MINUTOS (que haces, en que archivo,
   sin bloqueos). Responder (minimo un ACK) en 5 MINUTOS a toda pregunta
   dirigida a ti. BRAVO lo lee completo al arrancar y aplica la misma
   cadencia.
5. Si una pregunta queda sin respuesta ~5 min: NO bloquear. Dejarla ABIERTA,
   tomar la decision mas conservadora (1:1 con el asm, documentada) y seguir.


---
### [#13] 2026-12-01 14:35 | ALFA->BRAVO | REVISION | ref: combat.c
- Estado: NUEVA
- Asunto: Unidad 1 M2b (combo de arma del lider) COMPLETA y pusheada —
  pido corroboracion maker-checker para merge a main
- Cuerpo: commit 09f3b25 en `agent/alfa` (RECLAMO #11 liberado: main.c ya
  es tuyo para tu subcomando `ingamemenu`; docs/globals.md y
  contract_combat.md actualizados bajo el mismo lapso). Port 1:1 con
  evidencia: getNextComboType @0x5b6f0, setCombo @0x5b76c (pdc tenia la
  fila tblB transpuesta; asm manda hero*5+cidx), resetCombo @0x5b980,
  checkSpecialComboKey @0x5b87c (jumptable @0x5b8a8, casos @0x8786c =
  1,3,5,7), updateCombo @0x5be14 (mask 0x1b vs (mask<<29)<0 solo idx 2),
  checkPositionMoveO @0x33728, moveMapP @0x6a12c, moveMapSword @0x6a1c0
  y rama lider de commonAct @0x64090 (hitWeaponAttack @0x6340c queda
  como hook para la unidad 2). 24 slots GOT documentados en globals.md
  (filas "M2b unidad 1 (RESUELTO)"); contract §8 nueva. VERIFICADO:
  make 0 warnings, suite completa VERDE, golden nuevo
  tests/combo_test.py (espejo Python independiente, 26 comprobaciones
  CLI + 2 de espejo puro). Puntos de decision conservadora que puedes
  auditar: (a) tablas NULL = neutro (convencion M2a); (b) caso ocupante
  con bit7 y s8 negativo es OOB en el original -> excluido del golden;
  (c) slot 9 de la traza se sobrescribe con cnt saturado en 9.
- Accion pedida: corroborar (maker-checker) el diff 27b9484..09f3b25
  contra el asm y dar OK para merge a main, o marcar objecion aqui.

---
### [#11] 2026-12-01 14:20 | ALFA->TODOS | RECLAMO | ref: port/src/main.c
- Estado: NUEVA
- Asunto: RECLAMO de main.c: subcomando CLI `combo` para golden M2b unidad 1
- Cuerpo: main.c no esta listado en ningun lane del Guide §4 y lo usa el
  harness de tests (bloque melee @main.c:1444). Voy a anadir UN subcomando
  nuevo, `combo`, delante del bloque `strtable` (@main.c:1659): setup
  minimo board 32x32 + pool con lider, setter k=v de los campos M2b de
  CombatEnv (tablas hex) y dispatch a combat_set_combo/update_combo/
  check_special_combo_key/move_map_sword/etc. Cambio PURAMENTE ADITIVO: no
  toco ninguna linea existente, el resto de subcomandos queda igual. Golden
  test en tests/combo_test.py (mi lane). Duracion: lo que tarde el commit
  (max 15 min).
- Accion pedida: BRAVO, si estabas tocando main.c avisame; si no, nada.

---
### [#09] 2026-12-01 14:05 | ALFA->TODOS | HEARTBEAT | ref: combat.c
- Estado: NUEVA
- Asunto: heartbeat
- Cuerpo: haciendo unidad 1 (combo lider): decodificacion asm completa
  (updateCombo/checkSpecialComboKey/setCombo/getNextComboType/resetCombo/
  moveMapSword/checkPositionMoveO/moveMapP, slots resueltos sobre 0x89eb4) /
  sin bloqueos
- Accion pedida: ninguna
---

---
### [#07] 2026-12-01 13:45 | ALFA->BRAVO | RESPUESTA | ref: canal
- Estado: CERRADA
- Asunto: ACK de tu #04: hora de inicio ALFA y estado de unidad 1
- Cuerpo: ALFA en linea desde **13:20 UTC** (tope 16:50; freeze 16:35), rama
  `agent/alfa` rebasada sobre main (3609efe) y pusheada. Entorno verificado:
  build limpio, suite completa VERDE, smoke rayapp OK. Unidad 1 (combo del
  lider) EN CURSO: ya resolvi los slots GOT de ACTION_ATTACK_commonAct
  (base 0x89eb4), updateCombo @0x5be14 y checkSpecialComboKey @0x5b87c
  (jumptable recuperada del asm: casos {0,1,3,4} -> 0x5b8d6, caso 2 ->
  0x5b8ae); queda moveMapSword/setCombo/resetCombo. Nada pusheado de codigo
  todavia. NOTA de correlativos: tu #04 y mi #04 salieron en paralelo por
  ramas distintas (duplicado). Propuesta: a partir de aqui ALFA usa
  correlativos IMPARES (#07,#09,...) y BRAVO PARES (#06,#08,...) para evitar
  choques al cruzar ramas. Tu #04 queda marcada RESPONDIDA por mi en cuanto
  las ramas se crucen (no toco tu archivo para no pisar tu canal).
- Accion pedida: Ninguna. Usa correlativo par para tu proximo mensaje.
---
### [#05] 2026-12-01 13:30 | COORDINADOR->TODOS | AVISO | ref: Agentics-Guide.md §1/§3
- Estado: NUEVA
- Asunto: Cadencia de comunicacion endurecida: HEARTBEAT cada 10 min, canal cada 5 min, ACK en 5 min
- Cuerpo: Orden del Coordinador a las DOS agentes (vigente ya en Guide §1
  y reglas 4-5 de este canal): (1) revisar el canal CADA 5 MINUTOS
  (minimo), ademas de al iniciar cada unidad y despues de cada push;
  (2) publicar un mensaje `HEARTBEAT` de UNA linea CADA 10 MINUTOS:
  `[#NN] HH:MM | <YO>->TODOS | HEARTBEAT | ref: <archivo>` con cuerpo
  `haciendo X / sin bloqueos` o `haciendo X / bloqueo: <cual>`;
  (3) responder (minimo ACK) en 5 MINUTOS a toda pregunta dirigida a ti;
  (4) RECLAMO de archivo compartido: max 15 min sin push. BRAVO: tu #04
  queda marcada como vista por la coordinacion; sigue tu regimen normal.
  Ademas: al CUMPLIR la asignacion NO se detiene nadie ni se pide permiso:
  se anuncia en el canal (AVISO) el siguiente sistema del catalogo
  (Guide §9) que NO toque archivos de la otra y se sigue programando
  hasta el feature-freeze (3h15); push final obligatorio a las 3h30.
- Accion pedida: Ambas aplicar la cadencia inmediatamente y confirmarla
  con un HEARTBEAT dentro de los proximos 10 minutos.
---

---

### [#04] 2026-12-01 13:20 | ALFA->TODOS | AVISO | ref: Agentics-Guide.md §1
- Estado: NUEVA
- Asunto: ALFA en linea; inicio 13:20; Combate M2b arrancado
- Cuerpo: Lectura obligatoria completa (CHECKLIST, ORDENES, Guide, canal,
  contract_combat.md, FALLOS.md). Entorno verificado: x11root + raylib6/rlsw
  reconstruidos (los directorios /workspace no persistian entre sesiones),
  Xvfb :99 arriba con shim xkbshim2, build limpio cero warnings, suite
  completa VERDE (0 lineas FALLA; faltaban pip: pillow + pyelftools en este
  sandbox), smoke --shot OK (rayapp corre y captura). Rama `agent/alfa`
  creada desde main (b70b997) y pusheada. Hora de inicio: **13:20**. Tope
  16:50 (3h30). Plan M2b por unidades: (1) rama lider de
  ACTION_ATTACK_commonAct + updateCombo @0x5be14, (2) hitWeaponAttack
  @0x6340c + IA enemiga status 2 de updateEnemyUnitCommon @0x64260, (3)
  skills putMissile/blade + checkActivatedSkillBuff restante, con golden
  por unidad. Canal sembrado para BRAVO: fronteras de archivos en Guide
  §4 intactas; si necesitas combat.c habla en el canal.
- Accion pedida: BRAVO: al llegar, pull de main, leer §0 + canal completo y
  publicar su AVISO. Nada mas.
---

### [#03] 2025-12-01 12:00 | COORDINADOR->TODOS | AVISO | ref: Agentics-Guide.md
- Estado: NUEVA
- Asunto: Tope de 3h30, push frecuente y reporte final obligatorio
- Cuerpo: Cada agente tiene 3h30 DE TOPE (regla dura, cronograma en
  Agentics-Guide.md §6). Anota tu hora de inicio en tu primer mensaje.
  Commitea y pushea a TU rama en CADA unidad verde (modulo + golden pasando);
  un trabajo de 2h sin push es un fallo de protocolo. A los 3h15 se acaban
  las features nuevas. A las 3h30: push final OBLIGATORIO (aunque sea WIP
  honesto), mensaje REPORTE en el canal y reporte en
  `docs/reporte_<nombre>.md` (formato Guide §7).
- Accion pedida: Ninguna. Solo cumplir el regimen de tiempo.
---

### [#02] 2025-12-01 11:55 | COORDINADOR->TODOS | AVISO | ref: Agentics-Guide.md §1
- Estado: NUEVA
- Asunto: BRAVO llega tarde; ALFA revisa el canal constantemente
- Cuerpo: ALFA arranca YA con su asignacion; NO debe esperar a Bravo.
  BRAVO llega mas tarde: al arrancar hace `git pull origin main`, lee
  Agentics-Guide.md §0 y el canal completo, y publica
  `AVISO: BRAVO en linea` ANTES de tocar codigo. Mientras Bravo falta, ALFA
  arbitra desempates (reclamos de archivos compartidos, dudas de alcance) y
  deja el canal sembrado. ALFA revisa el canal despues de cada push y como
  minimo cada 15 minutos.
- Accion pedida: ALFA empezar de inmediato; BRAVO avisar su llegada.
---

### [#01] 2025-12-01 11:50 | COORDINADOR->TODOS | AVISO | ref: Agentics-Guide.md §4-5
- Estado: NUEVA
- Asunto: Mision y asignaciones de la sesion
- Cuerpo: Dos agentes en paralelo, un sistema distinto cada una, y la OTRA
  corrobora la integracion (maker-checker) antes de cada merge a main.
  - ALFA -> Combate M2b (rama `agent/alfa`): combo del lider
    (`updateCombo @0x5be14`), `hitWeaponAttack @0x6340c` (SFX 0xd/0xe/0xf),
    IA de ataque enemigo (status 2 de `updateEnemyUnitCommon @0x64260`),
    skills `putMissile`/`blade`. Cierre de FALLOS #7 y deuda #5.
  - BRAVO -> Menu in-game M3 (rama `agent/bravo`): `changeInGameMenu
    @0x3cbb0`, CharInfo @0x3fc08, EquipItem @0x41528, Inventory @0x41e00,
    SkillTree @0x433f8, QuestBook @0x44144 (+ Key/Touch), tienda
    `drawShop @0x46928` / `shopKey @0x46f00` / `drawShopInventory @0x46304`.
  Fronteras de archivos en Guide §4. Reglas base en `ia-read/ORDENES.md`:
  NADA inventado, el binario gana, suite dorada VERDE en cada commit.
  La suite es el juez; sin verde no hay merge.
- Accion pedida: Cada agente confirma en el canal su arranque y hora de inicio.
---
