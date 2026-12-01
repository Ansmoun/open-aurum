# ROADMAP del port — orden top-down (flujos de juego, de arriba hacia abajo)

**Decision del usuario (turno 3):** ir de arriba hacia abajo: menu principal
1:1 -> seleccion de personaje -> opciones -> inicio de la historia -> etc.
"Actualmente solo tomamos lo mas importante y lo pegamos a lo loco."

Este documento define las REBANAS VERTICALES (R1..R10) en ese orden, y se
apoya en `README_TAREAS.md` (milestones M0-M9, contratos, fase tecnica) y en
`docs/FALLOS.md` (lista de fallos por ganancia/dificultad). Las rebanadas
consumen fallos de FALLOS.md cuando los intersectan.

Regla de oro (no negociable): nada inventado. Cada elemento de UI se saca del
pseudocodigo/maquina (`extracted/pdc/*.c`, convencion addr = ELF + 0x10000):
imagenes reales de assets, posiciones/anchos reales, cadenas del strtable
(arsc), layout original. Si el original no cabe en 480x320 o hay imposibilidad
(fuente de texto = fuente del SISTEMA en `GL_DrawString @0x7c414`), se adapta
lo minimo y se DOCUMENTA junto al codigo.

## Metodo de verificacion (ligero, no quema contexto)

1. **`rayapp --shot out.png N [--screen title|select]`** con raylib 6 +
   rlsw (renderer OpenGL por software, backend RGFW): corre con ventana bajo
   Xvfb SIN GLX en este sandbox; es el mismo camino de render que en el PC
   del usuario (raylib 6). Compatibilidad raylib 6 VERIFICADA
   (docs/evidencia/v6_shot_title.png, v6_shot_select.png, v6_shot_play.png).
2. **`rayapp --png out.png N [--screen ...]`**: canvas CPU puro (ni ventana
   ni raylib-render); para diffs pixel-exactos contra goldens.
3. **Regla anti-quema de contexto**: 1 captura representativa por fix (o
   contact-sheet) + pixel-diff programatico contra golden cuando exista.
   Prohibido analizar captura por frame.
4. Suite dorada: `for t in tests/*_test.py; do python3 $t; done` (21/21 hoy).
   Todo fix debe dejarla verde en el mismo commit.

Nota de reproducibilidad del sandbox (no afecta al repo): raylib 6.2 necesita
2 ajustes locales para rlsw+Xvfb sin GLX — (a) timeout en
`RGFW_waitForShowEvent_X11` (RGFW.h), (b) no pasar `RGFW_windowOpenGL` ni
llamar `makeCurrent` en modo software (rcore_desktop_rgfw.c). En el PC del
usuario con raylib 6 + GPU no hacen falta. Enlace raylib-6/rgfw:
`RAYLIB_LDFLAGS="-lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp"`.

## Rebanas (orden de ejecucion)

- [x] **R0 — Arranque 1:1** (HECHA, commit boot)
      Fuente: `startGameInit @0x32934`, `openPaint @0x50ccc`, `drawViolence
      @0x3a7f0`, `drawPublishLogo @0x2a4e8`, `drawOddyArtsLogo @0x38e3c`,
      `handleLogo @0x38db4`, `setLoadType @0x32884`, `updateLoad @0x32b90`,
      `drawLoadStatus @0x32a00`, `drawGameTitle @0x38ee0` (fases
      0-0x14/0x1c/0x22/0x2c/0x2d), `gameTitleTouch/Key @0x2a4d0/0x2a4ac`,
      `loadBaseImg @0x70288` (base_24), `loadOpenImgs @0x70354` (open_0..6).
      Codigo: `port/src/boot.c` (reloj virtual 50 ms, 20 fps como el GLSurface
      original). BGM 0 en loop desde setGameStatusGameMenu(6).
      Verificado: logo OddyArts, violencia (locale ko), carga (barra
      172->700 px, pasos 1-8, tip TIP_TEXT_0), titulo por fases, handover a
      menu; suite 21/21. Evidencia: `docs/evidencia/boot_*.png`.
- [x] **R1 — Menu principal 1:1** (consume FALLOS #9) — HECHA
      Fuente: `drawMainMenuBG @0x392b4`, `drawMainMenu @0x39338`,
      `mainMenuKey @0x3a324`, `mainMenuTouch @0x3a3d0`
      (`port/src/mainmenu.c` + helpers GRP en `grp.c`, globals open_* en
      `openimgs.c`).
      Entregado: BG 1:1 (open_0/open_1 scale 3=1.3x), 4 cajas
      `drawGameUIWidthBox` tipo 0xf (skin base_0, edge 0x1b/slice 0x20/tile 7),
      texto KEY_STR_0..3 (NEW GAME/CONTINUE/SETTINGS/HELP) color 0xded7de,
      navegacion de teclas y touch con SFX 0x1b, tabla de destinos
      {8,9,10,11,12} @Ghidra 0x87788 leida del ELF, open_6 (Facebook),
      ESC/back -> estado 6 (boot_reenter_title, re-anima el titulo).
      Adaptaciones documentadas en mainmenu.c: cancel omitido (solo touch),
      gotoFaceBook sin efecto, fuente de sistema -> raylib.
      Verificacion: capturas --png/--shot con cajas+texto+open_6 correctos,
      handover boot->menu OK, suite 21/21. Evidencia:
      `docs/evidencia/menu_1to1*.png`.
      Pendiente de esta rebana: destinos 9/10/11/12 sin port (fallo #11/R3).
- [ ] **R2 — Seleccion de personaje 1:1** (consume FALLOS #10)
      Fuente: `drawSelectHero @0x50adc` + `selectHeroTouch @0x4a7b0`.
      Deliverable: layout exacto (cajas, dots, nombre CHAR_NAME, preview
      paperdoll con la misma maquina que gameplay), navegacion izq/der,
      confirmacion charIdx=sel*6, ESC -> titulo (flujo original).
      Verificacion: captura `--shot --screen select` + dorados.
- [ ] **R3 — Opciones** (consume FALLOS #11, parte menu) — *con libertad
      del usuario (turno 3): aparte del menu de opciones del original
      (`drawMainMenuOption @0x3d8bc` + su jumptable/estados, portado 1:1
      con navegacion y SFX reales), ESTA rebanda puede incluir opciones
      PROPIAS del port que el original no tenia: V-Sync (FLAG_VSYNC_HINT),
      opciones graficas (ventana/fullscreen, escala/filtro, HighDPI), mapeo
      de controles (rebinding de teclado/gamepad guardado en config propia).
      Regla: las opciones del ORIGINAL se portean 1:1 y visualmente 1:1;
      las opciones PROPIAS viven separadas y documentadas (nunca mezcladas
      con las del original), y ninguna inventa contenido de juego.
      Verificacion: captura del estado options + dorados.
- [ ] **R4 — Inicio de la historia** (consume FALLOS #6 parcial, #5 parcial)
      PARCIAL (sesion cableado-intro): NEW GAME ya juega la intro real del
      original 1:1 — mapData_1 + putEvent(2,4,0,0) @0x65886 -> rec 0 ->
      setCutScene(3) (handler 7 C==11) -> rama status 6 con runCutScene
      (pacing drawCutScene, walk op0 sub2, dialogos con bloqueo status 2) ->
      putEvent(2,7,0x13,id) @0x35274 encadena 3->4 (rec 4); cs5 bloqueada
      por el productor drawWarStat guia de quest @0x5cc16 (sin portear).
      Detalle + evidencia en docs/contract_events.md §9.
      Fuente: jumptable `updateGamePlaying @0x65718`, flujo NEW GAME ->
      intro/primer mapa, spawn REAL de los 3 compa ieros (hoy son spawn de
      demo), eventos de intro del corpus ES, BGM por area (`runSound
      @0x68ad0` + `startSound @0x68a94`: id pendiente por frame desde
      mapa/eventos), lock/unlock de input al abrir/cerrar dialogo
      (checkNpcBox/runEvent; repro con NPC real hasta que Allen recupere el
      control).
      Deliverable: NEW GAME desde el menu deja jugando la intro del original
      con compa ieros y BGM correctos, sin demo hardcode.
      Verificacion: captura de la intro/primer mapa + traza de eventos +
      dorados.
- [ ] **R5 — Limpieza de overlays inventados + HUD texto** (consume FALLOS
      #2 y #3)
      Deliverable: eliminar TODOS los overlays que no existen en el original
      (DrawFPS, "mapa 0 cam= fase boss hp=...", item_msg, combat_msg,
      "objdraw ops", linea de controles, duplicado "Lv HP MP"); lo util
      queda detras de F1; el nivel y los textos de la UiTextList se
      rasterizan en el canvas (o via fuente raylib documentada como
      sustitucion de GL_DrawString) para que la captura headless los muestre.
      Verificacion: captura antes/despues; dorados.
- [ ] **R6 — Save / Load (CONTINUE)** (consume FALLOS #11, parte juego)
      Fuente: `canISave @0x44614`, `JNI_SaveData @0x2c0bc`,
      `JNI_LoadData @0x2c190`, `specialSave/specialLoad`, menu in-game
      system (`inGameMenuSetSystem*`).
      Deliverable: CONTINUE carga una partida real; guardar desde el menu
      in-game donde el original lo permite.
      Verificacion: guardar -> recargar -> estado identico (hash de stats/
      posicion) + capturas.
- [ ] **R7 — Runtime de combate pulido** (consume FALLOS #4 y #7)
      Deliverable: seguidores sin trabas (traza larga RAYAPP_TRACE + repro),
      sprites de estrella/estela de ataque (efectos reales de addHit/
      commonAct, img/effects), SFX de ataque reales (play @0x68a20).
      Verificacion: captura del frame de impacto con estrella + dorados.
- [ ] **R8+ — Continua de README_TAREAS.md**: M2b/M2d (combo/skills/drops),
      M5 efectos, M3 restante (inventario/skill tree/tienda), M7 zonas,
      M8 persistencia completa, M9 Frida end-to-end.

## Reglas de trabajo (sin cambios)

- Trabajo directo en `main`. 1 fix = 1 commit; se anuncia y se prueba ANTES
  de pasar al siguiente (peticion explicita del usuario).
- Todo port cita su direccion de origen. El binario gana sobre los docs.
- Si hay que adaptar (no cabe, no existe), documentarlo en el codigo y en
  FALLOS.md/ROADMAP.md.

## Sesion nocturna 30/11 -> 2am Caracas (sin comprobacion visual del usuario)

Criterio de alcance pedido por el usuario: SOLO sistemas confirmables al 100%
sin comprobacion visual — o sea, verificables por logs de eventos, trazas de
frames y golden tests numericos. Lo que exige autoridad visual (comparar con
el video del original) queda BLOQUEADO con su id de FALLOS.

- [x] **N1 — Verificar F2 en run largo (log-based, modo CPU --png)**
      Cadena cs3->cs4->cs5 con autoplay: drop perezoso del lider en cs4 S4
      (16,23), walk op0 sub2 -> (16,20), TELEPORT 13 11 del rec 3 tras cs5,
      revelado post-teleport. Verificacion: grep del log (cutscene START/
      GROUP/TELEPORT/QUEST) + brillo de 2-3 frames. Sin capturas que analizar.
- [ ] **N2 — F3: NPCs que sobran en la escena 1** (capa3)
      La escena 1 solo lleva Gordon/Simon/Kirie (cultistas), cultistas y 3
      aldeanos (el usuario lo confirmo como autoridad). La exclusión es
      data-driven (lista de exclusión de capa3 en npc.c): verificable por el
      log "capa3: N unidades spawneadas" + ids de char en traza. Falta
      confirmar el INVENTARIO exacto de NPCs del video (pedirlo al usuario).
- [ ] **N3 — F4: mecanismo aldeanos->esqueletos**
      Inspeccionar cs5 (fichero de cutscene + traza de eventos): si la
      transformacion es op-driven (delete/add de char ids, o cambio de
      imagen), se porta y se verifica por logs de GROUP; si es solo visual
      (sprites/efectos), documentar bloqueado pidiendo refs al usuario.
- [~] **N4 — Sistema de enemigos y niveles** (pedido explicito) — HECHA
      la parte de nivel/exp: levelup.c (commit cdb6f47); falta drops.
      Stats/nivel de enemigos: CHAR_DATA (stride 0x1a) + setMyStat/resetstat
      para enemigos, escalado por nivel u[0x90]/u[0x34], drops/exp si son
      tablas. Verificacion 100% numerica: golden tests (semejantes a
      resetstat golden y unitstat 8642 checks) contra expectativas del asm.
- [ ] **N5 — Eventos: ops sin portear**
      Ampliar handlers de event.c que sean puros (item/reward/quest/flag)
      con golden event_test. Log-verificable.
- [ ] **N6 — F4 diagnosticado (log-based, sin visual): cs5 NO contiene ops
      de unidades** (7 steps: dialog 6, efecto, dialog 7, fade-out, dir heroe
      4, dialogs 8/9; decodificado con el formato 3B header + 6 shorts/step).
      Los aldeanos = grupo 212 (rec 4, x3 add + setCutScene(4)); los
      esqueletos (char 239) existen DESDE capa3 en status 3 (traza f1623:
      e13/14/15 en (225,279)/(261,315)/(315,297)). deleteGroupUnit @0x59088
      solo lo llaman runCutScene @0x354bc (op0 sub5, que cs5 no usa) y el
      handler 8 @0x371ee (sin instrucciones GROUP-delete en los records).
      Conclusión: la conversión ocurre en el camino del op11 (efecto:
      finalización @0x3591c..0x359e6, o cambio de imagen de unidad) —
      PENDIENTE análisis asm de esa ventana. Los skeletons no atacan todavía
      (enemyai no los activa desde status 3).
- [x] **BLOQUEADOS (exigen video del original como autoridad, pedir refs):**
      F5 HUD fuera de cinematicas (falta comparar en que estados el original
      no pinta drawWarStat), F6 posicion de retratos, F7 ventana de
      controles (texto/layout), F8-F11 efectos EDIADATA de la transmutacion
      y ciclo completo. La mecanica logica de F4 (N3) NO esta bloqueada.
