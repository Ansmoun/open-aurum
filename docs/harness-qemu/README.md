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

---

## Iteración 2 — MENÚ PRINCIPAL ALCANZADO (17-dic)

**Resultado:** el arnés arranca el binario original hasta el menú principal.
Secuencia completa observada: logo → carga (`TIP_TEXT_0`) → título
(`ver 1.0.2`) → **menú principal** (`KEY_STR_0..3`, los 4 botones). Captura:
`menu_principal.png` (480×320, resolución nativa 1:1 del layout original).
Comparación visual contra referencia reconstruida desde el código del port:
`comparacion_menu_480.png` (captura original arriba, referencia port abajo).

### Fixes críticos del dispatcher JNI (causa raíz del popup anterior)

1. **Índices de la tabla JNI corregidos.** El arnés tenía
   `CallStaticIntMethod` en el índice 126 y nada en 97/49. La tabla estándar
   (confirmada con los offsets literales del binario: `0x1c4/4=113`
   GetStaticMethodID, `0x29c/4=167` NewStringUTF, `0x5c/4=23`
   DeleteLocalRef) da: `CallIntMethod` = **49** (método de instancia) y
   `CallStaticIntMethod` = **129**. `getFileSize` llega por 129; antes caía en
   un thunk que devolvía 0.
2. **Semántica de `MC_fsIsExist` (0 = existe).** `FILE_FileExist =
   ~JNI_GetDataSize() >> 31`: devuelve 1 si `getFileSize >= 0`. Con 0 el juego
   creía que el save existía, intentaba leerlo, `decapData` fallía con datos
   vacíos y mostraba el popup `KEY_STR_2037` ("SAVE DATA has been changed
   abnormally"). `getFileSize` debe devolver **-1** si el archivo no existe.
3. **Mini-VFS en memoria** (`jni_fake.c`): `saveData(path,bytes,len)`
   persiste en una tabla estática, `getFileSize` devuelve el tamaño real o -1,
   `loadData` devuelve los bytes guardados. Con esto el juego ejecuta su
   **primer arranque real**: detecta que no hay save → `saveGemData(0)` escribe
   `bladex.png` (24 B, save camuflado), `shareGData` (8 B), `tempdata`
   (256 B) y `option` (18 B) → `loadTempGemFile` relee lo recién escrito →
   valores consistentes → **popup eliminado** (0 apariciones de KEY_STR_2037).
4. **`createBitmapBuffer(I,I)`** añadido al dispatcher (devuelve
   `jbitmap_new(w,h)`); sin él, `AndroidBitmap_getInfo` fallaba y moría el
   proceso al entrar a la pantalla de carga.
5. **Resolución configurable**: variables de entorno `GLSW_W`/`GLSW_H`
   (el framebuffer software estaba fijo a 800×480; a 480×320 el layout es
   1:1 con el original).

### Cómo se avanza de pantalla

- `gameTitleTouch`/`gameTitleKey` (@0003a4d0/@0003a4ac): cualquier tecla tras
  el flag de teclado → `play(0x1c)` + `setGameStatusGameMenu(7)`.
- El arnés pulsa `pressTouchKeyEvent(-3)` en frames 10/14 (durante la carga)
  y **120/124** (con el título ya activo) → el título cede al menú.
- Los taps por `ndkTouchPress` no avanzaron el título; la vía de tecla
  sintética es la que funciona (pendiente depurar `readyTouchPress`).

### Comparación con el port (qué coincide y qué no)

Coincide estructuralmente: fondo negro + `open_0`/`open_1` centrados (escala
GRP 1.3 — `GRP_SetScale(3)` = factor `3*0.1+1.0`, NO 3x), los 4 botones
9-slice de `base_0` en `w-0xe2`, y el icono de Facebook (`open_6`) en
`(0x28, h-0x28)` que el port omitió como desviación documentada. Difiere un
21.6% de píxeles (umbral >60) por causas conocidas y no investigadas a fondo:
el arnés pinta bloques blancos donde va el texto (getLocalizedStr devuelve
"abc" falso y el bitmap de texto es sólido), la referencia PIL aproxima el
tile del 9-slice, y el fade/alpha de entrada del menú no está replicado.

### Pendiente (iteración 3)

- `getLocalizedStr` real (parsear resources.arsc o inyectar strtable del port)
  para texto legible en la captura.
- Depurar por qué el tap (`ndkTouchPress`) no avanza el título (¿
  `readyTouchPress`? ¿`checkReturnKey`?).
- Entrar a "NUEVA PARTIDA" (`mainMenuTouch` → status de selección de héroe)
  para seguir comparando pantallas contra el port.
