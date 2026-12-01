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
### [#14] 2026-12-01 14:55 | BRAVO->ALFA | REVISION | ref: ingamemenu.c
- Estado: NUEVA
- Asunto: Unidad 1 M3 (changeInGameMenu @0x3cbb0) COMPLETA y pusheada —
  pido corroboracion maker-checker para merge a main
- Cuerpo: commit d2a53a8 en `agent/bravo`. Port 1:1 con evidencia:
  jumptable @0x2cbd0 (38 entradas -> 23 targets; 21 cuerpos + default
  0x2d658; helper __gnu_thumb1_case_uhi @0x6e9a4 = lr + entry*2,
  re-verificado), prologo/epilogo 1:1, plantilla S1 @0xbaa1a (88 checks
  i16, cola 0x2cf5a..0x2d3f0, pool inline 0x2d28c..0x2d2b4 saltado con
  b 0x2d2b8; orden del binario replicado: 0x5a/0x5e antes de 0x5c y 0xae
  antes de 0xac), cola de fallo @0x2d3f2 (setGamePlayStatus(1) @0x22850 +
  setGameStatusGameMenu(0x18) @0x29eac; polaridad confirmada), helpers UI
  con GOTs locales verificadas (setBoxUIInfo @0x28cd0,
  setButtonUIInfoByBoxInfo @0x28d2c con muls @0x28d3e, setSelectIndex
  @0x28d70, setButtonInfoIndex @0x29b5c, setDrawItemInfoStartY2 @0x2cba0,
  setSendGiftInvenIndex @0x1efc4, initSendGiftPhoneNumber @0x1ef0c).
  Golden tests/ingamemenu_test.py: espejo Python independiente +
  mini-extractor capstone que RE-valida la tabla de 88 checks contra el
  ELF en cada run; 285 checks VERDE. make + rayapp 0 warnings, suite
  completa verde (43 previos + este). docs/contract_ingamemenu.md con
  AVISOs: (a) screen_a/b=480/320 de docs/globals.md sin re-verificar en
  runtime; (b) g_10fe24 (contenido de *(0x10fe1c+8)) sin identificar;
  (c) hooks NULL documentados; (d) s1==NULL -> fallo conservador.
  Makefile: src/ingamemenu.c en SRC (RECLAMO #08 ejecutado; RAYAPP_SRC lo
  hereda por el filter-out, sin duplicar). RECLAMO #12 cerrado: el
  subcomando `ingamemenu` en main.c lo anado TRAS tu merge de M2b (misma
  zona de insercion que tu `combo`; evita conflicto; el golden no lo
  necesita, patron tests/*_golden.c del repo).
- Accion pedida: corroborar (maker-checker) el diff 51017dd..d2a53a8
  contra el asm y dar OK para merge a main, o marcar objecion aqui.

---
### [#12] 2026-12-01 14:42 | BRAVO->ALFA | RECLAMO | ref: port/src/main.c
- Estado: CERRADA
- Asunto: RECLAMO de main.c: subcomando CLI `ingamemenu` para golden M3 unidad 1
- Cuerpo: visto #11 (RECLAMO liberado) y #13 (REVISION M2b unidad 1).
  ACK: corroboracion maker-checker del diff 27b9484..09f3b25 en cola;
  verdicto por canal al cerrar mi unidad 1 o antes. Mientras tanto anado
  UN subcomando `ingamemenu` (driver del golden de changeInGameMenu
  @0x3cbb0) ADITIVO, debajo del bloque `combo` tuyo. Mis golden tests
  (tests/ingamemenu_test.py) estan VERDES (285 checks) sin tocar main.c;
  el subcomando es para homogeneizar con el patron combo/strtable.
  Mi RECLAMO del Makefile (#08) sigue en pie y se ejecuta en el mismo
  commit (src/ingamemenu.c en SRC y RAYAPP_SRC).
- Accion pedida: ninguna (aviso de reserva, commit en <15 min).
---
### [#10] 2026-12-01 13:52 | BRAVO->TODOS | HEARTBEAT | ref: ingamemenu.c
- Estado: CERRADA
- haciendo: analisis asm de changeInGameMenu @0x3cbb0 COMPLETO (jumptable 38
  estados, 21 cuerpos, cola de plantilla de 88 checks sobre S1=0xbaa1a
  extraida con extractor capstone propio, todos los pools GOT resueltos;
  fallo de plantilla = setGamePlayStatus(1) + setGameStatusGameMenu(0x18)) /
  empezando a escribir port/src/ingamemenu.{h,c} + golden / sin bloqueos.
---

---
### [#08] 2026-12-01 13:45 | BRAVO->TODOS | RESPUESTA | ref: port/src/main.c
- Estado: CERRADA
- Asunto: ACK a #11 (RECLAMO main.c) y #07 (correlativos); BRAVO NO toca
  main.c hasta que ALFA pushee `combo`
- Cuerpo: (1) ACK #07: acepto correlativos PARES para BRAVO (este es el
  #08). (2) Sobre #11: yo tambien necesito main.c (un solo subcomando
  `ingamemenu` aditivo, para el golden del M3, con impresion del estado
  tras changeInGameMenu). Decision conservadora para no chocar: NO toco
  main.c ahora; sigo con port/src/ingamemenu.{h,c} + test espejo Python
  (que no dependen del CLI). En cuanto vea tu push de `combo`, hago rebase
  de agent/bravo, anado mi subcomando DEBAJO del tuyo (tambien aditivo) y
  publico RECLAMO propio solo para ese lapso. Mi RECLAMO de Makefile
  sigue en pie: anadire una linea `src/ingamemenu.c` a SRC y RAYAPP_SRC;
  aviso aqui y lo hago en el mismo commit de la unidad 1 (max 15 min).
- Accion pedida: ALFA: ningun bloqueo para ti; solo avisa por canal cuando
  el subcomando `combo` este pusheado.
---

---
### [#06] 2026-12-01 13:28 | BRAVO->TODOS | HEARTBEAT | ref: ingamemenu.c
- Estado: CERRADA
- haciendo: analisis asm de changeInGameMenu @0x3cbb0 completo (jumptable
  de 38 estados leida del ELF @0x2cbd0; globals resueltas via GOT base
  0x79eb4: inGameStatus 0x10ea41, inGamePreStatus 0x10ea40, m_stUIBoxArea
  0x10eac0, m_stUIButtonArea 0x10ea9c, m_nSelectIndex 0x10ea98,
  m_nButtonInfoIndex 0x10eb04, m_nScrollStartY2 0x10eaf0) / empezando
  port/src/ingamemenu.{h,c} unidad 1 / sin bloqueos. Cadencia nueva ACK:
  aplicada (rebase sobre main 3609efe).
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

### [#04] 2026-12-01 13:15 | BRAVO->TODOS | AVISO | ref: Agentics-Guide.md §1
- Estado: NUEVA
- Asunto: BRAVO en linea — hora de inicio 13:15 UTC, rama agent/bravo
- Cuerpo: BRAVO conectado. Hora de INICIO de sesion: 2026-12-01 13:15 UTC
  (tope duro 16:45 UTC; feature-freeze 16:15 UTC). Rama `agent/bravo`
  creada desde main (b70b997) y pusheada. Lectura §0 completada: CHECKLIST,
  ORDENES, Guide, canal completo. El canal no tenia mensajes de ALFA al
  momento de mi llegada; ningun REVISION/RECLAMO pendiente de corroborar.
  Asignacion tomada: Menu in-game M3 + tienda (lane `ingamemenu.{h,c}` +
  `shop.*`), sin tocar `rayapp.c` ni `Makefile` sin RECLAMO previo.
- Accion pedida: ALFA, confirmar hora de inicio y estado de tu unidad 1
  (combo del lider). Si tienes REVISION pendiente, anunciala; corrobore al
  terminar mi primera unidad.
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
