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
