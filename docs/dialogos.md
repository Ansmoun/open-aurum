# Sistema de diálogos — AurumBladeEX

Documento de referencia exhaustivo sobre el subsistema de diálogos del APK
original de AurumBladeEX. Consolida todo lo descubierto durante el proceso
de ingeniería inversa: formato binario, codificación, estructura de los
datos, anomalías conocidas del binario original, algoritmo de parsing,
estructura de salida, y estrategia para el remake.

Este documento es autocontenido. No requiere leer `hallazgos.md` para
comprender el sistema completo.

## 1. Resumen ejecutivo

El juego almacena todo su guion de diálogo en 1257 archivos binarios
distribuidos en tres conjuntos paralelos:

- `assets/res/diaData/diaData_N.dat` (419 archivos) — coreano
- `assets/res/JDIADATAN.dat` (419 archivos) — japonés
- `assets/res/EDIADATAN.dat` (419 archivos) — inglés

Cada archivo corresponde a una escena del juego, identificada por el número
`N`. Los tres archivos con el mismo `N` contienen la misma escena traducida
a cada idioma. La correspondencia N↔N está validada sobre el corpus
completo: mismo número de entradas y misma secuencia de interlocutores en
los tres idiomas, con tres excepciones documentadas en la sección 8.

Los archivos son de tamaño reducido (típicamente entre 30 bytes y 3 KB),
con formato binario propio, altamente estructurado y verificado empíricamente
sobre el 100% del corpus.

El corpus total contiene **1712 entradas de diálogo por idioma**, sumando
**5136 entradas** en los tres idiomas. La distribución de tamaños en UTF-8
es: 115 806 bytes (coreano), 130 261 bytes (japonés), 76 589 bytes (inglés).

## 2. Estructura del corpus

### 2.1 Distribución de archivos

| Conjunto | Directorio | Prefijo | Cantidad | Codificación |
|---|---|---|---|---|
| Coreano | `assets/res/diaData/` | `diaData_` | 419 | EUC-KR |
| Japonés | `assets/res/` | `JDIADATA` | 419 | Shift-JIS |
| Inglés | `assets/res/` | `EDIADATA` | 419 | EUC-KR (texto ASCII) |

### 2.2 Nomenclatura

Los tres conjuntos usan el número de escena como identificador común.
Ejemplos de correspondencia:

- `diaData/diaData_255.dat` ↔ `JDIADATA255.dat` ↔ `EDIADATA255.dat`
- `diaData/diaData_418.dat` ↔ `JDIADATA418.dat` ↔ `EDIADATA418.dat`

El número N abarca el rango 1–419 sin huecos. La asignación de N a escena
del juego es desconocida por ahora: no se ha determinado qué número
corresponde a qué momento de la historia. Esta información probablemente
reside en `mapData` o en el bytecode del motor.

### 2.3 Tamaños típicos

| Rango | Frecuencia observada | Ejemplo |
|---|---|---|
| 30–100 bytes | Escenas de una sola entrada | `EDIADATA93.dat` (30 bytes) |
| 100–400 bytes | Escenas de 2–5 entradas | `JDIADATA85.dat` (75 bytes) |
| 400–900 bytes | Escenas de 5–15 entradas | `EDIADATA255.dat` (720 bytes) |
| 900–3000 bytes | Escenas largas o de jefe | `EDIADATA411.dat` (1926 bytes) |

El tamaño máximo esperado por el formato es 419 archivos × ~1 KB promedio,
es decir, corpus muy manejable en memoria. El archivo más grande observado
es `EDIADATA411.dat` con 1926 bytes.

## 3. Formato binario

### 3.1 Estructura de alto nivel

~~~
struct DialogFile {
    uint8  entry_count;
    Entry  entries[entry_count];
};

struct Entry {
    uint8 speaker;    // identificador del interlocutor
    uint8 flag;       // 0x00 en la mayoría, 0x01 en escenas multi-página
    uint8 length;     // longitud del payload en bytes (máximo 255)
    uint8 separator;  // siempre 0x00
    uint8 payload[length];
};
~~~

Todas las cantidades son enteros sin signo de 8 bits. Los archivos no
tienen cabecera mágica ni firma: comienzan directamente con el conteo de
entradas.

### 3.2 Semántica de los campos

**`entry_count`** (1 byte). Número de entradas de diálogo en el archivo.
Rango observado: 1 a 43 (`EDIADATA411.dat` tiene 43 entradas). No hay un
límite lógico impuesto por el formato más allá de 255, pero en la práctica
las escenas se fragmentan en archivos separados antes de superar 50
entradas.

**`speaker`** (1 byte). Identificador del personaje que habla. El valor
`0x00` está reservado para el protagonista (jugador). El resto de valores
identifican NPCs, jefes, narradores y marcadores de sistema. Se detalla en
la sección 5.

**`flag`** (1 byte). En la gran mayoría de archivos vale `0x00`. En escenas
con estructura multi-página o con opciones de diálogo vale `0x01`. La
semántica exacta del bit o bits codificados no se ha determinado más allá
de la observación de su presencia. En el corpus completo, el 99.3% de las
entradas tienen `flag = 0x00`. Las entradas con `flag != 0x00` se
concentran en escenas 413, 416, 418 y EDIADATA93 (los cuatro casos que
originalmente rompían el parser inicial).

**`length`** (1 byte). Longitud del payload en bytes, sin contar los 4
bytes de la cabecera del Entry. El máximo teórico es 255 bytes. En la
práctica los payloads oscilan entre 5 y 125 bytes. Si una línea de diálogo
excede los 255 bytes en UTF-8, el binario original la divide en múltiples
Entries consecutivas con el mismo speaker.

**`separator`** (1 byte). Siempre `0x00`. Se desconoce si en alguna
variante del motor tiene otro uso. En el corpus completo, el 100% de las
entradas válidas tienen este byte en cero. Su presencia sugiere que el
formato reservó espacio para un campo futuro que nunca se usó.

**`payload`** (`length` bytes). El texto del diálogo codificado según el
conjunto. Ver la sección 4 para detalles sobre codificación. No termina en
byte nulo ni en salto de línea; el tamaño está delimitado exclusivamente
por `length`.

### 3.3 Ejemplo canónico

Bytes del archivo `diaData_105.dat` (188 bytes, primeras 32):

~~~
04 42 00 1d 00 be c6 b4 cf 7e 20 b3 aa c0 b8 b8
ae 20 bf a9 b1 e2 bc ad 20 b6 c7 20 ba b8 b3 d7
~~~

Descomposición de la primera entry:

- `04` — `entry_count` = 4
- `42` — `speaker` = 0x42 (Kremlin, el coleccionista de cristales)
- `00` — `flag` = 0x00
- `1d` — `length` = 29
- `00` — `separator` = 0x00
- `be c6 b4 cf 7e 20 b3 aa c0 b8 b8 ae 20 bf a9 b1 e2 bc ad 20 b6 c7 20 ba b8 b3 d7` (29 bytes) — "아니~ 나으리 여기서 또 보네요" en EUC-KR

La segunda entry comienza en el byte 34 del archivo (4 bytes de cabecera
+ 29 de payload):

- `42` — `speaker` = 0x42
- `00` — `flag` = 0x00
- `26` — `length` = 38
- `00` — `separator` = 0x00
- ... y así hasta agotar las 4 entries.

### 3.4 Esquema A (compatible, no usado por el parser)

~~~
struct Entry {
    uint8  speaker;
    uint16 length_be;  // big-endian, 2 bytes
    uint8  separator;
    uint8  payload[length_be];
};
~~~

Este esquema es numéricamente equivalente al esquema B cuando
`flag == 0x00` y el byte alto de `length_be` es `0x00` (es decir, payload
menor a 256 bytes, que es el 100% del corpus).

En la práctica: al interpretar los bytes `42 00 1d 00` como
`speaker=0x42, len_be=0x001d=29, sep=0x00`, se obtiene el mismo resultado
que interpretándolos como `speaker=0x42, flag=0x00, len=0x1d=29, sep=0x00`.

El esquema A se usó inicialmente como hipótesis y funcionaba para 409 de
419 escenas porque todas ellas tienen `flag == 0x00`. Falló en las 10
escenas donde `flag != 0x00`, que son precisamente las que revelaron el
esquema B.

**El esquema A queda documentado por su valor histórico y de diagnóstico
pero no se usa en el extractor final.** El extractor prueba B primero,
luego A como fallback, luego 3B.

### 3.5 Esquema 3B (para EDIADATA93)

~~~
struct Entry {
    uint8 speaker;
    uint8 length;
    uint8 separator;
    uint8 payload[length];
};
~~~

Sin campo `flag`. Esquema de 3 bytes de cabecera. Consume exactamente
`EDIADATA93.dat` y ningún otro archivo del corpus. Se incluye en el
extractor como último recurso.

### 3.6 Hipótesis descartadas

Durante el desarrollo se probaron siete esquemas alternativos, todos
descartados con evidencia:

| Esquema | Descripción | Veredicto |
|---|---|---|
| H1 | `[speaker][len_be:u16][sep][payload]` | Equivalente a B cuando flag=0 |
| H2 | `[speaker][len_be:u16][payload]` sin sep | Rechazado |
| H3 | `[speaker][total_size_be][payload:size-3]` | Rechazado |
| H4 | `[speaker][next_abs_be][sep][payload]` | Rechazado |
| H5 | `[speaker][next_abs_be][payload]` | Rechazado |
| H6 | `[speaker][next_rel_be][sep][payload]` | Rechazado |
| H7 | `[speaker][next_rel_be][payload]` | Rechazado |
| B | `[speaker][flag][len][sep][payload]` | **Aceptado (418/419)** |
| 3B | `[speaker][len][sep][payload]` | **Aceptado (1/419)** |
| swapped | `[flag][speaker][len][sep][payload]` | Rechazado semánticamente |

El esquema `swapped` merece comentario especial: consume archivos hasta EOF
y por eso supera la prueba de "parsing exacto", pero produce resultados
semánticamente inválidos. Asigna `speaker = 0` (protagonista) a todas las
entradas, cuando entradas como "You cannot pass without Kazam's permission"
claramente son pronunciadas por un NPC guardián, no por el jugador. Este
ejemplo ilustra que "consume hasta EOF" no es condición suficiente para
validar un parser; debe acompañarse de validación semántica.

## 4. Codificación del payload

### 4.1 Coreano (`diaData/diaData_N.dat`)

**Codificación: EUC-KR**. Verificado empíricamente: los bytes `b3 aa c0 b8`
decodifican correctamente como "나으" (na-eu) en EUC-KR y fallan en Shift-JIS
o UTF-8.

EUC-KR es una extensión del juego de caracteres KS X 1001 (también llamado
KS C 5601), que codifica hangul (sílabas coreanas) y hanja (caracteres
chinos usados en coreano) en dos bytes por carácter. La primera mitad de
cada par (bytes `0xA1`–`0xFE`) define el bloque, la segunda el carácter
dentro del bloque.

Ejemplos verificados:

| Bytes | Decodificación EUC-KR | Significado |
|---|---|---|
| `b3 aa c0 b8` | 나으 | "señor" (tratamiento) |
| `bf a9 b1 e2` | 여기 | "aquí" |
| `b6 c7` | 또 | "otra vez" |
| `ba b8 b3 d7` | 보네 | "veo" |

### 4.2 Japonés (`JDIADATAN.dat`)

**Codificación: Shift-JIS** (también conocido como SJIS o MS Kanji).
Verificado empíricamente: los bytes `83 4a 83 49 83 58` decodifican
correctamente como "カオス" (Kaosu) en Shift-JIS.

Shift-JIS es una codificación de longitud variable para japonés. Los bytes
`0x81`–`0x9F` y `0xE0`–`0xEF` son prefijos de caracteres de dos bytes; los
bytes `0xA1`–`0xDF` codifican katakana de ancho medio en un solo byte. Los
bytes `0x00`–`0x7F` son ASCII.

Ejemplos verificados:

| Bytes | Decodificación Shift-JIS | Significado |
|---|---|---|
| `83 4a 83 49 83 58` | カオス | "Caos" |
| `82 a0 82 c8 82 bd` | あなた | "tú" |
| `8f 8a 82 c5 82 b7` | 挑戦です | "es un desafío" |

### 4.3 Inglés (`EDIADATAN.dat`)

**Codificación: EUC-KR con texto en ASCII**. Esta es la parte más
contraintuitiva del sistema, y motivó parte del análisis más profundo
durante la ingeniería inversa.

El texto inglés es ASCII puro (bytes `0x20`–`0x7E`). Pero cuando una frase
inglesa contiene puntuación tipográfica, en lugar de usar puntuación ASCII
directa (`'`, `"`, `...`), el binario original usa secuencias EUC-KR del
bloque latino extendido:

| Bytes | Decodificación EUC-KR | Unicode | Uso |
|---|---|---|---|
| `a1 af` | ’ | U+2019 | Apóstrofo tipográfico |
| `a1 a6` | … | U+2026 | Puntos suspensivos |

Ejemplo: `EDIADATA255.dat` contiene `I\xa1\xafs safe now` que en EUC-KR
decodifica como `I’m safe now`.

**Por qué no es Shift-JIS.** Durante el análisis inicial se asumió que los
tres conjuntos usaban codificaciones asiáticas distintas (EUC-KR, Shift-JIS,
y alguna otra para inglés). Al probar Shift-JIS sobre `EDIADATA`, las
secuencias `a1 af` decodifican como los caracteres de ancho medio `｡ｯ`
(U+FF61 U+FF6F), que no tienen sentido en contexto. Al probar EUC-KR, las
mismas secuencias decodifican como apóstrofo tipográfico, que sí tiene
sentido.

Conclusión: el motor del juego tenía dos rutas de codificación en su capa
JNI (`JNI_CreateANSITextImage` y `JNI_CreateUTFTextImage`). La ruta ANSI
era en realidad un decodificador EUC-KR genérico que funcionaba tanto para
texto coreano completo como para texto ASCII con inserciones del bloque
latino extendido. Por eso el inglés se sirve por la misma ruta que el
coreano.

**Implicación práctica para el extractor.** `EDIADATA` debe decodificarse
con `euc-kr`, no con `ascii` ni con `shift-jis`. El extractor final usa
`euc-kr` para los tres conjuntos excepto `JDIADATA` que usa `shift-jis`.

### 4.4 Tabla resumen de codificaciones

| Conjunto | Codificación de payload | Códec Python | Ruta JNI del motor original |
|---|---|---|---|
| `diaData` | EUC-KR | `euc-kr` | `JNI_CreateANSITextImage` |
| `JDIADATA` | Shift-JIS | `shift-jis` | `JNI_CreateANSITextImage` |
| `EDIADATA` | EUC-KR (texto ASCII + puntuación tipográfica) | `euc-kr` | `JNI_CreateANSITextImage` |

Los tres conjuntos usan la misma ruta JNI (ANSI). Ninguno usa
`JNI_CreateUTFTextImage` en el binario original. Ese símbolo existe en el
`.so` pero no se invoca en el código del juego.

## 5. Interlocutores (speaker_id)

### 5.1 Rango y distribución

El corpus completo contiene 38 valores distintos de `speaker` entre `0x00`
y `0xf7`. La distribución no es uniforme. El protagonista (`0x00`) aparece
1764 veces sobre 5136 entradas totales (34.3%), lo que confirma su rol como
interlocutor por defecto.

Tabla completa de speakers ordenada por frecuencia de aparición:

| ID | Apariciones | Escenas | Primer texto (coreano) |
|---|---|---|---|
| `0x00` | 1764 | 216 | "그 지긋지긋한 것도 오늘까지다..." |
| `0x11` | 426 | 21 | "이티_싫어_화자" |
| `0x1e` | 345 | 40 | "난 소설가야" |
| `0x3b` | 300 | 24 | "이티_점점_화자" |
| `0x23` | 264 | 22 | "이티_점점_화자" |
| `0x0f` | 201 | 19 | "이티_싫어_화자" |
| `0x24` | 189 | 26 | "모험가님 안녕하세요~" |
| `0x14` | 186 | 23 | "이티_주의_화자" |
| `0x12` | 174 | 18 | "아직도 못 알아냈느냐, 멍청한 놈들." |
| `0x3d` | 146 | 16 | "크윽...인간, 나를 좀 도와줘..." |
| `0x25` | 123 | 20 | "난 마음이 너그러워..." |
| `0x42` | 114 | 14 | "절 평범한 몬스터와 똑같이 취급하면..." |
| `0x3e` | 113 | 17 | "카잠님의 허락이 없으면..." |
| `0x22` | 108 | 12 | "이런, 기둥 뒤에 숨어있는 날..." |
| `0x41` | 96 | 9 | "아닛 넌 인간? 너도 여길 지나가겠다고?..." |
| `0x15` | 84 | 8 | "이티_점점_화자" |
| `0x3c` | 54 | 7 | "으으...당신에게는 블레이드의 기운이..." |
| `0x7e` | 51 | 7 | "...호호호호!! 내 보물을 노리고..." |
| `0x7f` | 51 | 8 | "후후후후...이곳에 인간이 찾아오는 건..." |
| `0x2c` | 45 | 7 | "난 이웃 마을에서 대장장이 일을 하고 있지" |
| `0x33` | 42 | 4 | "나는 영혼 연구가..." |
| `0x36` | 33 | 7 | "킁킁...인간인가...킁" |
| `0x0d` | 27 | 1 | "허걱! 벌써 돌아온거야? 크렘린 형?..." |
| `0x1f` | 24 | 4 | "오오, 기다리고 있었다!..." |
| `0x71` | 21 | 2 | "[생명의 결정체]를 가져간 것이 바로 너인가!" |
| `0x2d` | 21 | 1 | "이티_주의_좌표_12_16" |
| `0x10` | 18 | 1 | "꿀꿀! 돼지 던전에 찾아왔나?..." |
| `0x2b` | 18 | 4 | "아버지를 아시는 분인가요?..." |
| `0x6b` | 18 | 6 | "...당신을 살릴 수 있는 방법은 이것뿐..." |
| `0x80` | 15 | 4 | "나의 시험을 통과해야만..." |
| `0x69` | 12 | 3 | "기다려!!!!!!!!" |
| `0xf7` | 12 | 2 | "나는 이 생명의 숲을 지키는 숲지기 우든이다!!!" |
| `0x26` | 9 | 1 | "허허허~ 난 꽤 쓸만한 물건들을 가지고 있지" |
| `0x2a` | 9 | 1 | "아직 당신의 모험은 끝나지 않았습니다" |
| `0xa1` | 9 | 1 | "또 인간이 쳐들어 오다니...!!!" |
| `0x13` | 6 | 2 | "고든님!! 우든 디스트럭터가 나타나기 전에..." |
| `0xd2` | 5 | 2 | "두웨인님의 허락이 없으면 통과 시킬 수 없다!" |
| `0x6f` | 3 | 1 | "캬오!" |

### 5.2 Observaciones sobre la tabla

**Marcadores `이티_` (iti_).** Cinco speakers (`0x0f`, `0x11`, `0x14`,
`0x15`, `0x23`, `0x3b`) tienen como primer texto cadenas del tipo
`이티_싫어_화자`, `이티_주의_화자`, `이티_점점_화자`. La partícula `이티`
es transliteración de "ITI" o "ETI". El sufijo `_화자` significa "hablante".
Se interpreta como marcadores de prueba del desarrollo: el campo `speaker`
apunta a un ID que en el binario original resuelve a un personaje que
pronuncia su emoción en lugar de texto real. **En el remake estos speakers
deben mapearse a personajes genéricos o eliminarse.**

**Identificaciones probables por contexto narrativo:**

| ID | Identificación probable | Evidencia |
|---|---|---|
| `0x00` | Protagonista (jugador) | Aparición masiva, textos de reacción |
| `0x0d` | Kremlin (hermano de alguien) | Texto: "크렘린 형?" ("¿hermano Kremlin?") |
| `0x41` | NPC góblin aliado | "아닛 넌 인간?" — reconocimiento de humano |
| `0x42` | Kremlin el coleccionista | Se presenta como "크렘린" en `scene_0032` |
| `0x6b` | Antagonista/Voz de sistema | Frases imperativas, "돌아가라!!" |
| `0x71` | Guardián de la torre | "현자님의 명령대로..." |
| `0x7e` | Kraken (hermana mayor) | "내 이름은 크라켄" en `scene_0143` |
| `0x7f` | Espíritu del agua | "언니는..." (se refiere a Kraken como hermana) |
| `0x80` | Guardián del elixir | "불사의 엘릭서는 저 안쪽에 있다" |
| `0xf7` | Wooden Forester | "숲지기 우든이다!!!" — se nombra a sí mismo |
| `0xd2` | Guardián de Dwayne | "두웨인님의 허락이 없으면..." |

**IDs altos como `0xa1`, `0xd2`, `0xf7`.** El rango de speaker es de 1
byte y el binario original no impone límites. Valores por encima de `0x80`
son válidos. Probablemente el byte de `speaker` es en realidad una
estructura con bits de tipo (NPC, jefe, narrador, sistema) en los bits
altos y un índice en los bajos. Sin el bytecode del motor o las tablas
`CHAR_DATA`/`CHAR_NAME` del `.so`, no se puede decodificar esta estructura.

**Nota crítica para el remake.** El mapeo de `speaker_id` a personaje real
no se puede completar solo con los archivos de diálogo. Requiere cruzar con
la tabla `CHAR_NAME` del `.so` o con los sprites de retrato de
`dialogHead_#.png`. La extracción actual guarda `speaker_id` como número;
el motor nuevo debe resolverlo a un retrato, un nombre y opcionalmente un
color de texto.

## 6. Algoritmo de parsing

### 6.1 Pseudocódigo del extractor

~~~
función parse_dialog(buf):
    count = buf[0]
    pos = 1
    entradas = []
    para i desde 0 hasta count-1:
        si pos + 4 > len(buf): falla
        speaker = buf[pos]
        flag    = buf[pos + 1]
        length  = buf[pos + 2]
        sep     = buf[pos + 3]
        si sep != 0: falla
        fin = pos + 4 + length
        si fin > len(buf): falla
        payload = buf[pos+4 : fin]
        entradas.append((speaker, flag, payload))
        pos = fin
    si pos != len(buf): falla
    retorna entradas
~~~

El algoritmo prueba primero el esquema B, luego A, luego 3B. El primero
que consuma el archivo exactamente hasta EOF (sin bytes residuales) se
acepta.

### 6.2 Condiciones de fallo

Un parser falla si:

1. Algún `separator` distinto de `0x00`.
2. Algún `length` que haga que el payload exceda el archivo.
3. Bytes residuales tras procesar `entry_count` entradas.

Estas tres condiciones garantizan que un archivo consumido hasta EOF con
separadores en cero tiene alta probabilidad de ser parseado correctamente.
La cuarta condición de validación (semántica) se aplica después: los
speakers de un archivo no deberían ser todos `0x00` si el texto claramente
tiene múltiples interlocutores.

### 6.3 Estructura de salida del extractor

Cada escena se escribe como un archivo JSON individual en
`assets-extracted/dialogs/scene_NNNN.json` con la estructura:

~~~
{
  "scene": 418,
  "coreano": {
    "format": "B",
    "entries": [
      {"speaker": 17, "text": "자네도 도전하러 온 건가?"},
      {"speaker": 0, "text": "도전이요? 이곳은 어떤 곳인가요?"},
      ...
    ]
  },
  "japones": {
    "format": "B",
    "entries": [...]
  },
  "ingles": {
    "format": "B",
    "entries": [...]
  }
}
~~~

Cada idioma incluye el esquema con el que fue consumido (`B` o `3B`) para
facilitar la depuración.

### 6.4 Resumen de resultados de extracción

| Métrica | Valor |
|---|---|
| Escenas procesadas | 419 |
| Escenas por esquema B | 1256 archivos (418 escenas × 3 idiomas, más 2 archivos de la escena 418) |
| Escenas por esquema 3B | 1 archivo (EDIADATA93) |
| Errores de extracción | 0 |
| Escenas con integridad entre idiomas | 416 de 419 |
| Escenas con divergencia de speaker | 3 (ver sección 8) |

## 7. Estructura del corpus extraído

### 7.1 Layout de directorios

~~~
assets-extracted/
└── dialogs/
    ├── _anomalies.json           — sidecar con divergencias entre idiomas
    ├── scene_0001.json
    ├── scene_0002.json
    ├── ...
    ├── scene_0419.json
    └── (419 archivos en total)
~~~

### 7.2 Contenido de `_anomalies.json`

El sidecar documenta las tres escenas con divergencias entre idiomas. Su
estructura es:

~~~
{
  "schema_version": 1,
  "description": "Divergencias de speaker entre idiomas detectadas en el binario original.",
  "items": [
    {
      "scene": 82,
      "entry_index": 1,
      "divergent_lang": "ingles",
      "value": 61,
      "expected_majority": 62,
      "langs_agreeing": ["coreano", "japones"],
      "hypothesis": "..."
    },
    ...
  ]
}
~~~

Los items se detallan en la sección 8.

### 7.3 Estadísticas del corpus

| Idioma | Entradas | Bytes UTF-8 |
|---|---|---|
| Coreano | 1712 | 115 806 |
| Japonés | 1712 | 130 261 |
| Inglés | 1712 | 76 589 |
| **Total** | **5136** | **322 656** |

El coreano y el japonés son sistemáticamente más extensos que el inglés
porque ambos idiomas usan caracteres multibyte en UTF-8, mientras que el
inglés usa ASCII puro. La diferencia entre coreano (115 KB) y japonés
(130 KB) refleja que el japonés usa más kanji (3 bytes UTF-8 por carácter)
frente a más hangul (3 bytes UTF-8 por carácter también, pero con menos
caracteres totales). Diferencia no significativa.

## 8. Anomalías conocidas del binario original

Tres escenas tienen divergencias entre los tres idiomas que **no son
errores del extractor**. Son errores del binario original que el remake
debe conocer.

### 8.1 Escena 82, entry 1, inglés

| Aspecto | Valor |
|---|---|
| Escena | 82 |
| Índice de entry | 1 |
| Idioma divergente | inglés |
| Speaker en inglés | `0x3d` (61) |
| Speaker en coreano/japonés | `0x3e` (62) |
| Diferencia | Un byte |

**Causa probable.** El build inglés del binario tiene un byte distinto en
esa entrada. Puede ser un error de traducción (el traductor asignó mal el
speaker) o una corrupción de un byte durante la compilación.

**Consecuencia.** Si `0x3d` y `0x3e` corresponden a personajes distintos,
el remake deberá decidir cuál es el correcto. La escena 82 tiene dos
entradas. El texto de la entry 1 es una línea corta pronunciada por el
guardián Kazam. Tanto `0x3d` como `0x3e` podrían ser Kazam. Requiere
verificación cruzada con `CHAR_NAME`.

**Acción en el remake.** Tratar la entry 1 de la escena 82 en inglés como
si tuviera `speaker=0x3e` (valor mayoritario). Documentar la decisión.

### 8.2 Escena 89, entry 1, japonés

| Aspecto | Valor |
|---|---|
| Escena | 89 |
| Índice de entry | 1 |
| Idioma divergente | japonés |
| Speaker en japonés | `0x3d` (61) |
| Speaker en coreano/inglés | `0x00` (0) |
| Diferencia | Un byte |

**Causa probable.** Similar al caso anterior. El build japonés tiene un
byte distinto. Como `0x00` es el protagonista y la escena tiene 10
entradas alternando entre `0x3d` y `0x00` (Kazam y protagonista), la
entry 1 en japonés tiene asignado un speaker que en los otros dos idiomas
es el protagonista.

**Consecuencia.** La línea 1 de la escena 89 en japonés es una respuesta
del protagonista en coreano e inglés, pero tiene asignado a Kazam en
japonés. El remake debe priorizar el mayoritario (`0x00`) y documentar la
divergencia.

### 8.3 Escena 93, entry 0, inglés

| Aspecto | Valor |
|---|---|
| Escena | 93 |
| Índice de entry | 0 |
| Idioma divergente | inglés |
| Speaker en inglés | `0x00` (0) |
| Speaker en coreano/japonés | `0xd2` (210) |
| Diferencia | Falta el byte de speaker |

**Causa probable.** El archivo `EDIADATA93.dat` está **truncado**. Mide 30
bytes. Los archivos coreano y japonés equivalentes miden 28 y 29 bytes
respectivamente y usan el esquema B (cabecera de 4 bytes por entry). El
archivo inglés no encaja en B ni en `swapped`; solo consume con 3B
(cabecera de 3 bytes).

La interpretación más plausible: al construir el archivo inglés se perdió
el byte `speaker=0xd2` (210). El motor original, si aún existiera,
fallaría al cargarlo o interpretaría el archivo incorrectamente. El
extractor actual lo procesa con 3B y reporta `speaker=0x00` como fallback.

**Consecuencia.** El texto de la escena 93 en inglés ("For the Goblin's
glory!") debe asignarse al speaker `0xd2` (mayoritario) en el remake.

**Acción en el remake.** Ignorar el `speaker` extraído del archivo inglés
para esta escena y usar `0xd2`. Documentar la decisión.

### 8.4 Impacto agregado

De 419 escenas totales, 416 son íntegras entre los tres idiomas. Las 3
escenas con divergencia se resuelven aplicando el criterio del voto
mayoritario (el valor que coincide en al menos dos de los tres idiomas).

**Ninguna de las tres afecta al texto en sí**, solo al campo `speaker`.
El texto de cada entrada está íntegro en los tres idiomas. La traducción
al español no se ve afectada por estas anomalías.

## 9. Estrategia para el remake

### 9.1 Uso del corpus extraído

El corpus de 419 JSON en `assets-extracted/dialogs/` se usa en el motor
nuevo (LÖVE2D) como fuente de diálogos. No se requiere re-extraer nada
del APK original en runtime.

### 9.2 Traducción al español

El corpus se traduce al español manteniendo la estructura JSON. Se añade
una clave `espanol` a cada archivo `scene_NNNN.json` con la misma
estructura que `coreano`, `japones` e `ingles`:

~~~
{
  "scene": 418,
  "coreano": {...},
  "japones": {...},
  "ingles": {...},
  "espanol": {
    "format": "B",
    "entries": [
      {"speaker": 17, "text": "¿También vienes a desafiarme?"},
      ...
    ]
  }
}
~~~

La longitud de cada traducción no está limitada por el formato original
(máximo 255 bytes en EUC-KR / Shift-JIS), porque el motor nuevo usa
UTF-8 sin restricción de tamaño por entry. Los JSON pueden contener
strings de longitud arbitraria.

### 9.3 Resolución de `speaker_id` en runtime

El motor nuevo debe tener una tabla que mapee `speaker_id` (0x00 a 0xf7)
a tres datos: nombre visible del personaje, color del texto en la caja de
diálogo, y sprite de retrato (referencia a `dialogHead_#.png`).

Esta tabla no se puede construir solo con los JSON de diálogo. Requiere
cruzar con:

1. La tabla `CHAR_NAME` del `.so` (pendiente de extraer).
2. Los retratos `dialogHead_#.png` (8 archivos, ya extraídos).
3. La tabla `CHAR_DATA` del `.so` (pendiente de extraer).

**Plan provisional.** Para el MVP del motor nuevo, usar una tabla mínima
con los personajes confirmados por contexto narrativo (los 11 listados en
la sección 5.2) y asignar el resto a un "NPC genérico" con retrato neutro.
Completar la tabla cuando se extraiga `CHAR_NAME`.

### 9.4 Eliminación de marcadores de prueba

Los speakers `0x0f`, `0x11`, `0x14`, `0x15`, `0x23`, `0x3b` con textos
`이티_싫어_화자`, `이티_주의_화자`, `이티_점점_화자` son marcadores de
prueba del desarrollo original. Se reconocen por el prefijo `이티_` y el
sufijo `_화자`.

**Acción en el remake.** En la tabla de speakers, mapear estos IDs a
personajes genéricos del juego (guardias, soldados, aldeanos) según el
contexto de la escena. El texto del marcador en sí no debe aparecer en el
juego final.

### 9.5 Control de flujo narrativo

Los archivos JSON contienen solo texto. La lógica de qué escena se activa
cuándo, qué opción lleva a qué siguiente escena, y qué efectos tiene cada
opción sobre el estado del juego, no reside en `diaData`. Reside en
`mapData` (para asociar escena a posición del mapa) y en el motor
original (para la lógica de branching).

**Pendiente para el remake.** Una vez extraído `mapData`, se debe mapear
qué escenas se disparan al entrar a qué zonas. La lógica de opciones
múltiples (si una escena tiene `flag=0x01` en alguna entry) requiere
análisis adicional del motor.

### 9.6 Formato de exportación final

El motor LÖVE2D puede leer directamente los JSON. Para el corpus final de
distribución se recomienda:

1. Fusionar los 419 JSON en un único archivo `dialogs.es.json` (o similar).
2. Comprimir con el formato nativo de LÖVE (`love.filesystem` con `zip`).
3. Incluir la tabla de speakers resuelta.

El corpus extraído actual (419 archivos separados) es útil para revisión
humana y traducción, pero no para distribución.

## 10. Referencias cruzadas

### 10.1 Con otros subsistemas

| Subsistema | Relación con diálogos |
|---|---|
| `mapData` | Asocia escenas a posiciones del mapa. Sin él no se sabe cuándo activar cada `scene_NNNN.json`. |
| `CHAR_DATA` / `CHAR_NAME` (en `.so`) | Resuelve `speaker_id` a nombre y retrato. |
| `dialogHead_#.png` | Sprite de retrato por personaje. 8 archivos en total. |
| `*DefineData.dat` | No afecta al sistema de diálogo. |
| `classes.dex` | No contiene lógica de diálogo. Es solo el shell de Android. |

### 10.2 Con el documento `hallazgos.md`

Este documento es la referencia detallada. `hallazgos.md` mantiene una
sección 6.1 condensada que apunta a este documento para los detalles
completos. Los cambios en el formato o en las anomalías se reflejan
primero aquí y luego se resumen en `hallazgos.md`.

### 10.3 Scripts asociados

| Script | Función |
|---|---|
| `tools/extract_dialogs.py` | Extractor completo con triple fallback. Ejecutable con `python3`. |
| `tools/format-verify2-*.txt` | Reportes de verificación de hipótesis de formato. |
| `tools/speaker-audit-*.txt` | Reporte de auditoría de speakers y anomalías. |

## 11. Estado y pendientes

### 11.1 Completado

- [x] Extracción del APK y localización de los tres conjuntos.
- [x] Determinación de codificaciones (EUC-KR, Shift-JIS, EUC-KR con ASCII).
- [x] Confirmación del formato binario (esquema B + 3B fallback).
- [x] Implementación del extractor con validación estricta hasta EOF.
- [x] Extracción del 100% del corpus sin errores.
- [x] Verificación de integridad entre idiomas.
- [x] Documentación de las 3 anomalías del binario original.
- [x] Tabla de speakers con 38 IDs y contexto narrativo.
- [x] Estadísticas de tamaño del corpus.
- [x] Sidecar `_anomalies.json` para divergencias.

### 11.2 Pendiente

- [ ] Mapeo completo de `speaker_id` a nombre y retrato (requiere `CHAR_NAME`).
- [ ] Determinación de la asignación de N a escena del juego.
- [ ] Análisis de las escenas con `flag=0x01` para entender la estructura multi-página.
- [ ] Traducción al español del corpus completo.
- [ ] Extracción de `mapData` para asociar escenas a zonas.
- [ ] Implementación del sistema de diálogo en LÖVE2D.
- [ ] Fusión del corpus en un único archivo para distribución.

### 11.3 No bloqueante

- [ ] Semántica exacta de los bits en `flag` y en `speaker` para valores altos.
- [ ] Verificación de si existen escenas con opciones de diálogo en el formato (`flag=0x01`).
- [ ] Interacción con el sistema de guardado en la nube (`NET_` del `.so`).

## 12. Glosario

**EUC-KR**: Extended Unix Code – Korean. Codificación de dos bytes para
coreano, basada en el estándar KS X 1001. Usada en `diaData` y `EDIADATA`.

**Shift-JIS**: Shift Japanese Industrial Standard. Codificación de longitud
variable para japonés. Usada en `JDIADATA`.

**Entry**: Unidad atómica de diálogo en el formato binario. Cada entry
contiene un speaker, un flag, una longitud, un separador y un payload de
texto.

**Payload**: Los bytes de texto de una entry, sin incluir la cabecera de 4
bytes.

**Speaker ID**: Identificador de 1 byte que determina qué personaje
pronuncia una entry.

**Flag**: Byte de control en cada entry. `0x00` es lo normal, `0x01` indica
estructura multi-página.

**Separator**: Byte siempre `0x00` entre la longitud y el payload. Uso
original desconocido.

**Esquema B**: Formato binario confirmado del corpus. Cabecera de 4 bytes
por entry: speaker, flag, length, separator.

**Esquema 3B**: Formato alternativo para `EDIADATA93.dat` (el único archivo
que no consume con B). Cabecera de 3 bytes: speaker, length, separator.

**Esquema A**: Formato histórico, numéricamente equivalente a B cuando
`flag=0x00`. No se usa en el extractor final.

**Marcador de prueba**: Speaker con texto tipo `이티_싫어_화자` que
corresponde a datos de desarrollo, no a contenido real del juego.

**Anomalía entre idiomas**: Divergencia en el byte de speaker entre las
tres versiones de una misma escena, causada por errores del build original.
