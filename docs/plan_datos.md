# plan_datos.md — plan de los .DAT (aprobado por el admin 2026-12-15)

## §1 Decisión

**El port consume los .DAT ORIGINALES, byte a byte. La modernización de
formatos es una fase POST-A/B, nunca previa.**

Razones anotadas (convenio con el admin):

1. **La cadena de verificación no se rompe.** El oráculo A/B compara el port
   contra el original. Si el port consumiera .DAT convertidos, la capa de
   conversión intermedia podría corromper datos del juego silenciosamente.
   El estándar de validez es que el port parsee los bytes originales
   exactamente como lo hacen los loaders del .so (`loadMap @0x35b6c`,
   `loadTile @0x33358`, cargador de bodyData @0x769cc, ...).
   Precedente que demuestra el camino: `tools/pack_sdiadata.py` regenera los
   419 diálogos byte-a-byte desde lo parseado.
2. **Convertir ahora es trabajo sin valor de fidelidad** y la mitad de los
   formatos (equipo, cutscenes, font) ni siquiera está documentada todavía.
3. **Modernizar después es trivial y seguro**: los parsers del port son
   funciones aisladas con interfaz común; cambiar el backend (JSON, binario
   propio, empacado/indexado) es swap de implementación, validado por
   ROUND-TRIP: convertir → parsear → comparar contra el original byte-a-byte.

Principio general (regla del admin, válida también en ProtoLab): fidelidad
primero, conveniencia después. El .DAT original ES el estándar de oro del A/B.

## §2 Censo de familias .DAT (estado 2026-12-15)

Total: ~2.900 archivos en `extracted/assets/res/`. La autoridad del formato
NO es adivinar bytes: es la función del .so que los carga (evidencia
insn-a-insn). El formato de cada familia se documenta al trazar su loader —
no requiere esfuerzo aparte.

### Completas (esquema documentado + herramienta)

| Familia | Archivos | Loader (.so) | Estado |
|---|---|---|---|
| `diaData/diaData_N.dat` (KO, EUC-KR) | 419 | (ver dialogos.md) | COMPLETA: `docs/dialogos.md` — 3 esquemas binarios, anomalía 3B (EDIADATA93 truncado), extractor + `tools/pack_sdiadata.py` round-trip |
| `JDIADATAN.dat` (JA, Shift-JIS) | 419 | idem | COMPLETA |
| `EDIADATAN.dat` (EN, EUC-KR) | 419 | idem | COMPLETA |
| `SDIADATAN.dat` (ES generada) | 419 | — | GENERADA por `pack_sdiadata.py` desde EDIADATA + `port/i18n/dialogs_es.jsonl` |
| `mapData_N.dat` | 278 | `loadMap @0x35b6c` | COMPLETA: `docs/contract_map.md` §2 (Column-Major, structs +0x515c/+0x515e), `tools/render_map.py` renderiza los 278 a PNG coherente |
| `tileSet_N.dat` | 22 | `loadTile @0x33358` | COMPLETA: 2 bytes `[n][x]`; n = primer índice de tile BLOQUEADO |
| `*DefineData.dat` (12 tablas) + `setNameDefine.dat` + `animDataDefine.dat` | 14 | checkAndCreateSetAndAnim | COMPLETA: `port/src/datfile.h` (EOF exacto; abort si el formato no cuadra) |

### Pendientes (loader referenciado, esquema por documentar al trazarlo)

| Familia | Archivos | Loader (.so) conocido | Uso |
|---|---|---|---|
| `bodyData_N.dat` | 115 | @0x769cc | stats base de cuerpo de unidad |
| `swordData_N.dat` | 61 | (localizar al trazar ítems) | stats de espadas |
| `headData_N.dat` / `armorData_N.dat` | 55 + 55 | idem | stats de head/armor |
| `shieldData_N.dat` | 47 | idem | stats de escudos |
| `righthandData_N.dat` / `lefthandData_N.dat` | 25 + 20 | idem | stats de manos |
| `bootsData_N.dat` / `helmetData_N.dat` | 18 + 14 | idem | stats de boots/helmet |
| `cutsceneData_N.dat` | 16 | (ver globals.md: setCutScene/cutscene*) | scripts de cutscene |
| `etclayerData_N.dat` | 16 | (ver contract_map) | capas extra de mapa |
| `font.dat` | 1 | (loader de fuente JNI_Create*TextImage) | glifos |

Nota: los pendientes NO necesitan un esfuerzo aparte — su esquema sale del
mismo trazado insn-a-insn de la función que los carga, ya en el pipeline.
Checklist: cuando [C05] o el cierre de FALTANTES trace un loader de esta
tabla, marcar la familia COMPLETA aquí con referencia al contrato.

## §3 Fase 2 — modernización (SOLO tras A/B verde)

Herramientas de conversión con round-trip verificado, por familia, prioridad
en `docs/modernizacion.md`. Nada se convierte antes de que el A/B pase con
los originales.
