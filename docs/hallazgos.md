# Hallazgos técnicos — AurumBladeEX

Documento vivo. Registra estructura, formatos y comportamiento observado del
APK original. Toda afirmación sin marcar como CONFIRMADO debe tratarse como
hipótesis pendiente de validación.

---

## 1. Metadatos del APK

| Campo | Valor |
|---|---|
| Paquete | `com.oddyarts.AurumBladeEXNative` |
| Versión | `1.0.2` |
| Build | `20261023-192215` |
| SHA-256 | `0690fd785099a1b0ba78f2451f298080301b8ed40b938a0c73cc0b4c0d336e63` |
| Motor | Nativo (NDK), binario propietario |
| Capa Java | Android shell (Activity, GLSurfaceView, support-v4) |

El bytecode Dalvik (`classes.dex`, 409 KB) no contiene paquetes `com.oddyarts`
en los primeros 40 símbolos inspeccionados. La lógica de juego reside en la
biblioteca nativa.

---

## 2. Biblioteca nativa

Ruta: `extracted/lib/armeabi/libGameNDKLIB.so`

| Propiedad | Valor |
|---|---|
| Formato | ELF 32-bit LSB, ARM, EABI5 |
| Estado | stripped (tabla `.symtab` ausente) |
| Símbolos dinámicos | 2422 exportados, nombres legibles |
| Tamaño | 1.1 MB |
| ABI soportadas | solo `armeabi` (ARMv5/ARMv7 32-bit) |

**Implicación:** el APK no instala en dispositivos ARM64 con ABI de 32 bits
deshabilitada. El Redmi Note 11 conserva soporte `armeabi-v7a`, por lo que
ejecuta el original. Cualquier port debe compilarse en `arm64-v8a` como mínimo.

**Implicación secundaria:** los 2422 símbolos dinámicos con nombres semánticos
(`BGM_LoadResource`, `JNI_CreateImage`, `BLADE_DATA`, `CASHSHOP_ITEM_DATA`,
`BOSS_PATTERN_MARDUK`, `EQUIP_ITEM_DROPRATE_FOR_BLADE_DUNGEON`, …) constituyen
un mapa del motor sin necesidad de análisis estático profundo. La tabla
`.dynsym` no fue eliminada por el proceso de strip.

---

## 3. Subsistemas del motor (inferidos de símbolos)

### 3.1 Audio
- `BGM_LoadResource`, `BGM_PlayMusic`, `BGM_StopMusic`, `BGM_PauseMusic`,
  `BGM_ResumeMusic`, `BGM_SetVolume`, `BGM_GetVolume`, `BGM_SetSoundSpeed`
- `AV_Init`, `AV_Destroy`
- `JNI_PlayEffectSound`, `JNI_IsPlayingBGMSound`, `JNI_LoadBGMResource`
- Formato único: MP3 (32 archivos en `res/sound/`). Sin OGG/WAV.

### 3.2 Sistema de archivos
- `FILE_LoadNSData`, `FILE_SaveNSData`, `FILE_GetResourceData`,
  `FILE_GetNSDataSize`, `FILE_FileExist`, `FILE_RemoveData`
- El prefijo `NS` (probablemente *Native Save* o *Native Storage*) sugiere
  una capa sobre `AAssetManager` (recursos empaquetados) y almacenamiento
  persistente (`SharedPreferences` o `SQLite` vía JNI).
- `CANT_SAVE_MAP_DATA` en símbolos indica soporte de guardado por mapa.

**Hallazgo adicional (§E del reporte format-verify3).** El análisis ligero de
símbolos y cadenas del `.so` revela un subsistema `NET_` (19 símbolos) y
cadenas asociadas al guardado remoto:

- `setSendSaveData`, `setNothingServerSaveData`, `getNothingServerSaveData`
- `uploadSaveDataTouch`, `downloadSaveDataTouch`
- `uploadSaveDataKey`, `downloadSaveDataKey`
- `successSaveFileUpload`, `successSaveFileDownload`
- `makeRecoverySaveData`, `m_bCheckServerSaveData`

**Implicación:** el juego original soporta guardado en la nube mediante un
servidor remoto (probablemente ya fuera de servicio). El remake debe
implementar guardado local robusto y, opcionalmente, un backend propio si se
desea preservar la característica multiplataforma.

### 3.3 Gráficos
- `GL_GraphicInit`, `GL_FontInit`, `GRP_Init`
- `BUFWIDTH`, `BUFHEIGHT` como constantes de resolución del framebuffer
- `GAMEAREA_HEIGHT`, `CX`, `CY` como referencias de layout
- Composición 2D por capas: cuerpo + cabeza + casco + armadura + arma principal
  + arma secundaria + escudo + botas + capa (`etclayer`) + efectos.

### 3.4 Puente JNI (interfaz Java ↔ nativo)
- `JNI_CreateImage`, `JNI_CreateSubImage`, `JNI_CreateSubImageByImage`,
  `JNI_CreateBitmapImage`, `JNI_CreateDataImage`
- `JNI_CreateANSITextImage`, `JNI_CreateANSIMultiTextImage`
- `JNI_CreateUTFTextImage`, `JNI_CreateUTFMultiTextImage`
- `JNI_GetANSITextWidth`, `JNI_GetANSIMultiTextHeight`,
  `JNI_GetUTFTextWidth`, `JNI_GetUTFMultiTextHeight`
- `JNI_GetPhoneModel`, `JNI_GetPhoneNumber`, `JNI_GetDataSize`,
  `JNI_GetResourceData`, `JNI_GetResourceSize`, `JNI_LoadData`

**Inferencia:** dos rutas de texto — ANSI (codificación legacy: Shift-JIS o
EUC-KR) y UTF (UTF-8/UTF-16). El motor soporta ambas en tiempo de ejecución.
La ruta ANSI se usa para japonés/coreano; la ruta UTF está disponible para
idiomas adicionales. La traducción a español puede enrutarse por UTF sin
alterar el código nativo, únicamente el recurso.

### 3.5 Datos de juego (tablas en `.so`)

Los siguientes símbolos exportados exponen tablas de configuración que
sobreviven al strip. Son la documentación de facto de las mecánicas:

- Progresión: `CLASS_BASE_STAT_DATA`, `CLASS_LEVEL_UP_STAT_DATA`,
  `CLASS_BASE_ITEM_DATA`, `CHAR_DATA`, `CHAR_NAME`
- Blade (mascotas/invocaciones): `BLADE_DATA`, `BLADE_NAME`, `BLADE_EXP_NAME`,
  `BLADE_SKILL_NAME`, `BLADE_SKILL_EXP`, `BLADE_SUMMON_DATA`,
  `BLADE_DUNGEON_DATA`
- Combate: `BASIC_COMBO_DATA`, `COMBO_ATTACK_DATA`, `COMBO_MOVE_DATA`,
  `COMBO_COUNT_DATA`, `COMBO_EFFECT_*`, `DUAL_WEAPON_PENALTY_DATA`,
  `DISTANCE_ENEMY_UNIT_SEARCH_DISTANCE`
- Jefes: `BOSS_PATTERN_CHAOSGOLEM`, `BOSS_PATTERN_FAKE_MARDUK`,
  `BOSS_PATTERN_GOBLINLORD`, `BOSS_PATTERN_MARDUK`, `BOSS_PATTERN_SIREN`,
  `BOSS_PATTERN_WOODENDESTRUCTOR`
- Alquimia: `ALCHEMY_RESEARCH_TITLE`, `ALCHEMY_RESEARCH_EXPLANATION`
- Cristales: `CRYSTAL_DUNGEON_DATA`, `CRYSTAL_OPTION_DATA`,
  `CRYSTAL_RECIPE_DATA`
- Habilidades: `ACTIVE_SKILL_DETAIL_DATA`, `ACTIVE_SKILL_TREE_DATA`,
  `ACTION_ATTACK_commonAct`
- Equipamiento: `EQUIP_RECIPE_DATA`, `EQUIP_RECIPE_NAME`,
  `EQUIP_NAME_100_BLADE`, `EQUIP_NAME_100_NORMAL`, `EQUIP_NAME_100_POWER`,
  `EQUIP_NAME_100_SUB`
- Drops por tipo de mazmorra: `EQUIP_ITEM_DROPRATE_FOR_BLADE_DUNGEON`,
  `EQUIP_ITEM_DROPRATE_FOR_EXP_DUNGEON`, `EQUIP_ITEM_DROPRATE_FOR_NORMAL`,
  `EQUIP_ITEM_DROPRATE_FOR_POWER_DUNGEON`,
  `EQUIP_ITEM_DROPRATE_FOR_SUB_DUNGEON`
- Opciones: `ARMOR_TYPE_OPTION_DATA`

### 3.6 Micropagos (objetivo: eliminar)

Símbolos que confirman la existencia de una tienda de pago en el binario
original:

- `CASHSHOP_ITEM_DATA`
- `ENGLISH_GEM_PREICE` (typo original de *price*)
- `ENGLISH_GEM_PRODUCTID`
- `ENGLISH_GEM_SHOP_DATA`

**Nota:** el prefijo `ENGLISH_GEM_*` sugiere que los datos de la tienda
están embebidos en el binario con localización inglesa, no solo en assets.
La eliminación de micropagos puede hacerse desde el nuevo motor sin tocar
el `.so` original; basta con no portar estos símbolos ni sus flujos.

---

## 4. Inventario de assets (`extracted/assets/res/`)

### 4.1 Conteo por tipo

| Recurso | Cantidad | Formato |
|---|---|---|
| Diálogo `diaData_#.dat` | 419 | binario, ver §6 |
| Diálogo `JDIADATA#.dat` | 419 | binario, japonés |
| Diálogo `EDIADATA#.dat` | 419 | binario, inglés |
| Mapas `mapData_#.dat` | 278 | binario, ver §6 |
| Efectos `effect_#.png` | 398 | PNG |
| Objetos de mapa `objImage_#.png` | 119 | PNG |
| Cuerpos: `bodyImage_#.png` + `bodyData_#.dat` | 115 + 115 | PNG + binario |
| Fondos `playing_#.png` | 74 | PNG |
| Armas: `swordImage_#.png` + `swordData_#.dat` | 61 + 61 | PNG + binario |
| Cabezas: `headImage/headData` | 55 + 55 | PNG + binario |
| Armaduras: `armorImage/armorData` | 55 + 55 | PNG + binario |
| Base UI `base_#.png` | 51 | PNG |
| Escudos `shieldData_#.dat` | 47 | binario |
| Partículas `particle_#.png` | 37 | PNG |
| BGM `#.mp3` | 32 | MP3 |
| Arma secundaria: `righthandImage/righthandData` | 25 + 25 | PNG + binario |
| Tilesets `tileSet_#.dat` | 22 | binario |
| Resultados `resultimage_#.png` | 22 | PNG |
| Arma secundaria: `lefthandData` | 20 | binario |
| Botas: `bootsImage/bootsData` | 18 + 18 | PNG + binario |
| Efectos UI `effects_#.png` | 17 | PNG |
| Capas `etclayerData_#.dat` | 16 | binario |
| Escenas `cutsceneData_#.dat` | 16 | binario |
| Escudos `shieldImage_#.png` | 14 | PNG |
| Cascos: `helmetImage/helmetData` | 14 + 14 | PNG + binario |
| Emotes `emot_#.png` | 9 | PNG |
| Retratos de diálogo `dialogHead_#.png` | 8 | PNG (244×260, RGBA) |
| UI `open_#.png` | 7 | PNG |
| Iconos de ítem `itemicon_#.png` | 7 | PNG |
| Mano izquierda `lefthandImage_#.png` | 6 | PNG |
| Sombras `shadow_#.png` | 4 | PNG |
| Logos `logo#_#.png` | 4 | PNG |
| Iconos de habilidad `skillicon_#.png` | 3 | PNG |
| Fondos localizados `playing_#K.png` / `playing_#J.png` | 2 + 2 | PNG |
| Variantes `logo#.png` | 2 | PNG |
| Capas `etclayerImage_#.png` | 2 | PNG |
| Finales `end#.png` | 2 | PNG |
| Singleton `violence.png`, `alpha.png`, `shadow_sitem.png`, `shadow_normal.png` | 4 | PNG |
| Definiciones `*DefineData.dat` | 8 | binario, ver §6 |
| `setNameDefine.dat`, `animDataDefine.dat`, `font.dat` | 3 | binario/PNG |

Total PNG: 1137. Total DAT: 2012. Total MP3: 32.

### 4.2 Estructura de directorios

~~~
assets/res/
├── armorData/          armorImage/
├── bodyData/           bodyImage/
├── bootsData/          bootsImage/
├── cutsceneData/
├── diaData/
├── dialogHead/
├── etclayerData/       etclayerImage/
├── headData/           headImage/
├── helmetData/         helmetImage/
├── img/
│   ├── base/  effect/  effects/  emot/  itemicon/  open/
│   ├── particle/  playing/  shadow/  skillicon/  tmp/
├── lefthandData/       lefthandImage/
├── mapData/
├── objImage/
├── resultimage/
├── righthandData/      righthandImage/
├── shieldData/         shieldImage/
├── sound/
├── specialSave/
├── swordData/          swordImage/
└── tileSet/
~~~

`specialSave/` agrupa los archivos de definición del motor, no assets de
partida guardada. Es un directorio de esquemas de configuración.

---

## 5. Sistema de diálogo e idiomas

### 5.1 Tres conjuntos paralelos, mismo formato

Cada conjunto tiene exactamente 419 archivos y comparte la misma firma de
cabecera:

~~~
<offset: u16 LE> <length: u16 LE> <payload: N bytes> [<offset> <length> <payload> ...]
~~~

- `diaData/diaData_#.dat`: codificación pendiente de verificar. Candidata
  principal: EUC-KR (coreano). Los bytes `b3 cd`, `b8 b6 b8 a3`, `b5 ce c5 a9`
  son consistentes con sílabas Hangul en EUC-KR, no con Shift-JIS.
- `JDIADATA#.dat`: Shift-JIS. Confirmado por decodificación parcial.
- `EDIADATA#.dat`: **Shift-JIS que codifica texto inglés.** Los bytes `a1 af`
  y `a1 a6` corresponden al apóstrofo tipográfico y a los puntos suspensivos
  en Shift-JIS. Ejemplo confirmado en `EDIADATA255.dat`:
  `"Thank you. I\u2019m safe now because of you."`

### 5.2 Implicación para la traducción

El motor original usa una única ruta de renderizado de texto (Shift-JIS) para
los tres idiomas. El español requiere:

- **Opción A**: portar el renderizado a la ruta UTF del motor
  (`JNI_CreateUTFTextImage`). El símbolo existe, por lo que la infraestructura
  está presente aunque probablemente no se use en el binario original.
- **Opción B**: transcodificar los nuevos textos a Shift-JIS usando el
  subconjunto latino. Limitación: solo cubre caracteres occidentales básicos,
  sin acentos completos ni caracteres como `ñ` en todas las variantes. No
  recomendado.

La opción A es la vía correcta en el motor nuevo (LÖVE + FreeType, sin
restricciones de codificación).

### 5.3 Nombres base y variantes localizadas

Los archivos `playing_#.png` (74) no llevan sufijo de idioma: son fondos sin
texto incrustado. Los `playing_#K.png` y `playing_#J.png` (2 cada uno) son
las únicas variantes que contienen texto horneado y requieren localización
por idioma. Patrón extrapolable: si un recurso PNG contiene texto, se
acompaña de variantes con sufijo `K` (coreano) y `J` (japonés); el archivo
sin sufijo es la versión inglesa por defecto.

---

## 6. Formatos binarios (especificación parcial)

Todos los formatos son **little-endian**. Verificación pendiente de los
puntos marcados con `?`.

### 6.1 Archivos de diálogo (CONFIRMADO)

Los tres conjuntos comparten el mismo formato. Verificado empíricamente sobre
409/419 archivos que consumen exactamente hasta EOF con el esquema B descrito
abajo.

~~~
struct DialogFile {
    uint8 entry_count;
    Entry entries[entry_count];
};

struct Entry {
    uint8 speaker;    // 0x00 = protagonista
    uint8 flag;       // 0x00 en la mayoría, 0x01 en escenas multi-página
    uint8 length;     // payload en bytes (máx. 255)
    uint8 separator;  // siempre 0x00
    uint8 payload[length];
};
~~~

Codificación del payload:
- `diaData/diaData_#.dat` → EUC-KR (coreano)
- `JDIADATA#.dat`         → Shift-JIS (japonés)
- `EDIADATA#.dat`         → EUC-KR con texto en ASCII; las secuencias `A1 xx`
  son puntuación tipográfica (A1AF = ’, A1A6 = …). No es Shift-JIS.

Historial del descubrimiento:

1. Hipótesis inicial (H1): `[speaker:u8][len:u16 BE][sep:u8][payload:len]`.
   Funciona para 409 archivos porque su `flag` es `0x00` y el byte de len alto
   coincide con 0. Numéricamente equivalente a B cuando `flag == 0`.
2. Fallo en 413, 416, 418 y EDIADATA93. Análisis del hexdump de 418 reveló la
   estructura real: hay un byte de flag entre speaker y len. El byte tras el
   primer `?` de la primera línea es `00 00 1f 00` — la cabecera del segundo
   entry, no payload del primero.
3. Formato confirmado: B. La longitud del payload es `uint8`, no `uint16`. El
   máximo de texto por entrada es 255 bytes. Escenas con más texto usan
   múltiples entries.

Caso especial `EDIADATA93.dat`: 30 bytes, único archivo que no consume con
el esquema B. Su cabecera `00 1a 00 20` corresponde al esquema 3B
(`[speaker:u8][len:u8][sep:u8][payload:len]`), con `len=26` y payload
`" for the Goblin's glory! "`. El espacio inicial es atípico pero el contenido
es coherente con el contexto (una entrada de sabor sin interlocutor). Es el
único archivo del corpus que usa el esquema 3B; los 1256 restantes usan B.

Correspondencia entre idiomas: los tres conjuntos están numerados en paralelo.
El número N identifica la misma escena en los tres idiomas. Validado sobre
múltiples escenas: mismo `speaker` y misma cantidad de entries por escena.

### 6.2 `bodyData_#.dat` (18 bytes)

~~~
uint16 a;  uint16 b;  uint16 c;  uint16 d;
uint16 e;  uint16 f;  uint16 g;  uint16 h;  uint16 i;
~~~

Valores observados en `bodyData_68.dat`:
`0, 4, 2, 20, 32, 20, 32, 20, 32`

Hipótesis: pares `(x, y)` de dimensiones o offsets de sprites. El primer
valor `0` puede ser un índice o un padding.

### 6.3 `mapData_#.dat`

~~~
uint16 ancho;    // 0x0420 = 1056 en mapData_1.dat? verificar
uint16 alto;     // 0x0020 = 32
uint16 ...;      // resto de la cabecera, por determinar
uint8  tiles[ancho * alto];  // ? un byte por tile
~~~

`mapData_1.dat` comienza `04 20 20 00 20 20 02 00...`. El valor `0x0420`
= 1056 es demasiado grande para un ancho razonable. Posible alternativa: el
primer `uint16` es una versión o un total, y el ancho/alto vienen después.
Requiere correlación con `tileSet_#.dat` para confirmar.

### 6.4 `tileSet_#.dat`

Tamaño mínimo observado: 2 bytes (`tileSet_2.dat` = ASCII `9Z`). Sugiere
contenido textual o identificador corto. Requiere muestreo amplio.

### 6.5 `cutsceneData_#.dat`

Registros de tamaño fijo aparente. `cutsceneData_12.dat` (51 bytes):

~~~
01 18 00 01 00 01 00 00 00 00 00 12 00 08 00 01
00 08 00 00 00 71 00 00 00 00 00 01 00 08 00 00
00 72 00 00 00 00 00 01 00 01 00 01 00 00 00 00
00 00 00
~~~

Hipótesis: acciones de guion con `(tipo, duración, parámetros...)`. El
último byte de cada bloque podría ser terminador. Baja prioridad para el MVP.

### 6.6 `*DefineData.dat` (8 archivos en `specialSave/`)

Formatos heterogéneos, sin cabecera común visible. Contienen tablas de
definición de sprites y animaciones. Ejemplos:

- `swordDefineData.dat` (6464 bytes): tabla de armas.
- `setNameDefine.dat` (31008 bytes): nombres de conjuntos de equipo.
- `animDataDefine.dat` (15152 bytes): definición de animaciones.
- `bodyDefineData.dat` (42109 bytes): definición de cuerpos.
- `headDefineData.dat` (1174 bytes).
- `armorDefineData.dat` (1157 bytes).

**No se requiere parsearlos para el MVP.** El motor nuevo puede ignorar
estas tablas y definir sus propias configuraciones. Son relevantes solo si
se desea replicar exactamente el sistema de composición de sprites por capas
del original.

### 6.7 `font.dat`

No es un DAT: es un PNG con prefijo de 3 bytes (`3d 01 89`) seguido de la
firma PNG completa. Renderiza una fuente bitmap, probablemente un atlas de
caracteres Shift-JIS. En el motor nuevo se sustituye por renderizado TTF vía
FreeType (incluido en LÖVE).

---

## 7. Estrategia de extracción y port

### 7.1 Recursos reutilizables directamente
- 1137 PNG: sprites, UI, retratos, tilesets visuales.
- 32 MP3: BGM.
- Diálogos: parseables con un extractor propio (formato simple, ver §6.1).
- Mapas: una vez confirmada la cabecera, parseables a un formato propio
  (JSON o binario propio).

### 7.2 Recursos que requieren conversión
- Sprites compuestos por capas: el motor nuevo debe implementar el mismo
  sistema (body + head + armor + …) o precomponer variantes en tiempo de
  extracción.
- Diálogos Shift-JIS: transcodificar a UTF-8 en el extractor.
- Fuente `font.dat`: descartar, sustituir por TTF.

### 7.3 Recursos a omitir
- `CASHSHOP_ITEM_DATA`, `ENGLISH_GEM_*`: no portar.
- `specialSave/*DefineData.dat`: opcional, solo para replicar fielmente el
  sistema de sprites original.

---

## 8. Preguntas abiertas

Resueltas:
- ~~Codificación de `diaData_#.dat`~~ → EUC-KR, confirmado.
- ~~Diferencia entre los tres conjuntos~~ → traducciones paralelas del mismo guion.
- ~~Formato exacto de los archivos de diálogo~~ → confirmado, esquema B.
- ~~Los 10 archivos con `separador != 0`~~ → 9 resueltos con esquema B,
  EDIADATA93 aislado como anomalía.

Pendientes:
1. ¿Qué determina el idioma activo en el binario original? Candidatos:
   `SharedPreferences`, locale del sistema, constante en `assets/`.
2. Estructura completa de `mapData_#.dat`.
3. Estructura de los `*DefineData.dat`.
4. Comportamiento de `CANT_SAVE_MAP_DATA` y del sistema de guardado local
   (`FILE_SaveNSData`).
5. Mapeo entre `speaker_id` (1 byte) y las tablas `CHAR_DATA` / `CHAR_NAME`.
6. Backend del guardado en la nube: ¿qué protocolo usaba el `NET_` original?
   Solo relevante si se desea replicar la característica.
7. Decodificación completa del bloque `ENGLISH_GEM_*`: ¿los micropagos usaban
   Google Play Billing, o un servidor propio?

## 9. Estado del proyecto

- [x] APK extraído y verificado por hash.
- [x] Biblioteca nativa inventariada.
- [x] Símbolos del motor indexados.
- [x] Estructura de assets mapeada.
- [x] Formatos de diálogo caracterizados a nivel de cabecera.
- [x] Codificación de `diaData` confirmada: EUC-KR.
- [x] Formato de diálogo confirmado.
- [x] Extractor de diálogos implementado.
- [x] Formato de diálogo confirmado (esquema B).
- [x] Extractor de diálogos implementado con triple fallback.
- [x] Verificación de integridad entre idiomas (3 anomalías documentadas).
- [x] Subsistema de diálogos cerrado.
- [ ] Formato de `mapData` confirmado.
- [ ] Extractor de assets (imágenes, audio) implementado.
- [ ] Prototipo jugable en LÖVE.
- [ ] Traducción a español.
- [ ] Eliminación de micropagos.
- [ ] Expansión de contenido.

## 10. Subsistema de media (imágenes y audio)

Estado: extraído y catalogado. Manifiesto completo en
`assets-extracted/media_manifest.json`. Copias organizadas en
`assets-extracted/images/<categoria>/` y `assets-extracted/audio/`.

### 10.1 Distribución por categoría

Las imágenes están organizadas en 12 categorías semánticas según su
directorio de origen y patrón de nombre:

- `personaje`: sprites de cuerpo, cabeza, armadura, casco, botas, armas
  (principal, secundaria izquierda y derecha), escudo y capa. Sistema de
  composición por capas.
- `retratos`: 8 retratos de diálogo a 244x260 RGBA.
- `efectos`, `particulas`, `emotes`, `iconos`, `escenarios`, `ui`,
  `resultados`, `objetos_mapa`, `pantallas`, `misc`.

### 10.2 PNGs con prefijo no estándar

El archivo `font.dat` es un PNG con 3 bytes de prefijo (`3d 01 89`) antes de
la firma. No se copió a `images/` por su extensión .dat. Se documenta como
fuente de glifos bitmap del motor original. En el remake se sustituye por
renderizado TTF.

### 10.3 Variantes localizadas

Las únicas imágenes con texto horneado y tratamiento por idioma son
`playing_#K.png` (coreano) y `playing_#J.png` (japonés), dos de cada. Los
`playing_#.png` sin sufijo son la variante inglesa por defecto. Patrón
extrapolable: si un PNG contiene texto, se acompaña de variantes K/J.

### 10.4 Audio

32 archivos MP3 en `res/sound/`. En el remake se pueden reutilizar tal cual
o transcodificar a OGG para reducir tamaño y mejorar compatibilidad con
LOVE.

### 10.5 Estrategia en el remake

Las imágenes se reutilizan sin conversión. El sistema de composición
de sprites por capas del original se debe replicar en el motor nuevo
combinando los sprites por ID de equipo en runtime.

Deduplicación por hash (importante: el corpus está altamente duplicado):

| Tipo | Archivos totales | Sprites únicos |
|---|---|---|
| `bodyImage` | 115 | 103 |
| `headImage` | 55 | 55 |
| `armorImage` | 55 | 55 |
| `helmetImage` | 14 | 14 |
| `bootsImage` | 18 | 16 |
| `swordImage` | 61 | 61 |
| `shieldImage` | 14 | 14 |
| `righthandImage` | 25 | 24 |
| `lefthandImage` | 6 | 6 |
| `etclayerImage` | 2 | 2 |

Producto de sprites únicos por tipo: **17,165,678,745,600**.

Esto es un upper bound. Solo algunas combinaciones son válidas
(definidas en `*DefineData.dat`). El número real de personajes
únicos en el juego probablemente esté entre 20 y 100.

Composición en runtime es obligatoria de todos modos: incluso con
esta reducción por deduplicación, las combinaciones superan lo que
se puede precomponer. El motor nuevo debe aplicar el mismo sistema
de capas (body + head + armor + helmet + boots + weapons + cape).

Los 48 PNGs de 1x1 píxel son placeholders del binario original. El
remake puede ignorarlos o mapearlos a transparencia.

### 10.6 Naturaleza de la duplicación

El análisis de deduplicación cruzando `Image` con `Data` revela que los
archivos duplicados visualmente NO son redundantes en el motor original.
Cada ID de personaje tiene su propio par `Image_N.png + Data_N.dat`, y
aunque la imagen sea idéntica byte a byte entre varios IDs, los `Data`
asociados contienen parámetros distintos (dimensiones de hitbox, offsets,
puntos de anclaje, flags de comportamiento). El motor no implementa una
función `getSpriteForId` con fallback: carga un archivo por ID. La
duplicación es una decisión de diseño del motor, no un artifact del
pipeline de build.

Implicación para el remake: el sistema de personajes debe mantener el
mapeo ID -> (sprite, parámetros) tal como el original. Los sprites
idénticos se pueden deduplicar a nivel de almacenamiento (un solo PNG en
disco con múltiples IDs apuntando a él), pero la lógica de qué combinación
de capas corresponde a cada ID debe residir en una tabla de configuración,
no inferirse por hash.

## 11. Reconocimiento de mapData

Estado: cabecera confirmada, contenido bajo análisis. Datos completos en
`tools/mapdata-deep-*.txt` y muestras en `extracted/assets/res/mapData/`.

### 11.1 Distribución y tamaño

| Métrica | Valor |
|---|---|
| Total de archivos | 278 |
| Tamaño mínimo | 2,946 bytes |
| Tamaño máximo | 20,230 bytes |
| Tamaño promedio | 8,922 bytes |
| Mapas con 50x50 tiles | 148 (grupo dominante) |

### 11.2 Estructura de cabecera (CONFIRMADA)

Los primeros 7 bytes de cada archivo siguen el patrón:

~~~
[04] [w:u8] [h:u8] [00] [w:u8] [h:u8] [VV]
~~~

- Byte 0: siempre 0x04. Versión de formato o tipo de bloque.
- Bytes 1-2: ancho y alto en tiles.
- Byte 3: siempre 0x00. Separador.
- Bytes 4-5: ancho y alto repetidos (redundancia de validación).
- Byte 6: valor variable VV (ver sección 11.3).
- Byte 7 en adelante: contenido (tilemap y datos auxiliares).

La firma se repite en los 278 archivos sin excepción.

### 11.3 El campo VV (byte 6)

Valores observados: 0, 2, 4, 6, 8, 10, 14, 16, 18, 20. Todos pares.
En los 148 mapas de 50x50 aparecen nueve de esos valores (falta 12).
Mapas con mismas dimensiones (w=38, h=23) aparecen con VV=0 y VV=6, lo que
descarta que VV correlacione con dimensiones o tamaño.

Interpretaciones candidatas en orden de probabilidad:

1. ID de tileset (0-21). Hay 22 archivos `tileSet_#.dat`.
2. Bioma o tema del mapa. El juego es una torre con pisos temáticos.
3. Tipo de contenido (manual vs procedural).

### 11.4 Estructura del contenido

El contenido (byte 7 en adelante) es sustancialmente mayor que un único
tilemap de w*h bytes. Para 50x50 se observan 10,000-20,000 bytes totales,
es decir 4 a 8 veces el tamaño de un tilemap plano. Hipótesis: el
contenido contiene múltiples capas (tiles, colisión, objetos, NPCs) o una
estructura por tile más rica que un solo byte.

Análisis de entropía por bloques: la cabecera (primeros 8 bytes) tiene
entropía baja (1.0-2.0), consistente con valores predecibles. El cuerpo
tiene entropía 2.0-2.7, consistente con tilemaps planos sin compresión
RLE explícita.





### 11.5 Proyección y renderizado (REFUTADO — ver docs/contract_map.md)

**CORRECCIÓN (sesión 4): NO hay proyección isométrica.** `createFullMap`
@0x49aa4 y `drawMap` @0x33b3c trabajan en tiles cuadrados de **18x18 px
top-down**: `resetMapBoard` @0x3366c calcula `pixelW = w*18`, `pixelH =
h*18`, y `createFullMap` dibuja cada tile con `GL_DrawSubImageFull(x*18,
y*18, 18, 18, ...)`. No hay rombos 64x32 ni fórmula `(x-y)/2`.

Lo que sí es correcto de esta sección: el framebuffer nativo es
480x320 (ver sección 10.4), escalado al dispositivo.

### 11.6 Sistema de paperdoll (CONFIRMADO por evidencia visual)

El personaje NO es un sprite completo pre-renderizado. En gameplay es la
composición en runtime de capas separadas:

~~~
[orden de dibujado, de abajo hacia arriba]
  1. bodyImage (torso + piernas)
  2. bootsImage
  3. armorImage
  4. headImage
  5. helmetImage
  6. lefthandImage (arma secundaria izquierda)
  7. righthandImage (arma secundaria derecha)
  8. shieldImage
  9. swordImage (arma principal)
  10. etclayerImage (capa, bufanda, efectos)
  11. efecto de animación de muerte (sustituye todo)
~~~

La única excepción es la animación de muerte, que se dibuja como sprite
completo para asegurar la coherencia visual del cuerpo al caer.

### 11.7 Los *Data de cada capa

Cada capa tiene su archivo `*Data_#.dat` asociado. El `bodyData` (18 bytes)
contiene parámetros del atlas de cuerpo:

| Offset | Valor típico | Hipótesis |
|---|---|---|
| 0 | 0 | Padding o tipo |
| 2 | 4 | Direcciones (SW, SE, NW, NE) |
| 4 | 9 | Frames por dirección |
| 6 | 36 | Total frames (4 × 9) |
| 8 | 32 | Tamaño del frame en px |
| 10-16 | offsets | Punto de anclaje o hitbox |

Los `Data` de las otras capas (headData, armorData, etc.) contienen los
offsets relativos respecto al cuerpo. Para dibujar la cabeza sobre el
torso, el motor aplica `pos_cabeza = pos_cuerpo + offset_head`.

### 11.8 Objetos de mapa (objImage)

Los 119 PNG de `objImage/` son sprites isométricos de objetos del
escenario (árboles, cofres, columnas, portales). Se dibujan en el mapa
usando la misma transformación isométrica que los tiles, pero con z-order
basado en su altura para que ocluyan correctamente al personaje.

### 11.9 Sistema de Paperdoll y animación de muerte (CONFIRMADO)

El sprite del personaje no está pre-renderizado, sino que se compone en
tiempo de ejecución con las siguientes capas (de atrás hacia adelante):

1. `bodyImage` (Torso/Piernas)
2. `bootsImage` (Botas)
3. `armorImage` (Armadura)
4. `headImage` (Cabeza)
5. `helmetImage` (Casco)
6. `lefthandImage` / `righthandImage` (Manos / Armas secundarias)
7. `shieldImage` (Escudo)
8. `swordImage` (Arma principal)
9. `etclayerImage` (Capa, bufanda)

**La excepción:** La animación de muerte. Los archivos `bodyImage` con
resoluciones grandes (ej. `385x378`, `270x306`) contienen la secuencia
completa de muerte del personaje. El motor dibuja este sprite completo
en lugar de las capas separadas cuando el jugador muere.

### 11.10 Estructura de los archivos *Data

Los archivos `*Data_#.dat` contienen los offsets y dimensiones para
componer las capas. Su estructura es:

- **`00 00`**: Padding.
- **`00 04`**: 4 direcciones (Down, Left, Up, Right). En realidad solo se
  almacenan 3 direcciones (Down, Left, Up) porque Right es un espejado
  horizontal (flip) de Left.
- **`00 XX`**: Número de frames de animación.
- **`00 YY 00 ZZ`**: Dimensiones del frame (ancho x alto).
- Seguido de pares `(x, y)` que indican el offset de anclaje para cada
  frame/dirección.

Los archivos de armadura y casco (`armorData`, `helmetData`) son muy
grandes (>1600 bytes) porque contienen máscaras de colisión o matrices
de puntos de anclaje para evitar que se superpongan mal.

### 11.11 Proyección isométrica y Z-Order (REFUTADO — ver docs/contract_map.md)

**CORRECCIÓN (sesión 4):** las fórmulas isométricas de esta sección son
incorrectas. El suelo es top-down 18x18 (`createFullMap` @0x49aa4) y el
z-order del dibujado es simplemente por FILAS (drawMap @0x33b3c recorre
filas Y de arriba a abajo dibujando unidades y objetos: un actor se
dibuja antes si su fila es menor). No hay ordenamiento por `x + y`.

### 11.12 Mapeo de Objetos y Eventos (Capas 2 y 3) — CORREGIDO (sesión 4)

Correcciones respecto a lo escrito antes (ver docs/contract_map.md para
el contrato completo con direcciones):

- **Capa 2 (capa2):** es una capa VISUAL de overlay que createFullMap
  @0x49aa4 dibuja ENCIMA del tile de capa1, usando el atlas
  `resultimage_id2.png` (NO los nombres objImage). Valor 255 = sin
  overlay (su tile (5,25) cae fuera del atlas y GL lo recorta).
  Además `loadTile` @0x33358 marca flags=1 (bloqueo) si capa2 >= n(id2).
- **Capa 3 (capa3, SHORTS LE):** no es de tejados/sombras. Es la capa de
  lógica: 0xFFFF = vacío; <0x91 = objeto de tile via tileInfo (5 B por
  tile: [+0] footprint, [+4] flag sólido); 0xB4 = objeto de lista;
  0xB5 = portal; 0xB7 = spawn de coordenadas; >=0x91 = spawn de unidad
  vía tabla de triples (addNewUnit + setUnitObjPosition).
- El valor nulo de capa3 es 0xFFFF (SHORT), no 0xFF.
- `V2` (id2) NO es invariablemente `VV + 1`: mapData_17 tiene VV=4
  id2=0, mapData_24 VV=4 id2=12, mapData_2 VV=4 id2=5.

(Texto antiguo, sustituido: capa2 = objetos interactivos con nombres
objImage; capa3 = tejados/sombras; nulo 0xFF; ids siempre VV+1.)

### 11.13 Formato exacto de *Data (Offsets de Paperdoll)

Los archivos `*Data_#.dat` (por ejemplo, `bodyData_0.dat`) se leen como
una secuencia de enteros de 16 bits (Big Endian). Su estructura es:

~~~
[00 00] [00 04] [00 09] [00 24] [00 20] [offset_dir1] [offset_dir2]...
~~~

- `00 00`: Padding inicial.
- `00 04`: Número de direcciones (Down, Left, Up, Right(espejado)).
- `00 09`: Cantidad de frames en la animación (ej. 9 frames).
- `00 24`: Total de frames en el atlas (36 = 4x9).
- `00 20`: Tamaño del frame en píxeles (32x32).
- `offsets`: Pares `(X, Y)` que indican en qué punto de la pantalla se
  dibuja esta capa respecto al centro del personaje.

Por ejemplo, si el cuerpo está en `(100, 100)`, la cabeza se dibuja en
`(100 + offset_head_x, 100 - offset_head_y)`.


### 11.14 La Naturaleza de los Archivos *Image (Slots de Renderizado)

Los directorios `bodyImage`, `armorImage`, `headImage`, etc., **no representan
tipos de objetos lógicos** (no todos son cuerpos, armaduras o cabezas). 
Representan **Slots (Capas) de Renderizado** del motor.

El motor gráfico dibuja una entidad superponiendo hasta 10 capas. Si el juego
quiere mostrar un libro, un cofre o un jefe, utiliza el slot `bodyImage`
(capa base) y deja los demás slots vacíos (transparentes). Por lo tanto, en
`bodyImage` encontramos una mezcla de:
- Personajes jugables (torso/piernas).
- Enemigos y Jefes completos.
- Ítems estáticos (libros, cofres, antorchas).
- Elementos de escenario (rocas, estatuas).

**Clasificación heurística (basada en frames):**
- `bodyData` con 1 frame: Ítems estáticos o props.
- `bodyData` con 2-4 frames: NPCs (animación de reposo/idle).
- `bodyData` con 9+ frames: Enemigos o personajes jugables animados.

**IDs globales en el mapa (Capa 2):**
La Capa 2 de `mapData` usa IDs lógicos de entidad. Un mismo ID (ej. 57) puede
tener representación en `bodyImage` y `objImage`. En el remake, se debe crear
una tabla maestra (`entities.json`) que resuelva qué sprite cargar para cada
ID lógico según el contexto (si es un objeto de mapa estático o una entidad
animada).


### 11.15 El Verdadero Significado de los IDs (Catálogos Locales)

Tras el análisis cruzado, se confirma un error crítico de interpretación
inicial: **los IDs de los archivos (ej. `_13.png`) son locales a cada
carpeta (Slot)**. No existe un "ID global 13" que represente a un personaje.

- `bodyImage_13.png`: Es el cuerpo (animación de muerte) del personaje Enoshu.
- `armorImage_13.png`: Es una armadura específica (para cualquier personaje).
- `objImage_13.png`: Es una cruz dorada decorativa en el mapa.
- `speaker_id 13` en los diálogos: Es la variable lógica que invoca a Kremlin.

El motor en C++ tiene una tabla maestra interna que dice, por ejemplo:
"Para dibujar a Kremlin, usa el `bodyImage_5`, equipa el `armorImage_13`,
el `swordImage_2` y su retrato es el `dialogHead_1`". Esta tabla no está
en los archivos de texto, está hardcodeada o embebida en el binario.

### 11.16 Los archivos *DefineData.dat son puramente geométricos

Se ha descartado que los archivos `*DefineData.dat` (como `swordDefineData.dat`)
contengan los nombres de los ítems o enemigos. El análisis de sus strings
reveló que no contienen texto legible (ni ASCII ni EUC-KR), a excepción de
`setNameDefine.dat` que parece contener basura o buffers de memoria.

Su verdadera función es almacenar las matrices de offsets (coordenadas X, Y)
para cada frame de animación del paperdoll. Por ejemplo, en qué píxel exacto
debe dibujarse la espada en el frame 3 cuando el personaje mira hacia abajo.

### 11.17 La Verdadera Tabla de Datos (El .so)

El análisis de `strings` sobre el archivo `libGameNDKLIB.so` revela que el
motor construye dinámicamente las rutas de los archivos usando plantillas como:

~~~
res/armorImage/armorImage_%d.png
res/bodyImage/bodyImage_%d.png
res/objImage/objImage_%d.png
~~~

Además, expone las variables internas de C++ que contienen la lógica:
- `ITEM_NAME`, `ITEM_EXPLANATION_TEXT`: Nombres y descripciones de ítems.
- `MONSTER_BOSS_NAME`: Nombres de los jefes.
- `ITEM_E_0` a `ITEM_E_160`: Un array masivo de punteros a los nombres de los 161 ítems del juego.

Esto confirma que toda la información de "qué es qué" reside en el binario
nativo, no en los archivos `.dat` ni en las imágenes.

### 11.18 Plan de Extracción (Ingeniería Inversa del .so)

Para reconstruir la tabla de entidades, el siguiente paso es:
1. Usar `readelf` o `nm` para obtener las direcciones de memoria de las
   variables `MONSTER_BOSS_NAME` y `ITEM_E_*`.
2. Leer la sección `.data` y `.rodata` del `.so` en esas direcciones.
3. Seguir los punteros (arquitectura ARM de 32 bits, 4 bytes por puntero).
4. Decodificar los strings resultantes asumiendo codificación EUC-KR (coreano)
   o ASCII (inglés).
5. Reconstruir la estructura (struct) para asociar los nombres con los IDs
   de los sprites y las estadísticas de combate.


### 11.21 Arquitectura de Ítems y Localización (CONFIRMADO)

El sistema de ítems del juego está dividido en tres capas lógicas:

1. **Lógica y Estadísticas (`ITEM_E_*`)**: 
   Estas claves no son nombres, sino las **descripciones de los efectos** de los ítems. 
   Ejemplo: `ITEM_E_0` = "[Arma] Daño de fuego +22 \n [Armadura] Resistencia al fuego +2".
   Esto demuestra que el juego tiene un sistema de afijos elementales (Fuego, Agua, Aire, Tierra) y estadísticas (HP, DEX, etc.).

2. **Nombres y Glosario (`KEY_STR_*`)**: 
   Estas claves contienen el glosario de palabras (prefijos y sufijos) que el juego usa para generar los nombres de los ítems de forma procedural. 
   Ejemplo: "Iron" + "Blade" = "Iron Blade". 
   El motor combina estas palabras según el tipo de ítem y su nivel.

3. **Sprites y Paperdoll (`*Image_#.png`)**:
   Los sprites visuales se asignan por separado (por ejemplo, usando el `swordImage_#.png` correspondiente al tipo de arma).

**Implicación para el remake:** 
Para reconstruir los ítems, se debe crear una tabla que una:
- El ID base del ítem (ej. `ITEM_E_0`).
- El prefijo (`KEY_STR_X`) y sufijo (`KEY_STR_Y`) que forman su nombre.
- El ID del sprite visual (`swordImage_#`, `armorImage_#`, etc.).


### 11.22 Base de Datos de Ítems

**Nota sobre los sprites:**
El número de nombres de ítems supera al de sprites disponibles (ej. 145 espadas vs 61 sprites). Esto confirma que el juego original reutiliza sprites para varios ítems. La asignación actual en `items_clean.json` es una aproximación circular, válida para el MVP. En el remake, se puede refinar usando los datos de `*DefineData.dat` que definen los offsets exactos del paperdoll.
 (CONFIRMADO)

Se ha generado la tabla maestra de equipamiento en `assets-extracted/items_clean.json`.
Contiene 363 ítems validados, filtrados y asignados a sus respectivos sprites.

**Metodología de filtrado:**
- Se descartaron todas las claves que contenían términos de UI, estadísticas o lugares.
- Se clasificaron por sufijos semánticos: "검/블레이드" (Espada), "갑옷/로브" (Armadura), "투구" (Casco), etc.
- El motor original usa una tabla donde los ítems se asignan secuencialmente a los sprites disponibles (ej. 61 sprites de espadas para las primeras 61 espadas encontradas).

**Distribución por categoría:**
- Espada: 145 ítems
- Bastón: 69 ítems
- Armadura: 42 ítems
- Botas: 42 ítems
- Guantes: 36 ítems
- Casco: 26 ítems
- Escudo: 3 ítems


### 11.23 Lógica de Renderizado del Mapa (Extraída del .so)

El análisis estático de las funciones `loadTile` (0x23358), `drawMap` (0x23b3c) y `GRP_DrawMapImage` (0x696f2) revela:

1. **Carga de Tilesets:** El motor construye dinámicamente la ruta usando `sprintf` con la plantilla `res/img/playing/playing_%d.png`. Esto confirma que las texturas del suelo están en esa carpeta.
2. **Proyección:** `drawMap` no calcula la proyección isométrica directamente; en su lugar, pasa parámetros de posición a `GRP_DrawMapImage`, que a su vez es un *wrapper* de `GRP_DrawSubImageEX`. Los cálculos de X e Y se realizan mediante lecturas de enteros de 16 bits (`ldrsh`) y sumas/restas antes de llamar a la función de dibujo.
3. **Discrepancia de dimensiones:** El `tileSet_0.dat` indica `6x21` (126 tiles). Si se usa una imagen como `playing_70K.png` (232x272 píxeles), la división no es entera. Esto indica que el juego asocia un `playing_%d.png` específico a cada mapa, y no cualquier imagen de la carpeta.


### 11.24 Corrección: Carga de Tilesets y Padding

El desensamblado de `loadTile` (0x23358) confirma que el motor construye la ruta `res/img/playing/playing_%d.png` usando `sprintf` y carga la imagen con `FILE_GetResourceData`. 

Sin embargo, el análisis de división exacta falló. Esto se debe a que los atlas de texturas (tilesets) suelen tener un **padding** (píxeles de separación) entre los tiles para evitar el *texture bleeding* (sangrado de texturas) en OpenGL. 

El archivo `tileSet_#.dat` de 2 bytes indica la cantidad de columnas y filas del atlas (ej. `6x21`). Para obtener el tamaño real del tile, se debe restar el padding al tamaño total de la imagen antes de dividir.

El siguiente paso es extraer las dimensiones exactas de los archivos `playing_0.png` a `playing_21.png` y calcular cuál es el tamaño del tile y el padding asumiendo que el motor usa un tamaño de tile estándar (como 32x32 o 64x32).


### 11.25 Corrección Definitiva: Los Tilesets del Suelo

El usuario ha identificado que las texturas del suelo no están en `img/playing/`, sino en **`resultimage/`** (carpeta mal nombrada durante la extracción inicial como "resultados").

Esto resuelve el misterio de los 22 archivos `tileSet_#.dat` (que contienen 2 bytes con las columnas y filas del atlas). Existe una correspondencia 1:1 entre `tileSet_#.dat` y `resultimage_#.png`.

**Fórmula del Tile:**
Si `tileSet_X.dat` contiene `(columnas, filas)`, entonces el tamaño del tile en píxeles es:
`AnchoTile = AnchoImagen(resultimage_X.png) / columnas`
`AltoTile = AltoImagen(resultimage_X.png) / filas`

## 12. SUBSISTEMA DE MAPAS (CERRADO EMPÍRICAMENTE)

**CORRECCIÓN (sesión 4):** el contrato completo y verificado está en
`docs/contract_map.md`. Correcciones a esta sección:

- `V2` (id2) NO es invariablemente `VV + 1` (contraejemplos: mapData_17
  VV=4 id2=0, mapData_24 VV=4 id2=12, mapData_5 VV=20 id2=21).
- Capa1 (suelo) NO usa 0xFF como celda vacía: todos los valores son
  índices de tile válidos en `resultimage_VV` (verificado: 0 tiles fuera
  de atlas en mapData_0/1/2/3).
- Capa2 = overlay visual desde `resultimage_id2` + umbral de bloqueo
  (255 = sin overlay, no 0xFF vacío de objetos).
- Capa3 = SHORTS LE de eventos/lógica (no tejados/sombras): 0xFFFF =
  vacío; <0x91 = objeto via tileInfo; 0xB4/0xB5/0xB7 = listas
  especiales; >=0x91 = spawn de unidades.
- La composición del suelo ocurre en `createFullMap` @0x49aa4 (que esta
  sección no conocía): dibuja capa1 y capa2 tile a tile sobre un buffer
  1024x1024 y deja el resultado en el global de imagen de suelo
  (Ghidra 0x8941c), que `drawMap` pinta 1:1 con la cámara.

La estructura de los archivos `mapData_N.dat` y la lógica de renderizado han sido verificadas estáticamente (desensamblado de `loadMap`, `loadTile`, `drawMap`) y empíricamente (renderizado visual exitoso).

### 12.1 Formato de mapData_N.dat
El archivo NO tiene 4 capas. Tiene 3 secciones principales y una cola de objetos.

*   **Cabecera (7 bytes):**
    *   `[0]`: `0x04` (constante)
    *   `[1]`: `W` (ancho del mapa en tiles)
    *   `[2]`: `H` (alto del mapa en tiles)
    *   `[3]`: `0x00`
    *   `[4]`: `W` (redundante)
    *   `[5]`: `H` (redundante)
    *   `[6]`: `VV` (ID del tileset principal: `tileSet_VV.dat` y `resultimage_VV.png`)

*   **Capa 0 (Suelo):**
    *   Offset: `7` a `7 + (W*H) - 1`.
    *   Contiene exactamente `W * H` bytes.
    *   **Orden de lectura (CRÍTICO):** Column-Major (columna por columna). El motor lee la primera columna de arriba a abajo, luego la segunda, etc. En un array 1D, el índice es `x * H + y`.
    *   Valor `0xFF` o `0xFFFF` indica celda vacía/transparente.

*   **Cabecera 2 (4 bytes):**
    *   Offset: `7 + (W*H)`.
    *   `[0]`: `0x00`
    *   `[1]`: `W`
    *   `[2]`: `H`
    *   `[3]`: `V2` (ID del tileset secundario). Invariablemente `V2 = VV + 1`.

*   **Capa 1 (Paredes/Techos):**
    *   Offset: `11 + (W*H)` a `11 + 2*(W*H) - 1`.
    *   Contiene `W * H` bytes. También en Column-Major.

*   **Capa 2 (Cola de Objetos):**
    *   Offset: `11 + 2*(W*H)` adelante.
    *   3 bytes de padding/cabecera.
    *   Luego, una secuencia de `shorts` (2 bytes). El tamaño es `W * H` shorts (por lo que ocupa `2 * W * H` bytes).
    *   `0xFFFF`: Celda de objeto vacía.
    *   `<= 0x90`: Objeto de tile genérico.
    *   `0xB4`, `0xB5`, `0xB7`: Eventos especiales (puertas, triggers).
    *   `> 0x90`: Spawns de NPCs/Enemigos.

### 12.2 El tamaño real de los tiles
*   Los tiles del `resultimage` son cuadrados perfectos.
*   El tamaño NO se guarda en `tileSet_N.dat` (este solo contiene 2 bytes usados como umbrales de colisión).
*   El tamaño se deduce por la resolución del PNG y la inspección visual. En `resultimage_2.png`, el tamaño es **18x18 píxeles**.

### 12.3 Funciones clave
*   `loadMap`: Lee el archivo y llena los buffers (Column-Major).
*   `loadTile`: Carga los PNGs e inicializa los buffers de colisión usando los umbrales del `tileSet`.
*   `drawMap`: Itera sobre el buffer de forma lineal (columna por columna) y dibuja.
*   `drawMapObject`: Dibuja entidades. Aplica sombras (`drawObjectShadow`) dependiendo del ID del objeto.


## 13. FORMATO DE *Data_N.dat (CONFIRMADO)

Estructura verificada en `createNewUnitImage` (0x434e4):

~~~
[0..3]   n        uint32 BE  - número de frames
[4..5]   frame_h  uint16 BE
[6..7]   frame_w  uint16 BE
[8..9]   unk      uint16 BE  - usado por el parser extendido de checkAndCreateBody
[10..]   n pares (src_x, src_y), cada uno uint16 BE
         -> 4 bytes por frame
[resto]  bloque de datos adicionales (offsets de anclaje)
~~~

- No hay cuadrícula implícita. Las coordenadas de cada frame están explícitas en el `.dat`.
- `createChangePaletteImage` (0x601d4) recolorea el PNG por paleta ANTES de extraer los frames.
- `createNewUnitImage` extrae cada frame con `GL_CreateSubTextureByImage(bitmap, dst_x, dst_y, src_x, src_y, frame_w, frame_h, ...)`, con `dst_x = frame_w * (i % 5)`, `dst_y = frame_h * (i / 5)`.
- Los frames extraídos se reempaquetan en un array 5 columnas × ceil(n/5) filas, indexado 0..n-1.

Ejemplo `bodyData_0.dat` (46 B): `n=4, frame_h=9, frame_w=36, unk=32`, con 4 frames en las mismas coords (9, 11). Esos 4 frames son la animación de muerte — coherente con la observación del operador (IDs 0-4 = muerte de Allen).

## 14. FORMATO DE *Data_N.dat — CORREGIDO

La interpretación previa (cabecera de 10 B con n/frame_h/frame_w/unk) era incorrecta. El parser real está en `createNewUnitImage` (0x434e4) y usa **dos punteros**: el primer uint32 es un **offset** dentro del archivo, y la tabla de frames se lee desde ese offset.

~~~
[0..3]          header_ptr: uint32 BE  (offset a la tabla)
[4..5]          X1: uint16 BE          (leído en header_ptr+0)
[6..7]          X2: uint16 BE          (leído en header_ptr+2)
[8..9]          X3: uint16 BE          (leído en header_ptr+4)
[10..]          pares (src_x, src_y) uint16 BE desde header_ptr+6
~~~

Semántica deducida para `bodyData_0.dat` (46 B):
- `header_ptr = 4` → cabecera real en offset 4.
- `X1 = BE16[4..5] = 9`   → número de frames.
- `X2 = BE16[6..7] = 36`  → ancho de cada frame en píxeles.
- `X3 = BE16[8..9] = 32`  → alto de cada frame en píxeles.
- Frames: 9 pares (src_x, src_y) desde offset 10, cada par 4 B.

El reempaquetado en memoria (`GL_CreateSubTextureByImage`) usa `dst_x = (i % 5) * X2` y `dst_y = (i / 5) * X3` — 5 columnas por fila en el atlas resultante, independiente del PNG original.

Ejemplo completo `bodyData_0.dat`:
- frames: (9,11), (9,11), (9,11), (9,11), (12,10), (9,11), (12,10), (27,32), (36,22)
- en `bodyImage_0.png` (180x64) cada frame ocupa 36x32 px en las coordenadas indicadas.

`headData_0.dat` (58 B):
- `header_ptr = 4`, `X1 = 12` frames, `X2 = X3 = 19` px.
- 12 pares desde offset 10. Encaja con `headImage_0.png` (95x57).

**Nota:** el hook `setUnitImageNumber onEnter` mostraba todos los slots como -1 porque se leían **antes** de que la función los escribiera. Los valores válidos provienen de `checkAndCreate*` (que recibe el ID ya resuelto como `arg0`). Para capturar los slots después de resolver, habría que leer en `onLeave`.

## 15. SESIÓN NOCTURNA — sistema de unidades resuelto (GOT + tablas estáticas)

### 15.1 Resolución del literal pool de drawNormalSizeUnit
- Ancla común: `*(Ghidra 0x89EB4)` (ELF 0x79EB4, .got). Literales negativos = offsets desde el ancla.
- Los 31 literales (0x55000-0x5507c) resueltos → 10 slots × 3 globals + zorder.
- Verificación cruzada con la .got: los addends son válidos (fileoff = vaddr - 0x1000 en el segmento RW; el dump anterior leía la región equivocada).

### 15.2 Mapa GOT por slot (docs/contract_unit.md §5)
- ptrArray por slot → .bss (0x10f82c helmet ... 0x10ee80 etc), stride 4 por id de traje.
- counts → tablas .data YA CONOCIDAS (0x7cc67 helmet, ..., 0x7c49c etc) — cuadran exacto con los realCount de hallazgos anteriores (counts_end = counts + N verificado en 10/10 slots).
- pares (fileId, variante) justo a continuación de counts. Helmet: (0,255)..(13,255). Body: u16 pairs (i,0xffff) identidad.
- zorder_table confirmada: GOT 0x8995c → ELF 0x7cfac.

### 15.3 checkAndCreate* — layout de bloques in-memory
- Ver sección 6 de contract_unit.md: 10 slots con malloc size, recOffset y recStride (helmet 0x58/0x34/3 ... body 0x764/0x14C/19).
- block[0] = nRecords (u8), block+4 = handle de imagen (createNewUnitImage).
- Recursos: `res/specialSave/<slot>DefineData.dat` (records compartidos del slot) + `res/<slot>Data/<slot>Data_%d.dat` + `res/<slot>Image/<slot>Image_%d.png` (atlas por fileId) + variante de paleta (createChangePaletteImage).
- Formatos sprintf confirmados en ELF 0x76980-0x76a20.

### 15.4 drawNormalSizeUnit — semántica de frames
- firma: (unit, x, y, frameHelmet, frameHead, frameBody, frameSword, frameShield, frameArmor, frameRh, frameLh, frameBoots, frameEtc, zconfig).
- Visibilidad por parte: `frame >= counts[pares[id].fileId]` → no se dibuja.
- Orden de dibujado: `switch(zorder_table[zconfig*4 + stage])` por stage 0..3.

## 16. SESIÓN NOCTURNA 2 — "Allen sin pierna/brazo" resuelto: son sentinelas deliberados del juego

### 16.1 Re-verificación independiente de las 10 tablas (GOT + relocations)
Re-derivación desde cero del literal pool de drawNormalSizeUnit (pool ELF 0x45000,
Ghidra 0x55000), resolviendo cada `DAT_00055xxx` como offset (con signo) desde el
ancla `0x89EB4` (Ghidra) = ELF `0x79EB4` (.got) y leyendo la relocation
`R_ARM_RELATIVE` del slot GOT apuntado. Resultado — coincide 10/10 con lo extraído
en §15 (cero discrepancias):

| slot   | ptrArray (.bss) | pairs (.data) | counts (.data) |
|--------|-----------------|---------------|----------------|
| head   | 0x10f750        | 0x7cbf9       | 0x7cbc2        |
| helmet | 0x10f82c        | 0x7cc75       | 0x7cc67        |
| armor  | 0x10f1a4        | 0x7c6b4       | 0x7c67d        |
| boots  | 0x10ef30        | 0x7c516       | 0x7c504        |
| etc    | 0x10ee80        | 0x7c4ac       | 0x7c49c        |
| sword  | 0x10f3ac        | 0x7c824       | 0x7c7e7        |
| rh     | 0x10f0a8        | 0x7c5ff       | 0x7c5e6        |
| shield | 0x10f2f0        | 0x7c789       | 0x7c75a        |
| lh     | 0x10efe8        | 0x7c586       | 0x7c572        |
| body   | (§15)           | 0x7c912       | 0x7c89e        |

### 16.2 El check de visibilidad del binario es EXACTAMENTE el nuestro
`drawNormalSizeUnit` (por parte no-body): `frame >= (char)counts[pairs[record_id].fileId]`
→ parte NO dibujada (local_x = 0). El body usa `<=` pero su ruta de error nunca se
alcanza con datos válidos. Nuestro port (`f >= rc[img_id] → skip`) es idéntico.

### 16.3 Los records de setNameDefine usan f == counts como "ocultar esta parte"
Valores reales (entry 0 = Allen, setNameDefine.dat parse verificado: flag=1, mult=11,
count=149, EOF exacto):

- Walk dirs 1 y 3 (bloques 5 y 7 de animDataDefine, recs 25-27 / 19-21): `etc = 70`
  con counts_etc[13] = 70 → **capa azul oculta**. En dirs 0 y 2 (recs 16-18 / 22-24):
  `etc = 10/11` → capa visible. `boots` cambia a frames 48-53 (fuera del atlas de
  33 sub-imágenes → tampoco se dibuja; el cuerpo trae las piernas).
- Attack dir1 (bloque 9, 33 frames): recs 39/41/43/60/61/63/67/69/71 con `lh = 50`
  y counts_lh[13] = 50 → **escudo oculto** (la mano lejana al cuerpo).
- Attack dir2 (bloque 10): recs 34-36/49/50/53/57 con `rh = 50` y counts_rh[13] = 50
  → **espada oculta**.
- Muerte (bloque 12, recs 72-73): `rh=lh=50, boots=etc=70` → TODO oculto excepto
  helmet/head/body/armor; el sprite del body (72/73) incluye el cuerpo caído.

### 16.4 Qué dibuja cada slot para los héroes (base, sin equipo)
Confirmado visualmente aislando cada parte (render con/sin slot, dif de píxeles):
- `righthand` (traje 13) = **la espada** (hoja azul, mango dorado).
- `lefthand` (traje 13) = **el escudo** (redondo, azul claro, borde plateado).
- `etclayer` (traje 13, id<14 → atlas `bootsImage_13.png`) = **la capa azul**.
- El slot `sword` (traje 0) aporta la mano/brazo que empuña.
- La coherencia es artística: en vista lateral la mano lejana se oculta porque el
  zorder la pondría DELANTE del cuerpo (grupos rh/sword y lh/shield son siempre
  frontales) — el juego la oculta con el centinela en vez de ocluirla.

### 16.5 Otros formatos verificados
- `animDataDefine.dat` en memoria: bloques FIJOS de 0x42 B en +0x388 del bloque
  (checkAndCreateSetAndAnim: copia `len` bytes del archivo y rellena con 0xFF).
  Longitud efectiva = `getArrayDataLength(ptr, 0x42)` = índice del primer 0xFF
  (= el `len` del archivo; en entry 0-3 no hay 0xFF internos → equivalente).
- `setNameDefine.dat` en memoria: records de 11 B en `block + 2 + rec*11`;
  `block[0]` = nRecords, `block[1]` = nBlocks de anim. drawUnit lee los campos en
  `base + rec*11 + 2..12` = exactamente rec[0..10] (helmet..zconfig) — igual que el port.
- Fallbacks de getSetNameDefineIdx: walk (1+dir)→4→0; attack (8+dir)→8→4→0;
  muerte → 12 → 0; estados 5/0xe → 12+dir; skills → 16-19.

## 17. SESION NOCTURNA 3 — drawScalingUnit porteado; semantica del escalado verificada DENTRO del motor

### 17.1 drawScalingUnit @0x554b8 (Ghidra) = drawNormalSizeUnit + factor de escala
Estructura identica al normal-size (mismos records, misma visibilidad, mismo
zorder de 4 stages con grupos head+helmet / body+boots+etc+armor / rh+sword / lh+shield).
Tablas: **31/31 DATs del literal pool resueltos por relocation R_ARM_RELATIVE**
(ancla .got Ghidra 0x89EB4 / ELF 0x79EB4, via `iVar4 = DAT_0005571c + 0x554ce`,
DAT_0005571c = 0x349e6): ptrArrays (.bss 0x10ee80..0x10f8cc), pairs y realcounts
(.data) y zorder 0x7cfac — **exactamente las mismas direcciones que
drawNormalSizeUnit** (port/src/tables.h). Cero discrepancias. Constantes de pool
plegadas por Ghidra: DAT_55be8=0x149 (body dy = rec+0x14d), DAT_55bec=0x119
(boots/etc dy = rec+0x11d), DAT_55bf0=0x121 (sword dy = rec+0x125) — coherentes
con los records de 19/3 B del port.

Diferencia unica — posiciones y sprites escalados:
- Posicion de cada parte: `x = base + off + __divsi3(off * unit[0xcc], 10)`
  (division entera C, trunc hacia 0); idem Y. Con escala 0 es identica al normal.
- El BODY (case 1 del zorder) se dibuja SIN flag de visibilidad propia; el check
  de cabecera (`realcount[pairs[body_id].fileId] <= f_body`) saca la unidad entera,
  igual que en el port normal.

### 17.2 La semantica del escalado esta en el PROPIO .so (no es GL opaco)
Cadena completa descompilada:
- `drawUnitImg @0x70730`: mode 1 -> fuerza SetScale(10); mode 2 -> SetColor+SetScale(10);
  mode 3 -> SetAlpha(param_5); mode 9 -> SetScale(param_5); mode 10 -> SetAlpha+DrawSubImageEX(7);
  default -> GRP_DrawSubImage (blit plano). align SIEMPRE 0.
- `GRP_SetScale @0x79240`: `m_nScaleValue = S; GL_SetScale((float)S * 0.1f + 1.0f)`
  (constante del pool 0x79268 = 0x3dcccccd = 0.1f).
- `calcScaledSize @0x5fa5c`: `size * ((float)S * 0.1f + 1.0f)` (misma constante).
- `GL_DrawSubImageEX @0x7dd00`: `w' = (int)(w * GL_GetScale())`, `h' = (int)(h * f)`;
  `GRP_SetAlign @0x7ccaa` con align 0 NO ajusta -> **ancla top-left**; luego Y se
  voltea contra la altura de pantalla (coordenadas GL).
- **Conclusion**: factor del motor = `1 + S/10`, aplicado por igual a offsets y a
  tamanyos de sprite, anclado top-left. La formula de posiciones del decompilado
  (`off + off*S/10`) y la del sprite (`w*(1+S*0.1f)`) son LA MISMA matematica
  (version entera vs float). El sistema es autoconsistente.

### 17.3 Quien usa unidades escaladas (valores reales del binario)
- `addNewUnit @0x56df8`: enemigos tipo 1 y 4 nacen con `unit[0xc9] = 9`,
  `unit[0xcc] = 5` -> **factor 1.5x** (unidades grandes; los "bosses" reusan el
  arte base agrandado).
- `setUnitStatus @0x68df0` (estado 5, golpe): guarda modo/escala en +0xca/+0xd0 y
  pasa a modo 2 con escala 10 -> **factor 2x** para el flash; los modos con bit en
  0xb9 (que incluyen 0,3,4,7) van a modo 4 con escala DAT_00068ec8; modos 1/2 -> modo 2 escala 10.
- `updateOurLeader @0x...`/`updateOurUnit`: `0xc9 = 0xca`, `0xcc = 0xd0` (restauracion).
- `isThisPortalUnit` (drawUnit): portales -> modo 10, escala 0xff -> **NO** van por
  drawScalingUnit (la mascara 0x206 solo admite modos 1/2/9; modo 10 = alpha).
- `unit[0xcc]` es doble uso: ESCALA en modos 1/2/9, ALPHA en modos 3/10
  (drawAlphaUnit: modo 3, 0xcc=100; portales: modo 10, 0xcc=255).

### 17.4 Port y verificacion
- `port/src/raster.c`: `canvas_blit_scaled` (muestreo nearest por centro del texel,
  misma convencion que PIL NEAREST; el filtrado GL real no es reproducible offline —
  aproximacion documentada).
- `port/src/paperdoll.c`: `draw_frame_core` (nucleo comun) +
  `paperdoll_draw_frame_scaling(p, state, dir, frame, canvas, ox, oy, mode, scale)`;
  rechaza modos fuera de {1,2,9} (mascara 0x206 de drawUnit @0x6c83c).
- `port/src/main.c`: modo CLI `scaled <estado> <out.ppm> [n] [dir] [char] [modo] [escala]`
  (por defecto modo 9 escala 5 = enemigos de addNewUnit).
- `tests/scaled_test.py`: referencia Python independiente (reusa los parsers de
  verify_paperdoll.py + emulacion float32 del factor) — 9 casos pixel-exactos
  (maxdiff=0) + autoconsistencia scaled(9,0) == normal.
- Evidencia: docs/evidencia/scaled_allen_idle_dir0_m9_s5.png (factor 1.5x),
  scaled_allen_idle_dir0_m2_s10.png (2x), scaled_allen_walk_dir1_m9_s5.png,
  paleta_base0_body0.png / paleta_variant115_body115.png (variantes de paleta).

### 17.5 Flip del paperdoll: NO EXISTE (resuelto)
- La ruta de unidades (drawUnit -> drawNormalSizeUnit/drawScalingUnit) jamas
  llama a `GRP_SetFlipType` (solo lo usan sombras GL_DrawShadowImage, mapa y
  efectos de buffer).
- `getMiniDirectionOld @0x70d20`: `d = (unit_dir - 2) & 0xff`; si d < 5 toma la
  tabla `[1,2,2,2,3]` @ELF 0x778f4; si no, 0. Mapeo: dirs {0,1,7} -> bloque 0,
  {2} -> 1, {3,4,5} -> 2, {6} -> 3 (clasico 3+1+3+1 de vista 3/4: las
  diagonales REUSAN el arte frontal/trasero; los perfiles tienen arte propio).
- `getLargeDirection @0x70d9c` = identidad (sign-extend); `getRotateDirection`
  = normalizacion mod 8.
- Port: `paperdoll_mini_dir(unit_dir)` en paperdoll.c (cita la tabla).
- Consecuencia: el pendiente "flip del lefthand" tambien queda resuelto (no
  hay espejado; lefthand usa su propio arte).

### 17.6 Despacho completo de getSetNameDefineIdx @0x6c258 y tablas de skill
- Caso -1 (el que usa drawUnit, despachado por unit[0x96] = estado de
  movimiento), mini-dir = getMiniDirectionOld(unit[0x97]):
  - 0 (idle) / 45 (0x2d) / default: bloque `dir`; vacio -> 0.
  - 1 y 3 (walk): `4+dir` -> 4 -> `dir` -> 0.
  - 2 (attack): `8+dir` -> 8 -> `4+dir` -> 4 -> `dir` -> 0.
  - 4 (muerte): bloque 12 FIJO (sin dir) -> 0.
  - 5 (hit): HEROE `dir` -> 0; no-hero `12+dir` -> 12 -> `dir` -> 0, y con
    contador > 1 sujeta el ULTIMO frame valido (`len + 0x387`, DAT_6c830 = 0x387).
  - 0xb (skill): heroe -> bloque `16+dir` con frame de
    getHeroSkillMotionAnimNumber @0x68d68; boss -> bloque `8+dir` con
    getBossSkillMotionAnimNumber @0x6c184 (por tipo de boss 0x6f..0x74);
    frame < 0 -> record 0 (unidad congelada en el record 0, no oculta).
  - 0xc (skill ready de boss): bloque `16+dir`, frame de
    getBossSkillReadyMotionAnimNumber @0x6c0bc.
  - 0xe (14): `12+dir` -> 0.
- **hero_skill_motion @ELF 0xd91c8** (via GOT slot 0x79bb8, R_ARM_RELATIVE):
  0x3f skills x 0x23 counters (35), s8 = frame dentro del bloque 16+dir;
  -1 = fin del motion. Extraida a tables.h (hero_skill_motion[63][35]) por
  tools/extract_tables.py. Skill 0 (timeline): [0,0,1x13, -1x20].
- Los bloques 16-19 de entry0 (12 frames c/u) = los 4 mini-dirs del motion de
  skill; el frame maximo por skill lo acota la timeline (-1).
- Casos param_3 != -1 (uso directo, p.ej. menus): 0/1 -> bloque 0 con contador
  de anim global/heroe; 2 -> bloque 4 -> 0. Localizado, pendiente de portear
  (no afecta al render en juego).
- Port: `paperdoll_state_block_full` + `paperdoll_hero_skill_frame`
  (paperdoll.c/h), con las cadenas de fallback exactas.

## 18. SESION NOCTURNA 3b — SUBSISTEMA DE CAMARA (cerrado): struct board 0x5158-0x51a6, setCamera/updateCamera/setDrawLimit/initScreenSize

Toda la cadena verificada por relocation R_ARM_RELATIVE sobre el ELF (convencion
Ghidra = ELF + 0x10000). Los 3 goldens previos siguen verdes; camara con golden
propio 7/7 (tests/camera_test.py, modo CLI `camera`).

### 18.1 initScreenSize @0x2b1f4 — pantalla fisica vs render
Llamado desde JNI `nativeStart @0x2c81c` como `initScreenSize(w, h, 0)` (w/h de
la surface Android). Escribe la cuadruple de globals en ELF 0x1dc180-0x1dc1a0
(= Ghidra 0x1ec180-0x1ec1a0; misma zona que usa updateCamera):
- ELF 0x1dc1a0 / 0x1dc19c: W/H fisicos (param_1/param_2, sin tocar).
- ELF 0x1dc190 / 0x1dc18c: **W/H de render** (los que updateCamera usa como
  viewport). Con param_3==0 se corrigen al aspect 3:2:
  - ratio = (float)w / (float)h (0x3fc00000 = 1.5f); si ratio <= 1.5 ->
    view = (480, h*480/w) [0x1e0, __divsi3(h*0x1e0, w)];
  - si no -> view = (w*320/h, 320) [0x140];
  - si (w,h) fisico != view -> flag ELF 0x1dc180 = 1 (letterbox) y
    render_w/h = view_w/h. El flag no se limpia en la rama auto (solo se
    escribe 1 en desajuste, o 0 en manual).
- param_3 != 0 (manual): view = (w, h) crudos, flag = 0, render sin tocar
  (queda = fisico).
- ELF 0x1dc188 / 0x1dc184: **screen_offX/offY = render_w >> 1 / render_h >> 1**.
  No son "offset de barra": son el CENTRO del viewport (camara centrada).
Ejemplos: 480x320 -> render (480,320), off (240,160), sin letterbox;
800x480 (ratio 1.67 > 1.5) -> view (533,320), render (533,320), letterbox=1;
854x480 -> view (569,320); 320x480 -> view (480,720), letterbox=1.

### 18.2 cOtP @0x70d04 — tile -> pixel
`(t * 0x12 + 9) * 0x10000 >> 0x10` == **t*18 + 9** (centro del tile; el
multiplicar por 0x10000 y shiftear 0x10 es identidad en int32). Con tile=18 px.

### 18.3 setCamera @0x33fe4 — como se fija la camara
Firma: setCamera(board, mode, a, b). Siempre escribe board+0x5190 (byte) = mode.
- mode 0 (instantaneo): target_x(0x5192) = cOtP(a); target_y(0x5194) = cOtP(b);
  cur_x(0x5196) = target_x; cur_y(0x5198) = target_y. Snap total.
- mode 1 (paneo de cutscene; runCutScene caso 1 submodo 0 llama
  setCamera(board,1,tileX,tileY) y loopea updateCamera hasta true):
  si el modo ANTERIOR era 2, primero cur = unidad[target_y] (0x92/0x94);
  despues target = (cOtP(a), cOtP(b)).
- mode 2 (foco a unidad; runCutScene caso 1 submodo 1 llama
  setCamera(board,2,-1,unitIdx); createEventBoss:32 igual con bossIdx):
  target_x = a CRUDO (-1 = marcador "seguir unidad"), target_y = b
  (indice de unidad Y coordenada a la vez), cur = unidad[b].
La unidad se lee del array global ELF 0x1019fc (stride 0x1e0, +0x92/+0x94);
setCamera llega por DOS literales distintas (0x34090/0x34094) y ambas caen en
el MISMO slot GOT 0x8935C -> ELF 0x1019fc.

### 18.4 updateCamera @0x34098 — animacion y calculo de draw
Pool completo resuelto (0x34338-0x34388 y 0x34454-0x34478). Pasos:
1. board+0x51a6 (flag) = 0.
2. Segun mode (board+0x5190):
   - 0: cur = target (copiar).
   - 1: si target_x != -1 -> acercar cur_x->target_x y cur_y->target_y con
        paso maximo 18 px (0x12): si |delta| >= 18 avanza 18 hacia el objetivo;
        si |delta| <= 17 SNAPS directo al target (condiciones literales:
        `cur<t: (t-cur > 0x11) ? cur+18 : t` / `cur>=t: (cur-t < 0x12) ? t : cur-18`).
        Si target_x == -1 -> igual pero hacia unit[target_y].0x92/0x94, y si
        llega (cur == unidad) -> **mode = 2** (a partir de ahi sigue la unidad
        cada frame). OJO: la ruta "mode 1 + target_x == -1" no es producida por
        setCamera (mode 1 siempre escribe target = cOtP); queda de escritura
        directa del board o ruta defensiva; porteada literal.
   - 2: cur = unit[target_y].0x92/0x94 (seguimiento rigido, usado en boss).
3. Calculo de draw (el corazon del viewport):
   - screen_offX = *(ELF 0x1dc188) = render_w/2; screen_offY = *(0x1dc184) = render_h/2.
   - camX_draw (board+0x519e, s16) = cur_x - screen_offX.
   - camY_draw (board+0x51a0, s16) = cur_y - screen_offY.
   - camX_right (0x51a2) = camX_draw + render_w; camY_bottom (0x51a4) = camY_draw + render_h.
   - Clamps EN ESTE ORDEN (right/bottom usan el valor PRE-clamp):
     camX_draw < 0 -> 0; camY_draw < 0 -> 0;
     mapW(0x5158) <= camX_right -> camX_draw = mapW - render_w;
     mapH(0x515a) <= camY_bottom -> camY_draw = mapH - render_h;
     mapW < render_w -> camX_draw = (mapW - render_w) >> 1 (centrado, shift
     aritmetico); mapH < render_h -> camY_draw = (mapH - render_h) >> 1.
4. Shake (globals ELF 0x100a0e flag byte, 0x100a0f amplitud byte,
   0x1da100 signo int): si flag != 0:
   - con camX/Y_draw RELEIDOS post-clamp y right/bottom PRE-clamp:
     si (camX_draw < offX || camX_right - offX < camX_draw ||
         camY_draw < offY || camY_bottom - offY < camY_draw) && amplitud > 2
     -> amplitud = 2 (cap).
   - signo < 0: draw -= amplitud; signo >= 0: draw += amplitud (ambos ejes,
     misma direccion).
5. Recalculo post-shake: camX_right = render_w + camX_draw;
   camY_bottom = render_h + camY_draw.
6. Si mapW <= camX_right || mapH <= camY_bottom || camX_draw < 0 ||
   camY_draw < 0 -> board+0x51a6 = 1 (borde de mapa / fuera de vista).
7. setDrawLimit(board).
8. Valor de retorno (lo espera runCutScene): si mode == 1:
   target_x == -1 -> (cur == unidad); si no, si cur == target ->
   mode = 0 y return 1; si no return 0. Si mode != 1 -> return 1.

### 18.5 setDrawLimit @0x33e78 — ventanas de tiles para el bucle de celdas
board+0x5155 / 0x5156: ancho/alto del mapa EN TILES (bytes con signo;
drawMap compara con `(char)`). Campos escritos:
- px_off_x (0x5170) = -(camX_draw % 18) si camX_draw >= 0, si no -camX_draw;
  tile_col0 (0x5160) = camX_draw / 18 (o 0).
- tile_col1 (0x5168) = camX_right / 18, clampeado a map_w_tiles - 1.
- px_off_y (0x5174) / tile_row0 (0x5164) / tile_row1 (0x516c) analogos con
  camY_draw / camY_bottom / map_h_tiles.
- Ventana de dibujo con margenes ASIMETRICOS (literales del binario):
  draw_col0 (0x5178) = tile_col0 - 5 (margen IZQ 5 tiles; si tile_col0 < 5 -> 0
  y px_off_x += tile_col0 * -18); si tile_col0 >= 5 -> px_off_x -= 0x5a (5*18).
  draw_row0 (0x517c) = tile_row0 - 1 (margen SUP 1 tile; analogo con -18).
  draw_col1 (0x5180) = tile_col1 + 18 y draw_row1 (0x5184) = tile_row1 + 18,
  clampeados a map_*_tiles - 1. (Ventana generosa: cubre sprites grandes y
  objetos altos; es literal, no optimizada.)
- px_origin_x (0x5188) / px_origin_y (0x518c) = px_off_x/px_off_y YA ajustados
  por margenes: es el origen en px que drawMap pasa a drawMapObject.

### 18.6 drawMap @0x33b3c — el consumidor (pipeline de render del mapa)
- **El suelo NO se dibuja tile a tile en runtime: es UNA imagen precompuesta**
  (global ELF 0x1c64c8, via GOT slot 0x89E1C). drawMap la blitea con UN
  `GL_DrawSubImage(sx, sy, sw, sh, img, x, y, 0, 0)` (orden verificado en
  GL_DrawSubImage @0x7da80: (x, y, w, h, tex, sx, sy, align, flip)) con recorte
  manual: si camX_draw < 0 -> (x,y) = (-camX_draw, -camY_draw), (sx,sy) = (0,0),
  w/h recortados; si no -> (x,y) = (0,0) y (sx,sy) = (camX_draw, camY_draw),
  w/h recortados contra mapW/mapH. fill previo con GRP_SetColor(0)+FillBox si
  board+0x51a6 != 0.
- Antes de blitear, escribe camX_draw/camY_draw en globals ELF 0x1dc1b8 /
  0x1dc1b4 (slots GOT 0x89E68/0x89E6C) — copias globales de la camara para el
  resto del render (particulas/efectos).
- Unidades: doble bucle sobre la ventana de setDrawLimit; array de celdas de
  unidades en **board+0x472c**, stride 0x33 (51) POR COLUMNA y 1 byte por fila
  (columna = offset principal, fila = +1). Valor 0x7f o -1 = celda vacia;
  si no: drawUnit(unit[idx], unit[0x92] - camX_draw, unit[0x94] - camY_draw,
  0xffffffff) + drawNPCName(unit[idx]). **Esta es la formula final que conecta
  paperdoll y camara.**
- Objetos: array en **board+0x32da**, stride 0x66 (102) por columna, 2 bytes
  (short) por fila; idx != -1 && < 0x91 (145) y obj[4] != 0 ->
  drawMapObject(objTable + idx*0x10 (global ELF 0x1dc1ac), px_origin_x,
  px_origin_y), avanzando +0x12 px por tile. Solo si no hay screen effect.
- Orden de capas del frame: mapa -> drawDropItem -> particulas ->
  drawBackAllEffect -> unidades/objetos por fila -> drawAlphaUnit ->
  drawObjectEffect -> drawFrontAllEffect -> buffer effect -> overlay
  (color/alpha globales ELF 0x1dc178/0x1dc17c si el screen effect lo pide).

### 18.7 Globals resueltos (todos R_ARM_RELATIVE, verificados dos veces)
- ELF 0x1dc188 screen_offX (= render_w/2), 0x1dc184 screen_offY (= render_h/2),
  0x1dc190 render_w, 0x1dc18c render_h, 0x1dc198/0x1dc194 viewport ideal,
  0x1dc1a0/0x1dc19c fisicos, 0x1dc180 letterbox flag.
- ELF 0x1dc1b8/0x1dc1b4 camara publicada para el resto del motor.
- ELF 0x1019fc unit array (stride 0x1e0), 0x1dc1ac tabla de objetos (0x10/obj),
  0x10181c raiz de juego (drawDropItem/particulas), 0x1dc178/0x1dc17c overlay.
- Shake: 0x100a0e (flag), 0x100a0f (amplitud, cap 2), 0x1da100 (signo).

### 18.8 Port y verificacion
- `port/src/camera.{h,c}`: camera_ctop, screen_size_init, camera_init,
  camera_set, camera_update, camera_draw_limits, paperdoll_screen_pos —
  literales, division C (trunc) y stores a int16 como el binario.
- Modo CLI `camera <mapW> <mapH> <frames> <tx> <ty> [shake] [dir]`: trace
  completo por frame.
- `tests/camera_test.py`: 7 escenarios (paneo largo, snap <18, mapa menor al
  viewport -> centrado, clamps de borde, shake negativo/positivo con cap,
  target origen) x 21 campos por frame -> **7/7 identicos** C vs referencia
  Python independiente.
- Evidencia: docs/evidencia/camera_trace_paneo.png (recorrido del viewport,
  curvas draw_x/draw_y y ventana de tiles generada desde el trace del binario C).

### 18.9 Grid de celdas de unidades del board — escritores y protocolo (complemento)
- Base literal confirmada: board+0x4728 con el id de unidad en **+4**
  (= 0x472c + col*0x33 + row); limites = bytes con signo board+0x5155
  (map_w_tiles) / 0x5156 (map_h_tiles). Verificado en removeUnitPosition
  @0x33598 (pool 0x335c4/0x335c8/0x335cc) y setUnitMapObjPosition @0x335d0
  (pool 0x33618/0x3361c/0x33620).
- `setUnitMapObjPosition @0x335d0(board, col, row, unit_id, force)`:
  si col < map_w_tiles && row < map_h_tiles && (force || celda == -1) ->
  celda = unit_id y devuelve 1. `removeUnitPosition @0x33598`: si la celda
  contiene unit_id -> 0xff. Sentinelas de vacio: 0x7f y 0xff.
- `cPtO @0x70d10` = pixel / 0x12 (inverso de cOtP).
- `setAllUnitPosition @0x574a0`: al cargar el mapa recorre DOS grupos de
  unidades (contadores en global +1/+2) y registra a todos con force=1;
  luego dropUnit del heroe y putEvent(2,0,...). Movimiento (moveMap.c,
  unitWarMove.c, updateBossUnit.c...) usa set+remove al cambiar de celda;
  colision/interaccion: checkPositionMove @0x3369c (celda != 0x7f, id con
  bit alto = hostil, unit[0xa6] == 1/2), checkAndDo @0x5ea18 (cPtO de la
  posicion px, tabla de deltas por direccion unit[0x97]*2, eventos por celda).
- **Port y golden end-to-end**: modo CLI
  `frame <mapId> <out.ppm> <camTileX> <camTileY> <units "char@tx:ty,...">`
  replica el bucle REAL de drawMap: registro en el grid (force=1) + doble
  bucle filas x columnas de la ventana de setDrawLimit + drawUnit en
  (unit[0x92]-camX_draw, unit[0x94]-camY_draw). `tests/frame_test.py`
  compara contra la referencia Python (render_map + camera_test +
  cadena paperdoll de scaled_test): **5/5 casos maxdiff=0** (centro con 3
  personajes, esquinas, borde inferior, mapa menor que viewport con draw
  negativo). Evidencia: docs/evidencia/frame_mapa0_centro.png y
  frame_mapa0_borde.png (frames reales del port: mapa + objetos + 3 heroes).

### 18.10 Origen de la textura del mapa precompuesto = createFullMap @0x49aa4 (render a textura)
Cerrado el ultimo pendiente del render de mapa:
- createFullMap llena un target de **0x400 x 0x400 (1024x1024)** con
  GRP_SetColor(0)+GRP_FillBox y luego dibuja CADA TILE con
  `GL_DrawSubImageFull(x*18, y*18, 18, 18, tex, sx, sy, 0, 0, mapW, mapH)`:
  - valor de tile v (u16): col_atlas = v % 10, fila_atlas = v / 10 ->
    (sx, sy) = (v%10*18, v/10*18) en el atlas (10 columnas, ya documentado).
  - capa1 desde la textura en board+4 (resultimage_vv), SIEMPRE;
  - capa2 desde la textura en board+8 (resultimage_id2), SOLO si v != -1
    (0xFFFF se salta) — coincide con el compose del port.
  - clearMapTile(board) al terminar.
- **Layout de los arrays de tiles del board (u16, column-major, 51 columnas
  FIJAS = 0x33)**: capa1 @board+0xA36, capa2 @board+0x1E88 (capa1 + 0x1452;
  0x1452 = 51 cols x 102 B), capa3 @board+0x32DA (capa2 + 0x1452) —
  exactamente el array de objetos que lee drawMap (stride 0x66). Los tres
  arrays son consecutivos y de tamano fijo; los literales de createFullMap
  (pool 0x49bc4: 0x5155 = map_w_tiles, 0x5156 = map_h_tiles, 0x1452) lo
  confirman byte a byte. Coincide con el orden de lectura de mapData_N.dat.
- Esto legitima el compose offline del port (map_compose_floor) como
  reproduccion exacta del render a textura del motor; el item "origen de la
  textura" queda cerrado. Solo quedan abiertos los casos especiales de
  drawMapObject (animaciones/alpha por tick).

## 19. SESION NOCTURNA 3c — CADENA DE CREACION DE IMAGEN POR SLOT (checkAndCreate* + createChangePaletteImage + createNewUnitImage)

### 19.1 Convencion de nombres de recursos: los 10 slots resueltos con strings exactos
Cada checkAndCreate<Slot> construye
DOS nombres con sprintf(id) y carga TRES recursos:

    res/specialSave/<slot>DefineData.dat      (define: registro por traje -> id de archivo + strings)
    res/<slot>Data/<slot>Data_<id>.dat        (param_1 de createChangePaletteImage: tabla de PALETAS + layout de ATLAS)
    res/<slot>Image/<slot>Image_<id>.png      (param_2: PNG base indexado, con chunk PLTE)

Direcciones Ghidra de cada checkAndCreate* y sus 3 strings (resueltas por
literal-pool + offset de instruccion, verificadas byte a byte en .rodata
0x868E0-0x86E00; las direcciones de la sesion previa 0x863CE eran un error
aritmetico: 0x32f00+0x53ace = 0x869CE, no 0x863CE):

    Helmet     @0x5357c  define 0x868E3  fmt 0x86908  png 0x86929
    Head       @0x53778  define 0x8694C  fmt 0x8696F  png 0x8698C
    Body       @0x53978  define 0x869AB  fmt 0x869CE  png 0x869EB
    Sword      @0x53b78  define 0x86A0A  fmt 0x86A2E  png 0x86A4D
    Shield     @0x53d94  define 0x86A6E  fmt 0x86A93  png 0x86AB4
    Armor      @0x53fdc  define 0x86AD7  fmt 0x86AFB  png 0x86B1A
    Righthand  @0x541f4  define 0x86B3B  fmt 0x86B63  png 0x86B8A
    Lefthand   @0x54410  define 0x86BB3  fmt 0x86BDA  png 0x86BFF
    Boots      @0x54658  define 0x86C26  fmt 0x86C4A  png 0x86C69
    Etclayer   @0x54874  define 0x86C8A  fmt 0x86CB1  png 0x86CD6

### 19.2 REGLA DE ALIAS entre slots hermanos (umbrales literales en el binario)
Tres slots NO siempre usan sus propios recursos; el sprintf se elige por rama:

    Shield:   id < 0x21 (33)  -> res/swordData/swordData_%d.dat + swordImage (checkAndCreateShield   @0x53d94)
    Lefthand: id < 0x0e (14)  -> res/righthandData/righthandData_%d.dat + righthandImage (checkAndCreateLefthand @0x5443b0)
    Etclayer: id < 0x0e (14)  -> res/bootsData/bootsData_%d.dat + bootsImage (checkAndCreateEtclayer @0x548740)

Confirmado por los assets: shieldImage solo existe para ids 33..46,
lefthandImage solo 14..19, etclayerImage solo 14..15. **Bug del port
corregido**: image_slot_name() ya tenia los alias de lefthand/etclayer pero
NO el de shield; con shield_pairs fileIds 0x00-0x2e, 33 escudos se ocultaban
por falta de PNG. Auditoria final: 659/659 pares (10 tablas) resuelven a
archivos existentes (antes 61 fallaban, todos de shield).

### 19.3 createChangePaletteImage @0x701d4 — swap de PLTE (semantica completa, desensamblado verificado)
    createChangePaletteImage(defs_name, png_name, palette_id):
    - palette_id < 0  -> JNI_CreateImage(png_name): carga el PNG PLANO sin
      tocar paleta (r0 = param_2 en el desensamblado ELF 0x601e8; el
      pseudocodigo de Ghidra oculta el argumento). Coincide con el port
      (variant < 0 -> PNG original).
    - palette_id >= 0:
        png  = FILE_GetResourceData(png_name)    (bytes del PNG indexado)
        defs = FILE_GetResourceData(defs_name)   (el <slot>Data_%d.dat)
        pos  = PNG_Get_PLTE_POS(png)   (desde offset 8: salta chunks p += len+12 hasta "PLTE"; devuelve inicio del chunk)
        n    = PNG_Get_PLTE_Count(png) = PNG_ReadInt(pos) / 3
        tabla: defs[4] (byte) = numero de paletas; entradas de 5 B desde defs+5:
               [id (byte)] [offset (4 B big-endian via UTIL_ByteToInt)]
        si ninguna coincide -> offset = 0 (PALETA 0, no error)
        memcpy(png + pos + 8, defs + offset, n * 3)     (sin chequeo de limites)
        PNG_Write_CRC(png, pos): len=ReadInt(pos); CRC32(type+data) sobre
        pos+4..pos+8+len; escrito en pos+8+len (big-endian)
        return JNI_CreateDataImage(png)
    - UTIL_ByteToInt @0x7bd74 = BIG-endian 4 B; UTIL_ByteToShort @0x7bd9e = BIG-endian 2 B.

### 19.4 createNewUnitImage @0x534e4 — troceado del atlas (5 columnas, confirmado)
    createNewUnitImage(img, defs_name, tex_base):
        buf = FILE_GetResourceData(defs_name)         (EL MISMO <slot>Data_%d.dat)
        off = UTIL_ByteToInt(buf, 0)                  (i32 BE en bytes 0..3 = offset de la seccion ATLAS)
        [count u16][cellW u16][cellH u16] en buf+off
        count x [w u16][h u16] desde buf+off+6
        por sprite i: GL_CreateSubTextureByImage(tex_base + 4*i, img,
                          (i % 5) * cellW, (i / 5) * cellH, w_i, h_i)
    => el <slot>Data_%d.dat tiene DOS secciones: tabla de paletas (byte@4 =
    nº de paletas, entradas 5 B desde +5) y atlas (offset i32 BE en 0..3:
    [count][cellW][cellH] + count x [w][h], grid de 5 columnas). Es EXACTAMENTE
    lo que atlas.c ya parsea (atlas_load_variant, noches 1-2): la auditoria de
    esta sesion cierra el circuito — el port y el binario coinciden.

### 19.5 checkAndCreate* — cache por slot y parse del DefineData
- Cache global por slot (array de punteros via GOT): si el puntero del slot
  es NULL -> malloc y parse completo; si no, la imagen ya existe y no se hace
  nada (una sola vez por arranque).
- Estructura en cache (2 ejemplos): Body malloc 0x764, guarda el contador de
  nombres en offset 0 y los nombres (strings del registro DefineData, 19 B
  c/u) desde +0x14C; Shield malloc 0x154, nombres de 3 B desde +0xC4.
  Uso final de esos strings pendiente (probablemente nombres de items);
  no afecta al render.
- Parse del <slot>DefineData.dat (formato ya conocido: [flag=1][mult u16][count u8]
  + count x [n][n x mult]): selecciona el registro con indice = id actual del
  equipo (leido de la tabla charImageDefine via GOT: body/head/armor usan
  {id i16, variante i16} stride 4; el resto {id i8, variante i8} stride 2,
  variante en +1) y copia sus strings al cache.
- El id del equipo viene de setNameDefine (11 B por record: helmet,head,body,
  sword,shield,armor,rh,lh,boots,etc,zconfig) -> cierra el circuito con la
  carga de personajes ya porteada.

## 20. SESION NOCTURNA 5e — BOSS AI (updateBossUnit) + drawMapObject CASOS ESPECIALES

### 20.1 CONVENCION DE DIRECCIONES: Ghidra = ELF + 0x10000
- Las cabeceras de `extracted/pdc/*.c` dicen `@ 00056094` etc. Ese numero
  es la direccion Ghidra (image base 0x10000). La direccion ELF real es
  Ghidra - 0x10000.
- Evidencia: `drawMapObject` pdc `@0x56094` -> ELF `0x46094`; leer ELF
  0x56094 con capstone da basura (otra funcion). Hasta esta sesion las
  coincidencias casuales (funciones alineadas igual) enmascararon el
  offset. REGLA: todo lo citado en docs/contracts es ELF; para convertir
  pdc->ELF restar 0x10000.

### 20.2 Boss AI: correcciones contra asm (updateBossUnit @0x5cd68)
- `setBossDifficultiy @0x5c078`: escribe timer=5 INCONDICIONAL
  (`movs r2,#5` @0x5C0AA; `str r2,[r3]` @0x5C0B0) al refrescar fase.
  El port tenia un branch erroneo; corregido.
- Case 1 compara frame >= **0x11C470** (timer universal de update, no el
  contador de repeticiones). Resolucion: `ldr r0,[pc,#imm]` ->
  pool word @0x5D068 = **-532** -> `add r0,pc` -> slot GOT **0x79CA0**,
  cuyo R_ARM_RELATIVE apunta a 0x11C470.
- El contador de repeticiones es **0x11C440** (pool word @0x5D074 = **-428**
  -> slot GOT 0x79D08), escrito por `setBossNextPattern` con data[idx2].
- `setBossNextPattern` hace TODO el trabajo del case 0:
  setBossDifficultiy + avanzar ambos patrones (0x11C44C movimiento,
  0x11C444 ataque) + escribir flag83/target + repeticiones.
- Teleport del case 0xB con skill 0x23: `frame & 1` @0x5CE42 — solo
  frames pares teleportean; los impares caen al camino de persecucion.
- Case 0xE: `decideRunByRandomRate(0x32)` + timer =
  `getRandom(10) + 0x1E - phase*5`; al completar, el boss 0x6F dispara
  el evento 0x11 incondicionalmente.
- Case 0xB al vencer el timer: repeats-- -> timer=0 -> estado 0xC.
- Tint del case 0xD: `unit[0xCC] = 0x87D2EE`, mode_c9 = 5.

### 20.3 RNG del juego: NON determinista (getRandom @0x6baf4)
- Lagged xorshift de 16 palabras PERO cuando n>0 re-seeda
  `srand48(time(NULL) + resultado)` -> dos llamadas con la misma seed del
  xorshift dan resultados distintos entre ticks.
- `decideRunByRandomRate @0x6bb80` (rate n): n<=0 -> false; n>=101 ->
  true; si 100%n==0 -> `(getRandom(0x2710) % (100/n)) == 0`; si no ->
  `(getRandom(0x2710) % 100) < n`.
- Decision del port: `rng(int n)` inyectable; los goldens usan un LCG
  identico en C y Python (state = seed*1103515245+12345 mod 2^32;
  resultado = (state>>16) % n). Parity estructural verificada; port
  exacto del xorshift+reseed como item abierto.

### 20.4 drawMapObject @0x46094: globals y despacho por id
- `counter_a` = **0x1066B0**, `counter_b` = **0x10FB34** (+1 al final de
  CADA drawMapObject que llega a un exit comun; los early-return NO
  incrementan). Par auxiliar de animacion/humo: **0x1EA100** /
  **0x10FDB0**.
- `shadow_type` byte @**0x10673C** (<2 habilita sombras); gate byte
  @**0x11BBEC** (id 0x30); tabla de anim @0x11C7B4; handles de overlays
  en struct @0x106408 campos 0xD4/0xD8/0xDC/0xE0/0xEC; overlay extra
  @0x10FB20+0x18; imagen de humo @0x11C670+0xD0.
- Verificado en asm: case 0x18 usa mask **0x80000003** (mod-4 firmado,
  3->1) para el indice de alpha 255-v*50; case 0x58 hace DOBLE
  `GRP_SetAlpha` con la misma formula 255-v*0x32 antes de cada draw
  (x+4,y+37 y x+36,y+22); humo case 2 = y-0x1E solamente (sin cambio de x).
- Port en `port/src/objdraw.{h,c}` a nivel de ops de render (traza), no
  raster: los PNG de overlays siguen sin identificar (§6.4 de
  contract_map). Golden 4856/0 contra traduccion Python independiente del
  pseudocodigo.

### 20.5 Boss: datos de tablas (para tools/bossdump.py)
- Tablas de filas 19 B por fase: 0x6F->0xD9075, 0x70->0xD90E7, 0x71->0xD9120,
  0x72->0xD90AE, 0x73->0xD903C, 0x74->0xD9003. SKILL_DESC = 0xD9A66,
  stride 0x12.
- Umbrales de fase 70%/30% de hp_max; phase afecta timer del caso 0xE
  (resta phase*5) y datos de patron.

### 20.6 Overlays de drawMapObject: PNG identificados (CERRADO)
- **loadPlayingImgs @ELF 0x603cc** (pdc 0x703cc): carga i=0..0x49 en la
  tabla `*(0x11c670)` con `res/img/playing/playing_%d.png`; para i==0x49 y
  i==0x46 el sufijo depende del byte @0x106978 (1->K, 2->J, otro->sin
  sufijo). Buffer @0x10675c. freePlayingImgs @0x60455.
- **loadCombatEffectImgs @ELF 0x6048c**: carga i=0..0x10 en `*(0x11c62c)`
  con `res/img/effects/effects_%d.png`. freeCombatEffectImgs @0x604d1.
- Mapeo de handles de drawMapObject: +0xD4->playing_53 (75x42, frames de
  25 px: 25x3=75 EXACTO), +0xD8->playing_54 (78x42, 26x3=78 EXACTO),
  +0xDC->playing_55 (54x54), +0xE0->playing_56 (20x20), +0xEC->playing_59
  (68x14, los 6 rects del id 99 caben), humo +0xD0->playing_52 (186x52,
  frames de 62 px: 62x3=186 EXACTO), caso 0x84 -> effects_6 (58x130).
- Herramienta nueva: **tools/xref_data.py** — dado un address de dato,
  resuelve slots GOT (R_ARM_RELATIVE) y encuentra las funciones que lo
  cargan emulando el patron `ldr rX,[pc,#imm]` + `add rX,pc` (pc SIN
  alinear a 4: slot = (addr_del_add + 4) + pool_word; Ghidra muestra el
  pc sin alinear y la documentacion previa alineaba mal).
- El golden objdraw ahora emite `FILE <png>` antes de cada op de overlay
  (5808 checks, 0 fallas); contract_map 6.6 tiene la tabla completa.

### 20.7 CORRECCION de 20.4: el pc de `add rX,pc` NO se alinea a 4
- La primera resolucion de los globals de drawMapObject (20.4) alineaba el
  pc a 4 al emular `ldr rX,[pc,#imm]` + `add rX,pc`. Verificado contra
  strings reales (loadPlayingImgs resuelve rutas validas SOLO con pc sin
  alinear): el pc efectivo del ADD es (addr_del_add + 4), sin limpiar
  bit 1. El `& ~3` produjo direcciones desplazadas.
- Valores CORRECTOS (ELF), confirmados por relocations y strings:
  - `counter_a` = `aux_a` = **0x1EA100** (no 0x1066B0; 0x1066B0 es el
    indice del popup de notices: getNoticeIndex @0x1d4ec /
    setNoticeIndex).
  - `counter_b` = `aux_b` = **0x10FDB0** (no 0x10FB34); +1 al final de
    cada drawMapObject completado (pool 0x4669c).
  - `shadow_type` byte = **0x106730** (no 0x10673C).
  - gate byte id 0x30 = **0x106980** (no 0x11BBEC).
  - handles de overlays = **tabla playing `*(0x11C670)`** indices
    0xD4/4=53, 0xD8/4=54, 0xDC/4=55, 0xE0/4=56, 0xEC/4=59; humo
    0xD0/4=52 (no un struct @0x106408).
  - overlay 0x84 = **tabla efectos `*(0x11C62C)`** indice 6 (no
    0x10FB20+0x18).
  - tabla de offsets (bobbing) 0x84/85 = **0x7D900 = {0,1,2,1,0,-1}**
    (no [0,3,6,9,12,15] ni 0x11C7B4). Corregido en port/src/objdraw.h,
    main.c (CLI objanim) y tests/objdraw_test.py; golden re-corrido
    verde.
- Los globals del BOSS (0x11C470 timer, 0x11C440 repeats, 0x1109CC phase)
  fueron verificados con la misma regla y quedan CONFIRMADOS (slots
  0x79CA0/0x79D08/0x79C80, base r4 = 0x79EB4).
- tools/xref_data.py actualizado con la regla correcta (pc sin alinear).

### 20.8 setUnitStatus / updateUnitActionCount / spawnBossMonster PORTADOS
- `port/src/unitstat.{h,c}` + CLI `unitstat` + golden
  `tests/unitstat_test.py`: **8642 checks, 0 fallas** (6 bosses x gates x
  modos c9 0..8 x tintes x pause/a6 x seeds + wrap del frame en 29999).
- setUnitStatus @0x68df0: reset de frame solo si cambia el status; status
  5 con frame==0 hace backup (0xca/0xd0) y aplica tinte por mascara
  (bits de 0xb9 -> modo 4 + tinte 0xFFFFFF; bit 1/2 -> modo 2 + tinte 10);
  status 4/0xb con heroe escribe 0 en el byte de pausa global (doble deref
  @0x893A0) y con rng 0x5a pone unit[0x14]=0 si unit[0x12]==10; status
  0x2d con tinte 0xFFFFFF resetea el modo (0xc9=0).
- updateUnitActionCount @0x68ecc: frame u16 @0xac con cap 0x752f (29999);
  decrementa timers 0xae/0xb8 si byte de pausa==0 y unit[0xa6]!=2.
- spawnBossMonster @0x6ccb4: 0x6F->(0x91,3), 0x70->(0xEA,3), 0x71->(0xEA,4)
  gateada por byte @*(0x89C80) en {0,1,2}, resto->(0xEA,5). El pdc sugiere
  5 args para spawnMonster pero el asm (`bl 0x4926c`) pasa 3: los arg4/5
  son basura de registro (patron a recordar al portear llamadas del pdc).
- Globals de spawnMonster: party-count = *(0x111818)+1 (char), cap de
  monstruos = **(char **)0x7D03A, flag "es monstruo" byte@0xd9 por unidad.

### 20.9 GAMEDATA: 55 tablas exportadas volcadas; item accesores PORTADOS
- **tools/dump_gamedata.py**: extrae los simbolos `*_DATA`/`*_NAME` de
  `.symtab`/`.dynsym` a `port/src/gamedata.h` (arrays
  `static const unsigned char` con direccion ELF y tamano de origen).
  **Bug corregido en el primer intento**: el parser usaba `s[3]`/`s[4]` de la
  tupla cruda del section header (= `sh_addr`/`sh_offset` repectivamente) como
  offset/tamano -> leia simbolos desde una direccion virtual y encontraba 0.
  Correcto: `sh_offset=s[4]`, `sh_size=s[5]`, strtab via `sh_link=s[6]`,
  `sh_entsize=s[9]`. (La tupla de `xref_data._sections()` es reordenada de 6
  campos: ahi si es s[3]/s[4]/s[5]; no mezclar convenciones.)
- **55 tablas** volcadas y verificadas por `tests/gamedata_test.py`
  (re-parseo independiente del ELF): **55/0**. `COMBO_EFFECT_DATA` no existe
  como simbolo (unico falso positivo del tuple inicial).
- Tabla de counts verificados: ITEM_DATA @0xEEAF0 = 7812 B = **868 records
  x 9 B**; ITEM_PRICE_DATA @0xED414 = 3472 B = **868 x u32**; CHAR_DATA
  @0x10049C = 7540 B; CHAR_NAME @0x102210 = 16530 B; ACTIVE_SKILL_DETAIL_DATA
  @0xDD19E = 882 B; COMBO_ATTACK/MOVE_DATA = 1320 B c/u; KAPRA_SERVICE_DATA
  @0xC3562 = 27 B.
- **checkEquipItem @0x63b3c** (pdc 0x73b3c, 0xE bytes):
  `lsls r3,r0,#24; lsrs r3,r3,#24; movs r2,#0x10; movs r0,#0; cmp r2,r3;
  adcs r0,r0` -> retorna `(u8)type <= 0x10`. Discriminador equip/no-equip.
- **getItemSellPrice @0x63b4c** (pdc 0x73b4c): asm verificado con capstone
  (entrada real 0x63b4c, el simbolo 0x63b4d lleva el bit Thumb):
  - `type = (u8)ITEM_DATA[id*9 + 0]` via slot GOT **0x792E0** (stride 9,
    offset 0 = byte de tipo; el `ldr+add-pc` resuelve 0x63b5a+0x15786=0x792E0).
  - equip: `plus=(u8)item[0x12]`; `plus>4 -> 0`; jumptable
    `__gnu_thumb1_case_uqi @0x6e990`: plus 0->10, 1->20, 2..4->50;
    `precio = (short)item[0x10] * mult`.
  - no-equip: `precio = *(u32*)&ITEM_PRICE_DATA[id*4] / 10u` (division
    unsigned `__aeabi_uidiv @0x6e9b8`) via slot GOT **0x79640** ->
    `rel[0x79640] = 0xED414 = ITEM_PRICE_DATA`.
- **Port**: `port/src/item.{h,c}` + CLI `item <count> <plus>` (recorre los
  868 ids) + golden `tests/item_test.py`: **8680 checks, 0 fallas**
  (10 combinaciones count/plus x 868 ids contra referencia Python que
  re-parsea el ELF).

### 20.10 UNITPOOL: spawnMonster + addNewUnit + dropUnit + checkPositionMoveO + pool PORTADOS
- `port/src/unitpool.{h,c}` + CLI `unitpool <W> <H> <seed> <evX> <evY>
  <monsterId> <count> <maxEnemySpawn> <nPre>` + golden
  `tests/unitpool_test.py`: **1729 checks, 0 fallas** (12 casos: boards
  4x4..20x20, seeds variados, monster ids 0x91/0xEA/0x7f/0x10/0x99,
  counts 1-40 con agotamiento de pool, caps, nPre 0-25).
- Funciones portadas (pdc = ELF + 0x10000):
  - `cPtO @0x60d10` = `(short)(pixelX / 0x12)`; `cOtP @0x60d04` =
    `(short)(tile*18 + 9)`.
  - `getUnitFromPool @0x46dc0`: pool en `directPoint **(0x1119fc)`,
    0x28=40 unidades, stride 0x1E0, byte 0xD8 = "used"; recorre los 40
    slots y devuelve el primero libre (o -1).
  - `addNewUnit @0x46df8`: toma slot libre, escribe idx en slot 0,
    kind via `setEnemyUnitType`, posiciones pixel via cOtP, mode=0,
    d9=es-monstruo. Enlaza en `spawnUnit **(0x110020)`.
  - `setEnemyUnitType @0x596f4`: `kind = (u8)*(u16*)&CHAR_DATA[id*0x1a]`
    (stride 0x1A confirmado para el campo kind en offset 0).
  - `getEnemyType @0x5b44c`: tabla de 11 bytes @0x778E7
    = {0,0,0,1,1,1,2,4,0,3,3}; kind>0xA -> -1. No es reloc: lectura
    directa (verificado con capstone).
  - `checkPositionMoveO @0x23728`: valida tile objetivo. Layout del
    board (base `fieldMap **(0x116508)`):
    flag walkable `+0xD + x*0x33 + y`; ocupante `+0x4728 + x*0x33 + y`
    (+4 dentro del bloque: el original suma 4 al desreferenciar el
    ldr); w @+0x5155 (byte); h @+0x5156 (byte).
  - `setUnitObjPosition @0x58d94` / `setUnitMapObjPosition @0x235d0`:
    escriben 0x92/0x94 (pos pixel u16) y el tile logico de la unidad.
  - `dropUnit @0x238cc`: busca tile libre cercano en espiral de 4 bordes
    (superior izq->der, izquierdo arr->abajo, inferior izq->der, derecho
    arr->abajo) con radios 1..4, aritmetica u16 con wrap y comparaciones
    (short). Al no encontrar, devuelve la posicion original.
  - `spawnMonster @0x4926c`: cap de monstruos = `**(char **)0x7D03A`;
    party-count = `*(0x111818)+1`; el cap se compara contra el conteo
    INICIAL (el original NO re-cuenta tras cada spawn, asm 0x492c4);
    lista de enemigos en `unitIndex *(0x11181c)+0xa0`; `byte[1]` de
    0x111818 = conteo de enemigos.
- **Bugs encontrados y corregidos** (diagnosticados con ASan):
  1. Segfault por punteros de 8 bytes escritos en slots de 4 bytes
     (host x86-64 vs ARM-32): donde el original guarda punteros de
     unidad de 32 bits en arrays u32, el port guarda el INDICE de
     unidad (u32). Equivalente en informacion.
  2. Condicion del bit alto INVERTIDA en la primera lectura del asm:
     `mvns r3,occ; lsls r3,#0x18; bpl` -> la restriccion de interior
     para enemigos aplica cuando el byte ocupante NO tiene bit7
     (ocupante = unidad plana 0..0x7E); con bit7 (objeto solido
     idx|0x80) se salta. Verificado en 0x23770.
  3. Ocupantes `idx|0x80` (solidos): el original lee
     `units[occ*0x1e0]` con indice negativo (basura fuera del pool).
     El port lo hace determinista: el harness aloca una zona guardia
     de 0x80*0x1e0 bytes a cero antes del pool -> lee tipo 0 != 2 ->
     cae a `strict != 0`. **ABIERTO**: localizar el writer de esos
     bytes (objetos solidos del mapa).
  4. Tres bugs del harness CLI: flags de walkable escritos en
     `0x4728+cell+0xD` (dentro del array de ocupantes) en vez de la
     capa separada `board[x*0x33+y+0xD]`; ocupantes inicializados a 0
     (unidad 0) en vez de 0xFF (=-1 vacio); tras el memset 0xff falto
     poner la capa de flags a 0.
- Hooks inyectables (aun no-op, funciones grandes pendientes de port):
  `setMyStat @0x5fda8` (244 lineas, init de stats desde CHAR_DATA),
  `setUnitImageNumber @0x59290` (tablas de monstruo stride 0x1a),
  `setNpcUnitType @0x59724`, `setOurUnitType @0x5975c`.
- Aprendizaje de aritmetica: `lsls #0x18` + `bpl/bmi` = test del bit 7
  de un byte; `cmp rN,#k; bhi` es unsigned aunque el valor venga
  sign-extendido.

### 20.11 MYSTAT/RESETSTAT: setMyStat @0x5fda8 + resetMyStat @0x5d174 fase A PORTADOS

#### MAPEO vaddr -> file offset (BUG CRITICO de lectura de .got/.data)
- `.got` (sh_addr=0x791ec, sh_offset=0x781ec) y `.data` (sh_addr=0x7a000,
  sh_offset=0x79000) tienen `file_off = vaddr - 0x1000`; `.bss` (addr
  0x1062d8, off 0x1052d4) igual. Leer la vaddr como file offset da basura
  (ej: 0xffffffff). `tools/elfread.py` ya lo maneja; scripts ad-hoc deben
  usar `v2f()`. Los slots GOT guardan la direccion vaddr del dato via
  reloc `R_ARM_RELATIVE`; el contenido real de la variable se lee en
  `v2f(dato)` si el dato es file-backed (ej: MAP_DATA @0xbe2d6), o es
  runtime (.bss: currentFieldMap, hardcoreMode, party struct, waveLevels).

#### setMyStat @0x5fda8 (pdc 0x6fda8) — commit 0fc0e7a
- `port/src/mystat.{h,c}` + CLI `mystat <param2> <hardcore> <dpflag>
  <curmap> <nextmap> <tmpelem> <u2> <u12> <a6>` + golden
  `tests/mystat_test.py`: **120 checks, 0 fallas** (kinds 0-11 x param2
  {0,1} + 16 casos dirigidos).
- Slots: 0x799b8 -> CHAR_DATA @0x10049c (stride 0x1a: +0 kind u8, +2 u16
  -> u[0x11], +4 s16 -> u[0x18] y u[0x14]=cuadrado, +6 u16 -> u[0x83]);
  0x79508 -> MAP_DATA @0xbe2d6 (278 x 0x24: +0 maptype s16, +8 nivel,
  +0xa s16, +0x16 u16 elemento normal, +0x18 u16 elemento hardcore);
  0x794bc -> hardcoreMode @0x1164fc; 0x79324 -> currentFieldMap
  @0x110efe; 0x79328 -> nextFieldMap @0x110efc; 0x79520 -> tmpElement
  @0x10fdcd; 10 u16 de party exp @0x11c570/0x11c56c/0x11c59a/0x11c594/
  0x11c58e/0x11c588/0x11c57c/0x11c57a/0x11c578/0x11c576 (init -1 en
  initFunction, a 0 en la rama param_2==0).
- exp por nivel (setMyStat): nivel 1 -> 2 (kind 9/10 -> 0); nivel 2-29 ->
  kind 3/4/5/7: 20*(lvl-1), kind 6: 50*lvl, kind 8: 4*(lvl-1), 9/10: 0,
  default: 5*(lvl-1); nivel >=30: t=lvl^2*(lvl+1)/3, den=lvl*5-0x3a,
  kind 3/4/5/7: (t+4000)/den*4, kind 6: (t+4000)/den*10, 9/10: 0,
  default: (t+4000)/den (division con signo).
- initUnitAllBuffInfo @0x569a0 (+ initBuffStruct @0x6ba6c): 11 structs
  @0xdc + 6 @0x160 + 4 @0x1a8, stride 0xc, init [0]=0, i32@4=-1, i32@8=0.

#### resetMyStat @0x5d174 (pdc 0x6d174) FASE A — commit d8e2049
- 9984 B asm / 1861 lineas pdc. Porteado 0x5d174-0x5d91c (fase A);
  tail LAB_0006d91e (0x5d91e: equipo/inventario) y FUN_0006d95e (del
  preambulo; devuelve r2 via extraout_r2) quedan como hooks inyectables.
- `port/src/resetstat.{h,c}` + CLI `resetstat <a6> <hardcore> <curmap>
  <nextmap> <b6> <b9> <party90> <party20> <wave5> <wave6> <u2> <u12>
  <u82>` + golden `tests/resetstat_test.py`: **82 checks, 0 fallas**.
- Slots: 0x79564 -> byte @0x11bbf6 (grupo de clase, s8); 0x79550 ->
  bytes @0x11bc09 (clase por grupo, s8); 0x7956c -> BLADE_DUNGEON_DATA
  @0xc378e (120 x 0x10, u16@+4 = nivel extra en maptype 1); 0x79318 ->
  party struct ptr @0x11181c (.bss, doble indireccion: party_lvl =
  (u16)*(P+0x90), case 10 usa (s16)*(P+0x20)); 0x798dc -> waveLevel-add
  @0x110a14 (u16, maptype 5); 0x79b98 -> waveLevel @0x10fdbe (u16,
  maptype 6); 0x793b8 -> ptr runtime @0x110864 (copia viva de CHAR_DATA,
  solo la usa el tail). Literales: DAT_0006d8a8 = 0x5dc (1500),
  DAT_0006d8ac = 0x1d4c (7500). En el tail: DAT_0006dbd4 = 0xfffff464 ->
  slot 0x79318 (party struct) y literal 0xfffffbe8 @0x5dbdc -> slot
  0x79a9c -> CLASS_BASE_STAT_DATA @0x100460 (consumidor localizado).
- **Hallazgo estructural**: el switch de maptype (0x5d216) lee el
  maptype del mapa SIGUIENTE (`(s16)*MAP_DATA[nextFieldMap*0x24]`), pero
  el nivel base (0x5d1e6) y el check maptype==6 (0x5d2e6) usan el mapa
  ACTUAL. Nivel base: `[0x90] = (s16)(s8)cur[8]`; si hardcore,
  `(u16)cur[8] + 0x46`. El registro r4 conserva SIEMPRE la version (u16)
  (sin sign-extend): las formulas de clase y el bloque de elemento usan
  r4, mientras que la exp usa `(s16)[0x90]` leido de memoria. El cap 199
  (comparacion `(s16) > 199`) solo existe en la rama comun
  (0x5d2d0-0x5d2e4, alcansada por maptype 1/2/5) y en maptype 4 inline;
  maptype 0/3/6 NO tienen cap.
- maptype (del mapa siguiente): 1 -> nivel = `(u16)cur[8] - 1 + t` con
  t = u16@BLADE_DUNGEON[(g*0x14+cls)*0x10+4] (g = (s8)*0x11bbf6, cls =
  (s8)*0x11bc09[g]; si cls > 0x13 se usa la ultima entrada del grupo:
  ((g+1)*0x14-1)); 2 -> party_lvl + (u16)nxt[8]; 4 -> igual que 2 pero
  si `(s8)u[0x12] == 0xa` NO toca nivel ni escribe u[0x12]=4 (si aplica:
  cap 199 y u[0x12]=4); 5 -> party_lvl + (u16)nxt[8] + (u16)*0x110a14;
  0/3 -> nivel base sin tocar; 6 (del mapa ACTUAL) -> nivel =
  (u16)*0x10fdbe y u[0x83] = 2 (sin cap).
- exp (0x5d302-0x5d354, jumptable uqi @0x6e990, tabla @0x5d32c = {5,5,5,
  0x33,0x33,0x33,0x24,0x33,6,0x1e,0x1e} bytes->targets): A diferencia de
  setMyStat, NO hay rama cubica de nivel>=30: nivel 1 -> 0 si kind 9/10,
  si no 2; resto: kind 3/4/5/7 -> 20*(lvl-1), 6 -> 50*(lvl-1), 8 ->
  4*(lvl-1), 9/10 -> 0, default -> 5*(lvl-1).
- Elemento (0x5d356-0x5d3fc, jumptable uqi @0x5d368 = {2,0x12,0x24,0x36}):
  b = div((s16)r4, 10)*5 + 50; elem 1 -> w16(0x68)=300 y sVar5=b; elem 2
  -> w16(0x6a)=300 y sVar25=b; elem 3 -> w16(0x66)=300 y sVar37=b; elem 4
  -> w16(0x64)=300 y sVar6=b; resto -> todos 0. (300 = 0x96*2.)
- Formulas de clase (switch (u8)u[0x12], jumptable UHI @0x5d424 =
  halfwords {36,94,149,196,291,392,466,291,36,36,582} -> cases 0/8/9 ->
  0x5d46c, 1 -> 0x5d4e0, 2 -> 0x5d54e, 3 -> 0x5d5ac, 4/7 -> 0x5d66a,
  5 -> 0x5d734, 6 -> 0x5d7c8, 10 -> 0x5d8b0; merges 0x5d6e6/0x5d7a0/
  0x5d7bc/0x5d8e6/0x5d916). Con lvl = (s16)r4, a =
  div((lvl+2)*(25*lvl+50), 10), d27 = div(27*lvl,10), d30 = div(lvl,30),
  d5 = div(lvl,5), sq = (lvl+2)^2:
  - kinds 0/8/9 (default): [0x1c]=[0x20]=a+100; [0x24]=[0x28]=lvl;
    v40 = d27 + d5*d30 + 3*lvl + 20; def = v40 - lvl - 3;
    [0x38]=[0x40]=v40, [0x34]=[0x3c]=def; w16(0x70) = div(sq+50,15);
    w16(0x78)=80, w16(0x7c)=0, w16(0x7e)=100.
  - kind 1: b = div(15*a + 1500, 10); [0x1c]=[0x20]=b; resto como 0/8/9
    pero w16(0x78)=60, w16(0x7e)=200.
  - kind 2: b = div(a+100, 2) (con signo); resto como 0/8/9 con
    w16(0x78)=60, w16(0x7e)=100.
  - kind 3: b = (a+100)*5; hp = div((d27 + d5*d30 + 3*lvl)*18 + 360,10);
    def = hp - lvl - 3; w16(0x78)=80, w16(0x7e)=100.
  - kinds 4/7: m = div(15*a + 1500, 10); b = 5*m; hp como kind 3;
    def = hp-lvl-3; w16(0x78)=60, w16(0x7e)=200.
  - kind 5: b = 5*div(a+100, 2); hp como kind 3; w16(0x78)=60,
    w16(0x7e)=100.
  - kind 6: X = div(105*lvl^2 + 7500, 10)*10; [0x1c]=X siempre; si
    lvl < 20: [0x20] = div(X,3); luego [0x20]=[0x1c] = div(7*[0x20],10);
    hp como kind 3; w16(0x70) = div(div((18*lvl+36)*(lvl+2),10)+100,40);
    w16(0x78)=80, w16(0x7e)=200.
  - kind 10: [0x20]=[0x1c]=[0x24]=[0x28]=1; def = div((s16)*(P+0x20),5)
    con P = *(int*)0x11181c; [0x34]=[0x38]=def; w16(0x70)=0, w16(0x78)=
    100, w16(0x7e)=200.
  - **Cuarteto de elementos post-switch (todas las clases)**:
    [0x48]=def*sVar37/100 (elem 3), [0x44]=def*sVar6/100 (elem 4),
    [0x4c]=def*sVar5/100 (elem 1), [0x50]=def*sVar25/100 (elem 2),
    divisor 100.
- Muls con wrap 2^32: con level_reg grande (hasta 65535 por sumas de u16
  sin cap en maptype 2/5) los productos desbordan; el port replica con
  mul32(). Las divisiones son __divsi3 (= division C con signo).
- Jumptable UHI nuevo documentado: `__gnu_thumb1_case_uhi @0x6e9a4`
  (halfwords: entry*2 + tabla; tabla alineada a 2 desde lr). El helper
  uqi @0x6e990 es identico con ldrb. Tablas de elemento/clase decodificadas
  leyendo bytes crudos del ELF (capstone se desalinea dentro).
- Pendiente: tail LAB_0006d91e (CHAR_DATA u16@rec+2 != 1 -> FUN_0006f832;
  hp/def *4/5 via div(v,-5); agregacion de equipo: struct heroe 0x11e872
  weapon @0x9f / shield @0xd4, getItemWeaponStyle, ITEM_DATA,
  CLASS_BASE_STAT_DATA) y FUN_0006d95e.

## 21. SESION 12 — RENDER DESDE EL POOL, SEGUIDORES EN CADENA, HUD (drawHPMPGage)

### 21.1 npc_register_occ leia la posicion como byte (bug del render-from-grid)
`npc_register_occ` hacía `c_pto(u[0x92])` (byte bajo) en vez de leer el
short de `u+0x92/0x94`: NPC en px=279 registraba 279&0xff=23 -> tile 1.
FIX: cast `(const short *)(u + 0x92)` en `port/src/npc.c` (mismo patron que
usa `refresh_unit_arrays`).

### 21.2 El render NO debe leer el grid de ocupantes (arquitectura)
El grid `board+0x472c` es de colision/intercambio, no de render:
- `eventGateCheck sub==2` escribe 0x7f (borra ocupantes de celdas trigger).
- `eventGateCheck sub==0` escribe 200 en la copia capa3 (warps).
- `dropUnit`/`setUnitMapObjPosition` escriben idx plano (sin |0x80).
El original dibuja unidades desde las listas `unit_index`/`unit_counts`
(drawUnit @0x31991) fila por fila con z-order por Y. El render de rayapp
ahora itera el pool activo (byte 0xd8) por fila `cPtO(py)==row`, orden por
py. Con esto los NPC/enemigos ya no desaparecen al acercarse.

### 21.3 drawHPMPGage @0x37de2 (Ghidra 0x47de2): geometria exacta
- Firma (x, y, value, max, type); type 0 = width 0x43, !=0 = 0x4a. El caller
  esta corrompido: NO se puede confirmar que barra es cada type; los tiles
  de playing_63 son rojo-marron oscuro (type 0) y dorado (type 1) — tipico
  HP/EXP (el port lo cablea como HP/MP por defecto).
- fill = value*width/max via `__aeabi_idiv`.
- var_1ch = 0xb (HP) / 5 (MP) = fila del tile de fill en el sprite.
- Sprite = `gamePlayingImg + 0xfc`: array de 74 punteros cargado por
  `loadPlayingImgs @0x603d6` con `res/img/playing/playing_%d.png` ->
  indice 0xfc/4 = 63 = **playing_63.png** (la hoja desde la que el gauge
  corta sus tiles; la lectura previa de esta imagen como cartel "SHOP"
  quedaba sin explicar — la imagen contiene mas elementos ademas de los
  tiles de fill).
- GRP_DrawSubImageEX(x, y, w, h, img, srcx, srcy) (orden confirmado por
  objdraw.c): slices w=2 h=6 en (0x15, srcy); fill>2: fill-=2, segs=fill>>1,
  odd=fill&1; slice impar w=1; cap final w=2 desde (0x17, srcy). Total
  pintado = fill px.
- Quirk: fill 1..2 -> segs=odd=0 y el cap sale en x+2 (literal del asm).
- El marco del gauge lo pinta el caller, corrompido en el pdc
  (fcn.000568f8, XREFS(32) sin cuerpo): el port usa marco vectorial
  (tecnica del motor: drawGage @0x39d64 con GRP_FillBorderBox). Deuda:
  localizar el sprite real del marco.
- Stats del record: HP u+0x1c/0x20, MP u+0x24/0x28 (i32), nivel u16 u+0x70.
- El HUD de quick-slots de skill (fcn.0003db36) lee las mismas offsets
  u+0x1c..0x28 y usa iconos de 0x26 px — candidato para M3.
