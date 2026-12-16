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

## §5 Cruce de la vtable JNI: .so ↔ dex (lane BRAVO, 2026-12-16, re-hecha tras perderse el sandbox anterior [C13])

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
