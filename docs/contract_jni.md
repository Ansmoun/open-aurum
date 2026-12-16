# contract_jni.md — plan para abrir el puente JNI/Android (M9, orden admin 2026-12-15; APROBADO por el admin 2026-12-15, sin modificaciones)

Fuente de verdad disponible en el propio repo: `original/aurumblade-1.0.2.apk`
+ `extracted/classes.dex` (lado Java) + `extracted/lib/armeabi/libGameNDKLIB.so`
(lado nativo, ya trazado en `ia-read/SUBSISTEMAS.md`). Corroborado por el
COORD 2026-12-15 antes de anotarse (ver §4 veredicto).

## §1 Corrección de premisa: la caja NO es negra

El lado Java del puente (`com.oddyarts.AurumBladeEXNative.Natives` y resto de
`com.oddyarts.*`) está EN el repo: `extracted/classes.dex`. "Abrir la caja
negra" empieza por decompilar el dex (jadx/baksmali) y LEER el código —
evidencia determinística, mismo estándar que el trazado ASM del lado nativo.
La INFERENCIA queda como último recurso, no como método principal.

## §2 Plan corroborado, en tres pasos

1. **Ruta de datos nativa → Java (determinística)**: el .so ya documenta el
   contrato JNI completo: FindClass/GetMethodID con firma exacta,marshalling
   de argumentos y vtable de cada Call*Method (ejemplo portado en
   SUBSISTEMAS.md: `setSecurityKey @0x1c778` — FindClass
   `com/oddyarts/AurumBladeEXNative/Natives` @0x74ab8, GetMethodID
   `setSecurityKey "(Ljava/lang/String;)V"` @0x7490a, NewStringUTF con la
   clave RSA, CallVoidMethod vtable 0x234). Cruzar cada wrapper JNI_* del
   .so con su implementación Java decompilada = ruta de datos completa con
   evidencia en AMBOS extremos, sin inferencia.
2. **Ruta de datos Java → nativa (callbacks)**: mismo cruce inverso para los
   callbacks que Java invoca sobre Natives (touch, lifecycle, surface,
   audio). El lado nativo ya tiene los receptores trazados; el dex dice qué
   les pasa y cuándo.
3. **Verificación visual como oráculo**: donde la lectura de código deje
   ambigüedad (escala/letterbox, mapping touch→pantalla, timing de
   lifecycle), contrastar A/B el original (APK 1.0.2 en emulador o
   dispositivo) contra el port (capturas rlsw, mismo método de diff por
   píxel usado en rlight/LaneTK). La imagen visual CONFIRMA o refuta la
   hipótesis; nunca sustituye la evidencia de código.

## §3 Alcance — no reabrir lo ya sustituido

Los wrappers `JNI_Create*` (imagen/bitmap/texto) están marcados `no aplica`:
el port los sustituye globalmente con raylib (raster.c/grp.c). NO se reabren.
Solo se abre JNI donde el comportamiento afecte fidelidad y no sea resoluble
desde el lado nativo: mapping touch→coordenadas, escala/letterbox de
pantalla, ciclo de vida (pause/resume/save-on-exit), audio, vibración.

## §4 Veredicto del COORD sobre el plan propuesto

El admin propuso: "por medio de inferencia tracen la ruta de los datos y con
esos resultados interpreten la imagen visual". Corroborado CON AJUSTES:

- **La parte del oráculo visual es correcta y se adopta** (paso 3): usar el
  resultado visual del original como árbitro es coherente con la metodología
  golden del proyecto.
- **La inferencia como método principal NO es necesaria**: el dex está en el
  repo; decompilarlo es evidencia directa. Inferir solo lo que ni dex ni ASM
  resuelvan, y cada hipótesis inferida queda ANOTADA COMO TAL hasta que el
  A/B visual la confirme. Nada inferido se mergea como 1:1 sin corroboración.

## §5 u426 (2026-12-16): lado Java trazado con lector dex propio — bloque vibración cerrado

Sin jadx/baksmali en el sandbox: tools/dexread.py (lector dex mínimo:
header, string/type/field/method/proto ids, class_data con code offsets,
desensamblado Dalvik por opcodes). Oráculo tools/jni_u426_audit.py TODO
CONFORME (39 checks). Clase puente: Lcom/oddyarts/AurumBladeEXNative/Natives;
— 75 métodos:

- **Java → nativo (31 nativos, acc 0x101/0x109, code 0)**: nativeStart,
  ndkTouchPress/Drag/Release (VIII), ndkKeyPress/Release/Repeat (VI),
  ndkOpenGLInit (VLZ), ndkOpenGLDraw, ndkSurfaceChanged, ndkResultPurchase*,
  ndkCloseSocket, ndkResumeStatus (abstract 0x109). Receptores nativos
  trazados en SUBSISTEMAS.md.
- **Nativo → Java (13 direct con código, acc 0x9, llamados vía
  FindClass/GetMethodID/CallStatic*Method del .so)**: la tabla JNI de
  dynsym 1:1. Identidad verificada (nombre, shorty, acc, code offset dex):
  startBGMSound VZ 0x3deb8, stopBGMSound V 0x3df38, isPlayingBGM Z
  0x3d918, loadBGMResource VI 0x3d938, loadEffectSound VI 0x3dab0,
  playEffectSound VI 0x3dc54, stopEffectSound VI 0x3df54,
  stopAllEffectSound V 0x3def4, releaseBGMResource V 0x3dcd0,
  getResourceData LL 0x3d39c, saveData ZLLI 0x3dd70, loadData LL
  0x3d954, setSecurityKey VL 0x3dea0 (el ejemplo de §2), pauseGame/
  resumeGame, startVibrator/stopVibrator, y más (ver oráculo).

### Bloque vibración (cierra contract_audio §4.1)

- **Natives.m_cVib**: field estático 869, tipo Landroid/os/Vibrator;.
  ÚNICA escritura: sput-object (op 0x69) en <init> (code 0x3c124,
  insn 114) — el Vibrator se toma del sistema al construir la clase.
- **startVibrator(I)V** (code 0x3ded4, regs 5, bytecode EXACTO
  `62 00 65 03 | 81 42 | 6e 30 74 01 20 03 | 0e 00`):
  sget-object v0, m_cVib; int-to-long v2,v4 (la duración llega en v4:
  static, ins=1); invoke-virtual Vibrator.vibrate(J)V; return-void.
- **stopVibrator()V** (code 0x3df88): sget m_cVib;
  invoke-virtual Vibrator.cancel(); return-void.
- **Callers**: CERO invokes Java a startVibrator/stopVibrator en TODO el
  dex (escaneo 0x6e..0x78, sin falsos positivos de ids); los strings
  "startVibrator"/"stopVibrator" (5314/5323) solo aparecen como nombres
  de método (sin reflection). Único camino nativo: runVib 0x60cbc →
  JNI_StartVibrator (1 caller) y JNI_StopVibrator (0 callers, u424).

**Veredicto**: la vibración está MUERTA en este build, con evidencia en
ambos extremos del puente: nativo (nadie arma 0x11c5c0/0x11c5c8/0x106749,
u424) y Java (nadie llama a startVibrator). El A/B visual del §2.3 no
aporta nada aquí: el original tampoco vibra. La HIPÓTESIS del lado Java
se cierra como REFUTADA (no hay escritor Java vía JNI; el flag queda en
0 de .bss y runVib sale por ldrb==0).

### Nota de método

La inferencia de §4 queda un paso más atrás: la lectura del dex es
evidencia directa y el lector propio permite xrefs exactos (invoke/field
escaneados con ids resueltos). Siguiente bloque natural de §2.2
(callbacks ndkTouch*/ndkKey* → touch→pantalla) usando el mismo lector.

## §6 — Touch→pantalla (u427, oráculo tools/jni_u427_audit.py: 117 checks TODO CONFORME)

### 6.1 Bloque .bss de escala y dimensiones (0x1ec180..0x1ec1a3)

Nueve globals accedidos vía 9 slots GOT contiguos (0x791f4..0x79214,
R_ARM_GLOB_DAT, anchor r4 = 0x79eb4), re-verificados byte-crudo:

| .bss | contenido | slot GOT |
|------|-----------|----------|
| 0x1ec180 | gate de escala (byte) | 0x7920c |
| 0x1ec184 | SCREEN_H / 2 | 0x79214 |
| 0x1ec188 | SCREEN_W / 2 | 0x79210 |
| 0x1ec18c | SCREEN_H | 0x79200 |
| 0x1ec190 | SCREEN_W | 0x791f8 |
| 0x1ec194 | YM (mult Y) | 0x79208 |
| 0x1ec198 | XM (mult X) | 0x79204 |
| 0x1ec19c | YD (div Y) | 0x791fc |
| 0x1ec1a0 | XD (div X) | 0x791f4 |

SCREEN_W/H y sus mitades son leídas por ~500 sitios de todo el juego
(barrido patrón-B exhaustivo); las mitades se escriben SIEMPRE como
copia con `asrs r2, r2, #1` (dos sites: 0x1b2b6 y 0x1b2c2 en el
escritor; 0x6e204/0x6e20a en el escritor de dims 0x6e1f0).

### 6.2 Cadena Java (dexread.py)

- `Lcom/oddyarts/AurumBladeEXNative/y;->onTouch` es el ÚNICO caller de
  `w.a/b/c(III)` (shorty VIII).
- `Lcom/oddyarts/AurumBladeEXNative/w;` (superclass `C`) implementa el
  Renderer de GLSurfaceView: onDrawFrame→ndkOpenGLDraw,
  onSurfaceChanged→ndkSurfaceChanged, onSurfaceCreated→ndkOpenGLInit.
  Sus `a/b/c(VIII)` hacen iget de la instancia Natives (field@0x0e94) e
  invoke-virtual con ids 3640/3641/3639 = ndkTouchPress/Release/Drag.
- Conclusión: y.onTouch pasa (x, y, id) crudos de pantalla → ndkTouch*.

### 6.3 Wrappers JNI y handlers (dynsym + insn)

- `Java_..._ndkTouchPress @0x1b3ba` (12 bytes): `adds r0, r3, #0` (x en
  r3), `ldr r1, [sp, #8]` (y), `bl 0x23104` pressTouchEvent; ídem
  ndkTouchRelease @0x1b3c6 → 0x2318c y ndkTouchDrag @0x1b3d2 → 0x23204.
- Los tres handlers tienen la MISMA forma (press disassembled completo):
  1. `bl 0x60b88` checkReturnKey (pre-gate; !=0 → out; u428: es la
     comprobación de la tecla BACK, callers únicos 0x2310e/0x2320e);
  2. `ldrb [slot 0x7920c]` — gate de escala en 0x1ec180; si 0, salta
     directo al setter SIN escalar;
  3. escala: `x' = idiv(x * [0x1ec198], [0x1ec1a0])`,
     `y' = idiv(y * [0x1ec194], [0x1ec19c])` vía `blx 0x6e9b8`
     (__aeabi_idiv);
  4. setter: SOLO press pasa por `bl 0x22d60` getS1 (struct feedback
     0x1066d0, u424) y si !=0 llama `pressGameTouchEvent 0x22d74`;
     release y drag llaman su setter DIRECTO
     (`releaseGameTouchEvent 0x22dec` @0x231cc,
     `dragGameTouchEvent 0x22db8` @0x2324c);
  5. `bl 0x6c090` y dispatch: press→`gamePlayingPressTouch4iPad
     0x5092c` si !=0, si no `gamePlayingPressTouch 0x5053c` (r2=0);
     release→`gamePlayingReleaseTouch4iPad 0x50c84` /
     `gamePlayingReleaseTouch 0x50854`; drag→0x2325c con `r2=1`.
- Los pools de los tres handlers son idénticos (offsets negativos
  respecto a r4: −0xCA8/−0xCB0/−0xCC0/−0xCAC/−0xCB8 → los 5 slots
  gate/XM/XD/YM/YD): los TRES comparten el mismo cuarteto de escala.

### 6.4 Escritores de la escala

- **0x1b1f4** (único escritor de XM/YM/XD/YD/gate; caller único
  `bl@0x1c876` en el método C++ con vtable 0x1c81c, con r2=0):
  1. escribe arg0→XD(0x1ec1a0), arg0→SCREEN_W(0x1ec190), arg1→YD
     (0x1ec19c), arg1→SCREEN_H(0x1ec18c);
  2. rama arg2!=0: XM=arg0, YM=arg1, gate=0;
  3. rama principal: float compare contra 1.5 (0x6f520 conv, 0x6f764
     div?, 0x6f9ac cmp con 0x3FC00000=1.5f):
     - ratio > 1.5 (landscape): `XM = idiv(W*320, H)`, `YM = 320`
       (const 0xa0<<1);
     - si no (portrait): `XM = 480` (0xf0<<1),
       `YM = idiv(480*H, W)`;
  4. `gate = 1` (str r1=1 @0x1b2a0) y copias: 0x1ec190=XM,
     0x1ec18c=YM, mitades `asrs #1` → 0x1ec188, 0x1ec184.
- **0x6e1f0** (escritor de dims sin touch): arg1→0x1ec190, arg2→
  0x1ec18c, mitades→0x1ec188/0x1ec184; switch r3 (0/1/2) con log y
  `bl 0x6c7b0` (GL_Init). Callers: 0x395a4/0x395c0/0x39780 (función
  0x394e0 que también lee XD/YD) y 0x6e308/0x6e3bc.
- **ndkSurfaceChanged @0x1b338** (wrapper JNI, llamado desde
  w.onSurfaceChanged): log (`blx 0x1acc8`) + `bl GL_Init 0x6c7b0` +
  `bl 0x6cce8` (re-escalador que lee XD/XM/YD/YM vía los 4 slots).

### 6.5 Identidad del mapeo (deducción, marcada como tal)

Como XD=SCREEN_W y YD=SCREEN_H, la escala equivale a un espacio
virtual: landscape → altura fija 320 (x'=320·x/H, y'=320·y/H,
conserva aspecto); portrait → ancho fijo 480. El par de dispatch
`gamePlaying*Touch` vs `...4iPad` separa el flujo por dispositivo
(coherente con `isThisTouchPhone @0x691b4`, `setTouchPhone`,
`m_bTouchPhone @0x1d640c`). HIPÓTESIS abierta para la unidad de
verificación cruzada: qué rama exacta alimenta 0x1c81c (vtable) y si
0x6e1f0 es la ruta de los presets de dispositivo.

## §7 — Teclado ndkKey* (u428, oráculo tools/jni_u428_audit.py: 77 checks TODO CONFORME)

### 7.1 TECLADO FÍSICO MUERTO EN AMBOS LADOS

- **Java**: `w.a/b/c(VI)` (method ids 3857/3861/3863) hacen
  `iget` de la instancia Natives (field@0x0e94) + `invoke-virtual`
  ndkKeyPress/ndkKeyRelease/ndkKeyRepeat (ids 3630/3631/3632),
  bytecode `54 10 94 0e | 6e 20 <id> | 20 00 | 0e 00` — pero CERO
  callers Java de w.a/b/c(VI) en todo el dex.
- **Nativo**: los tres exports JNI son STUBS de 2 bytes (`bx lr`,
  dynsym st_size=2, 0x1b3de/0x1b3e0/0x1b3e2). NO existe JNI_OnLoad →
  imposible re-vincular por RegisterNatives.
- La función real de tecla 0x1b3e6 (sign-extend del código
  `lsls/asrs #0x18` + `bl 0x23288`, que es el input de TEXTO:
  tabla de chars + strchr + contador ≤6 + acumulador, `bl 0x4cf0c`)
  tiene CERO referencias literales → código muerto.
- Espejo exacto del caso vibración (u426): resto J2ME desconectado.

### 7.2 Cola de teclas J2ME: VIVA pero alimentada SOLO por touch

Structs (dynsym): `pressedKey` 0x1066ea (alias keyReleaseFlag),
`keyReleasedCount` 0x1066ec, `keyReleaseCode` 0x1066f0,
`keyCode` 0x1066f4, `bKey` 0x1066f8, `keyPressedCode` 0x1066fc,
`keyPressedCount` 0x106700. Slots GOT verificados: 0x79254→0x1066f8,
0x79258→0x1066f4, 0x7940c→0x106700, 0x79410→0x1066fc, 0x79414→0x1066eb,
0x79418→0x1066f0, 0x7943c→0x106701, 0x7936c→0x110f04, 0x79b00→0x1066ea,
0x793d0→0x106758.

**FEEDER** (instrucciones IDÉNTICAS en `gamePlayingPressTouch 0x5053c`
@0x50770-0x507a8 y `gamePlayingPressTouch4iPad 0x5092c`
@0x50ba0-0x50bd2):
1. `keyPressedCount++` (ldrb/adds#1/strb → *0x106700);
2. código de tecla → byte *0x1066eb (strb r0);
3. `2` → byte *0x106701 (strb);
4. `-5` (0xFFFFFFFB) → *keyPressedCode 0x1066fc (str dword);
5. `1` → *pressedKey 0x1066ea (strb).

**Vía release** (`gamePlayingReleaseTouch 0x50854` @0x508b6 y 4iPad
0x50c84 @0x50cf0): `1` → byte 0x1066eb, `-5` → *keyReleaseCode
0x1066f0, `8` → byte *0x110f04 (solo non-iPad @0x508de).

**Consumidor**: contenedor del game loop 0x22ec4 → `keyPressed2
0x22b20` (caller ÚNICO bl@0x22ec8): si *keyPressedCount != 0 (ldrb
via slot 0x7940c, patrón A) y *0x106758 == 2 (slot 0x793d0, estado
"en juego") → `bl gamePlayingKeyPressed 0x4f75c` con *keyPressedCode.
Dentro, `fieldKeyPressed 0x4f5b8` (caller único 0x4f760) consume
pressedKey (clear @0x4f65e) y despacha a 0x4ea18.

**keyReleased2 0x22b58: MUERTA** — 0 callers BL y 0 refs literales
(limpiaría pressedKey @0x22b80 y llamaría gamePlayingKeyReleased
0x47274; por tanto ese handler tampoco se alcanza vía teclado). Los
menús leen el estado con el par `bKey` (0x79254) + `keyCode`
(0x79258) en ~60 funciones *Key/*Touch.

### 7.3 Lectura arquitectónica (deducción marcada como tal)

El juego es un port J2ME→Android: conservó el modelo MIDlet
(keyPressed/keyReleased/gameAction) pero la entrada física de teclas
se cortó en la migración. Los botones en pantalla (touch, §6)
SINTETIZAN los eventos de tecla escribiendo en la misma cola; el
"teclado" del juego es hoy un bus de eventos touch→acción. El estado
compartido touch/tecla explica los cross-reads del §6 (los handlers
gamePlaying*Touch leen keyPressedCount/keyPressedCode en 0x50770/
0x50ba0 como ESCRITORES y en 0x50bfa/0x50d26 como LECTORES).

## §8 — Pipeline de render GL (u429, oráculo tools/jni_u429_audit.py: 136 checks TODO CONFORME)

### 8.1 El motor: familia GL_* sobre GLES1

- La dynsym exporta una API 2D propia de **40+ funciones `GL_*`**
  (GL_Init, GL_GraphicInit, GL_SetClip, GL_SetCurrentBuffer, GL_FontInit,
  GL_MakeTexture, GL_DrawTextureEX, GL_DrawSubImageEX, GL_DrawString,
  GL_CopyScreen, ...), implementada sobre **39 imports gl\*** de GLES1 más
  OES_framebuffer (glBindFramebufferOES y compañía). `glowShield` y
  `glowWeapon` son símbolos locales del juego, no imports.
- Nota técnica: el ADR de esta toolchain usa **PC sin alinear**
  (base = insn+4); con esa regla cuadran TODAS las cadenas
  ldr-literal + add rd,pc de ndkOpenGLInit y GL_SetClip (con la regla
  alineada estándar salen slots desalineados ±2). Los slots 0x791f4..
  0x79214 son .data crudo (words con vaddr .bss), sin relocs GLOB_DAT.

### 8.2 Frame: ndkOpenGLDraw 0x1b398 (34 B)

1. `glClear(0x4100)` — 0x4100 = GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT;
2. `glClearColor(0, 0, 0, 1.0f)` (alpha por `0xfe<<22` = 0x3F800000);
3. `bl 0x230d8` — UPDATE (caller único);
4. `bl 0x230e4` — RENDER (caller único).

**Update 0x230d8**: `bl 0x22d40` = contador de ticks
(`++*(u32*)(*(0x79250)=0x1ea100)`, wrap en 0xF4240 = 1.000.000) y
`bl 0x22d0c` = dispatcher de lógica: 4 calls fijas (0x6b7d4, 0x58ad0,
0x60cbc, 0x67930) y switch sobre el estado del juego
(`*(0x793d0)=0x106758`, el mismo global de u428): estado 2 → `bl 0x55718`,
estado 3 → `bl 0x22b90`.

**Render 0x230e4**: `bl 0x22ec4` (dispatcher de dibujo, caller único;
también llama a keyPressed2 0x22b20 de u428 y despacha por estado 1..4 vía
slot 0x793d0: 0x6e990, 0x55f80, 0x22a00, 0x420b8, 0x40ccc, y 0x67a04
siempre) y, si `**(0x79450)=0x10fedc` (byte flag en .bss) != 0 →
`bl 0x5b898` (dibujo condicionado: recorre una tabla de stride 0xA con
ldrh +2; es el caller único del flag).

### 8.3 Init: ndkOpenGLInit 0x1b2f0 (72 B)

Lee 4 globals vía slots .data (pools 0x1b328/0x1b32c/0x1b330/0x1b334,
lits 0x5def8/0x5def8/0x5defe/0x5def0, base ADR = insn+4):
XD (0x791f4), SCREEN_W (0x791f8), SCREEN_H (0x79200), YD (0x791fc). Luego:
1. `bl GL_Init(SCREEN_W, SCREEN_H, XD, YD)` @0x1b312;
2. `bl GL_SetClip(0, 0, SCREEN_W, SCREEN_H)` @0x1b31e (clip a pantalla
   completa, args 0/0 con `movs r0,#0` + `adds r1,r0`);
3. `bl 0x23098` @0x1b322: re-init — `GL_Init(...)` de nuevo + `bl GL_FontInit
   0x6c2b8` (caller único) + `bl 0x22934`.

### 8.4 GL_Init 0x6c7b0 (112 B)

`glMatrixMode(0x1701 GL_PROJECTION)` + `glLoadIdentity()` +
`glOrthof(0, w, 0, h, -1.0f, 1.0f)` — near en word de pool 0x6c814 =
0xBF800000 (-1.0f), far por `0xfe<<22` — + `glViewport(0, 0, vw, vh)` +
`glMatrixMode(0x1700 GL_MODELVIEW)` + `glLoadIdentity()` +
`glBlendFunc(0x302 GL_SRC_ALPHA, 0x303 GL_ONE_MINUS_SRC_ALPHA)`
(words 0x6c818/0x6c81c). 8 callers: 0x1b312 (ndkOpenGLInit), 0x1b36e
(ndkSurfaceChanged), 0x230ba, 0x39790, 0x398f0, 0x39a06, 0x6c870
(GL_GraphicInit), 0x6e252 (GL_SetCurrentBuffer).

### 8.5 GL_SetClip 0x6cce8 (184 B) — el "re-escalador" de §6.4, ahora con nombre

Conversión del rect de clip de coords virtuales a píxeles de pantalla:
4 divisiones por `__aeabi_idiv 0x6e9b8` (@0x6cd08/0x6cd24/0x6cd32/0x6cd40)
con los slots XD 0x791f4 / XM 0x79204 / YD 0x791fc / YM 0x79208
(base r4 = 0x79eb4, lits -0xCC0/-0xCB0/-0xCB8/-0xCAC):
`x' = x·XD/XM`, `y' = y·YD/YM`, `w' = w·XD/XM`, `h' = h·YD/YM`.
Después `glEnable(0xC11 GL_SCISSOR_TEST)` + `glScissor(x', y', w', h')`;
si el rect cubre SCREEN_W (slot 0x791f8, lit -0xCBC) y SCREEN_H (slot
0x79200, lit -0xCB4) completos → `glDisable(GL_SCISSOR_TEST)`.
8 callers: 0x1b31e (ndkOpenGLInit), 0x1b37a (ndkSurfaceChanged), 0x1d584,
0x1d5b8, 0x2e274, 0x2e9aa, 0x2eb72, 0x2f2dc.

### 8.6 GL_SetCurrentBuffer 0x6e1f0 (144 B) — el "escritor dims" de §6.4

`arg1 → SCREEN_W (slot 0x791f8)`, `arg2 → SCREEN_H (slot 0x79200)`
(str @0x6e1fe/0x6e206), mitades `asrs #1` (@0x6e204/0x6e20a) →
W/2 (0x79210) y H/2 (0x79214). Switch sobre arg0 (0/1/2):
modo 0 → `glBindFramebufferOES(GL_FRAMEBUFFER_OES=0x8D40, 0)` + GL_Init;
modos 1/2 → bind del FBO en slots 0x79e90 → 0x1ec174 (modo 1) /
0x79e88 → 0x1ec17c (modo 2) + GL_Init. 5 callers (coincide con §6.4):
0x395a4, 0x395c0, 0x39780, 0x6e308, 0x6e3bc. Es el conmutador de
framebuffer/dimensión (pantalla vs FBO offscreen).

### 8.7 GL_GraphicInit 0x6c820 (136 B)

Base 0x79eb4 (lit 0x6c878 = 0xd688). Inicializa 7 slots 0x79E68..0x79E80:
6 a 0 y 0x79E74 a 1.0f (`0xfe<<22`); llama `GL_Init` @0x6c870 con 4 args
de los slots 0x79DF4/0x79DF8/0x79DFC/0x79E00.

### 8.8 Lado Java y corrección honesta de nombres

- Ids de método: Natives.ndkOpenGLDraw = 3633, ndkOpenGLInit = 3634,
  ndkSurfaceChanged = 3638. `w` (Renderer de GLSurfaceView):
  onSurfaceCreated → ndkOpenGLInit, onDrawFrame → ndkOpenGLDraw,
  onSurfaceChanged → ndkSurfaceChanged (ya trazado en §6.2/u427, re-verificado).
- **Corrección honesta**: u427 describió 0x6cce8 como "re-escalador" y
  0x6e1f0 como "escritor de dims sin touch" sin nombre; u429 los identifica
  por dynsym: son **GL_SetClip** y **GL_SetCurrentBuffer**. Las direcciones,
  slots y semántica de §6.4 siguen siendo correctas; les faltaba el nombre.
  La "HIPÓTESIS abierta" de §6.5 sobre quién alimenta el escritor queda
  parcialmente resuelta: GL_SetCurrentBuffer escribe dims (5 callers) y
  ndkSurfaceChanged va por GL_Init+GL_SetClip directamente.

## §9 — Texturas y primitivas (u430, oráculo tools/jni_u430_audit.py: 86 checks TODO CONFORME)

### 9.1 Struct de textura (0x1C bytes, malloc en GL_MakeTexture)

| offset | campo | getter dynsym |
|---|---|---|
| +0x00 | dato interno | — |
| +0x04 | texW (potencia de 2) | GL_GetTextureWidth 0x6cca3 (`ldr r0,[r0,#4]`) |
| +0x08 | texH | GL_GetTextureHeight 0x6cca7 (`[r0,#8]`) |
| +0x0C | uStep = 1/texW (float) | — |
| +0x10 | vStep = 1/texH (float) | — |
| +0x14 | imgW original | GL_GetImageWidth 0x6cc9b (`[r0,#0x14]`) |
| +0x18 | imgH original | GL_GetImageHeight 0x6cc9f (`[r0,#0x18]`) |

### 9.2 GL_MakeTexture 0x6c8a9 (472 B)

`AndroidBitmap_getInfo` (blx 0x1ae00 @0x6c8ba) + `lockPixels`
(0x1ae0c @0x6c8d4); buffer w·h·4 (`lsls #2` @0x6c90a) + malloc/memcpy
por filas (flip vertical); malloc struct 0x1C @0x6c956; escribe +0x14
imgW, +0x18 imgH, +4 texW, +8 texH (encodings 0x6143/0x6181/0x6045/
0x6086) y +0xC/+0x10 los UV steps (str r0,[r4,#0xC] = 0x60E0 @0x6c982,
str r0,[r2,#0x10] = 0x6120 @0x6c99c, valores 1/texW y 1/texH vía thunks
soft-float 0x6f520/0x6f518/0x6f764). Después:
- `glGenTextures(1)` @0x6c9a0, `glBindTexture(GL_TEXTURE_2D=0xDE1)` @0x6c9a8;
- `glTexParameterf` ×4 (@0x6c9b4/0x6c9be/0x6c9c8/0x6c9d2): MAG =
  GL_LINEAR (9729.0f, pool 0x46180400 @0x6ca50; el 0x2800 se sintetiza
  `0xa0<<6` @0x6c9ac/0x6c9b0), MIN = GL_NEAREST (9728.0f,
  0x46180000 @0x6ca58), WRAP_S/T = GL_CLAMP_TO_EDGE (33071.0f,
  0x47012F00 @0x6ca60);
- `glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE 8448.0f)`
  (0x46040000 @0x6ca68) @0x6c9e0;
- switch del formato del bitmap (`[sp+0x50]`, cmp #4/#8/#1): RGB_565 →
  GL_RGB 0x1907 + GL_UNSIGNED_SHORT_5_6_5 0x8363; 8 → 0x1906; default →
  GL_RGBA 0x1908 + GL_UNSIGNED_BYTE 0x1401;
- `glTexImage2D` @0x6ca18, `AndroidBitmap_unlockPixels` @0x6ca22, `free` @0x6ca2e.

GL_CreateTexture 0x6ca81 = `bl 0x1b490` + `bl GL_MakeTexture`.

### 9.3 Cadena de dibujo

- **GL_DrawImage 0x6dba9**: lee imgW (0x6cc9a) e imgH (0x6cc9e) del
  struct y llama `GL_DrawSubImage(0, 0, imgW, imgH, ...)` @0x6dbd8
  (src 0,0: `movs r2,#0` 0x2200 + `str r2,[sp,#8]` 0x9201).
- **GL_DrawSubImage 0x6da81**: base 0x79eb4 (lit 0xc40a @0x6db80); lee
  el clip global vía slot 0x79200 (SCREEN_H, target 0x1ec18c, lit
  -0xCB4) y ajusta el rect; `bl 0x6ccaa GL_GetFlipType` (switch de 8
  casos de flip/rotación).
- **GL_DrawSubImageEX 0x6dd01**: escala float (thunks 0x6f520/0x6f5cc/
  0x6f9c0) y es el ÚNICO caller de GL_DrawTextureEX (bl @0x6ddd4).
- **GL_DrawTextureEX 0x6d289 (1760 B)**: el workhorse — 8
  glActiveTexture, 47 glTexEnvi, 4 glTexEnvfv, 3 glRotatef, 8
  glTranslatef, glColor4f ×2; arma el quad con `glVertexPointer(2,
  GL_FLOAT, 0, sp+0x70)` @0x6d34a + `glTexCoordPointer(2, GL_FLOAT, 0,
  sp+0x50)` @0x6d358 (UV = px·uStep/vStep del struct) y
  `glDrawArrays(GL_TRIANGLE_STRIP=0x5, 0, 4)` @0x6d8d0
  (r0=5: 0x2005, count 4: 0x2204).

### 9.4 Primitivas inmediatas (color plano, sin textura)

Patrón común: `glEnable(...)` + `glColor4f` + `glEnableClientState`
(GL_VERTEX_ARRAY) + `glVertexPointer(2, GL_FLOAT=0x1406, 0, ...)` +
`glDrawArrays` + disables:
- **GL_DrawRect 0x6cf95**: `glDrawArrays(GL_LINE_LOOP=0x2, 0, 4)`
  @0x6d04a (0x2002/0x2204).
- **GL_FillRect 0x6d085**: `glDrawArrays(GL_TRIANGLE_STRIP=0x5, 0, 4)`
  @0x6d140 (0x2005/0x2204).
- **GL_DrawLine 0x6cee9**: `glDrawArrays(GL_LINES=0x1, 0, 2)` @0x6cf5a
  (0x2001/0x2202).

### 9.5 Lectura (deducción, marcada como tal)

Todo el juego se dibuja con UN solo primitivo (quad TRIANGLE_STRIP con
UV del struct) + 3 primitivas de color; el escalado virtual→pantalla de
§6/§8 (XM/XD, YM/YD) se aplica aguas arriba (GL_SetClip) y en los
calculadores de coordenadas de cada caller, no en DrawTextureEX.

## §10 — Fuente y texto (u431, oráculo tools/jni_u431_audit.py: 51 checks TODO CONFORME)

### 10.1 Registro de fuentes

- **GL_FontInit 0x6c2b9**: memset global vía slot **0x79E5C** (base de
  registros de fuente) a 0 por 0x2030 bytes (8240 = 4 × 2060); loop de
  4 fuentes con **stride 2060 = 0x80C** (`((f·257)<<1 + f)<<2`),
  registro = base + 2060·f + 0xC, `strcpy` del nombre desde una tabla
  PC-rel (lit 0xb1ef @0x6c31c) y `bl 0x6c298 GL_SetFontInfo(f, ...)`;
  al final `bl 0x6c278 GL_SetFontType(1)` (fuente por defecto = 1).
- **GL_GetFontName 0x6c321**: nombre = `*(slot 0x79E64) + (*(record+4) << 4)`
  (offset de nombre en blob, factor 16).
- **GL_GetFontSize 0x6c349** / GetFontType 0x6c289 / setters 0x6c279/
  0x6c299: getters/setters triviales sobre el record/slot.
- **GL_SetScale 0x6ce89 / GL_GetScale 0x6ce99**: global float compartido
  vía slot **0x79E78** (ambos resuelven al mismo slot).

### 10.2 GL_DrawString 0x6c415 — texto como textura cacheada

1. `bl 0x6c288 GL_GetFontType` @0x6c420 (índice de fuente);
2. `bl 0x1cc74` @0x6c428 (conversión del string Java → char*);
3. record = base(0x79E5C) + 2060·f + 0xC; `strcmp` del nombre del font
   contra el nombre cacheado @0x6c44e;
4. si difiere: `strcpy` + `bl 0x6cc84 GL_DestroyTexture` @0x6c466 +
   `bl 0x6cb58 GL_CreateTextTexture` @0x6c47c — **cada string se
   rasteriza a UNA textura y se cachea por nombre de fuente**;
5. el ancho de la textura usa el truco `(v==1)` (rsbs/adcs @0x6c470-
   0x6c472, el mismo patrón que BRAVO confirmó en u423) sobre el byte
   leído de **slot 0x7920C — el gate de escala touch 0x1ec180 de §6**:
   el tamaño de la textura de texto depende del gate de escala;
6. `bl 0x6ce88 GL_SetScale(0x3F000000 = 0.5f)` @0x6c4a4 (los glifos se
   dibujan a media escala);
7. rama escala!=0: `bl 0x6dd00 GL_DrawSubImageEX` @0x6c4c4; rama else:
   `bl 0x6da80 GL_DrawSubImage` con flip=1 @0x6c4e2.

GL_DrawMultiString 0x6c4f5 (232 B) = variante multilinea del mismo
patrón; GL_DrawDataString 0x6c5dd / GL_DrawDataMultiString 0x6c6b5 =
variantes sobre datos pre-rasterizados.

### 10.3 Medición

- **GL_GetStringWidth 0x6c365**: `bl 0x6c348 GL_GetFontSize` + helper
  0x1b8d8 (r2=0) / 0x1bc2c (r2!=0).
- GL_GetSubStringWidth 0x6c385, GL_GetStringDimensions 0x6c3dd,
  GL_GetMultilineStringLineCount 0x6c3f9 / Height 0x6c3df: medición
  sobre las métricas de fuente.

### 10.4 Lectura (deducción, marcada como tal)

El texto del juego es "bitmap-font render to texture, cached": la
primera vez que una (fuente, string) se dibuja se rasteriza a textura y
las siguientes se blit-tean. El acople con el gate touch (punto 5)
sugiere que el ancho de atlas se duplica cuando la escala touch está
activa (layouts 1.5-ratio), para no re-rasterizar al cambiar orientación.

## §11 — Audio nativo: soundSetting / volumen (u432, oráculo tools/jni_u432_audit.py: 88 checks TODO CONFORME)

### 11.1 Globals (.bss, vía slots GOT sobre base 0x79EB4)

| rol | slot GOT | global .bss |
|---|---|---|
| nivel actual (contador) | 0x799D0 | 0x11c408 (int) |
| flag sonido ON/OFF | 0x799D4 | 0x11c418 (byte) |
| volumen efectivo | 0x79C08 | 0x11c414 (int) |
| selector de divisor | 0x79C0C | 0x11c404 (byte) |
| divisor B | 0x79C1C | 0x11c410 (int) |
| divisor A / máx niveles | 0x79C20 | 0x11c40c (int) |
| byte mute | 0x79698 | 0x11c3fa (byte) |
| int -1 si mudo | 0x79C10 | 0x11c400 (int) |

### 11.2 soundSetting 0x58949 (dynsym, 128 bytes)

Aplica el nivel actual al volumen efectivo:

- `nivel = *0x11c408`, `flag = *0x11c418`, `vol = *0x11c414`.
- **nivel > 0**: flag = 1; elige divisor según byte selector
  (`*0x11c404 != 0` → `[0x11c410]`, si no → `[0x11c40c]`);
  `vol = min(nivel * (100 / __aeabi_idiv(100, div)), 100)`
  (blx 0x6e9b8 = `__aeabi_idiv`/`__divsi3`, muls @0x5897e, clamp
  cmp #100 @0x58982).
- **nivel ≤ 0**: flag = 0, byte mute `*0x11c3fa` = 0, int `*0x11c400`
  = −1 (truco movs 1 + rsbs 0x4249), vol = 0.

HIPÓTESIS marcada: si `[0x11c40c]` es el número de niveles (p.ej. 5),
`vol = nivel·(100/niveles)` → 20/40/60/80/100 con clamp; el selector
0x11c404 cambiaría de escala (divisor B 0x11c410).

### 11.3 volumeDown 0x589c9 / volumeUp 0x589f5 (dynsym, 44 bytes c/u)

- **volumeDown**: `(*0x11c408) -= 1`; si queda < 0 se restaura con
  `*(*(0x79C20))` (= máx de niveles); luego `bl soundSetting` @0x589e4.
- **volumeUp**: `(*0x11c408) += 1`; si supera `*(*(0x79C20))` vuelve a
  0; luego `bl soundSetting` @0x58a12.
- Slot 0x79C20 es COMPARTIDO: el mismo global 0x11c40c que hace de
  divisor A en soundSetting hace de máx de niveles aquí (consistente
  con la HIPÓTESIS de 11.2).

### 11.4 Helper local de presets 0x4f0a0 (sin dynsym)

- `switch(nivel - 1)` con límite `cmp #4, bhi`: nivel válido 1..5.
- Dispatch por **tabla de BYTES** `{0b,09,07,05,03}` @0x4f0b2 vía el
  veneer libgcc **`__gnu_thumb1_case_uqi` 0x6e990** (bl F01F/FC6F
  @0x4f0ae; el veneer hace `ldrb` + `lsls #1` + `add lr, r1`).
- Casos escriben `strh {70,55,40,25,10}` (0x46/0x37/0x28/0x19/0xa,
  nivel 1→70 … 5→10) a `*(slot 0x7933C)` = **.bss 0x106744**
  (volumen en 16 bits, fuera de PT_LOAD filesz = .bss).
- Nota B5 BRAVO: su "jt 0x6e990 idx v-1, strh 10/25/40/55/70" es este
  switch (tabla de bytes + veneer), no una llamada.

### 11.5 Caller init 0x4f0d4+ (carga de settings)

Secuencia: malloc(0x100) @0x4f0ec → memset(., ., 0x64) → guarda dos
punteros → bl 0x6c220 @0x4f10a → bl 0x49a94 @0x4f10e → bl 0x49c38
@0x4f118 → **bl soundSetting @0x4f122** → bl 0x49a2c @0x4f126 →
bl 0x49a2c @0x4f130. soundSetting se aplica al restaurar settings.

### 11.6 Pendiente

`play` 0x58a21 (dynsym, 116 bytes, head: lee byte vía slot 0x79348)
queda para la unidad siguiente, junto con el resto de la familia de
audio.

## §12 — Familia play: play/startSound/runSound/stop/play2 (u433, oráculo tools/jni_u433_audit.py: 157 checks TODO CONFORME)

### 12.1 Globals nuevos (.bss, slots GOT base 0x79EB4)

| rol | slot GOT | global |
|---|---|---|
| gate A (permiso tabla=1) | 0x79348 | 0x10673d (byte) |
| gate B (permiso tabla=0) | 0x79344 | 0x10673e (byte) |
| tabla de clase por id | 0x79C24 | **0xd8d37 (en archivo)**: ids 0..12 = 0, 13+ = 1 |
| comando pendiente | 0x79C10 | 0x11c400 (int, −1 = libre) |
| estado comando | 0x79C14 | 0x11c3f9 (byte; 0xa = nuevo) |
| copia de estado | 0x79C18 | 0x11c3f8 (byte) |
| flag de play() | 0x79698 | 0x11c3fa (byte) |
| gate comando válido | 0x79C28 | 0x11c3e8 (byte) |
| id actual | 0x79A14 | 0x11c3fc (int) |
| loop del backend | 0x79A10 | 0x11c41c (int) |
| id backend actual | — | *(0x79E58) = 0x1ea138 (int) |

### 12.2 play(id, flag) 0x58a21

Doble gate con la tabla 0xd8d37 (byte con signo, indexada por id):

- gate A `*0x10673d == 0` y `tabla[id] == 1` → return (no suena).
- gate B `*0x10673e == 0` y `tabla[id] == 0` → return.

HIPÓTESIS marcada: tabla 0..12 = un tipo (música), 13+ = otro (sfx);
gate A habilita una clase y gate B la otra. Luego encola:
`*0x11c400 = id`, `*0x11c3fa = flag`, y marca estado `*0x11c3f9 = 0xa`
(si el estado previo ya era 0xa NO re-encola; si era otro valor,
re-encola antes de marcar).

### 12.3 startSound(id, loop) 0x58a95 y backend

- **0x6c0da = predicado `id > 12`** (cmp #0xc): separa las dos clases
  de la tabla 0xd8d37.
- id > 12 → wrapper **0x6c0e6 → 0x1c62c(id, loop≠0)**.
- id ≤ 12 → `bl 0x1c4e0` (si != 0, sale) → wrapper **0x6c0f6 →
  0x1c408()**, **0x6c134(id)** = 0x6c114 (escribe id en *(0x79E58) →
  .bss 0x1ea138) + **0x1c398(id)**, y **0x6c0fe(loop≠0) → 0x1c470**.
  El bool se hace con el truco subs/sbcs (0x1E45/0x41A8 y
  0x1E4D/0x41A9).
- Los 0x1c3xx–0x1c6xx son el mixer real (unidad futura).

### 12.4 runSound 0x58ad1 — consumidor del comando

Si `*0x11c3e8 != 0` y `*0x11c400 >= 0`:

- `bl startSound(*0x11c400, *0x11c3fa)` @0x58af0.
- guarda id en `*0x11c3fc`, copia estado `0x11c3f9 → 0x11c3f8`.
- loop del backend: truco `subs/sbcs/rsbs/orr` (0x1E53/0x419A/0x4252/
  0x2301/0x431A) → `*0x11c41c = (*0x11c3fa == 0) ? −1 : 1`
  (−1 = repetir infinito, 1 = una vez; HIPÓTESIS).
- consume: `*0x11c400 = −1`, `*0x11c3e8 = 0`.

### 12.5 stop 0x58b49

`bl 0x6c0ee → 0x1c69c()` (backend stop) y limpia `*0x11c3e8` si != 0.

### 12.6 play2 0x58b65 — revisor periódico (280 bytes)

- Gates de contexto: contador `*0x11c41c` (>0x14), estado de juego
  `*(*0x793D0 → 0x106758) == 2` (mismo global de §8 dispatcher),
  byte `*0x110f01` ∈ {1,2}, bytes `*0x110953`/`*0x110952`, y tabla de
  halfwords `*(0x79A00 → 0x110954)[*0x110870]` con valores 0x6a/0x6b/
  0x6e como excepciones que saltan el bloque.
- **Auto-play**: structs de stride **0x24** en base `*(0x79508) →
  0xbe2d6` (en archivo), índice short en `*(0x79324 → 0x110efe)`,
  campo short +0x12 del struct = id; si != −1 →
  `bl play(id, 1)` @0x58c10 y marca `*0x11c3e8 = 1`.
- **Silencio**: si `*0x11c400 != −1` y nivel `*0x11c408 == 0` →
  `bl stop` @0x58c30 y marca `*0x11c3e8 = 1`.
- Deducción marcada: play2 es el ticker que re-encola el sonido de
  fondo según contexto y corta todo cuando el nivel de volumen es 0.

## §13 — Puente JNI de audio: 0x1c398-0x1c6c0 → Java (u434, oráculo tools/jni_u434_audit.py: 97 checks TODO CONFORME)

### 13.1 El "mixer" no es nativo

Los 8 wrappers 0x1c3xx-0x1c6xx que §12 llamaba backend son **llamadas
JNI a métodos estáticos de `com.oddyarts.AurumBladeEXNative.Natives`**.
El audio (BGM y efectos) lo reproduce Java (MediaPlayer/SoundPool en
el dex); el nativo solo decide cuándo.

Patrón común verificado byte-crudo:

- slot JavaVM* (GOT) 0x1062d8, jclass en *(0x1062dc).
- slot JNIEnv* 0x791ec → .bss 0x202620; slot jmethodID 0x791f0 →
  .bss 0x202624.
- `AttachCurrentThread` vía [vtbl JavaVM+0x10] (idx 4), args
  (&env, NULL).
- `GetStaticMethodID` vía [env+0x1C4] (idx 113; enc: movs r7,#0xe2 +
  lsls r7,#1).
- `CallStaticVoidMethod` vía [env+0x234] (idx 141; enc: movs r3,#0x8d
  + lsls r3,#2). isPlayingBGM devuelve el jboolean (idx CallStatic…-
  variante booleana implícita por retorno).

### 13.2 Mapa wrapper → método Java (strings 0x74857-0x748e7)

| wrapper | firma ASM | método Java |
|---|---|---|
| 0x1c398(id) | (I) | `loadBGMResource(I)V` |
| 0x1c408() | () | `releaseBGMResource()V` |
| 0x1c470(bool) | (Z) | `startBGMSound(Z)V` |
| 0x1c4e0() | () → ret | `isPlayingBGM()Z` |
| 0x1c554() | () | `stopBGMSound()V` |
| 0x1c5bc(id) | (I) | `loadEffectSound(I)V` |
| 0x1c62c(id, .) | (I) | `playEffectSound(I)V` |
| 0x1c69c() | () | `stopAllEffectSound()V` |

Además en la misma tabla de strings: `checkNetworkStatus()I`,
`setSecurityKey(Ljava/lang/String;)V` (con clave pública RSA embebida
@0x7492f), getResourceData/getResourceSize/saveData/loadData/
removeData/getFileSize (la familia que §u423 usó para opciones).

### 13.3 Verificación dex

`extracted/classes.dex` contiene la clase `Natives` con los 10 métodos
puente, todos estáticos y con shorty exacto (VI/V/VZ/Z/VI/VI/V/I/VL).
La clase se busca con FindClass sobre la string
`com/oddyarts/AurumBladeEXNative/Natives` (0x74ab8, y mensaje de error
"Unable to find class: …" 0x74ae0).

### 13.4 Consecuencias para el mapa de audio

- ids 0..12 = pistas BGM (loadBGMResource(i) + startBGMSound(loop)).
- ids 13..31 = efectos (loadEffectSound(i) en el loop 0x6c144,
  playEffectSound(id) en runSound vía startSound id>12).
- El flag de loop de runSound (−1/1) entra como booleano Z a
  startBGMSound; los efectos se lanzan sin loop.
- Pendiente: lado Java real (cuerpos de los métodos en el dex) y
  productores nativos de play() por estado de juego.

## §14 — Cableado del pump de audio y censo de productores (u435, oráculo tools/jni_u435_audit.py: 24 checks TODO CONFORME)

### 14.1 Decodificador bl/blx halfword-crudo correcto

El censo usa decodificación completa de bl Thumb-2: S (bit 10 del
prefijo), J1/J2 (bits 13/11 del sufijo) → I1 = ¬(J1⊕S), I2 = ¬(J2⊕S),
offset de 25 bits con signo. Una versión previa sin J-bits daba
subcuentas (perdía 0x589e4/0x58a12). Los bls de 4 bytes del vecino
también quedan cubiertos por el barrido por halfwords.

### 14.2 Censo de llamadas en .text 0x1000-0x77a9c

| destino | n | sitios |
|---|---|---|
| play 0x58a20 | 132 | repartidos por toda la lógica de juego |
| play2 0x58b64 | 1 | 0x22f66 (dispatcher render) |
| stop 0x58b48 | 13 | 0x25674, 0x4a94a, cluster settings 0x4f5fe/0x4f66e/0x4f6b0/0x4f932/0x4f982/0x4f9c0/0x4fe4e/0x4fe9e/0x4fedc, 0x568a0, + 0x58c30 (interno de play2) |
| soundSetting 0x58948 | 3 | 0x4f122 (init), 0x589e4 (volumeDown), 0x58a12 (volumeUp) |
| runSound 0x58ad0 | 1 | 0x22d12 (tick) |
| startSound 0x58a94 | 1 | 0x58af0 (runSound) |

Única cadena de ejecución de audio: play() encola → tick consume con
runSound → startSound → wrapper JNI → Java. play2 re-encola/silencia
en el ciclo de render.

### 14.3 runSound en el tick 0x22d0c

`push {r3,lr}` (0xB508) → bl 0x6b7d4 → **bl runSound @0x22d12** →
bl 0x60cbc → bl 0x67930 → switch de estado `*(slot 0x793D0)`
(lit 0x566ac, base ADR insn+4): `==2 → bl 0x55718`, `==3 → bl 0x22b90`
(mismo dispatcher identificado en §8). El pump de audio corre ANTES de
la actualización de estado, cada tick.

### 14.4 play2 en el render

Cola de una función del bloque del dispatcher de render (§8):
bl 0x22e6c @0x22f5e → bl 0x22e50 @0x22f62 → **bl play2 @0x22f66** →
`pop {r4,pc}` (0xBD10). Deducción marcada: play2 se ejecuta por frame
(revisor de contexto/silencio).

## 15. Opciones de audio: defaults, carga y persistencia (gates A/B)

### 15.1 Slots de opciones (sobre base GOT 0x79EB4)

| slot | papel |
|---|---|
| 0x79338 | opción audio 1 (mute general, default strb 0) |
| 0x7933C | volumen efectivo (strh), mismo slot del preset §11.4 |
| 0x79340 | opción audio 2 (default strb 1) |
| 0x79344 | **gate B música** (default strb 1) |
| 0x79348 | **gate A sfx** (default strb 1) |
| 0x7934C | opción (default strb 0) |
| 0x79350 | opción (default strb 0) |
| 0x79354 | opción (default strb 1) |
| 0x79358 | opción (default strb 3) |
| 0x799D8 | opción extra (init 0x4F174; persistencia 0x49998) |
| 0x793C8 | lit 0xFFFFF514 en init (sin default/persistencia hallada) |

Gates A/B alimentan play() de §12; el silencio por nivel==0 de §12.3 es
independiente.

### 15.2 Reset a defaults 0x225f0+

Pares (la, lita, lit, slot, strb, off): strb Thumb al slot vía `ldr rX,[pc,lit]`;
off es el offset del strb respecto a la (la variable, el strh de 0x7933C va
aparte en 0x225FC):

| la | lita | lit | slot | strb | off |
|---|---|---|---|---|---|
| 0x225F0 | 0x227A0 | 0xFFFFF484 | 0x79338 | 0x7011 | 4 |
| 0x225F6 | 0x227A4 | 0xFFFFF488 | 0x7933C | strh 0xa (movs r1,#0xa @0x225F8) + strh 0x8011 @0x225FC | — |
| 0x225FE | 0x227A8 | 0xFFFFF48C | 0x79340 | 0x7013 | 8 |
| 0x22608 | 0x227AC | 0xFFFFF490 | 0x79344 | 0x7013 | 4 |
| 0x2260E | 0x227B0 | 0xFFFFF494 | 0x79348 | 0x7013 | 4 |
| 0x22614 | 0x227B4 | 0xFFFFF498 | 0x7934C | 0x7010 | 4 |
| 0x2261A | 0x227B8 | 0xFFFFF49C | 0x79350 | 0x7010 | 4 |
| 0x22620 | 0x227BC | 0xFFFFF4A0 | 0x79354 | 0x7013 | 4 |
| 0x22626 | 0x227C0 | 0xFFFFF4A4 | 0x79358 | 0x7018 | 4 |

Defaults: mute=0, volumen=10 (máximo, cuadra con §11.3), 0x79340=1,
B=1, A=1, 0x7934C=0, 0x79350=0, 0x79354=1, 0x79358=3.

### 15.3 Init carga opciones desde storage 0x4F142+

Intercalado `bl 0x49a2c` (getter int) / `bl 0x49c38` (getter byte), cada
uno con `ldr r3,[r4,r3]` (0x58E3) y strb al slot:

| la | getter | lita | lit | slot |
|---|---|---|---|---|
| 0x4F142 | 0x49A2C | 0x4F146 | 0xFFFFF48C | 0x79340 |
| 0x4F14C | 0x49C38 | 0x4F150 | 0xFFFFF490 | 0x79344 (B) |
| 0x4F156 | 0x49C38 | 0x4F15A | 0xFFFFF494 | 0x79348 (A) |
| 0x4F160 | 0x49C38 | 0x4F164 | 0xFFFFF498 | 0x7934C |
| 0x4F16A | 0x49A2C | 0x4F16E | 0xFFFFF49C | 0x79350 |
| 0x4F174 | 0x49C38 | 0x4F178 | 0xFFFFFB24 | 0x799D8 |
| 0x4F17E | 0x49C38 | 0x4F182 | 0xFFFFF4A0 | 0x79354 |

+ bl 0x1d32c @0x4f18c. Mute 0x79338 y volumen 0x7933C no se recargan
aquí (solo reset §15.2 y volumen por soundSetting §11).

### 15.4 Persistencia 0x49950+

`ldrsb` (0x5618) para int / `ldr r3` 0x58E3 + `ldrb` (0x7818) para byte →
`bl 0x49404` (set int) / `bl 0x498EC` (set byte):

| la | setter | ldrb | lita | lit | slot |
|---|---|---|---|---|---|
| 0x49958 | 0x49404 | 0x49950 | 0x499FC | 0xFFFFF484 | 0x79338 |
| 0x49964 | 0x49404 | 0x4995C | 0x49A00 | 0xFFFFF48C | 0x79340 |
| 0x4996E | 0x498EC | 0x49968 | 0x49A04 | 0xFFFFF490 | 0x79344 (B) |
| 0x49978 | 0x498EC | 0x49972 | 0x49A08 | 0xFFFFF494 | 0x79348 (A) |
| 0x49982 | 0x498EC | 0x4997C | 0x49A0C | 0xFFFFF498 | 0x7934C |
| 0x4998E | 0x49404 | 0x49986 | 0x49A10 | 0xFFFFF49C | 0x79350 |
| 0x49998 | 0x498EC | 0x49992 | 0x49A14 | 0xFFFFFB24 | 0x799D8 |

Oráculo tools/jni_u436_audit.py: 98 checks, TODO CONFORME.

## 16. Capa de serialización de opciones: primitivas de stream y saveData

### 16.1 Corrección honesta sobre §15.3/§15.4

En u436 se describieron 0x49A2C/0x49C38 como "getters de storage" y
0x49404/0x498EC como "setters". La lectura cruda de u437 muestra que son
**primitivas de un stream serializado** (fetch/emit con cursor global),
no acceso a almacenamiento. El bloque 0x4F142+ es un **deserializador**
(carga del registro) y 0x49950+ forma parte del **serializador**
0x49914. La persistencia real cruza a Java vía Natives.saveData/loadData.
Los datos byte-crudo de §15 siguen válidos; cambia la semántica, no los
bytes. (0x49C38 queda pendiente de re-etiquetar; probablemente fetch
con validación.)

### 16.2 Primitivas de stream (encoding verificado)

| func | papel | halfwords clave |
|---|---|---|
| 0x49A2C | fetch_sbyte: ldrb r0,[buf,cursor]; cursor++; sext | 0x5C50, 0x3101, 0x0600/0x1600, 0x4770 |
| 0x49A50 | fetch_s16: 2 bytes LE + sext | 0x1888, 0x7840, 0x5C89, 0x0200, 0x4308, 0x601A |
| 0x49470 | emit_i32: 4 bytes LE (asrs 8/16/24 + strb) | 0x5460, 0x1204/0x704C, 0x1404/0x708C |
| 0x49404 | emit_byte: strb r0,[buf,cursor]; cursor++ | 0x5488, 0x3201/0x601A, 0x4770 |
| 0x498EC | emit_bool: normaliza a 0/1 y emite | 0x2801, 0xD000, 0x2000, 0x5488 |

### 16.3 Estado del stream (ptr-ptr, slots sobre base 0x79EB4)

- **buffer**: slot 0x7945C (puntero-a-puntero del buffer de bytes).
- **cursor**: slot 0x79460.
- Verificado por aritmética pc-rel en las 5 primitivas: 0x49A34+0x2FA2C
  = 0x79460, 0x49A36+0x2FA26 = 0x7945C, 0x4940A+0x30052 = 0x7945C,
  0x49412+0x3004E = 0x79460, 0x498F4+0x2FB68 = 0x7945C,
  0x498F6+0x2FB6A = 0x79460.

### 16.4 Serializador del registro de opciones 0x49914

`push {r3-r7,lr}` (0xB5F8) → `movs r0,#0x64` (0x2064) → blx malloc
0x1ACB0 @0x49918 → *0x7945C = buffer, *0x79460 = 0 (anchor 0x79EB4 vía
lit 0x3058E; lits 0xFFFFF5A8/0xFFFFF5AC) → secuencia de emits:

| orden | sitio | primitiva | slot | lit |
|---|---|---|---|---|
| 0 | 0x49936 | emit_i32 | 0x799D0 | 0xFFFFFB1C |
| 1 | 0x49940 | emit_bool | 0x799D4 | 0xFFFFFB20 |
| 2 | 0x4994C | emit_byte | 0x79330 | 0xFFFFF47C |
| 3 | 0x49958 | emit_byte | 0x79338 (mute) | 0xFFFFF484 |
| 4 | 0x49964 | emit_byte | 0x79340 | 0xFFFFF48C |
| 5 | 0x4996E | emit_bool | 0x79344 (B) | 0xFFFFF490 |
| 6 | 0x49978 | emit_bool | 0x79348 (A) | 0xFFFFF494 |
| 7 | 0x49982 | emit_bool | 0x7934C | 0xFFFFF498 |
| 8 | 0x4998E | emit_byte | 0x79350 | 0xFFFFF49C |
| 9 | 0x49998 | emit_bool | 0x799D8 | 0xFFFFFB24 |
| 10 | 0x499A2 | emit_bool | 0x79354 | 0xFFFFF4A0 |
| — | 0x499A6 | bl 0x1D33C | — | — |
| 11 | 0x499AA | emit_bool | — | — |
| 12 | 0x499B4 | emit_bool | 0x793C8 | 0xFFFFF514 |
| 13 | 0x499BE | emit_bool | 0x79358 | 0xFFFFF4A4 |
| 14 | 0x499CA | emit_byte | 0x799DC | 0xFFFFFB28 |

Cola: r1 = buffer, r2 = cursor, r0 = *(slot 0x799E0) (key, probable
jstring; lit 0xFFFFFB2C) → **bl 0x6C214 @0x499D6** → adds r0,r7,#0
(0x1C38) → bl 0x6BFC4 (free null-checked) @0x499DC → pop (0xBDF8).

Llamadores del serializador (census bl halfword-crudo): 0x2D7A4,
0x362DA, 0x4F1B6 (dentro del bloque deserializador 0x4F142+: carga y
re-serializa; HIPÓTESIS: normalización/migración del registro).

### 16.5 Puente JNI saveData 0x1C0BC

Mismo patrón §13: JavaVM* slot 0x1062D8 (lit 0xEA210), Attach
[vtbl+0x10], env slot 0x791EC (lit 0x5D110), jclass slot 0x1062DC,
GetStaticMethodID [env+0x1C4] (movs 0x21E2 + lsls 0x0049), jmethodID
slot 0x791F0 (lit 0x5D0E8). Name "saveData" @0x747FF, sig
"(Ljava/lang/String;[BI)Z" @0x74808. Luego 4 blx a env+0x29C/0x2C0/
0x340/0x3A8 (índices crudos 0xA7/0xB0/0xD0/0xEA <<2; nomenclatura JNI
de cada offset: HIPÓTESIS — secuencia típica NewByteArray /
SetByteArrayRegion / args / CallStaticBooleanMethod).

dex: `Natives.saveData(String,byte[],int)Z` (shorty ZLLI, acc 9 =
static), `Natives.loadData(String)byte[]` (LL, static),
`Natives.removeData(String)Z` (ZL, static). Strings "loadData"
@0x74821, "(Ljava/lang/String;)[B" @0x747C2, "removeData" @0x7482A,
"(Ljava/lang/String;)Z" @0x74835 (symétrico de carga presente; wrapper
de loadData pendiente de unidad siguiente).

Oráculo tools/jni_u437_audit.py: 130 checks, TODO CONFORME.

## 17. Puente JNI loadData y carga del registro de opciones

### 17.1 Puente 0x1C190 (Natives.loadData)

Mismo patrón §13/§16.5: JavaVM* slot 0x1062D8 (lit 0xEA13C), Attach
[vtbl+0x10] (ldr 0x691B), env slot 0x791EC (lit 0x5D040), jclass slot
0x1062DC, GetStaticMethodID [env+0x1C4] (0x21E2/0x0049), jmethodID slot
0x791F0 (lit 0x5D016). Name "loadData" @0x74821, sig
"(Ljava/lang/String;)[B" @0x747C2. Firma nativa: (char* key, void*
outBuf). Secuencia: NewStringUTF [env+0x29C] (índice crudo, mismo
offset que en saveData) → blx [env+0x390] (llamada estática que
devuelve el byte[]) → DeleteLocalRef [vtbl+0x5C] (ldr 0x6DDB) del
jstring → GetByteArrayElements? [env+0x2E0] → GetArrayLength? [env+0x2AC]
→ memcpy 0x1AD04 (blx @0x1C234) al outBuf → Release*ArrayElements
[env+0x300] con mode 2 (JNI_ABORT) → DeleteLocalRef del byte[]. Nombres
JNI de 0x390/0x2E0/0x2AC/0x300: HIPÓTESIS, índices crudos verificados.
`sub sp,#0x14` (0xB085), `add sp,#0x14` (0xB005), pop (0xBDF0).

dex: `Natives.loadData(String)byte[]` (shorty LL, acc 9 = static) —
verificado en §16.5.

### 17.2 Wrapper 0x6C220

push {r3,lr} (0xB508) → bl 0x1C190 @0x6C222 → pop (0xBD08). Llamadores
(census bl): 0x1D3F0, 0x49AFE, 0x49E88, 0x4D552, 0x4D614, 0x4D6AA,
0x4D9EC, **0x4F10A** (la carga del registro, §17.3). Los otros 7 son
otras claves de datos (mismo mecanismo de records clave→bytes).

### 17.3 Primitivas de lectura simétricas

| func | papel | notas |
|---|---|---|
| 0x49A94 | fetch_i32: 4 bytes LE, cursor+=4 | 0x5608/0x5CA4/0x3204; slots 0x7945C/0x79460 |
| 0x49C38 | fetch_bool: ldrsb + truco subs/rsbs/adcs | 0x3801/0x4243/0x4158; normaliza a 0/1 (mapa exacto: HIPÓTESIS) |

fetch_sbyte 0x49A2C y fetch_s16 0x49A50 ya documentados (§16.2).

### 17.4 Carga del registro 0x4F0D4 (ciclo completo)

`push {r3-r7,lr}` (0xB5F8), anchor 0x79EB4 (lit 0x2ADD4):

1. key = *(slot 0x799E0) — la misma del serializador §16.4.
2. bl 0x6C00E(key, 1) @0x4F0E2: check de existencia vía wrapper →
   puente JNI 0x1C304 (nombre del método: pendiente). Si "existe"
   (r6 != 0) salta directo al serializador (paso 6).
3. Si no: malloc 0x64 (blx 0x1ACB0 @0x4F0EC) + memset 0 (blx 0x1AD10
   @0x4F0F6); *0x7945C = buffer, *0x79460 = 0 (lits 0xFFFFF5A8/0xFFFFF5AC).
4. bl 0x6C220 @0x4F10A = loadData(key, buffer).
5. Decodifica: fetch_i32 @0x4F10E → slot 0x799D0 (cabecera, simétrico
   del emit §16.4); fetch_bool @0x4F118 → 0x799D4; **bl soundSetting
   0x58948 @0x4F122** (aplica lo cargado a los globals de audio §11);
   fetch_sbyte @0x4F126 → 0x79330; fetch_sbyte @0x4F130 → 0x79338
   (mute); si mute > 0 → bl presets 0x4F0A0 @0x4F13E (§11.4); sigue el
   bloque de fetches 0x4F142+ (§15.3, ahora re-etiquetado: fetches, no
   getters).
6. bl serializador 0x49914 @0x4F1B6 (persistencia inmediata) y pop
   (0xBDF8 @0x4F1BA).

Ciclo de opciones cerrado: load (§17.4) ↔ save (§16.4), ambos sobre el
mismo stream de slots y la misma key; cruce a Java exclusivamente por
Natives.loadData/saveData.

Oráculo tools/jni_u438_audit.py: 87 checks, TODO CONFORME (blx-census
con bit12=0 y Align(T=0) del target).

## 18. Familia de records persistidos (getFileSize y keys)

### 18.1 Corrección honesta de §17.4 paso 2

La prosa de u438 invirtió la condición: en 0x4F0D4 el `bne 0xD165`
@0x4F0E8 salta al serializador cuando r6 != 0, y r6 = 0x6C00E(key,1)
devuelve **0 si el registro existe** (fileSize >= 0) y **−1 si está
ausente** (fileSize < 0). Es decir: registro PRESENTE → carga (pasos
3-5); registro AUSENTE → serializa defaults (paso 6). Los bytes
citados eran correctos; la lectura de la condición, no.

### 18.2 Puente JNI getFileSize 0x1C304

Mismo patrón §13: vm slot 0x1062D8 (lit 0xE9FCA), env slot 0x791EC
(lit 0x5CED0), GetStaticMethodID [env+0x1C4] (0x24E2/0x0064), name
"getFileSize" @0x7484B, sig "(Ljava/lang/String;)I" @0x747E9.
push {r0-r2,r4-r7,lr} (0xB5F7).

### 18.3 Wrapper 0x6C234 y exists 0x6C00E

- 0x6C234: push 0xB508 → bl 0x1C304 @0x6C236 → mvns r0 (0x43C0) +
  lsrs r0,r4,#31 (0x0FC0) → predicado fileSize >= 0 → pop 0xBD08.
- 0x6C00E(key, flag): fileSize >= 0 → truco subs r0,r4,#1 (0x1E60) /
  rsbs r4,r0,#0 (0x4244) / adcs r0,r4 (0x4160) / subs r0,#1 (0x3801)
  → 0; fileSize < 0 → movs r0,#1 (0x2001) + rsbs (0x4240) → −1.
- Llamadores (census bl): 0x229A8, 0x49ADA, 0x49E3C, 0x4D51C, 0x4D5E2,
  0x4D674, 0x4F0E2 (opciones), 0x60702 — cada uno previo a su
  loadData/saveData del mismo record.

### 18.4 Familia saveData (census bl 0x6C214, 9 sitios)

| sitio | record | key |
|---|---|---|
| 0x499D6 | opciones (§16.4) | *(slot 0x799E0) |
| 0x495C6 | settings UI | *(slot 0x799CC) |
| 0x49D1E | share de datos de juego | "shareGData" @0x76EA8 |
| 0x49E0E | joypad | "joypadData" @0x76EB3 |
| 0x4CE5A | imagen | "bladex.png" @0x7592F |
| 0x4CEE4 | temporal | "tempdata" @0x77147 |
| 0x4CF84 | share | "shareData" @0x74E0D |
| 0x1D498 | — | key dinámica (sp+8) |
| 0x4D406 | — | key dinámica (sp+0x14) |

dex: `Natives.getFileSize(String)I` (shorty IL, acc 9 = static). Con
§16-§18 el capítulo de persistencia nativa queda cerrado: primitivas
de stream (§16.2/§17.3), serializador/deserializador (§16.4/§17.4),
puentes Java saveData/loadData/getFileSize (§16.5/§17.1/§18.2) y
familia de records (§18.4).

Oráculo tools/jni_u439_audit.py: 42 checks, TODO CONFORME.

## 19. Lado Java del audio: clases p (BGM) y r (efectos)

### 19.1 Enlace de capas

Los wrappers JNI nativos (§13: 0x1c398-0x1c69c) llaman a los estáticos
de `Natives`; estos delegan en dos clases del paquete:

- `Natives.m_cBGMPlayer` (campo estático, field_id 0x35F) →
  `Lcom/oddyarts/AurumBladeEXNative/p;` — **BGM con MediaPlayer**.
- efectos → `Lcom/oddyarts/AurumBladeEXNative/r;` — **SoundPool**.

### 19.2 Clase p (BGM)

Métodos (virtuales): `<init>` VL, `a()I`, `a(I)V`, `a(ZZ)Z`,
`b()Z`, `b(ZI)Z`, `c()Z`, `d()Z`. Refs: `android.media.MediaPlayer`
(<init>, isPlaying, prepare, release, setLooping, start, stop),
`AssetManager.openFd`, `AssetFileDescriptor` (close /
getFileDescriptor / getLength / getStartOffset), `Log.e`. Strings:
"res/sound/", ".mp3", "loadAVSoundResource()", "playAVSound()",
"stopAVSound()", "releaseAVSoundResource()". Patrón: carga el mp3 de
assets vía openFd + prepare; a(ZZ) = play/loop (setLooping).

### 19.3 Clase r (efectos)

Métodos (virtuales): `<init>` VL, `a(II)`, `b(ZI)Z`, `c(ZI)Z`. Refs:
`android.media.SoundPool` (<init> VIII, stop VI), mismo patrón de
assets (openFd + AssetFileDescriptor). Strings: "res/sound/", ".mp3",
"loadEffectSoundResource()", "playEffectSound()",
"stopEffectSound()".

Cadena completa del audio (§11-§19): gates/opus del .so → cola
(§12) → tick (§14) → wrappers JNI (§13) → estáticos de Natives →
p/MediaPlayer (BGM) y r/SoundPool (efectos) con mp3 de assets
"res/sound/".

Oráculo tools/jni_u441_audit.py: 37 checks, TODO CONFORME (harvest
tolerante de bytecode dex: sget/invoke/const-string).

## 20. Desglose de los 132 callers de play

Censo exacto (bl halfword-crudo, §14.2): 132 sitios. Función
contenedora por heurística (push {rX...,lr} más cercano hacia atrás,
máx 0x600 — aproximada: los literal pools pueden contener 0xB5xx):
~112 funciones, casi todas con 1-2 llamadas. Concentraciones:

| función | n | lectura |
|---|---|---|
| 0x420B8 | 4 | lógica de juego (sin etiqueta previa) |
| 0x4F8F0 | 4 | cluster menús/settings 0x4F0A0-0x4FFF0 (§14.2 stop ×9) |
| 0x4FE0C | 4 | idem |
| 0x4F5B8 | 3 | idem |
| 0x5B464 | 3 | lógica de juego (sin etiqueta previa) |
| resto (~107 funciones) | 1-2 | repartido por estados de juego |

Tabla completa sitio a sitio en ia-read/ESTADO-ALFA.md (u442). El
conteo por sitio es exacto; la agrupación por función es heurística
(HIPÓTESIS de agrupación, no de conteo).

Oráculo tools/jni_u442_audit.py: 7 checks, TODO CONFORME.

## 21. Record settings-UI (segundo record de la familia)

### 21.1 Carga 0x49AD0+

key = *(slot 0x799CC) — la misma del save 0x495C6 (§18.4). exists
0x6C00E @0x49ADA → malloc 0x3E8 (1000 B; movs #0xFA + lsls #2)
@0x49AE8 → buffer/cursor a slots 0x7945C/0x79460 (lits
0xFFFFF5A8/0xFFFFF5AC) → bl 0x6C220 (loadData) @0x49AFE.

Decodificación:
1. fetch_s16 de versión @0x49B06; control `subs r0,#0xD` (0x380D,
   referencia a versión 13) y clamp: si versión > 0xC8 guarda 1
   (strh a tabla base vía lit 0xFFFFF9BC → slot 0x79870).
2. Bucle de 6 (paso 2, cmp r5,#6 / 0x2D06): fetch_sbyte → strb [r6]
   (0x7030) + fetch_s16 → strh a tabla (0x5358, base vía lit
   0xFFFFF3C4 → slot 0x79278).
3. Doble bucle de tabla de enteros: filas desde *(lit 0xFFFFF9B4 →
   slot 0x79868); 5 × fetch_i32 por fila (cmp r6,#0x14 / 0x2E14,
   str r0,[r5,r6] 0x51A8) × 3 filas (fila += 0x14, límite base+0x3C)
   = 15 i32.

### 21.2 Save (cola verificada 0x495A0+)

3 × emit_i32 en bucle (adds r5,#4 / cmp r5,#0xC / 0x2D0C) +
1 × emit_byte (ldrsb [sp,8] 0x5618) → bl 0x6C214 @0x495C6 con
(key, buffer, cursor). El espejo completo del save (versión + 6 +
15) queda pendiente de unidad siguiente; solo la cola está verificada.

Oráculo tools/jni_u443_audit.py: 49 checks, TODO CONFORME.

## 22. Espejo completo del save del record settings-UI

### 22.1 Save 0x494B4–0x495D2

Función completa (push/pop {r4,r5,r6,r7,pc}, sub/add sp,#0x1C; GOT
r4 = 0x79EB4 vía lit 0x309F0 + pc 0x494C4). 22 llamadores en censo
(0x1DC7A … 0x55B20): punto de persistencia global, no solo cola.

Flujo:
1. Índice: r7 = *(slot 0x7927C) (lit 0xFFFFF3C8); idx = ldrsb [r7]
   @0x494CA.
2. Copia de record: 5 words (0x14 B) desde *(slot 0x794A0) (lit
   0xFFFFF5EC) a *(slot 0x79868) + idx*0x14 (muls r2,r3,#0x14
   @0x494D0); @0x494DC–0x494EE.
3. Buffer: malloc 0x3E8 blx 0x1ACB0 @0x494F0 → *(*(0x7945C)) = buf
   @0x494FC; cursor = 0: *(*(0x79460)) = r5(0) @0x49504.
4. Bucle 3× (@0x4950E–0x49534, r5+=1, cmp #3): emit_s16 0x49428 de
   array *(0x79870)[i] con adds #0xD + sxth (espejo del −0xD del
   load); emit_byte 0x49404 de ldrsb *(0x792A8)[i]; emit_s16 de
   ldrsh array *(0x79278)[i].
5. Bucle 15 × emit_i32 0x49470 (@0x4953E–0x49552): 3 filas × 5 desde
   *(0x79868), r6 += 4 cmp #0x14, fila r5 += 0x14 hasta base+0x3C.
6. Bucle 3×2 i32 (@0x4955A–0x4956E): emit de arrays *(0x79264) /
   *(0x79260), r5 += 4, cmp #0xC.
7. Bucle 3×4 i32 (@0x49576–0x495AE): emit de arrays *(0x79268) +
   0xC99 (lit 0x0C99), *(0x7926C) + 0x1B0 (adds #0xB1+#0xFF),
   *(0x79270) + 0x144 (adds #0x45+#0xFF), *(0x79274) + 0x52C (lit
   0x052C); sin guardias (el load sí valida, §22.3).
8. emit_byte final: ldrsb [sp,#8] = *(0x7927C), el mismo puntero del
   índice (1) @0x495B0–0x495B6.
9. bl 0x6C214 @0x495C6: saveData(key = *(0x799CC), *(*(0x7945C)),
   *(*(0x79460)) = cursor). 10. free 0x6BFC4 @0x495CC.

Tamaño serializado: 3×(2+1+2) + 15×4 + 6×4 + 12×4 + 1 = 148 B.

### 22.2 Helpers de emision (slots compartidos)

emit_byte 0x49404: buf = *(*(lit 0x30052+pc → 0x7945C)), cur =
*(*(lit 0x3004E+pc → 0x79460)); strb + cur+1. emit_s16 0x49428: strb
lo + asrs #8 strb hi (LE), cur += 2 (lits 0x3002A/0x3002C → mismos
slots). emit_i32 0x49470: 4 × strb (asrs #8/#0x10, lsrs #0x18), cur
+= 4 (lits 0x2FFE2/0x2FFE4). 0x49458 = emisor de struct (sbyte+2
s16), no lo usa este record.

### 22.3 Carga 0x49ACC–0x49BF0 (completada)

Ramas: exists 0x6C00E @0x49ADA; ==0 (existe) → carga; si no
(b 0x49BEC) → bl 0x494B4 @0x49BEC: persiste el estado actual cuando
el registro está ausente (mismo sentido que §18). Tras los 15 i32
(§21.1.3): bucle 3×2 fetch_i32 0x49A94 → arrays *(0x79264) /
*(0x79260) (@0x49B5E–0x49B76); bucle 3×4 fetch_i32 con decodificación
−0xC99 (lit 0xFFFFF367), −0x1B0 (subs #0xB1+#0xFF), −0x144 (subs
#0x45+#0xFF), −0x52C (lit 0xFFFFFAD4) → arrays *(0x79268)/
*(0x7926C)/ *(0x79270)/ *(0x79274) (@0x49B7A–0x49BD8), con guardia:
cualquier valor decodificado < 0 → bl 0x22850(1) @0x49BC8 + bl
0x29EAC(0x18) @0x49BCE (HIPÓTESIS: ruta de corrupción/reset). Final:
fetch_sbyte → strb a *(0x7927C) @0x49BE2 (espejo del byte índice);
free 0x6BFC4 @0x49BE6. Llamadores: 0x1D4CC, 0x22C2A.

### 22.4 Correcciones honestas a §21

1. §21.1 pasos 1-2 eran UN bucle de 3 iteraciones (paso r5 += 2, cmp
   #6) con 3 fetches por iteración (s16 con −0xD y clamp → array
   *(0x79870); sbyte → *(0x792A8); s16 → array *(0x79278)): el
   back-edge bne 0x49B36 apunta al fetch_s16 @0x49B06. No hay
   "fetch_s16 de versión" separado ni "bucle de 6"; el −0xD aplica al
   primer s16 de cada iteración.
2. §21.1 omitía los dos bucles finales de i32 (3×2 y 3×4 con
   constantes y guardia) y el fetch_sbyte final → *(0x7927C).
3. §21.2 "espejo pendiente (versión + 6 + 15)": el espejo real es
   3×(s16+sbyte+s16) + 15 + 6 + 12 + 1 = 148 B.

Oráculo tools/jni_u444_audit.py: 146 checks, TODO CONFORME.

## 23. Records shareGData y joypadData (familia saveData)

### 23.1 Helper acumulador 0x49CD0–0x49CE6

r3 = *(lit 0x2F72A+pc 0x49CD6 → slot 0x79400); *P += r0 (adds
0x1880); clamp: si *P > 0x3E8 (movs #0xFA + lsls #2, cmp 0x4290/ble)
*P = 0x3E8. El valor emitido por shareGData vive aquí.

### 23.2 Save shareGData 0x49CEC–0x49D28

Un solo llamador (0x4CE64). malloc 0x3E8 blx 0x1ACB0 @0x49CF2 →
cursor = 4 (*(*(0x79460)) @0x49D04) y buffer a *(*(0x7945C))
@0x49D0A; emit_i32 0x49470 de [*(0x79400)] (el acumulador del
helper) @0x49D12; saveData 0x6C214 @0x49D1E con key 0x76EA8 (lit
0x2D188+pc 0x49D20), buffer [r4], cursor [r5]; free 0x6BFC4
@0x49D24. Record: 4 B reservados + 1 i32 (8 B).

### 23.3 Save joypadData 0x49D3C–0x49E1A

5 llamadores (0x4273C, 0x49E62 = rama ausente del load, 0x49FAA,
0x49FFA, 0x5039E). malloc 0x3E8 @0x49D42 → cursor = 4 @0x49D5A,
buffer @0x49D5E; 24 × emit_i32 0x49470 desenrollados desde struct
*(slot 0x796D4) (lit 0x2F980+pc 0x49D54), offsets 0x00–0x5C paso 4
(@0x49D62–0x49DEC); memcpy 0x1AD04 de 16 B desde *(slot 0x799E4)
(lit 0x2FBEA+pc 0x49DFA) a buffer+cursor @0x49DFE; cursor += 0x10
@0x49E0A; saveData @0x49E0E con key 0x76EB3 (lit 0x2D0A3+pc
0x49E10); free @0x49E14; retorna 1. Record: 4 B reservados + 24 i32
+ 16 B crudos (116 B).

### 23.4 Load joypadData 0x49E30–0x49F3E

4 llamadores (0x42742, 0x49F6A, 0x49FBE, 0x4FB46). key = 0x76EB3
dirección directa (lit 0x2D077+pc 0x49E3C, sin slot); exists 0x6C00E
@0x49E3C; existe (beq 0x49E6A): malloc 0x3E8, cursor = 4, buffer a
slots, loadData 0x6C220 @0x49E88, 24 × fetch_i32 0x49A94 a struct
*(0x796D4) (@0x49E8C–0x49F20), memcpy 16 B inverso a *(0x799E4)
@0x49F2E, cursor += 0x10, free, retorna 1. Ausente: bl 0x47D28
@0x49E4A; init del blob: 3 words desde *(slot 0x794A0) (el mismo
slot-fuente de §22.1) + word 1 a *(0x799E4) (@0x49E52–0x49E60); bl
0x49D3C @0x49E62 (persiste defaults); retorna 0. Observación: en
ambos records el payload empieza en el offset 4 del buffer (cursor
inicial = 4); los primeros 4 B quedan sin escribir.

Oráculo tools/jni_u445_audit.py: 131 checks, TODO CONFORME.

## 24. Ciclo Java: clases w (renderer GL + input) e y (multitouch)

### 24.1 Clase w = GLSurfaceView.Renderer y dispatcher de entrada

Campos: a = instancia Natives, b = Context, c/d = J (timers de
onDrawFrame). Métodos: direct <init> VLII, a(ZL), a(ZLL); virtuales
a(VI)/a(VIII)/b(VI)/b(VIII)/c(VI)/c(VIII) (dispatch par tecla/touch),
onDrawFrame(VL), onSurfaceChanged(VLII), onSurfaceCreated(VLL).

Mapa de llamadas (sitios verificados): <init> → Natives.<init>
@0x42C54; a(VI) → ndkKeyPress(VI) @0x42D2C; a(VIII) →
ndkTouchPress(VIII) @0x42D48; b(VI) → ndkKeyRelease(VI) @0x42D64;
b(VIII) → ndkTouchRelease(VIII) @0x42D80; c(VI) → ndkKeyRepeat(VI)
@0x42D9C; c(VIII) → ndkTouchDrag(VIII) @0x42DB8; onDrawFrame →
ndkOpenGLDraw(V) @0x42DE4 (con System.currentTimeMillis, Thread.sleep
y glGetString); onSurfaceChanged → ndkSurfaceChanged(VII) @0x42E70;
onSurfaceCreated → w.a(ZL) @0x42EAA + ndkOpenGLInit(VLZ) @0x42EB2;
a(ZL) → a(ZLL) @0x42C74 (ndkKeyPress/Release/Repeat).

Strings: "GL_OES_framebuffer_object" (glGetString: chequeo de
extensión FBO), " ", "com.oddyarts.AurumBladeEXNative". <init> lee
PackageManager.getApplicationInfo + ApplicationInfo.sourceDir +
String.indexOf (HIPÓTESIS: verificación anti-tamper de la ruta del
APK), RuntimeException + printStackTrace en el fallo.

### 24.2 Clase y = OnTouchListener multitouch

y.onTouch(ZLL): MotionEvent.getAction/getActionIndex/getPointerCount/
getPointerId/getX/getY; delega en Activity.h(Z) @0x42FBA (umbral/
filtro del activity) y en w.a/b/c(VIII) @0x43010/0x4304A/0x43096/
0x430E0/0x43128 (pulsar/soltar/arrastrar por puntero). Estado
compartido vía x: x.a = w, x.b = Activity, x.c = I; y.a = x.

### 24.3 Cierre del ciclo

Única entrada Java externa a Natives: Activity con pauseGame ×1 y
resumeGame ×2 (ciclo de vida). Todo lo demás (play, loadBGMResource,
ndk*, etc.) lo invoca el nativo vía JNI (§13); el ciclo completo es
nativo → Natives (JNI) → p/r (audio) y Java (w/y/Activity) → Natives
→ nativo.

Oráculo tools/jni_u446_audit.py: 45 checks, TODO CONFORME.

## 25. Desglose fino de los 132 callers de play: funciones nombradas

Los 132 sitios de §20 mapean 1:1 a la función nombrada más cercana de
`ia-read/SUBSISTEMAS.md` (1492 funciones, columna ELF, ventana ≤
0x1800): cobertura 132/132, 0 sin nombre, 108 funciones distintas.
Resolución sitio→función: bisect sobre la tabla ordenada; la función
contenedora es la de dirección ≤ sitio más próxima.

Concentraciones (≥2): gameMenuPaint ×5 (0x4235A/0x423CA/0x42402/
0x4243A/0x4293C), runResult ×4 (0x2673C/0x2697C/0x26AA2/0x27144),
virtualPadTouch ×4 (0x4F93E/0x4F98E/0x4F9CC/0x4FA20),
virtualPad4iPadTouch ×4 (0x4FE5A/0x4FEAA/0x4FEE8/0x4FF3C),
fieldKeyPressed ×3 (0x4F60A/0x4F6AA/0x4F6BC), drawUnitEffect ×3
(0x5B6A6/0x5B780/0x5B7A0), ×2: networkSendGiftKey, warpGateTouch,
inGameMenuCharInfoKey, inGameMenuSetSystemKey,
inGameMenuLostMemoryTouch, handleGameOverUseItem (0x4AAB8/0x4AAC0),
checkMoreFieldSpawn. play2 (0x58C10, variante de audio §19) también
llama a play (0x58C10).

Totales por subsistema: INPUT 18, RED/CASH 13, COMBATE 11, FORJA 11,
MENU IN-GAME 10, MAPA 10, TIENDA 9, LOOP 8, ITEMS 8, UNIDADES 6,
INVENTARIO 6, EVENTOS 5, BOOT 5, SAVE/LOAD 3, EFECTOS 3, QUICKSLOTS
2, DUNGEONS 2, HUD 1, AUDIO 1. Lectura: los sonidos de juego viven
sobre todo en handlers de input/touch (UI) y en combate; el resto son
uno-por-pantalla (Key/Touch por menú).

Oráculo tools/jni_u447_audit.py: 14 checks, TODO CONFORME.

## 26. Familia saveData/loadData: censo completo y keys restantes

Censo bl (0x10000–0x74000): saveData 0x6C214 = 9 llamadores
(0x1D498, 0x495C6 settings-UI, 0x499D6 opciones, 0x49D1E shareGData,
0x49E0E joypadData, 0x4CE5A bladex.png, 0x4CEE4 tempdata, 0x4CF84
shareData, 0x4D406 dinámica); loadData 0x6C220 = 8 (0x1D3F0,
0x49AFE settings-UI, 0x49E88 joypadData, 0x4D552, 0x4D614, 0x4D6AA
shareData, 0x4D9EC "save%d", 0x4F10A opciones).

Keys estáticas resueltas (ldr-lit + add pc): bladex.png = 0x7592F
(lit 0x28AD3@0x4CE78); tempdata = 0x77147 (lit 0x2A261@0x4CF08,
fn save 0x4CE7C: malloc 0x400, cursor 8, bucle 62 × emit_i32 con
codificación +0x603/+0x5C7); shareData = 0x74E0D en save 0x4CF18
(malloc 0x1770, cursor 8) y load 0x4D6AA (lit 0x27799@0x4D744).

Keys dinámicas: 0x4D9EC usa sprintf con formato "save%d" (fmt
0x77150) → slots "save0..n" (load de partidas); 0x4D406 usa sprintf
a sp+0x14; el par de red 0x1D3F0/0x1D498 usa base + 0xC19 (lits
0xC19@0x1D428/0x1D4C4): claves por slot del bloque de red.

Wrapper nuevo 0x6C240 (loadData+0x2C): 6 llamadores; 4 justo tras
loadData de la familia (0x4D55A/0x4D61C/0x4D6B2/0x4D9F4) y 2
internos (0x6BE36/0x6BFE0). HIPÓTESIS: removeData (patrón
leer-y-borrar de un solo uso; dex tiene removeData ZL estático, §13).

Oráculo tools/jni_u448_audit.py: 21 checks, TODO CONFORME.

## 27. Tabla de nombres y firmas JNI de Natives

Tabla contigua en .rodata (byte a byte): getResourceData
"(Ljava/lang/String;)[B" @0x747B2, getResourceSize
"(Ljava/lang/String;)I" @0x747D9, saveData
"(Ljava/lang/String;[BI)Z" @0x747FF (§13/u437), loadData
"(Ljava/lang/String;)[B" @0x74821 (u438), removeData
"(Ljava/lang/String;)Z" @0x7482A, getFileSize
"(Ljava/lang/String;)I" @0x7484B (u439), loadBGMResource "(I)V"
@0x74857, releaseBGMResource "()V" @0x7486C, startBGMSound "(Z)V"
@0x74883, isPlayingBGM "()Z" @0x74896, stopBGMSound "()V" @0x748A7
(implícito), loadEffectSound/playEffectSound/stopAllEffectSound,
checkNetworkStatus "()I", setSecurityKey "(Ljava/lang/String;)V"
@0x74919; antes: getANSIStringWidth "([BI)I" @0x7470E,
getANSIMultiStringHeight "([BIII)I" @0x74754, getUTFString "([B)[B"
@0x74791. Tras setSecurityKey: blob base64 RSA @0x7492F
("MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA0uzZNQU5/eweSHsnSSJB…",
216 caracteres) = argumento de setSecurityKey (clave pública de red).

Hallazgo honesto: ninguna de las 32 strings tiene referencia directa
de código (escaneo agotador de ldr-lit+add pc pc-relativo y words
absolutas en todo el binario da 0 hits): las direcciones se resuelven
en carga (relocations) o por aritmética ofuscada; la tabla se consume
en bloque. Nota: no hay play/stop de efectos Java en la tabla — el
play nativo 0x58A20 (§20/§25) es el mezclador sfx local, y los
efectos Java (r, §19) se manejan con loadEffectSound/playEffectSound/
stopAllEffectSound.

Oráculo tools/jni_u449_audit.py: 35 checks, TODO CONFORME.

## 28. Corrección: wrapper 0x6C240 = getFileSize, no removeData

La HIPÓTESIS removeData de §26 queda REFUTADA. 0x6C240 es un wrapper
trivial de getFileSize: push {r3,lr} (0xB508) @0x6C240, bl 0x1C304
(Natives.getFileSize "(Ljava/lang/String;)I", u439) @0x6C242, pop
{r3,pc} (0xBD08) @0x6C246; los argumentos pasan intactos (r0). Los 4
llamadores tras loadData (0x4D55A/0x4D61C/0x4D6B2/0x4D9F4) validan el
tamaño del registro recién cargado; 0x6BE36/0x6BFE0 son internos de
la capa adaptadora. removeData "(Ljava/lang/String;)Z" (dex) queda
sin wrapper identificado en el censo bl de la familia.

Oráculo tools/jni_u450_audit.py: 5 checks, TODO CONFORME.

## 29. Mapa string->wrapper de la tabla JNI y wrapper de removeData

Corrección honesta que REFUTA el hallazgo de §27 ("0 referencias
directas"): era falso, causado por un bug de mi escáner. El patrón real
de referencia a strings en la zona JNI es un PAR de instrucciones:

- `ldr rX, [pc, imm8]` (0x48xx) carga un literal grande (hasta ~0x60000)
  desde un literal pool cercano; el pool guarda V.
- `add rX, pc` (0x4478 | rd, donde **rd = hw & 7**, NO (hw>>8)&7; con
  hw & 0xFF78 == 0x4478) suma el PC SIN alinear: target = insn_add + 4 + V.
  Verificado con getLocalizedStr: target 0x74BDB solo cuadra con PC sin
  alinear (add@0x1CCBE, lit 0x57F19, insn_add+4 = 0x1CCC2).

Con el escáner corregido, las 32 strings de §27 tienen >=1 referencia
cada una: cada NATIVO tiene un wrapper propio que resuelve
GetStaticMethodID (slot JNIEnv +0x1C4, idx 113) con la pareja
(nombre, firma). Mapa verificado nombre->wrapper (add del par):

| nativo | wrapper | | nativo | wrapper |
|---|---|---|---|---|
| getANSIStringWidth | 0x1BC74 | | startBGMSound | 0x1C49E |
| getANSIMultiStringHeight | 0x1BD4C | | isPlayingBGM | 0x1C50E |
| getUTFString | 0x1BE2C | | stopBGMSound | 0x1C582 |
| getResourceData | 0x1BF48 | | loadEffectSound | 0x1C5EA |
| getResourceSize | 0x1C04A | | playEffectSound | 0x1C65A |
| saveData | 0x1C0F8 | | stopAllEffectSound | 0x1C6CA |
| loadData | 0x1C1C4 | | checkNetworkStatus | 0x1C732 |
| removeData | 0x1C29E | | setSecurityKey | 0x1C7B6 |
| getFileSize | 0x1C336 | | loadBGMResource | 0x1C3C6 |
| releaseBGMResource | 0x1C436 | | (firmas: 0x1BF52/0x1C054/0x1C0FC/0x1C1CE/0x1C2A8/0x1C3D0/0x1C438/0x1C4A8/0x1C512/0x1C5F4/0x1C664/0x1C6CC/0x1C734/0x1C7B8/0x1C9A0/0x1CA08) |

**Wrapper de removeData = 0x1C26C-0x1C2EE** (cierra la búsqueda abierta
en §26/§28): push {r0,r1,r2,r4-r7,lr}; clase cacheada *(0x1062D8)
(lit 0xEA062 @0x1C2F0, blx [env,#0x10] para obtenerla); methodID
cacheado en 0x791F0 (str r0,[r4] @0x1C2B4, slot lit 0x5CF3C). Secuencia
JNIEnv estándar: GetStaticMethodID(+0x1C4, "removeData",
"(Ljava/lang/String;)Z") @0x1C298-0x1C2AC; NewStringUTF(+0x29C, r1 arg)
@0x1C2BC-0x1C2C6 (movs r3,#0xA7; lsls r3,#2); CallStaticBooleanMethod
(+0x1D4, mid, jstr) @0x1C2CC-0x1C2DA (movs r3,#0xEA; lsls r3,#1);
DeleteLocalRef(+0x5C, jstr) @0x1C2E4 (ldr r3,[r3,#0x5C]). Devuelve el
booleano en r7/r0. Firma (Ljava/lang/String;)Z consistente con el dex.

**La tabla de §27 era INCOMPLETA**: fuera del tramo contiguo
0x747B2-0x748FA hay al menos 3 nativos más con sus wrappers:

- callWebBrowser "(Ljava/lang/String;)Z" @0x74C20 -> wrapper 0x1CEF0
  (mismo esqueleto: clase *(0xE93DE+pc), mid slot, NewStringUTF +
  CallStaticBooleanMethod + DeleteLocalRef).
- callPopup "(Ljava/lang/String;)Z" @0x74C50 -> wrapper 0x1CF8C.
- getLocalizedStr "(Ljava/lang/String;)[B" @0x74BDB -> wrapper 0x1CC74.
- Indicio adicional: "callWebView" "(I..." @0x74BFD (sin wrapper
  analizado; quedará para la siguiente unidad).

Junto a callPopup hay strings coreanas UTF-8 (0x74C5A+) y la URL
http://m.facebook.com/AurumBlade (0x74C31), y junto a getLocalizedStr
los códigos ko_KR/ko/ja_JP/ja (0x74BEB+): la región de strings JNI se
extiende más allá del tramo contiguo de §27.

Oráculo tools/jni_u452_audit.py: 112 checks, TODO CONFORME.

## 30. callWebView: cuarto nativo fuera del tramo contiguo

callWebView "(ILjava/lang/String;)Z" @0x74BFD (firma @0x74C09). Dos
referencias con el patrón §29: wrapper 0x1CE58-0x1CED8 (ldr nombre
@0x1CE82 lit 0x57D6B + pc; ldr firma @0x1CE84 lit 0x57D75 + pc) y
llamador en la capa adaptadora 0x6B3EC/0x6B3FA. El wrapper resuelve
GetStaticMethodID (+0x1C4) con la MISMA clase cacheada *(0x1062D8) que
removeData (§29): toda la familia de wrappers comparte una clase.
Oráculo tools/jni_u453_audit.py: TODO CONFORME.

## 31. Censo de la región JNI extendida: 4 nativos nuevos y la clase

Censo de strings ASCII 0x74A00-0x75100 (u454). La región confirma y
extiende §27/§29/§30:

- **Clase JNI = "com/oddyarts/AurumBladeEXNative/Natives"** @0x74AB8,
  referenciada en 0x1C838/0x1C83E (función de init que busca y cachea
  la clase; coincide con el slot cacheado *(0x1062D8) de §29/§30).
  Mensaje de error "Unable to find class: ..." @0x74AE0. El blob RSA
  de setSecurityKey (§27) sigue en 0x74A00-0x74AB7 (continuación de
  la clave pública, cola "IDAQAB").
- **4 nativos nuevos, todos con wrapper (patrón §29)**:
  - requestPurchaseItem "(Ljava/lang/String;I)V" @0x74B40/0x74B54 ->
    wrapper 0x1C8C4-0x1C946: GetStaticMethodID (r1=0xE2->0x1C4),
    NewStringUTF (r3=0xA7->0x29C) para el argumento String, y llamada
    con slot DINÁMICO movs r4,#0xE4; lsls r4,r6 @0x1C92E (corrección
    u456: r6 = #1 es la ÚNICA asignación antes del desplazamiento,
    0x1C906, sin otra ruta -> slot fijo 0x1C8 CallStaticObjectMethod
    para un método void; el jobject devuelto se descarta).
  - startVibrator "()V" @0x74B6B -> wrapper 0x1C968-0x1C9C2:
    GetStaticMethodID + CallStaticVoidMethod (movs r3,#0x8D; lsls #2
    -> 0x234, idx 141) @0x1C9B4.
  - stopVibrator "()V" @0x74B79 -> wrapper 0x1C9D8-0x1CA2A (ldr
    0x1C9FC/0x1CA06, misma estructura).
  - createBitmapBuffer "(II)Landroid/graphics/Bitmap;" @0x74B86/0x74B99
    -> wrapper 0x1CBD8-0x1CC4A: GetStaticMethodID + CallStaticObject-
    Method (movs r3,#0xE4; lsls #1 -> 0x1C8, idx 114) @0x1CC36;
    devuelve el jobject del Bitmap.
  - Nota: los vibradores comparten la firma "()V" @0x7487F — explica
    las 4 refs de esa firma en §29 (releaseBGM/stopBGM/stop/stopVibrator).
- Claves del sistema de save (§26) en la misma región: KEY_STR_4
  @0x74D79, KEY_STR_68 @0x74E33, save0/save1/save2 @0x74DFB-0x74E07,
  shareData @0x74E0D, option @0x74E17, UPLOAD @0x74E59, DOWN @0x74F66.
  Log de error "getLocalizedString() - JNI-NOVM:%s" @0x74BB7.

Oráculo tools/jni_u454_audit.py: TODO CONFORME.

## 32. Llamadores de los wrappers de los nativos nuevos

Censo bl 0x10000-0x74000 (u455, census de jni_u435):

- requestPurchaseItem (0x1C8C4) <- 1 llamador: bl @0x3FF1E, función
  0x3FE44 (zona de compra IAP).
- startVibrator (0x1C968) <- 1 llamador: bl @0x60CEC, función 0x60CBC.
- stopVibrator (0x1C9D8) <- SIN bl directo en el rango escaneado
  (HIPÓTESIS: llamada indirecta blx o vía puntero; queda marcado).
- createBitmapBuffer (0x1CBD8) <- 2 llamadores: bl @0x6E288 (función
  0x6E280) y @0x6E348 (función 0x6E33C), zona gráfica 0x6Exxx.
- La referencia patrón §29 a la clase Natives (0x1C838/0x1C83E) no es
  entrada bl de función: es la secuencia de init/cacheo interna.

Oráculo tools/jni_u455_audit.py: TODO CONFORME.

### 32bis. Contexto del llamador IAP (u456)

La función 0x3FE44 llama a requestPurchaseItem (0x1C8C4) en 0x3FF1E
con r0 = elemento de tabla [r0*2 + (sp+0x18)] y r1 = resultado de
sub_28D80(0) (string del SKU). Rutas alternativas de la función
desvían a sub_2B334 / sub_28D80 sin compra.

## 33. Disparador de vibración (llamador de startVibrator)

Función 0x60CBC-0x60CF4: vibra solo si se cumplen TRES condiciones:
(1) byte pendiente *(0x79D2C) != 0; (2) setting con signo
(int8)*(0x79330) > 0 (preferencia del usuario); (3) estado
*(0x79D28) != 0. Si estado == 0 llama 0x60CA0 (reset/init) y NO
vibra; si estado != 0 llama startVibrator (0x1C968). Al salir limpia
el pendiente (strb #0 a 0x79D2C). La petición la escribe otro
subsistema; 0x60CBC la consume una vez por llamada.

Oráculo tools/jni_u457_audit.py: TODO CONFORME.

## 34. Referencias a las claves y etiquetas de red (u458)

Patrón §29 sobre KEY_STR_4/KEY_STR_68/UPLOAD/DOWN:

- KEY_STR_4 @0x74D79: 2 referencias — 0x1D7A6/0x1D7AC (zona wrappers
  JNI secundarios 0x1Dxxx) y 0x296EE/0x296F6 (zona lógica de juego
  0x29xxx). Uso en cifrado/firmado del save, consistente con §26.
- KEY_STR_68 @0x74E33: SIN referencias con el patrón §29 en
  0x10000-0x74000 (HIPÓTESIS: acceso por aritmética de base+offset o
  string muerta; queda marcado, no forzado).
- UPLOAD @0x74E59 -> 0x1E784/0x1E78A; DOWN @0x74F66 -> 0x1EA88/0x1EA90
  (funciones de subida/descarga de ranking en zona 0x1Exxx, coherente
  con checkNetworkStatus §27).

Oráculo tools/jni_u458_audit.py: TODO CONFORME.

## 35. Wrappers de UPLOAD/DOWN y su menú (u459)

- UPLOAD "..." -> función contenedora 0x1E760-... (ldr 0x1E784/add
  0x1E78A), llamada por bl desde 0x40ED4 (zona menú ranking).
- DOWN -> función contenedora 0x1EA0C-... (ldr 0x1EA88/add 0x1EA90),
  llamada por bl desde 0x40F26 (misma zona). HIPÓTESIS: usan
  checkNetworkStatus (§27) antes de transferir; no verificado dentro
  de los wrappers.

Oráculo tools/jni_u459_audit.py: TODO CONFORME.

## 36. Corrección: UPLOAD/DOWN son UI, no nativos (u461)

Enmienda a §34/§35: el desglose de 0x1E760 muestra que NO es un
wrapper JNI. Es una función de UI del menú de ranking que llama a
bladeLevel (0x61964, r2=0x8D) @0x1E77E, dibuja la etiqueta "UPLOAD"
con sub_60998 (r0=str UPLOAD, r1=0x46, r2=[r5,#0xC]-0x19, r3=4)
@0x1E79A y sub_61670 @0x1E7AC, y termina en la variante con r4.
Es decir: "UPLOAD" @0x74E59 y "DOWN" @0x74F66 son TEXTO dibujado en
el menú de ranking, no nombres de métodos JNI. Lo de §34/§35 sobre
"funciones de subida/descarga" queda REFUTADO; la única parte que
sigue en pie es el mapa de referencias (KEY_STR_4, KEY_STR_68, y las
coordenadas 0x1E78A/0x1EA90 como sitios de uso del texto).
HIPÓTESIS marcada: sub_60998/sub_61670 son rutinas de dibujo de texto
(guardan str + posición + color), no verificado su rol exacto.

Oráculo tools/jni_u461_audit.py: TODO CONFORME.

## 37. Corrección: la ref 0x296F6 de KEY_STR_4 es dibujo de texto (u462)

Enmienda a §34: el sitio 0x296EE/0x296F6 (zona lógica) pasa la string
KEY_STR_4 a sub_6C414 con (r1=0x4B, r2=0x1E, r3=4) — MISMO patrón de
dibujo de texto que UPLOAD (§36), seguido de sub_6C278(2,...). Su uso
"en cifrado/firmado del save" queda REFUTADO para este sitio (pantalla
de diagnóstico/UI que muestra el texto de la clave). El sitio
0x1D7A6/0x1D7AC (zona wrappers 0x1Dxxx) sigue como candidato real de
uso en cifrado; su desglose queda pendiente (próxima unidad).

Oráculo tools/jni_u462_audit.py: TODO CONFORME.

## 38. Corrección final: KEY_STR_4 no tiene uso en cifrado (u463)

Enmienda a §34/§37: el sitio 0x1D7A6/0x1D7AC (función 0x1D71C-0x1D816)
es IDÉNTICO al de §37: bladeLevel(0x14,0x96,0x11) @0x1D796,
sub_69228 @0x1D79C, sub_6C278(3) @0x1D7A2, sub_6C414(KEY_STR_4,
0x4B,0x1E,4) @0x1D7B0, sub_6C278(2) @0x1D7B6. Conclusión: LAS DOS
referencias de KEY_STR_4 son dibujo de texto en pantallas gemelas de
UI. El "uso en cifrado/firmado del save" de §34 queda TOTALMENTE
refutado; no hay uso de KEY_STR_4 como clave criptográfica identificado
(HIPÓTESIS: KEY_STR_4/KEY_STR_68 son etiquetas mostradas, p. ej. en
una pantalla de diagnóstico o entrada de código; sin refs la
KEY_STR_68 ni siquiera llega a dibujarse con este patrón).

Oráculo tools/jni_u463_audit.py: TODO CONFORME.

## 39. Referencias de save0/save1/save2/option (u464)

Patrón §29: solo save0 @0x74DFB tiene una referencia — ldr@0x1DC30/
add@0x1DC32 (zona 0x1Dxxx, UI). save1 @0x74E01, save2 @0x74E07 y
option @0x74E17: SIN referencias con el patrón. HIPÓTESIS consistente
con §26: los nombres save1/save2 se construyen por aritmética sobre
el literal base o vía "save%d" (sprintf en el load 0x4D9EC); "option"
puede usarse por otra vía. Marcado sin forzar.

Oráculo tools/jni_u464_audit.py: TODO CONFORME.

## 40. Init JNI (JNI_OnLoad) y ciclo de vida completo (u467)

Función 0x1C81C-0x1C8A0, SIN llamadores bl directos (invocada por el
loader como JNI_OnLoad): 
- GetEnv vía [vm+0x36C] (idx 219) @0x1C830-0x1C834.
- FindClass (+0x18, idx 6) @0x1C83C-0x1C840 con la clase
  "com/oddyarts/AurumBladeEXNative/Natives" (§31).
- ExceptionCheck (+0x54, idx 21) @0x1C848; si la clase es null ->
  __android_log_print(ERROR) y sale.
- Guarda la jclass en [r5,#4] con r5 = 0x1062D8: el bloque de la
  familia es el STRUCT en 0x1062D8 (env en +0, jclass en +4;
  §29/§30 decían "clase cacheada *(0x1062D8)" — precisión: el struct
  está en 0x1062D8 y la clase en su campo +4).
- Después llama bl 0x1C778 (wrapper setSecurityKey, §29) con la clave
  recibida como argumento (r2/r3 de JNI_OnLoad pasan a r0/r1).
- Cierra con __android_log_print(INFO, ...).

Ciclo de vida JNI completo: JNI_OnLoad (0x1C81C) -> struct
0x1062D8 (env+jclass) -> wrappers §29-§31 -> lluvia de llamadores
(§25/§32). Oráculo tools/jni_u467_audit.py: TODO CONFORME.

## 41. Slot de methodID compartido y doble env (u468)

Verificación a mano de saveData (0x1C0BC): usa el MISMO struct de la
familia 0x1062D8 (r4 = *(0x1C0C8+0xEA210) = 0x1062D8; env = [r4],
jclass = [r4,#4], coherente con §40) y un segundo env cacheado en
*(0x791EC) (lit 0x5D110 @0x1C180). El methodID resuelto se guarda con
str r0,[r7] donde r7 = *(0x1C108+0x5D0E8) = 0x791F0 — el MISMO slot
que removeData (§29). Conclusión: 0x791F0 es un slot GENÉRICO
compartido (cada wrapper re-resuelve y pisa el mid; no hay caché
por-nativo ahí). NOTA de honestidad: un barrido automático de slots
sobre el resto de wrappers produjo valores inválidos (patrón de
detección frágil) y fue DESCARTADO; solo se publican los dos slots
verificados instrucción a instrucción (removeData, saveData).

Oráculo tools/jni_u468_audit.py: TODO CONFORME.

## 42. checkNetworkStatus: wrapper 0x1C704, confirma el modelo (u471)

Desglose a mano del wrapper de checkNetworkStatus: la función real es
0x1C704-0x1C75A+ (el límite 0x1C6F0 de §29 era la cola de la función
anterior; corregido). Verificado: struct familia *(0x1C70C+0xE9BCC) =
0x1062D8 (env +0), env2 *(0x1C71A+0x5CAD2) = 0x791EC,
GetStaticMethodID (0xE2->0x1C4) con nombre 0x1C736+0x581B1 = 0x748E7
"checkNetworkStatus" y firma 0x1C738+0x581C2 = 0x748FA "()I" — devuelve
INT (estado de red), no bool. Guarda el mid en 0x1C742+0x5CAAE =
0x791F0: TERCER wrapper confirmado con el slot genérico (removeData,
saveData, checkNetworkStatus — §41 validado con 3 datos).

Oráculo tools/jni_u471_audit.py: TODO CONFORME.

## 43. isPlayingBGM: cuarta confirmación del modelo de wrapper (u472)

Desglose a mano de isPlayingBGM (0x1C4E0-0x1C53C): struct familia
0x1C4E8+0xE9DF0 = 0x1062D8; env2 0x1C4F6+0x5CCF6 = 0x791EC;
GetStaticMethodID con nombre 0x1C510+0x58384 = 0x74896
"isPlayingBGM" y firma 0x1C516+0x5838D = 0x748A3 "()Z"; mid guardado
en 0x1C526+0x5CCCA = 0x791F0 (cuarto wrapper con el slot genérico);
llamada vía CallStaticBooleanMethod (movs r3,#0xEA; lsls #1 -> 0x1D4).
El modelo §40/§41 queda validado con 4 wrappers independientes
(removeData, saveData, checkNetworkStatus, isPlayingBGM).

Oráculo tools/jni_u472_audit.py: TODO CONFORME.

## 44. Índice del bloque JNI de la jornada (u473, MODO CIERRE)

Resumen de §29-§43 para el COORD y el merge:
- §29 patrón de referencia strings + mapa 32 wrappers + removeData
  0x1C26C. §30 callWebView 0x1CE58. §31 censo región extendida:
  clase Natives 0x74AB8 + 4 nativos (rPI/vibradores/bitmap) + blob
  RSA completo. §32/§32bis llamadores + slot fijo rPI. §33 disparador
  vibración 0x60CBC. §34/§35 refs claves/UPLOAD (parcialmente
  refutado por §36). §36 UPLOAD/DOWN = UI. §37/§38 KEY_STR_4 = UI.
  §39 save0/save1/save2. §40 JNI_OnLoad 0x1C81C + struct 0x1062D8.
  §41 slot mid genérico 0x791F0 + env2 0x791EC. §42 checkNetwork-
  Status ()I. §43 isPlayingBGM ()Z. Modelo validado con 4 wrappers.
- Refutaciones registradas: §27 "0 referencias" (bug escáner),
  §31 HIPÓTESIS ruta rPI, §34 cifrado KEY_STR_4, §35 UPLOAD/DOWN
  nativos. Toda refutación con unidad de corrección propia.
- Oráculos de la jornada: 22 archivos tools/jni_u4XX_audit.py
  (u444-u468: 20, más u471/u472). Batería u469: 20/20 TODO CONFORME;
  u471/u472 verificados individualmente al crearse. Errata "21
  archivos" de la primera versión de §44 corregida aquí (u474).

## 45. El env compartido 0x791EC: 42 sitios (u476)

Barrido de pares ldr+add con target 0x791EC: 43 referencias — todas
las funciones JNI 0x1B08C-0x1CFA0 (los ~40 wrappers, cada una al
inicio: ldr r5,[pc]; add r5,pc; ldr r5,[r5] = env) más una en la capa
adaptadora 0x6C8AA. Modelo de doble env confirmado: JNI_OnLoad guarda
su env en el struct familia 0x1062D8+0, mientras que TODOS los
wrappers usan el env cacheado en *(0x791EC). Ninguna escritura (str)
al slot 0x791EC cerca de los sitios: su inicialización queda
pendiente (HIPÓTESIS: función de arranque temprana fuera del patrón
ldr+add o escritura directa; no forzada).

Oráculo tools/jni_u476_audit.py: TODO CONFORME.

## 46. 0x6C8A8: lado nativo del bitmap usa el env compartido (u477)

La función 0x6C8A8 (capa adaptadora, referencia a 0x791EC @0x6C8B0)
llama AndroidBitmap_getInfo (blx 0x1AE00 @0x6C8BA, verificado con
fase0_dis2) y solo LEE el env compartido: no es el init de 0x791EC.
Es el receptor nativo de createBitmapBuffer (§31): recibe el jobject
del Bitmap y extrae info/píxeles. Init de 0x791EC sigue pendiente
(HIPÓTESIS §45 sin cambios).

Oráculo tools/jni_u477_audit.py: TODO CONFORME.

### 45bis. Confirmación: 42/42 lecturas, 0 escrituras (u479)

Ampliada la ventana a ±8 instrucciones alrededor de los 42 sitios:
TODOS son ldr (lectura del env), NINGUNO str. El init de *(0x791EC)
está fuera del rango 0x10000-0x74000 o usa otra vía (escritura
directa / relocations). La HIPÓTESIS de §45 queda reforzada, sin
forzar.

### 47. Barrido completo del binario: init de 0x791EC no presente (u480)

Barrido adicional 0x74000-0x77A9C (fin de los segmentos; el escáner
anterior solo cubría 0x10000-0x74000): CERO pares ldr+add hacia
0x791EC/0x791F0/0x1062D8. Conclusión: el código del binario NO
inicializa el env compartido con el patrón estudiado; queda
escritura directa Thumb-2 (movw/movt) o relocations en carga como
vías restantes (HIPÓTESIS, pendiente de otra unidad).

Oráculo tools/jni_u480_audit.py: TODO CONFORME.

### 47bis. Vía movw/movt también descartada (u481)

Barrido de la secuencia movw rX,#0x91EC (0xF649, imm3=1, imm8=0xEC)
+ movt rX,#0x0079 en todo el binario: CERO resultados. La búsqueda
estática del init de 0x791EC queda AGOTADA (ldr+add: 0; movw/movt:
0; cola del binario: 0). Única vía restante: relocations en carga,
fuera del alcance del análisis estático. El enigma del init del env
compartido queda registrado como ABIERTO para una unidad futura con
la .so en ejecución o el análisis de relocations.

## 48. getLocalizedStr: modelo confirmado y log NOVM verificado (u483)

Desglose a mano de getLocalizedStr (0x1CC74-0x1CD84): struct familia
0x1CC80+0xE9658 = 0x1062D8 (env = [r5], jclass = [r5,#4]); env2
0x1CCA2+0x5C54A = 0x791EC. Si el env es NULL -> __android_log_print
(INFO) con formato 0x1CC90+0x57F27 = 0x74BB7
"getLocalizedString() - JNI-NOVM:%s" (el string de §31 verificado
como parte de ESTA función) y devuelve 0. Quinta confirmación
independiente del modelo de wrapper (§40-§43).

Oráculo tools/jni_u483_audit.py: TODO CONFORME.

### 44bis. Ampliación del índice (u484, MODO CIERRE)

Completando §44: §45/§45bis env compartido 0x791EC (42 lecturas, 0
escrituras; init agotado en estático, abierto). §46 receptor nativo
del bitmap 0x6C8A8. §47/§47bis barrido completo del binario sin init.
§48 getLocalizedStr + log NOVM — QUINTA confirmación del modelo de
wrapper. Oráculos de la jornada: 28 archivos (u444-u483), 27/27 en
batería extendida u482 + u483 verificado individualmente.

Oráculo tools/jni_u484_audit.py: TODO CONFORME.

## 49. getFileSize: sexta confirmación del modelo (u485)

Desglose a mano de getFileSize (0x1C304-0x1C37E+): struct familia
0x1C30E+0xE9FCA = 0x1062D8; env2 0x1C31A+0x5CED0 = 0x791EC; nombre
0x1C33A+0x58511 = 0x7484B "getFileSize"; firma 0x1C33C+0x584AD =
0x747E9 "(Ljava/lang/String;)I"; mid guardado en 0x1C344+0x5CEAC =
0x791F0 (sexto con el slot genérico); NewStringUTF para el argumento.
Modelo §40/§41 validado con 6 wrappers independientes.

Oráculo tools/jni_u485_audit.py: TODO CONFORME.

## 50. Estado final del modelo JNI (u487, cierre de jornada)

Modelo del wrapper JNI validado en 6 wrappers independientes (quinta: getLocalizedStr u483; sexta: getFileSize u485):

1. `ldr rX,[pc,#imm]` carga offset literal; `add rX,pc` con **pc = insn_add + 4** resuelve el dato.
2. `r5 = env` compartido en 0x791EC (42 sitios, todos ldr, 0 str — init por relocations, ABIERTO).
3. `r4 = jclass` de "com/oddyarts/AurumBladeEXNative/Natives" (guardado en 0x1062DC por JNI_OnLoad 0x1C81C, §40).
4. `ldr rX,[r4,#0]` vtable de jclass; GetStaticMethodID/GetStatic*Method/CallStatic*Method/DeleteLocalRef con offsets vtable verificados (§29, §31, §32, §41).
5. Slot methodID genérico compartido en 0x791F0 (§41).

Oráculos: 47 scripts tools/jni_uXXX_audit.py, corredor consolidado tools/jni_bateria_total.py = **47/47 TODO CONFORME** (u486).

Enigmas abiertos (para la próxima sesión):
- Inicialización de env 0x791EC: no aparece movw/movt/ldr+add escritor en el binario → relocations en carga.
- stopVibrator 0x1C9D8 sin bl directo: posible llamada indirecta o vía tabla.
- KEY_STR_68 sin refs criptográficas (u462-u463: refs de dibujo de texto).
- Desglose de clases Java restantes más allá de Natives y la clase compartida del ranking.

## 51. Cierre del enigma stopVibrator (u488)

- **Cero literales**: ningún wrapper de la familia JNI (startVibrator 0x1C968, stopVibrator 0x1C9D8, requestPurchaseItem 0x1C8C4, checkNetworkStatus 0x1C704, isPlayingBGM 0x1C4E0, createBitmapBuffer 0x1CBD8) aparece como palabra de 4 bytes en .text 0x1000-0x77A9C. Todo llamador nativo usa `bl` directo, nunca pools.
- **stopVibrator 0x1C9D8: cero `bl`** en todo .text → NO tiene llamador nativo. Es punto de entrada JNI invocado solo desde Java. ENIGMA CERRADO.
- **Corrección honesta de u455**: el `bl` a startVibrator está en **0x60CEC**, no 0x60CBC; 0x60CBC es la ENTRADA de la función triple gate (§33). Único sitio, verificado por censo.
- Estructura del gate (fase0_dis2 0x60CBC-0x60CF4): pendiente==0 → salida; setting(int8)<=0 → salida; estado *(0x79D28)≠0 → `bl startVibrator` @0x60CEC; estado==0 → `bl helper 0x60CA0` @0x60CE6 → solo resetea flags (`movs r2,#0; strb r2,[pendiente]; str r2,[estado]; bx lr`), SIN llamada JNI.
- El helper 0x60CA0 es compartido: 11 llamadores en .text.

## 52. Relocations e inicialización del env — enigma REDUCIDO (u489)

- **.rel.dyn**: 833 relocs, tipos {R_ARM_RELATIVE(23): 830, tipo21: 3}. **.rel.plt**: 80 R_ARM_JUMP_SLOT.
- Los slots **0x791EC y 0x791F0 tienen reloc tipo 23** con addends 0x202620 y 0x202624: en carga el linker escribe `*(0x791EC) = base+0x202620` y `*(0x791F0) = base+0x202624`. La inicialización de los slots SÍ viene de relocations (primera mitad del enigma, RESUELTA).
- Destino y struct familia (**0x1062D8** incluida) están en **.bss** del PT_LOAD va=0x790C4: filesz termina en 0x1062D4, memsz en 0x202629. Ninguna existe en el fichero; se rellenan en runtime.
- Censo de pares `ldr rX,[pc]+add rX,pc`: **42** resuelven 0x791EC, **40** resuelven 0x791F0, **43** resuelven 0x1062D8, **CERO** resuelven 0x202620/0x202624 → no hay escritor pc-rel directo de las celdas bss.
- Wrapper getFileSize 0x1C304: `r6 = 0x1C30E+0xE9FCA = 0x1062D8` (struct familia), `r0 = [r6]`, `r5 = *(0x791EC)`, `r1 = r5`, `blx [vtable(r0)+0x10]`, luego `env = [r5]`. Con vtable JavaVM idx 4 = +0x10 el patrón encaja con **AttachCurrentThread(vm, &celda_bss, 0)** — HIPÓTESIS marcada, no verificada.
- Estado del enigma: slot inicializado por relocation (RESUELTO) + celda bss rellenada en runtime sin escritor pc-rel (quién la escribe: probablemente AttachCurrentThread u otra vía indirecta — ABIERTO-PARCIAL).

## 53. Inventario de la superficie JNI exportada (u491)

- .dynsym: **2505 símbolos**, exactamente **14** empiezan por `Java_`.
- Los 14 son puntos de entrada **Java→Nativo** de la clase `com/oddyarts/AurumBladeEXNative/Natives` — la misma que JNI_OnLoad registra en FindClass (§40). Coherencia total del catálogo.
- Lista: nativeStart, ndkCloseSocket, ndkKeyPress, ndkKeyRelease, ndkKeyRepeat, ndkOpenGLDraw, ndkOpenGLInit, ndkResultPurchaseInt, ndkResultPurchaseStr, ndkResumeStatus, ndkSurfaceChanged, ndkTouchDrag, ndkTouchPress, ndkTouchRelease.
- Dirección contraria (Nativo→Java vía env 0x791EC/struct 0x1062D8) son los wrappers 0x1Cxxx de §29-§49: la superficie JNI queda cerrada por ambos lados.

## 54. CORRECCIÓN: 0x1C81C es nativeStart, no JNI_OnLoad (u492)

- **NINGÚN símbolo de .dynsym contiene "OnLoad"**: la librería **no exporta JNI_OnLoad**. El callback automático del loader no existe aquí.
- `Java_..._Natives_nativeStart` vale **0x1C81D** (Thumb → función en **0x1C81C**): exactamente la función que u467/u470/§40 etiquetaron como "JNI_OnLoad".
- La cadena verificada en u467 (llamada vía [r0]+0x36C, FindClass de la clase Natives, ExceptionCheck, jclass → 0x1062DC, llamada a 0x1C778 con la clave recibida) pertenece a **nativeStart**: inicialización EXPLÍCITA invocada desde Java con la clave como argumento, no callback de carga. Las codificaciones de u467 siguen en pie; el nombre de función era semántica inferida y queda corregida.
- Los 14 exports Java_* (§53) no cambian.

## 55. Imports de .dynsym — dependencia de motor externo (u494)

- .dynsym: 2505 entradas = **2423 definidas + 81 indefinidas (imports)**.
- **29 imports GL***: OpenGL ES 1.x + extensiones OES (framebuffers/renderbuffers).
- **9 imports del motor**: GL_CreateDataMultiTextTexture, GL_DrawTexture, GL_DrawTextureEX, GL_GetRotate, GL_GetTextureHeight, GL_MakeTexture, GRP_DrawSubImage, JNI_CreateANSITextImage, JNI_GetResourceData — **viven en OTRA librería del juego**: la lógica de render, recursos y datos está fuera de este .so.
- **4 imports de soporte**: decodeDataWithKey, encodeDataWithKey, getLocalizedString, setLocaleType — el cifrado de datos y la localización residen en el motor externo (explica por qué getLocalizedStr del wrapper es puente, §48).
- **8 imports de red**: NET_TCPConnect1, connect, socket, close, select, getsockopt, fcntl, connect_nonblocking (mangled).
- 3 entradas Java_* aparecen también como indefinidas (ndkOpenGLDraw, ndkResultPurchaseStr, ndkSurfaceChanged): duplicados de .dynsym; las 14 definidas de §53 no cambian.

## 55-bis. CORRECCIÓN de §55: parse correcto de .dynsym (u497)

- ERROR de u494: el parse `"<6I"` leía 24 bytes por entrada de 16 (Elf32_Sym = `<IIIBBH`: name, value, size, info, other, shndx de 2 bytes) y clasificaba mal definidos/indefinidos.
- **Cifras correctas**: 2505 entradas = **2422 definidas + 82 indefinidas**.
- **CERO Java_* indefinidas**: las 14 entradas (§53) son todas definidas (shndx=7, .text). Los "3 duplicados" de u494 eran artefacto del desalineo.
- **CERO imports del "motor"**: GL_*/GRP_*/JNI_GetResourceData/decodeDataWithKey/encodeDataWithKey/getLocalizedString/setLocaleType están **DEFINIDAS en este .so** — la lógica de render, recursos, cifrado y localización SÍ está aquí. La tesis del "motor externo" de §55 queda RETRACTADA.
- Imports reales (82): **39 gl*** (OpenGL ES 1.x + OES), **3 AndroidBitmap** (getInfo/lockPixels/unlockPixels), **9 red** (socket, connect, close, select, getsockopt, fcntl, send, recv, inet_addr), `__android_log_print`, y libc/unwind (malloc, free, memcpy, memset, strcpy, strcmp, strcat, strlen, strncpy, strtok, sprintf, printf, atoi, abort, exit, time, localtime, gettimeofday, lrand48, srand48, raise, __cxa_*, __stack_chk_*, __gnu_unwind*, __aeabi_* etc.).

## 56. GOT de los imports de red (u499)

Entradas .rel.plt (R_ARM_JUMP_SLOT) de los 9 imports de red, para futuros xrefs de llamadores:

| import | GOT |
|---|---|
| fcntl | 0x79FC4 |
| connect | 0x79FC8 |
| select | 0x79FD0 |
| getsockopt | 0x79FD4 |
| close | 0x79FD8 |
| socket | 0x79FDC |
| send | 0x79FE4 |
| recv | 0x79FE8 |
| inet_addr | 0x79FE0 |

## 57. Llamadas a imports de red: vía PLT, no vía GOT pc-rel (u500)

- Existe .plt con .rel.plt de 80 R_ARM_JUMP_SLOT.
- **CERO** pares `ldr rX,[pc]+add rX,pc` en .text 0x1000-0x77A9C resuelven a las GOT de los 9 imports de red (0x79FC4-0x79FE8): los llamadores no acceden al GOT por pc-rel Thumb — pasan por los stubs PLT (codificación ARM, desensamblaje pendiente para la próxima sesión).

## 58. Sanidad ELF base (u504)

- Magic \x7fELF, clase ELF32, little-endian, versión 1.
- e_type = ET_DYN (3), e_machine = ARM (40), e_flags = 0x05000000 (EABI v5).
- 7 program headers (e_phentsize 32), 2 PT_LOAD.

## 59. Censo de strings JNI (u506)

- **31 helpers `JNI_*`** consecutivos en 0xa2a2-0xa5a6 (tags del motor): CreateImage, CreateSubImage, CreateDataImage, UTF/ANSI text, GetResourceData/Size, SaveData/LoadData/RemoveData/GetDataSize, BGM (Load/Release/Start/IsPlaying/Stop), EffectSound (load/play/stopAll), Start/StopVibrator, GetPhoneNumber, GetPhoneModel, CreateBitmapImage.
- **13 logs `JNI-NOVM`** en 0x74351-0x74bb7, incluida `getLocalizedString() - JNI-NOVM:%s` @0x74bb7 (verificada en u483).
- Total de strings que empiezan por `JNI_`: **41** = 31 helpers + 10 logs de imagen (0x74351-0x74728).
- `libjnigraphics.so` @0x14879: dependencia para Bitmap (createBitmapBuffer §32).

## 60. getFileSize entre los 42 lectores del slot env (u508)

- El censo de 42 pares que resuelven 0x791EC (u489) incluye el par del wrapper getFileSize (ldr @0x1C312, add @0x1C318, u485) y el primer sitio (0x1b08c, 0x1b092).
- Patrón de doble indirección idéntico en ambos: `ldr r5,[r5]` @0x1b094 y @0x1c31a (0x682D).

## 61. Helpers "externos" definidos en este .so (u512)

Las 10 funciones que u494 clasificó mal como imports están DEFINIDAS aquí (shndx=7, .text):

- **getLocalizedString 0x1CC75** (Thumb → 0x1CC74): exactamente el "wrapper getLocalizedStr" de u483 — era el símbolo exportado, no un wrapper anónimo.
- JNI_GetResourceData 0x1BF05, JNI_CreateANSITextImage 0x1BA5D, setLocaleType 0x1CDB9.
- decodeDataWithKey 0x6E879, encodeDataWithKey 0x6E7BD (cifrado de datos, en este binario).
- NET_TCPConnect1 0x6B29D, GRP_DrawSubImage 0x69619, GL_DrawTexture 0x6D179, GL_CreateDataMultiTextTexture 0x6CC31.

## 62. Posición de los 14 Java_* en .dynsym (u515)

- Los 13 ndk* ocupan índices NO contiguos 23-49 (interpuestos con símbolos del motor); nativeStart va aparte en el índice 82.
- Orden exacto verificado lista a lista (2 checks).
## §5bis — Cruce de la vtable JNI: .so ↔ dex (lane BRAVO, 2026-12-16, re-hecha tras perderse el sandbox anterior [C13])

Método (evidencia directa en ambos extremos, sin inferencia):

- Lado nativo: `tools/jni_vtable_scan.py` (capstone, Thumb, símbolos `.dynsym`)
  desensambla `.text` función a función y extrae: (1) las llamadas JNIEnv
  reales (`ldr rX,[env_t,#off]` con offset por inmediato o por registro
  `movs/lsls` + `blx rX` posterior); (2) las cadenas referenciadas pc-rel
  (patrón `ldr rX,[pc,#imm]` + `add rX,pc` → cadena en `(addr_add+4)+word`).
- Lado Java: `docs/jni-dex/com/oddyarts/**` (jadx 1.5.1 sobre
  `extracted/classes.dex`, commit aparte como evidencia).
- Cruce: cada par (nombre de método, firma) referenciado junto a un
  `GetStaticMethodID` debe existir en el dex; cada `native` del dex debe tener
  símbolo `Java_*` único en el `.so`. Evidencia cruda completa:
  `docs/jni-dex/cruce_cadenas_so.txt`.

Resultado: **39/39 pares (método, firma) con receptor en el dex** ·
**14/14 métodos Java `native` con símbolo ELF exportado** · 42 funciones del
`.so` usan la vtable JNIEnv. Clase receptora de TODOS los GetMethodID:
`com/oddyarts/AurumBladeEXNative/Natives` (FindClass @0x74ab8, único class
descriptor referenciado desde la zona JNI 0x1b058-0x1d000).

### §5.1 Ruta nativa → Java (GetStaticMethodID → método de Natives.java)

Todas las llamadas son estáticas: `GetStaticMethodID @0x1C4` + `CallStatic*Method`.
Firma completa en la evidencia cruda; "qué hace" resumido del código dex citado.

| Wrapper ELF | ELF @ | Método Java | Firma (GetMethodID) | Llamada JNIEnv | Natives.java | Qué hace (dex) |
|---|---|---|---|---|---|---|
| JNI_CreateImage | 0x1b491 | createBitmapImage | (Ljava/lang/String;)Landroid/graphics/Bitmap; | NewStringUTF+CallStaticObjectMethod | :238 | decodifica asset de imagen a Bitmap (no aplica §3) |
| JNI_CreateDataImage | 0x1b699 | createDataImage | ([B)Landroid/graphics/Bitmap; | NewByteArray+CallStaticObjectMethod | :248 | decodifica bytes a Bitmap (no aplica §3) |
| JNI_CreateSubImage | 0x1b53d | createSubImage | (Ljava/lang/String;IIII)Landroid/graphics/Bitmap; | CallStaticObjectMethod | :258 | recorte de asset (no aplica §3) |
| JNI_CreateSubImageByImage | 0x1b601 | createSubImageByImage | (Landroid/graphics/Bitmap;IIII)Landroid/graphics/Bitmap; | CallStaticObjectMethod | :265 | recorte de Bitmap dado (no aplica §3) |
| JNI_CreateBitmapImage | 0x1cbd9 | createBitmapBuffer | (II)Landroid/graphics/Bitmap; | CallStaticObjectMethod | :234 | Bitmap vacío W×H, buffer de render (no aplica §3) |
| JNI_CreateUTFTextImage | 0x1b749 | createUTFTextImage | (Ljava/lang/String;II)Landroid/graphics/Bitmap; | NewStringUTF+CallStaticObjectMethod | :316 | render texto UTF→Bitmap (no aplica §3) |
| JNI_CreateUTFMultiTextImage | 0x1b809 | createUTFMultiTextImage | (Ljava/lang/String;IIIII)Landroid/graphics/Bitmap; | ídem | :269 | texto UTF multilínea (no aplica §3) |
| JNI_GetUTFTextWidth | 0x1b8d9 | getUTFStringWidth | (Ljava/lang/String;I)I | NewStringUTF+CallStaticIntMethod | :675 | métrica ancho texto (no aplica §3) |
| JNI_GetUTFMultiTextHeight | 0x1b995 | getUTFMultiStringHeight | (Ljava/lang/String;III)I | ídem | :651 | métrica alto multilínea (no aplica §3) |
| JNI_CreateANSITextImage | 0x1ba5d | createANSITextImage | ([BII)Landroid/graphics/Bitmap; | NewByteArray+CallStaticObjectMethod | :148 | render texto ANSI byte[] (no aplica §3) |
| JNI_CreateANSIMultiTextImage | 0x1bb3d | createANSIMultiTextImage | ([BIIIII)Landroid/graphics/Bitmap; | ídem | :94 | ANSI multilínea (no aplica §3) |
| JNI_GetANSITextWidth | 0x1bc2d | getANSIStringWidth | ([BI)I | NewByteArray+CallStaticIntMethod | :351 | métrica ancho ANSI (no aplica §3) |
| JNI_GetANSIMultiTextHeight | 0x1bd01 | getANSIMultiStringHeight | ([BIII)I | ídem | :331 | métrica alto ANSI (no aplica §3) |
| getUTFSTR | 0x1bde1 | getUTFString | ([B)[B | CallStaticObjectMethod+GetByteArrayElements | :664 | recodifica bytes ANSI→UTF |
| JNI_GetResourceData | 0x1bf05 | getResourceData | (Ljava/lang/String;)[B | NewStringUTF+CallStaticObjectMethod+GetByteArrayElements/Release | :560 | lee asset crudo a byte[] |
| JNI_GetResourceSize | 0x1c009 | getResourceSize | (Ljava/lang/String;)I | NewStringUTF+CallStaticIntMethod | :612 | tamaño de asset |
| JNI_SaveData | 0x1c0bd | saveData | (Ljava/lang/String;[BI)Z | NewStringUTF+NewByteArray+CallStaticBooleanMethod | :865 | escribe archivo interno (save) |
| JNI_LoadData | 0x1c191 | loadData | (Ljava/lang/String;)[B | NewStringUTF+CallStaticObjectMethod+GetByteArrayElements | :712 | lee archivo interno (load) |
| JNI_RemoveData | 0x1c26d | removeData | (Ljava/lang/String;)Z | NewStringUTF+CallStaticBooleanMethod | :844 | borra archivo interno |
| JNI_GetDataSize | 0x1c305 | getFileSize | (Ljava/lang/String;)I | NewStringUTF+CallStaticIntMethod | :424 | tamaño de archivo interno |
| JNI_LoadBGMResource | 0x1c399 | loadBGMResource | (I)V | CallStaticVoidMethod | :708 | prepara track BGM por índice |
| JNI_ReleaseBGMResource | 0x1c409 | releaseBGMResource | ()V | CallStaticVoidMethod | :840 | libera BGM |
| JNI_StartBGMSound | 0x1c471 | startBGMSound | (Z)V | CallStaticVoidMethod | :858 | play/pause BGM |
| JNI_IsPlayingBGMSound | 0x1c4e1 | isPlayingBGM | ()Z | CallStaticBooleanMethod | :704 | estado BGM |
| JNI_StopBGMSound | 0x1c555 | stopBGMSound | ()V | CallStaticVoidMethod | :822 | para BGM |
| JNI_loadEffectSound | 0x1c5bd | loadEffectSound | (I)V | CallStaticVoidMethod | :760 | carga SFX por índice (SoundPool) |
| JNI_PlayEffectSound | 0x1c62d | playEffectSound | (I)V | CallStaticVoidMethod | :826 | reproduce SFX |
| JNI_StopAllEffectSound | 0x1c69d | stopAllEffectSound | ()V | CallStaticVoidMethod | :914 | para todos los SFX |
| checkNetworkStatus | 0x1c705 | checkNetworkStatus | ()I | CallStaticIntMethod | :75 | ConnectivityManager: WiFi/datos (red, no portear [C11]) |
| setSecurityKey | 0x1c779 | setSecurityKey | (Ljava/lang/String;)V | NewStringUTF+CallStaticVoidMethod+DeleteLocalRef | :902 | clave RSA de licencia (cadena @0x7492f) |
| requestPurchase | 0x1c8c5 | requestPurchaseItem | (Ljava/lang/String;I)V | NewStringUTF+call@0x1C8+DeleteLocalRef | :848 | delega en MainActivity.a(str) (billing, red) |
| JNI_StartVibrator | 0x1c969 | startVibrator | (I)V | CallStaticVoidMethod | :910 | vibra N ms |
| JNI_StopVibrator | 0x1c9d9 | stopVibrator | ()V | CallStaticVoidMethod | :933 | cancela vibración |
| JNI_GetPhoneNumber | 0x1ca41 | getPhoneNumber | ()[B | CallStaticObjectMethod+GetByteArrayElements | :529 | TelephonyManager (con permiso/airplane checks) |
| JNI_GetPhoneModel | 0x1cb0d | getPhoneModel | ()[B | ídem | :521 | `Build.MODEL` a bytes |
| getLocalizedString | 0x1cc75 | getLocalizedStr | (Ljava/lang/String;)[B | NewStringUTF+CallStaticObjectMethod | :470 | localización por locale (ko_KR @0x74beb, ja_JP @0x74bf4) |
| callWebView | 0x1ce59 | callWebView | (ILjava/lang/String;)Z | NewStringUTF+CallStaticBooleanMethod | :69 | WebView in-app (compra/página) |
| callWebBrowser | 0x1cef1 | callWebBrowser | (Ljava/lang/String;)Z | ídem | :63 | navegador externo (http://m.facebook.com/AurumBlade @0x74c2f) |
| callSystemPopup | 0x1cf8d | callPopup | (Ljava/lang/String;)Z | ídem | :57 | popup de sistema |

Quirk anotado (evidencia, no inferencia): `requestPurchase @0x1c8c5` invoca el
método por el slot `0x1C8` (`CallStaticObjectMethod`, sitio `0x1c932`,
`movs r4,#0xE4; lsls r4,r6` con r6=1) aunque `requestPurchaseItem` es `void`;
el `.so` descarta el retorno. Mismo slot 0x1C8 correcto en los getters que
devuelven `byte[]` (GetPhoneNumber/GetPhoneModel/getUTFSTR/LoadData/etc.).

### §5.2 Ruta Java → nativa (declaraciones `native` ↔ símbolos ELF)

Los 14 `native` de `Natives.java` (:945-:969) tienen receptor exportado único
en el `.so` (tabla completa en la evidencia cruda §4):

| Método Java `native` | ELF @ | Tamaño |
|---|---|---|
| ndkOpenGLInit | 0x1b2f1 | 72 B |
| ndkSurfaceChanged | 0x1b339 | 96 B |
| ndkOpenGLDraw | 0x1b399 | 34 B |
| ndkTouchPress / ndkTouchRelease / ndkTouchDrag | 0x1b3bb / 0x1b3c7 / 0x1b3d3 | 12 B c/u |
| ndkKeyPress / ndkKeyRelease / ndkKeyRepeat | 0x1b3df / 0x1b3e1 / 0x1b3e3 | 2 B c/u (tail-call a handler común) |
| ndkCloseSocket | 0x1b3e5 | 2 B |
| ndkResultPurchaseInt | 0x1b3e7 | 14 B |
| ndkResultPurchaseStr | 0x1b3f5 | 104 B |
| ndkResumeStatus | 0x1b45d | 2 B |
| nativeStart | 0x1c81d | 168 B |

`nativeStart @0x1c81d` es el arranque del hilo de juego (recibe w,h de
surface); `ndkOpenGLInit/ndkOpenGLDraw` son el bucle de render; los touch/key
alimentan el estado de entrada ya trazado en SUBSISTEMAS.md. Los wrappers
`JNI_Create*`/texto (§5.1, filas marcadas "no aplica §3") NO se portean: el
port los sustituye globalmente con raylib (raster.c/grp.c).

## §6 Ruta de callbacks Java → nativa: quién y cuándo (lane BRAVO, plan §2 paso 2, reloj ~59 min)

Evidencia: dex decompilado `docs/jni-dex/com/oddyarts/**` (citas
archivo:línea). Completa la mitad que faltaba del paso 2 del plan (§2):
"el dex dice qué les pasa y cuándo" a los receptores nativos de §5.2.

### §6.1 Cadena de render y superficie

- `x` (x.java) extends GLSurfaceView: ctor `setEGLContextClientVersion(1)`
  (:18) + `new w(context, activity.a(), activity.b())` (:19) +
  `setRenderer(this.a)` (:20). Creada por AurumBladeEXNativeActivity
  (campo `j`, AurumBladeEXNativeActivity.java:282).
- `w` (w.java) implements GLSurfaceView.Renderer:
  - onSurfaceCreated (:73-79) → `ndkOpenGLInit(sourceDir del APK via
    PackageManager (:75), a(gl10))` — el 2º arg es el flag GL_OES_
    framebuffer_object (w.java:22, glGetString 7939).
  - onSurfaceChanged (:68-70) → `ndkSurfaceChanged(w, h)`.
  - onDrawFrame (:53-66) → `ndkOpenGLDraw()` con PACING JAVA: mide
    currentTimeMillis antes/después y si el frame duró < 50 ms hace
    Thread.sleep(50−d) (:57-61, sleep :60) — **techo de ~20 FPS impuesto por la
    capa Java**. FIDELIDAD: el port debe replicar el techo (o
    documentar la divergencia) porque el timing del juego original
    corre a 20 FPS.
- `nativeStart(w, h)` (Natives.java:41): se llama al FINAL del ctor de
  Natives (:29-42), DESPUÉS de crear m_cBGMPlayer (p), m_cEffectPlayer
  (r), m_anEffectSoundID[32]=-1, m_cVib (Vibrator) y m_cNet (q). El
  ctor de Natives lo invoca el ctor de w (w.java:10), que lo invoca el
  ctor de x (:19). Orden exacto del arranque documentado.

### §6.2 Touch (única entrada viva) y teclado (muerta en el dex)

- `y` (y.java) implements View.OnTouchListener, registrado en x.a()
  (x.java:24, setOnTouchListener). onTouch (:13-43) despacha por
  action: 0 (ACTION_DOWN) → `w.a(0, x, y)`; 1 (UP) → `w.b(flag, x, y)`;
  2 (MOVE) → loop `i < pointerCount && i <= 1` → `w.c(flag, x, y)`
  (drag de hasta 2 punteros); 5 (POINTER_DOWN) y 6 (POINTER_UP) con
  gate `pointerCount <= 2` → a/b. Flag = `this.a.c != pointerId(...) ?
  1 : 0` (rastreo del puntero primario, campo c de x). Coordenadas
  (int) getX/getY crudas (sin escala — el .so hace el mapping).
  w.a/b/c(int,int,int) → ndkTouchPress/Release/Drag (w.java:32-50).
- **Teclado sin call-sites**: w.a/b/c(int) → ndkKeyPress/Release/Repeat
  (w.java:28-46) existen, pero el barrido del paquete
  com/oddyarts/** da 0 invocaciones (no hay onKeyDown ni KeyEvent en el
  dex; solo onKeyUp :307-316 que maneja la tecla 4 BACK → diálogo de
  salida). Ruta de teclado MUERTA en el lado Java: el juego es
  touch-only. HIPÓTESIS descartable solo con A/B visual; el dex es
  evidencia directa.
- `ndkResultPurchaseInt` (Natives.java:959): declarado `native` pero
  **0 call-sites en com/oddyarts/**** — declaración muerta del lado
  Java (el receptor ELF existe, 0x1b3e7, y queda trazado en §5.2).

### §6.3 Ciclo de vida, salida y compra

- Resume: AurumBladeEXNativeActivity :336 y :356 →
  `Natives.resumeGame()` (Natives.java:853-859): gate m_bCheckPlayingBGM
  → `ndkResumeStatus()` (:855) + releaseBGMResource + loadBGMResource +
  startBGMSound(true).
- Salida: diálogo "EXIT_GAME" (Activity.j(), :125-135) con botones
  j.java/k.java/l.java y Activity:299 → `Natives.exitGame()`
  (Natives.java:938-943): stopBGMSound → `ndkCloseSocket()` (:939) →
  moveTaskToBack + finish + Process.killProcess(myPid()).
- Compra: `g` (g.java) implements IAB consumo (a.a.k): en éxito
  (:21-24) → `ndkResultPurchaseStr(rVar.d().getBytes())` (:23). El
  disparador de la compra es Natives.requestPurchaseItem (Natives.java
  :926-929) → m_cMainActivity.a(str) (Activity.a(String) :144-150 →
  flujo IAB) — cierra el círculo con el quirk requestPurchase @0x1c8c5
  de §5.1 (slot CallStaticObjectMethod 0x1C8).

### §6.4 Estado

Paso 2 del plan (§2) CERRADO con evidencia dex+ELF en ambos extremos.
Paso 3 (oráculo visual A/B) sigue abierto — requiere emulador/dispositivo,
fuera del sandbox. Fidelidad nueva accionable para el port: techo de
20 FPS de onDrawFrame (§6.1) y touch crudo sin escala (§6.2).
