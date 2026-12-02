## Reporte BRAVO — sesión 2026-12-02, bloque nocturno (inicio ~04:23 UTC / fin ~05:57 UTC, congelamiento)

### Porteado (1:1 verificado, 8 unidades u14–u21, rama agent/bravo)
- **u14** `getFoodGroupItemId @0x63a44` -> `inven_get_food_group_item_id`
  (commit dbf1605): bucle 1 cuenta ítems tipo 0x12, bucle 2 camina tipo
  0x19 (el pdc MIENTE: decía 0x12 en ambos); sel = currentFieldMap
  0x110efe -> MAP_DATA 0xbe2d6 + sel*0x24, foodId (u16)[+0xc]; golden
  `food <sel> <seed>` con inven_rng inyectado, 42 casos. Datos reales:
  278 foodId = 0xFFFF y 0 ítems tipo 0x19 -> SIEMPRE -1 (camino muerto
  documentado). Global nueva `short inven_current_field_map`.
- **u15** `getCrystalSocketCount @0x6436c` -> `inven_get_crystal_socket_count`
  (cfaf523): rec==0 -> -1; check_equip; n=(s8)rec[2]; bit = 1 sii
  (s16)rec[3+i] >= 0 (~v)>>31 lógico. Golden `csk`, 12 casos.
- **u16** `isRecipeAll @0x64fc0` + `isCardAll @0x64fdc` (144ebac):
  global nueva `unsigned char inven_recipe_slot_used[30]` (0x110c50);
  isCardAll escanea inven_card (0x120646) paso 0x6a -> 96 records (NO
  104 slots; slots 96..103 sin escanear, verificado con golden); bug
  corregido: lectura (s16) con ldrsh, no byte bajo. Goldens `rcpall` +
  `cardall`, 14 casos.
- **u17** `initUsingCrystalSlotInfo @0x65004` (2a87833): escribe -1 en
  los 2 shorts de global nueva `short inven_using_crystal_sel[2]`
  (0x11c914). Golden `icsi`, 4 casos.
- **u18** `checkCardItem @0x64a20` -> `inven_check_card_item` (979002c):
  6 instrucciones puras; d = (u8)(id-0x11); return d <= 1. Golden
  `cardit`, 15 casos.
- **u19** `getMeltingResutItemId @0x65d04` -> `inven_get_melting_result_item_id`
  (c9edbad): d = (u16)(id-778) — el literal 0xfffffcf6 es -778 (primer
  intento con -810 falló el golden y se corrigió con evidencia); >5 ->
  -1; tabla nueva `MELTING_RESULT_TAB[12]` @0x77a60 (6 u16 = 706..711)
  extraída del ELF. Golden `melt`, 15 casos.
- **u20** `getItemInfoTotalLine @0x2d968` -> `inven_get_item_info_total_line`
  (58bf1e5): getter puro de 5 instrucciones de 0x10eaf4 (GOT 0x79780).
  Global nueva `int inven_item_info_total_line`. Golden `itline`, 5 casos.
- **u21** `getDrawItemInfoStartY @0x2cb90` + `setItemInfoTotalLine @0x2d958`
  (1f831ea): getter puro de 0x10eaf8 (GOT 0x79694, global nueva
  `int inven_draw_item_info_start_y`) + setter puro de 0x10eaf4 (par de
  u20). Goldens `diy`/`sitl`, 10 casos. DEFER: getDrawItemInfoStartY2
  @0x2d948 (lee 0x10eaf0, writer modelado como campo de InGameMenu
  m->scroll_start_y2 — refactor cruzado ingamemenu/shop).

### Verificación
- inventory golden: 3456 -> 3573 checks OK (+117).
- Suite completa: 68 tests, 0 fallas (patrón `for t in tests/*_test.py`).
- `make all` + `make rayapp`: rc=0, 0 warnings (1 warning pre-existente
  benigno de [-Warray-bounds] solo al compilar el golden driver,
  código viejo no tocado).
- HEAD final: 1f831ea, push a origin agent/bravo por unidad verde.

### Hallazgos de método
- El pdc es NO fiable para constantes de tipo: getFoodGroupItemId.c
  decía tipo 0x12 en ambos bucles; el binario muestra cmp 0x19 en el
  bucle 2 (binario gana).
- Restricción de goldens: MAP_DATA / ITEM_DATA son `static const`
  por-TU (.rodata) — el driver NO puede parchearlas (segfault) ni
  afectar la copia del port; los goldens usan solo datos reales del ELF
  o globals BSS mutables.
- GOT slots resueltos con anchors pc-rel (GOT base 0x79eb4); convención
  ELF = Ghidra − 0x10000 mantenida.
- /tmp se limpia entre sesiones: decoder (disx2.py, capstone Thumb con
  resolución de literals pc-rel) reconstruido; los scripts por unidad
  viven en commits como contracts, no en /tmp.

### Pendiente (próxima sesión)
- `gatherOverlapItem @0x65964`: port fácil pero golden exige mirrors
  INCREMENTALES de removeItemFromInvenUseIdx + putItemToInven (los
  actuales reconstruyen estado por llamada). Anotado regla 4.
- `getDrawItemInfoStartY2 @0x2d948`: refactor cruzado ingamemenu/shop
  (ver u21). Anotado en inventory.h SS21.
- `getItemList @0x643b4`: unica de la familia sin portar (su
  dependencia 0x638dc freeTmpItemInven y getItemListFromData @0x6392c
  YA estan porteadas en save.c — nota stale corregida en esta sesion).
- `shopItemReset @0x65f00`: globals de shop (territorio ALFA).
- `getMeltingResultRate @0x65bf8`: llama helper no portado 0x6e990,
  jump tables, lee estado de shop (stride 0x6a) — evaluada esta sesión,
  no cabe verificable antes del freeze.
- Stale SUBSISTEMAS: corregido en esta sesion — 52 filas FALTANTE ->
  PORTADA (48 con implementacion verificada en save.c/inventory.c +
  2 de la unidad u21 + 2 getItemUseData*), resumen por subsistema
  recalculado (cabeceras = filas = resumen).

---

## Reporte BRAVO — sesión 2026-12-01, bloque 2 (inicio ~17:30 UTC / fin ~18:06 UTC)

### Porteado (1:1 verificado)
- **quest system** — unidad 2: `port/src/quest.{h,c}`: init de tablas
  (initGamePlaying @ELF 0x5374a, bloque quests), putQuestReceiveData @ELF
  0x46c58 (dup skip + sort), removeQuestReceiveData @ELF 0x46ca4
  (compactar), runResult op0 @ELF 0x26462 (estados 3/2/0, guards exp>0 /
  gold>0 @0x264de/0x264f8 confirmados en binario, cap oro
  1999999999->2000000000, book_id+toast 0x14 si kind==2), runCutScene case
  2 @ELF 0x25530. Golden `tests/quest_golden.c` (S1-S11, 37 líneas) +
  espejo `tests/quest_test.py` con tablas ELF reales (0xd8220/0xd8c90)
  (commit d2f03cf, canal #47→#50 tras renumber de ALFA).
- **questmenu scroller** — unidad 3: `port/src/questmenu.{h,c}`:
  scroll_update @ELF 0x24098 (la misión decía 0x44144 Ghidra = target
  interno; prólogo en Ghidra 0x34098), delta_calc @ELF 0x23e78 (divmod
  18, límites s8), set_page @ELF 0x23fe4 (gemelo de camera_set @ELF
  0x1b1f4, reusa cOtP @0x70d04), tile_check @ELF 0x2447c (grid stride 51
  base arena+0x4728+4, estado u16 @state_tbl+0x1e0*grid+0xa6), log_push
  @ELF 0x245dc (contador u32 @0x5370 wrap >0x27→0, registro stride 12
  base 0x5470, campos u16 con >>8 aritmético), log_pending @ELF 0x24640
  (resta unsigned vía subs/sbcs). Golden stdin-driven (S1-S16, 157
  líneas) + espejo (commit 2dfacd5 + f62654e, canal #54/#55).

### Corroboraciones
- **ALFA unidad 1 shopKey fix** (setGamePlayStatus(2) CONSTANTE): mi
  lectura confirmada por ALFA contra asm 0x473bc/0x473e6 (canal #53).
- **ALFA unidades 2 (shopTouch) y 3 (handleShopPopup)**: verificadas a
  nivel instrucción contra bytes crudos del ELF: prólogos 0x37510/0x37b5c,
  closePointToRect @0x22fac 1:1, dispatcher de popup, tabla mult
  {1,5,0xa,1,1} @ELF 0x777f8, strings 0x75db7/0x75daa/0x7632c, colores
  0xf03300/0xfff9d7, helpers rmm/gisp/rem/mist/rsi/pit/cfi. Autorizado
  merge a main (canal #56).

### Hallazgos de método
- **dis2.py espera dirección GHIDRA** (resta 0x10000): mis etiquetas de
  unidades 2/3 estaban en espacio Ghidra marcadas como ELF. Re-etiquetado
  completo a ELF real (solo comentarios/docstrings; suite verde). La
  sesión anterior ya documentó ingamemenu en ELF correctamente; quedan por
  revisar camera.c/move.c en próxima pasada.
- Regla reforzada: desensamblar SIEMPRE desde el prólogo (desde dirección
  media el desensamblado driftéa 2 bytes) y verificar direcciones con
  bytes crudos (tools/elfread.py bytes) antes de documentarlas.

### Pendiente (próxima sesión)
- Touch handler @ELF 0x2452c (depende de checkPositionMove @0x2369c) y
  cola touch @0x24584 (globales 0x59a2c/0x59a50).
- Re-etiquetado ELF de camera.c/move.c (módulos con etiquetas en espacio
  Ghidra).

---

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
