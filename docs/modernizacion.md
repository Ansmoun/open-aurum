# modernizacion.md — qué sistemas vale la pena modernizar (análisis COORD 2026-12-15)

Pregunta del admin: una vez porteado y probado, ¿qué sistemas conviene portar
a un formato más amable para hacer el código más fácil de mantener y modificar?

## §0 Principios (obligatorios)

1. **Solo tras A/B verde.** Nada se moderniza antes de que el port pase el
   oráculo visual con los datos originales (ver docs/plan_datos.md §1).
2. **Solo con round-trip byte-exacto.** Toda conversión se valida:
   convertir → parsear → comparar contra el original byte-a-byte
   (método ya probado por `tools/pack_sdiadata.py`).
3. **Solo lo que un humano edita.** Un formato se moderniza para que sea
   legible/escribible por personas, no por orgullo estético.
4. **El original nunca se desecha.** Los .DAT originales quedan como estándar
   de oro del A/B para siempre; el formato nuevo es un derivado.

## §1 Cola de modernización, por prioridad

### M1 — Estado global (.bss) → structs agrupados con nombres [MAYOR GANANCIA]

**Hoy:** miles de variables crudas en `.bss` a direcciones fijas
(`passCutScene u8 @0x106988`, `cutSceneInit u8 @0x106996`, ...) que el port
hereda como globals sueltas con nombres Ghidra (ver docs/globals.md).
**Por qué modernizar:** es lo que hace el código difícil de mantener —
estado disperso, nombres de relleno, sin agrupación lógica.
**Cómo:** agrupar en structs por subsistema (`CutsceneState`, `SaveState`,
`CombatState`, ...) con nombres semánticos, como MECHANICAL rename/wrap,
después de [C05] (el re-trazado necesita las direcciones exactas como
evidencia; primero re-trazar, luego renombrar).
**Validación:** diff de comportamiento (golden tests + A/B) — 0 cambios
visibles; binario de datos intacto.

### M2 — Definiciones de equipo (*DefineData) → structs C con campos nombrados

**Hoy:** `*DefineData.dat` son records de bytes crudos leídos por offset
manual (`bpf = mult`; body 19, head 5, resto 3; offsets i8) — ver
port/src/datfile.h. Editar un ítem a mano hoy es contar bytes.
**Cómo:** (a) documentar campo a campo cada DefineData al trazar su loader
(consumidor: contract_items/unit); (b) herramienta
`tools/convert_define.py`: .DAT → JSON legible y JSON → .DAT (round-trip);
(c) structs C generados con nombres de campo desde el JSON.
**Ganancia:** balance/ítems editables por humanos; riesgo bajo porque el
parser original (datfile.c) queda intacto como verificador.

### M3 — Cutscenes (cutsceneData_N.dat) → ensamblador de texto

**Hoy:** 16 scripts binarios sin esquema documentado (pendiente de trazar,
ver plan_datos.md §2).
**Cómo:** al quedar COMPLETA la familia: formato de texto fuente + assembler
(estilo pack_sdiadata.py) con round-trip. Las cutscenes son contenido que el
diseñador querrá editar; binario crudo es hostil.

### M4 — i18n / tablas de strings → pipeline único

**Hoy:** dos caminos: diálogos via `pack_sdiadata.py` + `dialogs_es.jsonl`
(bien) y `strtable.c` con `strtable_es_data.h` incrustado a mano (peor).
**Cómo:** unificar TODO texto localizable en JSONL → generador único que
produzca los .dat SDIADATA y los headers `*_data.h`. Los headers generados
siguen siendo generados (no se editan a mano, regla existente).

### M5 — Saves (JNI_SaveData/LoadData) → contenedor versionado DOCUMENTADO

**Hoy:** blobs binarios con contrato parcialmente trazado (contract_save.md).
**CUIDADO — excepción parcial:** la compatibilidad con saves del original
puede ser un rasgo de fidelidad deseado. Decisión: documentar el esquema
completo y añadir un contenedor versionado POR ENCIMA (no en lugar de);
el formato legacy sigue parseándose. No convertir saves existentes.

### M6 — Empacado de carga (opcional, al final)

Índice/empaquetado de assets para carga rápida (un archivo por familia con
offsets) solo si la carga llega a molestar. Cero valor de fidelidad;
pura conveniencia. Último de la cola.

## §2 Lo que NO se moderniza

- **`rng.c`** — debe seguir bit-exacto; cualquier "mejora" rompe el
  determinismo y el A/B.
- **Fórmulas de combate/stats** — son comportamiento, no formato; ya están
  trazadas y porteadas 1:1. Modernizarlas = reescribir el juego.
- **`mapData`/`tileSet`** — ya bien servidos: parser verificado EOF exacto +
  `render_map.py`. No hay edición humana frecuente que justifique conversión.
- **Diálogos (diaData/JDIADATA/EDIADATA)** — ya tienen el pipeline completo
  con round-trip; es el modelo a imitar, no algo que arreglar.
- **raster/atlas/paperdoll** — pixel-exactos con golden test maxdiff=0;
  tocarlos solo rompe.
- **`tables.h` y headers generados** — siguen generados por
  `tools/extract_tables.py`; nunca a mano.

## §3 Resumen ejecutivo

| # | Sistema | Ganancia | Riesgo | Cuándo |
|---|---|---|---|---|
| M1 | globals .bss → structs | MUY ALTA | medio (post-[C05]) | tras [C05] |
| M2 | DefineData → JSON+structs | alta | bajo | post-A/B |
| M3 | cutscenes → texto | alta | bajo | al trazar la familia |
| M4 | i18n pipeline único | media | bajo | post-A/B |
| M5 | saves versionados | media | medio (compat) | post-A/B, con cautela |
| M6 | empacado de assets | baja | bajo | solo si hace falta |

Orden: M2 → M3 → M4 → M1 → M5 → M6 (M1 va tras [C05] aunque sea el de mayor
ganancia: depende del re-trazado de las 622).
