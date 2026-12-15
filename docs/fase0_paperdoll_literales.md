# Fase 0 — Literales resueltos: paperdoll (6 capas) + dialogo/emoticonos [INSUMO]

Resolucion de los literales del binario que quedaron pendientes en
`fase0_delta_paperdoll.md` (u60) §3: rutas de recursos y formatos
sprintf de las 6 capas checkAndCreate*, y comandos strcmp2 de
checkDialogHeadAndEmoticon. Metodo: lectura del pool de literales
(DAT_XXXXXX + offset del pdc -> palabra del pool + pc) y extraccion
de strings C del ELF (utf-8 para los coreanos).

- Fecha: 2026-12-13 · Rama `agent/bravo` · Autor: BRAVO
- Verificado contra: `extracted/lib/armeabi/libGameNDKLIB.so`
  (direcciones en forma Ghidra = ELF + 0x10000).

## 1. Capas paperdoll — rutas y formatos sprintf

| Capa | DefineData (FILE_GetResourceData) | id bajo (< umbral) | id alto |
|---|---|---|---|
| Head | res/specialSave/headDefineData.dat @0x8694c | res/headData/headData_%d.dat @0x8696f + res/headImage/headImage_%d.png @0x8698c | (unico par) |
| Sword | res/specialSave/swordDefineData.dat @0x86a0a | res/swordData/swordData_%d.dat @0x86a2e + res/swordImage/swordImage_%d.png @0x86a4d | (unico par) |
| Shield (id<0x21) | res/specialSave/shieldDefineData.dat @0x86a6e | res/swordData/swordData_%d.dat @0x86a2e + res/swordImage/swordImage_%d.png @0x86a4d | res/shieldData/shieldData_%d.dat @0x86a93 + res/shieldImage/shieldImage_%d.png @0x86ab4 |
| Lefthand (id<0xe) | res/specialSave/lefthandDefineData.dat @0x86bb3 | res/righthandData/righthandData_%d.dat @0x86b63 + res/righthandImage/righthandImage_%d.png @0x86b8a | res/lefthandData/lefthandData_%d.dat @0x86bda + res/lefthandImage/lefthandImage_%d.png @0x86bff |
| Etclayer (id<0xe) | res/specialSave/etclayerDefineData.dat @0x86c8a | res/bootsData/bootsData_%d.dat @0x86c4a + res/bootsImage/bootsImage_%d.png @0x86c69 | res/etclayerData/etclayerData_%d.dat @0x86cb1 + res/etclayerImage/etclayerImage_%d.png @0x86cd6 |
| SetAndAnim | res/specialSave/setNameDefine.dat @0x86cfd + res/specialSave/animDataDefine.dat @0x86d1f | (sin imagen) | — |

Quirk 1:1 CONFIRMADO (coincide con el port de ALFA, paperdoll.c
`image_slot_name`): los ids BAJOS de Shield usan los recursos de
SWORD, los de Lefthand los de RIGHThand y los de Etclayer los de
BOOTS. El umbral de Shield es 0x21 (33) y el de Lefthand/Etclayer
0xe (14).

## 2. checkDialogHeadAndEmoticon — comandos strcmp2

Dos ramas gemelas con literales DISTINTOS (modo global == 2 vs
resto). Codigo de emoticon -> setEmoticionType(unidad, codigo).

### Rama modo == 2 (literales ingleses + 2 coreanos)

| Comando (strncmp 9) | Ghidra | Codigo |
|---|---|---:|
| EMOT_ATTE | 0x86edf | 2 |
| 이티_눈물 (lagrimas) | 0x86ee9 | 3 |
| EMOT_GOOD | 0x86ef7 | 4 |
| EMOT_DOTO | 0x86f01 | 5 |
| EMOT_HATE | 0x86f0b | 6 |
| 이티_땀땀 (sudor) | 0x86f15 | 8 |
| EMOT_CLEA | 0x86f23 | ESPECIAL (ver abajo) |

- ESPECIAL EMOT_CLEA: payload en el string, campo +10 (4 chars):
  `SPEA` @0x86f2d -> `searchUnit(id_actor_de_tabla)`; si no,
  `COOR` @0x86f32 -> `searchUnitByPos(atoi(+0xf), atoi(+0x12))`.
  Si encuentra unidad: `*(u8*)(unidad + 200) = 0xff`. Sin match
  de payload -> codigo -1 (sin emoticon).
- Segunda pasada (aplicacion): re-compara +10 contra `SPEA`
  (DAT_5a458 -> 0x86f2d) y `COOR` (DAT_5a45c -> 0x86f32) — mismos
  literales.

### Rama modo != 2 (literales coreanos)

| Comando | Ghidra | Codigo |
|---|---|---:|
| 이티_주의 (caucion) | 0x86f37 | 2 |
| 이티_눈물 | 0x86ee9 | 3 |
| 이티_좋아 (gusto) | 0x86f45 | 4 |
| 이티_점점 | 0x86f53 | 5 |
| 이티_싫어 (odio) | 0x86f61 | 6 |
| 이티_땀땀 | 0x86f15 | 8 |
| 이티_해제 (liberar) | 0x86f6f | ESPECIAL |

- ESPECIAL 이티_해제: payload +10: `화자` (hablante) @0x86f7d ->
  searchUnit(id); `좌표` (coordenada) @0x86f84 ->
  searchUnitByPos(atoi(+0xf), atoi(+0x12)). Segunda pasada usa los
  mismos literales (DAT_5a680 -> 화자, DAT_5a684 -> 좌표).

Quirk: 이티_눈물 y 이티_땀땀 aparecen en AMBAS ramas con codigos
3 y 8 respectivamente; los EMOT_* ingleses solo en la rama 1.
NO unificar: el modo global decide la tabla.

Otros: sin match en ninguna rama -> codigo -100 y tramo de texto
normal (`calculTextImage(str, global, 0x2d)`); tipo de cabeza
invalido (0xff) salta la carga de imagen (gate < 0x80).
DAT_0005a688 = offset de struct NEGATIVO (0xfffff584 = -0xa7c),
no es un string.

## 3. Reproduccion

Esquema: para cada `DAT_XXXXXXXX + 0xYYYY` del pdc, el word del
pool vive en ELF (DAT - 0x10000); la direccion efectiva Ghidra es
word + offset; el string C vive en (efectiva - 0x10000). Los 22+
literales de este doc fueron leidos directamente del ELF el
2026-12-13 por BRAVO con ese esquema (capstone no necesario).
