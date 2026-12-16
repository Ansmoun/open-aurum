# Arnés qemu-user — primera captura del binario original (16-dic)

## Qué es

`frame60.png` es el frame 60 capturado del **binario original sin modificar**
(`libGameNDKLIB.so` del APK `aurumblade-1.0.2`) ejecutándose bajo
`qemu-arm` (user-mode, ARM32 soft-float) con un arnés que sustituye la capa
Java/Android. Es la **primera imagen renderizada por el motor original** en el
sandbox, sin porteo: el .so corre tal cual.

## Contenido visible

**Erratum (16-dic, tras revisión del admin):** la imagen muestra un rectángulo
blanco sobre fondo — **no prueba por sí sola que el juego corra**. Podría ser el
logo inicial de Oddy Arts (fondo blanco) o el texto del bitmap falso; no es
evidencia de gameplay ni de render completo del menú.

Lo que SÍ queda probado y verificado con comandos:

- El .so original carga, `nativeStart`/`ndkOpenGLInit`/`ndkSurfaceChanged`
  retornan sin error y el loop de dibujo corre N frames sin crash (el único
  SIGSEGV es el de apagado, ya documentado).
- El pipeline de textura llega al framebuffer: tras corregir el layout de
  `AndroidBitmapInfo` en el arnés, `GL_MakeTexture` ejecuta `glGenTextures` +
  `glTexImage2D` (antes: 0 llamadas, pantalla 100% negra) y el frame capturado
  tiene contenido no-trivial (píxeles blancos, no solo clear).
- Estado verificado en runtime con gdb: `gameStatus=1` (menú), ruta de pintura
  `paintGame2 → openPaint`, texto `KEY_STR_2037` pedido por frame vía JNI.

Lo que queda PENDIENTE para declarar "el juego corre": render del menú/título
con sus texturas reales (logo, botones) y navegación por entrada simulada.

## Método (resumen)

1. `qemu-arm -L /usr/arm-linux-gnueabi` + `LD_LIBRARY_PATH` con las stub-libs
   (`liblog`, `libjnigraphics`, `libGLESv1_CM` software, etc.).
2. `harness` (C, ARM) hace `dlopen` del .so original y conduce el ciclo de vida
   que hacía el Java del APK: `nativeStart → ndkOpenGLInit → ndkSurfaceChanged
   → N × ndkOpenGLDraw`, con un `JNIEnv` falso de doble indirección.
3. Los assets se sirven desde `extracted/assets/` y las texturas pre-decodificadas
   desde `texcache/` (1,137 PNG → RGBA crudo).
4. El rasterizador GLESv1 software (`glsw.c`) guarda el framebuffer como PPM;
   se convierte a PNG con PIL.

## Hallazgos de esta sesión (depuración del loading)

- **El juego arranca y llega al estado de menú** (`gameStatus=1`, verificado en
  runtime con gdb sobre el stub de qemu): `nativeStart` OK, logo cargado,
  `saveGemData`, popup de sistema `callPopup(String)Z` invocado, y el loop de
  pintura corre a ~2 s/frame bajo emulación (16 ms/frame en hardware real).
- **Bug crítico del arnés encontrado y corregido** (en `stubs.c`, no en el
  juego): la estructura `AndroidBitmapInfo` tenía `format` y `stride`
  intercambiados. `GL_MakeTexture` leía "format" = stride (ej. 1024), no
  coincidía con ningún formato (4/8/1) y **se saltaba `glTexImage2D`
  completamente** → todas las texturas vacías → pantalla negra. Corregido el
  layout (`width, height, stride, format, data`), las texturas suben y el texto
  aparece en pantalla.
- **Estado de la máquina** (confirmado con breakpoints gdb):
  `updateGame2` solo actualiza estados 2 (jugando) y 3 (carga); el estado 1
  (menú) pinta vía `openPaint` y espera entrada. Con `gameStatus=1`,
  `paintGame2 → openPaint` dibuja el texto cada frame e incrementa un contador.
- **Tecla sintética `-5`** (`pressTouchKeyEvent(-5)`, exportada por el .so):
  produce la salida ordenada del juego (`exit(1)`) desde la pantalla de
  apertura — útil como control, no como avance.
- Nota de mapeo: las direcciones de `extracted/pdc/INDEX.txt` están
  desplazadas **+0x10000** respecto a las direcciones de archivo del .so
  (base de carga Ghidra). Al poner breakpoints: `dirección_runtime =
  base_dlopen + (dirección_INDEX − 0x10000)`, con `base_dlopen = 0x409fb000`
  en esta configuración.
- El `SIGSEGV` en PC=0 al final del run es del camino de apagado
  (`_dl_fini` sobre el .so con `DT_INIT_ARRAY` neutralizado); es inofensivo
  y ocurre después de guardar el framebuffer.

## Pendiente del arnés (siguiente iteración)

- Devolver cadenas localizadas reales en `getLocalizedStr` (parsear
  `resources.arsc`) para que el texto pinte palabras reales.
- Simular `press`+`release` de touch en las coordenadas de los botones del menú
  (`mainMenuTouch`: rects de 200×0x20 en `w-0xe2`, paso 0x32) para avanzar de
  pantalla.
- Empujar el estado hacia `gameStatus=3` (`updateLoad`) o dejar que el intro
  temporizado (`drawPublishLogo`, `getProcessTime > 1000ms`) avance solo.
