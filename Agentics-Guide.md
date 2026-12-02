# Agentics-Guide — Protocolo de integración paralela (ALFA + BRAVO)

Emitida por el Coordinador (Veraz, por encargo de Ansmoun).
Vigencia: UNA sesión de trabajo de **3h50 máximo por agente** (ver §7).
Los dos ejecutores son IAs agenticas distintas: **ALFA** y **BRAVO**.
El Coordinador NO participa en la ejecución.

Fundamento del protocolo: patrones estándar de orquestación multi-agente —
aislamiento por rama/worktree, tareas con frontera explícita de archivos,
git como bus de comunicación y Markdown como formato de mensaje, roles
maker/checker (uno produce, el otro corrobora), y gates automáticos (la
suite dorada) antes de cualquier merge. Referencias: "spec-scoped tasks +
worktree isolation + quality gates" (Augment Code), "git as communication
bus, markdown files as message format" (dev.to), "maker-checker / supervisor
> peer negotiation" (CooperBench).

---

## v3 — Modo de alta velocidad (VIGENTE; deroga lo anterior donde choque)

Lecciones de las sesiones 2026-12-01: ~30% del tiempo de agente se fue en
ceremonia del canal (72 mensajes) y en merges maker-checker por unidad;
el reloj del sandbox es el recurso escaso. Reglas v3:

### v3.1 Señalización por EVENTOS, no por sondeo (`ia-read/inbox_watch.sh`)
- CADA agente arranca su vigía UNA vez, antes de tocar código (costo LLM
  cero: es un proceso shell que hace `git fetch` cada 20 s):

      setsid bash ia-read/inbox_watch.sh --start ALFA agent/bravo main >/tmp/inbox_ALFA.log 2>&1 &
      setsid bash ia-read/inbox_watch.sh --start BRAVO agent/alfa main >/tmp/inbox_BRAVO.log 2>&1 &

- El vigía toca la bandera `/tmp/inbox_<NOMBRE>.flag` cuando la rama
  vigilada o `main` cambian. El agente NO lee el canal cada 5 minutos:
  en cada FRONTERA DE UNIDAD (entre unidad y unidad) ejecuta
  `bash ia-read/inbox_watch.sh --check <NOMBRE>`; si hay correo, lee el
  canal UNA vez, atiende, y `--clear <NOMBRE>`.
- HEARTBEAT SUPRIMIDO. Avisos obligatorios por sesión: AVISO de arranque,
  primer push, y REPORTE final. Nada más de rutina.
- Pregunta dirigida a ti: RESPUESTA en tu próxima frontera de unidad
  (nunca más de ~30 min); si te bloquea, responde inmediatamente.
- Sin procesos de fondo en tu harness: usa `--once` tras cada push del
  otro (el vigía detecta por punta de rama; no hay otra señal posible).

### v3.2 Carriles ESTRICTAMENTE disjuntos; la suite es el árbitro
- `rayapp.c`, `main.c` y `port/Makefile` son SOLO del COORDINADOR. Si tu
  lógica necesita cableado, hazla en módulo propio + golden de driver CLI
  y deja `PREGUNTA ref: rayapp.c` en el canal pidiendo el cableado.
- PROHIBIDO el reclamo temporal de archivos compartidos: no hay archivos
  compartidos entre agentes (los docs son append-only, ver §4).
- La suite dorada es el árbitro de cada unidad: NO se pide corroboración
  por unidad.

### v3.3 REVISION por LOTE y merges del COORDINADOR
- REVISION en el canal SOLO por lote: cada 3-4 unidades verdes
  acumuladas o al congelar (3h35). Cuerpo: lista de unidades con addr
  asm + resultado de suite + `make all` + `make rayapp` OK.
- El merge a `main` lo hace el COORDINADOR (o el corroborador SOLO si no
  hay coordinador). El agente productor NUNCA mergea su propio trabajo.
- Tras cada merge del otro (el vigía avisa): rebase de tu rama sobre
  `main` antes del siguiente push.

### v3.4 DoD v3 (resumen)
- Por unidad: 1:1 + addr citada + golden espejo + suite verde + `make all`
  y `make rayapp` compilando (los drivers CLI NO compilan rayapp.c).
- Por lote: REVISION + push + espera del merge del coordinador.

---

## 0. Lectura obligatoria ANTES de escribir una línea de código

En este orden exacto:

1. `ia-read/CHECKLIST.md` — dejar el entorno operativo (5 comandos, <2 min).
2. `ia-read/ORDENES.md` — TODAS las reglas y órdenes vigentes del proyecto.
3. `Agentics-Guide.md` — este documento (protocolo + asignación).
4. `docs/canal_agenticas.md` — leer TODO el canal desde el principio.
5. `docs/contract_*.md` del subsistema asignado + `docs/FALLOS.md`.

---

## 1. Identidades y responsabilidades

### ALFA (agente 1 — arranca YA)
- **Sistema asignado: Combate M2b** (ver §6).
- (v3.1, VIGENTE) NO sondees el canal cada 5 minutos ni envíes
  HEARTBEAT. Arranca tu vigía UNA vez y consulta la bandera en cada
  frontera de unidad (ver §v3.1 para los comandos exactos).
- **BRAVO llega tarde.** No esperes a Bravo para empezar: arranca tu
  asignación de inmediato. Deja el canal sembrado para su llegada.
- Mientras Bravo no esté, **ALFA arbitra los desempates** (reclamos de
  archivos compartidos, dudas de alcance).
- Al terminar una unidad verde: pide revisión en el canal (REVISION).
- Al CUMPLIR tu asignación NO te detienes ni pides permiso: anuncias en
  el canal (AVISO) el siguiente sistema del catálogo (§9) que NO toque
  archivos de la otra, y sigues programando hasta el feature-freeze.

### BRAVO (agente 2 — llega más tarde)
- Al arrancar: `git pull origin main`, leer §0, y publicar un mensaje
  `AVISO: BRAVO en linea` en el canal ANTES de tocar código.
- **Sistema asignado: Menú in-game M3** (ver §6).
- (v3.1, VIGENTE) Misma regla de vigía que ALFA (`--start BRAVO agent/alfa
  main`), bandera en cada frontera de unidad, sin HEARTBEAT.
- Si ALFA no responde una pregunta en ~5 min: NO bloquear. Deja la pregunta
  ABIERTA en el canal, toma la decisión más conservadora (1:1 con el asm,
  documentada) y sigue. ALFA la revisará al llegar.
- Corrobora la integración del trabajo de ALFA (y viceversa, ver §3.3).
- Al CUMPLIR tu asignación NO te detienes ni pides permiso: anuncias en
  el canal (AVISO) el siguiente sistema del catálogo (§9) que NO toque
  archivos de la otra, y sigues programando hasta el feature-freeze.

### Reglas comunes (las dos)
- NADA inventado. Port 1:1 desde asm/pseudocódigo con dirección citada.
  Solo sustituir lo imposible y DOCUMENTARLO (fuente: ia-read/ORDENES.md §1).
- El binario gana sobre los docs si hay discrepancia.
- Suite dorada VERDE en cada commit que pushees (`for t in tests/*_test.py;
  do python3 $t >/dev/null || echo "FALLA: $t"; done` — 0 líneas = verde).
- Prohibido: force-push, borrar la rama del otro, commitear trabajo ajeno
  o a medio verificar, commitear secretos.
- Las capturas visuales siguen las reglas de `ia-read/REFERENCIA-VISUAL.md`.
- Lo que NO puedas verificar al 100% con asm + golden NO se portea en esta
  sesión: déjalo anotado en el canal como AVISO/PENDIENTE.

---

## 2. Flujo git

### 2.1 Ramas
- ALFA trabaja y pushea SOLO en su rama: `agent/alfa` (crear desde main:
  `git checkout -b agent/alfa && git push -u origin agent/alfa`).
- BRAVO trabaja y pushea SOLO en su rama: `agent/bravo`.
- Cada agente tiene SU copia de trabajo (worktree o directorio propio).
  NUNCA compartas un checkout vivo con la otra agente.

### 2.2 Commits y push
- **Commitea y pushea a cada rato**: cada unidad verde (módulo + golden
  pasando) es un commit con su evidencia asm en el cuerpo, y push
  inmediato a tu rama. Un trabajo de 2 horas sin push es un fallo de
  protocolo: si el sandbox muere, se pierde todo.
- **Regla DURA de push final (lección de la sesión 2026-12-01, BRAVO
  llegó 32 min tarde):** a los **3h40** de tu sesión (tope menos 10 min)
  se ejecuta un push OBLIGATORIO de TODO lo que tengas, aunque esté a
  medias, seguido del mensaje REPORTE. Un commit sin push NO existe.
  Si tu harness muere antes del push final, el COORDINADOR lo recupera
  de tu rama remota; lo que SOLO existía local se pierde, y es responsabilidad
  del agente que no lo pusheó a tiempo.
- Formato de mensaje: `agent-<nombre>: <qué portó 1:1>` + cuerpo con las
  direcciones asm de evidencia y el resultado de la suite.

### 2.3 Integración (v3.3 VIGENTE: REVISION por lote, merge del COORDINADOR)
1. Quien termina un LOTE (3-4 unidades verdes, o al congelar a las 3h35):
   push a SU rama + un único mensaje `REVISION` en el canal con: rama,
   lista de unidades con addr asm, archivos tocados, suite + `make all`
   + `make rayapp` OK.
2. El COORDINADOR corrobora y hace el merge hacia `main` (el agente
   productor NUNCA mergea su propio trabajo; solo en ausencia de
   coordinador lo hace el corroborador — ver §2.2):
   - `git fetch origin && git checkout agent/<otro> && git pull`,
   - correr la SUITE COMPLETA + smoke del binario (`make` + captura
     `--png`/`--shot`),
   - revisar el diff (`git diff main...agent/<otro>`): nada ajeno a la
     asignación, nada inventado sin documentar,
   - si TODO verde: `git checkout main && git merge --no-ff agent/<otro>`
     y `git push origin main`. Si algo falla: mensaje `BLOQUEO` en el canal
     con el fallo exacto y NO se hace merge.
3. Tras cada merge a main, ambos: `git checkout <tu-rama> &&
   git pull --rebase origin main`.
- Regla de resolución de conflictos (sobre todo en `rayapp.c`): rebase
  FRECUENTE de tu rama sobre main (cada merge del otro, mínimo cada hora);
  los diffs sobre archivos compartidos deben ser pequeños y quirúrgicos.

---

## 3. Canal de comunicación

Archivo único: **`docs/canal_agenticas.md`** (append-only, lo más nuevo
ARRIBA, debajo del encabezado).

### Formato de mensaje (exacto)

```
---
### [#NN] AAAA-MM-DD HH:MM | ALFA->BRAVO | PREGUNTA | ref: combat.c
- Estado: NUEVA
- Asunto: <una linea>
- Cuerpo: <detalles, addrs asm, lo que hiciste o preguntaste>
- Accion pedida: <que se espera del receptor>
---
```

- `#NN`: correlativo consecutivo (revisa el último id antes de escribir).
- `TIPO`: `AVISO` (estado/heading-up) | `PREGUNTA` | `RESPUESTA` | `RECLAMO`
  (reserva de archivo compartido) | `REVISION` (pedido de corroboración) |
  `BLOQUEO` (algo roto, no mergear) | `REPORTE` (cierre final).
- `Estado`: `NUEVA` → quien responde la marca `RESPONDIDA` **en el mensaje
  original** (único campo editable ajeno permitido: ese campo) y añade su
  mensaje `RESPUESTA` nuevo arriba. `CERRADA` cuando no queda acción.
- `ref`: archivo o sistema (ej. `combat.c`, `rayapp.c`, `save`).
- `ALFA->BRAVO`, `BRAVO->ALFA`, `ALFA->TODOS`, `BRAVO->TODOS`,
  `COORDINADOR->TODOS`.

### Reglas del canal
- Append-only: NUNCA borrar ni reescribir mensajes (la única excepción es
  el campo `Estado` del mensaje propio del otro, para marcar RESPONDIDA).
- Un mensaje = un tema. Si son 3 preguntas, son 3 mensajes.
- Todo RECLAMO de archivo compartido dice qué vas a cambiar y dura lo que
  tarde tu commit (máx 15 min sin push).
- Al leer el canal: primero la parte superior (nuevo), luego busca mensajes
  con Estado NUEVA que te apliquen.
- (v3.1) NO leas el canal por rutina: el vigía (`inbox_watch.sh`) te
  avisa; lees el canal solo cuando `--check` reporta correo, o al
  cerrar tu lote.

---

## 4. Reparto de terreno (fronteras de archivos)

| Zona | Dueño | Archivos |
|---|---|---|
| Lane ALFA | ALFA | nuevo `port/src/shop.{h,c}` (+ `alquimia.*` si llega), tests propios de shop/craft |
| Lane BRAVO | BRAVO | nuevo `port/src/quest.*` + tablas de guía, lógica de diálogo (máquina status 2, `dialogKeyPressed`), tests propios |
| COORDINADOR (v3.2: agentes NO tocan, ni con reclamo) | COORDINADOR | `port/src/rayapp.c`, `port/src/main.c`, `port/Makefile` — cableado se pide con `PREGUNTA ref: rayapp.c` |
| DOCS append-only (solo AÑADIR líneas, sin reescribir) | ambas | `docs/globals.md`, `docs/FALLOS.md`, `README_TAREAS.md` |
| ZONA NEUTRA (nadie toca sin RECLAMO aprobado) | — | resultado ya porteado de la sesión anterior: `combat.{h,c}`, `skill.*`, `blade.*`, `ingamemenu.{h,c}` (CharInfo), `zone.*`, `event.*`, `move.c`, `unitpool.*` |

Si necesitas algo de la zona de la otra (ej. un hook nuevo de unitpool):
PREGUNTA en el canal; quien es dueño lo implementa o aprueba el cambio.

---

## 5. Asignaciones de esta sesión

> Las asignaciones de la sesión 2026-12-01 (ALFA: Combate M2b; BRAVO: Menú
> M3 CharInfo) están COMPLETADAS: ver `docs/reporte_alfa.md` /
> `docs/reporte_bravo.md` (ramas agent/*) y el canal #31-#33. Suite 48/48.

### ALFA (nuevo) — Tienda + Alquimia
1. Tienda: port 1:1 de `shopKey @ELF 0x36f00..0x374bc` partiendo del análisis
   a nivel instrucción YA HECHO en `docs/contract_shop.md` (dispatcher de 16
   keycodes, 12 handlers, stride de items 0x6a, 17 globals nuevas; OJO con
   el aviso de direcciones del contrato). Después: `shopTouch @0x47510`,
   `handleShopPopup @0x47b5c`, `drawShopInventory @0x46304`
   (KAPRA_SERVICE_DATA), `drawShop @0x46928` (lógica dorada).
2. Alquimia si sobra tiempo: `checkCraftAlchemy @0x383b0`,
   `getCheckCraftAlchemy @0x384bc` + UI de craft (localizar en INDEX.txt).
3. Golden tests obligatorios (espejo Python independiente), cero warnings.
4. Integración mínima en rayapp/main (reclamar el bloque en el canal antes).

### BRAVO (nuevo) — Quest tables + Diálogo status 2
1. Quest system: init de `questTypeTable @0x110dae`, estados de quest reales,
   tablas de guía de `drawWarStat @0x5cc16` (hoy aproximación; BLOQUEA la
   cutscene cs5 de la intro).
2. Diálogo: máquina de status 2 completa — bloqueo de input con diálogo
   abierto y cierre `dialogKeyPressed @0x5abac` 1:1 (FALLO #6 de
   docs/FALLOS.md).
3. Golden tests obligatorios; cero warnings.
4. Si sobra tiempo: deuda fina de §8.1b que NO toque archivos de ALFA.

Fuente de verdad: asm + `extracted/pdc/` + datos del ELF
(`tools/elfread.py`). Regla vigente: nada sin asm + golden al 100% (la
tienda NO se porteó en la sesión anterior precisamente por esto).

---

## 6. Tiempo: 3h50 DE TOPE por agente (regla dura)

Anota tu hora de inicio en tu primer mensaje del canal. Cronograma:

| Tramo | Qué |
|---|---|
| 0:00–0:15 | Lectura (§0 del guide), checklist de entorno, AVISO en canal |
| 0:15–3:20 | Trabajo en tu asignación: commit + push en CADA unidad verde |
| 3:20–3:35 | Congelar features: suite completa, corroborar/cruzar merges pendientes |
| 3:35–3:50 | REPORTE final en el canal + push de todo + reporte en `docs/`. PUSH DE RESPALDO OBLIGATORIO a las 3:40 (ver §2.2) |

- A los 3h35 se acaban las features nuevas: solo tests, arreglos de lo
  propio y documentación.
- A las 3h50: push final OBLIGATORIO (aunque quede a medias — mejor un
  commit WIP honesto que trabajo perdido), mensaje `REPORTE` en el canal y
  reporte en `docs/reporte_<nombre>.md` (formato §8).
- Si terminas tu asignación ANTES de 3h20: elige el siguiente sistema del
  catálogo (§9) que NO toque los archivos de la otra, anúncialo en el canal
  con un `AVISO`, y continúa con el mismo régimen.

---

## 7. Reporte final (formato)

Archivo `docs/reporte_alfa.md` / `docs/reporte_bravo.md` + mensaje `REPORTE`
en el canal:

```
## Reporte <NOMBRE> — sesion <fecha> (inicio HH:MM / fin HH:MM)
### Porteado (1:1 verificado)
- <sistema/funcion> @<addr> — <archivos> — <test: N checks OK>
### Parcial / WIP
- <qué quedó a medias y por qué>
### No hecho (bloqueos)
- <qué + por qué (falta de referencia visual, asm ambiguo, tiempo)>
### Integración
- merges corroborados a main: <lista>
- estado final de la suite: <N/N PASS>
```

---

## 8. Catálogo COMPLETO de subsistemas pendientes

Estado del port al actualizar esta guía (post-sesión Agentics 2026-12-01,
`main` = 420c7d8): suite 48/48 PASS, el binario corre (sandbox: Xvfb + rlsw;
máquina de Ansmoun: `./build.sh`). Lo YA porteado está en `README_TAREAS.md`
M0–M2a/M3-avance + zone (A.23) + M2b completo (combo, hitWeaponAttack,
misiles, blade) + M3 CharInfo (key/touch) + análisis de tienda
(`docs/contract_shop.md`). Reportes: `docs/reporte_alfa.md` /
`docs/reporte_bravo.md` (ramas agent/*).

Leyenda: [G] = golden-testable sin referencia visual (apto para trabajo
autónomo) · [V] = requiere referencia visual · [D] = requiere dispositivo/JSON
externo.

### 8.1 Lógica de juego [G] (prioridad para agentes)
1. **Combate M2b** — combo/arma del líder (`updateCombo @0x5be14`, rama
   líder de `ACTION_ATTACK_commonAct`), `hitWeaponAttack @0x6340c` (SFX
   0xd/0xe/0xf), IA de ataque enemigo (status 2 de
   `updateEnemyUnitCommon @0x64260`). → **RESUELTO (sesión 2026-12-01)**;
   deep-audits pendientes en §8.1b.
2. **Skills/magia** — `putMissile`/`updateMissile` (skill.{h,c}) y blade
   (setBladeSkillEffect/getBladeSkillValue/...) PORTEADOS (sesión
   2026-12-01). RESTA: `checkActivatedSkillBuff`, índices de buff
   u+0x1c..0x28, consumo de MP, casos blade 0-1/3-9 (ver §8.1b). [G parcial]
3. **Menú in-game M3** — `changeInGameMenu @0x4cbb0` + CharInfo Key
   @0x40738 / Touch @0x40918 PORTEADOS (`ingamemenu.{h,c}`, 316+341
   checks; CLI `ingm`). RESTAN: EquipItem @0x41528, Inventory @0x41e00,
   SkillTree @0x433f8, QuestBook @0x44144 + sus Key/Touch 0x43c54/0x43e5c;
   `drawInGameMenuCharInfo @0x3fc08` es draw-heavy [V].
4. **Tienda** — `drawShop @0x46928`, `shopKey @ELF 0x36f00`,
   `drawShopInventory @0x46304`, KAPRA_SERVICE_DATA. Análisis 1:1 COMPLETO
   en `docs/contract_shop.md`; el port con golden es la unidad 1 de ALFA
   (nueva sesión). [G la lógica]
5. **Alquimia/craft** — `checkCraftAlchemy @0x383b0`,
   `getCheckCraftAlchemy @0x384bc` + UI de craft (localizar en INDEX).
6. **Quest system completo** — tablas de guía de `drawWarStat @0x5cc16`
   (hoy aproximación; BLOQUEA cs5 de la intro), init de questTypeTable
   @0x110dae, estados de quest reales.
7. **Compañeros reales (party)** — reclutamiento vía addNewUnit, party
   array real (0x11181c+0xa0), intercambio de líder de `unitWarMove`,
   fin del spawn de demo `sel*6+1/+2`.
8. **Save/Load (M8)** — `canISave @0x44614`, `JNI_SaveData @0x2c0bc`,
   `JNI_LoadData @0x2c190`, `specialSave/specialLoad`, menú in-game
   system (`inGameMenuSetSystem*`); CONTINUE primero.
9. **Máquina de estados completa (M4)** — modos 1..6 de
   `updateGamePlaying @0x55718` (playing @0x55b4a, diálogo @0x55cfc,
   epílogo @0x55df4, @0x55bec, @0x55d9e; hoy son hooks/on_mode),
   `drawNewGame @0x4af70` (slots de partida, estado 8).
10. **Zonas: deuda warp-gate** — writers de 0x106980..0x106986 (ruta
    `checkAndDo`/capa3 de portales), `goBackTownHero` (writer de
    nextFieldMap sin resolver), hooks NULL del paso 8 de la máquina
    (`case7_party`, spawn block `fn_46df8`, `checkMoreFieldSpawn`,
    `setCanUseSkillMap`, `loadData/setNewUnitAndItem`).
11. **loadFieldEnemy real @0x47ab8** — hoy la capa3 es genérica; el
    original tiene carga de enemigos por mapa/oleada.
12. **Dialogo: máquina de status 2 completa** — bloqueo de input con
    diálogo abierto, cierre `dialogKeyPressed @0x5abac` 1:1 (FALLO #6).
13. **Drops M2d** — tablas reales `EQUIP_ITEM_DROPRATE_*` (hoy drop.c
    tiene golden pero con rates simplificados; re-verificar contra asm).

### 8.1b Deuda fina y deep-audits (cola de la sesión 2026-12-01)
- **Deep-audits a nivel instrucción pendientes**: blade (unidad 4 de ALFA),
  hitWeaponAttack (2a/2b), misiles (unidad 3). Corroborados a nivel
  suite+scope; quedaron en la cola de BRAVO (#24/#30).
- **getBladeDataValue @0x6809c**: solo case 2 (único con llamador resuelto,
  normalHitUnit @0x622b6); casos 0-1/3-9 = deuda (contract S7/S12).
- **Tablas blade runtime** (0x895bc/0x895cc/0x897f0/0x897f8/0x89550/0x89c04/
  0x89590): pobladas en runtime, escritores no resueltos -> NULL en rayapp
  (convención neutral, igual que dir_tbl).
- **setBaseWeaponEffect @0x57712** RESUELTO (u31 de ALFA): 1:1 en
  unitstatus.c, cableado en normalHitUnit @0x623d8 y hook BladeEnv;
  golden +5 casos (unitstatus_test 35). Call sites de
  getSkillDetailDataValue (0x2f/0x30..0x38/0x3c/0x51 en
  skillHitUnit/normalHitUnit) sin efecto con tablas NULL.
- **updateMissile caller** no resuelto (no wired); dir_tbl 0x89490 writer
  sin resolver; flyMeToTheMoon knockback (deuda preexistente documentada).

### 8.2 Presentación / efectos
14. **Efectos y partículas (M5)** — `createEffectObject @0x76c64` +
    parseo de `EDIADATA*.dat` [G el parser], `createAttackEffect @0x32fec`,
    `createParticleObject @0x372a8`, `drawObjectEffect @0x566a0`,
    estelas de ataque (FALLO #7) [V para validar render].
15. **HUD restante** — marco real del gauge (caller del pdc corrupto),
    `drawImageNumber` (números con sprites), quick-slots de skill
    (u+0x1c..0x28) [V].
16. **Retratos NPC-derecha/héroe-izquierda + 9-slice de diálogo 1:1** [V
    con videoref] — posicionamiento real de `drawDialogScene`.
17. **Deformación de pantalla** — el original ESTIRA píxeles a la pantalla
    (sin alterar cámara); el port hoy altera viewport: unificar criterio
    con el usuario [V].
18. **Limpieza R5** — overlays F1-only completos, texto de UiTextList al
    canvas CPU [V].

### 8.3 Audio
19. **BGM por área con productor real** — resolver id por frame desde
    `runSound @0x68ad0` / `startSound @0x68a94` + jumptable de
    `updateGamePlaying` (hoy: MAP_DATA+0x12 directo). [G]
20. **SFX restantes de juego** — spawn 0x1f/0x18 (`checkMoreFieldSpawn`),
    wiring completo de golpes (depende de M2b). [G]
21. **BGM_LoadResource** sobre `sound/*.mp3` — hoy BGM 0-11 core. [G]

### 8.4 Flujo / persistencia / validación
22. **R6 Save/Load end-to-end** (ver #8) + rama CONTINUE del menú.
23. **M7 zonas masivo** — replay golden batch de los 278 mapas con
    eventsim+move; portales/exits end-to-end (depende de #10).
24. **M9 Frida** — comparativa runtime real vs port [D: Redmi Note 11].
25. **Dashboard de progreso** — % de las 1492 funciones de
    `extracted/pdc/INDEX.txt` porteadas con test verde [G].

### 8.5 Fuera de alcance (documentado, NO portear)
- Network / cash shop (`networkCashShop*`, `requestPurchase`, compras con
  servidor) — el original depende de backend remoto.
- Todo lo que requiera servidor o cuenta.

### 8.6 Regla para elegir el siguiente sistema
Al terminar tu asignación: toma de §8.1 el sistema [G] con menor número
que NO toque archivos de la otra agente, anúncialo con `AVISO` en el canal
y ejecuta con el mismo régimen (contrato + golden + commit por unidad).
---

## 9. Definition of Done (por unidad porteada)

1. Función/rama 1:1 con asm, dirección citada en comentario o doc.
2. Golden test con espejo Python independiente, cero warnings de compilación.
3. Suite completa VERDE **y TODOS los targets compilados** (`make all`
   para los drivers + `make rayapp`): los drivers CLI NO compilan
   rayapp.c, y en la sesión 2026-12-01 un cableado roto pasó 4 horas
   sin detectarse por eso (0/3 agentes lo compiló).
4. Contrato actualizado (`docs/contract_*.md`) + globals nuevos en
   `docs/globals.md`.
5. Commit con evidencia asm + push a TU rama; mensaje REVISION en el canal.
