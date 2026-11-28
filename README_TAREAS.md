# TAREAS — Qué falta por hacer (roadmap del port)

Objetivo: portar AurumBladeEX (`libGameNDKLIB.so`, ARM32/Thumb, NDK+JNI) a **C
limpio y legible**, subsistema por subsistema, con verificación contra el
binario original. Este documento es la guía operativa; `README_HECHO.md` es el
log de lo completado.

## Principios (no negociables)

1. **Nada de inferencia ciega ni "prueba y error" sin red.** Cada módulo del
   port nace del C decompilado (Ghidra) y se valida contra una prueba
   reproducible (render, test, o runtime con Frida).
2. Toda función porteada cita su dirección origen: `// drawUnitImg @0x70730`.
3. Discrepancia binario ↔ `docs/Aurum.md`: **gana el binario**, y se corrige el doc.
4. Cada subsistema debe poder probarse **offline en PC** (sin Android, sin GL:
   raster por software) antes de darlo por hecho.
5. Commits pequeños por subsistema; PRs draft mientras no haya golden tests.

## Fase 1 — Volcado masivo de pseudocódigo (base de trabajo)

- [x] Volcado completo: `extracted/pdc/` — 1492 funciones con nombre,
      0 fallos, con `INDEX.txt` (addr, nombre, líneas).
- [ ] Formalizar el generador como `tools/dump_pdc.py` (hoy vive en /tmp
      como `dumpall.py`; se usa con `pyghidra <so> dumpall.py <outdir>`).

## Fase 2 — Contratos por subsistema (extraer structs/formatos del decompilado)

Para cada módulo, primero el "contrato" (structs, offsets, formatos citando
direcciones), después el C limpio. Orden propuesto:

- [ ] **image/atlas** — `createNewUnitImage` @0x534e4, `checkAndCreate<Slot>`
      (@0x53978 body, resto en dynsym), `createChangePaletteImage` (tinte b1).
- [ ] **paperdoll** — `drawUnit` @0x6c83c, `drawNormalSizeUnit` @0x54d50,
      `drawScalingUnit`, `drawUnitImg` @0x70730 (modos 0-10),
      `getSetNameDefineIdx` @0x6c258, carga de `setNameDefine`/`animDataDefine`.
      **Modelo base VERIFICADO con render (ver README_HECHO.md Sesión 2):**
      formatos con byte COUNT, esqueleto body 19 B, zorder 24 configs,
      realCount, muerte (bloque 12). Queda: walk/attack renderizados,
      variantes 0-4 por héroe, bloques 16-19, flip.
- [ ] **map** — parseo `mapData_N.dat` (column-major), tiles `resultimage`,
      Z-order por Y (cerrado empíricamente en `docs/hallazgos.md` §12).
- [ ] **dialogs** — formatos confirmados (`docs/Aurum.md` §7): port directo +
      extraer strings EUC-KR / Shift-JIS / EN.
- [ ] **game logic** — combate, habilidades (`getHeroSkillMotionAnimNumber`,
      `getBossSkillMotionAnimNumber`), items (`ITEM_DATA`, `SKILL_DATA`,
      `EQUIP_ITEM_DROPRATE_*`), tienda (`KAPRA_SERVICE_DATA`), patrones de boss
      (`BOSS_PATTERN_MARDUK`, …).
- [ ] **audio** — `BGM_LoadResource`, `sound/` (WAV/OGC?).
- [ ] **UI / input / save** — menús (`drawInGameMenuSkillTree` @0x533f8, …),
      touch, `specialSave` restante.

## Fase 3 — Harness offline en PC

- [ ] `port/` en C99 compilable en x86 (Makefile + CMake).
- [ ] Loader de assets: `.dat` (atlas/define/setname/animdata), PNG (stb_image),
      diálogos, mapData.
- [ ] Raster por software: subimágenes, flip, alpha, tintes (equivalente a
      `GRP_DrawSubImage/EX` y modos de `drawUnitImg`).
- [ ] `main()` de demo: cargar Allen, recorrer estados × direcciones × frames,
      volcar PNGs.

## Fase 4 — Golden tests (la "prueba satisfactoria" automatizada)

- [ ] Renders de referencia del port: Allen/Simurg/Enoshu, idle/walk/attack/muerte,
      4 direcciones, todos los frames → `tests/golden/`
      (referencia actual: `tools/verify_paperdoll.py idle|death` →
      `docs/evidencia/*.png/.txt`).
- [ ] Comparación pixel-diff automatizada contra:
      - `tools/verify_paperdoll.py` (referencia Python),
      - capturas del juego real vía Frida (`hook.js`, `tools/run_frida.py`)
        en el Redmi Note 11,
      - `tools/visor_paperdoll.html`.
- [ ] Criterio de "hecho": test verde = el port replica el original frame a frame.

## Fase 5 — Pendientes técnicos concretos (atacar con el mismo loop)

- [x] **Ancla (sx,sy) del header de atlas** — RESUELTO Sesión 2: el par es el
      **tamaño (w,h)** del sprite; contenido anclado a la esquina sup-izq de la
      celda (`createNewUnitImage` @0x534e4).
- [x] **`defineRealCount`** — RESUELTO Sesión 2: son tablas en .rodata del ELF
      (direcciones por slot en README_HECHO.md Sesión 2); visibilidad:
      frame ≥ realCount[slot][imgID] → slot oculto; body ≥ → unidad sin dibujar.
- [x] **`animDataDefine`: formato** — RESUELTO Sesión 2:
      `[flag=0][count=149] + 149 × [n][n × [len][len B]]`; entry0 = 20 bloques.
- [x] **Renderizar walk y attack (bloques 4-11) y las 4 direcciones** —
      hecho (Sesión 3); golden C pixel-perfect en idle/walk/attack × 4 dirs.
      Los records con zconfig=70 NO se usan en walk/attack de Allen.
      En walk dirs 1/3 etclayer queda oculto (f=70 = sentinela "sin frame").
- [ ] **Variantes 0-4 de cada héroe** (bodyImage_0..14 = 3 héroes × 5):
      ¿qué variante se usa por paleta/daño/tipo de muerte?
      (`createChangePaletteImage`, `charImageDefine` 10 paletas u16).
- [ ] Bloques 16-19 de entry0 (12 frames c/u): ¿qué estado es?
- [ ] Estados de `getSetNameDefineIdx` truncados (3, 5+; especiales 11/12/14/45).
- [ ] Zona no verificada del block de unidad: `0x7a8..0x8af` (264 B).
- [ ] `unit[0xc9]` (modos 0-10 de `drawUnitImg`) y `unit[0xcc]` (color/alpha).
- [ ] Flip del paperdoll: ¿global vía `unit[0xc9]` o por slot?
- [ ] Flip del lefthand (dibujar espejado respecto a righthand).
- [ ] `createChangePaletteImage` (tinte b1, paletas por ID).
- [ ] `drawScalingUnit` (unidades escaladas: bosses?).
- [ ] Cámara/viewport y ROI de render del motor.
- [ ] Corregir `docs/Aurum.md` §3.1 (5 columnas + par = tamaño (w,h)) y §6
      (block por slot 0x764; block de unidad 0x8b0).

## Definition of Done por módulo

1. Existe contrato documentado con direcciones del binario.
2. Existe C limpio en `port/` compilable.
3. Existe test golden que lo compara contra el original.
4. `README_HECHO.md` actualizado con la evidencia.
