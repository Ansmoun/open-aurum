# Contrato: Tienda (shop) — BRAVO, sesion Agentics

Estado: **PORT UNIDAD 1 COMPLETO (shopKey, sesion 2026-12-01 ALFA)**. Fuente
de verdad: ELF (`tools/elfread.py` + desensamblado capstone, espacio ELF;
Ghidra = ELF + 0x10000). Port: `port/src/shop.{h,c}` + CLI `shop key` en
`port/src/main.c`; golden espejo independiente `tests/shop_test.py`
(45 casos VERDE). Unidades 2-5 (shopTouch/handleShopPopup/drawShopInventory/
drawShop) siguen PENDIENTES.

## 1. Funciones del sistema (INDEX.txt, espacio Ghidra)

| Funcion | Ghidra | ELF | lineas pdc |
|---|---|---|---|
| drawShopInventory | 0x56304 | 0x46304 | 185 |
| drawShop | 0x56928 | 0x46928 | 214 |
| shopKey | 0x56f00 | 0x36f00 | 406 |
| shopTouch | 0x57510 | 0x47510 | 314 |
| handleShopPopup | 0x57b5c | 0x47b5c | 126 |
| removeShopItem | 0x82840 | 0x72840 | 63 |
| moveItemShopToInven | 0x854dc | 0x754dc | 89 |
| getItemIdInShop | 0x85dd0 | 0x75dd0 | 71 |
| shopItemReset | 0x85f00 | 0x75f00 | 27 |
| shopItemSet | 0x85f80 | 0x75f80 | 309 |

AVISO: las direcciones de INDEX/Ghidra son ELF+0x10000. El rango ELF real de
shopKey es 0x36f00..0x374bc (prologue `push {r3-r7,lr}` verificado en bytes
b5 f8 @0x36f00). NO confundir con ELF 0x46f00 (otra funcion; ahi solo hay el
epilogo de un helper de precio con stride 0x96 y llamadas 0x69230/0x69736).

## 2. shopKey @ELF 0x36f00..0x374bc — mapa estructural (auditado 2026-12-01)

Firma (inferida del asm, a confirmar con callers): `shopKey(r0=unit*,
r1=out* (palabra escrita con ptr/flag en las ramas de accion), r2=?)`.
Mismos inputs de menu que CharInfoKey: `bkey = **0x1066f8` (u8),
`keycode = **0x1066f4` (word).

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
  idx*0x6a` (puntero al item elegido). `tab==2` -> 0x372c0: por
  `(s8)**0x11c918`: `==3` -> 0x372d4 (limites con `**0x11d9ef`, popup via
  `bl 0x2cba0(0x3e)`, `**0x10ea58 = idx*0x6a + **0x11d9f0`); `==4` ->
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

## 4. Pendiente (unidades 2-5)
1. shopTouch @ELF 0x47510 (314 lineas pdc).
2. handleShopPopup @0x47b5c (126).
3. drawShopInventory @0x46304 (185) y drawShop @0x46928 (214).
4. Alquimia: checkCraftAlchemy @0x383b0 / getCheckCraftAlchemy @0x384bc
   (si sobra tiempo).
5. Confirmar firma real de shopKey con los callers (loop de input del
   estado de tienda) al portar drawShop.
