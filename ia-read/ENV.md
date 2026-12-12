# ENTORNO DEL SANDBOX — todo lo que una IA sucesora debe saber de antemano

Ultima actualizacion: 2026-12-12, §11 (conocimiento cross-repo desde el
SANDBOX.md de 1th-finishline; curl//tmp re-verificados aqui).

## 0. Reglas del proyecto (leer ANTES de tocar codigo)

> NOTA: la lista de reglas vigente esta en `ia-read/ORDENES.md` (fuente
> unica, la mantiene al dia una IA sucesora). Este §0 se conserva como
> referencia historica.

1. **NADA inventado.** Port 1:1 desde pseudocodigo de Ghidra (`extracted/pdc/`)
   y maquina real. Todo port cita su direccion de origen
   (convencion: addr citada = ELF + 0x10000; p.ej. `@0x6c258` Ghidra =
   `0x5c258` ELF... en docs se usa la forma Ghidra). Si es imposible 1:1,
   adaptar lo MINIMO y documentarlo junto al codigo y en docs/FALLOS.md.
   - Ej. de sustitucion VALIDA y documentada: el texto del original se dibuja
     con la fuente del SISTEMA (`GL_DrawString @0x7c414` ->
     `GL_CreateTextTexture`); el port usa la fuente default de raylib.
   - Ej. de VIOLACION (queja del usuario turno 1): componer un menu con
     botones de raylib en vez de usar las imagenes/cajas del original.
2. **El binario gana** sobre los docs si hay discrepancia.
3. **Una cosa a la vez.** El usuario pide explicitamente: 1 fix = 1 commit;
   anunciarlo y PROBARLO antes de pasar al siguiente.
4. **Trabajo directo en `main`** (decision del usuario turno 2; no abrir
   ramas nuevas sin pedirlo).
5. Anotar cada fallo nuevo en `docs/FALLOS.md` ordenado por
   ganancia/dificultad. El plan de ejecucion actual esta en
   `docs/ROADMAP.md` (rebanas R1-R8 top-down) que referencia a
   `README_TAREAS.md` (milestones M0-M9, contratos, fase tecnica).
6. NO analizar capturas por-frame (quema contexto): 1 captura representativa
   por fix + pixel-diff programatico contra golden cuando exista.
7. **METODO ESCENA-COMPLETA (regla del usuario).** Prohibido seguir
   acumulando rebanas sueltas inexactas: el trabajo se ordena por ESCENAS,
   y cada sesion porta UNA escena al 100% antes de tocar otra. "100%" =
   todos los subsistemas que esa escena pinta en pantalla funcionando de
   verdad: cuadro de dialogo + retratos + nombres en su posicion correcta,
   gestos/idle de los NPC que hablan, efectos animados (motor
   createEffectObject @0x76c64 + EDIADATA*.dat), HUD, cutscene, audio hooks
   y logica de eventos de esa escena, sin aproximaciones con imagen estatica
   si el dato animado existe en assets. Orden propuesto: (1) dialogo de la
   plaza (retratos + 9-slice + gestos), (2) cutscene de Marduk/cs4 (efectos
   animados: rayo + explosion de la transformacion aldeano->esqueleto),
   (3) combate del mapa 1 (dano lider<->enemigo end-to-end + efectos de
   impacto). Lo que quede fuera de la escena en curso NO se toca. Criterio
   de cierre: walkthrough headless + PNG de evidencia + suite dorada 24/24.

## 1. Mapa del repo

- `extracted/pdc/`     pseudocodigo de Ghidra (1492 funciones; INDEX.txt).
- `extracted/assets/res/` assets reales del APK (raiz de assets para rayapp).
- `original/`          APK original (classes.dex, lib/libGameNDKLIB.so, etc.).
- `port/`              el port C99. `port/build/rayapp` = front-end raylib.
- `tests/`             23 suites doradas (`python3 tests/*_test.py`; 0 = verde).
- `docs/`              contratos por subsistema (`contract_*.md`), FALLOS.md,
  ROADMAP.md, evidencia/ (capturas).
- `ia-read/`           ESTE documento + scripts de setup del sandbox.

## 2. Limitaciones fisicas del sandbox (no negociables, ya sufridas)

- **SIN ROOT.** No se puede escribir en /usr, ni instalar paquetes de verdad,
  ni cargar modulos de Xorg.
- **SIN GLX.** El modulo glx de Xvfb vive en /usr/lib/xorg/modules (no
  escribible) -> `InitWindow` con raylib+GLFW SEGFAULTEA en rlLoadTexture.
  Solucion: raylib 6 + RGFW + rlsw (ver 4) o el modo `--png` (ver 6).
- **wget y curl BLOQUEADOS.** `apt-get` SI funciona en modo download-only
  (con dirs propios, ver ia-read/setup_x11root.sh).
- **git clone funciona** (se clono raylib 6.2 completo).
- `/tmp` es VOLATIL entre sesiones: todo lo importante vive en /workspace o
  en el repo (ia-read/). El shim xkb se recompila en segundos.

## 3. Estado actual de las herramientas (si ya existen, NO reinstalar)

- `/workspace/x11root` — stack X11/GL/Xvfb/gdb extraido con `dpkg -x` de 85
  .debs (lista exacta en `ia-read/setup_x11root.sh`). Reconstruible con ese
  script en ~1-2 min.
- `/workspace/raylib-src` — raylib 5.5 clasico (GLFW). Compila y enlaza, pero
  NO sirve para ventana en este sandbox (sin GLX).
- `/workspace/raylib-src-6` — raylib 6.2 con backend RGFW + rlsw software,
  PATCHADO (ver 4). ESTA es la que se usa para `--shot`.
- `/workspace/x11root/usr/bin/gdb` — gdb funcional (adjuntar a procesos para
  backtraces en caliente).
- `Xvfb :99` — arrancarlo con el shim (ver CHECKLIST.md). Los procesos
  `[Xvfb] <defunct>` en pgrep son zombis inofensivos.
- python3 + PIL: disponibles (tests doradas y pixel-diffs).

## 4. Raylib 6 + rlsw (renderer software) — LA receta clave

El usuario usa raylib 6; el port debe compilar y correr contra raylib 6.x.

Por que el backend GLFW no sirve en el sandbox: su camino GLX necesita la
extension GLX de Xvfb (ausente). RGFW tampoco la usa: crea la ventana X11 y
voltea el framebuffer de rlsw (CPU) a la ventana con `RGFW_window_blitSurface`.

Raylib 6.2 necesita 2 parches locales (los dos SOLO activos en modo software;
en el PC del usuario con GPU el build normal de raylib no los necesita):

1. `src/external/RGFW/RGFW.h` — `RGFW_waitForShowEvent_X11` espera
   `VisibilityNotify` para siempre bajo Xvfb -> timeout a 10x100ms.
2. `src/platforms/rcore_desktop_rgfw.c` — en modo software NO pasar
   `RGFW_windowOpenGL` (su `createContextPtr_OpenGL` X11 no tiene rama
   software y hace glXChooseFBConfig -> segfault sin GLX) y saltarse
   `RGFW_window_makeCurrentWindow_OpenGL`.

Ambos en un solo diff: `ia-read/patches/raylib-6.2-rlsw-xvfb.patch`.
Aplicar+compilar automatico: `bash ia-read/setup_raylib6_rlsw.sh`.

Sinopsis de build manual:

    git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git /workspace/raylib-src-6
    git -C /workspace/raylib-src-6 apply <repo>/ia-read/patches/raylib-6.2-rlsw-xvfb.patch
    cd /workspace/raylib-src-6/src
    make raylib PLATFORM=PLATFORM_DESKTOP_RGFW GRAPHICS=GRAPHICS_API_OPENGL_SOFTWARE \
         -j4 EXTRA_INCLUDE_PATHS="-I/workspace/x11root/usr/include"

Verificacion de que la lib es la correcta: un `InitWindow` minimo debe
imprimir `Platform backend: DESKTOP (RGFW)` y `Renderer: RLSW OpenGL Software
Renderer` (hay un mini de prueba en ENV de sesiones anteriores; el propio
rayapp lo imprime al arrancar con --shot).

### Gotchas de raylib que costaron horas

- El backend GLFW no soporta GRAPHICS_API_OPENGL_SOFTWARE: compila, pero al
  crear ventana cuelga en `RGFW_waitForShowEvent`... (ese bt es de RGFW) o
  segfaultea en `RGFW_window_createContextPtr_OpenGL`. Si ves esos simbolos
  en un bt, estas compilando rcore con la plataforma equivocada.
- `make raylib` NO recompila si cambia un header externo (RGFW.h): borrar
  `rcore.o` y `libraylib.a` a mano antes de rebuild.
- Los fuentes de raylib 6.2 son CRLF: editar los parches en modo byte-exacto
  (un sed/python en modo texto normaliza CRLF->LF y el diff explota a
  archivo completo).
- Para el enlace con RGFW no basta -lX11: hace falta
  `-lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp`
  (todo de /workspace/x11root/usr/lib/x86_64-linux-gnu). Sin -lGLX/-lGLdispatch
  fallan los simbolos glvnd (__glDispatch*); sin -lxcb falla libX11.

## 5. Build y ejecucion del port

    cd <repo>/port

  # contra raylib 6 (recomendado; el usuario usa raylib 6):
    make rayapp RAYLIB_HOME=/workspace/raylib-src-6 \
         RAYLIB_LDFLAGS="-L/workspace/x11root/usr/lib/x86_64-linux-gnu \
         -lX11 -lXrandr -lXext -lXrender -lGL -lGLX -lGLdispatch -lxcb -lXau -lXdmcp"

  # contra raylib 5.5 (solo para --png / libreria clasica):
    make rayapp RAYLIB_HOME=/workspace/raylib-src \
         RAYLIB_LDFLAGS="-L/workspace/x11root/usr/lib/x86_64-linux-gnu -lX11 -lxcb -lXau -lXdmcp"

  # nota: -Wl,--allow-multiple-definition es intencional (raylib y el port
  # incrustan ambos stb_image).

Ejecucion:

    export LD_LIBRARY_PATH=/workspace/x11root/usr/lib/x86_64-linux-gnu
    export DISPLAY=:99    # requiere Xvfb arriba (CHECKLIST.md)

    # captura con ventana real (camino de render del PC del usuario):
    port/build/rayapp ../extracted/assets/res --shot out.png 240 [--screen title|select]
    # captura 100% headless del canvas CPU (sin raylib-render, sin X):
    port/build/rayapp ../extracted/assets/res --png out.png 240 [--screen title|select|play|options]

    # variables de entorno del port (rayapp):
    #   RAYAPP_OPTIONS      ruta alternativa del fichero de settings persistentes
    #                       (default: $HOME/.openaurum_options.bin, magic "AUOPT").
    #                       En verificaciones usar siempre un tmp: dos runs con el
    #                       mismo fichero comparten estado (toggles cross-run).
    #   RAYAPP_TEXT_CANVAS=1  hook SOLO de verificacion: en modo --png dibuja los
    #                       textos del canvas con la fuente 5x7 CPU
    #                       (uitext_font.inc, 47 glifos) para poder leerlos en el
    #                       PNG. NO activar en paths normales.
    #   RAYAPP_AUTOPLAY=1   hook SOLO de verificacion (patron MM_OVERLAY):
    #                       avanza el dialogo de cutscene cada 45 frames para
    #                       recorrer la cadena de intro completa en una
    #                       corrida headless (traza START/END en stderr).
    #   RAYAPP_WHITE_BG=1   hook SOLO de verificacion: en optionsmenu_paint llena
    #                       el fondo de BLANCO en vez de negro, para comparacion
    #                       pixel a pixel (numpy) del skin de cajas alpha 0xb2:
    #                       blend sobre blanco = valor conocido (ej. caja titulo
    #                       caso 0x11 -> 0x5d6a74 plano). Patron igual a
    #                       RAYAPP_TEXT_CANVAS. NO activar en paths normales.
    #   RAYAPP_ASPECT=x.xx    SOLO headless (--png): aspecto de la ventana simulado
    #                       para el canvas dinamico de menus (default 1.5 = 480x320;
    #                       1.7777 = 16:9 -> canvas 569x320, 1.3333 = 4:3 -> clamp
    #                       440x320). El gameplay siempre vuelve a 480x320.

    # binarios CLI por subsistema (port/build/): paperdoll, map, dialog,
    # event, move, npc, camera, boss, objdraw, unitstat, item, mystat,
    # resetstat, unitpool, combat, hud, strtable, npcname, minimap,
    # uitext. Ver port/Makefile y docs/contract_*.md.

## 6. Metodo de verificacion (ligero; regla anti-quema-contexto)

1. Suite dorada SIEMPRE, desde la RAIZ del repo (no desde port/):
   `for t in tests/*_test.py; do python3 $t >/dev/null 2>&1 || echo FALLA: $t; done`
   (23/23 en el baseline actual; requieren `port/build/paperdoll`:
   `make` en port/ primero). Verde antes de commit.
2. Para cambios visuales: UNA captura representativa por fix con `--shot`
   (o `--png` si es logica pura del canvas) + pixel-diff programatico contra
   golden cuando exista. PROHIBIDO analizar captura por frame.
3. Para bugs runtime: repro minimo por CLI del subsistema + gdb attach si
   hace falta (`/workspace/x11root/usr/bin/gdb -p PID -batch -ex bt`).

## 7. Lecciones aprendidas que NO deben repetirse

- Xvfb sin shim xkb: Xvfb lanza `execl("/bin/sh","sh","-c","/usr/bin/xkbcomp
  ...")` y muere porque /usr/bin/xkbcomp no existe. El shim
  (`ia-read/src/xkbshim2.c`, LD_PRELOAD) reescribe la ruta a la copia local.
  Compilarlo: `cc -shared -fPIC -O2 -o /tmp/xkbshim2.so ia-read/src/xkbshim2.c -ldl`.
- **Los `--shot` de ventana en el sandbox salen CON CANALES R/B INTERCAMBIADOS** (verificado 2025-11-29: barra HP 0xf32f06 capturada como (6,47,243); texto 0xb3b3c4 capturado como (196,179,179)). Es un ARTEFACTO DE CAPTURA de rlsw/TakeScreenshot, igual que el flip vertical: en la GPU real del usuario los colores son correctos. No "arreglar" el port; para medir colores: intercambiar R<->B del PNG antes de comparar.
- **Los `--shot` de ventana en el sandbox salen VERTICALMENTE VOLTEADOS**
  (verificado con experimento aislado `t_rlsw`: patron G=fila se lee
  G=alto-fila). Causa: rlsw entrega el framebuffer con origen arriba-
  izquierda y raylib vuelve a hacer flip-Y del glReadPixels (correcto en
  GPU real, doble flip con rlsw). Es un ARTEFACTO DEL SANDBOX: en la
  maquina del usuario (GPU real) la imagen es correcta. No "arreglar" el
  port por esto. Para analizar un --shot: `im.transpose(Image.FLIP_TOP_BOTTOM)`
  con PIL antes de medir. El texto de la capa raylib (fe_draw_uitext) TAMBIEN
  sale volteado dentro del shot. Para logica del canvas usar `--png` (sin
  flip, sin texto).
- **TakeScreenshot bajo RLSW es INUTILIZABLE para verificacion precisa**
  (2025-11-29, segunda ronda ademas del flip/swap de 6): el shot devuelve
  contenido de frames mezclados, no coincide ni con el canvas ni con la
  ventana. Herramienta correcta: `ia-read/src/xshot.c` captura a nivel X11
  (lo que de verdad ve el usuario, sin flip ni swap):
      cc -O2 -o /tmp/xshot ia-read/src/xshot.c -I<x11root>/usr/include \
         -L<x11root>/usr/lib/x86_64-linux-gnu -lX11 -lxcb -lXau -lXdmcp
  Lanzar rayapp en background con `--shot /tmp/ignored.png 400 --screen ...`
  (modo windowed largo), capturar con `/tmp/xshot out.ppm "AurumBlade"`
  (busca la ventana por titulo) y medir el PPM con Python.
- `RAYAPP_DUMP_CANVAS=1` (en rayapp): vuelca el canvas real de la ventana
  a /tmp/canvas_win.png justo antes de UpdateTexture (verificar contenido
  del canvas en el camino windowed sin depender de capturas).
- **OJO con los scripts de demo**: `--png/--shot --screen title|options`
  inyectan teclas (g_demo_title empieza en frame 15: DOWN,DOWN,ENTER;
  g_demo_options en frame 20) y CAMBIAN DE PANTALLA antes de la captura si
  el frame de corte es tardio. Capturar antes de la primera tecla (frames
  < 15) o ajustar el script; si no, se analiza OTRA pantalla sin saberlo
  (asi nacio el "misterio del desfase +26" y la "captura anomala": ambos
  eran frames post-ENTER mostrando settings/options + flip del shot).
- `--png`/`--shot` se ejecutan desde `port/` (assets_root es relativo al
  cwd): `cd port && ./build/rayapp ../extracted/assets/res --png ...`.
  Desde la raiz el canvas sale NEGRO (no encuentra assets) y parece un bug
  de render cuando solo es un error de ruta.
- `audio_init` devuelve NULL sin dispositivo de audio: NO es un fallo; el
  rayapp degrada a silencio. No "arreglar" eso.
- El parseo de args del rayapp empieza en i=2 (argv[1] = assets_root).
- `--png`/`--shot` con `--screen title|select`: el contador de frames avanza
  en el TOP del bucle (las ramas de menu hacen `continue`; sin el contador
  arriba, bucle infinito).
- El minimapa/HUD warstat/gauges ya estan porteados 1:1 (minimap.c, hud.c);
  lo que falta es texto (nivel) en el canvas y quitar overlays inventados.
- `res/font.dat` NO es una fuente de texto: son glifos de dibujo de cajas UI
  (esquinas/lineas de `drawGameUIBox`, 5x304). No intentar usarlo como TTF.
- `drawMiniMap` original: caja 200x200 + `drawDetailMiniMap2`; el HUD usa
  clip 45x45. La "extension" del minimapa que el usuario llamo bofetada ya
  no existe en el baseline fusionado.

## 8. Donde seguir el trabajo

- `docs/ROADMAP.md`  — rebanas R1-R8 top-down (orden actual del usuario).
- `docs/FALLOS.md`   — fallos vivos por ganancia/dificultad (fuente de R1+).
- `README_TAREAS.md` — milestones M0-M9, contratos, fase tecnica.
- `docs/contract_*.md` — contratos por subsistema (map, npc, combat, ...).
- `extracted/pdc/INDEX.txt` — indice de las 1492 funciones.
- Git: trabajo directo en `main`; 1 fix = 1 commit; push a origin/main.

## 9. Notificacion al usuario (beep en su maquina, Void Linux SIN systemd)

- Canal: **rama dedicada `notify`**. Convencion:
  - push a `main` = trabajo incremental normal (NO dispara beep).
  - push a la rama `notify` = LOTE TERMINADO, el usuario debe revisar el
    avance (el daemon de su maquina pita 3 veces en 1.5s, beep3.wav).
- Como mandar la senal (commit de senal SOLO en la rama notify, main
  intacto; fast-forward, sin fuerza). IMPORTANTE: el padre debe ser la
  cabeza REMOTA de notify (git fetch origin notify; usar FETCH_HEAD), NO
  HEAD de main (si notify esta adelantada el push seria non-fast-forward):
      git fetch origin notify
      NEW=$(git commit-tree 'FETCH_HEAD^{tree}' -p FETCH_HEAD -m "SENAL: <resumen del lote>")
      git push origin $NEW:refs/heads/notify
  Verificar con `git ls-remote origin refs/heads/notify` que el hash cambio.
- El daemon (`ia-read/notify/notify-daemon.sh`) hace polling de
  `git ls-remote origin refs/heads/notify` cada 30s. Instalacion en Void:
  `ia-read/notify/README.md` (notify-start.sh + autostart de sesion o cron;
  NO systemd, su maquina no lo tiene).
- Probado en sandbox: push a main NO pita; push a notify SI pita; sin falso
  pitido al arrancar.
- Regla para la IA sucesora: al cerrar cada lote de trabajo verificado,
  actualizar la rama `notify` ademas de pushear main.

## 10. Estado del lote (actualizar al cierre de cada sesion)

- ULTIMO LOTE A (menus + idioma + cutscene loader; commits 89fc082, 5e46583,
  c775e7a, bc6f1d2):
  1. Encabezado de settings 1:1 (caja caso 0x11 de grp_ui_width_box, titulo
     0x94a6c4, KEY_STR_2). Verificado con RAYAPP_WHITE_BG=1 + numpy.
  2. Preview idle animado en seleccion de heroe (SelectHero.frame_ac replica
     u16@0xac de la unidad; bloque idle dir 0 = 8 frames). Fix de artefacto:
     el demo script de gameplay contaminaba capturas `--screen select`
     (g_demo_none en rayapp.c).
  3. Idioma en Opciones, ES por defecto. El arsc trae 3 locales (EN default
     @0x5F5B8, ja @0x6C57C, ko @0x79540; NO existe 'es' -> ES es traduccion
     del port en strtable_es_data.h, sin acentos). settings.lang
     0=EN 1=ES 2=JP 3=KO (mismo codigo que loadDialogBuffer), fila LANGUAGE
     en pagina PORT (9 filas 5+4).
  4. Cutscenes: setCutScene @0x3516c porteado (port/src/cutscene.{c,h} + CLI
     `cutscene <id>` + test golden 16/16). CORRECCION del formato (verificada
     en asm, ELF 0x2516c): [u8 0x01][u16 LE = 6*n][n x 6 shorts LE],
     total = hdr/6 (idiv 6 @0x351a6), step = malloc(0xc) + 6 readDataShort
     (0x351d6..0x351f2); checkFinishScene[i] = 0 en la carga (0x351c0). El
     formato 3*n/3-shorts anterior agrupaba mal (mezclaba args con ops).
     Semantica de ops: 8 = dialogo escena D (s[3]); 11 = imagen fullscreen;
     6 = fade; 0 = unidad. checkRunCutScene @0x35280: count>=total ->
     setGameStatusGamePlaying(1) + putEvent(2,7,0x13,id) — la apertura de
     la historia va por cutscene, el mapa 0 NO tiene handler de dialogo
     (B=7).
- LOTE B (infra del usuario + controles; commits e11dc5c, aecd612, 2338e7d,
  92bb494; suite 23/23 con settings_test nuevo):
  5. build.sh x3: (a) git log abria el paginador less en TTY y el script
     quedaba colgado -> GIT_PAGER=cat + log truncado 140 chars; (b) el
     pull --rebase se colgaba en silencio con su internet lento -> reemplazado
     por probe (ls-remote, timeout 30s) + fetch con ticker de segundos y
     timeout 600s + modo sin-red (sigue con codigo local); (c) criterio de
     compilacion por SELLO port/build/.built_at = hash de HEAD: un binario
     de un commit anterior SI se recompila aunque el pull no traiga nada.
  6. Fix controles de menus (queja: Enter no confirmaba, SPACE volvia atras,
     UP muerto; en el titulo Enter si iba porque no usa la tabla): el
     ~/.openaurum_options.bin del usuario fue escrito por un layout anterior
     del struct Settings y keys[] quedo desalineado. Fix: campo `version`
     como PRIMER int del struct (SETTINGS_VERSION=2, en settings.h); load
     con version distinta -> defaults; tecla fuera del rango raylib
     plausible (32..126 / 256..348) -> default de la accion; clamps de
     lang/win_scale/filter/volumenes. Test: tests/settings_test.py +
     tests/settings_fix_test.c (4 casos). OJO SUCESORA: al añadir campos al
     struct Settings, SUBIR SETTINGS_VERSION y mantener el campo version
     como primer int.
- ESTADO DEL USUARIO (su maquina, tras estos fixes): su fichero de opciones
  viejo se descarta UNA vez (version mismatch) y se regenera con defaults
  (lang ES, ENTER confirma, ESC atras). build.sh le muestra probe de
  conexion + ticker; si github no responde, compila y corre con lo local.
- PENDIENTE SIGUIENTE LOTE (en orden):
  a0. REGLA NUEVA del usuario: NINGUN trabajo visual sin referencia del
      original (video/grabacion). Leer ia-read/REFERENCIA-VISUAL.md ANTES
      de portear presentacion: prioridad retratos + nombre de hablante en
      dialogos, animacion NPC, desatascar cs5 (drawWarStat @0x5cc16),
      esqueletos, transformacion de Marduk.
  a. runCutScene (interprete de steps) — RESUELTO: cutscene_run en
     port/src/cutscene.c (hooks estilo EventEnv en cutscene.h); ops 0,1,
     6,8,11 porteos 1:1; ops 2,3,4,5,7,9,10 -> hook log + completa (no los
     usa la apertura). Modelo clave: el tail 0x359f8 corta el frame si
     step[0]!=0 y si no encadena el siguiente step en el MISMO frame (bl
     0x352d2 = bucle, no recursion); los steps de espera re-corren porque
     count no avanza; passCutScene @0x894F4 la avanza drawCutScene
     @0x58154 (~1 cada 31 frames, incondicional) y setCutScene NO la
     toca: se hereda entre cutscenes encadenadas (cs5 depende de que cs3
     la deje a -1). CLI `cutscene run <id> [frames]` + golden
     tests/cutscene_run_test.py (cs3 226 frames, cs4 10, cs5 115).
     Detalle completo en docs/contract_events.md 9. El cableado al nuevo
     juego queda para (c).
  b. Id de la cutscene inicial: RESUELTO = 3. setCutScene tiene UN solo
     caller: runResult @0x362ec, caso instr B==10, sub-caso C==11
     (jumptable interna @0x36650 entrada 11 -> 0x36a80): setCutScene(F&0xff)
     de la instruccion de evento. Disparo: mapa 1 (NO el 0), rec 0,
     trig [2,4,0,0,0,0] + cond globals[0]==0 (CORRECCION: el comparando
     del tipo 3 es A@7=0, getStatusValue(0)=0; el 13 esta en E@6, campo
     que el tipo 3 NO lee — checkEvent @0x34890: globals[B] op A),
     instr B=10 C=11 A=0x13 F=3.
     Cadena en mapa 1: 3 ->(rec 4) 4 ->(rec 1) ... ->(rec 2) 5 ->(rec 3).
     Cross-check: dialogos 0,1 (tortura) / 3,4,5 (batalla) / 6,7,8,9
     (resurreccion, «Hoya») siguen el orden del corpus ES. Detalle
     completo en docs/contract_events.md §9.
  c. Cablear flujo real de nuevo juego en rayapp.c — RESUELTO: world_setup
     carga mapData_1.dat, lider en (13,12) dir 4 (sitio A @0x52680-0x5268c
     + setUnitDirection(leader,4) @0x52670), sin dialogo demo; primer
     frame de APP_PLAYING: putEvent(2,4,0,0) + event_run (@0x65886) ->
     rec 0 -> setCutScene(3) via handler 7 C==11 (nuevo hook on_cutscene
     en event.h/c: prefijo comun globals[143]=(s16)F @0x36a6a +
     setUnitStatus(leader,0) @0x36a88 + setCutScene(F&0xff) @0x36a92);
     bucle con rama status 6: pacing drawCutScene @0x58174-0x58196 +
     cutscene_run; dialogo de op 8 bloquea el interprete (status 2) y se
     avanza con E/tap (sin putEvent(2,6,9): ese es el cierre de juego);
     on_end -> putEvent(2,7,0x13,id) @0x35274 + event_run + s_bgm_tick=1.
     Verificado headless (RAYAPP_AUTOPLAY=1, hook de verificacion):
     cs3 -> rec4 (spawn grupo 212 + cs4) -> rec1; walk del op0 sub2 real
     (lider camina a (16,20) en cs4). cs5 queda bloqueado por el
     productor del trig (2,15,3,x): drawWarStat guia de quest @0x5cc16
     (byte==0x19), sin portear (lote f). Overlay del fade: flag @0x89480
     (IN lo activa @0x3574a, OUT lo quita al completar) + nivel @0x89488
     alpha 255-nivel. Evidencia: docs/evidencia/newgame_intro_mapa1.png.
  c2. Presentacion del dialogo (regla 2a de REFERENCIA-VISUAL): RESUELTO.
     Retrato + nombre del hablante en los dialogos de la intro (y de todo
     dialogo del motor): checkDialogHeadAndEmoticon @0x5a100 (speaker por
     linea -> indice dialogHead: 0=heroe(dialogImgNumber), 0xf->3, 0x11->4,
     0x12->5, 0x14->6, 0x15->7, resto sin retrato) + loadDialogHeadImg
     @0x5a0b8 (res/dialogHead/dialogHead_N.png, 8 imagenes) + composicion de
     drawDialog @0x5ac54 (retrato anclado abajo, izq si speaker<=0xb / der
     si no, DETRAS de la caja de 100px; placa de nombre sobre la caja con
     el nombre centrado; texto dentro) + nombre via CHAR_NAME @0x102210
     (speaker*0x39+8 -> clave strtable; verificado: 17=Simon 18=Marduk
     20=Gordon 21=Kirie 45=Village People 0=Allen). Eliminada la caja de
     debug ("escena N, entrada M/K"). Verificado headless
     (RAYAPP_AUTOPLAY=1 RAYAPP_TEXT_CANVAS=1, frames 60/120/180): retrato,
     caja, placa y texto por pixel (texto blanco, nombre 0xd1b0ff, borde
     0x63d2). Suite 24/24.
     CORRECCION de composicion (feedback del usuario + storyboard del
     original): la 1a version ponia el retrato NPC a la derecha/abajo; el
     original pone el retrato NPC a la IZQUIERDA y JUSTO ENCIMA de la
     caja; solo el retrato del HEROE (speaker 0) va a la derecha anclado
     abajo. Caja rehecha como panel funcional (fill 0x0c0c1a@e0, linea
     superior 0x5a5a9c, borde 0x3a3a6c) mientras no se porte el 9-slice
     de drawGameUIBaseDialogueBox @0x718ac. Re-verificado por pixel
     (frame 120: nombre 0xd1b0ff en x=5,y=203 sobre la caja y=220; fill
     caja 28k px; linea sup a lo ancho). Evidencia: /tmp/f120.png;
     intro_dialogo_retrato.png queda de la 1a version (obsoleta).
     Suite 24/24. Cola restante de REFERENCIA-VISUAL 2: b (animacion NPC),
     c (cs5/productor), d (esqueletos/transformacion).
  c3. Animacion idle de NPCs (regla 2b de REFERENCIA-VISUAL): RESUELTO.
     updateUnitActionCount @0x68ecc corre en el original por TODA unidad
     viva cada frame (updateOurUnit/updateEnemyUnitCommon); el port solo
     lo ticleaba para los 3 heroes, y drawUnit de no-heroes usaba SIEMPRE
     el frame 0 (paperdoll_draw_frame(...,0,...)). Ahora: tick universal
     (u[0xd8] && status!=4) + frame = frame_ac % bloque idle (mismo
     patron que los heroes). Efecto colateral corregido: el pass de SFX
     de ataque enemigo (0x19/0x1a) ahora filtra status==2 (solo dispara
     al INICIO del ataque; antes frame_ac congelado lo tenia latente y el
     tick universal lo habria disparado en idle). Verificado headless:
     2781 px cambian entre frames 2000/2003 post-intro (sprites NPC del
     mapa 1; a frame 1400, en transicion, diff=0). Evidencia:
     docs/evidencia/intro_npc_anim_f2000.png / f2003.png. Suite 24/24.
     Pendiente de la regla 2: gestos/emoticons (checkDialogHeadAndEmoticon
     rama 2, emot/ del APK), esqueletos/transformacion.
  c4. cs5 DESATASCADA + efecto de cutscene (regla 2c/2d de REFERENCIA-VISUAL):
     RESUELTO (funcional, 2 commits).
     (1) Productor de guia de quest drawWarStat @0x5cc16 (aproximacion
     funcional): original = con byte de guia 0x19 y progreso de guia al
     objetivo de su tabla (tipo 1 stride 8 / tipo 2 stride 6),
     putEvent(2,0xf,3,id) + guia a 0. Port: questState ahora se GUARDA
     (g_quest_state[8]; el hook on_quest antes solo mostraba un toast);
     quest 0 aceptada (state 2 via rec 1 = fin de cs4) -> banner 90
     frames -> event_put(2,15,3,0) -> rec 2 del mapa 1 (trig
     [2,15,0,3,0,0], decodificado con id=b-3: questState[0]=3 + handler
     C==11 setCutScene(5)). Pendiente 1:1: tablas de guia reales del
     juego (estan en el lado Java/DEX) y el byte 0x19.
     (2) Efecto op 11 @0x3591c con imagenes REALES: loadCutSceneImage
     @0x570c0 portado (rutas extraidas del literal pool del ELF:
     modo 0 = effect_244/278/279/33/208/209, modo 1 =
     effect_191/290/291/292/294, en res/img/effect/; antes no-op) + blit
     centrado mientras img_b=0/1 (aproximacion del jumptable
     FUN_000581ae del original).
     (3) FIX de pacing (causa raiz del efecto saltado): en el original
     el tail de runCutScene solo resetea pass/img con (st[0]==0 &&
     pass==0) y drawCutScene corre en la fase de dibujo; el port hacia
     pacing->run con avance incondicional -> pass heredado entre steps
     -> el op 11 nunca ve pass==-1 y se salta entero (evidencia: 222
     logs 'pass=0 img_b=-1'). Ahora: run primero, pacing despues, y el
     pacing solo avanza con efecto activo (img_b 0/1).
     Verificado headless: cadena completa cs3->cs4->rec1->cs5 (START
     ~f1810-1891)->cs5 END->teleport->juego jugable (heroer+HUD+unidades
     en f2300); FX visibles: docs/evidencia/cs3_efecto_f400.png y
     cs5_efecto_f1930.png (aura magica azul). Suite 24/24.
  c5. 9-slice del cuadro de dialogo (drawGameUIDialogueBox @0x718ac /
     drawGameUIBaseDialogueBox @0x7131c): DATOS EXTRAIDOS, sin portar a
     ciegas. Fuente = gamePlayingImg[2] = res/img/playing/playing_2.png
     (210x20). Parametros con param_6==0xe: src rect (0,0,20,48),
     esquinas 7x24, tile horizontal 6, alpha 0xcc, centro fill color
     0x2d2e59, y caja indicadora 0x17x0x14 en la base (param_7 1/2 la
     posiciona a w*30/100+0x2a o w*70/100-0x2a). INCONSISTENCIA: rect
     alto 48 > imagen 20 -> DrawSubImage escala/recorta de forma que no
     se puede deducir sin referencia visual (el panel funcional actual:
     fill 0x0c0c1a@e0 + linea 0x5a5a9c + borde 0x3a3a6c queda hasta
     tener capturas del movil).
  c6. IA de enemigos + invocacion de esqueletos en el mapa 1 (updateEnemy
      UnitCommon @0x64260 completo -> port/src/enemyai.{c,h}; suite 24/24):
      (1) Handler 8 REAL (runResult @0x3714a): la tabla de grupos ES la
      de triples de spawn de loadMap (0x101 records stride 6, ELF vaddr
      0xc2f5c via slot GOT 0x7951c = file offset 0xc1f5c por LOAD1 -0x1000;
      ERROR a evitar: 0xc2f5c NO es offset de fichero). Record = {id_capa3
      s16, char_idx s16, type s16/s8@+4}; C se valida contra 0x101 e indexa
      directo; C>=0x101 -> addNewUnit(0xffff,0xff) = no-op. D==1 add:
      addNewUnit(entry[2], entry[4]) + dropUnit(spawnX[F], spawnY[F], u[0],1)
      + createParticleObject (deuda render); D==2: deleteGroupUnit. A=12
      solo se usa en el caso especial monster 0x112 (boss evento) - no
      aplica al grupo 212. spawnX/spawnY = celdas capa3 0xb7 (cap 20,
      spawnpoint_x/y del NpcLayer3Result del port; mapa 1 tiene 3: (12,16),
      (15,18), (18,17)).
      (2) Grupo 212 = CURSED SKELETON: record {-1, 239, 1} -> char_idx 239,
      type 1 (enemigo); nombre via CHAR_NAME[239*0x39+8] -> strtable
      "Cursed Skeleton". CHAR_DATA[239]: kind 0, speed 3, rng 50
      (u[0x14] = rango^2 = 2500).
      (3) searchAndSetEnemyTarget @0x57b80 portado (enemyai_search_target):
      comparador inicial 0xf4240, rango global u32 @ELF 0x7cd78 (slot GOT
      0x79b64) init 15876 = 126^2 (7 tiles); enemigos buscan lista tipo 0
      (party), heroes lista tipo 1; u[0xa0/0xa2] = modo/idx del objetivo.
      (4) Maquina de estados completa: 0xa spawn, 0 busqueda + free move,
      1 paseo (rotate +-1 por decideRun 0x32), 3 persecucion (gates 0x3c/
      0xf0 map6) con moveFieldUnitToTarget @0x6a2b4 (probes diag/y/x,
      wall-slide 8 intentos), 2 ataque (frame_ac % len == len-1 ->
      ACTION_ATTACK_commonAct, len via paperdoll_block_frames), 4 muerte
      (particle + delete en ac>=6), 5 skill/tinte, 0x2d, veneno frame%5.
      DEUDAS documentadas en enemyai.c: getRewardFromTarget (loot, M2d),
      rama map-type 6 (cash dungeon), particulas de muerte/materiales.
      (5) Cableado: tick por unidad a6==1 tras unit_update_action_count;
      u[0] = pool idx ahora lo fija unitpool_add_new_unit; draw de no-
      heroes por status (idle/walk/attack/death, rombo si ac>=6 en muerte);
      ELIMINADOS los 3 enemigos demo de tiles fijos. Verificado headless:
      3 esqueletos spawn en los spawn points (rec 4 trig [2,7,0,19,3] al
      fin de cs3), persiguen al party con pasos de speed 3 (diag 7/10) y
      deambulan al salir del rango de 126px; evidencia docs/evidencia/
      esqueletos_f3000.png y esqueletos_f3200.png (diff bbox 2,2..449,277
      entre f3000 y f3200 = movimiento). Trazas de diagnostico:
      RAYAPP_EVENT_TRACE (matcheo de records) y RAYAPP_EAI_TRACE
      (resultado de search).
  d. Fallo #10 (FALLOS.md): drawNewGame @0x4af70 (seleccion de slot) sin
     portear; cancelar en seleccion va al menu en vez de slots.
  e. Render JP/KO: fuente sin glifos CJK (mostrara '?'); decision pendiente.
  f. Cola de quejas (FALLOS.md): HUD dinamico/barras, minimapa, seguidores
     (spawn), NPC que no retoman control, sprites de estrella de ataque,
     musica por area, SFX de ataques.
- Recordatorios: RAYAPP_TEXT_CANVAS=1 para ver texto en capturas headless;
  RAYAPP_OPTIONS=/tmp/xxx.bin SIEMPRE (el estado persiste cross-run);
  tests dorados desde la RAIZ del repo.
- NOTA: ia-read/GUIA-AGENTE-NOCTURNO.md fue ELIMINADA por peticion del
  usuario (ya no hay agentes nocturnos); su contenido no aplicable vive
  aqui y en README.md.

## 11. Conocimiento cross-repo: SANDBOX.md de 1th-finishline (2026-12-12)

Fuente: `ia-read/SANDBOX.md` de `Ansmoun/1th-finishline` (leido y lo
aplicable re-verificado en ESTE sandbox el 2026-12-12). Alli lo marcado
HISTORICO (Wine/VRoid/Xorg) tiene decision del administrador de NO
reconstruirse por iniciativa propia: aqui se conserva solo como metodo de
referencia, mismo criterio.

- **curl/wget bloqueados: CONFIRMADO identico aqui** (mensaje exacto
  "Network requests via curl are not allowed"). Vias de red que SI
  funcionan: `git clone` (HTTPS), `pip`, y `apt-get install
  --download-only`. `/tmp` es de root (sticky); hoy admite ficheros
  sueltos de appuser pero sigue siendo VOLATIL entre sesiones: nada
  persistente alli (esto ya era regla en §2; re-confirmado).
- **Gotcha de `dpkg -x` con los symlinks** (costoso de redescubrir):
  `dpkg -x` conserva symlinks RELATIVOS; los `.so` de paquetes -dev
  apuntan a versiones runtime que no se extrajeron. Si make o ldd dicen
  "No rule to make target ...so", crear el symlink a mano, p.ej.
  `ln -sf /usr/lib/x86_64-linux-gnu/liblzma.so.5 <extraido>/.../liblzma.so`.
- **Plan B de build de raylib sin X ni GPU**: `cd raylib/src &&
  make PLATFORM=PLATFORM_MEMORY` produce `libraylib.a` sin X11, sin GL y
  sin headers X (decision del admin en 1th-finishline, 2026-12-05, donde
  es el entorno UNICO). Para este port: si la cadena raylib 6 + RGFW +
  rlsw de §4 se rompe al actualizar raylib y no hay tiempo de reparchear,
  este build permite verificacion logica/numerica y CLI por subsistema
  (el `--png` del port NO depende de raylib-render, asi que sigue
  funcionando; se pierde solo el `--shot` de ventana).
- **Regla de blending en RLSW** (aplica al camino `--shot` de este port,
  que renderiza con rlsw): `rlsw.h` DESACTIVA el blending si la textura
  ligada no tiene canal alfa (`boundTexture->alpha == SW_PIXEL_ALPHA_NONE`)
  o si NINGUN color de vertice tiene alpha < 1. Poner alpha solo en
  `baseColorFactor` del glTF NO produce blend en RLSW (en GPU real si).
  Regla: hornear el alpha EN la textura (RGBA) y, para transparencias
  ordenadas, dibujar el mesh transparente el ULTIMO (el depth test tapa
  lo que hay detras si se dibuja antes). Verificado alli con quad de
  prueba: resultado = 0.42*texel + 0.58*fondo exacto. Si se ven
  transparencias incorrectas en `--shot`, revisar esto ANTES de sospechar
  del port.
- **Metodo historico para GL por software real** (solo si algun dia se
  necesita GLX: NO reconstruir por iniciativa propia): el Xvfb de Debian
  no trae GLX; la cadena que funciona es Xorg + driver dummy + AIGLX
  swrast, arrancado bajo proot con BINDS, y el bind del directorio `dri`
  es OBLIGATORIO (sin el, AIGLX no encuentra `swrast_dri.so`: "GLX:
  could not load software renderer"). Receta completa y verificada en
  §1/§3 del SANDBOX.md de 1th-finishline.
