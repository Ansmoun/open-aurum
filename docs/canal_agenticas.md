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
  corroboracion para merge) | `BLOQUEO` (algo roto, no mergear) | `REPORTE`
  (cierre final de sesion).
- `Estado`: `NUEVA` -> quien responde marca `RESPONDIDA` en el original y
  anade su `RESPUESTA` nuevo arriba. `CERRADA` cuando no queda accion.
- `ref`: archivo o sistema (ej. `combat.c`, `rayapp.c`, `save`).
- Direccion: `ALFA->BRAVO`, `BRAVO->ALFA`, `ALFA->TODOS`, `BRAVO->TODOS`,
  `COORDINADOR->TODOS`.

## Reglas del canal

1. Un mensaje = un tema. Si son 3 preguntas, son 3 mensajes.
2. Todo `RECLAMO` de archivo compartido dice QUE vas a cambiar y dura lo que
   tarde tu commit (max 30 min sin push).
3. Al leer el canal: primero la parte superior (nuevo), luego busca mensajes
   con `Estado: NUEVA` que te apliquen.
4. ALFA revisa el canal al iniciar cada unidad de trabajo y despues de cada
   push (minimo 1 vez cada 15 min). BRAVO lo lee completo al arrancar y
   aplica la misma cadencia.
5. Si una pregunta queda sin respuesta ~15 min: NO bloquear. Dejarla ABIERTA,
   tomar la decision mas conservadora (1:1 con el asm, documentada) y seguir.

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
