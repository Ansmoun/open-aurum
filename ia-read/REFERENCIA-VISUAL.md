# REFERENCIA VISUAL — reglas acordadas con el usuario (2025-11-29)

## El problema que motivo esto

El sandbox NO puede correr el juego ORIGINAL (APK Android: runtime ART + JNI +
GL; sin emulador, sin root, sin GLX). Resultado: el trabajo LOGICO se hace 1:1
contra el asm (correcto), pero el trabajo VISUAL se hacia "a ciegas" — el
usuario lo llamo con razon: adivinando. La intro del port se ve deplorable
(sin retratos, sin nombre de hablante, NPCs sin animar, sin esqueletos, sin la
transformacion de Marduk) porque la capa de presentacion no esta porteada y
nadie tenia el objetivo visual delante.

## Reglas (acordadas con el usuario; aplicar a partir de ahora)

1. **Ningun trabajo visual sin referencia.** Antes de portear cualquier cosa
   que se VE (retratos, cajas de dialogo, animaciones, efectos, HUD), conseguir
   el objetivo visual: frames del original. Si no hay video, usar la jerarquia
   de verdad visual (regla 6) y decirlo explicitamente en el commit.
2. **Prioridad: presentacion de la intro** antes que mas logica. Cola concreta
   (lo que el usuario enumero como deplorable):
   a. Retratos + nombre del hablante en los dialogos (el original los dibuja;
      los assets estan en el APK; falta el codigo de dibujo).
   b. Animacion idle / gestos de NPCs (sprites y bloques de frames ya existen
      en los assets; el render de no-heroes usa solo el frame 0 idle).
   c. Desatascar la cadena: productor de quests de drawWarStat @0x5cc16
      (byte 0x19) para que cs5 (resurreccion) dispare.
   d. Esqueletos (enemigos renderizandose) y transformacion de Marduk
      (efecto op 9 / anims de skill).
3. **Verificacion visual contra referencia, no contra expectativa.** Comparar
   la captura del port con el frame de referencia (pixel-diff o lado a lado),
   no con lo que el asm "sugiere". La suite dorada sigue siendo obligatoria
   (24/24) y 1 captura por fix (regla ENV 0.6).
4. **1:1 con el asm sigue siendo la base para LOGICA** (eventos, cutscenes,
   combate, inventario). Para COMPOSICION visual (que caja, que retrato, en
   que orden) la referencia es el video original; el asm se sigue citando
   donde exista. El binario gana sobre el video si hay discrepancia medida.
5. **Aproximaciones documentadas**: permitidas solo si (a) el coste asm es
   desproporcionado, (b) la referencia visual las respalda, (c) se documentan
   junto al codigo y en docs/FALLOS.md (regla ENV 0.1, ahora con video).
6. **Jerarquia de verdad visual**: 1) video/grabacion del original corriendo,
   2) assets extraidos del APK, 3) asm del .so, 4) del DEX. Si dos fuentes
   discrepan, gana la de numero mas bajo.

## Receta de referencia visual en el sandbox (estado 2025-11-29)

Instalacion (~1 min, pip user, sin root):

    pip3 install --user yt-dlp imageio-ffmpeg curl_cffi
    # ffmpeg estatico: python3 -c "import imageio_ffmpeg; print(imageio_ffmpeg.get_ffmpeg_exe())"
    # yt-dlp: ~/.local/bin/yt-dlp  (usar --js-runtimes node; hay node y bun)

- **Descarga de VIDEO de YouTube: BLOQUEADA** para esta IP (datacenter):
  "Sign in to confirm you're not a bot" + experimento SABR (issue yt-dlp
  12482). Probados sin exito: clientes visionos/android/tv/web_embedded/
  mweb/web_safari/tv_simply, --impersonate chrome, descarga nativa y via
  ffmpeg. Sin cookies del usuario no hay via conocida. NO perder mas sesiones
  reintentando esto. Rutas alternativas sin cookies TAMBIEN BLOQUEADAS
  (probado 2025-11-29): Invidious (6 instancias sanas de api.invidious.io,
  todas 403 a IP datacenter), Piped (3 APIs, 403/500), cobalt (api.cobalt.tools
  400 exige clave; instancias comunitarias muertas/SSL).
- **FUNCIONA — storyboards** (miniaturas del video completo, sin cookies):
      yt-dlp --no-playlist --js-runtimes node -f sb0 -o sb0.%(ext)s <URL>
  sb0 = 160x90 por tile (~1 tile / 2.2 s, video de 18 min = 5 hojas mhtml).
  Texto ilegible, pero composicion/escenas/timing visibles. Parse del mhtml:
  email.message_from_bytes + get_payload(decode=True) -> JPEGs (5 hojas).
- **FUNCIONA — thumbnails** (1 frame por video, i.ytimg.com no bloquea):
  urllib con User-Agent de navegador:
  https://i.ytimg.com/vi/<VIDEO_ID>/maxresdefault.jpg
- **Videos utiles** (gameplay del original):
  - XPrsaJ5v7x4: "Aurum Blade EX (EP1) Start Game to Play" (18 min) — la INTRO
  - foC-rEpjWS4: "Gameplay Walkthrough Part 1"
  - playlist PLYvcPu4lSVNz97p2h48_Rk1Fi7mR8oWbe (all quests)
- **Ruta local**: /workspace/videoref/ (hojas ya extraidas: sheet0..4_jpeg,
  thumbs). Regenerable en 1 min con lo de arriba. NO commitear frames de
  terceros al repo (es publico).

## Alternativas en orden de calidad (si el video online no da para mas)

- **(A) LA MEJOR: grabacion del usuario.** El juego es offline y lo tiene en
  su movil: 2-5 min de screen recording de la intro (y de cualquier escena a
  portear), dejada en el repo (rama aparte) o donde el agente pueda leerla.
  Con eso hay referencia 1280x720+ de la intro REAL: retratos, nombres,
  transformacion, esqueletos. Coste para el usuario: 2 minutos.
- **(B) Cookies de YouTube** del usuario (--cookies-from-browser) para
  desbloquear la descarga de los videos de arriba. (El usuario encontro
  dificil/riesgosa la extraccion de cookies; usar solo si cambia de opinion.)
- **(B2) Capturas de pantalla del movil del usuario** (bajo costo de subida:
  10-30 PNG de ~100-500 KB en los momentos clave de la intro - dialogo con
  retrato y nombre, transformacion de Marduk, esqueletos - pusheados a una
  rama o subidos a cualquier hosting de imagenes; alternativa realista a
  cookies cuando el ancho de banda es limitado).
- **(C) Storyboards + thumbnails** (lo que funciona hoy; sin texto legible).
- **(D) Assets del APK + asm** (siempre disponible; para geometria, sprites y
  formatos de retrato es suficiente — el video aporta la COMPOSICION).

## Resultado del primer intento (2025-11-29)

- Descarga de video: bloqueada (registrar intentos arriba).
- Storyboard de XPrsaJ5v7x4 analizado: la intro real es titulo (logo Oddy
  Arts) -> seleccion de personaje ("Empezar") -> DIALOGOS CON RETRATOS ->
  escenas de historia -> mapa. Coincide con la queja del usuario (retratos y
  nombres ausentes en el port) y fija el objetivo de la regla 2a.
