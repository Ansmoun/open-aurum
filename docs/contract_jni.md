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
