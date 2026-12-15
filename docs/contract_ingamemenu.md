# Contrato: menú in-game M3, unidad 1 — changeInGameMenu

Direcciones: Ghidra; ELF = Ghidra − 0x10000. Ancla GOT usada por la función:
**0x79eb4** ELF (`r4 = word(ELF 0x2ce98) + 0x2cbbc = 0x79eb4`); slot =
`0x79eb4 + s32(word del pool)`, global = `word(slot)`.

Port: `port/src/ingamemenu.{h,c}`. Test: `tests/ingamemenu_test.py`
(espejo Python independiente + mini-extractor capstone de la plantilla;
285 checks). Fuera de alcance: network/cash shop.

## 1. Prólogo y jumptable (changeInGameMenu @0x3cbb0, ELF 0x2cbb0)

1. `prev = in_game_status; in_game_status = state; in_game_pre_status = prev`
   (globals 0x10edec/0x10edf0-adjacentes del bloque de status del juego).
2. `if ((unsigned)state > 0x25) return` (check `cmp; bhi` sobre el byte).
3. Dispatcher: `__gnu_thumb1_case_uhi` @ELF 0x6e9a4: `target = lr + entry*2`
   con `lr = 0x2cbd0` (retorno del `bl`). Jumptable @0x2cbd0, 38 entradas u16
   (estados 0x00..0x25). Targets ELF verificados (capstone):

| target ELF | estados | cuerpo |
|---|---|---|
| 0x2cc1c | 0x1c | popup init/select |
| 0x2cc48 | 0x0 | espejos + cae en 1 |
| 0x2cc86 | 0x1 | party/records setup |
| 0x2ccae | 0x2 | records setup |
| 0x2cd16 | 0x4 | |
| 0x2cd24 | 0x6 | init flags |
| 0x2cd4e | 0x7 | |
| 0x2cd84 | 0x9 | cae en 0x25 |
| 0x2cd9a | 0x25 | prep shop/gift, cae en 0xb |
| 0x2cdb6 | 0xb | |
| 0x2cdee | 0xc | |
| 0x2ce2a | 0xd | |
| 0x2ce5a | 0xe, 0x10 | cuerpo compartido |
| 0x2cf14 | 0x21, 0x22 | box/btn + plantilla S1 |
| 0x2d400 | 0x23, 0x24 | cuerpo compartido |
| 0x2d424 | 0x15 | dispatcher por (s8)0x11c918 |
| 0x2d4d6 | 0x16 | |
| 0x2d51c | 0x17 | |
| 0x2d544 | 0x18 | duplica cuerpo de 5 |
| 0x2d54a | 0x5 | |
| 0x2d55a | 0x1b | |
| 0x2d650 | 0xa, 0x1d | mini-cuerpo (swap de status) |
| 0x2d658 | 0x3, 0x8, 0xf, 0x11-0x14, 0x19, 0x1a, 0x1e-0x20 | default (epílogo) |

Epílogo @0x2d658: `pop {r0,r1,r4,r5,r6,pc}` (los pops de r0/r1 descartan los
args en stack del caller).

## 2. Plantilla S1 (cola 0x2cf5a..0x2d3f0)

88 checks i16 (`ldrsh`) sobre S1 @**0xbaa1a** (0xb0 bytes, offsets pares
0x00..0xae). Semántica: primer check fallido → cola de fallo @0x2d3f2:
`setGamePlayStatus(1)` (bl 0x22850, Ghidra 0x32850) +
`setGameStatusGameMenu(0x18)` (movs r0,#0x18; bl 0x29eac, Ghidra 0x39eac) +
return. Todos los checks pasan → `b 0x2d658` (epílogo, sin tocar globals).
Polaridad confirmada con la cola de fallo (bne/bEQ → 0x2d3f2).

Tabla de referencia (transcrita del binario; `None` = compara contra S1[0x00],
caso único del check 5):

```
(0x00,0x310) (0x02,5) (0x04,9) (0x06,0) (0x08,None)
(0x0a,0x0a) (0x0e,1) (0x0c,0x0f) (0x10,0x312) (0x12,1)
(0x14,9) (0x16,1) (0x18,0x319) (0x1a,1) (0x1c,9) (0x1e,1)
(0x20,0x31a) (0x22,1) (0x24,9) (0x26,0) (0x28,0x2ff)
(0x2a,1) (0x2c,9) (0x2e,0) (0x30,0x31c) (0x32,5)
(0x34,0x19) (0x36,1) (0x38,0x313) (0x3a,1) (0x3c,5)
(0x3e,0) (0x40,0x313) (0x42,8) (0x44,0x26) (0x46,1)
(0x48,0x316) (0x4a,1) (0x4c,0x0f) (0x4e,0) (0x50,0x317)
(0x52,1) (0x54,0x0a) (0x56,0) (0x58,0x318) (0x5a,1)
(0x5e,0) (0x5c,8) (0x60,0x314) (0x62,7) (0x64,0x19)
(0x66,1) (0x68,0x315) (0x6a,0x14) (0x6c,0x23) (0x6e,0)
(0x70,0x31d) (0x72,1) (0x74,9) (0x76,0) (0x78,0x31e)
(0x7a,1) (0x7c,9) (0x7e,0) (0x80,0x31f) (0x82,0x0a)
(0x84,0x13) (0x86,0) (0x88,0x320) (0x8a,1) (0x8c,0x28)
(0x8e,1) (0x90,0x321) (0x92,1) (0x94,0x19) (0x96,0)
(0x98,0x322) (0x9a,1) (0x9c,0x19) (0x9e,0) (0xa0,0x323)
(0xa2,1) (0xa4,0x19) (0xa6,0) (0xa8,0x324) (0xaa,1)
(0xae,1) (0xac,0x32)
```

NOTA el orden del binario: 0x5a/0x5e antes de 0x5c, y 0xae antes de 0xac
(el compilador reordenó; el port replica ese orden exacto). Las constantes
0x310..0x324 provienen del pool inline 0x2d28c..0x2d2b4 (saltado por un
`b 0x2d2b8`); el resto son immediates o pool 0x2d290-0x2d2b4. El extractor
de `tests/ingamemenu_test.py` re-valida esta tabla contra el ELF en cada
ejecución (88/88).

En el port, la tabla estática vive en `ingamemenu.c`
(`{off, val}` con `val = -1` = compara contra S1[0x00]). Si `m->s1 == NULL`
→ fallo conservador (misma cola de fallo), documentado como decisión.

## 3. Casos con semántica de estado (evidencia ELF)

- **Caso 0** (@0x2cc48): 4 espejos u16: `0x11c586=0x11c59c`,
  `0x11c584=0x11c596`, `0x11c582=0x11c590`, `0x11c580=0x11c58a`;
  `g_10ea3e=0`; `g_10e98b=0`; cae en caso 1.
- **Caso 1** (@0x2cc86): `g_10ea3e=3`; `g_10eddc=0`;
  `if ((s16)(hero+0x13e) >= 0) g_10eddc=1 else return`;
  cola: `setButtonInfoIndex(0)` + `setDrawItemInfoStartY2(0x3e)`;
  `*(int*)0x10ea58 = 0x11e872 + 0x6a*(s8)g_10ea3e`.
- **Caso 2** (@0x2ccae): análogo con base 0x123b4a e índice `g_10ea51=0`;
  `g_10eddc=1` ANTES del check; `0x11d9f0`/records vía `g_10ea58`.
- **Caso 4** (@0x2cd16), **6** (@0x2cd24): init → todo 0 y return;
  no-init → `g_10ea3d = g_10ea3c = (byte)init`, `g_10ea3e = g_10e98a`.
- **Caso 5** (@0x2d54a; 0x18 duplica el cuerpo): setup de pestaña.
- **Caso 7** (@0x2cd4e), **0xb** (@0x2cdb6), **0xc**, **0xd**: selección y
  flags (ver port/src/ingamemenu.c, cada bloque con su addr citada).
- **Caso 0xe/0x10** (@0x2ce5a): cuerpo compartido.
- **Caso 0x15** (@0x2d424): dispatcher por `(s8)g_11c918`:
  `==3` → check `(s8)g_11d9ef > 0`, `g_10eddc=1`, ptr=`0x11d9f0`;
  `==4` → check `(s8)g_11ccad > 0`, `g_10eddc=1`, ptr=`0x11ccae`;
  else → `g_11c944 = g_11c938`, check `(s8)g_11c941 > 0`, `g_10eddc=1`;
  común: `setButtonInfoIndex(0)` + `setDrawItemInfoStartY2(0x3e)`.
- **Caso 0x1b** (@0x2d55a): `ptr = 0x11ebc4 dirección si (s16)g_11ebc4 >= 0`.
- **Caso 0x1c** (@0x2cc1c): `if (init) { g_10ea3e=0; g_10ea3d=0; }
  else g_10ea3e = g_10e98a; setPopupType(0); g_10eddc=0`.
- **Casos 0x21/0x22** (@0x2cf14): `if (init) setSelectIndex(0)`;
  `setBoxUIInfo(0, 0, SCRWIDTH, SCRHEIGHT)`;
  `setButtonUIBaseInfo(0x10, 0x3a, (SCRWIDTH>>1)-0x12, 0x3f, 6, 8)`;
  `if (status == 0x21) S2[0] = 0` (S2 @0x10e988); luego plantilla S1.
- **Caso 0x25** (@0x2cd9a): `g_10ea3d=0`;
  `g_10ea3c = (u8)(*(u32*)(0x10fe1c+8) + 2)` (global @0x10fe24, sin doble
  indirección); `g_10fdd9=0`; cae en 0xb.
- **Caso 9 → 0x25 → 0xb** y **0xa/0x1d** (@0x2d650): fall-throughs
  replicados.
- **Default** (12 estados): solo prólogo/epílogo (swap de status).

## 4. Helpers UI (GOTs locales, patrón `ldr rX,[pc,#i]` + `add rX,pc`)

| helper | ELF | semántica 1:1 |
|---|---|---|
| setBoxUIInfo | 0x28cd0 | box = {w, h, cx, cy, x, y} (6 ints; índice [i] = offset byte 0x00+4*i del original) |
| getBoxUIInfo | 0x28cf4 | lee de 0x10eac0 |
| setButtonUIBaseInfo | 0x28d00 | 9 ints, a5/a6 del stack |
| setButtonUIInfoByBoxInfo | 0x28d2c | `t = w + a5; prod = h*t; btn[3] = box[5] - ((prod-a5)>>1); btn[4] = box[4] - (x>>1); btn[5] = box[4]` (`muls r2,r3,r2` @0x28d3e) |
| setSelectIndex | 0x28d70 | → 0x10ea98 |
| setButtonInfoIndex | 0x29b5c | → 0x10eb04 |
| setDrawItemInfoStartY | 0x29e04 | → 0x10eaf8 |
| setDrawItemInfoStartY2 | 0x2cba0 | → 0x10eaf0 |
| setItemInfoTotalLine | 0x2d958 | → 0x10eaf4 |
| setSendGiftInvenIndex | 0x1efc4 | → 0x106404 (escritura pura, sin red) |
| initSendGiftPhoneNumber | 0x1ef0c | `0x106474[0]=0; 0x106473=0` |

Convención box/btn: array de ints; índice [i] = offset de byte 0x00+4*i del
original (box[2] = box+0x08, btn[5] = btn+0x14, etc.).

## 5. Hooks (sistemas aún no porteados)

- `set_popup_type` (setPopupType, usada por caso 0x1c): si NULL, se registra
  en `m->popup_type` y no se propaga (decisión conservadora documentada).
- `check_free_power_dungeon` (caso 1 y afines): stub del golden devuelve el
  valor inyectado `d0`.
- `search_item_from_inven`: `-1` = NULL; si no, buffer con u16 @+2.
- Pantalla: `SCRWIDTH=0x1ec190=480`, `SCRHEIGHT=0x1ec18c=320`;
  `screen_a=0x1ec188` (H/ancho=480), `screen_b=0x1ec184` (V/alto=320)
  según docs/globals.md (AREA struct del popup usa [0]=H como x0).

## 6. AVISOs / PENDIENTEs

- **AVISO**: `screen_a`/`screen_b` (480/320) tomados de docs/globals.md; no
  re-verificado en runtime (necesitaría el loader de settings).
- **AVISO**: `g_10fe24` (contenido de `*(u32*)(0x10fe1c+8)`) sin identificar
  con un sistema nominal; se porta como campo int del env.
- **PENDIENTE**: los 21 cuerpos cubren todos los targets de la jumptable;
  los estados default (12) solo hacen el swap de status — verificado contra
  el epílogo 0x2d658.
- **PENDIENTE**: subcomando CLI `ingamemenu` en port/src/main.c se añadirá
  tras el push de ALFA de su subcomando `skill` (#17 reclama main.c otra
  vez para unidad 3 misiles; el golden no lo necesita, patrón
  tests/*_golden.c). Inserción pactada: DESPUÉS de los bloques combo y
  skill de ALFA.

## 7. Unidad 2: inGameMenuCharInfoKey @0x40738 (ELF 0x30738..0x308cc)

Port 1:1 en `ingamemenu_charinfo_key` (port/src/ingamemenu.c). Prologo
`push {r0,r1,r2,r4,r5,lr}`; epilogo @0x308cc (pop). Gates: **(0x1066f8)
bKey (ldrb+cmp @0x30742..46, 0 -> epilogo) y **(0x1066f4) keyCode (ldr
@0x3074e). Dispatch por arbol de adds/beq @0x30750..0x30798:

| keyCode | target ELF | semantica |
|---|---|---|
| -1 / 0x32 | 0x3079a | a3e (0x10ea3e) izq: 0 -> 3, si no -1 (u8) |
| -2 / 0x38 | 0x307a6 | a3e der: 3 -> 0, si no +1 (u8) |
| -3 / 0x34 | 0x307b6 | e98b (0x10e98b) izq: 0 -> 2, si no -1 (u8) |
| -4 / 0x36 | 0x307c8 | e98b der: 2 -> 0, si no +1 (u8) |
| -5 / 0x35 | 0x307e0 | gasto de punto de stat (case D) |
| -0x10 / 0x30 | 0x3083c | case E de tab (0x10ea3f) |
| resto | 0x308cc | epilogo, sin efecto |

Los wraps usan lsls/lsrs #0x18 (u8) @0x307d8..da.

### 7.1 Case D: gasto de punto @0x307e0

1. `play(0x1b, 0)` (bl 0x58a20 @0x307e4; r1 = 0 @0x307e0).
2. base = *(0x11181c) (ldr @0x307ec); lider = *(int*)base (ldr r2,[r3]
   @0x307ec); pts = *(int*)(lider + 0xc0) @0x307f0..f2; `ble` si pts <= 0.
3. (s8)a3e con `cmp r0,#3; bhi` @0x307fe..02 (ldrsb @0x307fe): solo 0..3.
4. Dispatch case_uqi (bl 0x6e990 @0x30806, lr = 0x3080a): la TABLA de
   bytes esta en ELF 0x3080a..0d = `02 04 06 08` (los `lsls r2,r0,#0x10` /
   `lsrs r6,r0,#0x20` que muestra capstone en 0x3080a..0d SON la tabla, no
   codigo). Targets: 0x3080e/12/16/1a -> pools 0x11c59c/596/590/58a.
5. Cap: (s16)\*stat con `cmp r0,r3` @0x30824, r3 = 399 (0x18f, pool
   0x308e8 cargado @0x30804 ANTES del bl; case_uqi preserva r3): si > 399
   -> epilogo.
6. Si pasa: \*stat = u16(\*stat + 1) (adds r5,#1 @0x3082a, strh @0x30830);
   \*(int*)(lider+0xc0) = pts - 1 (subs r1,#1 @0x3082e, str @0x30834);
   `reset_my_stat(lider)` (adds r0,r2,#0 @0x30832, bl 0x5d174 @0x30836:
   la firma original recibe la unit lider en r0).

### 7.2 Case E: tab @0x3083c

- r1 = (s8)\*tab (lsls/asrs @0x30842..44) en toda la entrada del caso.
- tab == 0 (@0x30848 beq 0x30850): compara 4 pares (s16) ldrsh+cmp
  @0x30850..9e: (c586,c59c), (c584,c596), (c582,c590), (c580,c58a).
  - Todos iguales -> `changeInGameMenu(0x1c)` (movs r0,#0x1c @0x308b8, bl
    0x2cbb0 @0x308ba). **r1 = (s8)tab = 0** en esta rama (el valor de r1
    que llega al bl es el fijado en 0x30842..44; tab == 0 aqui) -> port
    llama `ingamemenu_change(m, 0x1c, 0)`.
  - Si no -> `setPopupInfo` (bl 0x2b334 @0x308b2): r0=0, r1=-1 (rsbs r1,
    r1,#0 @0x308a6), r2 = string rodata 0x75ed2 ("KEY_STR_1955"; add r2,pc
    @0x308aa con pool 0x30910 = 0x45624), r3 = 0xfff9d7 (pool 0x30914),
    sp[0] = -1, sp[4] = 4.
- (s8)tab == 2 (@0x3084a cmp, bne 0x308c4): \*tab = 0 (movs r2,#0; strb
  @0x308c0..c2).
- (s8)tab resto: sin escritura.
- TODAS las ramas terminan en `play(0x1c, 0)` (movs r0,#0x1c; movs r1,#0;
  bl 0x58a20 @0x308c4..c8) y epilogo.

### 7.3 Hooks y registros (unidad 2)

- `play(id, flag)` @0x68a20 (Ghidra), `reset_my_stat(unit)` @0x6d174,
  `set_popup_info(a,b,str,c,d,e)` @0x3b334 (d,e por pila). Si el hook es
  NULL el port no lo invoca, pero los registros `play_count` /
  `last_play_*` / `reset_stat_count` / `last_reset_unit` /
  `popup_info_*` se actualizan SIEMPRE (el asm hace los bl
  incondicionalmente; el golden mira los registros).
- `INGAMEMENU_STR_KEY_1955` = 0x75ed2 (addr ELF de rodata; el port pasa
  esa direccion como puntero simbolico).
- Inyectables: `bkey_1066f8` (ptr a byte), `keycode_1066f4` (ptr a int),
  `unit_index_11181c` (ptr a word cuyo [0] es el lider).

### 7.4 AVISOs (unidad 2)

- **AVISO**: slots **(0x1066f8) / **(0x1066f4) / 0x11181c son validos
  siempre en el original; el port devuelve sin efecto si son NULL (estado
  inalcanzable en el binario; evita UB).
- **AVISO**: `changeInGameMenu(0x1c)` recibe r1 = valor residual = (s8)tab
  = 0 (ver 7.2); si el init real importara, revisar con el draw/touch.
- **PENDIENTE**: drawInGameMenuCharInfo @0x3fc08 (ELF 0x2fc08) e
  inGameMenuCharInfoTouch @0x40918 (ELF 0x30918) no porteados todavia.

## 8. Unidad 3: inGameMenuCharInfoTouch @0x40918 (ELF 0x30918..0x30986)

Port 1:1 en `ingamemenu_charinfo_touch` (port/src/ingamemenu.c). Prologo
`push {r0,r1,r4,r5,r6,lr}`; epilogo @0x30986 (pop).

- `r4 = *(0x1066d0)` (struct touch del motor) via `bl 0x22e24` @0x3091a
  (helper @0x22e24: devuelve el contenido del slot GOT 0x7932c).
- estado = (touch[0x10] != 0) via `bl 0x22d60` @0x30920 (ldrb @0x22d66,
  subs/sbcs @0x22d68..6a); si != 0 -> epilogo (bne @0x30926).
- `isTouchInBox` @0x22fac (ELF) portado 1:1 como `touch_in_box` estatico:
  caja INCLUSIVA en los 4 bordes, incluido el truco de signo
  `lsrs r0,r1,#0x1f` / `asrs r2,r3,#0x1f` / `adcs r0,r2` @0x22fc4..cc y
  enmascarado u8 @0x22fce..d0. Args: (x, y, x0, y0, w, h) con w/h en
  pila (sp[0xc]/sp[0x10]).
- **hit1** @0x30936: caja (0, 0xb4, 0x8c, 0x8c) (boton + stat). Si hay
  hit: pts = *(int*)(lider+0xc0) via \*\*0x79318 @0x30942..48; `ble`
  @0x3094c si <= 0 -> epilogo; si no `setPopupType(0x1d)` (movs r0,#0x1d
  @0x3094e, bl 0x29e14 @0x30950) y `play(0x1b, 0)` (r1 = r6 = 0
  @0x30956).
- **hit2** @0x3096e: caja (scrwidth - 0x29, 0, 0x28, 0x28) (cerrar;
  scrwidth = \*(0x1ec190) via GOT 0x791f8 @0x30962, `subs r2,#0x29`
  @0x3096a). Si hay hit: `changeInGameMenu(0x1c, 0)` (movs r0,#0x1c
  @0x30976, r1 = r5 = 0 EXPLICITO, bl 0x2cbb0 @0x3097a) y `play(0x1b,0)`
  (r1 = r5 = 0 @0x30980).
- Sin hit: epilogo, sin efecto.

AVISOs:
- **AVISO**: `0x1066d0` (struct touch) no estaba documentada en
  globals.md; se porta como inyectable `touch_1066d0` (x @+0, y @+4,
  byte estado @+0x10). Los helpers 0x22e24/0x22d60 se inlinean leyendo
  esa struct (derivan del mismo slot 0x7932c).
- **AVISO**: el gate de estado `touch[0x10] != 0 -> return` implica que
  el original procesa el tap cuando el byte de estado es 0; el nombre
  real del campo (pulsado / consumido / soltado) no se verifica.
- **PENDIENTE**: drawInGameMenuCharInfo @0x3fc08 (ELF 0x2fc08) no
  portado (draw-heavy); drawItemIcon sobre ITEM_DATA idem.

## 9. drawStatUpgrade @0x30990 (ELF) — pantalla de reparto de puntos de stat — u187 (CERRADO trazado 1:1, sin port)

`void drawStatUpgrade(void)` (capstone 0x30990..0x30c2e completo, sin case tables; caller: gameMenuPaint 0x421de). CX = \*(0x1ec188), CY = \*(0x1ec184) (GOT base r4 = 0x3099a + lit 0x49518 @0x30c30 = 0x79eb4). Héroe = \*unitIndex (0x11181c, \*[GOT 0x79318]; líder). tmpBuffer = 0x10675c (\*[GOT 0x7922c], verificado).

1. **Caja** (0x309b6): `drawGameUIBox (0x61670)(CX+0xa, CY−0x78, 0xdc, 0xf0, 0, 0)`.
2. **Título** (0x309ba..0x309d2): `GRP_SetColor (0x69228)(0xf97968)`; `GL_DrawString (0x6c414)("STAT POINT" @0x75edf, CX+0x42, CY−0x5d, 3)`.
3. **Puntos disponibles** (0x309d6..0x30a00): `GRP_SetColor(0xf1cf0c)`; `sprintf(tmpBuffer, "%d" @0x74e30, *(s32*)(lider + 0xc0))`; `GL_DrawString(tmpBuffer, CX+0xc3, CY−0x5d, 4)`.
4. **Iconos de punto** (loop 0x30a16..0x30a46): `y = CY−0x43`; while `y != CY+0x55` (paso 0x26, 4 iteraciones): si `*(s32*)(lider+0xc0) > 0` → `GRP_SetScale (0x69240)(3)` + `GRP_DrawImageEX (0x69736)(\*(u32*)(gamePlayingImg (0x11c670) + 0x88), CX+0xaf, y, 0, 0)`.
5. **Filas de stat** (loop do-while 0x30a58..0x30a92, 4 iteraciones): `GRP_SetScale(3)` + `GRP_DrawSubImageEX (0x69668)(CX+0x2b, CY−0x45 + i*0x26, 0x14, 0x14, img=\*(u32*)(gamePlayingImg + 8 + 0x7c) = \*(gamePlayingImg+0x84), [sp+4] = i*0x14)` — sub-rect y-offset i*0x14 sobre una tira; condición de salida sobre el offset: `while (offset += 0x14) != 0x50` (QUIRK: compara el offset absoluto, no CY).
6. **Etiquetas** (0x30a94..0x30aea, color blanco 0xffffff): `GL_DrawString("STR" @0x75eea, CX+0x5a, CY−0x42, 0)`; `"DEX" @0x75eee` en CY−0x1c; `"INT" @0x75ef2` en CY+0xa; `"VIT" @0x75ef6` en CY+0x30 (x = CX+0x5a en las 4).
7. **Valores** (×4, 0x30aee..0x30bd6): por stat: `v2 = (u16)\*heroX2` (heroStr2 0x11c59a / heroDex2 0x11c594 / heroInt2 0x11c58e / heroVit2 0x11c588); `(s16)v2 > 0` → `GRP_SetColor(0xd5d73d)` (amarillo); `== 0` → `GRP_SetColor(0x2c99bd)`; luego `sprintf(tmpBuffer, "%d", (s16)\*heroX)` (heroStr 0x11c59e / heroDex 0x11c598 / heroInt 0x11c592 / heroVit 0x11c58c) + `GL_DrawString(tmpBuffer, CX+0xa0, misma_y_que_la_etiqueta, 2)`.
8. **Botones** (0x30bda..0x30c28): `img = \*(u32*)(gamePlayingImg + 0xc0)` (0x11c730); `GRP_DrawImage (0x6964a)(img, CX+0x49, CY+0x55, 1, 0)`; `GRP_SetColor(0x443419)`; `GL_DrawString("KEY_STR_2038" @0x75efa, CX+0x49, CY+0x59, 1)`; `GRP_DrawImage(img, CX+0xa7, CY+0x55, 1, 0)`; `GL_DrawString("KEY_STR_2039" @0x75f07, CX+0xa7, CY+0x59, 1)`.

**Global no documentada**: líder+0xc0 = puntos de stat disponibles del héroe (word; ya citado en globals.md fila 0x11181c como "pts"). Strings verificados con elfread: 0x75edf "STAT POINT", 0x74e30 "%d", 0x75eea/0x75eee/0x75ef2/0x75ef6 STR/DEX/INT/VIT, 0x75efa/0x75f07 KEY_STR_2038/2039.

Slots de valores (verificados): heroStr2 \*[0x797a8], heroStr \*[0x795f4], heroDex2 \*[0x797ac], heroDex \*[0x795f8], heroInt2 \*[0x797b0], heroInt \*[0x795fc], heroVit2 \*[0x797b4], heroVit \*[0x79600].

## 10. statUpgradeTouch @0x30cb0 (ELF 0x30cb0..0x30e5a) — touch del reparto de puntos — u188 (CERRADO trazado 1:1, sin port)

`void statUpgradeTouch(void)` (capstone 0x30cb0..0x30e5a completo, sin case tables; PDC 63892-64060 congruente). Caller: `gameMenuPaint` (despachador por tipo de popup; PDC xref @0x421e2, llamada indirecta/tabla — no hay `bl` directo a 0x30cb0 en .text, verificado por barrido; gameMenuPaint ejecuta `drawStatUpgrade(); statUpgradeTouch()` en el caso del popup de stats). GOT base r4 = 0x30cc0 + lit 0x491f2 @0x30e5c = **0x79eb4** (la habitual).

Prólogo (0x30cb4..0x30cd6): `getTouchEvent (0x22e24)()` → r5 = ptr struct touch (x @+0, y @+4); CX = \*(0x1ec188) (\*[GOT 0x79210]) → [sp+0x10]; CY = \*(0x1ec184) (\*[GOT 0x79214]) → [sp+0x18]; `readyTouchPress (0x22d60)()` ≠ 0 → return (touch no listo).

**Loop 1 — celdas de stat (0x30cd8..0x30d58, i = r6 = 0..3):** rect `closePointToRect (0x22fac)(touch.x, touch.y, CX+0x23, CY−0x46 + i*0x26, 0x1e, 0xaa)` (x constante CX+0x23, y arranca CY−0x46 y suma 0x26 por iteración; resultado también guardado en [sp+0x14] CADA iteración). Sin hit → i++, siguiente. Con hit:

1. líder = \*unitIndex ([0x11181c], \*[GOT 0x79318]; héroe). Si `*(s32*)(líder+0xc0)` (puntos disponibles, word) ≤ 0 → return.
2. Slot de stat por i (switch 0x30d14..0x30d2c, lits @0x30e70/74/78/7c): **i=0 (default) → heroStr1 0x11c59c** (\*[GOT 0x79708]); **i=1 → heroDex1 0x11c596** (\*[0x79710]); **i=2 → heroInt1 0x11c590** (\*[0x79718]); **i=3 → heroVit1 0x11c58a** (\*[0x79720]). Mismo orden STR/DEX/INT/VIT que las etiquetas de drawStatUpgrade §9.
3. Si `(s16)*stat > 399` (lit @0x30e6c = 399) → return. QUIRK: el incremento se permite con valor ≤ 399, así que el máximo alcanzable es **400**.
4. `*(líder+0xc0) -= 1`; `*stat += 1` (store u16); `resetMyStat (0x5d174)(líder)` (r0 = líder, se mantiene desde el paso 1); `play (0x58a20)(0x1e, 0)` (r0 = 0x1e, r7 del ancho del rect reutilizado @0x30d48); return.

**Loop 2 — solo si las 4 celdas fallan (i llega a 4, cae a 0x30d5a).** A este punto [sp+0x14] = 0 (resultado del último test, i=3).

- **Botón A (izquierdo, zona KEY_STR_2038, 0x30d5a..0x30db4):** rect `closePointToRect(touch.x, touch.y, CX+0x21, CY+0x50, 0x23, 0x50)`. Con hit: 4 copias u16 tempHeroX ← heroX1 (orden ASM 0x30d7a..0x30daa): **tempHeroStr 0x11c586** (\*[GOT 0x7970c]) ← heroStr1 0x11c59c; **tempHeroDex 0x11c584** (\*[0x79714]) ← heroDex1 0x11c596; **tempHeroInt 0x11c582** (\*[0x7971c]) ← heroInt1 0x11c590; **tempHeroVit 0x11c580** (\*[0x79724]) ← heroVit1 0x11c58a (mismos pares stat/espejo que changeInGameMenu @0x3cbb0, globals.md fila 0x11c580). Luego `setPopupType (0x29e14)([sp+0x14])` = setPopupType(0) — QUIRK: el compilador reutiliza el slot del loop 1, cuyo valor aquí es siempre 0; y `play(0x1c, [sp+0x14])` = play(0x1c, 0). Return.
- **Botón B (derecho, zona KEY_STR_2039, 0x30db6..0x30e52):** rect `closePointToRect(touch.x, touch.y, CX+0x7f, CY+0x50, 0x23, 0x50)` (touch recargado con `ldm r5!, {r0,r1}` — r5 avanza, sin consecuencia). Sin hit → return. Con hit (r6 = 1):
  1. líder = \*unitIndex; r5 = líder+0xc0.
  2. Devolución de puntos + aplicación (0x30dd0..0x30e44), por stat en orden Str/Dex/Int/Vit: `diff = (s16)heroX1 − (s16)tempHeroX` (leído ANTES de sobrescribir); `heroX1 = tempHeroX` (store u16); acumula. Al final `*(s32*)(líder+0xc0) = puntos + diffStr + diffDex + diffInt + diffVit` (0x30e42).
  3. `resetMyStat(líder)` (0x30e46).
  4. `setPopupType(r6)` = setPopupType(1) @0x30e4c — pasa el resultado del rect (1) como tipo de popup (el despachador de gameMenuPaint sale del popup de stats).
  5. `play(0x1c, r6)` = play(0x1c, 1) @0x30e54.

**Interpretación (HIPÓTESIS, verificar por A/B visual según contract_jni.md):** botón A (KEY_STR_2038) = guardar/replicar el reparto pendiente en los espejos temp (estado previo a confirmar); botón B (KEY_STR_2039) = confirmar: aplica los valores guardados en temp a los pendientes heroX1 y devuelve a puntos la diferencia (los puntos que ya no estén invertidos). El texto real de KEY_STR_2038/2039 depende de la tabla de localización (no resuelto offline). Los heroX1 son los valores pendientes que consume resetMyStat para recomputar heroX/heroX2 (§7-§9).

Slots verificados por lectura GOT (todas apuntan a 0x11c58x-0x11c59x, regiones ya documentadas en globals.md): heroStr1 \*[0x79708]→0x11c59c, heroDex1 \*[0x79710]→0x11c596, heroInt1 \*[0x79718]→0x11c590, heroVit1 \*[0x79720]→0x11c58a, tempHeroStr \*[0x7970c]→0x11c586, tempHeroDex \*[0x79714]→0x11c584, tempHeroInt \*[0x7971c]→0x11c582, tempHeroVit \*[0x79724]→0x11c580. closePointToRect 0x22fac verificado: containment 2D, devuelve 0/1 (u8). Constante 399 @0x30e6c.

## 11. Accesores de scroll/líneas de item-info — u194 (CERRADO trazado 1:1, sin port)

Cinco accesores de 16 B (`ldr r3,[pc,#8]; add r3,pc; ldr r3,[r3]; ldr/str r0,[r3]; bx lr`),
todos verificados capstone + readelf .dynsym. Patrón de dirección: `add r3, pc`
con pc = addr+4 SIN alinear (regla verificada); pool a 0x800/0x808 del literal.

| función | ELF | GOT slot | global | operación |
|---|---|---|---|---|
| setDrawItemInfoStartY | 0x29e04 (ya PORTADA) | \*[0x793d8] → 0x10eaf8 | m_nScrollStartY (4 B) | \*(0x10eaf8) = r0 |
| getDrawItemInfoStartY | 0x2cb90 | \*[0x79694] → 0x10eaf8 | m_nScrollStartY | return \*(0x10eaf8) |
| setDrawItemInfoStartY2 | 0x2cba0 (ya PORTADA) | \*[0x796f4] → 0x10eaf0 | m_nScrollStartY2 (4 B) | \*(0x10eaf0) = r0 |
| getDrawItemInfoStartY2 | 0x2d948 | \*[0x796f4] → 0x10eaf0 | m_nScrollStartY2 | return \*(0x10eaf0) |
| setItemInfoTotalLine | 0x2d958 | \*[0x79780] → 0x10eaf4 | m_nItemInfoTotalLine (4 B, .dynsym #1015) | \*(0x10eaf4) = r0 |
| getItemInfoTotalLine | 0x2d968 | \*[0x79780] → 0x10eaf4 | m_nItemInfoTotalLine | return \*(0x10eaf4) |

Callers (barrido BL completo, fórmula S/I1/I2/imm10/imm11 verificada contra
bl 0x29e04 @0x353c8):

- `setDrawItemInfoStartY` (0x29e04): 0x29e60, 0x2da28, 0x2dc0e, 0x2de90,
  0x2e0ca, 0x351a2, 0x353c8, 0x3562c, 0x358c8, 0x372ac, 0x3c666.
- `getDrawItemInfoStartY` (0x2cb90): 0x2d99a, 0x2db3a, 0x2dc60, 0x2dec4,
  0x2e102, 0x2e91c, 0x35102.
- `setDrawItemInfoStartY2` (0x2cba0): 0x2ccfe, 0x2d5b4, 0x359d2, 0x35b52,
  0x35c60, 0x35dba, 0x35ee8, 0x360f6, 0x372f6, 0x3732c, 0x37376, 0x37600,
  0x376f4, 0x37916, 0x37a50, 0x3c938, 0x3c9be, 0x3ca6e, 0x3cbac.
- `getDrawItemInfoStartY2` (0x2d948): 0x2e9fe, 0x2f254, 0x35946.
- `setItemInfoTotalLine` (0x2d958): 0x2e904, 0x2f23c.
- `getItemInfoTotalLine` (0x2d968): 0x2d994, 0x2db32, 0x2dc5a, 0x2debe,
  0x350fc, 0x35940.

CORRECCIÓN a trazados previos de u130: la cola de inGameMenuSkillTreeKey
@0x353c8 llama a `setDrawItemInfoStartY` (0x29e04 → 0x10eaf8), NO a
setDrawItemInfoStartY2 como decía la nota original de la fila 0x351fc de
SUBSISTEMAS (verificado capstone: bytes f4f7 1cfd → 0x29e04).

NOTA: para el port, la pareja scroll1/scroll2 es el start-Y del panel de
item-info según pestaña (1 = inventario principal, 2 = equip/cash), y
m_nItemInfoTotalLine el alto en líneas usado por los drawItemInfo
(0x2e9fe..0x2f254 son el cluster de draw del popup de item-info).

## 12. Mini-helpers (6 funciones, 4–16 B) — u197 (CERRADO trazado 1:1, sin port)

| función | ELF | semántica 1:1 | callers (barrido BL) |
|---|---|---|---|
| getButtonInfoIndex | 0x29b6c (16 B) | `return \*(int\*)0x10eb04` — par de setButtonInfoIndex 0x29b5c (§4); slot 0x79684 | 0x350f6 (buttonInfoWindowKey), 0x35a7e |
| getVibLevel | 0x58c7c (4 B) | `return 100` — constante 0x64 (stub de vibración al 100%) | 0x22962 |
| getLargeDirection | 0x60d9c (6 B) | `return (s8)((r0 << 25) >> 25)` — sign-extend de 7 bits (lsls/asrs) | 0x4746c |
| getIndexFromPosY | 0x60e80 (14 B) | `return (r2 \* (r0 − r1)) / r3` — división con signo C vía __divsi3 0x6e9b8 (args r0..r3); SIN callers BL (barrido vacío: probablemente invocada por puntero o solo de registro) | — |
| getSubImageStringLength | 0x61e74 (14 B) | wrapper tail-call: `GL_GetSubStringWidth (0x6c384)(r0, r1, r2, stackarg=0, r3=0xe)` — push {r0,r1,r2,lr} + `str r3(0),[sp]` (5º arg en pila = 0) + r3 = 0xe (alto de sub-imagen/fuente 14) | 0x62522, 0x62598 |
| getAudioChanelType | 0x6c0da (12 B) | `return (r0 > 12) ? 1 : 0` — tipo de canal de audio según id | 0x58a9a (dentro de play 0x58a20), 0x6c152 |

## 13. Pantalla HELP (drawInGameMenuHelp 0x3eb28) + drawGameInfo 0x3ea84 + drawMainMenuHelp 0x3ecb0 — u241 (CERRADOS trazado 1:1, sin port)

dynsym: drawInGameMenuHelp #1240 (0x3eb29, 392 B), drawGameInfo (0x3ea85,
164 B), drawMainMenuHelp #? (0x3ecb1, 392 B — espejo del Help in-game).
GOT anchor común r4/r5/r7 = **0x79eb4** (pool+add pc verificado en las
tres). Caller drawInGameMenuHelp (blsweep): ÚNICO bl @0x427dc, dentro de
openPaint 0x40ccc (PORTADA, estado 0x17 del jumptable: secuencia
bl drawInGameMenuSetSystem 0x41f80 @0x427d8 → bl drawInGameMenuHelp
@0x427dc → bl 0x36218/0x36194/0x4349c @0x427e0-e8 → bl 0x1ecb8 @0x427ec,
con gates previos sobre r4==4/6/0 de gameMenuPaint). Caller
drawMainMenuHelp: ÚNICO bl @0x40dca, en openPaint estado Help del menú
principal: bl drawMainMenuHelp @0x40dca → bl mainMenuHelpTouch 0x2a238
@0x40dce → bl 0x2a1ac @0x40dd2 → epílogo (gate r6+0xfffff384 byte==0 →
setPopupType 0x29eac(0x17) @0x40dae-b4). Caller drawGameInfo: 2 BL —
@0x3ebb8 (drawInGameMenuHelp, página '$' idx2==0x24) y @0x3ed7a
(drawMainMenuHelp, mismo caso).

### 13.1 Globals de la pantalla Help (todas por pool literal resuelto)

| slot | *slot | papel |
|---|---|---|
| 0x79210 | 0x1ec188 | CX (ancho pantalla, AREA[0]) |
| 0x79214 | 0x1ec184 | CY (alto pantalla, AREA[1]) |
| 0x796fc | 0x10ea3d | inGameMenuSelectIdx2 (u8) — página actual de Help (COMPARTIDA con LostMemory, cf. u127) |
| 0x79e08 | 0x13540c | flag de modo Help (byte bss): 1 → total páginas 0x25 (37), si no 0x24 (36) — pdc la etiqueta m_anScreenRBColorTable (nombre NO fiable) |
| 0x79e2c | 0x1e89a8 | buffer char del sprintf "%d / %d" (bss; pdc m_stStartData — nombre NO fiable) |
| 0x798a8 | 0xca718 | KEY_STR_211 — tabla de nombres de página, stride 0x27 (39) |
| 0x798ac | 0xc6f73 | HELP_EXP_0 — tabla de textos de página, stride 385 (0x181: (i*3)<<7+i = 384i+i) |
| 0x79ebc | 0x0 (bss) | puntero a struct de flechas: +0x20 = flecha izq, +0x24 = flecha der (se llena en runtime; sin nombre nominal) |
| 0x798a0 | 0xb9420 | GAME_INFO_LEFT (pdc) — textos de la página '$' de drawGameInfo, stride 32 |
| 0x798a4 | 0xb9360 | GAME_INFO_RIGHT (pdc) — contravalores, stride 32 |
| 0x7925c | 0x10edf1 | global u8 (2 = cierre desde LostMemory touch, cf. u126/u127) |

Strings: "KEY_STR_3" @0x765ec (título Help, el MISMO en main menu e
in-game), fmt "%d / %d" @0x767f6 (ambas ramas de pool caen en la MISMA
dirección — pools gemelos), "KEY_STR_15" @0x76714, "KEY_STR_2035"
@0x7671f, "KEY_STR_191" @0x763b7.

### 13.2 drawInGameMenuHelp() — 0x3eb28..0x3ec6e

```
CX = *(0x1ec188); CY = *(0x1ec184); idx2 = (s8)*(0x10ea3d);
drawGameUIBox 0x61670(CX-0x8c, CY-0x5d, 0x118, 0xd8, 0, 1);      @0x3eb54
GRP_SetColor 0x69228(0xffba00);                                   @0x3eb58
GL_SetFontType 0x6c278(2);                                        @0x3eb60
GL_DrawString("KEY_STR_3", CX-0x82, CY-0x48, 0);                  @0x3eb74
GL_SetFontType 0x6c278(1);                                        @0x3eb7a
GRP_SetColor 0x69228(0xff5000);
GL_DrawString(KEY_STR_211 + 0x27*idx2, CX+0x82, CY-0x48, 2);      @0x3eba2 (r0 = 0x27*(s8)idx2 + *(0x798a8))
if ((u8)*(0x10ea3d) == 0x24) {                                    @0x3ebae
    drawGameInfo 0x3ea84(CX, CY-0x2f);                            @0x3ebb8
} else {
    pos = HELP_EXP_0 + 385*idx2 + *(0x798ac);                     @0x3ebc0-c8
    x = CX - 0x78; if (idx2 == 0x23) x = CX;                      @0x3ebd0-d4
    drawSimpleText 0x622ac(pos, x, CY-0x2f, 0xf0, [sp]=3,
        [sp+4] = (idx2==0), [sp+8] = 0xf4bd85);                   @0x3ebec
}
GRP_SetColor 0x69228(0x7ba8d0);                                   @0x3ebfc
GL_SetFontType? no: sprintf(tmp_0x1e89a8, "%d / %d",
    idx2+1, (*(byte*)0x13540c==1) ? 0x25 : 0x24);                 @0x3ec32
GL_DrawString(tmp, CX+2, CY+0x61, 1);                             @0x3ec3e
F = *(0x79ebc);
GRP_DrawImage(F[0x20], CX-0x2b, CY+0x61, 0, [sp]=0);              @0x3ec54
GRP_DrawImage(F[0x24], CX+0x1d, CY+0x61, 0, [sp]=0);              @0x3ec64
drawCancelButton 0x60bdc();                                       @0x3ec68
```

QUIRK: el título usa KEY_STR_3 y el nombre de página KEY_STR_211+0x27*idx2
(aunque el sprintf de LostMemory usaba KEY_STR_3+0x27*(idx2+1) — pools
gemelos revisados: en Help el pool cae en 0x765ec "KEY_STR_3" y el
nombre de página es el SUMO 0x27*idx2 SIN +1, contrastado @0x3eb98 vs
@0x3ed6c del main menu que SÍ suma idx2+1 — ver 13.4).

### 13.3 drawGameInfo(CX /*r0*/, y /*r1*/) — 0x3ea84..0x3eb28 (164 B)

Página especial '$' (idx2==0x24): tabla de controles en dos columnas.

```
GRP_SetColor 0x69228(0x249200);                                   @0x3ea8e
GRP_FillBox 0x69370(CX-0x82, y, 0x104, 0x73, 0, 0);               @0x3ea8c-a8
for (i = 0; i < 6; i++) {                                         @0x3eaae
    GRP_SetColor 0x69228(0xffffff);
    GRP_DrawBox 0x69468(CX-0x82, y, 0x87, 0x13, 0, 0);            @0x3eac0
    GRP_DrawBox 0x69468(CX+5,   y, 0x7d, 0x13, 0, 0);             @0x3ead0
    GL_DrawString(*(0x798a0) + 32*i, CX-0x3f, y+2, 1);            @0x3eae0-f2 (ldr [r0]→&GAME_INFO_LEFT[i])
    GL_DrawString(*(0x798a4) + 32*i, CX+0x43, y+2, 1);            @0x3eaf6-b0 (GAME_INFO_RIGHT)
    y += 0x13;
}
```

GAME_INFO_LEFT/RIGHT: pdc nombra así los arrays @0xb9420/0xb9360
("제명"/"오픈블레이드" coreano en el primer elemento, verificado con
elfread cstr) — stride 32, 6 filas. Nombres pdc usados como etiqueta
provisional (HIPÓTESIS de denominación, contenido verificado).

### 13.4 drawMainMenuHelp() — 0x3ecb0..0x3ee34 (392 B, espejo de 13.2)

Identica a drawInGameMenuHelp salvo:
- PRIMERO: drawGameUIWidthBox 0x61964(0, 0x14, 0x96, 0x11, [sp]=0x11)
  @0x3ecc0 (borde superior) — el in-game no lo tiene.
- Título GL_DrawString("KEY_STR_3", 0x4b, 0x1e, 4) @0x3ed8 (coords
  FIJAS 75,30, no relativas a CX/CY).
- Caja drawGameUIBox(CX-0x8c, CY-0x6f, 0x118, 0xe6, 0, 0) @0x3ed04
  (alto 0xe6 vs 0xd8; y CY-0x6f vs CY-0x5d).
- GRP_SetAlpha 0x69230(0x7d) @0x3ed10 + GRP_FillBox 0x69370(CX-0x51,
  CY-0x65, 0xf0, 2, 1, 0) @0x3ed2c (subrayado del título).
- Nombre de página: GL_DrawString(KEY_STR_211 + 0x27*idx2, CX+0x78,
  CY-0x65, 2) @0x3ed5a (x CX+0x78 vs CX+0x82).
- drawSimpleText(HELP_EXP_0+385*idx2, (idx2==0x23)?CX:CX-0x78,
  CY-0x48, 0xf0, [sp]=3, [sp+4]=(idx2==0), [sp+8]=0xf4bd85) @0x3edac
  (y CY-0x48 vs CY-0x2f).
- sprintf(tmp, "%d / %d", idx2+1, flag?0x25:0x24) — fmt desde
  0x37814/0x37804+pc = 0x767f6 (misma cadena, pools gemelos) — y
  GL_DrawString(tmp, CX+2, CY+0x5e, 1) @0x3ee02 (CY+0x5e vs CY+0x61;
  r6 = CY + 0x5e via adds r6,#0x5e @0x3edf4).
- Flechas y cierre idénticos (F[0x20]/F[0x24] a CY+0x5e; drawCancelButton).

Caller estado openPaint del menú principal (@0x40dca): después
mainMenuHelpTouch 0x2a238 (FALTANTE) + bl 0x2a1ac + epílogo.

### 13.5 drawInGameMenuLostMemory() — 0x3cd6c..0x3d03a (816 B)

Pantalla de "memoria perdida" (recetas descubiertas). Caller ÚNICO:
bl @0x43482 (openPaint 0x40ccc, estado de LostMemory), seguido de
bl 0x2b2d8 @0x4348a si r4 != 0.

```
idx2 = (s8)*(0x10ea3d);
sel = ((idx2*6 & 0xffff)) via __aeabi_idiv? NO: sel = (idx2*6);  —
  @0x3cd84: __aeabi_idiv(idx2, 6) → (s8)q; sp[0x34] = (u16)(q*6);
  sp[0x38] = (u16)((idx2*6)>>16 >>... (asrs #8/lsrs #0x10: residuo))
  → sp[0x34] = 6*(idx2/6) (primera fila de la página), sp[0x38] = idx2%6 (índice en página).
W = *(0x1ec190) SCRWIDTH; H = *(0x1ec18c) SCRHEIGHT;
CX = *(0x1ec188); CY = *(0x1ec184);
drawGameUIBox 0x61670(CX-SCRWIDTH/2, CY-SCRHEIGHT/2, SCRWIDTH,
    SCRHEIGHT, 0, 2) @0x3cddc  (pantalla completa)
drawGameUIWidthBox 0x61964(CX-0x82+4, CY-0x50+4... (sp[0x1c]+4,
    sp[0x20]+4, 0x8c, 0x11, [sp]=0x11, [sp+4]=0) @0x3cdf0
GRP_SetColor 0x69228(0xded7de); GL_SetFontType(2);
drawThickString 0x61e82("KEY_STR_239", CX-0x82+0x4a, CY-0x50+0xe, 4)
    @0x3ce0e  (título "KEY_STR_239" @0x763b7? NO: 0x39753+0x3ce0e =
    0x76561 → "KEY_STR_239" verificado con cstr)
for (i = 0; i < 6; i++) {                                          @0x3ce26
    y = sp[0x20] + 0x3a*i;  (r0 = 0x3a inicial @0x3ce18)
    GRP_SetColor 0x69228(0x233145);
    GRP_FillBox 0x69370(0x14, y-3, 0xdc, 0x15, 0, 2);              @0x3ce40
    if (i == sp[0x38]) {   /* fila del cursor */
        GRP_SetColor 0x69228(0x4263a6);
        GRP_FillBox 0x69370(0x14, y-3, 0xdc, 0x15, 0, 2);          @0x3ce6c
    }
    flag = *(byte*)(*(0x794b8 → 0x110c50) + sp[0x34] + i);         @0x3ce7e-88
    if (flag != 0) {
        GRP_SetColor 0x69228((i==sp[0x38]) ? 0xffc000 : 0x298ad9); @0x3ce92-98
        nombre = *(0x79890 → 0xe7050) + 0x29*(sp[0x34]+i);         @0x3cea6-ae (muls r1,#0x29 + adds)
        GL_DrawString(nombre, 0x82, y, 1);                         @0x3ceba
    } else {
        GRP_SetColor 0x69228((i==sp[0x38]) ? 0xffc000 : 0xae9c9c); @0x3cec6-cc
        GL_DrawString("KEY_STR_191", 0x8c, y, 1);                  @0x3ceda ("KEY_STR_191" @0x763b7 = "sin descubrir")
    }
    GRP_DrawImage 0x6964A(*(0x792d4 → 0x11c670 gamePlayingImg)[0xcc],
        0x18, y-2, 0, [sp]=0);                                     @0x3ceea (icono a la derecha)
}
/* Bloque inferior: panel de detalle de la receta seleccionada */
GRP_SetColor 0x69228(0x313958);
sp[0x30] = *(0x1ec190);  (r4 = W; adds r4,#0xa después)
GRP_FillBox 0x69370(*(0x79200)?? r4=*(0x79200)=SCRHEIGHT +0xa, 2,
    W-0x14, H-0x41, [sp]=0, [sp+4]=2) @0x3cf28  (panel 0x28 de alto)
if (idx2 <= 0x1d) {                                                @0x3cf34
    flag = tabla[idx2];
    if (flag == 1) {                                               @0x3cf3c
        drawSimpleText 0x622ac(nombre_receta (0x29*idx2 + *(0x79890)),
            CX/2 + W/2 - 0x50, CY/2 - 0x14, 0x3c, [sp]=5, [sp+4]=1,
            [sp+8]=0xffc000) @0x3cf68
        drawSimpleText 0x622ac(433*idx2 + *(0x79894 → 0xe3d92),
            CX/2 + W/2 - 0x50, CY/2 - 0x14, 0x64, [sp]=5, [sp+4]=1,
            [sp+8]=0xfff9d7) @0x3cf92  (descripción, stride 0x1b1 = 433)
    } else {
        GRP_SetColor 0x69228(0xfff9d7);
        GL_DrawString("KEY_STR_191", CX*1.5, *(0x79214), 1) @0x3cfae
    }
} /* idx2 > 0x1d: sin detalle (páginas extra del Help) */
/* Iconos de rareza (5) */
for (j = 0; j < 5; j++) {                                          @0x3cfb6
    q = __aeabi_idiv(idx2, 6);
    img = *(0x79ebc → F) [0x10] (mismo F de flechas? NO: r4 = *(0xfffff408
        → 0x79ebc), img = F[0x10] para fila==q, si no 0x11b literal);
    GRP_DrawSubImage 0x69618(img==F[0x10] ? F[0x10] : 0x11b, 0x6e+0xa*j,
        ..., 6, 1, [sp]... ) @0x3d000 (detalle: fila del cursor usa
        F[0x10], resto literal 0x11b con r1=0x11b, r2=6)
}
GRP_DrawImage 0x6964a(*(0x79ebc+0x98→F[0x98]), 0x1e, 0x8f<<1=0x11e, 4,
    [sp]=1) @0x3d01e
GRP_DrawImage 0x6964a(*(0x79ebc+0x9c→F[0x9c]), 0xeb, 0x11e, 4, [sp]=1)
    @0x3d02e
drawCancelButton 0x60bdc();                                        @0x3d032
```

NOTA de fidelidad: el bloque de iconos de rareza (0x3cfb6..0x3d030) usa
F = *(0x79ebc) (el MISMO puntero bss de flechas del Help) con offsets
0x10 y literal 0x11b mezclados (@0x3cfe6 ldr r3,[r4,#0x10] vs @0x3cfe0
ldr r1,=0x11b) — trazado 1:1 anotado; la semántica exacta del array
F (struct de imágenes de la pantalla) se resolverá al portear con el
A/B del golden.

Globals nuevas: 0x1ec190 SCRWIDTH (slot 0x791f8, ya conocida), tabla
de flags 0x110c50 (ya documentada u25 A2), 0xe7050 (nombres de receta,
stride 0x29 — mismo array que u127 en el touch/key), 0xe3d92
(descripciones, stride 0x1b1=433, mismo que u127).
