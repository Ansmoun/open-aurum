# Contrato: Tienda (shop) — BRAVO, sesion Agentics

Estado: **PORT UNIDADES 1-2 COMPLETOS (shopKey + shopTouch, sesion
2026-12-01 ALFA)**. Fuente de verdad: ELF (`tools/elfread.py` +
desensamblado capstone, espacio ELF; Ghidra = ELF + 0x10000, INDEX =
ELF + 0x20000). Port: `port/src/shop.{h,c}` + CLI `shop key|touch` en
`port/src/main.c`; goldenes espejo independientes `tests/shop_test.py`
(45 casos VERDE) y `tests/shop_touch_test.py` (45 casos VERDE).
Unidades 3-5 (handleShopPopup/drawShopInventory/drawShop) siguen
PENDIENTES.

## 1. Funciones del sistema (INDEX.txt, espacio Ghidra)

| Funcion | INDEX (ELF+0x20000) | Ghidra (ELF+0x10000) | ELF real | lineas pdc |
|---|---|---|---|---|
| drawShopInventory | 0x56304 | 0x46304 | 0x36304 | 185 |
| drawShop | 0x56928 | 0x46928 | 0x36928 | 214 |
| shopKey | 0x56f00 | 0x46f00 | 0x36f00 | 406 |
| shopTouch | 0x57510 | 0x47510 | 0x37510 | 314 |
| handleShopPopup | 0x57b5c | 0x47b5c | 0x37b5c | 126 |
| removeShopItem | 0x82840 | 0x72840 | 0x62840 | 63 |
| moveItemShopToInven | 0x854dc | 0x754dc | 0x654dc | 89 |
| getItemIdInShop | 0x85dd0 | 0x75dd0 | 0x65dd0 | 71 |
| shopItemReset | 0x85f00 | 0x75f00 | 0x65f00 | 27 |
| shopItemSet | 0x85f80 | 0x75f80 | 0x65f80 | 309 |

AVISO: INDEX = ELF+0x20000 y Ghidra = ELF+0x10000 (doble offset, verificado
con prologos en bytes: shopKey `b5 f8` @0x36f00, shopTouch `f0 b5 89 b0`
@0x37510). Las columnas antiguas "Ghidra/ELF" de esta tabla eran INDEX y
Ghidra; la columna "ELF real" es la del .so. NO confundir con ELF 0x46f00
(otra funcion; ahi solo hay el epilogo de un helper de precio con stride
0x96 y llamadas 0x69230/0x69736).

## 2. shopKey @ELF 0x36f00..0x374bc — mapa estructural (auditado 2026-12-01)

Firma CONFIRMADA con callers (u12, sesion 2026-12-01): en el original es
`void shopKey(void)`. Evidencia: (a) pdc `void shopKey(void)`; (b) asm
prologo `push {r3,r4,r5,r6,lr}` @0x36f00 y r0 no se lee antes de escribirse
(`lsls r0, r3, #0x18` @0x36f0c); (c) SIN callers internos en el .so: escaneo
exhaustivo BL Thumb manual (0 hits contra shopKey/shopTouch/drawShop/
drawShopInventory/handleShopPopup, con control positivo: si reproduce el
`bl 0x65b78` @0x3742a citado abajo), words 0x36f00/0x36f01/0x37510/0x37511
en todo el archivo (solo .dynsym), y relocs R_ARM_RELATIVE/ABS32/GLOB_DAT
contra esos simbolos (ninguna). Es funcion exportada para dispatch externo
(maquina de estados); la entrada de estado vive en globals (0x10ea3a pagina,
0x10eddc status, 0x1066f8/0x1066f4 key). El Shop* del port es la sustitucion
documentada del bloque de globals (convencion de casa, igual que
ingamemenu_charinfo_key). Mismo veredicto para shopTouch: `void
shopTouch(void)` (prologo @0x37510..14, r0 = retorno de getTouchEvent antes
de cualquier lectura), handleShopPopup: `void handleShopPopup(int)`
(`cmp r0,#4` @0x37b64) y drawShop: `void drawShop(void)` (pdc; dynsym
@ELF 0x36928).

### 2.1 Gates de entrada (0x36f00..0x36f96)
1. `page = (s8)***0x10ea3a` (byte de modo de la tienda):
   - `page==0` -> 0x36f1c: `cnt = (u8)((((s8)**0x123b48) + ((v>>31)&3)) >> 2)`
     (division por 4 redondeada), `r5 = **0x123b4a`.
   - `page==1` -> 0x36f36: mismo patron con `0x122e06` / `0x122e08`.
   - `page==2` -> 0x36f50: mismo patron con `0x120644` / `0x120646`.
   - otro -> 0x36f6c: `r2=0, r5=0` y sigue.
   - Interpretacion provisional: r5 = base del array de items de la pagina,
     stride **0x6a (106)** verificado en los handlers de accion
     (`ldrh/ldrsh [r5 + idx*0x6a]` @0x3729a/0x372ba).
2. `st = **0x10eddc` (word): `==1` -> `bl 0x350f4 (Ghidra 0x450f4)` y EXIT;
   `==2|==0` -> sigue; otro -> EXIT.
3. `bkey = **0x1066f8 == 0` -> EXIT. Si no: `**0x10eddc = 0` (clear) y
   `keycode = **0x1066f4`.

### 2.2 Dispatcher de keycode (0x36fa0..0x37008) — bin search igual que CharInfoKey

| keycode | destino ELF | handler |
|---|---|---|
| -3 | 0x370fc | cursor - (igual que 0x34) |
| -5 | 0x37278 | ACCION (igual que 0x35) |
| -0x10 | 0x37380 | salir/cambiar (igual que 0x30) |
| 0x10 | 0x37380 | salir/cambiar |
| 0x23 | 0x3747e | cursor += 0x10 (pagina, techo por conteo) |
| 0x2a | 0x37460 | cursor -= 0x10 (piso 0xf) |
| 0x30 | 0x37380 | salir/cambiar de pagina |
| 0x31 | 0x37420 | if `**0x10e9d2 == 0` -> `bl 0x65b78 (Ghidra 0x75b78)` |
| 0x32 | 0x3700a | cursor lateral - (paginas 1/2) |
| 0x33 | 0x373f6 | toggle de modo con swap 1->2->0->1 escribe en `*0x10ea3a` |
| 0x34 | 0x370fc | cursor - (decremento con guard >0, 3 sub-casos) |
| 0x35 | 0x37278 | ACCION (comprar/vender -> popup 0x3e) |
| 0x36 | 0x3717e | cursor + (incremento, limite = cnt/4 via asrs #0x16) |
| 0x37 | 0x37278 | ACCION |
| 0x38 | 0x37074 | cursor lateral + (comparte cuerpo con 0x32) |
| 0x39 | 0x3742c | toggle `*0x10e9d2` 0<->1 + `*0x10ea3b` = 2/1 + reset cursores |
| default | 0x374bc | pop (EXIT) |

### 2.3 Handlers (resumen a nivel instruccion)
- **0x3700a (kc 0x32) / 0x37074 (kc 0x38)**: lee `tab = (s8)**0x10ea3b`;
  `tab==1` -> mueve cursor `**0x10ea51` (guard `<3`, write `idx-4` con
  wrap/limite, sub-casos 0x37120/0x37122); `tab==2` -> 0x37034/0x370a4:
  cursor sobre `**0x10ea3d` (limites 3 y 0xb) con seleccion de puntero
  activo segun `(s8)**0x11c918` (3 -> 0x10ea4b, 4 -> 0x10ea4a, otro ->
  0x10ea4f); final 0x3747a: `*(cursor_ptr) = idx-4` o `idx` (pagina).
- **0x370fc (kc 0x34/-3)**: decremento (guard `>0`) de `0x10ea51` (tab 1) o
  de `0x10ea3d`/`0x10ea4b`/`0x10ea4a`/`0x10ea4f` (tab 2); luego 0x37122:
  `r1 = (s8)*cursor`; 0x371b6: `r3 = r1 & 0x8000000f` (si negativo:
  `r3 = (r1 | 0xfffffff0) + 1`) -> 0x3745c: `**0x10ea3e = (u8)r3`
  (misma convencion de indice modular %16 que CharInfoKey case E).
- **0x3717e (kc 0x36)**: incremento espejo (guard `< techo escalado`:
  `(int)(cnt << 0x18) >> 0x16` con asrs aritmetico = **cnt*4** (el byte de
  pagina guarda el conteo ya dividido entre 4; el limbo del cursor usa
  el valor escalado x4, NO cnt/4); +1 con `strb` @0x371aa) y misma
  escritura final en `0x10ea3e`.
- **0x37278 (kc 0x35/-5/0x37) — ACCION**: `tab==1` -> 0x3728e:
  `item = ldrsh [r5 + (s8)**0x10ea51 * 0x6a]`; `item >= 0` ->
  `*out(r1) = ptr_0x10ea3b`; `bl 0x29b5c(0)` (Ghidra 0x39b5c);
  `bl 0x29e04(0x3e)` (Ghidra 0x39e04, popup 0x3e); `**0x10ea58 = r5 +
  idx*0x6a` (puntero al item elegido). CORRECCION 1:1 (unidad 2): en tab2
  la suma NO es `**0x11d9f0` (contenido de la global) sino el VALOR del
  slot GOT, es decir la direccion constante del array inline 0x11d9f0
  (`ldr r1,[r4,r1]` simple @0x3733c..42; idem 0x11ccae @0x37318).
  `tab==2` -> 0x372c0: por
  `(s8)**0x11c918`: `==3` -> 0x372d4 (limites con `**0x11d9ef`, popup via
  `bl 0x2cba0(0x3e)`, `**0x10ea58 = idx*0x6a + VALOR_DEL_SLOT_0x11d9f0`);
  `==4` ->
  0x3730a (igual con `0x10ea4a`/`0x11ccad`/`0x11ccae`); otro -> 0x37346
  (`**0x11c944 = **0x11c938`; guard con `0x11c941` vs `0x10ea4f`). Todas
  las ramas terminan 0x3737a: `r0=0x1b, r1=0` -> `bl 0x58a20 (Ghidra
  0x68a20 = play SFX 0x1b)`.
- **0x37380 (kc 0x30/-0x10/0x10) — salir**: `tab = (s8)**0x10ea3b`; si
  `tab` no es 1 ni 2 -> salida sin efecto. Ambas ramas (tab1 @0x37396 /
  tab2 @0x373c0): ceroes `0x10ea3e/0x10ea51/0x10ea4f/0x10ea4b/0x10ea4a`
  (strb #0 x5), luego `bl 0x4a8c4 (setGameStatusGamePlaying)` con
  **r0=1 en AMBAS ramas** (tab1 pasa r6=tab=1 @0x3739a; tab2 hace
  `movs r0,#1` @0x373c4); luego 0x373e8 `bl 0x22850
  (setGamePlayStatus)` con **r0 = tab (1 o 2)** (escribe `*(int*)0x106758
  = tab` y `*(u8*)0x10ea41 = 0x19`; p==4 -> hook setUnitStatus,
  inalcanzable aqui); y 0x373ec: `play(0x1c, 0)` (SFX 0x1c, NO 0x1b).
- **0x373f6 (kc 0x33)**: si `**0x10e9d2 == 0`: `r3 = 2/0/1` segun
  `r0==1/2/0` y `strb r3,[r6]` con `r6 = **0x10ea3a` (el modo de la
  tienda cicla 1->2->0->1); ademas `**0x10ea51 = 0` y `**0x10ea3e = 0`
  (0x37414..0x3745a).
- **0x37420 (kc 0x31)**: si `**0x10e9d2 == 0` -> `bl 0x65b78 (Ghidra
  0x75b78 = sortAllItemInven)` con **r0 = 0** (el guard previo
  `cmp **0x10e9d2, #0` deja r0=0 demostrado a nivel instruccion).
- **0x3742c (kc 0x39)**: toggle `*0x10e9d2` (0->1 / 1->0), `**0x10ea3b = 2
  o 1` segun el nuevo valor, `**0x10ea51 = 0`, `**0x10ea3e = 0`,
  `**0x10ea3d = 0` (0x37438..0x3745e).
- **0x37460 (kc 0x2a)**: si `**0x10e9d2 == 0` y `(s8)**0x10ea51 > 0xf`:
  `**0x10ea51 -= 0x10` (0x37478).
- **0x3747e (kc 0x23)**: si `**0x10e9d2 == 0`: lee el conteo del byte de
  pagina segun `r0==0/1/2` (`0x123b48` / `0x122e06` / `0x120644`) como
  **s8 CRUDO (SIN dividir entre 4)**, techo `cnt-0x10`: si
  `(s8)**0x10ea51 < cnt-0x10` -> `+= 0x10` (0x374b8).

### 2.4 Globals nuevas detectadas (para docs/globals.md cuando se porte)
0x10e9d2, 0x10ea58, 0x10eddc, 0x11c918, 0x11c938, 0x11c941, 0x11c944,
0x11ccad, 0x11ccae, 0x11d9ef, 0x11d9f0, 0x120644, 0x120646, 0x122e06,
0x122e08, 0x123b48, 0x123b4a. (Todas via slots GOT leidos con
`ldr rX,[pc,#..]; add rX,pc; ldr rX,[rX]` — offsets negativos contra el
ancla 0x79eb4 ELF, verificados en los pools 0x371cc..0x3750c.)

## 3. Port unidad 1 (sesion 2026-12-01, ALFA)

- `port/src/shop.{h,c}`: `shop_key()` 1:1 de shopKey @ELF 0x36f00..0x374bc
  (prologue verificado en bytes b5 f8). Estructura de globals en struct
  `Shop` con campos `g_<addr>`; cada bloque cita su target ELF.
- CLI: `paperdoll x shop key [k=v ...]` en `port/src/main.c` (bloque
  aditivo tras `ingm`); bases de items via `items0/1/2=` (hex, buffer con
  0x6a*2 de padding a cero DELANTE de la base para idx<0); salidas
  key=valor con `a58d` (delta vs base pagina 0) y `a58r` (valor absoluto,
  para tab2).
- Golden: `tests/shop_test.py`, espejo Python independiente, 45 casos
  VERDE (gates, ACCION tab1/tab2, cursores, laterales, paginas, modo,
  sort, toggle, exit, keycodes sin efecto).
- Sustituciones documentadas (hooks con registro local, patron `popup.h`):
  `buttonInfoWindowKey` @0x350f4 (gate st==1), `sortAllItemInven` @0x65b78
  (kc 0x31, r0=0), `setGameStatusGamePlaying` @0x4a8c4 (exit, r0=1),
  `setUnitStatus` (setGamePlayStatus p==4, inalcanzable desde shopKey).
  Con base NULL (pagina invalida/cnt 0) ACCION tab1 lee item 0 (el
  original leería la direccion absoluta idx*0x6a; puntero escrito en
  0x10ea58 es idx*0x6a igual).

## 4. Port unidad 2: shopTouch @ELF 0x37510..0x37b0a (sesion 2026-12-01, ALFA)

- Prologo verificado en bytes `f0 b5 89 b0` @0x37510 (`push {r4-r7,lr};
  sub sp,#0x24`). Pools 0x377d8..0x37844 y 0x37b0c..0x37b58.
- Entradas: `bl 0x22e24 (getTouchEvent)` -> struct touch (int x @+0,
  int y @+4); `bl 0x22d60 (readyTouchPress)` = `touch[0x10] != 0` ->
  return; base por `page = (s8)**0x10ea3a`: 1->items_122e08,
  2->items_120646, 0->items_123b4a, otro->NULL (el port lee 0);
  `screen_a = **0x1ec188` (H) @0x37558, `screen_b = **0x1ec184` (V).
- closePointToRect `bl 0x22fac`: caja inclusiva con el truco de signo
  (`lo=(u32)y>>31; t=(by+bh<0)?-1:0; t+=lo; t+=(u32)(by+bh)>=(u32)y;
  return (u8)(t<<24>>24)`); identico a `touch_in_box` de ingamemenu.c.
- rect1 (screen_a-0x55, 0, 0x50, 0x1e) @0x37570 modo venta: modo=1,
  tab=2, ceroes a3d/a4f/a4b/a4a; switch `(s8)**0x11c918`: `==3` -> guard
  `(s8)**0x11d9ef > 0` (fallo -> return SIN play), `eddc=1`,
  `a58 = 0x11d9f0` (valor del slot GOT = direccion del array inline);
  `==4` -> igual con ccad / 0x11ccae; otro -> `c944=c938`, guard
  `(s8)**0x11c941 > 0`; luego `setButtonInfoIndex(0)` +
  `setDrawItemInfoStartY2(0x3e)`, return SIN play.
- rect2 (screen_a+5, 0, 0x50, 0x1e) @0x3763c compra: modo=0, tab=1,
  ceroes a51/a4d/a3e/a3d; guard `ldrsh [items0] >= 0`; `a58 = items0`,
  `eddc=1`, helpers, return SIN play.
- Franja paginas (solo modo==0) @0x3768e: rects (0x72+i*0x2d, 0x1b,
  0x28, 0x28) i=0..2 -> `page=i`, base nueva, a51=0, a3e=0, guard
  `ldrsh [base_nueva] >= 0`, `eddc=1`, helpers,
  `a58 = base_nueva + (s8)a51*0x6a`; luego rect (0xa, 0x1b, 0x28, 0x28)
  @0x37724 -> `sortAllItemInven(0)` (r0=0: contiene el resultado 0 del
  rect anterior), return.
- Grid 4x4 tab1 @0x37746: 16 rects ((i&3)*0x32+0x21, (i>>2)*0x28+0x65,
  0x23, 0x23): a3e=i; `idx=(u8)(i + floor16((s8)a51)*16)` (asrs
  #0x1f/#0x1c, asrs #4, lsls #4); a51=a4e=a50=idx; guard
  `item(base,idx)>=0`; `eddc=1`, `a58 = base + idx*0x6a`, helpers,
  return SIN play.
- Grid 4x4 tab2 @0x37848: mismos rects: a3d/a4f/a4b/a4a=i; switch
  `(s8)c918`: `==3` -> guard `(s8)d9ef > i` (fallo -> SOLO
  `play(0x1b,0)` @0x37948), `eddc=1`, `a58 = i*0x6a + 0x11d9f0`; `==4`
  -> ccad / 0x11ccae; otro -> `c944=c938`, guard `(s8)c941 > i`; al
  pasar helpers y **`play(0x1b,0)` SIEMPRE**.
- Rect salir (screen_b-0x28, 0, 0x28, 0x28) @0x3793a:
  `setGamePlayStatus(2)` (`*(int*)0x106758=2`, `*(u8*)0x10ea41=0x19`) +
  `play(0x1b,0)`, return.
- Colas tab1 @0x37956: `yv = isPad() ? screen_b+0x78 : 0x11a` (bl 0x6c090
  @0x3795e). scroll- (0xb, yv-0x14, 0x28, 0x28) @0x37982: re-check
  `tab==1`, guard `(s8)a51 > 0xf`, `a51 -= 0x10`, guard item, cola comun
  (eddc=1, helpers, `a58 = base + (s8)a51*0x6a`) SIN play; scroll+
  (0xd1, yv-0x14, 0x28, 0x28) @0x379e8: `cnt` por page (1->g_122e06,
  2->g_120644, 0->g_123b48, otro->0), guard `(s8)a51 < (s8)cnt-0x10`,
  `a51 += 0x10`, guard item, misma cola SIN play. Sin hit -> 0x37a66.
- Tail 0x37a66: si `eddc != 1` return; `tab==2` -> guards
  `(s8)d9ef <= (s8)a4b` / `ccad <= a4a` / `c941 <= a4f` (fallo ->
  return); `tab!=2` -> guard `item(base, (s8)a51) >= 0`; luego
  `buttonInfoWindowTouch2(screen_a+0xa, 0x1e)` (bl 0x35924 @0x37b02).
- Port: `shop_touch()` + helpers (`shop_touch_in_box` =
  closePointToRect 1:1 con registro de geometria en `s->rects[48][4]`,
  `shop_item_at` = ldrsh con base NULL->0, `shop_touch_scroll_tail` =
  cola @0x37a46) en `port/src/shop.c`; hook
  `button_info_window_touch2` con registro.
- CLI: `paperdoll x shop touch [k=v ...]` (mismos params de estado que
  `key` + `tx= ty= tst= screen_a= screen_b= pad= a4d= a4e= a50=`);
  salidas incluyen `modo (e9d2)`, `rects=<n;bx,by,bw,h;...>` (log de
  closePointToRect) y `biwt2=count,arg0,arg1`.
- Golden: `tests/shop_touch_test.py`, espejo Python independiente, 45
  casos VERDE (gates, rect1 x3 selecciones + guards, rect2, franja
  paginas + sort, grid tab1 con floor16 y wrap u8, grid tab2 x3
  selecciones + guard->solo play, salir, scrolls +/- con pad y cnt
  negativo, tail con eddc 0/1/2 y guards, log `rects` completo).

## 5. Port unidad 3: handleShopPopup @ELF 0x37b5c..0x37d1a (sesion 2026-12-01, ALFA)

(Ghidra 0x47b5c, 126 lineas pdc.)

- **GOT**: base 0x79eb4 (r5 = 0x37b66 + 0x4234e, `add rX,pc` usa a+4
  SIN alinear). Slots R_ARM_RELATIVE SIN relocar en este .so ofuscado
  (addend 0xffffffff en disco): mapeados por docs/globals.md (cruce con
  questionPopupKey/leftRightQuestionPopupKey) y por rol semantico con
  punteros inyectables en el port:
  0x79238->0x10ede0 (confirm questionPopup), 0x796cc->0x10ea51 (sort),
  0x7967c flag venta/compra, 0x79624 item_ptr, 0x79554 kind_ptr,
  0x79640 ITEM_PRICE_DATA, 0x79634 src_ptr, 0x79638 dst_ptr,
  0x79380 money_ptr, 0x79748/0x7974c shop3/shop4.
- **Dispatcher @0x37b5c..0x37bb4**:
  - param 0 -> shopTouch(0x37510) + shopKey(0x36f00), return.
  - param 4 -> drawQuestionPopup(0x27ab0) + questionPopupTouch(0x27b84)
    + questionPopupKey(0x2b1f8); key==0 -> return; (s8)*0x10ede0 != 0 ->
    return; si no CAE a la logica venta/compra (0x37bb4).
  - param 0xe -> drawBuyMulti(0x2884c)/buyTouch(0x2c2e8)/buyKey(0x2c068).
  - param 0xf -> drawSellMulti(0x285dc)/sellTouch(0x2be84)/sellKey(0x2bd24).
  - otro -> drawBasePopup(0x2b2d8) @0x37d14 (cola de funcion), return.
- **VENTA (flag 0x7967c == 0) @0x37cca**: price = getItemSellPrice(rec)
  (bl 0x63b4c; rec puede ser NULL, la funcion original no lo gatea aqui);
  resetMyMoney(price,0) (bl 0x60e54); id = (s16)[rec] (0 si NULL);
  ret = removeItemFromInvenUseIdx(id,1,(s8)*0x10ea51) (bl 0x62f88);
  ret==0 -> rollback: gisp + resetMyMoney(price,1), SIN spif; ret!=0 ->
  setPopupInfo(0,-1,KEY_STR_1915,0x00fff9d7,-1,1).
- **COMPRA (flag != 0) @0x37bd2**: rec = *(void**)item_ptr; NULL ->
  return. kind = *(u8*)kind_ptr; (u8)(kind-3) <= 1 -> kind 3/4:
  t = rec[0x12], mult = TAB[t] con t>4 -> 0 (tabla inline: base
  0x777dc = pool 0x37d34 = 0x3fbe2 con pc=0x37bfa; bytes @0x777f8:
  **1, 5, 0x0a, 1, 1**), id = (s16)[rec], price = pt[id]*mult;
  otro kind: src = *(int*)src_ptr, *(int*)dst_ptr = src,
  id = (s16)((u16*)src)[(s8)*0x10ea51], price = pt[id]. Ambos:
  full = checkFullInven(id,1) (bl 0x65074).
  - money = *(int*)money_ptr; money < price -> setPopupInfo(0,-1,
    KEY_STR_1917, 0x00f03300,-1,1), return.
  - full==2 -> resetMyMoney(price,1); kind==3 -> id2 = (s8)*shop3,
    r = moveItemShopToInven(id2) (bl 0x654dc), r!=0 ->
    removeShopItem(id2) (bl 0x62840); kind==4 -> idem con shop4;
    otro -> putItemToInven(id,1,0) (bl 0x65178); luego setPopupInfo
    (0,-1,KEY_STR_1916,0x00fff9d7,-1,1).
  - full==3 -> setPopupInfo(0,-1,msg coreano 0x7632c "inventario sin
    espacio!!", 0x00f03300,-1,1) (msg id 0 en la tabla). Otro full ->
    return.
- **setPopupInfo** (bl 0x2b334): (r0=0, r1=-1 rsbs, r2=msg, r3=word
  pool, sp[0]=-1, sp[1]=1). Words 4o arg: pool 0x37d5c = 0x00f03300
  (sin dinero / sin espacio), pool 0x37d64 = 0x00fff9d7 (venta/compra
  ok) — words no-direccion (ofuscado), portadas 1:1 como constantes.
- **Port**: `shop_popup(Shop*, int)` + helpers (`popup_get_sell_price`,
  `popup_reset_my_money`, `popup_spif`, `popup_check_full`,
  `popup_put_item`, `popup_move_item`, `popup_remove_shop_item`,
  `popup_remove_item`) en `port/src/shop.c` con registro de hooks
  (dqp/qpt/qpk/dbp/dbmp/bmt/bmk/dsmp/smt/smk/gisp/rmm/rem/cfi/pit/
  mist/rsi/spif). Nota de modelado: src_ptr/dst_ptr son words 32-bit en
  ARM pero contienen punteros; en el host de 64 bits se declaran
  `intptr_t` (holder), nunca `int32_t` (truncaba y daba SEGV).
- **CLI**: `paperdoll x shop popup fn= qpk= price= remret= mret= full=
  ede0= flg= kind= sort= money= rec_id= rec_t= id3= id4= norec= pt=
  srcv=`; salidas `br=` (rama del dispatcher), contadores, `spif=` y
  `dste=` (dst escrito).
- **Golden**: `tests/shop_popup_test.py`, espejo Python independiente,
  22 casos VERDE (dispatcher 0/4/7/0xe/0xf y gates de param 4; venta ok,
  rollback, sort negativo, norec; compra kind 3/4 con tabla 1/5/0xa/1/1,
  t>4 mult 0, sin dinero, full 3, full otro; compra inventario ok, sin
  dinero, full 3; norec compra).

## 6. Port unidad 4: drawShopInventory @ELF 0x36304..0x368fa (sesion 2026-12-01, ALFA)

(Ghidra 0x46304, 185 lineas pdc.)

- **GOT**: misma base 0x79eb4 (r4 = 0x36332 + 0x43b82, pool @0x36650).
  Slots sin relocar mapeados por rol y cruce con unidad 3: tab 0x7972c
  (byte, == 3/4/otro), assets 0x792d4 (struct con +0x8c img vacia /
  +0x90 img seleccion), recs_a 0x79754, cnt_a 0x79750, cur_a 0x79748
  (= shop3 del popup), recs_b 0x7975c, cnt_b 0x79758, cur_b 0x7974c
  (= shop4), cnt_c 0x796d8, cur_c 0x79638 (= dst del popup), flag
  nombres 0x79704 (compartida A/C), namebuf 0x7922c (compartido),
  itemdb 0x792e0 (recs 9B: +3 fila s8, +8 tipo s8), sprtab 0x792dc,
  idlist_var 0x79630 (** = lista ids s16), idlist_init 0x79634 (= src
  del popup unidad 3), namebase 0x792fc (recs 0x2d), gold_y 0x79200,
  gold_val 0x79380 (= money del popup).
- **Prologo @0x46304..0x46352**: GRP_SetColor(0x2e466c) (pool
  0x4664c) + GRP_FillBox(px-0x19, py-0xb, 0xeb, 0xb4, 0, 3); tab =
  (s8)**(0x7972c); dispatcher: ==3 -> loop A, ==4 -> loop B, otro ->
  loop C.
- **Loops A/B @0x46352..0x46526 / 0x46528..0x4673c** (identicos salvo
  slots): grilla 4x4, i = 0..0x10: x2 = px+(i&3)*0x32, y2 =
  py+(i>>2)*0x28, x14 = x2+0x14, y14 = y2+0x14.
  - cur == i (seleccion): GRP_SetScale(**r0 = i**, contador del bucle,
    @0x463ae) + GRP_DrawImageEX(*(assets+0x90), x14, y14, 4,0,0) +
    drawGameUIActiveBox(x14, y14, 0x24, 0x24, 4, 0xc).
  - nombre (solo si i < count && *flag != 1): strcpy(namebuf,
    ps + cur*0x6a + 0x2a); len = getImageStringLength; SetColor(0) +
    SetAlpha(100); FillBox(x2+0xc-(len>>1)-2, y2-0x11, len+4, 0x10,
    0, 1); getItemStrColor((s8)ps[cur*0x6a+0x12]); SetColor(0);
    GL_DrawString(namebuf, x2+0xc-(len>>1), y2-0x11, 0).
  - cur != i: SetScale(3) + DrawImageEX(*(assets+0x8c), x14, y14,
    4,0,0).
  - i < count: w = checkWearItemInven(ps+i*0x6a, -1) (bl 0x381a0); w==0
    -> SetAlpha(0x50) + SetColor(0xff0000) + FillBox(x14, y14, 0x19,
    0x18, 4, 0); SetScale(3); id = (s16)ps[i*0x6a]; subimagen:
    sprtab[(s8)itemdb[id*9+8]], fila (s8)itemdb[id*9+3]*0x12,
    GRP_DrawSubImageEX(x14, y14, 0x12, 0x12, spr, fila, 0, 4, 0, 0)
    (bl 0x79668).
- **Loop C @0x4673e..0x468e2** (tab otro): misma grilla; idlist =
  *idlist_var (doble puntero); seleccion con SetScale(**3** (movs
  r0,#3 @0x46774), no i); nombre: id = (s16)idlist[cur],
  strcpy(namebuf, namebase + id*0x2d), color = (s8)itemdb[id*9+1];
  write-back POR CELDA con i<count: *idlist_var = *idlist_init
  (@0x4688c..98, ANTES del SetScale(3)); subimagen con id =
  (s16)idlist[i] (por INDICE, no cursor); SIN checkWearItemInven ni
  caja roja.
- **Cola comun @0x468e4..f4**: drawGold(0xf0, *gold_y - 0x19,
  *gold_val) (bl 0x40ed8).
- **Port**: `shop_inventory_draw(Shop*, int px, int py)` + helpers
  (inv_set_color/alpha/scale, inv_fill_box, inv_draw_image,
  inv_active_box, inv_str_len, inv_item_str_color, inv_draw_string,
  inv_check_wear, inv_draw_sub, inv_name_block, inv_draw_sub_for,
  inv_draw_recs, inv_draw_list) en `port/src/shop.c`; hooks draw con
  registro (gsc/gsa/gss/gfb/gdi/gab/gisl/gisc/gds/cwi/gsi/dg +
  inv_name_last). src/dst de unidad 3 y cursoreas A/B/C son las MISMAS
  globals (0x79630/0x79634/0x79638, 0x79748, 0x7974c) — modelado con
  holders intptr_t inyectables.
- **CLI**: `paperdoll x shop invdraw x= y= itab= img_sel= img_emp=
  cnta= cura= cntb= curb= cntc= curc= flag= slen= wear= gy= gv= idb=
  (id:fila:tipo) spr= idl= idlv0= resa=/resb= (id:color)`; salidas
  `ops=` (log completo de ops GRP en orden), `nm=`, contadores, `dg=`
  e `idlw=` (desplazamiento del holder de idlist tras el run).
- **Golden**: `tests/shop_inv_test.py`, espejo Python independiente,
  17 casos VERDE (fondo, loops A/B con seleccion/quirk SetScale(i),
  flag=1, cur>count, wear=0 caja roja, 16 celdas, tab 4, ids negativos
  s16; loop C con nombres por cursor vs subimagen por indice,
  write-back idlw, flag=1, vacio, cur=15, wear ignorado, idl corta).

## 7. Port unidad 5 — drawShop @ELF 0x36928..0x36e96 (Ghidra 0x46928)

Rango verificado instruccion a instruccion (capstone, GOT base ELF
0x79eb4; prologue `push {r4,r5,r6,r7,lr}` + `sub sp,#0x24` @0x46928,
epilogo `add sp,#0x24; pop {r4-r7,pc}` @0x46e92). 214 lineas pdc.

- **Dimensiones por DOBLE indireccion**: w = *(int*)*(GOT 0x791f8)
  (-> 0x1ec190 scrwidth), h = *(int*)*(GOT 0x79200) (-> 0x1ec184; el
  MISMO slot que gold_y de la unidad 4), split = *(int*)*(GOT 0x79210)
  (-> 0x1ec188 screen_a).
- **Dispatch de pagina DUPLICADO** (@0x4692c..0x46976 y copia
  @0x469c2..0x46a00, entre titulo y boxes): tab byte = **(GOT
  0x79730) (rol tab de tienda 1/2/0, coherente con 0x10ea3b; slot sin
  relocar); tab==1 -> cnt **(0x794ac), recs *(0x7961c = items_122e08);
  ==2 -> **(0x794b0), *(0x79314 = items_120646); ==0 -> **(0x792e4),
  *(0x792e8 = items_123b4a); otro -> cnt 0, recs NULL (@0x46970).
- **Cabecera**: drawGameUIBox(0,0,w,h,0,2) (bl 0x71670 @0x4698e);
  drawGameUIWidthBox(4,4,0x41,0,0x11) (bl 0x71964 @0x4699e);
  SetColor(0xded7de) @0x469a4; GL_SetFontType(2) (bl 0x7c278);
  drawThickString("KEY_STR_37" @G0x86318, 0x24, 0xe, 4) (bl 0x71e82
  @0x469b8); GL_SetFontType(0). Boxes de split:
  drawGameUIWidthBox(split-0x55,6,0x50,0,0x10) y (split+5,6,0x50,0,
  0x10) @0x46a14/0x46a24.
- **Etiquetas por modo** (mode = *(u8*)*(GOT 0x7967c) = popup_flag u3,
  @0x46a2c): mode!=0 (compra) -> SetColor(0x1d8ff) + GL_DrawString
  ("BUY" @G0x86323, split-0x2d, 10, 1), SetColor(0x99b2da) +
  GL_DrawString("SELL" @G0x86327, split+0x2d, 10, 1), luego
  drawShopInventory(0x1e,0x5f) (bl 0x46304 @0x46a64, REENTRANCIA:
  token unico X en el golden); mode==0 (venta) -> colores invertidos
  (0x99b2da "BUY", 0x1d8ff "SELL") + drawMyInventoryOnMenu() (bl
  0x41ca4 @0x46a96).
- **Divisor** @0x46a9a..0x46ac6: SetColor(0x313958);
  GRP_FillBox(split+0xa, 0x28, (w>>1)-0x14, h-0x41, 0, 2) (bl 0x79370
  @0x46abe); GL_SetFontType(1) @0x46ac2.
- **Precio venta (mode 0) @0x46d2a..0x46daa**: gate page_cnt >
  (s8)*(GOT 0x796cc) (= 0x10ea51, cursor venta) @0x46d3c (si no, salta
  a item-info); SetColor(0x292c4a); FillBox(10, h-0x19, 0x66, 0xe, 0,
  2); SetColor(0xa8bbf8); GL_DrawString("Price" @G0x85c1f, 0xe, h-0x1a,
  0); write-back **(GOT 0x79624) (= item_ptr u3) = recs + (s8)
  *0x10ea51*0x6a @0x46d86; getItemSellPrice() bl 0x73b4c @0x46d88 (sin
  args, lee el item_ptr); sprintf(namebuf, "%d" @G0x84e30, price);
  SetColor(0xf8d60b); GL_DrawString(buf, 0x6b, h-0x1a, 2).
- **Precio compra** @0x46ad4: SetColor(0xf8d60b) ANTES del dispatch
  (visible aunque el gate falle) y [sp] = split-0x7d; kind = *(u8*)
  *(GOT 0x79554) (= kind_ptr u3):
  - kind 3 @0x46af8 / 4 @0x46b6e: gate (s8)cur < (s8)cnt (cur_a/
    cnt_a 0x79748/0x79750, cur_b/cnt_b 0x7974c/0x79758 = shop3/shop4;
    si no -> item-info); SetColor(0x292c4a); FillBox(split-0x7d,
    0x3a, 0x66, 0xe, 0, 2); SetColor(0xa8bbf8); GL_DrawString("Price",
    split-0x79, 0x39, 0); t = recs[cur*0x6a+0x12]; mult = (s8)
    TABLA[t] si t<=4, si no 0 (TABLA = {1,5,0xa,1,1} @G0x877ee kind3 /
    @G0x877f3 kind4, mismo contenido que la inline 0x777f8 de u3);
    id = (s16)recs[cur*0x6a] (@0x46bf8); sprintf + SetColor(0xe09e00)
    @0x46d1c + GL_DrawString(buf, split-0x1f, 0x39, 2) (cola comun
    @0x46d14..0x46daa via b 0x46da8).
  - otro @0x46ca0: gate (s8)*dst(0x79638) < (s8)**(0x796d8); misma
    caja/etiqueta; write-back *(int*)(*(0x79630)) = *(int*)(*(0x79634))
    @0x46cfa (idlist_var/idlist_init = mismos slots u4); id = (s16)
    idlist[(s8)*dst] con base **(0x79634) (@0x46d0c); price = ptbl[id]
    (GOT 0x79640 = price_table u3) SIN multiplicador (@0x46d12).
- **Item info** @0x46dae..0x46e82 (gate *(int*)(GOT 0x79704) (= inv_flag
  u4) == 1 @0x46db4; x = split+0xa @0x46dbe): venta -> gate page_cnt >
  cursor @0x46e66 y *(u8*)(GOT 0x7972c) (= inv_tab u4) == 1 @0x46e72 ->
  drawItemSimpleInfo2(recs + cursor*0x6a, x, 0x1e) (bl 0x3e9e8
  @0x46e80); compra kind 3/4 -> gate cnt > cur @0x46dec/0x46e0c ->
  drawItemSimpleInfo2(recs_a/b + cur*0x6a, x, 0x1e) (@0x46e7c); otro ->
  gate cnt_c > cur_c @0x46e30 y inv_tab == 2 @0x46e3e ->
  drawItemSimpleInfoUsingItemId((s16)idlist[cur], x, 0x1e, 0) (bl
  0x3f318 @0x46e4e; base idlist = **(0x79630) aqui, ya sincronizada
  con el write-back del precio).
- **Cola** @0x46e84..0x46e8e: *(int*)(GOT 0x795d4) == 0 (TYPE 0x10edd8,
  docs/globals.md) -> drawCancelButton() (bl 0x70bdc).
- **Port**: `shop_draw(Shop*)` + helpers (ds_page_pick, ds_ui_box,
  ds_ui_width_box, ds_font, ds_thick_string, ds_price_tail,
  ds_price_recs, ds_price_otro, ds_price_sell, ds_item_info) en
  `port/src/shop.c`; reutiliza popup_flag/kind_ptr/price_table/
  item_ptr (u3) e inv_tab/inv_flag/inv_cur_a..c/inv_cnt_a..c/
  inv_recs_a/b/inv_namebuf/inv_idlist_var/inv_idlist_init (u4) y los
  hooks gsc/gfb/gds; hooks nuevos dgx/dgw/gsft/dts/mi/si/dis2/disi/cb/
  gsp + ds_ipw_last (offset del write-back de venta).
- **CLI**: `paperdoll x shop draw tab= mode= kind= sort= itab= w= h=
  split= cancel= flag= cnt1= cnt2= cnt0= cnta= cura= cntb= curb= cntc=
  curc= gisp= idlv0= spr= idl= resa=/resb=`; salidas `ops=` (log GRP
  con tokens U/W/n/T/M/X/2/3/C/P + c/f/d de u4), `buf=` (namebuf final:
  precio formateado), `ipw=` (offset write-back venta), `gsp=` y
  contadores.
- **Golden**: `tests/shop_draw_test.py`, espejo Python independiente,
  16 casos VERDE (compra tab1/tab2/tab0 con kind 3/4/otro, venta con
  getItemSellPrice y write-back ipw negativo, gates cur>=cnt y
  page_cnt<=cur, flag 0/2, tab invalido, tablas de mult t=0..4 y t>4,
  reset de idlist_var con idlv0, cancel=1, dims impares, sort=0xff).

## 8. Port unidad 6 — checkCraftAlchemy @ELF 0x283b0..0x2848e +
   getCheckCraftAlchemy @ELF 0x284bc (Ghidra 0x383b0/0x384bc)

Rango verificado instruccion a instruccion (capstone, GOT base ELF
0x79eb4; prologo `push {r0,r1,r2,r4-r7,lr}` @0x283b0, epilogo pop @0x2848c).

- **Recorrido**: bucle exterior i (byte [sp]) 0..0x21 (@0x2847e..84:
  `cmp r4,#0x22; beq`), r6 = offset de receta con stride 0xe
  (@0x2845e, consumido en `adds r3,r3,r6` @0x283c0 sobre *(GOT
  0x79618) = EQUIP_RECIPE_DATA). 0x22 recetas exactas.
- **Bucle interno de 3 slots** (r7 u8): primero gate de ok acumulado
  (`cmp r3,#0; beq 0x2845a` @0x28440 — un ok=0 CORTA y los slots
  restantes NO se evaluan, sin getItemInvenType/TotalCount/SetColor),
  luego gate del slot `(u8)(signo((s8)r7) + carry(2 >=u (s8)r7)) !=
  0` (@0x28444..58). Par u16 (id, need) segun slot: 0 -> rec+2/+4
  (@0x283c6), 1 -> rec+6/+8 (@0x283d0), otro -> rec+0xa/+0xc
  (@0x283d6); ambos con sxth (lsls/asrs #16 @0x283da/0x2842e).
- **id >= 0** (@0x283e2..e4 `cmp r4,#0; blt`): getItemInvenType(id)
  (bl 0x62930 @0x283e8; hook `get_item_inven_type`); t==1 -> inv
  *(GOT 0x122e08 stuff) + cntp *(GOT 0x794a8) (@0x28400), t==2 ->
  0x120646 card + *(GOT 0x79310) (@0x28408), t==0 -> 0x123b4a main +
  *(GOT 0x792e4) (@0x283f8), OTRO -> have 0 SIN getItemTotalCount
  (@0x2841e). Con t∈{0,1,2}: getItemTotalCount(inv, (s8)*cntp, id)
  (bl 0x65018 @0x28416, ldrsb del count @0x28414; hook
  `get_item_total_count`). SIEMPRE despues GRP_SetColor(0xff0000)
  (bl 0x69228 @0x28424) incluso con tipo desconocido (token c en el
  golden). id < 0: ingrediente vacio, ok=1, sin llamadas.
- **ok de slot** (@0x28432..38 + cmp @0x28440): `ok = (signo(need) +
  carry(have >=u (s16)need) + (have>>31 aritmetico)) != 0` (have =
  (s16)retorno, sxth @0x2842a..2c). Quirk de signos del asm.
- **Peso final** (@0x2845a..7c): money = *(int*)*(GOT 0x79380 =
  money_ptr u3); needg = (s8)need_gold[i] (ldrsb sobre *(GOT
  0x79620)); `r4 = (money>>31 arit) + signo(needg) + carry(money >=u
  needg)` (@0x2846a..70); `chk[i] = (u8)(ok & (-r4))` (rsbs/ands/strb
  @0x28472..7c sobre *(GOT 0x79614) = crystalCraftCheck u8[0x22]).
  Casos: money>=0, needg>=0, money>=needg -> ok; money>=0, needg<0 ->
  ok (el oro negativo se considera cubierto); money<0 -> 0 salvo
  money >=u needg con ambos negativos.
- **getCheckCraftAlchemy** @0x284bc: `return *(GOT 0x79614)[idx]`
  (ldrb [r3,r0] @0x284c2, SIN limites); port: `s->al_check ?
  s->al_check[idx] : 0`.
- **Port** (port/src/shop.c): `shop_check_craft_alchemy(Shop *s)` /
  `shop_get_check_craft_alchemy(const Shop *s, int idx)`; campos
  `al_recipes` (0x79618), `al_need_gold` (0x79620, s8[0x22]),
  `al_check` (0x79614, out), `al_cnt_stuff` (0x794a8), `al_cnt_card`
  (0x79310), contadores `giit_*`/`gitc_*` y hooks fn-ptr
  `get_item_inven_type` (bl 0x72930) / `get_item_total_count` (bl
  0x75018). El SetColor reutiliza `inv_set_color` (contador gsc).
- **CLI**: `shop alchemy rec=<7 u16 por receta> gold=<s8 x0x22>
  money=<v> cntstuff=/cntcard=/cntmain=<s8> types=<id:ret,...>
  have=<id:cnt,...> [get=<idx>]`; salida `chk=` (0x22 valores),
  `ops=` (tokens t<id>,<ret> / k<cnt>,<id>,<ret> / c16711680 en el
  buffer compartido de invdraw) y `giit=/gitc=/gsc=`.
- **Golden**: tests/shop_alchemy_test.py, espejo independiente — 16
  casos S1-S16 VERDE (receta completa, fallo de have, fallo de money,
  id negativo = vacio ok, tipo desconocido -> have 0 con SetColor,
  need_gold negativo, 0x22 recetas exactas + get=0x21, money negativo
  x3, cortocircuito del bucle interno, count (s8) negativo, mezcla
  card/main, slots negativos, need 0x7fff, receta vacia).

## 9. Port unidad 7 — checkCraftCrystal @ELF 0x2834c..0x2838e +
   getCheckCraftCrystal @ELF 0x283a0 (Ghidra 0x3834c/0x383a0)

Rango verificado instruccion a instruccion (capstone; prologo `push
{r4,r5,r6,lr}` @0x2834c, epilogo pop @0x2838e). Version SIMPLIFICADA
 de la unidad 6 para cristales:

- **Recorrido**: 0x30 entradas exactas (i = r6, `cmp r6,#0x30`
  @0x2838a), offset = i*0xe (muls @0x28360) sobre *(GOT 0x79610)
  (literal 0x512aa + pc @0x28362..64). De cada bloque SOLO se lee el
  id u16 en +2 (ldrsh sxth @0x2836e) — el resto del bloque (needs,
  slots 1/2) NO se consulta.
- **Sin tipo ni dinero**: getItemTotalCount (bl 0x75018 @0x28372,
  hook `get_item_total_count` compartido con la unidad 6, contador
  gitc_*) con inventario FIJO *(GOT 0x79314 = items_120646, cards;
  r4 @0x2834e/0x28358) y count = (s8)**(GOT 0x794b0) (ldrsb
  @0x28368; MISMO slot que ds_cnt_p2 de la unidad 5). NO hay
  getItemInvenType, ni SetColor, ni money, ni need_gold.
- **Check** @0x28380..88: `chk[i] = have > 2` (cmp r0,#2 bgt con
  signo; 1/0 en strb) sobre *(GOT 0x79514) (nuevo slot, u8[0x30]).
  Ojo: umbral FIJO 2 (necesita >= 3 cristales), no viene de receta.
- **getCheckCraftCrystal** @0x283a0: `return *(GOT 0x79514)[idx]`
  (ldrb [r3,r0] @0x283a6, sin limites); port: `s->cr_check ?
  s->cr_check[idx] : 0`.
- **Port** (port/src/shop.c): `shop_check_craft_crystal(Shop *s)` /
  `shop_get_check_craft_crystal(const Shop*, int)`; campos
  `cr_recipes` (0x79610), `cr_cnt` (0x794b0), `cr_check` (0x79514,
  out).
- **CLI**: `shop crystal ids=<u16 x0x30> cnt=<s8> have=<id:cnt,...>
  [get=<idx>]`; salida `chk=` (0x30 valores), `ops=` (tokens k) y
  `gitc=`.
- **Golden**: tests/shop_crystal_test.py, espejo independiente — 10
  casos S1-S10 VERDE (umbral exacto 3, majority 0x30 entradas +
  get=0x2F, have negativo, count (s8) negativo, ids 0x8000/0x7FFF,
  sin script have, limite 0xFF, par/impar, cnt 0).

## 10. Port unidad 8 — drawCraftCrystalPopup @ELF 0x2f684..0x2f81e
   (Ghidra 0x3f684)

Rango verificado instruccion a instruccion (capstone; prologo `push
{r4,r5,r6,r7,lr}` + `sub sp,#0x34` @0x2f684, epilogo @0x2f81c).
Popup de forja de cristal; consume los datos de las unidades 6/7.

- **Area**: getPopupArea() (bl 0x277bc @0x2f688, hook fn-ptr
  `get_popup_area` + contador gpa); drawGameUIBox(*(area+8),
  *(area+0xc), 0xf0, 0xb4, 0, 1) (bl 0x71670 @0x2f6a0, token U).
- **Boxes**: split = **(GOT 0x79210 = ds_split u5); widthboxes
  (split-0x4b, y+0x96, 0x3e, 0, 0x10) y (split+0xe, ...) (bl 0x71964,
  token W).
- **Alfabeto**: drawImageAlphabet("YES" @ELF 0x7521d, split-0x2c,
  y+0x9b, 1, 0, 1, 0, 0) y ("NO" @ELF 0x75221, split+0x2d, ...)
  (bl 0x70998 @0x2f6e8/0x2f702, hook `draw_image_alphabet` 8 args,
  token A).
- **Ids**: idx = (s8)**(GOT 0x796fc) (ldrsb @0x2f71a; nuevo slot
  `ccp_idx_ptr`); rec = *(GOT 0x79610 = cr_recipes u7);
  id_info = (s16)rec[idx].w0 (ldrsh +0 @0x2f71e) e id_cnt =
  (s16)rec[idx].w1 (ldrsh +2 @0x2f756) — el popup MUESTRA w0 pero
  CONTABILIZA w1.
- **ybase**: yb = **(GOT 0x79214) (nuevo slot `ccp_ybase`).
- **Item info**: drawItemSimpleInfoUsingItemIdForCraft(id_info,
  split-0x5a, yb-0x3c) (bl 0x2f5bc @0x2f728, hook token 4) — la
  funcion real @0x3f5bc queda pendiente de port 1:1.
- **Contador**: have = getItemTotalCount(items_120646 (GOT 0x79314),
  (s8)*cr_cnt (GOT 0x794b0), id_cnt) (bl 0x65018 @0x2f75c, contadores
  gitc_* compartidos con unidades 6/7).
- **Color**: SetColor(have > 2 ? 0xffffff : 0xf03300) (@0x2f764..6e,
  cmp ble con signo; blanco si hay >= 3 cristales).
- **Nombre y cantidad**: strcpy(namebuf (GOT 0x7922c u4), namebase
  (GOT 0x792fc u4) + 0x2d*id_cnt) @0x2f784; GL_DrawString(namebuf,
  split-0x46, yb+0x23, 0) @0x2f794; sprintf(namebuf, "%d/%d"
  @ELF 0x75ea1, have, 3) @0x2f7a2 (cantidad fija 3, no viene de
  receta); GL_DrawString(namebuf, split, yb+0xa, 1) @0x2f7b0
  (tokens d).
- **Loop de cristales** (i = 0..2, x = split-0x28 + i*0x28, y =
  yb-0xf): GRP_DrawImage(*(int*)(assets (GOT 0x792d4 u4) + 0xc4), x,
  y, 4, 0) (bl 0x7964a @0x2f7cc, hook `grp_draw_image_full` 5 args,
  token I) SIEMPRE; si (s16)i < have (cmp bge @0x2f7d6): GRP_DrawSub
  Image(x, y, 0x12, 0x12, sprtab[(s8)itemdb[id_cnt*9+8]],
  (s8)itemdb[id_cnt*9+3]*0x12, 0, 4, 0) (bl 0x79618 @0x2f810, hook
  `grp_draw_sub_image_full` 9 args, token J; ldrsb con signo en
  +8/+3 de la entry 9B del itemdb; sprtab indexada por el tipo x4).
- **Port** (port/src/shop.c): `shop_draw_craft_crystal_popup(Shop*)`
  + helpers `ds_image_alphabet`/`ds_info_craft`/`ds_image_full`/
  `ds_sub_image_full`; reutiliza ds_ui_box/ds_ui_width_box,
  inv_set_color (gsc) e inv_draw_string (gds) de unidades 4/5.
- **CLI**: `shop ccpop ax= ay= split= yb= idx= rec= cnt= have= img=
  typ= spt= dbr=`; salida `ops=` (U/W/A/4/c/d/I/J), `buf=` (resultado
  del sprintf), `have=` y contadores `gpa=/gia=/dic=/I=/J=/gsc=/
  gds=/gitc=`.
- **Golden**: tests/shop_ccpop_test.py, espejo independiente — 10
  casos S1-S10 VERDE (have 5/2/3/0/300/-2, idx 2, coordenadas 0,
  id w0 negativo, count (s8) negativo).

## 11. Port unidad 9 — drawCraftItemPopup @ELF 0x2f864..0x2fa48
   (Ghidra 0x3f864)

Rango verificado instruccion a instruccion (capstone; prologo `push
{r4-r7,lr}` + `sub sp,#0x38` @0x2f864, epilogo @0x2fa44). Hermano del
popup de cristal (unidad 8) pero para recetas de EQUIPO (alquimia):
consume al_recipes (u6) y el check de craftabilidad de equipo.

- **Area**: identica a u8 — getPopupArea() (bl 0x277bc @0x2f868,
  hook fn-ptr + contador gpa); drawGameUIBox(*(area+8), *(area+0xc),
  0xf0, 0xb4, 0, 1) (bl 0x71670 @0x2f880, token U); widthboxes
  (split-0x4b, by+0x96, 0x3e, 0, 0x10) y (split+0xe, ...)
  (bl 0x71964, token W); drawImageAlphabet("YES"/"NO",
  split-0x2c / split+0x2d, by+0x9b, ...) (bl 0x70998
  @0x2f8c8/0x2f8e2, token A). split = **(GOT 0x79210 = ds_split u5).
- **Ids**: recs = *(GOT 0x79618 = al_recipes u6, stride 0xe); idx =
  (s8)**(GOT 0x796fc) — MISMO slot que u8 (ldrb+sxtb @0x2f8f6); yb =
  **(GOT 0x79214) — MISMO slot que u8; id_info = (s16)rec[idx].w0
  (ldrsh +0 @0x2f8fe).
- **Item info**: drawItemSimpleInfoUsingItemIdForCraft(id_info,
  split-0x5f, yb-0x46) (bl 0x2f5bc @0x2f90c, hook token 4) — en
  (split-0x5f, yb-0x46), NO como u8 (split-0x5a, yb-0x3c).
- **GATE de craftabilidad** (nuevo, no existe en u8): if
  *(GOT 0x794c0)[idx] == 0 (ldrb @0x2f920, cmp @0x2f924) → NO
  craftable: SetColor(0xff0000) (bl 0x69228 @0x2fa1a);
  sprintf(namebuf, "%s 필요!" @ELF 0x75ea7, msgtbl *(GOT 0x797a0,
  stride 0x31) + 0x31*(s8)idx) @0x2fa34; GL_DrawString(namebuf,
  split, yb+0x1c, 4) @0x2fa42; FIN (b @0x2fa14). El slot 0x794c0 es
  el check de EQUIPO, DISTINTO del 0x79614 (crystalCraftCheck de la
  unidad 6) y del 0x79514 (cristal u7).
- **Loop de ingredientes** (k = 0..2, y = yb-0x20, paso 0x10):
  pares u16 (id, need) en rec+2/+4, +6/+8, +0xa/+0xc (mismos slots
  que u6); strcpy(namebuf, namebase (GOT 0x792fc u4) + 0x2d*id)
  SIEMPRE @0x2f978 (blx 0x1ad28) — el asm hace muls #0x2d con el id
  SIGN-EXTENDIDO (lsls/asrs #16 @0x2f968-6c): un id negativo lee
  ANTES de namebase (memoria mapeada en el binario real; el harness
  usa zona guarda a 0); tras el strcpy, cmp id,#0 / blt @0x2f97c-7e:
  id < 0 → solo strcpy, sin tokens, y avanza.
- **Contador por ingrediente** (id >= 0): getItemInvenType(id)
  (bl 0x62930 @0x2f982, hook giit compartido) → t==1 →
  items_122e08 / cnt *(GOT 0x794ac = ds_cnt_p1 u5); t==2 →
  items_120646 / cnt *(GOT 0x794b0 = ds_cnt_p2 u5); t==0 →
  items_123b4a / cnt *(GOT 0x792e4 = ds_cnt_p0 u5); otro → have 0
  (@0x2f986-98) — **counts de PAGINA u5, NO los de alquimia
  0x794a8/0x79310**; getItemTotalCount(inven, (s8)*cntp, id)
  (bl 0x65018 @0x2f9b0, ldrsb del count @0x2f9ae, contadores gitc_*
  compartidos).
- **Color DOBLE**: SetColor(0xff0000) SIEMPRE @0x2f9be; luego have/need
  sxth (@0x2f9c4-ca) y si have >= need (cmp/blt @0x2f9ce-d0)
  SetColor(0xffffff) @0x2f9d4 — el ingrediente falta (rojo) o basta
  (rojo+blanco, DOS SetColor consecutivos).
- **Textos**: GL_DrawString(namebuf, split-0x4f, y, 0) @0x2f9e2;
  sprintf(namebuf, "%d/%d" @ELF 0x75ea1, have, need) @0x2f9f0 (need
  REAL de la receta, no fijo como en u8); GL_DrawString(namebuf,
  split+0x51, y, 2) @0x2f9fe (tokens d). buf final = ultimo sprintf
  (o el msg si no craftable). Literal goodcolor 0xffffff @0x2fa8c.
- **Port** (port/src/shop.c): `shop_draw_craft_item_popup(Shop*)`;
  reutiliza ds_ui_box/ds_ui_width_box/ds_image_alphabet/ds_info_craft
  (u8), inv_set_color (gsc) e inv_draw_string (gds) (u4/5) y
  giit/gitc (u6/7). Campos nuevos en shop.h: `cip_check` (0x794c0) y
  `cip_msgtbl` (0x797a0) con comentario completo.
- **CLI**: `shop cipop ax= ay= split= yb= idx= rec= chk= msg= types=
  have= cntp1=/cntp2=/cntp0=`; chk= es el byte check[idx]; salida
  `ops=` (U/W/A/4/t/k/c/d), `buf=`, `giit=/gitc=/gsc=/gds=`. El
  harness instala zona guarda a 0 delante de namebase (0x2d*32768
  bytes) para que el strcpy incondicional con id s16 negativo sea
  valido (espejo de la memoria mapeada del binario real).
- **Golden**: tests/shop_cipop_test.py, espejo independiente — 10
  casos S1-S10 VERDE (craftable, no-craftable con sufijo
  필요, falta 1, tipo desconocido, id 0x8014 negativo, idx 2,
  have==need, have 300, coordenadas 0, sin types).

## 12. Port unidad 10 — craftItemPopupKey @ELF 0x2b274..0x2b28c +
   craftItemPopupTouch @ELF 0x28344..0x2834a (Ghidra 0x3b274/0x38344)

Ambas verificadas instruccion a instruccion (capstone).

- **Key**: push {r3,lr}; bl 0x2b1f8 (questionPopupKey, hook
  `question_popup_key` de la unidad 3) INCONDICIONAL @0x2b276; cmp
  r0,#0 / beq 0x2b28c @0x2b27c-7c -> si 0, return 0. Si no: r3 =
  *(GOT 0x79238) (literal @0x2b290, add pc @0x2b282-84; el slot
  apunta a 0x10ede0 = confirm del questionPopup, ya modelado como
  campo `g_10ede0` de la unidad 3); ldrsb r0,[r3,r0=0] @0x2b286 =
  (s8)confirm; rsbs r3,r0,#0 + adcs r0,r3 @0x2b288-8a -> r0 =
  (confirm == 0). Es decir: ret = questionPopupKey() != 0 &&
  (s8)g_10ede0 == 0. El hook se llama SIEMPRE aunque el retorno sea
  0.
- **Touch**: push {r3,lr}; bl 0x27b84 (questionPopupTouch, hook
  `question_popup_touch` de la unidad 3) @0x28346; pop {r3,pc} —
  wrapper puro, void, sin logica propia.
- **Port** (port/src/shop.c): `shop_craft_item_popup_key(Shop*)`
  (int) y `shop_craft_item_popup_touch(Shop*)` (void); sin campos
  nuevos (reutiliza g_10ede0 y los dos hooks de la unidad 3).
- **CLI**: `shop cikey qkr= confirm=` (salida ret= y qpk= = llamadas
  al hook de key) y `shop citouch` (salida citouch= = llamadas al
  hook de touch).
- **Golden**: tests/shop_cikey_test.py, espejo independiente — 12
  casos VERDE (qkr 0/1/-1/2, confirm 0/1/0x80/0xff/0x7f, defaults,
  touch x2).

## 13. Port unidad 11 — drawItemSimpleInfoUsingItemIdForCraft @ELF
   0x2f5bc..0x2f664 (Ghidra 0x3f5bc)

Verificada instruccion a instruccion (capstone). Funcion llamada por
las unidades 8/9 (hoy hook token 4 en ellas).

- **Firma**: (int id, undefined4 param_2, int param_3) — param_2 (r1)
  NO se usa en el asm; solo param_3 = y ([sp,0x20] @0x2f5c4, leido
  @0x2f61a/0x2f652).
- **itemdb**: db = *(GOT 0x792e0) (slot ya modelado como
  `inv_itemdb` de la unidad 4, entradas 9B); e = db + 9*id
  (lsls #3 + adds @0x2f5ca-ce).
- **Color**: c = (s8)e[1] (ldrsb @0x2f5d4); color = getItemStrColor(c)
  (bl 0x29b40 @0x2f5d6, hook `get_item_str_color` — CAMBIO de firma
  void->int: la funcion RETORNA el color usado por SetColor; token
  g); si c == 0 (cmp/bne @0x2f5e2-e4) color = 0x84ff (literal
  @0x2f670 @0x2f5e6-e8).
- **Centrado**: split = *ds_split (GOT 0x79210, doble indireccion en
  Ghidra, @0x2f5f0-f2); src = namebase (GOT 0x792fc) + 0x2d*id (muls
  con signo @0x2f5ec-f8); len = getImageStringLength(src) (bl 0x61e64
  @0x2f5fc, hook `get_image_string_length`, token l); x = split -
  (len + 0x1e) / 2 (@0x2f600-8, redondeo hacia abajo con signbit
  para negativos).
- **Sprite**: sprtab[(s8)e[8]] (ldrsb +8, lsls #2 @0x2f616-1e, GOT
  0x792dc = `inv_sprtab`); fila = (s8)e[3] * 0x12 (ldrb+sxtb
  @0x2f626-2e).
- **Draws** (orden exacto): GRP_DrawSubImage(x, y+3, 0x12, 0x12,
  spr, fila, 0, 0, 0) (bl 0x69618 @0x2f63c, token J, 9 args);
  SetColor(color) (bl 0x69228 @0x2f642, token c); strcpy(namebuf
  (GOT 0x7922c), src) (blx 0x1ad28 @0x2f64e); GL_DrawString(namebuf,
  x+0x1e, y+5, 0) (bl 0x6c414 @0x2f65e, token d).
- **Port** (port/src/shop.c): `shop_draw_item_simple_info_using_
  item_id_for_craft(Shop*, int id, int y)`; reutiliza inv_itemdb /
  inv_sprtab / ds_split / inv_namebase / inv_namebuf (u4) y los
  helpers ds_sub_image_full/inv_set_color/inv_draw_string (u8/u4).
  El wrapper shop.c inv_item_str_color ahora captura el retorno del
  hook (int).
- **CLI**: `shop dicinfo id= y= split= slen= scol= db= spt= names=
  [nodb=1]`; names= empaqueta registros de 0x2d separados por '|';
  spt= con zona guarda delante para indices s8 negativos; salida
  ops= (g/l/J/c/d), buf= (namebuf tras el strcpy) y contadores
  gisl=/gisc=/J=/gsc=/gds=.
- **Golden**: tests/shop_dic_test.py, espejo independiente — 10
  casos VERDE al primer intento (color default 0x84ff, scol,
  slen 0/impar, id 3, fila s8 negativa, tipo s8 negativo con
  guarda, coordenadas 0, nodb).
- **REWIRE (mismo dia, 19:00)**: las unidades 8/9 ahora llaman la
  funcion REAL en lugar del hook token 4 (helper ds_info_craft
  eliminado): u8 la llama con (id_info, yb-0x3c) @0x2f728 y u9 con
  (id_info, yb-0x46) @0x2f90c — en ambos r1 (split-0x5a/0x5f) es
  arg muerto. Los goldens shop_ccpop/shop_cipop regenerados: el
  token 4 se sustituye por la secuencia real g/l/J/c/d (db del CLI
  a cero -> color default 0x84ff, spr/row 0, slen 0 -> x = split -
  15); contadores nuevos gisl=/gisc= en la salida; J/gsc/gds
  incrementados (+1 cada uno por la funcion); dic= queda en 0 (hook
  sin uso). En ccpop el nbase ahora tiene zona guarda de
  0x2d*32768 delante (el strcpy de la funcion lee namebase +
  0x2d*id_info con id_info s16, caso S9 id_info negativo).

## 14. Port unidades 13/14 — forja: forgeCrystalCraftKey+Touch @ELF
   0x38720..0x389a6 y forgeEquipCraftKey+Touch @ELF 0x38e5c..0x3910e
   (Ghidra 0x48720/0x4883c/0x48e5c/0x48f90; sesion 2026-12-01, ALFA)

Verificadas instruccion a instruccion con capstone (desensamblado
completo de las 4 funciones, incl. re-lectura de TODAS las ramas de
dispatch). GOT base 0x79eb4 (verificada con el metodo de las unidades
1-11: r4 = (addr de `add rX,pc` + 4, alineado) + W(pool)).

- **Globals** (slots verificados): 0x79254 -> 0x1066f8 (bkey u8),
  0x79258 -> 0x1066f4 (keycode int), 0x79700 -> 0x10e98a (modo forja,
  escrito 0x16), 0x79558 -> 0x10e9d1 (tab forja: 2 = equip-craft, 3 =
  crystal-craft), 0x796fc -> 0x10ea3d (cursor u8, ldrsb/sxtb en los
  guards), 0x796f0 -> 0x10ea3e (slot de fila seleccionada), 0x794c0 ->
  0x10e9a5 (itemlist u8 del equip-craft, SOLO EquipCraft, indexada por
  (s8)cursor), 0x79200 -> 0x1ec18c (y-base del rect YES), 0x791f8 ->
  0x1ec190 (x-base del rect salir).
- **forgeCrystalCraftKey @0x38720** (`push {r4,lr}`): gate bkey==0 ->
  EXIT @0x3872a-30. Dispatch: kc 0x30/-0x10 -> setGamePlayStatus(4)
  bl 0x22850 @0x38800 + changeInGameMenu(0x1c,0) bl 0x2cbb0 @0x38808
  + *(u8*)0x10ea3e = 4 @0x38816 + play(0x1c,0) bl 0x58a20 @0x38818;
  kc -4/0x36 -> cur += 6 (u8), wrap cur-0x2a (con cur VIEJO)
  iff (s8)nv > 0x2f @0x387e0-f2; kc -3/0x34 -> cur -= 6, wrap
  cur+0x2a iff (s8)nv < 0 (bpl) @0x387ca-f2; kc -2/0x38 -> cur ==
  0x2f ? 0 : cur+1 @0x387b4-c0; kc -1/0x32 -> cur == 0 ? 0x2f : cur-1
  @0x387a2-c0; kc 0x33 -> 0x10e98a = 0x16, 0x10e9d1 = 3,
  checkCraftAlchemy bl 0x283b0 @0x3878c, cur = 0; kc -5/0x35 ->
  setPopupType(0x15) bl 0x29e14 @0x387f8 SIN play (kc == -5 via
  `adds r3,#5; bne EXIT` @0x3874c-50; kc 0x35 via `blt 0x387f6`
  @0x38774 tras cmp #0x36).
- **forgeEquipCraftKey @0x38e5c** (push {r4,lr}): ASIMETRIA con
  crystal: kc 0x30/-0x10 -> changeInGameMenu(0x1c,0) @0x38f5a SIN
  setGamePlayStatus + 0x10ea3e = 4 + play(0x1c,0). kc -4/0x36 -> += 5,
  wrap cur-0x1e iff (s8)nv > 0x22 @0x38f1e-30; kc -3/0x34 -> -= 5,
  wrap cur+0x1e iff (s8)nv < 0 @0x38f08-3c; kc -2/0x38 -> += 1 y si
  (s8)nv > 0x22 -> cur = 0x22 (movs r3,#0x22 @0x38efc, NO cur viejo);
  kc -1/0x32 -> EXIT iff (s8)cur <= 0, si no cur-1 @0x38eda-e2; kc
  0x33 -> 0x10e98a = 0x16, 0x10e9d1 = 2, checkCraftCrystal bl 0x2834c
  @0x38ec8, cur = 0; kc -5/0x35 -> guards: (s8)cur > 0x21 EXIT
  @0x38f3e-40 y itemlist[(s8)cur] == 0 EXIT @0x38f46-4a, si no
  setPopupType(0x15) @0x38f4e + play(0x1b,0) @0x38f52/6a (a diferencia
  de crystal, aqui SI hay play).
- **forgeCrystalCraftTouch @0x3883c** (push {r4-r7,lr}; sub sp,#0x1c):
  getTouchEvent bl 0x22e24 @0x38840; old_cur guardado @0x3884e-50;
  readyTouchPress bl 0x22d60 @0x38852 (touch[0x10] != 0 -> EXIT sin
  rects). Rects closePointToRect bl 0x22fac (caja inclusiva, mismo
  truco de signo de la unidad 2), EN ORDEN, y el hit NO evalua los
  siguientes: tab (0xb4,0xf,0x3c,0x20) @0x38870 -> 0x10e98a = 0x16,
  0x10e9d1 = 3, checkCraftAlchemy @0x388a2, cursor = 0 (strb r7 con
  r7 = retorno de readyTouchPress = 0 @0x388a6); scroll- (10,0x10a,
  0x28,0x28) @0x38888 -> cur -= 6, wrap cur+0x2a iff (s8)nv < 0;
  scroll+ (0xd7,0x10a,0x28,0x28) @0x388ca -> cur += 6, wrap cur-0x2a
  iff (s8)nv > 0x2f (ble @0x388e2); 6 filas (0x14, 0x36+i*0x25,
  0xdc,0x21) i=0..5 @0x388fe -> hit: *(u8*)0x10ea3e = i (strb r6
  @0x3890e), cursor = i + (s8)old_cur / 6 * 6 (sxtb + blx __divsi3
  0x6e9b8 @0x38916, muls #6, division C trunca a cero) + play(0x1b,0)
  via 0x389a4; YES (0x136, *(int*)0x1ec18c - 0x41, 100, 0x23) @0x38952
  -> guard (s8)cur > 0x2f EXIT (ldrsb @0x3895e), si no setPopupType
  (0x15) @0x38966 + play(0x1b, r1 = [sp,#0xc] = ultimo resultado de
  fila = 0) @0x389a4; salir (*(int*)0x1ec190 - 0x28, 0, 0x28, 0x28)
  @0x38982 -> setGamePlayStatus(4) + changeInGameMenu(0x1c,0) +
  0x10ea3e = 4 + play(0x1b,0). Tab/scroll NO hacen play.
- **forgeEquipCraftTouch @0x38f90** (push {r4-r7,lr}; sub sp,#0x1c):
  igual estructura con tab (0x73,0xf,0x3c,0x20) @0x38fc4 -> e9d1 = 2
  + checkCraftCrystal @0x38ff6; scroll- wrap cur+0x1e; scroll+ techo
  (s8)nv > 0x23 (cmp #0x23, ble @0x39036-8) wrap cur-0x1e; filas
  iguales; YES guard (s8)cur > 0x21 @0x390b8 + itemlist[(s8)cur] == 0
  EXIT @0x390c0-4 (en el asm el slot 0x10e9a5 siempre es valido; en
  el port el guard `itemlist != NULL` es la sustitucion documentada);
  salir igual.
- **Port** (port/src/shop.c, seccion "forja: crystal/equip craft"): 4
  funciones con cita de direccion por linea; hooks nuevos `set_popup_
  type` (setPopupType @0x29e14, siempre 0x15) y `change_in_game_menu`
  (changeInGameMenu @0x2cbb0, siempre (0x1c,0)), NULL = solo registro;
  campos nuevos en Shop: g_10e98a, g_10e9d1, itemlist_10e9a5,
  area_1ec18c, area_1ec190 + contadores spt_*/cigm_*.
- **CLI**: `shop fckey|fekey [bkey= kc= a3d= a3e= e98a= e9d1= ...]` y
  `shop fctouch|fetouch [tx= ty= tst= a3d= a3e= e98a= e9d1= a18c=
  a190= [items=]]`. fckey cablea checkCraftAlchemy (rec=/gold=/
  types=/have=) y fekey checkCraftCrystal (ids=/cnt=/have=) solo si se
  pasan (imprime chk=); fekey/fetouch aceptan items= (lista u8 de
  0x10e9a5, 0x23 entradas). Salidas: e98a= e9d1= a3d= a3e= sps=
  status41= cigm= play= spt= [chk=] y rects= en touch.
- **Golden**: tests/shop_fckey_test.py (25 casos), shop_fekey_test.py
  (26), shop_fctouch_test.py (23), shop_fetouch_test.py (24) — espejos
  Python independientes que comparan estado completo + log de rects;
  VERDE tras corregir 1 bug del port detectado por el golden: techo
  del scroll+ de EquipCraftTouch era `<= 0x22` y el asm dice `cmp
  #0x23; ble` @0x39036-8 (corregido a `<= 0x23`).

## 15. Pendiente
1. RESUELTO (u12, sesion 2026-12-01, ALFA): firma real confirmada —
   `shopKey(void)`, `shopTouch(void)`, `handleShopPopup(int)`, `drawShop
   (void)`; sin callers internos en el .so (dispatch externo); evidencia en
   port/src/shop.h y SS2 de este contrato. El Shop* del port = bloque de
   globals (sustitucion documentada, convencion de casa).
2. Corroboracion cruzada BRAVO de las unidades 1-14 (canal #45/#49/
   #55/#57/#58/#59/#60/#61/#62/#63/#64).
3. Sistema de forja restante: RESUELTO u16 — drawForgeEquipCraft
   (§17; drawForgeCrystalCraft en u15, §16). Queda corroboracion
   BRAVO del lote u15/u16 (canal #76).
4. RESUELTO (verificacion 2026-12-01, ALFA, canal #77): el pendiente
   heredado de #72 "touch handler @ELF 0x2452c + cola touch" ya
   estaba cubierto por lanes anteriores — checkNextFieldMovePos
   @ELF 0x2452c = port/src/move.c:98 (con su dependencia
   checkPositionMove @ELF 0x2369c en move.c:70, contract_move.md) y
   "cola touch @0x34584" = loadEvent @ELF 0x24584 con lectores
   readDataByte @0x59a2c / readDataShort @0x59a50 = port/src/event.c:513
   + cursor de map.h (era el cargador de eventos, no una cola de
   touch). Nada nuevo que portear.

## 16. Port unidad 15 - drawForgeCrystalCraft @ELF 0x382ec..0x3871e
(Ghidra 0x482ec, sesion 2026-12-01, ALFA)

- **Estructura asm** (capstone, GOT base 0x79eb4 verificado: r4 =
  0x38308 + W@0x38644 = 0x38308 + 0x41bac):
  - Pila: memset(sp+0x48,0,0x20) blx 0x1ad10 @0x382f6; "Crystal" ->
    [sp,0x48] y "Alchemy" -> [sp,0x58] via W@0x38640/48/4c/50
    @0x38300-10 (memcpy 8 c/u con NUL).
  - cursor = (s8)*(u8*)0x10ea3d (ldrb + lsls/asrs @0x38316-1c);
    base = (u16)((s8)(cursor/6)*6) blx __divsi3 0x6e9b8 @0x38320
    (division C trunca a cero) [sp,0x30/0x38]; rem = (u16)(s8)
    (cursor%6) blx __aeabi_idivmod 0x6ea94 @0x38336 [sp,0x3c].
  - Cabecera: drawGameUIBox(0,0,w,h,0,2) bl 0x61670 @0x38358;
    widthbox(4,4,0x5a,0,0x11) bl 0x61964 @0x38368; SetColor(0x94a6c4)
    @0x3836e; SetFontType(2) bl 0x6c278 @0x38374; drawThickString
    ("KEY_STR_19" @0x76394,0x31,0xe,4) bl 0x61e82 @0x38382;
    SetFontType(1) @0x38388; widthbox(0x73,0x14,0x3c,0,0x10) @0x38398;
    SetColor(0x1d8ff) @0x3839e; GL_DrawString("Crystal",0x91,0x1f,4)
    bl 0x6c414 @0x383aa; widthbox(0xb4,0x14,0x3c,0,0x10) @0x383ba;
    SetColor(0x99b2da) @0x383c0; GL_DrawString("Alchemy",0xd2,0x1f,4)
    @0x383cc; SetColor(0x313958) @0x383de; FillBox(split+0xa,0x28,
    (w>>1)-0x14,h-0x41,0,2) bl 0x69370 @0x383f6.
  - 6 filas i=0..5, y=0x37+i*0x25: id = (s16)cr[(base+i)*7] - ldrh
    [cr + (s16)base*0xe + i*0xe] @0x38404-14 (muls 0xe x2); id = 0 si
    base+i > 0x2f (bgt @0x38460-4, tras los rects); SetColor(0x233145)
    + FillBox(0x14,y,0xdc,0x15,0,2) @0x3841a/2e; si (s16)i == (s16)rem
    -> SetColor(0x4263a6) + FillBox otra vez @0x38448/5c;
    DrawSubImage(0x18,y+2,0x12,0x12, sprtab[(s8)db[id*9+8]],
    (s8)db[id*9+3]*0x12,0,0,0) bl 0x69618 @0x3849e; SetColor(i==rem ?
    0xffc000 : 0x298ad9) @0x384aa-b0; si getCheckCraftCrystal((s16)
    (base+i)) bl 0x283a0 @0x384bc == 0 -> SetColor(0xaaaaaa) @0x384c6;
    strcpy(namebuf, namebase+id*0x2d) blx 0x1ad28 @0x384dc;
    GL_DrawString(namebuf,0x8c,y+3,1) @0x384ea.
  - Detalle si (s16)(base+rem) <= 0x2f @0x384fe-4 (cursor = base+rem):
    id2 = (s16)cr[(base+rem)*7] ldrsh @0x38506-0e; SetFontType(1)
    @0x38512; DrawImage(assets+0x8c, split+0x16,0x34,0,0) bl 0x6964a
    @0x3852e; DrawSubImage(split+0x19,0x36,0x12,0x12, sprtab[(s8)
    db[id2*9+8]], (s8)db[id2*9+3]*0x12,0,0,0) @0x3856c;
    GL_DrawString(namebase+id2*0x2d, split+0x37,0x37,0) @0x38582;
    SetColor(0xbbf9ff) @0x38588; SetFontType(1) @0x3858e;
    GL_DrawString(tstr79784+(s8)db[id2*9]*0x1d, split+0xd2,0x5a,2)
    @0x38598-aa; drawSimpleText(desc79300+(id2>0x283 ? id2-0x284 : 0)
    *0x99, split+0x1e,0x6e,0xb4,5,0,0xbdb6ce) bl 0x622ac @0x385ae-d6
    (7 args, color en [sp,#8]); DrawImage(assets+0xc0, split+0x78,
    h-0x3c,1,0) @0x385ee; SetColor(0x443419) @0x385f4;
    GL_DrawString("KEY_STR_2040" @0x7639f, split+0x78,h-0x30,4)
    @0x38606.
  - Puntos: page = cursor/6 blx __divsi3 @0x38612-16; grp = *(GOT
    0x792bc) @0x3861c; 8 iteraciones: DrawSubImage(0x62+i*0xa,0x11b,6,
    6, *(grp+0x10), (i==page)?0:6,0,0,1) bl 0x69618 @0x386e6 (y:
    W@0x386c8 = W@0x3871c = 0x11b, MISMO literal en ambas ramas);
    DrawImage(*(grp+0x98),0x1e,0x11e,4,1) bl 0x6964a @0x38704 (r2 =
    0x8f<<1); DrawImage(*(grp+0x9c),0xeb,0x11e,4,1) @0x38714.
- **Port** (port/src/shop.c, seccion u15): shop_draw_forge_crystal_
  craft con cita de direccion por linea. Helpers nuevos: fop() (log
  "op:args;" en forge_ops, sustitucion documentada del log de hooks de
  las unidades 8/9, mismo proposito golden), ds_str() (GL_DrawString
  con string arbitrario; inv_draw_string u2 siempre manda inv_namebuf),
  ds_simple_text() (drawSimpleText 7 args bl 0x622ac). Campos nuevos
  en Shop: tstr_79784 (stride 0x1d), desc_79300 (stride 0x99),
  forge_grp_792bc (int32 idx: +0x10->4, +0x98->0x26, +0x9c->0x27),
  draw_simple_text (hook, NULL = solo registro), dst_*/fds_* y
  forge_ops/forge_ops_cap/forge_ops_n.
- **Sustituciones documentadas** (port, no asm): guards NULL de cr/db/
  sprtab/namebuf/namebase/tstr/desc/grp/assets (en el asm los slots GOT
  siempre son validos); id/id2 = 0 si cr NULL.
- **BUG corregido por el golden**: el acceso a recetas estaba escrito
  `cr[base+i]` (elemento u16 k = byte k*2) pero el asm dice ldrh
  [cr + (s16)base*0xe + i*0xe] @0x38404-14 (muls r2,r7,r2 con r3=0xe)
  y ldrsh [cr + (base+rem)*0xe] @0x38506-e -> corregido a
  `cr[(base+i)*7]` / `cr[(base+rem)*7]`. El golden G13/G10 (rec plano
  0,1,2) detecto la discrepancia; verificado contra capstone antes de
  tocar el port.
- **CLI**: `shop fcdraw [a3d= w= h= split= rec= chk= db= dbat= spt=
  names= tstr= desc= a8c= ac0= g10= g98= g9c=]`. rec= u16 flat (7 por
  receta, stride 0xe); chk= u8 flat (GOT 0x79514); db= bytes flat (9
  por item) + dbat= idx:val disperso; names= strings stride 0x2d;
  tstr=/desc= stride 0x1d/0x99; a8c=/ac0= assets+0x8c/0xc0; g10=/g98=/
  g9c= grp+0x10/0x98/0x9c. Salida: ops= (log forge_ops: r:/d:/D: con
  strings) + contadores fds= dst= gsc= gfb= dgx= dgw= gsft= dts= gdi5=
  gsi9=.
- **Golden**: tests/shop_fcdraw_test.py, 21 casos, espejo Python
  independiente (division C trunca a cero, (u16)/(s16) exactos, ops
  completo + 10 contadores). Cubre: cabecera, base/rem splits (0, 4, 5,
  7, 0x2f), filas saltadas (0x30, 0x31, 0x7f), overlay rem, recolor
  0xaaaaaa por chk, detalle on/off, descidx 0x283 borde / 0x284-0x285
  rama, tstr por (s8)db[id2*9], dots page 0/2/5/6/8/21, split 0, w
  impar, h pequena, ids grandes (0x2ff). UB evitado: cursor negativo
  (a3d >= 0x80) deja (int16_t)(base+rem) <= 0x2f con indice cr fuera
  de tabla (OOB no determinista, igual que en el original); ids s16
  negativos indexarian db antes del inicio.

## 17. Port unidad 16 - drawForgeEquipCraft @ELF 0x389c8..0x38e46
(Ghidra 0x489c8, sesion 2026-12-01, ALFA)

- **Estructura asm** (capstone, GOT base 0x79eb4 verificado: r4 =
  0x389e4 + W@0x38d28 = 0x389e4 + 0x414d0): main 0x389c8..0x38d22
  (`b 0x38dc0` al tail compartido), locked-detail 0x38da8..0x38dbf
  embebido en la zona del literal pool, tail compartido 0x38dc0..0x38e46
  (dots + flechas + rama locked-detail via lr), pool 0x38d24..0x38dbf y
  0x38e48..0x38e5b.
- **Tabs y colores**: "Crystal" -> [sp,0x48] / "Alchemy" -> [sp,0x58]
  (W@0x38d24/2c y 0x38d30/34 @0x389d6-ec); widthbox(4,4,0x5a,0,0x11)
  @0x38a44; SetColor(0x94a6c4), FontType(2),
  drawThickString("KEY_STR_19" @0x76394,0x31,0xe,4) @0x38a5e;
  **colores SWAP vs u15**: Crystal -> SetColor(0x99b2da) +
  GL_DrawString("Crystal",0x91,0x1f,4) @0x38a86, Alchemy ->
  SetColor(0x1d8ff) + GL_DrawString("Alchemy",0xd2,0x1f,4) @0x38aa8;
  SetColor(0x313958) @0x38aba; FillBox(split+0xa,0x28,(w>>1)-0x14,
  h-0x41,0,2) bl 0x69370 @0x38ad4.
- **Recipes = 0x79618, NO 0x79610**: W@0x38d60 = 0xfffff764 ->
  0x79eb4 + (-0x89c) = 0x79618, la misma tabla que lee
  checkCraftAlchemy @0x284bc (verificado por u6 pool 0x28490); chk =
  getCheckCraftAlchemy @0x284bc lee 0x79614 (W@0x284c8 + 0x284c2);
  itemlist = *(GOT 0x794c0) (W@0x38d68 = 0xfffff60c).
- **cursor/base/rem**: cursor = (s8)**(GOT 0x796fc) @0x389f0-f8
  (doble indireccion, igual que u15; port lee g_10ea3d directo);
  base = (u16)((s8)(cursor/6)*6) blx 0x6e9b8 @0x389fc, muls 6
  @0x38a06 [sp,0x34/0x3c]; rem = (u16)(s8)(cursor%6) blx 0x6ea94
  @0x38a12 [sp,0x40].
- **Bucle de filas** (i = 0..5, y = 0x3a + i*0x25):
  - id = (s16)cr[(base+i)*7]: ldrh **incondicional** @0x38adc-f0 ANTES
    del gate (port solo carga in-bounds; valor sin usar tras gate,
    sustitucion documentada); fop "r:" (sustitucion port del log).
  - SetColor(0x233145); FillBox(0x14,y-3,0xdc,0x15,0,2) @0x38b0e;
    overlay rem -> SetColor(0x4263a6) + FillBox @0x38b24-3a.
  - Gate `base+i > 0x21` bgt @0x38b3e-42 (u15 usaba 0x2f).
  - **itemlist[base+i] == 0 -> fila bloqueada**: DrawImage(assets+0xcc,
    0x18,y-2,0,0) @0x38bd4 + SetColor(0xaaaaaa) @0x38bda; SIN
    subimagen, SIN color rem, SIN check (u15 siempre dibujaba
    subimagen).
  - **Fila abierta**: DrawSubImage(0x18,y-1,0x12,0x12,
    sprtab[(s8)db[id*9+8]], (s8)db[id*9+3]*0x12,0,0,0) @0x38b90;
    SetColor(i==rem ? 0xffc000 : 0x298ad9) @0x38b94-ba;
    getCheckCraftAlchemy((s16)(base+i)) bl 0x284bc @0x38bae == 0 ->
    SetColor(0xaaaaaa); nombre SIEMPRE: GL_DrawString(namebase +
    id*0x2d, 0x8c, y, 1) @0x38bec — **draw directo, SIN
    strcpy/namebuf** (difiere de u15).
- **Gate del detalle**: `(s8)cursor > 0x21` -> skip (cmp/ble
  @0x38c02-4) — u15 usaba (s16)(base+rem) <= 0x2f.
- **Detalle bloqueado** (itemlist[(s8)cursor]==0, ldr @0x38c0e):
  SetColor(**0xfff9d7**, W@0x38e48) @0x38daa; GL_DrawString(
  "KEY_STR_191" @0x763b7, split + (split>>1) [asrs #1 @0x38db6-b8],
  **(GOT 0x79214)** @0x38dba-be, 4) via tail @0x38dc2; SIN
  assets+0xc0 ni KEY_STR_2040. y = *(0x79214) = screen_b (misma
  indireccion que ccp_ybase del port, ver globals 0x1ec184).
- **Detalle normal**: id2 = (s16)cr[(s8)cursor*7] ldrsh @0x38c14-1e;
  FontType(1); DrawImage(assets+0x8c, split+0x16,0x34,0,0) @0x38c3c;
  DrawSubImage(split+0x19,0x36,0x12,0x12,...) @0x38c7a;
  GL_DrawString(namebase + id2*0x2d, split+0x37,0x37,0) @0x38c90;
  SetColor(0xbbf9ff); GL_DrawString(tstr + (s8)db[id2*9]*0x1d,
  split+0xd2,0x5a,2) @0x38cb8; **checkEquipItem((s8)db[id2*9]) bl
  0x63b3c @0x38cc2 — drawSimpleText SOLO si ret==0** @0x38cca
  (checkEquipItem @0x63b3c = 4 instrucciones: cmp r2,#0x10 + adcs
  r0,r0 -> ret = (type <= 0x10); port item_check_equip, item.c:16);
  **didx = id2 > 0x283 ? id2 - 0x684 : 0** (W@0x38d94 = 0xfffffd7c
  @0x38cd2-4; **u15 usaba -0x284**); drawSimpleText(desc + didx*0x99,
  split+0x1e,0x6e,0xb4,5,0,0xbdb6ce) bl 0x622ac @0x38cf4;
  DrawImage(assets+0xc0, split+0x78, h-0x3c, 1,0) @0x38d0c;
  SetColor(0x443419); GL_DrawString("KEY_STR_2040" @0x7639f,
  split+0x78, h-0x30, 4) via tail @0x38dc2.
- **Dots y flechas** (tail 0x38dc0..0x38e46): page = cursor/6 (ldrsb +
  blx __divsi3 DENTRO del bucle @0x38dca-d2, mismo valor por iteracion);
  **6 iteraciones** (cmp #6 @0x38e18; u15 tenia 8); DrawSubImage
  (0x6a+i*0xa, 0x11b, 6,6, *(grp+0x10), (i==page)?0:6, 0,0,1) bl
  0x69618 @0x38e12; DrawImage(*(grp+0x98), 0x1e, 0x11e, 4,1) @0x38e30;
  DrawImage(*(grp+0x9c), 0xeb, 0x11e, 4,1) @0x38e40; grp = *(GOT
  0x792bc) @0x38dd6-8.
- **Globales nuevas/resueltas** (globals.md): 0x79614 (chk u8[0x22]),
  0x79618 (recipes u16 stride 0xe), 0x794c0 (+u16), 0x79214 (+u16 y
  detalle bloqueado), 0x792d4 (+0x8c/0xc0/0xcc), 0x792bc (+u16).
- **Port**: `shop_draw_forge_equip_craft(Shop *s)` en port/src/shop.c
  (tras u15), con cr = s->al_recipes (u16, stride 7), itemlist =
  s->itemlist_10e9a5, chk via shop_get_check_craft_alchemy, gate
  checkEquipItem via item_check_equip; logging forge_ops ("r:" por
  fila) + hooks (ds_ui_box_h, ds_ui_width_h, ds_font_h, ds_thick_h,
  inv_set_color, inv_fill_box, ccp_gdi5_h, ccp_gsi9_h, ds_str,
  ds_simple_text). Sustituciones documentadas: guards NULL de slots
  GOT (en el asm siempre validos); cursor leido de g_10ea3d directo
  (doble indireccion 0x796fc); id incondicional solo in-bounds; yb
  desde s->ccp_ybase (= *(0x79214)).
- **CLI**: `shop fedraw [a3d= w= h= split= yb= rec= chk= il= db= dbat=
  spt= names= tstr= desc= a8c= ac0= acc= g10= g98= g9c=]`. rec= u16
  flat (7 por receta x 0x22); chk= u8[0x22]; il= u8[0x23]
  (itemlist); db= bytes flat (9 por item) + dbat= idx:val; names=
  stride 0x2d; tstr=/desc= stride 0x1d/0x99; a8c=/ac0=/acc= assets
  +0x8c/+0xc0/+0xcc; yb= *(0x79214). Salida: ops= + contadores
  fds= dst= gsc= gfb= dgx= dgw= gsft= dts= gdi5= gsi9=.
- **Golden**: tests/shop_fedraw_test.py, 21 casos, espejo Python
  independiente. Cubre: todo bloqueado, todo abierto, il mixto,
  splits base/rem, cursor 0x21 borde (detalle on) / 0x22 (off),
  cursor 0x7f (solo dots), tstr, checkEquipItem borde 0x10/0x11,
  descidx 0x684/0x685/0x687 (didx 0/1/3) y 0x283 borde, split 0 +
  yb, w impar/h pequena, names stride 0x2d, paginas de dots 0..21,
  detalle bloqueado con cursor abierto, filas bloqueadas con cursor
  abierto. UB evitado (igual que en el original): cursor negativo
  (a3d >= 0x80) pasa el gate (s8) <= 0x21 con itemlist[cursor] OOB;
  id2 en (0x283, 0x684) -> didx negativo (lee antes de desc); ids
  s16 negativos indexan db antes del inicio.

## 18. Port unidad 17 - getMeltingResultRate @ELF 0x65bf8..0x65cd5 +
getMeltingResutItemId @ELF 0x65d04..0x65d23 (Ghidra 0x75bf8/0x75d04;
sesion 2026-12-02, ALFA, lane A1 FORJA)

- **getMeltingResultRate**: param (r0) = id del ingrediente; el 2o arg
  del caller (r1, usado por drawForgeMelting) NO se usa en el asm
  (pdc lo lista como param_2 fantasma). id2 = (s16)items_123b4a
  [(s8)*(u8*)0x10e9d0 * 0x6a] (ldrb+s8+muls 0x6a @0x65c08-10, ldrsh
  @0x65c12; items via GOT 0x792e8, slot via GOT 0x79760 -> 0x10e9d0).
  u4 = (u8)itemdb[id2*9] @0x65c22. switch u32 de (param - 0x30a)
  (W@0x65ce0 = -778 @0x65c16; cmp #5 bhi default @0x65c24-6; tabla
  uqi inline @0x65c2c = 03 0c 40 1a 23 34 via __gnu_thumb1_case_uqi
  bl 0x6e990 @0x65c28): case 0 @0x65c32 base 3, u4>0xd -> default,
  si no (u16)(s8)tbl0[u4] (tbl0 @0x77a2e = 0,0,20,20,20,20,30,30,30,
  3,3,30,10,10); case 1 @0x65c44 u4>0xd -> base 3 @0x65c90, si no
  0x19 salvo (1<<u4)&0x67c (W@0x65cec), luego 0xa salvo
  (1<<u4)&0x3803 (W@0x65cf0), luego 3; case 2 @0x65cac base 0xf;
  case 3 @0x65c60 base 3, u4>0x10 -> default, si no (u16)(s8)tbl3[u4]
  (tbl3 @0x77a3a = 10,10,10,10,5,5,5,5,5,5,5,25,25,5,5,5,5); case 4
  @0x65c72 u4<0x11: 0xf salvo (1<<u4)&0x1c180 (W@0x65cf8), 5 salvo
  (1<<u4)&0x3e7f (W@0x65cfc), si no 3; u4>=0x11 -> 3; case 5 @0x65c94
  base 3, u4>0x10 -> default, si no (u16)(s8)tbl5[u4] (tbl5 @0x77a4b
  = 5,15,15,15,5,5,5,5,5,5,5,15,15,5,5,5,5). Cola comun @0x65cae:
  (s16)((s8)itemdb[id2*9+2]*2 + (s8)itemdb[id2*9+1]*10 + base) con
  clamp > 100 -> 100 (cmp #0x64 ble @0x65cca-ce).
- **getMeltingResutItemId** ("Resut" [sic], simbolo original): idx =
  (u16)(id - 0x30a) (W@0x65d24 = -778 @0x65d06; u16 @0x65d08-a);
  idx < 6 -> (s16)tbl[idx] (ldrh @0x65d18; tbl @0x77a60 =
  0x2c2..0x2c7); idx >= 6 -> -1 (W@0x65d2c = 0xffff).
- **Port** (port/src/shop.c, seccion u17): shop_get_melting_result_
  rate(s, id) + shop_get_melting_result_item_id(id); campo nuevo
  g_10e9d0 en Shop (slot de melting; byte 0 del bloque del menu
  in-game, ya documentado en globals.md fila 0x10e9d0). Reusa
  shop_item_at (ldrsh de items con (s8)slot) e inv_itemdb.
- **Sustituciones documentadas**: guards NULL de items_123b4a/
  inv_itemdb (slots GOT siempre validos en el asm) y id2 < 0 (OOB de
  itemdb no determinista) -> return 0.
- **CLI**: `shop melrate id= slot= [items= db=]` (items u16 flat de 4
  entradas stride 0x6a; db bytes flat 9/item). Salida: rate= iid=.
- **Golden**: tests/shop_melrate_test.py, 27 casos, espejo Python
  independiente (switch u32 con wrap, masks, tablas, (s8)/(s16)
  exactos, clamp 100, iid bordes). UB evitado: slot >= 0x80 e id2 >= 6
  (OOB no determinista, igual que en el original).

## 19. Port unidad 18 - forgeEnchantKey @ELF 0x37d68..0x37ef6 +
forgeEnchantTouch @ELF 0x37f40..0x380ea (Ghidra 0x47d68/0x47f40)

- **forgeEnchantKey** (push {r4-r7,lr}; sub sp,#0x14). Gate *(u8*)
  0x1066f8 == 0 -> EXIT @0x37d74-7a. kc = *(int*)0x1066f4 @0x37d80.
  Dispatch (adds/beq + cmp/beq, verificado en desasm capstone):
  - -1/0x32 @0x37db4/0x37d9a-c: *(u8*)0x10ea3d = 0 (via 0x37e1c ->
    movs r2,#0; strb @0x37dca).
  - -2/0x38 @0x37db8: guard *(u8*)0x10e9d0 > 0x7f -> EXIT @0x37dbc-c2;
    si no *(u8*)0x10ea3d = 1 (strb r2=1 @0x37dc6-ca).
  - -5/0x35 @0x37dce: r4 = (s8)*(u8*)0x10ea3d (ldrsb @0x37dd4).
    r4 != 1 -> getItemList(0xe) bl 0x643b4 @0x37e38 + setPopupType
    (0x13) bl 0x29e14 @0x37e3e. r4 == 1: canISave() bl 0x34614
    @0x37dda; 0 -> setPopupInfo(0,-1,0x7637a "KEY_STR_1991",0xf03300,
    -1,r4) bl 0x2b334 @0x37e30 ([sp]=-1, [sp,4]=r4). Guard *(u8*)
    0x10e9d0 > 0x7f -> EXIT @0x37de6-ec. Guard (s8)(*(u8*)(*(int*)
    0x11cc42 + 0xc)) > 0xe (ldrb +0xc @0x37df2; sxtb @0x37df4-6) ->
    setPopupInfo(0,-1,0x76355 (texto coreano en el binario),0xf03300,
    -1,r4) @0x37dfc-e2a (r2 = 0x37e06 + W@0x37f10 0x3e54f = 0x76355).
    Si no: setPopupType(0x14) bl 0x29e14 @0x37e0e + *(u16*)0x10ea54 =
    0x84 (strh @0x37e14-18) + *(u8*)0x106754 = 0 (via 0x37e1a: slot
    0x79838 -> 0x106754; strb @0x37dca).
  - 0x30/-0x10 @0x37e44: confirm comun (abajo).
  - play comun: play(0x1c, 0) bl 0x58a20 @0x37ef0.
- **forgeEnchantTouch** (push {r4-r7,lr}; sub sp,#0x14). touch =
  getTouchEvent() bl 0x22e24 @0x37f44; readyTouchPress bl 0x22d60
  @0x37f4e != 0 -> EXIT sin rects. Rects closePointToRect bl 0x22fac
  (INCLUSIVA; tx=[r4], ty=[r4,#4]; ldm r4!,{r0,r1} lee tx/ty
  @0x38014):
  - Rect1 @0x37f7c: (tx, ty, *(int*)*(0x79210) - 0x62, *(int*)*
    (0x79214) - 0xe, 0xc4, 0x25) (0x79210 -> 0x1ec188 = ds_split;
    0x79214 -> 0x1ec184 = ccp_ybase; DOBLE indireccion). Hit ->
    getItemList(0xe) @0x37f86 + setPopupType(0x13) @0x37f8c.
  - Rect2 @0x37faa: (tx, ty, *(int*)*(0x79210) + 0x51, *(int*)*
    (0x79214) - 0x46, 0x8c, 0x1e). Hit -> canISave() @0x37fb2; 0 ->
    setPopupInfo(0,-1,0x7637a,0xf03300,-1,1) (r3 = W@0x38110 =
    0xf03300 @0x3800a-c). Guard 0x10e9d0 > 0x7f -> EXIT @0x37fbc-c4.
    Guard (s8)item[0xc] > 0xe -> setPopupInfo(0,-1,0x76387
    "KEY_STR_1990",0xf03300,-1,1) (r2 = 0x37fe0 + W@0x38100). Si no:
    setPopupType(0x14) @0x37fe8 + *(u16*)0x10ea54 = 0x84 @0x37ff2 +
    *(u8*)0x106754 = 0 (strb r7=0; r7 = ret-0 de Rect1) @0x37ff8.
  - Rect3 @0x38030: (tx, ty, *(int*)*(0x791f8) - 0x24, *(int*)*
    (0x79214) - (*(int*)*(0x79200) >> 1) + 4, 0x1f, 0x1f) (0x791f8 ->
    0x1ec190 = area_1ec190; 0x79200 -> 0x1ec18c = area_1ec18c; asrs #1
    @0x38024). Miss -> EXIT sin play. Hit -> confirm comun.
- **Confirm comun** (@0x37e44..0x37ef2 key / @0x38038..0x380e6 touch):
  state = (s8)*(u8*)0x10ea40 (ldrb+sxtb @0x37e48-4c).
  - state==1 @0x37e52: slot = (s8)*(u8*)0x10ea92 (ldrsb @0x37e5c);
    dest = 0x11e872 + slot*0x6a (muls @0x37e60; adds @0x37e66);
    setItem(dest, (s16)item[0], (s8)item[0x12]) bl 0x64230 @0x37e74
    (item = *(int*)0x11cc42; ldrsh [r4,#0] + ldrsb [r4,#0x12]);
    memcpy(dest, 0x11cc42, 0x6a) blx 0x1ad04 @0x37e88 (dest
    recomputado igual @0x37e7e-84); changeInGameMenu(state, state) bl
    0x2cbb0 @0x37e90 (adds r1,r6; adds r0,r6); *(u8*)0x10ea3e =
    *(u8*)0x10ea92 (ldrb/strb @0x37e9a-c).
  - state==2 @0x37ea4: idx = searchEmptyIdx(*(int*)0x123b4a, (s8)*(u8*)
    0x123b48) bl 0x627ae @0x37eb2 (ldrsb [r3,0]); dest = 0x123b4a +
    idx*0x6a (muls @0x37eba; adds @0x37ebe); setItem @0x37ecc; memcpy
    @0x37ed6; (*(u8*)0x123b49)++ (ldrb/adds #1/strb @0x37ee2-6);
    changeInGameMenu(2, 1) bl 0x2cbb0 @0x37ee8.
  - state otro: sin Item/memcpy; play comun en TODOS los casos.
- **searchEmptyIdx @0x627ae resuelto para el harness** (no porteado,
  es del subsistema inventario): r3 = 0; loop mientras (s8)r3 < (s8)
  flag: r2 = (s16)*(base + (u8)r3*0x6a) (ldrsh @0x627bc); id < 0 (cmp
  #0; blt @0x627be-c0) -> return (s8)r3; si no r3 = (u8)(r3+1)
  @0x627c2-6. Agotado -> 0xff (movs @0x627d0; (s8) @0x627d4-6 = -1).
- **Port** (port/src/shop.c, seccion u18): shop_forge_enchant_key(s) +
  shop_forge_enchant_touch(s) + helpers forge_popup_info (setPopupInfo
  (0,-1,msg,0xf03300,-1,e)), forge_set_item, forge_search_empty_idx,
  forge_get_item_list, forge_can_i_save, forge_enchant_confirm.
  Campos nuevos en Shop: g_10ea40, g_10ea92, g_10ea54 (u16),
  g_106754, forge_item_11cc42 (struct 0x6a), equip_inv_11e872;
  hooks nuevos: set_item (bl 0x64230), search_empty_idx (bl 0x627ae),
  get_item_list (bl 0x643b4), can_i_save (bl 0x34614), todos NULL =
  solo registro + contadores. Reusa forge_set_popup_type,
  forge_change_in_game_menu, do_play, shop_touch_in_box
  (closePointToRect 1:1), ds_split/ccp_ybase/ds_w/ds_h, ds_cnt_p0
  (0x123b49), items_123b4a, g_123b48.
- **Sustituciones documentadas**: guards NULL de forge_item_11cc42 y
  equip_inv_11e872/items_123b4a (slots GOT siempre validos en el asm;
  con item NULL setItem registra id/color 0 y memcpy se omite);
  ds_split/ccp_ybase/ds_w/ds_h NULL -> 0 (ya usados en u15/u16).
- **CLI**: `shop enckey` (bkey= kc= a3d= a3e= e9d0= a40= a92= b48=
  cis= item= equip= inv=; handlers enc_sit_h/enc_sei_h/enc_gil_h/
  enc_cis_h; enc_sei_h implementa searchEmptyIdx 1:1 del asm) y
  `shop enctouch` (mismo estado + tx= ty= tst= split= ybase= a190=
  a18c=; rects= en salida). Salidas: estado completo + gil/sit/sei/
  cis/spif + eq=/iv= (ids u16) + b49=.
- **Golden**: tests/shop_enckey_test.py (28 casos) y
  tests/shop_enctouch_test.py (18 casos), espejos Python
  independientes (dispatch completo de kc, guards, popups con addrs
  de msg 0x7637a/0x76355/0x76387, rects con bordes inclusivos, estado
  1/2 con dest = e{slot*0x6a}/i{idx*0x6a}, b49, play comun).

## 20. Port unidad 19 - forgeMeltingKey @ELF 0x39130..0x391de +
forgeMeltingTouch @ELF 0x391fc..0x392ca (Ghidra 0x49130/0x491fc)

**Port**: `shop_forge_melting_key` / `shop_forge_melting_touch`
(port/src/shop.c, declaracion con evidencia en port/src/shop.h). Son
los handlers de tecla/touch de la seccion FUNDIR de la forja; mas
simples que sus homologos de enchant (u18): SIN canISave, SIN
setPopupInfo, SIN check de item[0xc] y SIN confirm de estado
0x10ea40.

**Evidencia asm (capstone, ELF addrs; GOT base 0x79eb4)**:

- forgeMeltingKey: push {r4, lr} @0x39130; r4 = GOT base via
  ldr [pc,#0xac] @0x39132 + add r4,pc @0x39136 (W@0x391e0 = 0x40d7a;
  0x3913a + 0x40d7a = 0x79eb4). Pool 0x391e0..0x391fc RESUELTO:
  0x79254 -> 0x1066f8 (bkey), 0x79258 -> 0x1066f4 (keycode),
  0x796fc -> 0x10ea3d, 0x79760 -> 0x10e9d0, 0x79734 -> 0x10ea54,
  0x79838 -> 0x106754. Gate *(u8*)bkey == 0 -> EXIT (ldrb @0x3913a;
  beq @0x3913e). kc = *(int*)keycode (ldr [r3] @0x39144):
  - -1/0x32 (adds r2,#1 beq @0x39146-8; cmp #0x32 beq @0x3915c-e):
    b 0x391b0: movs r2,#0; strb @0x391b4 -> *(u8*)0x10ea3d = 0.
  - -2/0x38 (adds #2 beq @0x39152-4; cmp #0x38 beq @0x3916c-e):
    guard *(u8*)0x10e9d0 > 0x7f (ldrb @0x3917a; bhi @0x3917e) -> EXIT;
    si no movs r2,#1 @0x39182 + strb via 0x391b4 -> *(u8*)0x10ea3d = 1.
  - -5/0x35 (adds #5 beq @0x3914e-50; cmp #0x35 beq @0x39168-a):
    r3 = (s8)*(u8*)0x10ea3d (ldrb @0x3918c + lsls #0x18/asrs #0x18
    @0x3918e-90); cmp #1; bne 0x391b8:
    + != 1: getItemList(0xd) (movs r0,#0xd @0x391b8; bl 0x643b4
      @0x391ba) + setPopupType(0x13) (movs r0,#0x13 @0x391be; bl
      0x29e14 @0x391c0).
    + == 1: guard *(u8*)0x10e9d0 > 0x7f (ldrb @0x3919a; bhi @0x3919e)
      -> EXIT; si no setPopupType(0x14) (movs r0,#0x14 @0x391a0; bl
      0x29e14 @0x391a2) + *(u16*)0x10ea54 = 0x8a (movs r2,#0x8a; strh
      @0x391a8-ac; slot 0x79734) + *(u8*)0x106754 = 0 (via 0x391b0:
      slot 0x79838; movs r2,#0; strb @0x391b4).
  - 0x30/-0x10 (cmp #0x30 beq @0x39162-6; adds r3,#0x10 bne EXIT
    @0x39156-8): setGamePlayStatus(4) (movs r0,#4 @0x391c6; bl 0x22850
    @0x391c8) + changeInGameMenu(2, 1) (movs r0,#2; movs r1,#1
    @0x391cc-e; bl 0x2cbb0 @0x391d0) + play(0x1c, 0) (movs r0,#0x1c;
    movs r1,#0 @0x391d4-6; bl 0x58a20 @0x391d8). SIN confirm (el
    homologo enchant tenia el manejo state 1/2 con setItem/memcpy/
    searchEmptyIdx; aqui NO hay nada de eso).
  - EXIT @0x391dc: pop {r4, pc}.

- forgeMeltingTouch: push {r4-r7, lr}; sub sp,#0x14 @0x391fc-fe; r5 =
  GOT base via ldr [pc,#0xc4] @0x39204 + add r5,pc @0x39208 (W@0x392cc
  = 0x40ca8; 0x3920c + 0x40ca8 = 0x79eb4). Pool 0x392cc..0x392e8
  RESUELTO: 0x79210 -> 0x1ec188 (ds_split), 0x79214 -> 0x1ec184
  (ccp_ybase), 0x79760 -> 0x10e9d0, 0x79734 -> 0x10ea54, 0x79838 ->
  0x106754, 0x791f8 -> 0x1ec190 (ds_w), 0x79200 -> 0x1ec18c (ds_h).
  touch = getTouchEvent() bl 0x22e24 @0x39200 (tx = [r4] @0x39214,
  ty = [r4,#4] @0x39216); readyTouchPress bl 0x22d60 @0x3920a != 0 ->
  EXIT @0x39210 sin rects. Rects closePointToRect bl 0x22fac
  (INCLUSIVA):
  - Rect1 @0x39232: (tx, ty, *(int*)*(0x79210) - 0x6e (subs @0x39220),
    *(int*)*(0x79214) - 0xa (subs @0x39224; str [sp,#0xc] @0x39226),
    0xdc ([sp] @0x39228-a), 0x25 ([sp,4] @0x3922c-e)). Resultado str
    [sp,#0xc] @0x39236 (se reusa en Rect2). Hit -> getItemList(0xd)
    (movs r0,#0xd @0x3923c; bl 0x643b4 @0x3923e) + setPopupType(0x13)
    (movs r0,#0x13 @0x39242; bl 0x29e14 @0x39244).
  - Rect2 @0x3925e: (tx, ty, *(int*)*(0x79210) - 0x44 (subs @0x39254),
    *(int*)*(0x79214) + 0x46 (adds @0x39258), 0x88 ([sp] @0x39256),
    0x15 ([sp,4] @0x3925a-c)). Hit -> guard *(u8*)0x10e9d0 > 0x7f
    (ldrb @0x3926a; bhi @0x3926e) -> EXIT; si no setPopupType(0x14)
    @0x39272 + *(u16*)0x10ea54 = 0x8a (movs r2,#0x8a @0x39278; strh
    @0x3927a-e) + *(u8*)0x106754 = (u8)ret_Rect1 (movs r2,#0xc; ldrb
    r1,[r2,r1] con r1=sp -> ldrb [sp,#0xc] @0x39282-4; strb @0x39288;
    = 0 en este camino porque Rect1 hit habria salido antes).
  - Rect3 @0x392aa: (tx, ty (ldm r4!,{r0,r1} @0x3928e), *(int*)*
    (0x791f8) - 0x24 (ldr @0x39294; subs @0x39298), *(int*)*(0x79214) -
    (*(int*)*(0x79200) >> 1) + 4 (ldr r4,[r6] @0x39290; asrs #1
    @0x3929e; subs @0x392a0; adds #4 @0x392a2), 0x1f, 0x1f ([sp]=[sp,4]
    @0x392a4-a8)). Miss -> EXIT @0x392b0 SIN play. Hit ->
    setGamePlayStatus(4) (movs r0,#4 @0x392b2; bl 0x22850 @0x392b4) +
    changeInGameMenu(2, 1) (movs r0,#2; movs r1,#1 @0x392b8-a; bl
    0x2cbb0 @0x392bc) + play(0x1c, r7) (movs r0,#0x1c @0x392c0; adds
    r1,r7,#0 @0x392c2; bl 0x58a20 @0x392c4; r7 = ret-0 de Rect2 = 0 en
    este camino).

- Diferencias vs forgeEnchantKey/Touch (u18): getItemList(0xd) en vez
  de 0xe, strh 0x8a en vez de 0x84, sin canISave/setPopupInfo/check
  item[0xc]/confirm de 0x10ea40, rects distintos (R1 -0x6e/-0xa
  0xdc x 0x25; R2 -0x44/+0x46 0x88 x 0x15) y kc 0x30/-0x10 directo a
  setGamePlayStatus(4) + changeInGameMenu(2, 1).

**Hooks**: get_item_list (bl 0x643b4) es el unico hook llamado por
estas dos funciones; NULL = solo registro + contadores. Reusa
forge_set_popup_type, forge_change_in_game_menu, do_play,
shop_touch_in_box (closePointToRect 1:1), ds_split/ccp_ybase/ds_w/
ds_h. Sin globals nuevas (todas existian desde u13-u18).

**Sustituciones documentadas**: ds_split/ccp_ybase/ds_w/ds_h NULL ->
0 (slots GOT siempre validos en el asm); touch_1066d0 NULL -> return
(slot siempre valido en asm).

**CLI**: `shop mkey` (bkey= kc= a3d= e9d0=) y `shop mtouch` (tx= ty=
tst= split= ybase= a190= a18c= e9d0= a3d=). Salidas: a3d/e9d0,
e954/g754, sps/status41, cigm, play, spt, gil (+ rects= en mtouch).

**Golden**: tests/shop_mkey_test.py (18 casos) y
tests/shop_mtouch_test.py (18 casos), espejos Python independientes
(gate bkey, dispatch completo de kc con los 8 codigos, guards e9d0,
popups 0x13/0x14, strh 0x8a, rects con bordes inclusivos, shift
aritmetico de ds_h, play comun 0x1c/0).

## 21. Port unidad 20 - forgeSokettingKey @ELF 0x38138..0x381de +
forgeSokettingTouch @ELF 0x381fc..0x382ca (Ghidra 0x48138/0x481fc)

**Port**: `shop_forge_soketting_key` / `shop_forge_soketting_touch`
(port/src/shop.c, declaracion con evidencia en port/src/shop.h).
Handlers de tecla/touch de la seccion SOKETTING de la forja;
estructuralmente identicos a melting (u19) con diferencias puntuales
(binario gana, verificado con desensamblado capstone fresco).

**Evidencia asm (capstone, ELF addrs; GOT base 0x79eb4)**:

- forgeSokettingKey: push {r4, lr} @0x38138; r4 = GOT base via
  ldr [pc,#0xa4] @0x3813a + add r4,pc @0x3813e (W@0x381e0 = 0x41d72;
  0x38142 + 0x41d72 = 0x79eb4). Pool 0x381e0..0x381f8 RESUELTO: slots
  IDENTICOS a melting key (0x79254 -> 0x1066f8 bkey, 0x79258 ->
  0x1066f4 keycode, 0x796fc -> 0x10ea3d, 0x79760 -> 0x10e9d0,
  0x79734 -> 0x10ea54, 0x79838 -> 0x106754). Mismo gate (ldrb @0x38142;
  beq @0x38146), mismo kc = *(int*)keycode @0x3814c y mismo dispatch:
  - -1/0x32 -> *(u8*)0x10ea3d = 0 (b 0x381b8: movs r2,#0; strb
    @0x381bc).
  - -2/0x38 -> guard 0x10e9d0 > 0x7f (bhi @0x38186) + *(u8*)0x10ea3d = 1
    (movs r2,#1 @0x3818a).
  - -5/0x35 -> (s8)0x10ea3d (lsls/asrs @0x38196-8); == 1: guard e9d0
    (bhi @0x381a6) + setPopupType(0x14) @0x381aa + *(u16*)0x10ea54 =
    0x83 (movs r2,#0x83 @0x381b0; strh @0x381b2-4) + *(u8*)0x106754 = 0
    (via 0x381b8: strb @0x381bc); != 1: getItemList(0xa) (movs r0,#0xa
    @0x381c0; bl 0x643b4 @0x381c2) + setPopupType(0x13) @0x381c8.
  - 0x30/-0x10 @0x381ce: SIN setGamePlayStatus (diferencia vs melting
    @0x391c6-8, verificado): directo changeInGameMenu(2, 1) (movs
    r0,#2; movs r1,#1 @0x381ce-d0; bl 0x2cbb0 @0x381d2) + play(0x1c, 0)
    (movs r0,#0x1c; movs r1,#0 @0x381d6-8; bl 0x58a20 @0x381da).
  - EXIT @0x381de: pop {r4, pc}.

- forgeSokettingTouch: push {r4-r7, lr}; sub sp,#0x14 @0x381fc-fe;
  r5 = GOT base (W@0x382cc; 0x3820c + W = 0x79eb4). Pool
  0x382cc..0x382e8 RESUELTO: slots IDENTICOS a melting touch (0x79210
  -> 0x1ec188 ds_split, 0x79214 -> 0x1ec184 ccp_ybase, 0x79760 ->
  0x10e9d0, 0x79734 -> 0x10ea54, 0x79838 -> 0x106754, 0x791f8 ->
  0x1ec190 ds_w, 0x79200 -> 0x1ec18c ds_h). Misma estructura (touch =
  getTouchEvent bl 0x22e24 @0x38200; readyTouchPress bl 0x22d60
  @0x3820a != 0 -> EXIT sin rects; 3 rects closePointToRect bl 0x22fac
  INCLUSIVA; res1 str [sp,#0xc] @0x38236 reusado en Rect2):
  - Rect1 @0x38232: (tx, ty, *(int*)*(0x79210) - 0x6e (subs @0x38220),
    *(int*)*(0x79214) - 0xc (subs @0x38224), 0xdc, 0x25). Hit ->
    getItemList(0xa) (movs r0,#0xa @0x3823c; bl 0x643b4 @0x3823e) +
    setPopupType(0x13) @0x38244.
  - Rect2 @0x3825e: (tx, ty, *(int*)*(0x79210) - 0x48 (subs @0x38254),
    *(int*)*(0x79214) + 0x46 (adds @0x38258), 0x91 (movs r7,#0x91
    @0x3824e; str [sp] @0x38256), 0x15). Hit -> guard e9d0 (bhi
    @0x3826e) + setPopupType(0x14) @0x38272 + *(u16*)0x10ea54 = 0x83
    (movs r2,#0x83 @0x38278; strh @0x3827a-e) + *(u8*)0x106754 =
    (u8)ret_Rect1 (ldrb [sp,#0xc] @0x38284; strb @0x38288; = 0 en este
    camino).
  - Rect3 @0x382aa: IDENTICO a melting ((tx, ty (ldm r4!,{r0,r1}
    @0x3828e), *(int*)*(0x791f8) - 0x24, *(int*)*(0x79214) -
    (*(int*)*(0x79200) >> 1) + 4 (asrs #1 @0x3829e), 0x1f, 0x1f)).
    Miss -> EXIT @0x382b0 SIN play. Hit -> setGamePlayStatus(4)
    @0x382b4 + changeInGameMenu(2, 1) @0x382bc + play(0x1c, r7=0)
    @0x382c4.

- Diferencias vs forgeMeltingKey/Touch (u19): getItemList(0xa) en vez
  de 0xd, strh 0x83 en vez de 0x8a, Rect1 y = -0xc (vs -0xa), Rect2 x
  = -0x48 w = 0x91 (vs -0x44 w = 0x88), kc 0x30/-0x10 SIN
  setGamePlayStatus en la Key (el touch SI lo tiene). Sin globals
  nuevas, sin hooks nuevos.

**Hooks**: get_item_list (bl 0x643b4), unico hook llamado. Reusa
forge_set_popup_type, forge_change_in_game_menu, do_play,
shop_touch_in_box, set_game_play_status, ds_split/ccp_ybase/ds_w/ds_h.

**Sustituciones documentadas**: mismas que u19 (ds_* NULL -> 0;
touch_1066d0 NULL -> return; hooks NULL = solo registro).

**CLI**: `shop skey` (bkey= kc= a3d= e9d0=) y `shop stouch` (tx= ty=
tst= split= ybase= a190= a18c= e9d0= a3d=), mismas salidas que
mkey/mtouch.

**Golden**: tests/shop_skey_test.py (18 casos) y
tests/shop_stouch_test.py (18 casos), espejos Python independientes
(dispatch completo, guards, popups, strh 0x83, gil 0xa, rects con
bordes inclusivos, kc 0x30 con sps=0 en skey).

## 22. Port unidad 21 - drawForgeMelting @ELF 0x411b8..0x4149e +
    drawDarkBackground @ELF 0x401b4..0x4024a (Ghidra 0x511b8 / 0x501b4)

**Funciones**: `shop_draw_forge_melting(Shop *s)` (port/src/shop.c) y
`shop_forge_draw_dark_background(Shop *s)` (PUBLICA en shop.h: u22
soketting / u23 inchant la reutilizan; drawForgeSoketting @0x51a2c la
llama igual que drawForgeMelting).

### 22.1 drawDarkBackground @0x501b4 (ELF 0x401b4)

push {r3-r7, lr}; sub sp. Pool 0x4023c..0x40250 RESUELTO. Tres caminos:

- isPad() (bl 0x7c090 via GOT) != 0: GRP_SetScale(3) (movs r0,#3; bl
  0x79230) @0x40202-e + GRP_DrawImageEX(img, split, ybase, 4, 0, 1)
  (r3=4; [sp]=0; [sp,4]=1; bl 0x79736) @0x40214-2c. img =
  *(forge_grp_792bc[0x31]) (+0xc4, ldr r3,[slot 0x792bc]; ldr r0,[r3]
  @0x401d6; adds #0xc4 @0x401dc).
- getDeviceType() (bl 0x7c0b0) == 2: GRP_SetAlpha(0x7d) (bl 0x79230
  @0x40238) + GRP_SetColor(0) (bl 0x7923a) + GRP_FillBox(0, 0, *ds_w,
  *ds_h, 0, 0) (bl 0x79244 @0x40260) - oscurecido por color plano.
- resto: GRP_DrawImageFull(img, split, ybase, 4, 1) (bl 0x7924a
  @0x40242-8).

Nota rama isPad: [sp]=0 Y [sp,4]=1 antes del DrawImageEX (verificado
asm fresco; el resumen de sesion previa decia solo [sp]=0, error
corregido).

### 22.2 drawForgeMelting @0x511b8 (ELF 0x411b8)

r4 = ancla GOT 0x79eb4 (W@0x414a8); r7 = split = *(int*)*(GOT 0x79210
-> 0x1ec188); r5 = ybase = *(int*)*(GOT 0x79214 -> 0x1ec184) (W
@0x411bc-d0). Secuencia (cada linea citada en port/src/shop.c):

1. bl drawDarkBackground 0x401b4 @0x411d4.
2. drawGameUIBox(split-0x8c, ybase-0x7c, 0x8c<<1, 0x87<<1, 0, 2)
   (bl 0x61670 @0x411ee).
3. drawGameUIWidthBox(split-0x88, ybase-0x78, 0x5e, 0, 0x11) (bl
   0x61964 @0x41202; SOLO lee [sp], verificado 0x61964..0x61a82 ->
   [sp,4] stale irrelevante; convencion port:
   ds_ui_width_box(s, x, y, w, a=r3, b=[sp])).
4. GL_SetAlpha? no: setColor(0xded7de) (bl 0x69228 @0x41208) +
   drawThickString("KEY_STR_48" @0x76764, split-0x5d, ybase-0x6e, 4)
   (bl 0x61e82 @0x4121a).
5. drawGameUIBox(split-0x73, ybase-0x4f, 0xe6, 0x32, 0, 3) @0x41236;
   setColor(0x314673) @0x4123c-e; GRP_FillBox(split-0x71, ybase-0x4d,
   0x82, 0x10, 0, 1) (bl 0x69370 @0x41256); setColor(0x7698cf)
   @0x4125a-c; ds_str("KEY_STR_49" @0x7676f, split-0x32, ybase-0x4d, 1)
   (bl 0x6c414 @0x4126c).
6. GRP_DrawImageFull(*(assets_0x792d4 + 0x8c), split-0x5f, ybase-0x3b,
   1, 0) (bl 0x6964a @0x4128c; [sp,0x18] guarda el ptr 0x792d4 para el
   reuso @0x4132e).
7. sel = *(int*)*(GOT 0x7985c) (pool W@0x414c4 = -0x658; contenido del
   slot = 0x10e9cc; ldr r3,[r2] @0x41296). if (sel >= 0) @0x4129a:
   spr = spt[(s8)db[sel*9+8]] (slots 0x792e0 db / 0x792dc spt, ldrsb
   [r3,#8] @0x412b2); row = 0x12 * (s8)db[sel*9+3] (muls @0x412c8);
   GRP_DrawSubImageFull(split-0x5f, ybase-0x39, 0x12, 0x12, spr, row,
   0, 1, 0) (bl 0x69618 @0x412d6); setColor(0xd7ecff) @0x412da-dc;
   ds_str(nbase + 0x2d*sel, split-0x41, ybase-0x39, 0) (slot 0x792fc,
   muls r0,#0x2d @0x412ec; bl 0x6c414 @0x412f6).
8. setColor(0x363e63) @0x412fa-fc; GRP_FillBox(split-0x73, ybase-0x16,
   0xe6, 0x87, 0, 1) @0x41312; drawGameUIBox(split-0x8c+0x1e,
   ybase-0xc, 0xdc, 0x25, 0, 5) @0x41328; GRP_DrawImageFull(imgdet,
   split-0x8c+0x32, ybase-6, 1, 0) @0x41340.
9. e9d0 = (s8)*(u8*)0x10e9d0 (ldrb @0x41348 + lsls/asrs @0x4134c-e;
   slot 0x79760 @0x41344). if (e9d0 >= 0) @0x41350:
   id = (s16)items[e9d0*0x6a] (ldrsh r0,[r3,r2] @0x4135e; slot 0x792e8
   @0x41356-c). if (id >= 0) @0x4136a: spr = spt[(s8)db[id*9+8]]
   @0x41388; row = 0x12*(s8)db[id*9+3] @0x41394;
   GRP_DrawSubImageFull(split-0x5a, ybase-3, 0x12, 0x12, spr, row, 0,
   1, 0) (bl 0x69618 @0x413a2); setColor(itemStrColor((s8)items[+0x12]))
   (bl 0x39b40 via hook); ds_str(nbase + 0x2d*id, split+0xa, ybase-1,
   1) (r1 = [r6] = split @0x413c8; bl 0x6c414).
10. Converge 0x413d6: setColor(0xeab369) @0x413d6-8; rate =
    getMeltingResultRate((s16)sel) (bl 0x65bf8 @0x413e4; r0 = ldrsh
    [ptr 0x7985c] @0x413e2); t1 = (int16_t)(rate/20) (blx 0x6e9b8
    __aeabi_idiv r1=0x14 @0x413ea; lsls/asrs #0x10 @0x413ee-fa);
    cnt = (s16)items[e9d0*0x6a+0x10] (ldrsh [r3,0x10] @0x41402);
    total = t1 + 1 + (int16_t)(cnt/30) (blx idiv r1=0x1e @0x41406;
    adds r7,#1 @0x4140c; adds r0,r7,r0 @0x41410).
11. fmt = getLocalizedString("KEY_STR_1946" @0x7677a; bl 0x1cc74
    @0x41418); itemid = getMeltingResutItemId((s16)sel) (bl 0x65d04
    @0x41424); nm = getLocalizedString(nbase + 0x2d*itemid) (bl
    0x1cc74 @0x41430); sprintf(namebuf, fmt, nm, total) (blx 0x1ad34
    @0x41440; namebuf = [r4 + slot@0x41434]); ds_str(namebuf, split,
    ybase+0x29, 1) (b 0x4145c @0x4144c; bl 0x6c414 @0x4145e).
    RAMA else (e9d0 < 0, b 0x4144e @0x41354): setColor(0xa2f6ff)
    @0x4144e-50; ds_str("KEY_STR_50" @0x76787, split, ybase-1, 1)
    (bl 0x6c414 @0x4145e mismo tail).
12. Tail comun: r4 = split ([r6] @0x41462); drawGameUIWidthBox(split,
    ybase+0x47, 0x88, 1, 0x10) (bl 0x61964 @0x41472; [sp]=0x10);
    setColor(*(u8*)0x10e9d0 <= 0x7f ? 0xd8ff : 0xaaaaaa) (ldrb [r2]
    @0x41478; cmp #0x7f bhi @0x4147a-c; bl 0x69228 @0x41484);
    ds_str("KEY_STR_51" @0x76792, split, ybase+0x49, 1) (bl 0x6c414
    @0x41494); bl drawCancelButton 0x60bdc @0x41498 (OMITIDO en el
    port: touch-only, mismo precedente selecthero.c:277).

### 22.3 Hooks y campos nuevos

- Hooks Shop nuevos: `grp_draw_image_ex` (bl 0x79736; cubre rama
  id==0 del callee: SetScale(0)+SetAlpha(0xff)+SetFlipType(0)) y
  `get_localized_string` (bl 0x1cc74 getLocalizedString @0x2cc74).
- Campo nuevo: `sel_crystal_7985c` (global 0x10e9cc via GOT 0x7985c,
  ver fila en docs/globals.md). `device_type` (getDeviceType @0x7c0b0)
  como campo int.
- getMeltingResultItemId: sel 0x30a..0x30f -> 0x2c2..0x2c7, si no -1
  (tabla estatica ya portada y golden en u17/u19).

### 22.4 Sustituciones documentadas

- get_localized_string hook NULL -> la clave se usa como texto
  (documentado junto al codigo; getLocalizedString @0x2cc74 depende
  de locale del sistema).
- drawCancelButton (bl 0x60bdc @0x41498) omitido: touch-only con
  precedente selecthero.c:277.
- ds_*/inv_* helpers NULL-safe (hooks NULL = solo registro), igual
  que u16-u20.
- UB evitado en el golden (documentado en el test): sel fuera de
  0x30a..0x30f -> itemid=-1 -> namebase-0x2d OOB; e9d0 > 0x0f -> items
  OOB; tipos itemdb > 0x3f -> sprtab OOB.

### 22.5 CLI y golden

- CLI: `shop dmelting split= ybase= w= h= is_pad= dev= e9d0= sel= a8c=
  gc4= scol= db= dbat= spt= nameat=IDX:TEXT (x16) names= itid=/itid2=
  icnt=/icnt2= icol= loc=KEY=VAL (x16)`. Salidas: `inv=` (tokens
  hooks: U ui box, W width box, n font, T thick, c set color, f fill
  box, a set alpha, s set scale, g item str color, I gdi5, J gsi9, E
  grp_draw_image_ex; DECIMAL), `ops=` (solo ds_str "d:%s,%x,%x,%x;" y
  ds_simple_text "D:"; drawThickString NO emite d:), `fds=...`
  contadores + `namebuf=`.
- Golden: tests/shop_dmelting_test.py (9 casos: full, rate_cap,
  e9d0_neg, pad, dev2, e9d0_0x80, id_neg, loc_fallback, spr_row) con
  espejo Python independiente (re-implementa getMeltingResultRate y
  getMeltingResutItemId; rate trunc s16 tras la division entera sobre
  el valor completo).

## 23. Port unidad 22 - drawForgeSoketting @ELF 0x41a2c..0x41cc6
    (Ghidra 0x51a2c)

**Funcion**: `shop_draw_forge_soketting(Shop *s)` (port/src/shop.c).
Reusa `shop_forge_draw_dark_background` (u21, PUBLICA). Pool
0x41cc8..0x41d2c RESUELTO (ancla GOT 0x79eb4 via add r5,pc @0x41a34,
W@0x41cc8 = 0x3847c).

### 23.1 Secuencia 1:1 (citas por linea en port/src/shop.c)

1. bl drawDarkBackground 0x401b4 @0x41a4a (r6 = split via GOT 0x79210
   @0x41a36-3a; r4 = ybase via GOT 0x79214 @0x41a46-8).
2. drawGameUIBox(split-0x8c, ybase-0x7c, 0x8c<<1, 0x87<<1, 0, 2)
   @0x41a62; drawGameUIWidthBox(split-0x88, ybase-0x78, 0x5e, 0, 0x11)
   @0x41a76 ([sp]=0x11).
3. setColor(0x94a6c4) (W@0x41cd4) @0x41a7c; GL_SetFontType(2) (bl
   0x6c278) @0x41a82; drawThickString("KEY_STR_48" @0x76853, split-
   0x5d, ybase-0x6e, 4) @0x41a94; GL_SetFontType(1) @0x41a9a (melting
   NO tiene font calls; soketting SI, verificado).
4. drawGameUIBox(split-0x73, ybase-0x4f, 0xe6, 0x32, 0, 3) @0x41ab4
   ([sp,0x24] = split-0x73); setColor(0x314673) @0x41aba;
   GRP_FillBox(split-0x71, ybase-0x4d, 0x82, 0x10, 0, 1) @0x41ad4;
   setColor(0x7698cf) @0x41ada; ds_str("KEY_STR_1552" @0x7685e,
   split-0x32, ybase-0x4d, 1) @0x41aea.
5. GRP_DrawImageFull(*(assets 0x792d4 + 0x8c), split-0x5a, ybase-0x3b,
   1, 0) @0x41b08 ([sp,0x1c] = split-0x5a reusado en 8/9; [sp,0x28] =
   ptr assets).
6. Bloque crystal INCONDICIONAL (SIN gate sel >= 0; diferencia clave
   vs melting @0x4129a): P = [GOT 0x79624] @0x41b12 (= item_ptr del
   port); Q = *P @0x41b1a; sel = (s16)*Q (ldrsh @0x41b1e); spr =
   spt[(s8)db[sel*9+8]] (slots 0x792dc/0x792e0) @0x41b38; row =
   0x12*(s8)db[sel*9+3] @0x41b48; GRP_DrawSubImageFull(split-0x5a,
   ybase-0x38, 0x12, 0x12, spr, row, 0, 1, 0) @0x41b54 (y = -0x38);
   setColor(0xd7ecff) @0x41b5a; ds_str(Q + 0x2a, split, ybase-0x39, 1)
   @0x41b6e (asimetria -0x38/-0x39 del original, 1:1; el nombre del
   crystal vive en rec+0x2a de la tabla apuntada por *(GOT 0x79624),
   no en namebase+0x2d*sel).
7. setColor(0x363e63) @0x41b74; GRP_FillBox(split-0x73, ybase-0x16,
   0xe6, 0x87, 0, 1) @0x41b88; drawGameUIBox(split-0x6e, ybase-0xc,
   0xdc, 0x25, 0, 5) @0x41b9e; GRP_DrawImageFull(imgdet, split-0x5a,
   ybase-6, 1, 0) @0x41bae.
8. e9d0 = (s8)*(u8*)0x10e9d0 (slot 0x79760 @0x41bb2; r6 = ptr
   recargado @0x41bb4). if (e9d0 >= 0) @0x41bc2: id = (s16)items
   [e9d0*0x6a] (slot 0x792e8) @0x41bcc. if (id >= 0) @0x41bd4: spr =
   spt[(s8)db[id*9+8]] @0x41bea; row = 0x12*(s8)db[id*9+3] @0x41bfa;
   GRP_DrawSubImageFull(split-0x5a, ybase-3, 0x12, 0x12, spr, row, 0,
   1, 0) @0x41c06; setColor(getItemStrColor((s8)items[+0x12])) (bl
   0x29b40 = getItemStrColor @0x39b40 Ghidra @0x41c1c; bl 0x69228
   @0x41c20); ds_str(nbase + 0x2d*id, split, ybase-1, 1) (slot
   0x792fc) @0x41c36.
9. Converge 0x41c3a (DENTRO de e9d0 >= 0): setColor(0xeab369) @0x41c3c;
   fmtstr = getLocalizedString("KEY_STR_56" @0x7686b) (bl 0x1cc74)
   @0x41c44; namebuf = *(GOT 0x7922c) @0x41c4e; cnt = (s8)items
   [e9d0*0x6a+4] (ldrb [r3,#4] @0x41c60; NO +0x10 como melting);
   sprintf(namebuf, "%s : %d" @0x75feb, fmtstr, cnt) (blx 0x1ad34
   @0x41c68; SIN rate/total, SIN getMeltingResultRate/ItemId);
   ds_str(namebuf, split, ybase+0x29, 1) @0x41c86 (tail compartido b
   0x41c84 @0x41c74).
   RAMA else (b 0x41c76 @0x41bc2): setColor(0xa2f6ff) @0x41c78;
   ds_str("KEY_STR_54" @0x76876, split, ybase-1, 1) @0x41c86.
10. Tail comun: drawGameUIWidthBox(split, ybase+0x47, 0x92, 1, 0x10)
    @0x41c9a (w = 0x92, vs melting 0x88); setColor(*(u8*)0x10e9d0 <=
    0x7f ? 0xd8ff (W@0x41d24) : 0xaaaaaa (W@0x41d28)) @0x41cac (ldrb
    [r1] @0x41ca0); ds_str("KEY_STR_55" @0x76881, split, ybase+0x49,
    1) @0x41cbc; bl drawCancelButton 0x60bdc @0x41cc0 (OMITIDO:
    touch-only, precedent selecthero.c:277).

### 23.2 Hooks, campos y sustituciones

- Sin hooks ni campos nuevos: reusa grp_draw_image_ex,
  get_localized_string, gl_set_font_type (ya existente), item_ptr
  (GOT 0x79624, ya existente de u3/u4), inv_namebuf (0x7922c),
  inv_itemdb/sprtab/namebase/assets/forge_grp, g_10e9d0,
  ds_split/ccp_ybase.
- rec (item_ptr[0]) NULL -> sel = 0 y nombre "" (sustitucion
  documentada junto al codigo; el original no tiene gate).
- get_localized_string hook NULL -> la clave es el texto (u21).
- drawCancelButton omitido (u21/u22, touch-only).
- UB evitado en el golden: e9d0 > 0x0f -> items OOB; tipos itemdb >
  0x3f -> sprtab OOB; sel del crystal rec limitado a 0..0x3ff.

### 23.3 CLI y golden

- CLI: `shop dsketting` (mismos params que dmelting menos sel=, mas
  rectype= (s16 +0 del crystal rec), recname= (texto en rec+0x2a, cap
  0x14) y cnt4= (byte items[e9d0*0x6a+4] del sprintf)). Salidas
  inv=/ops=/fds=.../namebuf= identicas a dmelting (tokens U/W/n/T/c/
  f/a/s/g/I/J/E en DECIMAL; ops d: en hex).
- Golden: tests/shop_dsketting_test.py (9 casos: full, loc_fallback,
  e9d0_neg, pad, dev2, e9d0_0x80, id_neg, spr_row, cnt4_neg) con
  espejo Python independiente (sin rate/total; sprintf "%s : %d" con
  byte +4; bloque crystal incondicional).

## 24. drawForgeInchant @ELF 0x41504..0x419d0 (Ghidra 0x51504) — u23

Pantalla de enchant de la forja (colocar cristal -> stats -> slot ->
probabilidad). Reusa drawDarkBackground @0x401b4 (u21). Port:
`shop_draw_forge_inchant` (port/src/shop.c), declaracion con evidencia
en port/src/shop.h.

### 24.1 Secuencia 1:1 (todas las citas en port/src/shop.c)

1. drawDarkBackground (bl 0x401b4 @0x41522).
2. Cabecera: ui box (split-0x8c, ybase-0x7c, 0x8c<<1, 0x87<<1, 0, 2)
   @0x4153a; width box (split-0x88, ybase-0x78, 0x6e, 0, 0x11) @0x4154e
   (w = 0x6e, vs 0x5e de melting/soketting); setColor(0x94a6c4) @0x41554
   (W@0x41758); GL_SetFontType(2) @0x4155a; thick "KEY_STR_38" @0x7679d
   (split-0x55, ybase-0x6e, 4) @0x4156c; GL_SetFontType(1) @0x41572;
   ui box (split-0x73, ybase-0x5e, 0xe6, 0x3a, 0, 3) @0x4158c;
   setColor(0x314673) @0x41592; fill (split-0x71, ybase-0x5c, 0x50,
   0x10, 0, 1) @0x415ac ([sp,0x3c] = split-0x71, [sp,0x24] =
   ybase-0x5c); setColor(0x7698cf) @0x415b2; ds_str("KEY_STR_39"
   @0x767a8, split-0x4b, ybase-0x5c, 1) @0x415c2; GRP_DrawImage
   (*(assets 0x792d4 + 0x8c), split-0x6b, ybase-0x4a, 0, 0) @0x415dc
   (r3 = 0 y [sp] = 0, vs soketting r3 = 1).
3. Bloque crystal INCONDICIONAL (como soketting, sin gate sel >= 0):
   P = *(GOT 0x79834 -> 0x11cc42) @0x415e6-ec ([sp,0x20]); [sp,0x40] =
   ybase-0x46 @0x415e0-e4; sel = (s16)*P (ldrsh @0x415f2); spr =
   spt[(s8)db[sel*9+8]] @0x41600-10; row = 0x12*(s8)db[sel*9+3]
   @0x41616-1e; GRP_DrawSubImageFull (split-0x5f, ybase-0x46, 0x12,
   0x12, spr, row, 0, 1, 0) @0x4162a (x = split-0x5f, y = ybase-0x46);
   setColor(getItemStrColor((s8)P[0x12])) (bl 0x29b40 @0x41634); fmtstr
   = getLocalizedString("KEY_STR_40" @0x767b3) @0x4163c-40; namebuf =
   *(GOT 0x7922c) @0x41644-4e; sprintf(namebuf, "%s(%d/%d)" @0x767be,
   fmtstr, (s8)P[0xc], 0xf) @0x41648-5c ([sp] = 0xf = max nivel);
   ds_str(namebuf, split+0x23, ybase-0x5c, 1) @0x41660-6a; strcpy
   (namebuf, P+0x2a) (blx 0x1ad28 @0x41674; el sprintf se DESCARTA);
   ds_str(namebuf, split-0x45, ybase-0x46, 0) @0x41678-82 (flag 0,
   unico ds_str con flag 0 de la escena).
4. setColor(0xffffff) @0x41686-8. DOS niveles de rama:
   - Por db[sel*9] (ldrb @0x4169c; cmp #8; bhi 0x41722 @0x416a0).
   - Por (s8)P[0xc] (cmp #0xf @0x416aa / @0x41728):
     * tipo <= 8, P[0xc] != 0xf: bonus = 2 default @0x416ae-b2; si
       (u32)((s8)P[0xc]-1) <= 0xd: bonus = (u16)(s8)bonus_tab
       [(s8)P[0xc]-1] @0x416b8-c4 (tabla pc-rel @0x77830 = {3,4,5,8,
       0xb,0x11,0x17,0x1d,0x23,0x32,0x37,0x3c,0x4b,0x64}, 14 entradas);
       key = getLocalizedString("KEY_STR_163" @0x75dff) @0x416c6-ca;
       v14 = (s16)P[0x14] @0x416d4-6, v16 = (s16)P[0x16] @0x416de-e0;
       sprintf(namebuf, "%s: %d-%d >> %d-%d" @0x767c8, key, v14, v16,
       v14+bonus, v16+bonus) @0x416e6-fa ([sp]=v16, [sp,4]=v14+bonus,
       [sp,8]=v16+bonus).
     * tipo <= 8, P[0xc] == 0xf: key = loc("KEY_STR_163") @0x41700-04;
       sprintf(namebuf, "%s: %d-%d" @0x767db, key, v14, v16) @0x41746
       ([sp]=v16).
     * tipo > 8, P[0xc] == 0xf: codigo en 0x417a8 (tras el pool);
       key = loc("KEY_STR_133" @0x767e5) @0x417a8-ac; sprintf(namebuf,
       "%s: %d" @0x75e46, key, v14) @0x417be.
     * tipo > 8, resto: key = loc("KEY_STR_133") @0x4172c-30;
       sprintf(namebuf, "%s: %d >> %d" @0x767f1, key, v14, v14+2)
       @0x4173c-46 ([sp]=v14+2, adds r0,r3,#2 @0x4173e).
   Comun: ds_str(namebuf, split, ybase-0x34, 1) @0x417c2-cc.
5. setColor(0x363e63) @0x417d0-2 (W@0x419dc); fill (split-0x73,
   ybase-0x20, 0xe6, 0x9c, 0, 1) @0x417d6-e8; setColor(0x576c92)
   @0x417ec-ee (W@0x419e0); fill (split-0x71, ybase-0x1e, 0x78, 0x10,
   0, 1) @0x417f8-0x41808; setColor(0xd7ecff) @0x4180c-0e (W@0x419e4);
   ds_str("KEY_STR_41" @0x767fe, split-0x37, ybase-0x1e, 1) @0x41812-1e
   (r1 = [sp,0x2c]+0x55 = split-0x8c+0x55); ui box (split-0x62,
   ybase-0xc, 0xc4, 0x25, 0, 5) @0x41822-36 (r0 = [sp,0x2c]+0x2a);
   GRP_DrawImage (*(assets+0x8c), split-0x4d, ybase-6, 1, 0)
   @0x4183a-50 ([sp,0x24] = split-0x4d).
6. e9d0 = (s8)*(u8*)0x10e9d0 (slot GOT 0x79760) @0x41854-5e; si < 0 ->
   b 0x4197e. Si >= 0: items = *(GOT 0x792e8) @0x41864-8; id =
   (s16)items[e9d0*0x6a] @0x4186a-72 ([sp,0x1c]); si id >= 0: spr =
   spt[(s8)db[id*9+8]] @0x41880-8a; row = 0x12*(s8)db[id*9+3]
   @0x41890-9a; GRP_DrawSubImageFull (split-0x4d, ybase-3, 0x12, 0x12,
   spr, row, 0, 1, 0) @0x418a6; setColor(getItemStrColor((s8)items
   [e9d0*0x6a+0x12])) @0x418aa-c0; ds_str(namebase 0x792fc + 0x2d*id,
   split+0xc, ybase-1, 1) @0x418c4-d8 (r1 = [sp,0x2c]+0x98 =
   split+0xc).
7. Converge id >= 0 / < 0 @0x418dc: setColor(0xeab369) (W@0x419f8).
   Prob de exito @0x418e2-0a: rate = 100 (0x64) si (s8)P[0xc] <= 3
   (cmp #3 ble @0x418ee); si 4..0xb: (u8)((s8)P[0xc]*247 + 0x7f)
   (lsls #5/subs/lsls #3/subs/adds #0x7f/u8; 247 = -9 mod 256);
   0x19 si 0xc..0xd; 0xa si > 0xd. fmtstr = loc("KEY_STR_47" @0x76809)
   @0x4190c-14; sprintf(namebuf, "%s %d%s" @0x76814, fmtstr, (s8)rate,
   "%" @0x75ed0) @0x41916-26 ([sp]="%"); ds_str(namebuf, split,
   ybase+0x1c, 1) @0x4192a-34.
8. Linea de probabilidad @0x41938-70: strcpy(namebuf, key) @0x4196e-70
   con key = "KEY_STR_44" @0x7681c si id == 0x31c (rsbs+adcs
   @0x4193e-46: r2 = (id-0x31c == 0)) o (s8)P[0xc] < 0 o <= 5
   (adcs @0x4194a-56: signo + (5 >=u c)); "KEY_STR_45" @0x76827 si
   (s8)P[0xc] <= 0xa (cmp #0xa @0x41960-2); "KEY_STR_46" @0x76832
   resto. ds_str(namebuf, split, ybase+0x30, 1) @0x41974-90 (converge
   0x4198e).
   RAMA e9d0 < 0 @0x4197e: setColor(0xa2f6ff) (W@0x41a18) @0x4197e-80;
   ds_str("KEY_STR_42" @0x7683d, split+0xc, ybase-1, 1) @0x41984-90.
9. Tail comun: drawGameUIWidthBox(split, ybase+0x56, 0x88, 1, 0x10)
   @0x41994-a4 (w = 0x88 como melting, no 0x92 como soketting);
   setColor(*(u8*)0x10e9d0 <= 0x7f ? 0xd8ff (W@0x41a20) : 0xaaaaaa
   (W@0x41a24)) @0x419a8-b6; ds_str("KEY_STR_43" @0x76848, split,
   ybase+0x58, 1) @0x419ba-c6; bl drawCancelButton 0x60bdc @0x419ca
   (OMITIDO: touch-only, precedent selecthero.c:277).

### 24.2 Hooks, campos y sustituciones

- Sin hooks ni campos nuevos: P via forge_item_11cc42 (GOT 0x79834 ->
  0x11cc42, ya existente de u18 forgeEnchantKey/Touch), reusa
  get_localized_string, gl_set_font_type, inv_namebuf (0x7922c),
  inv_itemdb/sprtab/namebase/assets/forge_grp, items_123b4a, g_10e9d0,
  ds_split/ccp_ybase. Sin sel_crystal_7985c ni item_ptr (0x79624).
- P NULL -> sel 0, color 0 y nombres "" (sustitucion documentada junto
  al codigo; el original no tiene gate). strcpy(namebuf, P+0x2a)
  portado como strcpy con cadena vacia si P NULL.
- get_localized_string hook NULL -> la clave es el texto (u21).
- drawCancelButton omitido (u21/u22/u23, touch-only).
- UB evitado en el golden: e9d0 > 0x0f -> items OOB; sel del crystal
  rec limitado a 0..0x3ff; tipos itemdb <= 0x3f.

### 24.3 CLI y golden

- CLI: `shop dinchant` (mismos params que dsketting menos cnt4=, mas
  reclvl= (s8 +0xc del crystal rec), reccol= (s8 +0x12), rev14=/rev16=
  (s16 +0x14/+0x16); el crystal va via forge_item_11cc42 (rectype=/
  recname= iguales). Salidas inv=/ops=/fds=.../namebuf= identicas
  (tokens U/W/n/T/c/f/a/s/g/I/J/E en DECIMAL; ops d: en hex, flag
  incluido).
- Golden: tests/shop_dinchant_test.py (16 casos: full, loc_fallback,
  e9d0_neg, pad, dev2, e9d0_0x80, id_neg, spr_row, bonus_tab, rate_c4,
  rate_c12, rate_c14, c15_lo, c15_hi, id_31c, prob_neg) con espejo
  Python independiente (ramas por db[sel*9] y (s8)P[0xc], tabla de
  bonus @0x77830, rate c*247+0x7f, id == 0x31c).

## 25. handleForge @ELF 0x41d30..0x41f40 (Ghidra 0x51d30) — u24

Dispatcher de la forja: lee el estado (s8)*0x10e9d1 y reparte el evento
a la pantalla activa (soketting/inchant/crystal/equip/melting) o al
popup comun (item-select, process-item, confirm de craft). Ultima
funcion de la lane A1 FORJA (12/12). Port: `shop_handle_forge` y
`shop_get_item_select_index` (port/src/shop.c), declaracion con
evidencia en port/src/shop.h. Firma C: `int shop_handle_forge(Shop *s,
int type)` — el epilogo `pop {r0,r1,r2,r4,r5,pc}` @0x41f40 restaura
param_1 en r0, asi que el retorno es el propio type.

### 25.1 Secuencia 1:1 (todas las citas en port/src/shop.c)

1. Cabecera @0x41d30: `push {r0,r1,r2,r4,r5,lr}` (guarda param_1/param_2);
   r4 = GOT base 0x79EB4 (W@0x41f44 = 0x38178); state = (s8)*(u8*)
   *(GOT 0x79558 -> 0x10e9d1) @0x41d3e; guard UNSIGNED
   `cmp #5; bls` @0x41d40-2 (negativo -> return @0x41f40).
2. Switch por state: `bl 0x6e9a4` = `__gnu_thumb1_case_uhi` (helper
   libgcc, NO funcion real); tabla u16 @0x41d4a = {6, 0x1d, 0x34, 0x63,
   0xfb, 0xb5}, target = 0x41d4a + 2*e:
   0 -> 0x41d56 soketting, 1 -> 0x41d84 inchant, 2 -> 0x41db2
   crystalCraft, 3 -> 0x41e10 equipCraft, 4 -> 0x41f40 (return
   directo), 5 -> 0x41eb4 melting. Los bytes de la tabla se
   desensamblan como instrucciones falsas (`movs r6,r0 / movs r5,r3 /
   movs r4,r6 / lsls...`); el codigo real sigue en 0x41d56.
3. Cada rama de pantalla (todas con el mismo esqueleto):
   - type 0x13 -> bloque comun item-select @0x41ece (ver 4).
   - type 0x14 -> compara (s16)*(GOT 0x79734 -> 0x10ea54) contra el id
     de popup de la pantalla (soketting 0x83 @0x41d7c, inchant 0x84
     @0x41daa, crystal 0x8b @0x41e08, equip 0x8c @0x41eae, melting
     0x8a @0x41f22); si coincide @0x41f26: drawProcessItem
     (bl 0x39e24) con screen_a - 0x5a, screen_b - 0x29
     (screen_a = *(int*)0x1ec188, screen_b = *(int*)0x1ec184).
   - type 0 (solo crystal/equip @0x41e2a/@0x41f2c): touch+key del
     estado (soketting 0x381fc/0x38138, inchant 0x37f40/0x37d68,
     crystal 0x3883c/0x38720, equip 0x38f90/0x38e5c — ambos craft
     caen en drawCancelButton bl 0x60bdc @0x41e2a, melting
     0x391fc/0x39130).
   - otro type -> drawBasePopup (bl 0x2b2d8 @0x41f3c).
4. Bloque comun 0x13 @0x41ece..0x41f18: drawItemSelectPopup
   (r0 = *(GOT 0x792e8 = items_123b4a); bl 0x3221c) +
   itemSelectPopupTouch (bl 0x2dc50) + itemSelectPopupKey (bl 0x2db30)
   + getItemSelectIndex (bl 0x28324 @ELF; devuelve (s16)*(GOT 0x79604
   -> 0x10eafe); idx < 0 -> EXIT @0x41ee2-4); tab = *(int*)(GOT
   0x796e0 -> 0x11c948, BSS) @0x41ef2; *(u8*)0x10e9d0 =
   tab[(s8)*(u8*)0x10ea4f] @0x41efe (slot 0x79760); *(u8*)0x10ea3d = 1
   @0x41f06; setPopupType(0) @0x41f08; freeTmpItemInven (bl 0x638dc);
   play(0x1b, 0) (bl 0x58a20 @0x41f10-14).
5. Evento 0x15 (solo crystal/equip): drawCraftCrystalPopup (bl 0x2f684)
   / drawCraftItemPopup (bl 0x2f864) + craftItemPopupTouch (bl 0x28344)
   + craftItemPopupKey (bl 0x2b274); ret != 0 -> idx = (s8)*(u8*)
   0x10ea3d (slot 0x796fc); getCheckCraftCrystal(idx) (bl 0x283a0)
   != 0 -> setPopupType(0x14) + *(u16*)0x10ea54 = 0x8b (crystal,
   strh @0x41e9a via b 0x41dfe) o 0x8c (equip) + *(u8*)0x106754 = 0
   (strb @0x41ea2, slot 0x79838). RAMA EQUIP (desde 0x41e30): tras el
   getCheckCraftCrystal (bl 0x283a0 @0x41e4a — QUIRK del original: NO
   usa getCheckCraftAlchemy 0x284bc, verificado decodificando el bl),
   itemlist = *(GOT 0x794c0 -> 0x10e9a5); itemlist[idx] == 0 -> EXIT;
   id = (s16)*(GOT 0x79618 -> 0xcb600 + idx*0xe) @0x41e6a (primera
   columna de la receta); checkFullInven(id, 1) (bl 0x65074) == 2 ->
   setPopupType(0x14) + 0x10ea54 = 0x8c + 0x106754 = 0; otro ->
   setPopupInfo(0, -1, "KEY_STR_1989" @0x7616a, 0xf03300, -1, 1)
   @0x41e76-88.

Nota de mapeo (el binario gana): el comentario antiguo de shop.h decia
"0x10e9d1 = tab de forja (2 = equip-craft, 3 = crystal-craft)" —
INVERTIDO; el dispatcher prueba 2 = crystal, 3 = equip (coherente con
pdc: forgeCrystalCraftKey kc 0x33 -> tab 3 + checkCraftAlchemy = "ir a
la otra pestana"; forgeEquipCraftKey -> tab 2 + checkCraftCrystal).
Corregido en shop.h.

### 25.2 Hooks, campos y sustituciones

- Portados reales: getItemSelectIndex @0x28324 (5 instrucciones) como
  `shop_get_item_select_index` con campo nuevo `int16_t g_10eafe`.
- Hooks + contadores struct (NULL = solo registro, precedente
  shop_popup): drawItemSelectPopup/itemSelectPopupTouch/
  itemSelectPopupKey/freeTmpItemInven/drawProcessItem (disp/dispt/
  dispk/fti/dpro + dpro_last_x/y); drawCancelButton via hook existente
  (hf_dcb_n en el CLI); drawBasePopup via wrapper con dbp_count;
  setPopupInfo equip reusa forge_popup_info (KEY_STR_1989 @0x7616a,
  0xf03300); checkFullInven reusa popup_check_full (cfi_count, == 2);
  cola comun 0x15 factorizada en forge_craft_popup_confirm(s, id).
- Sustituciones documentadas junto al codigo: tab_11c948 NULL ->
  0x10e9d0 = 0; itemlist NULL -> NO hace EXIT (continua, precedente
  shop.h:923); al_recipes NULL -> id 0.
- El indice tab[(s8)0x10ea4f] con 0x10ea4f >= 0x80 es lectura OOB en el
  binario original (ldrb [r2,r3] sin guard); el golden no lo cubre
  (no observable en el CLI sin definir UB). Caso limite probado:
  a4f = 0x7f con tabla de 128.

### 25.3 CLI y golden

- CLI: `shop hforge` con type= state= pid= cur= a4f= e9d0= ispi= ede0=
  sa= sb= qkey= full= bkey= kc= tab= chk= ilist= recs=. Los draws
  corren inertes (buffers cero para items_123b4a/inv_*/forge_grp).
  Salida: ret= state= pid= cur= e9d0= c754= spt=, spif=, play=, dbp=,
  disp= dispt= dispk= fti= dpro=, dcb=.
- Golden: tests/shop_hforge_test.py (36 casos: guard_hi, guard_neg,
  st4_return, st4_tick, sel_neg, sel_ok, sel_st1, sel_st5, sel_notab,
  sel_a4f_hi, proc_*, tick_*, other_*, cry_*, eq_*) con espejo Python
  independiente que replica solo observables del dispatcher.

## 26. Utilidades A2: isRecipeAll + initUsingCrystalSlotInfo +
getCrystalSocketCount + shopItemReset + getItemIdInShop — u25

Lote de utilidades de TIENDA/ALQUIMIA/CRAFT (5 de las 12 faltantes de
A2). Puertos: `shop_is_recipe_all`, `shop_init_using_crystal_slot_info`,
`shop_get_crystal_socket_count`, `shop_item_reset`,
`shop_get_item_id_in_shop` (port/src/shop.c), declaraciones con
evidencia en port/src/shop.h.

### 26.1 Secuencia 1:1 (todas las citas en port/src/shop.c)

- isRecipeAll @ELF 0x64fc0..0x64fd6: tabla = *(GOT 0x794b8 -> 0x110c50)
  (W@0x64fd8 = 0x144f0); bucle 0x1e bytes: byte == 0 -> return 0 (el
  byte cargado, siempre 0, bx lr @0x64fd6); bucle completo -> 1
  @0x64fd4.
- initUsingCrystalSlotInfo @0x65004..0x65012: r2 = -1 (movs #1 + rsbs);
  struct = *(GOT 0x79d84 -> 0x11c914) (W@0x65014 = 0x14d76);
  (s16)[0] = -1 y (s16)[1] = -1 (strh @0x650e/@0x6510).
- getCrystalSocketCount @0x6436c..0x643ac: item NULL -> -1 (movs #1 +
  rsbs @0x643a8-aa); id = (s16)*item; byte check (s8)itemdb[id*9]
  (GOT 0x792e0, W@0x643b0 = 0x14f64) via helper bl 0x63b3c ((u8)v <=
  0x10 -> 1, adcs @0x63b3c-46, vecino de getItemSellPrice 0x63b4c);
  falla -> -1; n = (s8)item[4]; cuenta gems (s16)item[6 + 2*i] != -1
  (mvns + lsrs #31 @0x6439c-9e: gem == 0 CUENTA como ocupado).
- shopItemReset @0x65f00..0x65f62: GOT base = 0x65f0c + W@0x65f64
  (0x13fa8) = 0x79eb4; *(u8*)*(GOT 0x79750 -> 0x11d9ef) = 0 (strb
  @0x65f10); *(u8*)*(GOT 0x79758 -> 0x11ccad) = 0 (strb @0x65f16);
  n_a = (s8)*(u8*)*(GOT 0x79b8c -> 0x11d9ee); bucle i < n_a: (s16)
  *(GOT 0x79754 -> 0x11d9f0)[i*0x6a] = -1 (strh @0x65f2c, r4 = -1 rsbs
  @0x65f0e); n_b = (s8)*(u8*)*(GOT 0x79b90 -> 0x11ccac); bucle i < n_b:
  (s16)*(GOT 0x7975c -> 0x11ccae)[i*0x6a] = -1 (strh @0x65f54). OJO: el
  contador del bucle (0x11d9ee/0x11ccac) es un byte DISTINTO del
  contador que se CERO (0x11d9ef/0x11ccad).
- getItemIdInShop @0x65dd0..0x65ee4: GOT base r5 = 0x65dde + W@0x65ee8
  (0x140d6) = 0x79eb4. (int)p0 < 0 -> return (s16)-1 (tail literal
  0x65efc = 0xffff). base = *(u32*)*(GOT 0x79318 -> 0x11181c) + 0x90;
  id = (s16)*base; q1 = id/15 (blx 0x6e9b8 = __aeabi_idiv, veneer b
  0x6f060; r1 = 0xf en ambas llamadas: grid de 15 columnas); r4 =
  (q1+1)*15; r7 = r4 + getRandom(7); r6b = getRandom(2) (bl 0x6baf4
  @0x65dfc/@0x65e0a, ya portado como hook rng); r7 > 0x63 -> r7 =
  0x63, r4 = 0x5a; si no r4 = (id/15)*15 - r6b - 2 y si r4 == -1 -> 0
  (mvns/asrs/ands @0x65e26-2a; rama inalcanzable con getRandom(2) real
  0..1, conservada 1:1). Dos bucles identicos sobre itemdb (stride 9,
  868 records: ip = W@0x65ef4 = 0x5828, r3 += 0x1a / r2 += 9):
  match = (s8)itemdb[i*9] == p0 && (s8)itemdb[i*9+1] == p1 y ventana
  r4 <= (s16)Y[i*0x1a+6] <= r7 (Y = *(GOT 0x795f0 -> 0xe7bc2),
  W@0x65ef8 = 0xfffff73c); bucle 1 cuenta (u16); count == 0 -> -1;
  target = getRandom((s16)count) + 1; bucle 2 devuelve el (s16)i del
  target-esimo match (seen u16, comparacion s16).

### 26.2 Hooks, campos y sustituciones

- Hook `get_random` (bl 0x6baf4, getRandom ya portado en rng.c):
  NULL -> 0 (determinista). Campos nuevos u25 en Shop:
  recipe_all_110c50, crystal_slot_11c914, reset_cnt_a/b, reset_n_a/b,
  reset_recs_a/b, gis_79318, gis_y_795f0, get_random.
- Sustituciones documentadas: recipe_all_110c50 NULL -> 0;
  crystal_slot_11c914 NULL -> sin escritura; itemdb NULL en
  getCrystalSocketCount -> -1 (el original crashearia); reset_* y
  gis_* NULL -> sin escritura / return -1.
- Helper sin nombre @0x64fdc (contiguo a isRecipeAll: escanea 150
  records (s16) de items_120646 via GOT 0x79314, id < 0 -> 0): fuera
  de la lista A2, no portado.
- getCrystalSocketCount usa el itemdb 0x792e0 ya modelado
  (inv_itemdb); sin campos duplicados.

### 26.3 CLI y golden

- CLI: `shop a2 mode=...`: ira (tab= 0x1e bytes) -> r=; icsi -> s0= s1=;
  gcsc (item= id,sockets,gems... db= bytes) -> n=; sir (na= nb= ra= rb=
  ids u16 iniciales) -> ca= cb= ra= rb=; giis (p0= p1= base= db= flat 9
  bytes/entry, y= valores s16 en Y[i*0x1a+6], rnd= secuencia del hook
  getRandom, 0 si se agota) -> id=.
- Golden: tests/shop_a2_test.py (22 casos: ira all/zero0/zero_last/
  notab; icsi; gcsc null/dbhi/edge/full/zero_gem/sockets0; sir basic/
  zero; giis neg/miss/win_hi/win_lo/pick1/pick2/r6b/cap/idneg) con
  espejo Python independiente (division truncante, ventanas s16,
  contadores u16).

## 27. crystalExtractSelect @ELF 0x2b754 + crystalEquipPopupSelect
## @ELF 0x2b7d0 — u26 (A2 7/12)

### 27.1 Contrato asm

- crystalExtractSelect @0x2b754..0x2b7be (Touch "extraer"): idx =
  getMainInvenItemIndex (bl 0x28334 @0x2b758); rec = *(GOT 0x792e8 =
  0x123b4a) + idx*0x6a; n = (s8)rec[4] (ldrsb @0x2b786-8a); bucle i < n
  (r4 = 2*i): gem = (s16)rec[6+2i] (ldrsh @0x2b776); si gem >= 0
  (blt skip @0x2b77e): putItemToInven(gem, 1, 0) (bl 0x65178 @0x2b77a)
  y rec[6+2i] = -1 (strh @0x2b780). Despues: id = (s16) leido con
  ldrsh [r3] @0x2b79a donde r3 = *(GOT 0x79624 = 0x10ea58) — lee el
  (s16) BAJO de la VARIABLE 0x10ea58 (item_ptr), no *(item_ptr[0]);
  removeItemFromInven(id, 1) (r1 = 1 movs @0x2b790; bl 0x6301c
  @0x2b794); setPopupInfo(0, -1, msg@0x75d0a, 0xfff9d7, -1, 1)
  (r2 = 0x2b7ac + W@0x2b7c8 = 0x75d0a; W@0x2b7cc = 0xfff9d7; bl 0x2b334
  @0x2b7a8); play 0x1b (bl 0x58a20 @0x2b7b2, r1 = 0).
- crystalEquipPopupSelect @0x2b7d0..0x2b862 (Touch "equipar gem"): idx
  = getMainInvenItemIndex (bl 0x28334 @0x2b7da); si (s8)0x10ea92 == 1
  (ldrsb @0x2b7e4, cmp #1 @0x2b7e8-e) recs = *(GOT 0x795c0 = 0x11e872)
  sino recs = *(GOT 0x792e8 = 0x123b4a); rec = recs + idx*0x6a; n =
  (s8)rec[4]; bucle: gem = (s16)rec[6+2i] @0x2b812-8; si gem < 0 (bge
  siguiente @0x2b81a): c = (s8)0x10ea4e (GOT 0x796e8 @0x2b81c); id =
  (u16)items_120646[c*0x6a] (ldrh @0x2b81e; GOT 0x79314 = 0x120646);
  rec[6+2i] = id (strh @0x2b820); removeCopyItem((s16)id) (bl 0x62d60
  @0x2b826); setPopupInfo(0, -1, msg@0x75d17, 0xfff9d7, -1, 1)
  (W@0x2b87c/W@0x2b880; bl 0x2b334 @0x2b828) y BREAK (b 0x2b848
  @0x2b82e). Fuera del bucle, si (s8)0x10ea92 == 1: resetMyStat(*(void
  **)0x11181c) (r3 = *(GOT 0x79318) @0x2b852; ldr r0,[r3] @0x2b854; bl
  0x5d174 @0x2b85a). Al final play 0x1b (bl 0x58a20 @0x2b85e, r1 = 0).
- setPopupInfo generalizado: forge_popup_info(s, msg, c, e) pasa el
  color por parametro (forja 0xf03300; u26 0xfff9d7) y lo propaga al
  hook set_popup_info (antes iba fijo 0xf03300).

### 27.2 Hooks, weak symbols y sustituciones

- inven_get_main_item_index @0x28334 / inven_main_sel_ptr @0x10eafc
  son de BRAVO (B2, ya portados en inventory.c). shop.c los declara
  extern y define WEAK (inven_main_sel_ptr + fallback idx 0) para
  enlazar en solitario; al fusionar la rama de BRAVO ganan las strong.
- removeItemFromInven @0x6301c: SUBSISTEMAS.md lo marca "PORTADA
  event.c" pero NO existe en port/src (entrada stale) -> hook
  remove_item_from_inven con registro (rifn_count/rifn_last_id/
  rifn_last_n). Corregir la entrada stale cuando se porte de verdad.
- removeCopyItem @0x62d60 (A6 FALTANTE) -> hook remove_copy_item
  (rci_count/rci_last_id). resetMyStat @0x5d174 -> hook reset_my_stat
  (rms_count/rms_last_unit).
- Sustituciones documentadas: items_123b4a/equip_inv_11e872 NULL ->
  no-op; items_120646 NULL -> socket sin rellenar (continue, sin
  popup ni break); inven_main_sel_ptr NULL (weak fallback) -> idx 0;
  gis_79318 NULL -> resetMyStat sin llamada externa (solo registro);
  hooks NULL -> solo registro.

### 27.3 CLI y golden

- CLI: `shop a2 mode=cext` (rec= id,n,gems... idx= iptr=) -> pit=,
  rifn=, rci=, rms=, spif=, play=, gem=; `mode=ceps` (rec= epsel= c=
  ctab= ids u16 por record) -> mismos observables. item_ptr se modela
  apuntando a una variable cuyo (s16) bajo es el id (1:1 con el ldrsh
  de 0x10ea58).
- Golden: tests/shop_a2_test.py +10 casos (cext basic/none/zero_gem/
  n0/negid; ceps fill/full/second/equip/equip_noctab) = 32/32 con
  espejo Python independiente; suite completa VERDE; make all +
  make rayapp 0 warnings.

## 28. crystalEqupInvenQuestionPopupTouch @ELF 0x2ad0c +
## crystalEqupInvenQuestionPopupKey @ELF 0x2ae4c — u27 (A2 9/12)

### 28.1 Contrato asm

- Familia question popup del menu crystal-equip (misma maquinaria que
  questionPopupKey @0x2b1f8: globals 0x1066f8 draw_flag / 0x1066f4
  key_global / 0x10ede0 confirm). drawCrystalEqupInvenQuestionPopup
  @0x28078 es RENDER-ONLY (solo llama 0x61670/0x6964a/0x62622/0x622ac/
  0x61964/0x69228/0x6c414) -> NO portado en sesion [G] (regla 4);
  pendiente para sesion visual.
- Helper @0x64320 (rec usable): rec == NULL -> 0 (cmp #0 beq 0x6434c);
  id = (s16)rec[0] (ldrsh @0x64324); id < 0 -> 0 (bmi 0x64352); db =
  *(GOT 0x7943c = 0x11cd5c itemdb) == NULL -> 0 (ldr/ldr/cmp/beq
  0x64328-32); checkEquipItem(db[id*9]) == 0 -> 0 (bl 0x63b3c
  @0x6433a, cmp #0 beq 0x64352); n = (s8)rec[4] (ldrsb @0x64340);
  bucle j < n: gem = (s16)rec[6+2j] (ldrsh @0x64344-8); gem < 0
  (socket vacio) -> return 1 (bmi 0x6435c @0x6434e). Fin -> 0.
- Touch @0x2ad0c..0x2ae4a: t = getTouchEvent (bl 0x22e24 @0x2ad10;
  AVISO: el slot devuelve puntero siempre valido, no NULL-check real);
  tx = t[0], ty = t[4] (ldr/ldr @0x2ad2e-30); area = getPopupArea (bl
  0x277bc @0x2ad16); readyTouchPress: t[0x10] != 0 -> return (bl
  0x22d60 @0x2ad1c, cmp/beq @0x2ad26-8); area NULL -> ninguna region
  (sustitucion documentada). Region A: closePointToRect(tx, ty,
  area[8], area[9], area[0xc], area[0xd]) (bl 0x22fac @0x2ad40); hit
  -> REBUILD + g_10ea92 = 1 (strb @0x2adfa, GOT 0x796e4). Region B:
  closePointToRect(tx, ty, area[0xa], area[0xb], area[0xc], area[0xd])
  (@0x2ade0); hit -> forge_get_item_list(0xb) (bl 0x643b4 @0x2adea) +
  forge_set_popup_type(0x11) (bl 0x29e14 @0x2adf0) + g_10ea92 = 2.
  Region C: closePointToRect(tx, ty, area[2] + area[4] - 0x19,
  area[3] + 8, 0x28, 0x28) (@0x2ae12); hit -> set_popup_type(0) (r0 =
  r7 = 0 del gate) + play(0x1c, 0) (bl 0x58a20 @0x2ae24).
- REBUILD (bloque comun 0x2ad46..0x2adc6, compartido por Touch-regionA
  y Key-accept): freeTmpItemInven (bl 0x1acc8 @0x2ad46); g_10ea4f = 0
  (strb @0x2ad52, GOT 0x796f4); 0x11c941 (cnt) = 0 (strb @0x2ad56);
  0x11c940 (size) = 0x70 (movs r3,#0x70; strb @0x2ad5e); buf = alloc
  0x70 (movs r0,#0x70; blx 0x1acb0 @0x2ad64); 0x11c93c = 0x11c948 =
  buf (str @0x2ad6c-74, GOT 0x79420/0x796e0); guardas: buf == NULL o
  *(GOT 0x79624 = 0x10ea58) == NULL -> no escanea (cmp/beq 0x2ad7a-8e);
  memset(buf, 0xff, (u8)0x70 = 112) (bl 0x1ace0 @0x2ad9e); scan i <
  8: helper 0x64320(equip_inv_11e872 + i*0x6a) (bl @0x2ada2); usable
  -> buf[cnt++] = i (ldrsb cnt + strb + strb cnt+1 @0x2ada8-c2);
  forge_set_popup_type(0x11) (bl 0x29e14 @0x2adbc).
- Key @0x2ae4c..0x2af48: gates bkey_1066f8 == NULL o *draw_flag == 0
  (ldrb/cmp/beq @0x2ae68-72); key = *key_global (ldr @0x2ae7a); toggle:
  key 0x34/0x36/-3/-4 (cmp #0x34 beq 0x2ae80, #0x36 beq, #3 beq rsb,
  #4; eors + strb g_10ede0 @0x2aea4-8) -> confirm ^= 1; 0x35/-5 (cmp
  #0x35 beq 0x2ae90, rsb #5): c = g_10ede0; c == 0 -> REBUILD +
  g_10ea92 = 1 (0x2aeb8-..2adc6 via bl? bloque compartido); c != 0 ->
  c != 1 -> return (cmp #1 bne 0x2aeb0); c == 1 ->
  forge_get_item_list(0xb) + set_popup_type(0x11) + g_10ea92 = 2
  (0x2aeb4-fa); aceptar: 0x30/-0x10 (cmp #0x30 beq 0x2ae9a, rsb
  #0x10) -> set_popup_type(0) (@0x2af04-16).

### 28.2 Hooks y sustituciones

- freeTmpItemInven @0x1acc8, get_item_list @0x643b4 y alloc @0x1acb0
  son llamadas fuera del carril A2 -> hooks free_tmp_item_inven
  (fti_count), get_item_list (gil_count/gil_last_kind) y alloc_1acb0
  (devuelve buffer 0x70; NULL para probar el guard).
- Globals compartidas con la forja: 0x11c948 es el puntero a tabla de
  tabs de forja en handleForge (u24) y buffer-B del question popup en
  u27 (mismo almacen BSS reutilizado por subsistemas distintos);
  0x11c941 es el check del caso 0x15 del menu in-game (M3 unidad 1) y
  el contador de records usables aqui. Notas lector en globals.md.
- Sustituciones: buf NULL o equip_inv_11e872 NULL -> buffer queda a
  0xff y cnt 0 (sin escaneo); touch_1066d0 NULL -> return (defensivo,
  el asm nunca NULL-checkea); area NULL -> ninguna region.

### 28.3 CLI y golden

- CLI: `shop a2 mode=ceqt` (tx= ty= press= area=9ints erecs=db=) ->
  spt= state= cnt= size= bufa= bufb= list= conf= fti= gil= pt= rect=
  play= ea4f= (rect = sondas closePointToRect); `mode=ceqk` (bkey=
  key= conf= erecs= db=) -> mismos observables.
- Golden: tests/shop_a2_test.py +15 casos (ceqt press/regionA/regionB/
  regionC/miss/nodb; ceqk toggle/toggle36/rebuild/rebuild_c1/rebuild_c2/
  accept/acceptneg/gate0/other) = 47/47 con espejo Python independiente
  (rec_usable @0x64320, m_ceqt, m_ceqk); suite completa VERDE; make all
  + make rayapp 0 warnings.

## 29. gemShopTouch @ELF 0x3fe44..0x3ffde + drawGemShop @0x3fc30
## (render-only) — u28 (A2 10/12)

### 29.1 Contrato asm

- gemShopTouch (touch de la tienda de gemas del menu in-game): gate
  readyTouchPress bl 0x22d60 @0x3fe74 (idem u27: procede SOLO si
  (u8)t[0x10] == 0); getTouchEvent bl 0x22e24 @0x3fe48; getBoxUIInfo
  bl 0x28cf4 @0x3fe4e (r7); getButtonUIInfo bl 0x28d64 @0x3fe54
  (sp+0x10); tabla .rodata 0x7cda0 (6 class names Java,
  "com.oddyarts.aur*", palabras 0x7593a/0x75958/0x75976/0x75994/
  0x759b2/0x759d1) copiada a stack sp+0x18 (ldm/stm @0x3fe66-70).
- Bucle idx 0..5 (@0x3fe8a, incr @0x3fe84, exit cmp #5 @0x3ff24):
  rect de paridad sobre la struct de getButtonUIInfo (indices int =
  byte/4): bx = btn[3] + (idx&1)*(btn[0] + (btn[7] >> 1)) (asrs #1
  @0x3fe90, muls @0x3fea4, add @0x3feb2); by = btn[4] +
  ((s8)idx >> 1)*btn[8] (@0x3fea6-c4); bw = btn[0], bh = btn[1]
  (@0x3feba-c6); closePointToRect bl 0x22fac @0x3feca.
- Hit: setSelectIndex(idx) bl 0x28d70 @0x3fed4 (0x10ea98); total =
  *(0x110ae8) (GOT 0x79400, ldr r4,[r3] @0x3fedc) + *(int*)
  (0x1066eb + sel*4) (GOT 0x79414, ldr [r0,r3] @0x3fee6-8, sel =
  getSelectIndex bl 0x28d80 @0x3fede); total > 0x3e8 (0xfa << 2;
  cmp/ble @0x3fef0-2) -> setPopupInfo(0, -1, 0x76692, 0xf03300, -1, 1)
  (@0x3fef4-06: msg "KEY_STR_2043" via add r2,pc @0x3fefe = 0x76692;
  color W@0x3fff4; bl 0x2b334 @0x3ff06) y return; OK ->
  openActivity(strs[sel], sel) (r4 = [sp+0x18 + sel*4] @0x3ff10-14;
  r1 = getSelectIndex @0x3ff16; bl 0x1c8c4 @0x3ff1e — helper JNI con
  blx vtable @0x1c8e6/@0x1c902: lanza la actividad Android de compra)
  y return.
- Sin hit 0..5 (@0x3ff28): rect esquina sup-dcha (scrwidth - 0x1f, 0,
  0x1f, 0x1f): r2 = *(0x1ec190) via GOT 0x791f8 (ldr r2,[r6,r2]
  @0x3ff2e + ldr r2,[r2] @0x3ff32), subs #0x1f @0x3ff38, sp = sp,4 =
  0x1f, by = r3 = 0 (resto); bl 0x22fac @0x3ff3a. Hit -> maquina A/B
  (bytes .data 0x7cdb9 = A via GOT 0x79888, 0x7cdb8 = B via GOT
  0x79884; ambos 0xff en file): (s8)A == -1 y (s8)B == -1 (adds #1 +
  bne @0x3ff4e-58) -> setGamePlayStatus(2) (bl 0x22850 @0x3ff5c) +
  setGameStatusGamePlaying(1) (bl 0x4a8c4 @0x3ff62); si no: (u8)B == 2
  (ldrb/cmp/bne @0x3ff68-70) -> setGamePlayStatus((s8)B = 2) (bl
  0x22850 @0x3ff72) + setGameStatusGamePlaying((s8)A) (bl 0x4a8c4
  @0x3ff7a) + si (s8)A == 5 -> setUnitStatus(*(GOT 0x79318), 4) (ldr
  r0,[r3] @0x3ff8c; movs r1,#4; bl 0x58df0 @0x3ff8e); (s8)B == 4 (cmp
  @0x3ff94) -> setGamePlayStatus(4) (bl 0x22850 @0x3ff98; p==4 ->
  setUnitStatus interno de 0x32850) + changeInGameMenu((s8)A, 1) (bl
  0x2cbb0 @0x3ffa2); en ambas -> A[0] = B[0] = 0xff (movs r3,#0xff;
  strb [r5]/[r4] @0x3ffa6-aa) y return.
- Esquina sin hit (@0x3ffae): rect medio (box[0]/2 + box[2] - 0x14,
  0, 0xc8, 0x28) (ldr [r7] @0x3ffae; ldr [r7,#8] @0x3ffb0; asrs #1 +
  add + subs #0x14 @0x3ffb4-bc; sp = 0xc8, sp,4 = 0x28; bl 0x22fac
  @0x3ffc2). Hit y (u8)*0x10e988 == 0 (GOT 0x79740; ldrb/cmp/bne
  @0x3ffca-d2) -> changeInGameMenu(0x21, 1) (bl 0x2cbb0 @0x3ffd4-8).
- drawGemShop @0x3fc30..0x3fe44: RENDER-ONLY (bl 0x61670 x2, 0x6c278,
  0x61964, 0x69240, 0x69736, 0x69228, 0x61e82, bucle de items con
  0x3fb10) -> NO portado en sesion [G] (regla 4); pendiente sesion
  visual.

### 29.2 Hooks y sustituciones

- getBoxUIInfo @0x28cf4 y getButtonUIInfo @0x28d64 (layout del menu
  in-game, no portado) -> hooks que devuelven structs estaticos
  (indices int = byte/4: btn[0]/[1]/[3]/[4]/[7]/[8]; box[0]/[2]).
- 0x1c8c4 (helper JNI, blx vtable) -> hook gem_open_activity
  (goa_count/goa_last_str/goa_last_idx). setUnitStatus directo
  @0x3ff8e -> hook gem_set_unit_status (gsus_*); el hook
  set_unit_status existente (firma 5 args) queda para el path p==4
  interno de setGamePlayStatus @0x32850. setGamePlayStatus /
  setGameStatusGamePlaying / changeInGameMenu reutilizan los helpers
  y campos existentes del struct (set_play_status_106758,
  status_10ea41, ssgp_*, cigm_*).
- setSelectIndex/getSelectIndex @0x28d70/@0x28d80 = writer/reader de
  0x10ea98 -> inline en campo select_index_10ea98 (sin hooks).
- Sustituciones: touch_1066d0 NULL -> no-op (asm asume valido);
  get_box_ui_info/get_button_ui_info NULL o hooks a 0 -> campos
  leidos como 0 (rects degenerados; el asm derefencia sin check);
  gem_strs_7cda0[i] == 0 -> default file 0x7593a.. (la copia de
  stack del asm siempre tiene los valores del .rodata); hooks NULL
  -> solo registro; el asm NO clampa sel (0..5 por construccion del
  bucle).

### 29.3 CLI y golden

- CLI: `shop a2 mode=gemt` (tx= ty= press= btn=9ints box=4ints
  money= prices=6ints strs=6ints ga= gb= g10= sel= a190=) -> sel=
  rect= (sondas closePointToRect) goa= gsus= sgps= sps= cigm= spif=
  ga= gb=.
- Golden: tests/shop_a2_test.py +13 casos (gemt press/hit1/hit2/
  err/hit0_strs/hit5/corner_reset/corner_b2a5/corner_b2a3/corner_b4/
  mid/mid_gate/miss) = 60/60 con espejo Python independiente
  (m_gemt + uib); suite completa VERDE; make all + make rayapp
  0 warnings.

## 30. drawGemShop @ELF 0x3fc30..0x3fe44 (Ghidra 0x4fc30) + helper
## drawGameUIGemItemBoxIphone @ELF 0x3fb10..0x3fc30 — u271 (A2 11/12)

Completa el trazado RENDER-ONLY diferido en 29.1 (regla 4 [G]): ambas
funciones ahora trazadas insn-a-insn. Sin calls de estado (salvo
getBoxUIInfo/getButtonUIInfo/getSelectIndex lecturas del layout in-game).

### 30.1 drawGemShop — dynsym `drawGemShop` @0x3fc31, 532 B

- Firma: drawGemShop(char* key). Único caller: bl @0x432d6 con
  r0 = "KEY_STR_16" (rodata 0x768cb) — título.
- 0x3fc36 bl getBoxUIInfo (0x28cf4) -> B (r4): B[0]=w, B[4]=h, B[8]=x,
  B[0xc]=y. 0x3fc3c bl getButtonUIInfo (0x28d64) -> P ([sp,0x10]):
  P[0]=cell w, P[4]=cell h, P[0xc]=grid x0, P[0x10]=grid y0,
  P[0x1c]=col-gap base, P[0x20]=row pitch. 0x3fc42 bl getSelectIndex
  (0x28d80) -> sel ([sp,0x14]; reader de 0x10ea98, §29.2).
- 0x3fc58 drawGameUIBox(B.x, B.y, B.w, B.h, 0, 9) — caja exterior.
- 0x3fc72 drawGameUIBox(B.x+5, B.y+0x2d, B.w-0xa, B.h-0x49, 0, 0xa) —
  interior.
- 0x3fc78 GL_SetFontType(2); 0x3fc8c drawGameUIWidthBox(B.x+4, B.y+8,
  0xb4, 0, [sp]=0x11); 0x3fc94 GRP_SetScale(3).
- 0x3fcb0 GRP_DrawImageEX(atlas, B.x+0x12, B.y+0x11, 4, 0, 0) con
  atlas = *(u32*)(*(GOT 0x792d4) + 0x114) (GOT 0x792d4 -> global bss
  0x11c670 G; r3=G+0xfc, atlas=word@(G+0xfc+0x18) @0x3fca6).
- 0x3fcb6 GRP_SetColor(0xadc6bd); 0x3fcc6 drawThickString(key (arg0),
  B.x+0x69, B.y+0x12, 4).
- Bucle i=0..5 (0x3fcca..0x3fd24): cellx = P[0xc] +
  (i&1)*(P[0] + (P[0x1c]>>1)) (@0x3fcd0-e0); celly = P[0x10] +
  (i>>1)*P[0x20] (@0x3fce2-f0); 0x3fcf8 bl
  drawGameUIGemItemBoxIphone(cellx, celly, P[0], P[4], i, 0) — 6º arg
  escrito a 0 en 0x3fcae antes del bucle (constante). Si i==sel
  (cmp @0x3fcfe): 0x3fd1e drawGameUIActiveBox(cellx-2, celly-2,
  P[0]+4, P[4]+4, 0, 0xc) — resaltado de selección.
- 0x3fd26 drawCancelButton (0x60bdc).
- 0x3fd34 flag = *(u8*)0x10e988 (GOT 0x79740; = bOnlyGemShop, §29.1).
  tmpBuffer = *(GOT 0x7922c) = 0x10675c @0x3fd38. ptr contador =
  *(GOT 0x79400) = 0x110ae8 (r4 @0x3fd3e); count = *(int*)0x110ae8
  (ldr [r4] @0x3fd7c).
- Camino flag==0 (@0x3fd46): cx = B.x + (B.w>>1); GRP_SetAlpha(0x96)
  @0x3fd4e; GRP_SetColor(0x709f70) @0x3fd54; GRP_DrawBox(cx+0x50,
  B.y+0xc, 0xc8, 0x1a, 1, 2) @0x3fd6c; sprintf(tmpBuffer, "%s: %d",
  getLocalizedString("Gem") [rodata 0x7660b], count) @0x3fd82
  (sprintf = veneer 0x1ad34 -> GOT 0x79ef4); GRP_SetColor(0xffbe31)
  @0x3fd88; GL_DrawString(tmpBuffer, cx-0xa, B.y+0x11, 0) @0x3fd98;
  GRP_DrawImage(icono, cx+0xaa, B.y+0xf, 2, 0) @0x3fdb2 con icono =
  word@(*(GOT 0x792bc) + 0x80) (GOT 0x792bc -> bss 0x11c7b4 G2;
  r3=G2+4, img=word@(G2+4+0x7c)).
- Camino flag!=0 (@0x3fdb8): cx = B.x + (B.w>>1) recalculado
  (0x3fdb8-c); GRP_SetAlpha(0x96); GRP_SetColor(0x709f70);
  GRP_DrawBox(cx+0x50, B.y+0xc, 0xc8, 0x1a, 1, 2) @0x3fddc; sprintf
  igual @0x3fdf2; GRP_SetColor(0xffbe31); GL_DrawString(tmpBuffer, cx,
  B.y+0x11, 1) @0x3fe06 — SIN icono.
- Retorno @0x3fe0a. Pool 0x3fe0e..0x3fe44 (no código).
- Semántica: el flag bOnlyGemShop solo cambia la alineación del
  contador "Gem: N" (izquierda cx-0xa align 0 + icono, vs centro cx
  align 1 sin icono).

### 30.2 _Z26drawGameUIGemItemBoxIphoneiiiii @0x3fb11 (dynsym, 288 B)

- Firma C: (int x, int y, int w, int h, int idx, int arg5) — arg5 no
  se lee en el cuerpo. Dibuja UNA celda del grid de gemas.
- 0x3fb1e-20: idx > 5 -> return sin dibujar (guard 0..5).
- 0x3fb2e drawGameUIBox(x, y, w, h, 0, 0xb).
- 0x3fb34 GRP_SetColor(0xd3f39); 0x3fb4a GRP_FillBox(x+3, y+3, 0x12,
  0x12, 0, 2) — hueco 18x18 del icono.
- 0x3fb62 GRP_DrawImage(atlas, x+2, y+2, 0, 0) con atlas =
  word@(*(GOT 0x792d4) + 0x114) — MISMO atlas global que el padre;
  idx NO selecciona sprite (4º arg = 0, r7).
- 0x3fb68 GRP_SetColor(0xffbe31); 0x3fb82 sprintf(tmpBuffer,
  "%d Gems" [rodata 0x76603], T_GEMS[idx]); 0x3fb92 GL_DrawString
  (tmpBuffer, x+0x28, y+0xc, 3). T_GEMS = *(GOT 0x79454) = .data
  0xba994: int[6] = {10, 22, 35, 62, 125, 260}.
- 0x3fb98 GRP_SetColor(0x27887c); 0x3fbb2 GRP_FillBox(x+3, y+h-0x13,
  w-6, 0x10, 0, 2) — banda inferior de precio.
- 0x3fbb8 GRP_SetColor(0xd3f39); 0x3fbca GL_DrawString("Price"
  [rodata 0x75c1f], x+0xa, y+h-0xb, 3).
- 0x3fbe8 sprintf(tmpBuffer, "$ %s" [rodata 0x7668d], T_PRICES +
  idx*6); 0x3fbfa GL_DrawString(tmpBuffer, x+w-0x12, y+h-0xb, 5).
  T_PRICES = *(GOT 0x798b4) = .data 0xba970: char[6][6] = {"0.99",
  "1.99", "2.99", "4.99", "9.99", "19.99"} (stride 6, "12.99\0" etc.
  descartado por el volcado byte-a-byte).

### 30.3 Nota metodológica (corrige convención de literales)

- `ldr rX,[pc,#imm]` (literal load): dirección = Align(insn+4,4)+imm.
- `add rX,pc` (0x44xx, ADD registro con PC): PC = insn+4 SIN alinear.
  Verificado empíricamente: "%s: %d" está en 0x75e46 =
  0x3fd82+0x360c4 (0x3fd82 = insn 0x3fd7e +4, sin alinear); el
  cálculo alineado daría 0x75e44 = "8" (basura). Los volcados que
  usaron Align para `add rX,pc` deben re-checkearse caso por caso
  (aquí los 7 targets del helper y 4 del padre validados con strings
 /tablas coherentes).
- GOT slots usados (base r6 = 0x79eb4 vía add r6,pc @0x3fc9a): 
  0xfffff420->0x792d4 (G 0x11c670 bss), 0xfffff88c->0x79740
  (->0x10e988), 0xfffff378->0x7922c (->0x10675c tmpBuffer),
  0xfffff54c->0x79400 (->0x110ae8), 0xfffff408->0x792bc
  (->0x11c7b4 G2); literales directos 0x79454 (->0xba994 T_GEMS) y
  0x798b4 (->0xba970 T_PRICES) leídos del pool del helper.

### 30.4 Estado

- Ambas funciones quedan ENTENDIDO 1:1 insn-a-insn. RENDER-ONLY: no
  port en esta sesión (regla 4 [G]); el port (GRP_DrawImage/Box,
  drawGameUIBox, sprintf, GL_DrawString ya existen en raster/grp del
  port) se hará con el wiring del menú in-game. Sin golden nuevo: no
  hay lógica de estado que testear (solo lectura de layout).

## 31. drawCrystalEqupInvenQuestionPopup @ELF 0x28078..0x2818a
## (Ghidra 0x38078) — u272 (A2 12/12)

Completa la diferida regla 4 [G] de 28.1: trazado insn-a-insn completo.
RENDER-ONLY (draw/touch/key triple del popup; touch 0x2ad0c y key
0x2ae4c ya trazadas en §28).

- dynsym `drawCrystalEqupInvenQuestionPopup` @0x28079, 296 B, sin args.
- Único caller: handleItemInvenPopup @0x3e4ac (900 B), bl @0x3e51e —
  caso del switch de popups: draw 0x28078 / touch 0x2ad0c / key
  0x2ae4c (patrón idéntico al caso drawQuickSlotPopup @0x3e502 y
  drawDeleteMultiItemPopup @0x3e510).
- 0x2807c bl getPopupInfo (0x2785c) -> Q ([sp,0x18]); 0x28082 bl
  getPopupArea (0x277bc) -> A (r4): A[0]=x?, A[4]=y?, A[8], A[0xc],
  A[0x10], A[0x14], A[0x18]?, A[0x1c]?, A[0x20]=btn1 x, A[0x24]=btn1 y,
  A[0x28]=btn2 x, A[0x2c]=btn2 y, A[0x30]=w común, A[0x34]=h común
  (campos leídos literalmente, sin nombres en binario).
- 0x2808a r3 = Q+0x88 (str @[sp,0x14]); si Q[0x88] == 0 -> return
  sin dibujar (cmp/beq @0x2808e-90). Q[0x88] = char* pregunta.
- 0x280a6 drawGameUIBox(A[8], A[0xc], A[0x10], A[0x14], 0, 1) —
  caja del popup.
- 0x280be GRP_DrawImage(word@(*(GOT 0x792bc) + 0x44), A[8]+A[0x10],
  A[0xc]+A[0x10]-0x19, 0, 1) — icono decorativo; GOT 0x792bc ->
  bss 0x11c7b4 (mismo G2 que el icono de gemas §30.1, aquí +0x44).
- 0x280cc h = getStrHalfHeight(Q[0x88] ([sp,0x14]), A[0x10]-0x14)
  (bl 0x62622; ancho máx = A[0x10]-0x14) -> h en r0.
- 0x280f2 drawSimpleText(Q[0x88] ([sp,0x14]), A[4] - (A[0x14]>>3) - h,
  A[0xc]+8, 3, [sp,4]=1, [sp,8]=word@(Q+0x84)) — el 6º arg se lee de
  (Q+8)->[0x7c] @0x280e6-e8, i.e. word@(Q+0x84), campo del popup
  junto al puntero de pregunta (Q+0x88). Texto de pregunta sobre la
  caja.
- 0x28100 drawGameUIWidthBox(A[0x20], A[0x24], A[0x30], 0, [sp]=0x10)
  y 0x2810e drawGameUIWidthBox(A[0x28], A[0x2c], A[0x30], 0, 0x10) —
  los DOS botones (Sí/No).
- 0x28114 GRP_SetColor(0xcccccc); 0x2812e GL_DrawString("KEY_STR_8"
  [rodata 0x75c0b], A[0x20]+(A[0x30]>>1), A[0x24]+(A[0x34]>>1), 4);
  0x28148 GL_DrawString("KEY_STR_9" [rodata 0x75c15],
  A[0x28]+(A[0x30]>>1), A[0x2c]+(A[0x34]>>1), 4) — textos de botón.
- Cursor de selección (0x2814c..0x28182): flag = (s8)*(u8*)0x10ede0
  (GOT 0x79238: ldr r3,[r3] @0x28154 -> 0x10ede0, ldrb+sxtb
  @0x28158-c). img = word@(*(GOT 0x792bc) + 0x18) (r5 = word@0x792bc
  = G2 0x11c7b4 cargado en 0x280ae; ldr r0,[r5,#0x18] @0x28156).
  - flag == 0 (botón 1): 0x28162-70: r1 = A[0x20]+A[0x30]-0x14,
    r2 = A[0x24]+A[0x34]-0xa, [sp] = flag = 0; r3 = 0 (queda del
    sxtb, flag==0).
  - flag != 0 (botón 2, @0x28172): r1 = A[0x28]+A[0x30]-0x14,
    r2 = A[0x2c]+A[0x34]-0xa, r3 = 0 (0x28180), [sp] = 0 (0x2817a).
  - 0x28182 GRP_DrawImage(img, r1, r2, 0, 0) en ambos caminos
    (3er y 4º arg = 0 verificado insn a insn).
- Retorno @0x28186. Pool 0x2818a..0x2819e.
- Nota: flag en 0x10ede0 = índice de botón seleccionado del popup
  (escrito por crystalEqupInvenQuestionPopupTouch/Key §28).

Estado: ENTENDIDO 1:1; RENDER-ONLY, sin port esta sesión (regla 4 [G]);
touch/key ya en §28. Sin golden nuevo (sin lógica de estado).

## 32. shopItemSet @ELF 0x65f80..0x665e0 (u302)

Port 1:1 en `shop.c` (`shop_item_set`, helper `shop_sis_block`) +
`shop.h` (hooks `fluctuant`/`decide_rate` en Shop). Trazado completo
insn a insn (capstone, Thumb).

### 32.1 Estructura

- Prólogo @0x65f80-0x66002: `budget_w = getRandom(2)` (bl 0x6baf4
  @0x65f86 → r7); **7** llamadas `getfluctuantNumber(1)` (bl 0x6bbd4):
  n1..n3 = (u8)(fl+4) → [sp+0x10/0x14/0x18] (bounds A/B1/B2), n4..n7 =
  (u8)(fl+3) → [sp+0x20/0x24/0x28/0x2c] (bounds B3/B4/B5/B6; el bound
  de A es (s8)n1 re-cargado @0x65ff8-0x66002 → [sp+0x34]).
  `shopItemReset()` (bl 0x65f00 @0x65fee). r6 = 0 @0x65ff6
  (categoría persistente entre bloques).
- GOT base r5 = W(0x66314) + pc 0x66000 = **0x79eb4** (misma zona
  u298/u301). Slots vía words relativos: 0x66318 (0xfffff89c) →
  0x79750 `reset_cnt_a`, 0x6631c → 0x79754 `reset_recs_a`,
  0x66320/0x665d8 → 0x79758 `reset_cnt_b`, 0x66324/0x665dc →
  0x7975c `reset_recs_b` (mismos slots u25).
- 8 bloques inline con cuerpo IDÉNTICO (hoisteado en `shop_sis_block`,
  sustitución documentada): id = `getItemIdInShop(cat, 0)` (bl
  0x65dd0); id<0 → fuera; scan dup (s16)rec[j][0]==id con j <
  (s8)*cnt (stride 0x6a); dup → fuera; `*budget > 0` Y
  `decideRunByRandomRate(0x50)` (bl 0x6bb80) == 0 → TAIL
  @0x66552/62/72/82/92/a2/b2/c2: nivel = decide(0x50)==0 ? 2 : 1
  (rsbs r2,r0,#0 / adcs r2,r0 / adds r2,#1), presupuesto -= 1; si no
  nivel 0 (movs r2,#0). `setItem(recs + (s8)idx*0x6a, id, nivel)`
  (bl 0x64230) con `adds r4,#1` DESPUÉS del cómputo del offset; idx
  = (u8)(idx+1); (*cnt)++ (byte). Contadores de loop u8 comparados
  como (s8).

### 32.2 Bloques

- A @0x66006 (armas, bound n1 = (s8)getRandom(2) ≤ 1 iter): cat =
  (s8)getRandom(4); jumptable de bytes EN 0x66018 (datos `08 02 04
  06`, helper bl 0x6e990 @0x66014, lr = 0x66018, target = (lr&~1) +
  2*tabla[idx] → 0x66028/0x6601c/0x66020/0x66024): MAPEO IDENTIDAD
  0..3; (u8)cat > 3 sin cambio (bhi 0x6602a).
- B1 @0x660cc (armas, bound n2): getRandom(3): 1→5, 2→6, 0→4.
- B2 @0x66190 (armas, bound n3): getRandom(2): 0→7, 1→8.
- Índice de colocación r4 armas compartido A/B1/B2 (arranca 0
  @0x65ffe). @0x6623a-4c: `budget_a = getRandom(2)` (r6, SIN (s8));
  r4 = 0.
- B3 @0x66250 (armaduras, bound n4): cat fijo 9. B4 @0x662ea (n5):
  0xa. B5 @0x66398 (n6, pools 2ª copia 0x665d8/dc): 0xb. B6
  @0x66432 (n7): 0xc. B7 @0x664c4: 0xd con bound REUSADO
  ([sp+0x14] = (s8)n7 sin re-carga desde 0x6642e hasta 0x66546).
  B3-B7 comparten budget_a e índice armaduras.
- Epílogo @0x665d2 sin valor de retorno. Caller real:
  updateDrawWar/zone paso 7 @0x55854.

### 32.3 Hooks y sustituciones

- `fluctuant` / `decide_rate` NULL → 0 (determinista, patrón
  get_random). cnt/recs NULL → bloque sin efecto (sustitución
  documentada del grupo reset_*).
- El asm llama 0x6bbd4/0x6bb80 DIRECTAMENTE (no vía env); los hooks
  permiten secuencia determinista en el golden.

### 32.4 Golden

`tests/shop_sis_golden.c` + `tests/shop_sis_test.py`: 9 escenarios ×
4 checks (36) — identidad jt, defaults/persistencia r6, mapeos
B1/B2, dup intra-bloque y contra recs previos, tails nivel 0/1/2 con
budget compartido (r7 armas / r6 armaduras), bounds via fl (+4/+3 y
wrap negativo −2+3=1), B6/B7 reusando n7, giis −1 global (ident 200
→ clamp r7=0x63/r4=0x5a). Hooks con scripts por CLI; getItemIdInShop
0x65dd0, item_set 0x64230 y shopItemReset 0x65f00 REALES del port.
Nivel observable en rec[0x12] (ids elegidos con ITEM_DATA[id*9+1]≤2
y check_equip≠0; ids 22..31 tienen b1=4 → tapado; dst[0x04] usa
rng_get real y no se compara).

Estado: PORTADO 1:1 + golden 36 checks verde.

## 33. setItem @ELF 0x64230..0x642c4 + setItemLevel @0x63bb0 — [C07] (u332, 2026-12-16)

La versión previa de este contrato (citada por el espejo
tests/shop_mvitem_test.py) decía "rama weapon NO escribe"; el binario
manda: la rama weapon SÍ escribe vía setItemLevel (fix de COORD en
5d72b62; re-verificado insn-a-insn aquí, capstone sobre el ELF):

- **setItem @0x64231** (dynsym, 148 B, 0x64230..0x642c4): firma
  `setItem(rec, id, level)`.
  1. r6 = getWeaponItemType(id) bl 0x63894 @0x6423a.
  2. r6 == -1 (`adds r0,r6,#1; beq` @0x64240-2) → camino genérico
     @0x64260-c2: rec[0] = id (strh @0x64268), rec[2] = 1 (strh
     @0x64260-2), rec[0x10] = 0 (@0x64276), strcpy(rec+0x2a,
     POOL_0x2d + 0x2d*id) @0x64278-7a (PLT strcpy 0x1ad28, pool via GOT
     0x792fc = 0xf69ad, "KEY_STR_753"-zone), rec[0x04] =
     *(u8*)(sp+4) nivel entrante (@0x6427e-88), rec[0x12] = ITEM_DATA
     [9*id+1] (tabla 0xeeaf0 via GOT 0x792e0, ldrb @0x642a2-8), y
     puesta a 0 de 0x06/0x08/0x0a/0x0c/0x0e/0x14-0x28 (strh/strb r6=0
     / r5=0, @0x64296-be).
  3. r6 != -1 (weapon) @0x64244-5a: wbase = *(GOT 0x795f0) (word
     @0x642c4, eff 0x795f0) + 0x1a*id (muls @0x64248, stride 26 de los
     records de arma); wtype = (s16)wbase[6] (ldrsh @0x64252-4);
     **setItemLevel(rec, id, level, wtype) bl 0x63bb0 @0x6425a** —
     la rama weapon ESCRIBE el record completo vía el sub-contrato
     setItemLevel; luego `b` al epílogo @0x6425e (sin tocar rec en
     setItem mismo).
- **setItemLevel @0x63bb1** (dynsym, 0x63bb0.., ≥0x300 B): rec[0] = id
  (strh @0x63bc4), rec[2] = 1 (@0x63bc6), rec[0x10] = wtype (@0x63bc0),
  strcpy(rec+0x2a, POOL_0x2d + 0x2d*id) @0x63bd8 (PLT strcpy 0x1ad28,
  pool via GOT base 0x79eb4 - 0xbb8 = 0x792fc) — y continúa con la
  lógica de nivel/estadísticas del arma (lee id de nuevo @0x63be2,
  tablas vía slots 0x79778/0x79a88...). El nivel entrante (r2) queda
  en [sp+8] @0x63bb8.

Conclusión [C07]: el espejo shop_mvitem_test k_weapon (15/15 desde
5d72b62) está ALINEADO con el binario: en la rama weapon el record se
escribe vía setItemLevel (nivel observable en rec[0x12] según ITEM_DATA),
y "NO escribe" solo valía para la via memcpy del caller (u106), no para
setItem. Este §33 cierra la revisión pedida; sin cambios de código.
