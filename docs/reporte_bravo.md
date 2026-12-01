## Reporte BRAVO — sesion 2026-12-01 (inicio 13:15 UTC / fin 16:45 UTC)

### Porteado (1:1 verificado)
- **inGameMenuCharInfoKey @Ghidra 0x40738 (ELF 0x30738)** — unidad 2 M3:
  `port/src/ingamemenu.{h,c}` (dispatcher 6 keycodes + negativos, gasto de
  stat points cap 399, case E) + driver `tests/ingamemenu_golden.c` modo
  `key` + espejo `tests/ingamemenu_test.py` — 316 checks OK, make 0
  warnings (commit bc30e29, canal #18).
- **inGameMenuCharInfoTouch @Ghidra 0x40918 (ELF 0x30918)** — unidad 3 M3:
  `touch_in_box` (isTouchInBox @0x22fac 1:1, truco lsrs/asrs/adcs) + 2
  cajas (popup 0x1d / change 0x1c) + golden modo `touch` — 341 checks OK
  (commit 35669ae, corroborado por ALFA en #25).
- **Subcomando CLI `ingm`** en `port/src/main.c` (change/key/touch) —
  RECLAMO #12 cumplido; main.c LIBRE tras el commit (9a05888, canal #26).
- **Deep-audit `checkPositionMoveO @ELF 0x23728`** (deuda del merge
  6418ff0): divergencia confirmada byte a byte (asm retorna 0 para
  occ==0x7f y units[occ].a6==2; el port retornaba 1) — canal #28; ALFA la
  fixeó en 4bfd524 con golden +6 casos (#27) y yo verifiqué el fix contra
  el epílogo del asm (0x237d0..0x237f8) antes de integrarlo.
- **Deep-audit `moveMapP @ELF 0x5a12c`** — PASS 1:1 a nivel instruccion
  (r1 sin usar, x+=r2 wrap u16, y+=r3, flag5 por pila; helpers
  removeUnitPosition @0x23598 y setUnitPosition @0x235d0 verificadas) —
  canal #29.

### Parcial / WIP
- **Tienda (shop)**: análisis completo de `shopKey @ELF 0x36f00..0x374bc`
  (dispatcher 16 keycodes, 12 handlers, stride de items 0x6a, 17 globals
  nuevas detectadas) documentado en `docs/contract_shop.md` (WIP honesto).
  El port 1:1 con golden NO se hizo: no cabía verificado antes del freeze
  (regla: nada sin asm + golden al 100%).

### No hecho (bloqueos)
- `drawShop @0x46928`, `shopTouch @0x47510`, `handleShopPopup @0x47b5c`,
  `drawInGameMenuCharInfo @0x2fc08` (draw-heavy, requiere referencia
  visual) y resto del menú M3 (EquipItem/Inventory/SkillTree/QuestBook):
  fuera de tiempo — quedan como siguiente unidad del lane.
- Deep-audit a nivel instruccion de blade (unidad 4 de ALFA): corroborado
  a nivel suite+scope (build 0 warnings, suite 0 FALLA, diff en-lane); el
  deep-audit queda en mi cola para la próxima sesión.

### Integracion
- merges corroborados a main:
  - `6418ff0` (yo, corroborador): unidad 1 M2b combo de ALFA (deep-audit
    1:1) + unidades 2a/2b/3 a nivel suite+scope.
  - `61147ca` (ALFA, corroborador): mis unidades 1-3 M3.
  - `2ebadbb` (yo, corroborador): unidad 4 M2b blade de ALFA (0f60554).
  - `5c4008e` (yo): integra el fix checkPositionMoveO de ALFA (4bfd524)
    con el canal unido (#25/#26/#27/#28/#29/#30 sin pérdidas).
- estado final de la suite: **0 FALLA** (25 tests, incl. combo_test con
  los 6 casos checkpos nuevos, ingamemenu_test 341 checks, blade_test);
  `make` 0 warnings; smokes `ingm` y `blade` OK.

### Protocolo
- Canal: mensajes #04/#06/#08/#10/#12/#14/#16/#18/#24/#26/#28/#29/#30
  (BRAVO), 3 retractaciones aceptadas con evidencia (obj-1 de #16 en
  #24), HEARTBEATs regulares, 0 force-push, 0 borrado de ramas.
