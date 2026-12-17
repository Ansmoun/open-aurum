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

**Loop 1 — celdas de stat (0x30cd8..0x30d58, i = r6 = 0..3):** rect `closePointToRect (0x22fac)(touch.x, touch.y, CX+0x23, CY−0x46 + i*0x26, 0xaa, 0x1e)` — CORRECCIÓN u525: arg5 = w = 0xaa, arg6 = h = 0x1e (asm: `movs r3,#0xaa; str r3,[sp]` @0x30ce6-ee y `movs r7,#0x1e; str r7,[sp,#4]` @0x30cec-f4; el contrato listaba "0x1e, 0xaa" intercambiados). (x constante CX+0x23, y arranca CY−0x46 y suma 0x26 por iteración; resultado también guardado en [sp+0x14] CADA iteración). Sin hit → i++, siguiente. Con hit:

1. líder = \*unitIndex ([0x11181c], \*[GOT 0x79318]; héroe). Si `*(s32*)(líder+0xc0)` (puntos disponibles, word) ≤ 0 → return.
2. Slot de stat por i (switch 0x30d14..0x30d2c, lits @0x30e70/74/78/7c): **i=0 (default) → heroStr1 0x11c59c** (\*[GOT 0x79708]); **i=1 → heroDex1 0x11c596** (\*[0x79710]); **i=2 → heroInt1 0x11c590** (\*[0x79718]); **i=3 → heroVit1 0x11c58a** (\*[0x79720]). Mismo orden STR/DEX/INT/VIT que las etiquetas de drawStatUpgrade §9.
3. Si `(s16)*stat > 399` (lit @0x30e6c = 399) → return. QUIRK: el incremento se permite con valor ≤ 399, así que el máximo alcanzable es **400**.
4. `*(líder+0xc0) -= 1`; `*stat += 1` (store u16); `resetMyStat (0x5d174)(líder)` (r0 = líder, se mantiene desde el paso 1); `play (0x58a20)(0x1e, 0)` (r0 = 0x1e, r7 del ancho del rect reutilizado @0x30d48); return.

**Loop 2 — solo si las 4 celdas fallan (i llega a 4, cae a 0x30d5a).** A este punto [sp+0x14] = 0 (resultado del último test, i=3).

- **Botón A (izquierdo, zona KEY_STR_2038, 0x30d5a..0x30db4):** rect `closePointToRect(touch.x, touch.y, CX+0x21, CY+0x50, 0x50, 0x23)` — CORRECCIÓN u525: arg5 = w = 0x50, arg6 = h = 0x23 (asm @0x30d5c-70: `movs r3,#0x23; str r3,[sp,#4]` = arg6, `movs r7,#0x50; str r7,[sp]` = arg5). Con hit: 4 copias u16 tempHeroX ← heroX1 (orden ASM 0x30d7a..0x30daa): **tempHeroStr 0x11c586** (\*[GOT 0x7970c]) ← heroStr1 0x11c59c; **tempHeroDex 0x11c584** (\*[0x79714]) ← heroDex1 0x11c596; **tempHeroInt 0x11c582** (\*[0x7971c]) ← heroInt1 0x11c590; **tempHeroVit 0x11c580** (\*[0x79724]) ← heroVit1 0x11c58a (mismos pares stat/espejo que changeInGameMenu @0x3cbb0, globals.md fila 0x11c580). Luego `setPopupType (0x29e14)([sp+0x14])` = setPopupType(0) — QUIRK: el compilador reutiliza el slot del loop 1, cuyo valor aquí es siempre 0; y `play(0x1c, [sp+0x14])` = play(0x1c, 0). Return.
- **Botón B (derecho, zona KEY_STR_2039, 0x30db6..0x30e52):** rect `closePointToRect(touch.x, touch.y, CX+0x7f, CY+0x50, 0x50, 0x23)` (CORRECCIÓN u525: w/h como en botón A; touch recargado con `ldm r5!, {r0,r1}` — r5 avanza, sin consecuencia). Sin hit → return. Con hit (r6 = ret = 1):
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
## 9. Unidad 4: inGameMenuEquipItemKey @0x4571c (ELF 0x3571c..0x35902)

Port 1:1 en `ingamemenu_equip_item_key` (port/src/ingamemenu.c, unidad 4).
Prologo `push {r3,r4,r5,r6,r7,lr}`; epilogo @0x45902 (pop).

- **Ancla GOT**: `r4 = word(ELF 0x35904) + 0x35726 = 0x79eb4` (Thumb
  `ADD Rd, PC` usa instr+4 DESALINEADO; verificado contra los slots).
  7 slots resueltos:
  - 0xfffff850 -> GOT 0x79704 -> **0x10eddc** (int, status del menu)
  - 0xfffff3a0 -> GOT 0x79254 -> **0x1066f8** (u8, bKey)
  - 0xfffff3a4 -> GOT 0x79258 -> **0x1066f4** (int, keyCode)
  - 0xfffff83c -> GOT 0x796f0 -> **0x10ea3e** (u8, slot equip seleccionado)
  - 0xfffff70c -> GOT 0x795c0 -> **0x11e872** (struct heroe/base inventario)
  - 0xfffff770 -> GOT 0x79624 -> **0x10ea58** (int, ptr trabajo = base+sel*0x6a)
  - 0xfffff874 -> GOT 0x79728 -> **0x10e98b** (u8, popup toggle)
- **Gate inicial** @0x45726..4c: status==1 -> `buttonInfoWindowKey`
  (bl 0x450f4 @0x45736) y return; status∉{0,2} -> return; bKey==0 ->
  return; luego `0x10eddc = 0` (str @0x4574c) antes de despachar.
- **Dispatch** (arbol adds/beq/blt @0x45756..0x457a4):
  - -1/0x32 -> jt1; -2/0x38 -> jt2; -3/0x34 -> cursor up @0x457fe;
    -4/0x36 -> cursor down @0x45850; -5/0x35 -> select @0x45896;
    -0x10/0x30 -> `changeInGameMenu(0x1c, 0)` + `play(0x1c,0)` @0x458de..e8;
    0x23 -> toggle 0x10e98b (==2 -> 0, si no +1) @0x458f0..fe;
    resto -> epilogo sin efecto.
- **Jumptables case_uqi** (`bl 0x7e990`; target = lr + byte*2):
  - jt1 @ELF 0x357ba: `04 04 04 06 08 08 0a 06` -> sel 0,1,2 -> +5
    (@0x457c2); sel 3,7 -> -3 (@0x457c6); sel 4,5 -> -2 (@0x457ca);
    sel 6 -> 1 (@0x457ce).
  - jt2 @ELF 0x357e6: `06 0a 08 08 06 04 04 04` -> sel 0,4 -> +3
    (@0x457f2); sel 1 -> 6 (@0x457fa); sel 2,3 -> +2 (@0x457f6);
    sel 5,6,7 -> -5 (@0x457ee).
  - Escritura comun u8 @0x45900 (`strb r2,[r3]` sobre 0x10ea3e).
- **Cursores** (up LAB_000457fe @0x45810..4c; down LAB_00045850
  @0x45862..92): dominio `sel>7 -> return`; mascaras tst `0xE0` (sel>=5:
  up: `movs r2,#7; cmp r1,#5; beq` -> 7, si no sel-1; down simetrico con
  5/7: -> 5 o sel+1) y `0x18` (sel 3..4). **Quirk sbcs** @0x45832..3a y
  @0x4587a..80: AMBAS ramas 0x18 (arriba y abajo) producen el swap 3<->4
  (bug-compatible, verificado instruccion a instruccion).
- **Select** (-5/0x35) @0x45896..e2: `id = ldrsh [0x11e872 + (s8)sel*0x6a]`
  (muls @0x458a6..a8, ldrsh @0x458aa). Si id<0: `getItemList`
  (bl 0x743b4 @0x458b0) + `setPopupType(0xb)` (bl 0x29e14 @0x458b8).
  Si no: `0x10eddc = 1` @0x458be, `button_info_index = 0`
  (bl 0x29b5c @0x458c4), `setDrawItemInfoStartY(0x3e)` (bl 0x29e04
  @0x458c8), `*(int*)0x10ea58 = 0x11e872 + 0x6a*(s8)sel` @0x458ce..d8.
  En ambos casos `play(0x1b, 0)` @0x458da.
- **Hooks**: `buttonInfoWindowKey` @0x450f4 (ya existia como hook en
  shop.c), `getItemList` @0x743b4 (**AUN NO PORTEADO** -> hook con
  registro `gil_count`), `setDrawItemInfoStartY` @0x39e04 (hook con
  mirror `draw_item_info_start_y` + registro).

AVISOs:
- **AVISO**: `getItemList @0x643b4 (ELF) / 0x743b4 (Ghidra)` aun no esta
  portado; se llama via hook inyectable. Cuando se porte, cablear directo.
- **AVISO**: el desplazamiento del select usa `(int8_t)sel * 0x6a`; para
  sel>=5 el offset es NEGATIVO (lee records ANTES de la base 0x11e872).
  El golden usa buffer con margenes para observarlo.
- **PENDIENTE**: drawEquipItemMenu / draw del popup de equip no portados
  (draw-heavy, regla 6).

## 10. Unidad 5: inGameMenuItemInvenKey @0x4543c (ELF 0x3543c..0x356d2)

Port 1:1 en `ingamemenu_item_inven_key` (port/src/ingamemenu.c, unidad 5).
Prologo `push {r3,r4,r5,r6,r7,lr}`; epilogo @0x456d2 (pop).

- **Ancla GOT**: `r4 = word(ELF 0x356d4) + 0x45446 = 0x79eb4` (misma
  ancla de la unidad 4). 15 slots usados:
  - 0xfffff87c -> GOT 0x79730 -> **0x10ea3a** (u8, tab: lista activa)
  - 0xfffff850 -> GOT 0x79704 -> **0x10eddc** (int, status del menu)
  - 0xfffff3a0 -> GOT 0x79254 -> **0x1066f8** (u8, bKey)
  - 0xfffff3a4 -> GOT 0x79258 -> **0x1066f4** (int, keyCode)
  - 0xfffff444 -> GOT 0x792f8 -> **0x123b48** (s8, count records pg0)
  - 0xfffff434 -> GOT 0x792e8 -> **0x123b4a** (records pg0, i16 en +0)
  - 0xfffff5f4 -> GOT 0x794a8 -> **0x122e06** (s8, count stuff pg1)
  - 0xfffff768 -> GOT 0x7961c -> **0x122e08** (records stuff pg1)
  - 0xfffff45c -> GOT 0x79310 -> **0x120644** (s8, count card pg2)
  - 0xfffff460 -> GOT 0x79314 -> **0x120646** (records card pg2)
  - 0xfffff878 -> GOT 0x7972c -> **0x10ea3b** (u8, gate de cursores)
  - 0xfffff818 -> GOT 0x796cc -> **0x10ea51** (u8, cursor de lista)
  - 0xfffff834 -> GOT 0x796e8 -> **0x10ea4e** (u8, escrito en select)
  - 0xfffff838 -> GOT 0x796ec -> **0x10ea50** (u8, escrito en select)
  - 0xfffff83c -> GOT 0x796f0 -> **0x10ea3e** (u8, epilogo de cursores)
  - 0xfffff770 -> GOT 0x79624 -> **0x10ea58** (int, ptr trabajo)
- **Pre-bloque** @0x45446..aa (antes del dispatcher; NO se recomputa
  aunque kc 0x33 cambie el tab): segun (s8)\*0x10ea3a elige lista activa
  (0 = records 0x123b4a/0x123b48, 1 = stuff 0x122e08/0x122e06,
  2 = card 0x120646/0x120644; otro -> r5 = 0, uvar5 = 0) y calcula
  `uvar5 = (uint8_t)((int8_t)*count / 4)` (division C truncada hacia 0,
  secuencia asrs#0x1f/lsrs#0x1e/adds/asrs#2 @0x4545c..68 + u8 mask).
- **Gate inicial** @0x454b0..d8: status==1 -> `buttonInfoWindowKey`
  (bl 0x450f4 @0x454c2, misma funcion que la unidad 4); status∉{0,2} ->
  return; bKey==0 -> return; `0x10eddc = 0` @0x454d8 (este `movs r0,#0`
  es el que deja r0 = 0 para el `sortAllItemInven` del kc 0x31).
- **Dispatch** (arbol adds/beq/bgt/blt @0x454e0..0x4553a):
  - -1/0x32 -> cursor -4 (LAB_0004553c); -2/0x38 -> cursor +4
    (LAB_0004555e); -3/0x34 -> cursor -1 (LAB_00045586); -4/0x36 ->
    cursor +1 (LAB_000455b0); -5/0x35 -> select (LAB_000455f4);
    -0x10/0x30 -> change(0x1c)+play(0x1c) (LAB_00045640);
  - 0x23 -> pagina +0x10 (0x4569e..d0, SIN gate de 0x10ea3b);
    0x2a -> pagina -0x10 (0x4568a..9c, SIN gate);
    0x31 -> `sortAllItemInven(0)` (bl 0x75b78 @0x45684, SIN gate;
    portado en inventory.c SS10, aqui via hook);
    0x33 -> cicla tab 0->1->2->0 + `0x10ea51 = 0` + `0x10ea3e = 0`
    (0x4565c..82, SIN gate; tab invalido -> sin escritura a 0x10ea3a);
    resto -> epilogo sin efecto.
- **Cursores** (todos con gate `(s8)0x10ea3b == 1`, ldrb+sxtb):
  - up1 @0x45586: si (s8)cur > 0 -> cur -= 1 (lsls24+cmp#0/ble @0x4559c).
  - down1 @0x455b0: si (s8)cur < limit1 -> cur += 1;
    `limit1 = ((s8)uvar5 >> 2) - 1` (lsls24/asrs26/subs#1 @0x455c2..c8).
  - up4 @0x4553c: si (s8)cur > 3 -> cur -= 4 (cmp#3/bgt @0x45558).
  - down4 @0x4555e: si (s8)cur < limit4 -> cur += 4;
    `limit4 = ((s8)uvar5 >> 2) - 4` (@0x45570..76).
  - **Epilogo comun** @0x455a6/d8 -> 0x455e2..f2 + strb @0x45680:
    `r1 = (s8)0x10ea51` tras el movimiento; `r3 = r1 & 0x8000000f`;
    si r3 >= 0 (bpl @0x455e6) -> `0x10ea3e = r1 & 0xf`; si no ->
    `r3 = (r3 - 1 | -0x10) + 1` @0x455e8..f0 (equivale a `r1 % 16` en C
    con trunc hacia 0 para negativos; verificado con valores -1/-5/-16/-17/-31).
- **Select** (-5/0x35) @0x455f4..3e: gate `(s8)0x10ea3b == 1` (ldrsb
  @0x455fa); `cur = (u8)0x10ea51`; escribe cur en **0x10ea4e** (strb
  @0x4560c) y **0x10ea50** (strb @0x45612); `id = ldrsh [base + (s8)cur*0x6a]`
  (sxtb+muls r7=#0x6a @0x45614..18, ldrsh @0x4561a). Si id < 0 ->
  return SIN play y SIN getItemList (a diferencia de la unidad 4). Si
  id >= 0: `0x10eddc = 1` (str r2=1 @0x45622; r2 viene del ldrsb del
  gate), `setButtonInfoIndex(0)` (bl 0x39b5c @0x45626),
  `setDrawItemInfoStartY(0x3e)` (bl 0x39e04 @0x4562c),
  `*(int*)0x10ea58 = base_simbolica + 0x6a*(s8)cur` (adds/str
  @0x4563a..3c). **SIN play() en ningun camino del select**.
- **Change** (-0x10/0x30) @0x45640..5a: gate `0x10ea3b == 1` (ldrb+cmp
  u8 SIN sxtb @0x45640..48); `changeInGameMenu(0x1c, 0)` (bl 0x3cbb0
  @0x4564e) + `play(0x1c, 0)` (bl 0x68a20 @0x45656).
- **Pagina +0x10** (0x23) @0x4569e..d0: relee el count de la lista
  segun el tab ACTUAL (slots 0xfffff5f4/0xfffff45c/0xfffff444;
  tab invalido -> count = 0 via `movs r3,#0` @0x456a6); si
  `(s8)cur < (s8)count - 0x10` -> `cur += 0x10` (@0x456c2..d0; con
  cur = 0xff el u8 hace wrap a 0x0f, bug-compatible).
- **Pagina -0x10** (0x2a) @0x4568a..9c: si `(s8)cur > 0xf` ->
  `cur -= 0x10`.

AVISOs:
- **AVISO**: con tab invalido el pre-bloque deja r5 = 0; el select del
  original haria `ldrsh [r3, r5]` con r5 = 0 (lee de la direccion
  (s8)cur*0x6a, memoria baja de contenido desconocido en el dispositivo).
  El port hace return antes de escribir (guard `base == NULL`), el golden
  no ejercita ese camino y el mirror replica el guard. Anotado como
  comportamiento no observable.
- **AVISO**: `sortAllItemInven` ya esta portado en inventory.c (SS10);
  aqui queda como hook inyectable con registro (`sort_all_item_inven`,
  `sort_all_item_inven_count/param`); el cableado cruzado de modulos es
  tarea del COORDINADOR.
- **PENDIENTE**: drawItemInvenMenu / draw de la lista no portados
  (draw-heavy, regla 6).

## 11. Unidad 6: inGameMenuItemInvenTouch @0x45d14 (ELF 0x35d14..0x35fe6)

Port 1:1 en `ingamemenu_item_inven_touch` (port/src/ingamemenu.c, unidad
6). Prologo `push {r4,r5,r6,r7,lr}; sub sp,#0x1c`; epilogo @0x45fe2
(add sp,#0x1c; pop). Dispatcher de touch de la pantalla ItemInven: todos
los rects via `closePointToRect` @0x32fac (Ghidra) = `isTouchInBox`
@ELF 0x22fac (INDEX 00032fac; misma funcion que la unidad 3, w/h por
pila), inclusive en los 4 bordes.

- **Ancla GOT**: `r4 = word(ELF 0x35fe8) + 0x45d26 = 0x89eb4` Ghidra =
  **0x79eb4** ELF (misma ancla de las unidades 4/5). Slots:
  - 0xfffff87c -> GOT 0x79730 -> **0x10ea3a** (u8, tab; ptr salvado en sp[0x10])
  - 0xfffff434 -> GOT 0x792e8 -> **0x123b4a** (records pg0)
  - 0xfffff768 -> GOT 0x7961c -> **0x122e08** (records pg1)
  - 0xfffff460 -> GOT 0x79314 -> **0x120646** (records pg2)
  - 0xfffff818 -> GOT 0x796cc -> **0x10ea51** (u8, cursor)
  - 0xfffff83c -> GOT 0x796f0 -> **0x10ea3e** (u8, celda de rejilla)
  - 0xfffff834 -> GOT 0x796e8 -> **0x10ea4e** (u8, escrito en rejilla)
  - 0xfffff838 -> GOT 0x796ec -> **0x10ea50** (u8, escrito en rejilla)
  - 0xfffff878 -> GOT 0x7972c -> **0x10ea3b** (u8, gate de rejilla)
  - 0xfffff850 -> GOT 0x79704 -> **0x10eddc** (int, status del menu)
  - 0xfffff770 -> GOT 0x79624 -> **0x10ea58** (int, ptr de trabajo)
  - 0xfffff344 -> GOT 0x791f8 -> **0x1ec190** (scrwidth, x del rect salir)
  - 0xfffff360 -> GOT 0x79214 -> **0x1ec184** (screen_b/V: paginas con
    isPad y y del rect salir)
  - 0xfffff34c -> GOT 0x79200 -> **0x1ec18c** (scrheight, y del rect salir)
  - 0xfffff35c -> GOT 0x79210 -> **0x1ec188** (screen_a: r0 de
    buttonInfoWindowTouch2 en la cola sin hit)
  - counts por tab en pagina +0x10: 0xfffff5f4 -> **0x122e06**,
    0xfffff45c -> **0x120644**, 0xfffff444 -> **0x123b48**.
- **Prologo**: `getTouchEvent` @0x32e24 (bl 0x45d18): devuelve el ptr de
  la struct touch (x @+0, y @+4; `ldr r0,[pool->GOT]; ldr r0,[r0]; bx lr`,
  verificado). `readyTouchPress` @0x32d60 (bl 0x45d4a): devuelve
  `(touch[0x10] != 0)` (ldrb @0x22d66 + subs/sbcs @0x22d68..6a);
  `!= 0` -> epilogo. **Pre-bloque** @0x45d1e..4a (ANTES de
  readyTouchPress; r7 = base NO se recomputa despues): segun (s8)0x10ea3a
  elige r7 = records activos (0 = 0x123b4a slot 0xfffff434, 1 = 0x122e08
  slot 0xfffff768, 2 = 0x120646 slot 0xfffff460; **otro -> r7 = 0**,
  movs @0x45d36).
- **Loop 1: 3 tabs** @0x45d54..dd8: `closePointToRect(tx, ty, 0x72 +
  i*0x2d, 0x1b, 0x28, 0x28)`; retval salvado en sp[0x14] @0x45d6c. Hit:
  `*0x10ea3a = i` (strb @0x45d7e/88/8e), r5 = base del tab NUEVO (slots
  0xfffff434/0xfffff768/0xfffff460), `*0x10ea51 = 0` (strb @0x45d9c),
  `*0x10ea3e = 0` (strb @0x45da0), `id = ldrsh [r5]` (base+0,
  @0x45da4); id < 0 -> epilogo **SIN play** (a diferencia de la unidad
  4, que llama a play(0x1b,0) en su ruta de tabs); id >= 0 ->
  `*(int*)0x10eddc = 1` (@0x45db2), `setButtonInfoIndex(0)` (bl 0x39b5c
  @0x45db4), `setDrawItemInfoStartY2(0x3e)` (bl **0x3cba0** @0x45dba;
  setter de **0x10eaf0** m_nScrollStartY2, DIFIERE del setter 0x39e04 de
  0x10eaf8 usado por la unidad 5), `*(int*)0x10ea58 = r5 + 0x6a*(s8)
  *0x10ea51` (@0x45dbe..cc) y epilogo.
- **Boton ordenar** @0x45ddc..fa: `(0xa, 0x1b, 0x28, 0x28)`; hit ->
  `sortAllItemInven(0)` (bl 0x75b78 @0x45df6). **AVISO**: r0 = `ldr
  r0,[sp,#0x14]` @0x45df4 = retval del ULTIMO closePointToRect del loop
  1 (llegar aqui implica 3 llamadas sin hit, o sea 0): el 0 viene de
  pila, no de un movs.
- **Rejilla 4x4** @0x45dfe..e82 (r6 = 0..0xf; el contador inicia en el
  retval 0 del check del boton ordenar @0x45dfc):
  `closePointToRect(tx, ty, (r6&3)*0x32 + 0x21, (r6>>2)*0x28 + 0x65,
  0x23, 0x23)`. Hit: `*0x10ea3e = (u8)r6` (strb @0x45e30), `cur2 =
  (u8)r6 + ((s8)*0x10ea51 / 16 trunc)*16` (division trunc hacia 0 via
  asrs#0x1f/lsrs#0x1c/adds/asrs#4 @0x45e3a..40 + lsls#4 @0x45e42;
  equivalente C `cur/16`), escrito en **0x10ea51** (strb @0x45e4c),
  **0x10ea4e** (@0x45e50) y **0x10ea50** (@0x45e56); gate
  `*(u8*)0x10ea3b == 1` (ldrb + cmp #1 @0x45e5c..64; el sxtb en r2 es
  codigo muerto); id = `ldrsh [r7 + 0x6a*(s8)cur2]` (@0x45e6e..70);
  id < 0 -> epilogo; si no cola comun @0x45e78 -> 0x45ede.
- **Cola comun** @0x45ed8..f8 (grid/page-up/page-down con id >= 0):
  `*(int*)0x10eddc = 1` (str @0x45ede), `setButtonInfoIndex(0)` (bl
  0x39b5c @0x45ee2), `setDrawItemInfoStartY2(0x3e)` (bl 0x3cba0
  @0x45ee8), `*(int*)0x10ea58 = r7 + 0x6a*(s8)*0x10ea51` (ldrsb/muls/
  adds/str @0x45eec..f8; cur RE-leido tras el update). SIN play().
- **Pagina -0x10** @0x45e84..fa: `isPad()` (bl 0x7c090 @0x45e84); ry =
  isPad ? `*(int*)0x1ec184 + 0x78` : `0x11a` (movs r3,#0x8d; lsls#1
  @0x45e96..98); rect `(0xb, ry-0x14, 0x28, 0x28)`. Hit: si `(s8)cur <=
  0xf` -> epilogo (cmp #0xf; bgt @0x45eba..be); `cur = (u8)(cur-0x10)`
  (subs/strb @0x45ec0..c6); id = ldrsh; id >= 0 -> cola comun. Sin
  gate de 0x10ea3b. Sin play.
- **Pagina +0x10** @0x45efc..f72: mismo ry; rect `(0xd1, ry-0x14, 0x28,
  0x28)`; `subs r6,r0,#0; beq 0x45f74` @0x45f24..26 (sin hit -> boton
  salir; r6 = 0 en todo el camino de salida). Hit: count segun (s8)tab
  (cmp r2,#1 beq -> 0x122e06; cmp r3,#2 beq -> 0x120644; movs r2,#0 +
  cmp r3,#0 bne -> count = 0 para tab invalido; else 0x123b48,
  @0x45f28..4a); si `(s8)cur >= (s8)count - 0x10` -> epilogo (subs/cmp/
  bge @0x45f54..5e); `cur = (u8)(cur+0x10)` (adds/strb @0x45f60..66);
  id = ldrsh via 0x45ed2; id >= 0 -> cola comun. Sin gate de 0x10ea3b.
- **Boton salir** @0x45f74..b4: x = `*(int*)0x1ec190 - 0x24` (ldr/subs
  @0x45f7a..7e), y = `*(int*)0x1ec184 - (*(int*)0x1ec18c >> 1) + 4`
  (ldr/asrs#1/subs/adds @0x45f7c..8e); rect `(x, y, 0x1f, 0x1f)` (w/h
  en pila @0x45f90..94). Hit: `setGamePlayStatus(4)` (movs r0,#4; bl
  0x32850 @0x45f9e..a0), `changeInGameMenu(0x1c, 0)` (r1 = r6 = 0; bl
  0x3cbb0 @0x45fa4..a8), `play(0x1b, 0)` (bl 0x68a20 @0x45fac..b0) y
  epilogo.
- **Cola sin hit** @0x45fb6..e0: si `*(int*)0x10eddc != 1` -> epilogo
  (ldr/cmp/bne @0x45fbc..e); id = `ldrsh [r7 + 0x6a*(s8)*0x10ea51]`
  (ldrb+sxtb+muls+ldrsh @0x45fc6..d0); id < 0 -> epilogo; si no
  `buttonInfoWindowTouch2(*(int*)0x1ec188 + 0xa, 0x1e)` (movs r1,#0x1e;
  ldr/adds r0 @0x45fd4..dc; bl **0x45924** @0x45fde; INDEX 00045924
  buttonInfoWindowTouch2 110; ya portado como hook en shop.c).
- **Hooks**: `sort_all_item_inven` (reutilizada de la unidad 5),
  `button_info_window_touch2` (nueva; registro biw_touch2_count/a/b),
  `is_pad` (campo espejo del retval de isPad @0x7c090, patron shop.h),
  `pending_play_status = 4` (setGamePlayStatus @0x32850, campo ya
  existente), `ingamemenu_change` (port 1:1 de changeInGameMenu) y
  `do_play` (@0x68a20).
- **AVISOs**:
  - Tab invalido en el pre-bloque deja r7 = 0: los ldrsh del original
    leerian `[0 + cur*0x6a]` (direccion absoluta baja). El port retorna
    temprano en cada ruta de lectura (grid/page-up/page-down/cola sin
    hit) documentado como AVISO; loop 1 y sort no leen r7.
  - El r0 de sortAllItemInven es el residuo sp[0x14] (retval 0 del
    ultimo closePointToRect del loop 1), no un movs; 0 determinista al
    llegar ahi.
  - El sxtb de 0x10ea3b en la rejilla (r2 @0x45e5e..60) es codigo
    muerto: la comparacion usa el byte crudo (`cmp r1,#1`); mismo
    resultado que (s8) != 1 para todo valor.
- **Golden**: modo `iitouch` de tests/ingamemenu_golden.c (argc 20) +
  `mirror_iitouch` + 63 casos en tests/ingamemenu_test.py. Los ids se
  inyectan en TODAS las posiciones `base + k*0x6a` (k = -128..127) para
  cubrir los ldrsh de todas las rutas. Suite: 527 checks OK.
- **PENDIENTE**: drawItemInvenMenu / draw de la lista no portados
  (draw-heavy, regla 6).

## 12. Unidad 7: inGameMenuStashKey @0x4c3a4 (ELF 0x2c3a4..0x2c7de)

Dispatcher de keycode de la pantalla Stash (almacen). Ancla GOT:
`r3 = word(ELF 0x3c66c) + 0x4c3ae = 0x0003db06 + 0x4c3ae = 0x89eb4`
(misma ancla de las unidades 4/5/6; ADD Rd, PC = instr+4 sin alinear).
Prologo `push {r3,r4,r5,r6,r7,lr}` @0x4c3a4; epilogo `pop` @0x4c7de.
Literal pool entre medias: 0x4c66e..0x4c6b8 (DAT_0004c670..b8) y
0x4c7e0..0x4c808 (DAT_0004c7e0..804) — capstone decodifica los words
como instrucciones basura, no son codigo.

- **Slots GOT** (slot_ghidra = 0x89eb4 + word con signo; global = *(slot)):
  | pool | word | slot ELF | global |
  |---|---|---|---|
  | 0x3c670 | 0xfffff87c | 0x79730 | 0x10ea3a (tab, ldrb+sxtb @0x4c3ae..b2) |
  | 0x3c674 | 0xfffff444 | 0x792f8 | 0x123b48 (count tab0) |
  | 0x3c678 | 0xfffff434 | 0x792e8 | 0x123b4a (base tab0) |
  | 0x3c67c | 0xfffff5f4 | 0x794a8 | 0x122e06 (count tab1) |
  | 0x3c680 | 0xfffff768 | 0x7961c | 0x122e08 (base tab1) |
  | 0x3c684 | 0xfffff45c | 0x79310 | 0x120644 (count tab2) |
  | 0x3c688 | 0xfffff460 | 0x79314 | 0x120646 (base tab2) |
  | 0x3c68c | 0xfffff850 | 0x79704 | 0x10eddc (status) |
  | 0x3c690 | 0xfffff3a0 | 0x79254 | 0x1066f8 (bKey) |
  | 0x3c694 | 0xfffff3a4 | 0x79258 | 0x1066f4 (keyCode) |
  | 0x3c698 | 0xfffff878 | 0x7972c | 0x10ea3b (sub-lista: 1=A, 2=B) |
  | 0x3c69c | 0xfffff818 | 0x796cc | 0x10ea51 (cursor A) |
  | 0x3c6a0 | 0xfffff8c4 | 0x79778 | 0x10ea4d (cursor B) |
  | 0x3c6a4 | 0xfffff974 | 0x79828 | 0x11ebc2 (stashInvenMaxSize, count B) |
  | 0x3c6a8 | 0xfffff83c | 0x796f0 | 0x10ea3e (epilogo dest A) |
  | 0x3c6ac | 0xfffff848 | 0x796fc | 0x10ea3d (epilogo dest B) |
  | 0x3c6b0 | 0x8000000f | — | mascara del epilogo (constante) |
  | 0x3c6b4 | 0xfffff770 | 0x79624 | 0x10ea58 (ptr de trabajo) |
  | 0x3c6b8 | 0xfffff8c8 | 0x7977c | 0x11ebc4 (stashItemInven, base B) |
  | 0x3c7e0 | 0xfffff83c | 0x796f0 | 0x10ea3e (ceras salida/0x33) |
  | 0x3c7e4 | 0xfffff818 | 0x796cc | 0x10ea51 (ceras salida/0x33/0x39) |
  | 0x3c7e8 | 0xfffff8c4 | 0x79778 | 0x10ea4d (ceras salida/0x39) |
  | 0x3c7ec | 0xfffff7cc | 0x79680 | 0x10e989 (gate 0x33 / toggle 0x39) |
  | 0x3c7f0 | 0xfffff878 | 0x7972c | 0x10ea3b (sub-selector 0x39) |
  | 0x3c7f4 | 0xfffff848 | 0x796fc | 0x10ea3d (cera 0x39) |
  | 0x3c7f8 | 0xfffff444 | 0x792f8 | 0x123b48 (count 0x23 sel1) |
  | 0x3c7fc | 0xfffff5f4 | 0x794a8 | 0x122e06 (count 0x23 sel1) |
  | 0x3c800 | 0xfffff45c | 0x79310 | 0x120644 (count 0x23 sel1) |
  | 0x3c804 | 0xfffff974 | 0x79828 | 0x11ebc2 (count 0x23 sel2) |

- **Pre-bloque** @0x4c3a6..12: lista activa segun (s8)*0x10ea3a (misma
  que la unidad 5) y `uvar2 = (u8)((s8)*count / 4)` (division C trunc
  asrs#1f/lsrs#1e/adds/asrs#2 + mascara u8; tab invalido -> r5 = 0,
  uvar2 = 0 @0x4c410..12).
- **Gates** @0x4c414..42: status(0x10eddc)==1 -> buttonInfoWindowKey
  (bl 0x450f4 @0x4c428) + return; 0/2 siguen; otro -> return; bKey==0
  (ldrb @0x4c432) -> return; `*0x10eddc = 0` (str r4, 32 bits @0x4c43e);
  kc = *(int*)0x1066f4 @0x4c440..42.
- **Dispatch** @0x4c444..a2 (cadena cmp/adds): 0x30 y -0x10 -> salida;
  -3/0x34 -> LAB_0004c52a; -5/0x35 -> LAB_0004c600; -4/0x36 ->
  LAB_0004c582; -2/0x38 -> LAB_0004c4de (via adds r4,#1 blt @0x4c46c);
  -1/0x32 -> LAB_0004c4a4; 0x23 -> LAB_0004c77c; 0x2a -> LAB_0004c752;
  0x31 -> LAB_0004c718; 0x33 -> LAB_0004c6e6 (via b @0x4c48a); 0x39 ->
  LAB_0004c720.
- **Cursores DUALES**: gate 0x10ea3b (ldrb+cmp u8 @0x4c52e/0x4c586/
  0x4c4a8/0x4c4e2; 1 -> A, 2 -> B, otro -> return). A opera sobre
  0x10ea51 con epilogo a 0x10ea3e; B sobre 0x10ea4d con epilogo a
  0x10ea3d.
  - **-1 (cursor-1)**: A/B: si (s8)cur > 0 -> cur -= 1 (lsls24/cmp#0
    ble, subs/strb @0x4c546..4e / @0x4c55a..62).
  - **-2 (cursor+4)**: A: limite = (s8)uvar2*4 - 4 (lsls24/asrs22 =
    *4 @0x4c4f6..f8, subs#4 @0x4c4fc); B: limite = (s8)*0x11ebc2 - 4
    (subs#4 @0x4c51e, SIN division). Si (s8)cur < limite -> cur += 4.
  - **-3 (cursor-1)** (lab 0x4c52a): si (s8)cur > 0 -> cur -= 1.
  - **-4 (cursor+1)**: A: limite = (s8)uvar2*4 - 1 (lsls24/asrs22/
    subs#1 @0x4c59a..a0); B: limite = ((s8)*0x11ebc2/4 trunc)*4 - 1
    (asrs/lsrs/adds/asrs + lsls#2 + subs#1 @0x4c5ca..d6). Si (s8)cur <
    limite -> cur += 1.
  - **NOTA (difiere de la unidad 5)**: u25 usa lsls24/asrs22 (*4)
    sobre uvar2; u23 usa asrs26 (>>2). Limites A aqui: (s8)uvar2*4-1 y
    (s8)uvar2*4-4, NO (uvar2>>2)-1/-4.
  - **-1/0x32 (cursor-4)**: si (s8)cur > 3 -> cur -= 4 (subs r1,#4 +
    cmp r0,#3 bgt; SIN store en la rama ble @0x4c4ca/0x4c4dc).
  - **Epilogo comun** @0x4c566..7e (A) / @0x4c5e2..fe (B): recarga el
    cur DESPUES del store; `dest = (u8)(((s8)cur & 0x8000000f >= 0) ?
    (s8)cur & 0xf : ((r3-1 | -0x10) + 1))` — idem C `(s8)cur % 16`
    (trunc); mismo patron que la unidad 5.
- **Select** (-5/0x35) @0x4c600..66: A: off = (s8)0x10ea51*0x6a
  (ldrb+sxtb+muls @0x4c61c..22); id = ldrsh [r5 + off] (r5 = base del
  tab del pre-bloque); id<0 -> return SIN play; si no `*0x10eddc = 1`
  (str r2 con r2 = (s8)sel = 1 @0x4c634) y `*(int*)0x10ea58 = base +
  off` (adds/str @0x4c624..36). B: off = (s8)0x10ea4d*0x6a (ldrsb+muls
  @0x4c642..46); id = ldrsh [off + **(0x7977c)] con **(0x7977c) =
  0x11ebc4 (stashItemInven); id<0 -> return; si no `*(int*)0x10ea58 =
  0x11ebc4 + off` (adds/str @0x4c654..58) y `*0x10eddc = 1` (movs r3,#1
  @0x4c65a..5c). Comun: setButtonInfoIndex(0) (bl 0x39b5c @0x4c65e..60)
  + setDrawItemInfoStartY(0x3e) (bl 0x39e04 @0x4c664..66; 0x10eaf8, NO
  0x3cba0 — a diferencia de la unidad 6).
- **Salida** (0x30/-0x10) @0x4c6bc..e4: `0x10ea3e = 0` (strb r4
  @0x4c6c4), `0x10ea51 = 0` (strb @0x4c6ca), `0x10ea4d = 0` (strb
  @0x4c6d0); setGameStatusGamePlaying(1) (movs r0,#1 @0x4c6c0; bl
  0x5a8c4 @0x4c6d2); setGamePlayStatus(2) (movs r0,#2; bl 0x32850
  @0x4c6d6..d8); play(0x1c, 0) (bl 0x68a20 @0x4c6dc..e0).
- **Ciclo de tab** (0x33) @0x4c6e6..7a: gate *(u8*)0x10e989 != 0
  (ldrb/cmp/bne @0x4c6ea..f0); r0 = (s8)tab de ENTRADA (preservado por
  el dispatch): 1 -> 0x10ea3a = 2, 2 -> 0, 0 -> 1, otro SIN escritura
  (b 0x4c70a con r2 = 1); cola: `0x10ea3e = 0` (strb @0x4c70e..10) y
  `0x10ea51 = 0` (strb @0x4c778 via b 0x4c716..78). NO toca 0x10ea4d ni
  0x10ea3d.
- **Toggle** (0x39) @0x4c720..50: t = *(u8*)0x10e989 (ldrb @0x4c724);
  nuevo = (t==0) ? 1 : 0 (rsbs/adcs @0x4c726..28); store @0x4c72a;
  0x10ea3b = ((nuevo==0) ? 1 : 0) + 1 = (nuevo==0) ? 2 : 1 (rsbs/adcs/
  adds#1/strb @0x4c72c..36); ceros: 0x10ea51 @0x4c73c, 0x10ea4d
  @0x4c742, 0x10ea3e @0x4c748, 0x10ea3d @0x4c74e.
- **Pagina -0x10** (0x2a) @0x4c752..7a: sub-selector *(u8*)0x10ea3b:
  1 -> curptr = 0x10ea51, 2 -> 0x10ea4d, otro -> return. Si (s8)cur <=
  0xf -> return; si no cur = (u8)(cur - 0x10) @0x4c776..78. SIN
  epilogo.
- **Pagina +0x10** (0x23) @0x4c77c..dc: sel 1 -> count por tab de
  ENTRADA (1 -> *0x122e06 @0x4c79c, 2 -> *0x120644 @0x4c7a0, 0 ->
  *0x123b48 @0x4c798, invalido -> r2 = 0 SIN deref @0x4c792) y curptr
  = 0x10ea51; sel 2 -> count = *(u8*)0x11ebc2 (ldrb+sxtb @0x4c7ca..d0)
  y curptr = 0x10ea4d; otro -> return. Si (s8)cur >= (s8)count - 0x10
  -> return; si no cur = (u8)(cur + 0x10) @0x4c7da..dc. SIN epilogo.
- **Hooks**: setGameStatusGamePlaying @0x5a8c4 via
  `set_game_status_game_playing` + registro `pending_game_playing_status`
  (port 1:1 en zone.c como zone_set_game_status);
  sortAllItemInven @0x75b78 via `do_sort_all_item_inven(m, 1)` (r0 = 1
  con movs @0x4c718; la unidad 5 usaba r0 = 0); buttonInfoWindowKey
  @0x450f4, setButtonInfoIndex @0x39b5c (campo button_info_index),
  setDrawItemInfoStartY @0x39e04, play @0x68a20, setGamePlayStatus
  @0x32850 (pending_play_status) — hooks/campos ya existentes.
- **AVISOs**:
  - Tab invalido en el pre-bloque deja r5 = 0: el ldrsh del select A
    leeria `[0 + cur*0x6a]` (direccion absoluta baja). El port retorna
    temprano en select A documentado como AVISO; los cursores A con
    uvar2 = 0 tienen limites -1/-4 (sin movimiento salvo cur muy
    negativo, 1:1 con el binario).
  - Los slots 0x11ebc2 (count B) y 0x11ebc4 (base B) son siempre
    validos en el original (GOT). El port usa campos inyectables
    cnt_11ebc2/base_11ebc4; si estan a NULL se retorna temprano con
    AVISO (camino B de cursores/select/paginas).
  - 0x10ea3d y 0x10ea3e son "epilogos de fila" derivados ((s8)cur % 16)
    y globals reales del menu; sus nombres semanticos previos (init
    flag / selector) quedan como evidencia historica en globals.md.
- **Golden**: modo `stashkey` de tests/ingamemenu_golden.c (argc 18) +
  `mirror_stashkey` + 83 casos en tests/ingamemenu_test.py. Los ids por
  pagina se inyectan en `base + (s8)a51*0x6a` y el sid del stash en
  TODAS las posiciones `0x11ebc4 + k*0x6a` (k = -128..127). Suite:
  610 checks OK (527 + 83).
- **PENDIENTE**: el draw de la pantalla Stash (draw-heavy, regla 6).

## 13. Unidad 8: inGameMenuStashTouch @0x4c808 (ELF 0x3c808..0x3cd38)

Dispatcher de touch de la pantalla Stash (almacen). Ancla GOT:
`r4 = word(ELF 0x3cb10) + 0x4c81a = 0x0003d69a + 0x4c81a = 0x89eb4`
(misma ancla de las unidades 4/5/6/7; ADD Rd, PC = instr+4 sin alinear).
Prologo `push {r4,r5,r6,r7,lr}` @0x4c808; epilogo `pop` @0x4cd36..38.
Literal pools entre medias: 0x4cb0e..0x4cb50 (DAT_0004cb10..4e) y
0x4cd3a..0x4cd80 (DAT_0004cd3c..7e). getTouchEvent @0x32e24 (bl
0x4c80c; r5), readyTouchPress @0x32d60 (bl 0x4c83e; != 0 -> return b
0x4cd36 @0x4c846), closePointToRect @0x32fac (= touch_in_box),
setButtonInfoIndex @0x39b5c, setDrawItemInfoStartY2 @0x3cba0 (escribe
0x10eaf0; a diferencia de la unidad 7, que usaba setDrawItemInfoStartY
@0x39e04 / 0x10eaf8), sortAllItemInven @0x75b78, isPad @0x7c090,
setGamePlayStatus @0x32850, play @0x68a20, buttonInfoWindowTouch2
@0x45924.

- **Slots GOT** (slot_ghidra = 0x89eb4 + word con signo; slot_elf =
  slot_ghidra - 0x10000; global = *(slot)):
  | pool | word | slot ELF | global |
  |---|---|---|---|
  | 0x3cb10 | 0xfffff87c | 0x79730 | 0x10ea3a (tab) |
  | 0x3cb14 | 0xfffff460 | 0x7961c | 0x122e08 (cnt tab1) |
  | 0x3cb18 | 0xfffff434 | 0x79314 | 0x120646 (base tab2) |
  | 0x3cb1c | 0xfffff468 | 0x792e8 | 0x123b4a (base tab0) |
  | 0x3cb20 | 0xfffff05c | 0x79210 | 0x1ec188 (screen_a) |
  | 0x3cb24 | 0xfffff620 | 0x7972c | 0x10ea3b (gate sub-lista) |
  | 0x3cb28 | 0xfffff434 | 0x79680 | 0x10e989 |
  | 0x3cb2c | 0xfffff258 | 0x796cc | 0x10ea51 (curA) |
  | 0x3cb30 | 0xfffff0d8 | 0x79778 | 0x10ea4d (curB) |
  | 0x3cb34 | 0xfffff138 | 0x796f0 | 0x10ea3e |
  | 0x3cb38 | 0xfffff124 | 0x796fc | 0x10ea3d |
  | 0x3cb3c | 0xfffff0a4 | 0x7977c | 0x11ebc4 (stashItemInven) |
  | 0x3cb40 | 0xfffff454 | 0x79624 | 0x10ea58 (ptr) |
  | 0x3cb44 | 0xfffff1e4 | 0x79704 | 0x10eddc (eddc) |
  | 0x3cb48 | 0xfffff058 | 0x79214 | 0x1ec184 (screen_b) |
  | 0x3cb4c | 0xfffff464 | 0x792f8 | 0x123b48 (cnt tab0) |
  | 0x3cb50 | 0xfffff2ee | 0x794a8 | 0x122e06 (cnt tab1) |
  | 0x3cb58 | 0xfffff438 | 0x79310 | 0x120644 (cnt tab2) |
  | 0x3cb68 | 0xffffec8c | 0x79828 | 0x11ebc2 (smax) |
  | 0x3cb70 | 0xfffff098 | 0x791f8 | 0x1ec190 (scrwidth) |
  | 0x3cb8c | 0xfffff9e0 | 0x7925c | 0x10edf1 (NUEVO; salida) |
  (21 slots unicos; 0x794a8/0x79310 extraidos de pools secundarios
  0x4cb10..4e/0x4cd3c..7e con la misma formula.)
- **Pre-bloque** @0x4c818..3e: tab = (s8)*0x10ea3a (ldrb+sxtb,
  ptr salvado en sp[0x14]); base de lista como la unidad 5
  (`iteminven_active_base`): tab 0 -> 0x123b4a, 1 -> 0x122e08, 2 ->
  0x120646, invalido -> r6 = 0 (el original derefereceria NULL en
  select A; el port retorna temprano con AVISO). readyTouchPress:
  touch[0x10] != 0 -> return.
- **Boton stash** @0x4c868..90: rect (screen_a - 0x55, 0, 0x50, 0x1e)
  (screen_a = *(int*)0x1ec188). Hit -> `0x10e989 = 0` (strb @0x4c878),
  `0x10ea3b = 2` (movs/strb @0x4c87c..80), ceros 0x10ea51 @0x4c884,
  0x10ea4d @0x4c886, 0x10ea3e @0x4c888, 0x10ea3d @0x4c88a; id =
  ldrsh [0x11ebc4 + 0x6a*(s8)curB] (curB = *0x10ea4d, ya 0); id<0 ->
  return; si no 0x10ea58 = 0x11ebc4 + off (adds/str @0x4c896..9a,
  simbolico), 0x10eddc = 1 (movs/strb @0x4c89c..a0), cola comun.
- **Boton lista A** @0x4c8a4..cc: rect (screen_a + 5, 0, 0x50, 0x1e)
  (adds#5 @0x4c8aa). Hit -> gate 0x10ea3b = 1 @0x4c8b4, 0x10e989 = 1
  @0x4c8b8, ceros (mismo orden); id sobre la base del tab de ENTRADA;
  id<0 -> return; si no 0x10ea58 = base + 0x6a*(s8)curA, eddc = 1,
  cola comun.
- **Loop de tabs** @0x4c8cc..f2: gate (s8)*0x10ea3b == 1 (ldrsb/cmp
  @0x4c8d0..6). 3 rects (0x72 + i*0x2d, 0x1b, 0x28, 0x28) con i =
  0..2 (adds r1,#0x2d por iteracion @0x4c8e0). Hit -> tab = i
  (strb @0x4c8f2), 0x10ea51 = 0, 0x10ea3e = 0, id check sobre la base
  del tab de ENTRADA y cola comun (via b 0x4ca68).
- **Rejilla A** (gate 1) @0x4c940..be: 16 celdas ((i&3)*0x32 + 0x21,
  (i>>2)*0x28 + 0x65, 0x23, 0x23) (and#3/lsl#2/uxtb/adds#0x21 /
  lsr#2/lsl#2/adds#0x65 @0x4c94a..6e). Hit -> 0x10ea3e = i (strb
  @0x4c972), 0x10ea51 = (u8)(i + (cur/16 trunc)*16) (and#0xf0/orr
  @0x4c97a..86) — SOLO escribe 0x10ea51, a diferencia de la unidad 6
  (que tambien escribia 0x10ea4e/50); id sobre base de entrada; id<0
  -> return; si no ptr, eddc = 1, cola comun.
- **Rejilla B** (gate 2) @0x4c9c0..a4: mismas 16 celdas; hit ->
  0x10ea3d = i @0x4c9f2, 0x10ea4d = (u8)(i + (cur/16)*16) @0x4c9fa
  ..06; id = ldrsh [0x11ebc4 + 0x6a*(s8)curB]; id<0 -> return; si no
  ptr + eddc = 1 + cola comun.
- **Sort** @0x4caa6..ba: rect (0xa, 0x1b, 0x28, 0x28) (movs/movs#
  inmediatos @0x4cab0..b6); hit -> sortAllItemInven(1) (movs r0,#1
  @0x4cab6; bl 0x75b78 @0x4cab8) y return — r0 = 1 inmediato, NO
  residuo de stack (la unidad 6 usaba r0 = residuo de
  buttonInfoWindowTouch2).
- **Paginas** @0x4cabc..c4 (up, -0x10) / @0x4cb52..d4 (down, +0x10):
  ry = isPad() ? *(int*)0x1ec184 + 0x78 : 0x11a (bl 0x7c090 / ldr
  0x1ec184 / adds#0x78 / movs 0x11a @0x4cac2..ce y 0x4cb5e..6a); rects
  (0xb, ry - 0x14, 0x28, 0x28) y (0xd1, ry - 0x14, 0x28, 0x28)
  (sub#0x14 @0x4cad2/0x4cb6c). Variante A (gate 1): up — si (s8)curA
  <= 0xf -> return (cmp#0xf/ble @0x4cae6..a); down — count por tab de
  ENTRADA (0 -> *0x123b48 @0x4cb88, 1 -> *0x122e06 @0x4cb8c, 2 ->
  *0x120644 @0x4cb90, invalido -> r0 = 0 SIN deref @0x4cb80); si
  (s8)curA >= (s8)count - 0x10 -> return (subs#0x10/sxtb/cmp/bge
  @0x4cb94..a4); curA = (u8)(curA +- 0x10) @0x4cae2/0x4cba6. Variante
  B (gate 2): count = (s8)*0x11ebc2 (ldrb+sxtb @0x4cbc2..c8);
  mismos gates con 0x10ea4d @0x4cbc2..d4; curB = (u8)(curB +- 0x10)
  @0x4cc4a/0x4cc4c. Tras mover: id = ldrsh [base (A) o 0x11ebc4 (B) +
  0x6a*(s8)cur]; id<0 -> return; si no ptr + eddc = 1 + cola comun.
- **Boton salir** @0x4cc52..e2: rect (*(int*)0x1ec190 - 0x28, 0,
  0x28, 0x28) (ldr 0x1ec190/subs#0x28 @0x4cc58..5e). Hit ->
  setGamePlayStatus(2) (movs r0,#2; bl 0x32850 @0x4cc66..6a),
  play(0x1b, 0) (movs/movs/bl 0x68a20 @0x4cc6c..72) y `*0x10edf1 = 2`
  (movs r0,#2; strb @0x4ccdc..e2 via slot 0x7925c) — NUEVO global
  (byte); la unidad 7 no tocaba 0x10edf1 y usaba play 0x1c +
  setGameStatusGamePlaying(1), ausentes aqui.
- **Cola** @0x4cd04..36: gate `*0x10eddc == 1` (ldrb/cmp @0x4cd06..a);
  si (s8)0x10ea3b == 2: id = ldrsh [0x11ebc4 + 0x6a*(s8)curB]
  @0x4cd16..28; si no: id = ldrsh [base_entrada + 0x6a*(s8)curA]
  (r6 preservado del pre-bloque) @0x4cd2c..2e; id<0 -> return; si no
  buttonInfoWindowTouch2(screen_a + 0xa, 0x1e) (ldr 0x1ec188/adds#0xa;
  movs r1,#0x1e; bl 0x45924 @0x4cd30..34).
- **Diferencias vs unidad 6 (inGameMenuItemInvenTouch)**: dos botones
  superiores (stash/lista A) en vez de uno; loop de tabs GATED por
  0x10ea3b == 1 (unidad 6 sin gate); rejilla A escribe solo 0x10ea51;
  sort con r0 = 1 inmediato; salida escribe 0x10edf1 = 2 y usa
  setDrawItemInfoStartY2 (0x10eaf0) en vez de setDrawItemInfoStartY
  (0x10eaf8).
- **AVISOs**: tab invalido en el pre-bloque deja r6 = 0 (deref
  potencial; el port retorna temprano con AVISO, 1:1 en semantica
  observable); los slots 0x11ebc2/0x11ebc4 son siempre validos en el
  original (GOT) — el port usa campos inyectables con retorno
  temprano + AVISO si NULL; 0x10edf1 es un global nuevo (byte,
  antes registrado como "arg s8 de loadData").
- **Golden**: modo `stashtouch` de tests/ingamemenu_golden.c (argc 25)
  + `mirror_stashtouch` + 64 casos en tests/ingamemenu_test.py (SA =
  480, SB = 320, SW = 480). Los ids por pagina se inyectan en TODAS
  las posiciones `k*0x6a` (k = -128..127) y el sid del stash en
  `g_stash+0x4000 + k*0x6a`. Suite: 677 checks OK (613 + 64).
- **PENDIENTE**: el draw de la pantalla Stash (draw-heavy, regla 6).

## 14. Unidad 9: inGameMenuEquipItemTouch @0x46034 (ELF 0x36034..0x36172)

Dispatcher de touch de la pantalla equip-item (pareja touch de la
unidad 4). Ancla GOT: `r4 = word(ELF 0x36174) + 0x46044 = 0x00043e70 +
0x46044 = 0x89eb4` (misma ancla de las unidades 4/5/6/7/8). Prologo
`push {r4,r5,r6,r7,lr}; sub sp,#0x14` @0x46034..36; epilogo `add
sp,#0x14; pop` @0x46170..72. Literal pool al final: 0x46174..0x46194
(DAT_00046174..94). Segunda ancla rodata: `r7 = word(ELF 0x36178) +
0x46054 = 0x00041788 + 0x46054 = 0x877dc` (bytes de offset X de la fila
central). getTouchEvent @0x32e24 (bl 0x46038; r6), readyTouchPress
@0x32d60 (bl 0x46042; != 0 -> return b 0x46170 @0x4604a),
closePointToRect @0x32fac, __aeabi_idivmod @0x7ea94, __divsi3 @0x7e9b8,
getItemList @0x743b4, setPopupType @0x39e14, setButtonInfoIndex
@0x39b5c, setDrawItemInfoStartY2 @0x3cba0, setGamePlayStatus @0x32850,
changeInGameMenu @0x3cbb0, play @0x68a20, buttonInfoWindowTouch2
@0x45924.

- **Slots GOT** (slot_ghidra = 0x89eb4 + word con signo; slot_elf =
  slot_ghidra - 0x10000; global = *(slot)):
  | pool | word | slot ELF | global |
  |---|---|---|---|
  | 0x3617c | 0xfffff83c | 0x796f0 | 0x10ea3e (slot equip, u8) |
  | 0x36180 | 0xfffff770 | 0x79624 | 0x10ea58 (ptr trabajo) |
  | 0x36184 | 0xfffff70c | 0x795c0 | 0x11e872 (equipItemInven base) |
  | 0x36188 | 0xfffff850 | 0x79704 | 0x10eddc (eddc) |
  | 0x3618c | 0xfffff344 | 0x791f8 | 0x1ec190 (scrwidth) |
  | 0x36190 | 0xfffff35c | 0x79210 | 0x1ec188 (screen_a) |
  (6 slots; los mismos globals que la unidad 4 salvo 0x1ec190/0x1ec188.)
- **Rejilla 3x3** @0x46052..4610c: i = 0..8 con `cmp r5,#4; beq 0x46108`
  @0x46052..54 — la celda central (i = 4) NO tiene rect (es el cuerpo
  del paperdoll). Para i != 4:
  - xoff: `subs r3,r5,#3; cmp r3,#2; bhi` @0x46058..5e — solo i = 3..5
    carga `(s8)rodata[0x877dc + i + 0xc]` (adds r5,r7; ldrb [r3,#0xc]
    @0x46060..62): bytes ELF 0x777eb/ec/ed = 0xe0/0x00/0x20 =
    -32/0/+32. Para i = 0..2: `str r1(0),[sp,#8]` @0x46056..5a.
  - x = `(i%3)*0x29 + xoff + 0x3e` (idivmod @0x7ea94 bl 0x4606e; muls
    #0x29 @0x46072..74; adds #0x43 @0x46078; adds xoff @0x4607c; subs #5
    @0x460a6); y = `(i/3)*0x2c + 0x3c` (__divsi3 @0x7e9b8 bl 0x46082;
    muls #0x2c @0x46086..88; adds #0x3c @0x46096); w = 0x22, h = 0x28
    (pila @0x4609a..a4). closePointToRect(touch.x, touch.y, ...) bl
    0x460aa; `beq 0x46108` @0x460ae..b0.
  - Slot seleccionado: `str r5,[sp,#8]` (local_20 = i) @0x4608a y si
    `cmp r5,#4; ble` falla (i > 4): `subs r1,r5,#1; str` @0x46090..92 —
    idx = i para i <= 4, i-1 para i > 4 (i = 5..8 -> 4..7).
- **Camino hit** @0x460b2..46136:
  1. `*0x10ea3e = (u8)idx` (ldr slot 0x3617c; lsls/lsrs #0x18; strb
     @0x460b8..c0).
  2. off = `0x6a * (s8)idx` (lsls/asrs #0x18; muls #0x6a @0x460c2..ca);
     base = *(slot 0x36184) = 0x11e872 (ldr r6 @0x460ce);
     `*0x10ea58 = base + off` (adds/str @0x460d0..d2, simbolico).
  3. id = `ldrsh [off + base]` @0x460d4; `cmp #0; bge` @0x460d6..d8.
  4. id < 0: getItemList (bl 0x743b4 @0x460da) + setPopupType(0xb)
     (movs r0,#0xb; bl 0x39e14 @0x460de..e0); b 0x46136.
  5. id >= 0: `*0x10eddc = 1` (ldr slot 0x36188; movs r2,#1; str
     @0x460e6..ee); setButtonInfoIndex(0) (movs r0,#0; bl 0x39b5c
     @0x460f0); setDrawItemInfoStartY2(0x3e) (movs r0,#0x3e; bl 0x3cba0
     @0x460f4..f6); reescritura `*0x10ea58 = 0x11e872 + 0x6a*(s8)(u8)
     *0x10ea3e` (ldrsb [r7,r3] @0x460fc; muls/adds/str @0x460fe..6104).
  6. Ambos caminos: play(0x1b, 0) @0x46136..3a (b 0x46136 desde 0x460e4/
     0x46106); b 0x46170 (return).
- **Boton salir** @0x4610e..32: rect `(*(int*)0x1ec190 - 0x28, 0, 0x28,
  0x28)` (ldr slot 0x3618c; ldm r6!,{r0,r1} relee touch @0x46110; subs
  #0x28 @0x4611c; w/h = 0x28 en pila @0x46116..1a). Hit ->
  setGamePlayStatus(4) (movs r0,#4; bl 0x32850 @0x46128..2a) +
  changeInGameMenu(0x1c, 0) (movs r0,#0x1c; movs r1,#0; bl 0x3cbb0
  @0x4612e..32) + play(0x1b, 0) @0x46136..3a; return. Difiere de la
  unidad 4 (kc 0x30: changeInGameMenu + play(0x1c,0), SIN
  setGamePlayStatus) y de la unidad 8 (pstat 2 + play 0x1b + 0x10edf1=2,
  SIN changeInGameMenu).
- **Cola sin hit** @0x46140..6c: gate `*(int*)0x10eddc == 1` (ldr slot
  0x36188; ldr/cmp/bne @0x46142..48); id = `ldrsh [base + 0x6a*(s8)(u8)
  *0x10ea3e]` (ldr slot 0x3617c @0x46150; ldrb @0x46154; lsls/asrs #0x18
  @0x46156..58; muls #0x6a @0x4615a; ldrsh [r2,r3] @0x4615c);
  `cmp #0; blt 0x46170` @0x4615e..60; si no buttonInfoWindowTouch2
  (r0 = *(int*)0x1ec188 + 0xa (ldr slot 0x36190 @0x46166; ldr; adds
  #0xa @0x4616a), r1 = 0x1e (movs @0x46164); bl 0x45924 @0x4616c).
- **AVISOs**: base 0x11e872 (GOT 0x795c0) siempre valida en el original
  — el port usa m->hero (misma inyectable de la unidad 4) con retorno
  temprano + AVISO si NULL; el id de la cola se lee en base +
  (s8)(u8)*0x10ea3e, con 0x10ea3e hostile puede leer fuera de los 8
  records (el golden cubre offsets k*0x6a para k = -128..127).
- **Golden**: modo `equiptouch` de tests/ingamemenu_golden.c (argc 10)
  + `mirror_equiptouch` + 24 casos en tests/ingamemenu_test.py (EQA =
  EQW = 480; iid en TODAS las posiciones `g_ebase+0x4000 + k*0x6a`, k =
  -128..127). Suite: 701 checks OK (677 + 24).
- **PENDIENTE**: el draw de la pantalla equip-item (draw-heavy, regla
  6); QUICKSLOTS (2/10 portados) como siguiente frente de la lane B2.

## 15. Unidad 10: getEquipPosX/getEquipPosY @0x40e90/0x40eb4 (ELF 0x30e90..0x30eb2 / 0x30eb4..0x30ed6)

Par de helpers puros de posicionamiento de la pantalla equip-item (sin
globals, sin llamadas salvo case_uqi @0x7e990; probables inlined del
original en drawInGameMenuEquipItem y origen de la matematica de rects
de la unidad 9). Firma: (param1 r0, param2/d r1, sel r2).

- **getEquipPosX** @0x40e90: `push {lr}; adds r3,r0,#0; movs r0,#0;
  cmp r2,#3; bhi 0x40eb2` — sel (unsigned) > 3 -> return 0. case_uqi
  bl 0x7e990 @0x40e9c con lr = 0x40ea0; tabla @ELF 0x30ea0 = bytes 02
  02 05 07 -> sel 0,1 -> 0x40ea4 (`asrs r1,#1; adds r0,r3,r1` = p1 +
  (d >> 1) aritmetico), sel 2 -> 0x40eaa (`subs r0,r3,#7`), sel 3 ->
  0x40eae (`adds r3,r3,r1; adds r0,r3,#7` = p1 + d + 7). `pop {pc}`
  @0x40eb2.
- **getEquipPosY** @0x40eb4: misma estructura; tabla @ELF 0x30ec4 =
  bytes 02 04 07 07 -> sel 0 -> 0x40ec8 (`subs #7`), sel 1 -> 0x40ecc
  (`adds r3,r3,r1; adds #7`), sel 2,3 -> 0x40ed2 (`asrs r1,#1;
  adds`). `pop {pc}` @0x40ed6.
- **Port**: `ingamemenu_get_equip_pos_x/y` (port/src/ingamemenu.c
  unidad 10, API publica para el draw futuro). Sin AVISOs (funciones
  puras; el overflow de 32 bits en p1 + d + 7 es bug-compatible con el
  binario y cubierto en el golden con d = 0x7fffffff).
- **Golden**: modo `eqpos` de tests/ingamemenu_golden.c (argc 6: px py
  d sel) + 17 casos en tests/ingamemenu_test.py (sel 0..3, d negativo
  para el asrs con signo, overflow 32 bits, sel fuera de rango 4/0xff/
  -1/-0x8000 -> 0). Suite: 718 checks OK (701 + 17).

## 16. Unidad 11: handleItemInvenPopup @0x4e4ac (ELF 0x3e4ac..0x3e820)

Dispatcher del popup de item del inventario. Sin llamadores directos `bl`
en el binario: gameMenuPaint @0x420b8 lo invoca indirectamente con
(r0 = (u16)popup type, r1 = 0) (pseudocode_pdc.txt linea 27574). Retorno
CONCAT44(local_1c, local_20) = (r1 << 32) | r0: el `push {r0,r1,...}`
@0x4e4ac almacena param_1 en [sp] y param_2 en [sp,#4]; los caminos los
reescriben con los mismos stores que alimentan los params de pila de
setPopupInfo (local_20 = -1, local_1c = 1/spc4/param2). El port devuelve
uint64_t y ademas registra hp_ret_lo/hp_ret_hi en la struct.

- **Jumptable principal** (case_uhi @0x7e9a4: target = lr_base + 1 + e*2,
  lr = 0x4e4be; tabla u16 @ELF 0x3e4be): 0->0x4e4f8 (delega
  inGameMenuItemInvenTouch @0x45d14 + inGameMenuItemInvenKey @0x4543c),
  4->0x4e66e (questionPopup), 5->0x4e5d2, 0xa->0x4e5d8, 0xc->0x4e510,
  0xd->0x4e502, 0x10->0x4e51e, 0x11/0x12->0x4e52c (itemSelect),
  0x1b/0x1c->0x4e5e6; types > 0x1c (cmp/bhi @0x4e4b4) y el resto (1, 2,
  3, 6..9, 0xb, 0xe, 0xf, 0x13..0x1a) -> 0x4e81c (drawBasePopup @0x3b2d8).
- **case 4** @0x4e66e: drawQuestionPopup + touch + key; key==0 -> fin;
  (s8)0x10ede0 != 0 -> fin; getSelectedButtonType: 3 -> getPopupNextStepType
  con case_uqi @0x7e990, tabla u8 @ELF 0x3e700 (lr = 0x4e700; target =
  tabla + e*2; entradas 26 90 90 90 05 0a 14 19 1e): nextStep 0 ->
  0x4e74c (w = *(int*)0x10ea58; w==0 -> fin; useItem((s16)w, *(int*)
  0x11181c, -1); ret==0 -> setPopupInfo(0,-1,KEY_STR_1994,0xf03300,-1,1)
  + ret (-1,1)), 4..7 -> setPopupType(5) + setProcessingType(1..4) +
  setProcessingCounter(0), 8 -> 0x4e73c (putPackageItemToInven(w)), 1..3
  -> epilogo (e=0x90), >8 -> fin. selbtn 0x11 -> 0x4e7e8: w==0 -> fin;
  tb = ITEM_DATA[(s16)w * 9] @0x4e7f4..fa; (s8)tb==0x12 ->
  crystalEquipPopupSelect @0x3b7d0; (s8)tb==0x1e && id==0x315 ->
  crystalExtractSelect @0x3b754. selbtn 1 -> camino case 1 @0x4e6a2
  (NOTA: NO hay gate nula de w aqui, solo el ldrsh). else -> fin.
- **case 1** @0x4e6a2 (via selbtn 1 del case 4): id = (s16)**(0x10ea58);
  getItemInvenType(id)==0 -> sort = (s8)(u8)getSortIndex((s8)0x10ea51)
  (ldrsb arg @0x4e6b6..be; lsls/lsrs/asrs 0x18 del retorno), else sort =
  (s8)0x10ea50; removeItemFromInvenUseIdx(id, 1, sort)==0 -> fin; si no
  setPopupInfo(0,-1,KEY_STR_1911,0xfff9d7,-1,1) + ret (-1,1).
- **cases 5/0xa/0xc/0xd/0x10**: tripleta draw+touch+key de
  makingItem/leftRightQuestion/deleteMultiItem/quickSlot/
  crystalEqupInvenQuestion (dirs en los comentarios por caso).
- **cases 0x11/0x12** @0x4e52c: base = 0x11e872 si (type==0x11 &&
  (s8)0x10ea92==1) else 0x123b4a (pools 0x3e788/0x3e78c);
  drawItemSelectPopup(base) + drawCancelButton + touch + key; gate
  (s8)0x11c941 > 0; getItemSelectIndex() < 0 -> fin; freeTmpItemInven();
  type 0x11 -> KEY_STR_1905/spc4=4/0xfff9d7; type 0x12 ->
  getMainInvenItemIndex()*0x6a + 0x123b4a -> getCrystalSocketCount ->
  cnt = (s16)r0 -> checkFullInven(0x284, cnt) (movs 0xa1; lsls #2):
  !=2 -> KEY_STR_2003/spc4=1/0xf03300, ==2 -> KEY_STR_1907/spc4=4/
  0xfff9d7; setPopupInfo(0,-1,str,color,-1,spc4) + ret (-1,spc4) +
  0x10ede0 = 0 @0x4e5b8..be.
- **case 0x1b** @0x4e606: gates como case 4 (qkey + (s8)0x10ede0); gems
  0x110ae8 -= 9; count 0x123b48 += 0x10; shareSaveData @0x5cf18;
  saveGemData(gems) @0x5cf0c; setPopupInfo(0,-1,KEY_STR_2019,0xfff9d7,
  -1,1) + ret (-1,1).
- **case 0x1c** @0x4e640: *(byte*)0x7cdb8 = (char)*(int*)0x106758;
  *(byte*)0x7cdb9 = (u8)0x10ea41 (leido ANTES del change); 
  setGamePlayStatus(4) @0x32850; changeInGameMenu(0x22, 1) @0x3cbb0;
  *(byte*)0x10e988 = 1; retorno SIN cambios (local_1c/local_20 = params).
- **Slots GOT** (ancla word(ELF 0x3e780) + 0x4e4b6 = 0x89eb4): 0x796e4 ->
  0x10ea92 (crystalEquipInven), 0x795c0 -> 0x11e872 (base equip),
  0x792e8 -> 0x123b4a (records tab0), 0x796d8 -> 0x11c941
  (currentTmpInvenSize), 0x79238 -> 0x10ede0 (confirm), 0x79400 ->
  0x110ae8 (gems), 0x792f8 -> 0x123b48 (count), 0x793d0 -> 0x106758
  (game status), 0x89884 -> 0x7cdb8, 0x89888 -> 0x7cdb9, 0x893d4 ->
  0x10ea41, 0x89740 -> 0x10e988 (S2), 0x79624 -> 0x10ea58 (work ptr),
  0x892e0 -> 0xeeaf0 (ITEM_DATA), 0x89318 -> 0x11181c (unit index ptr).
  Strings rodata via add r2,pc (ELF): KEY_STR_1905 @0x76587, _1907
  @0x76594, _1911 @0x75dc4, _1994 @0x76183, _2003 @0x76150, _2019
  @0x765a1. Colores literales de pool: 0xfff9d7 (0x3e79c) / 0xf03300
  (0x3e7e0).
- **Port**: `ingamemenu_handle_item_inven_popup` (port/src/ingamemenu.c,
  unidad 11) con 39 hooks `hp_*` + contadores por hook; el word de
  *(0x10ea58) se lee via inyectable `work_mem` (AVISO: NULL -> 0, el slot
  siempre es valido en el original); globals externas (0x123b48,
  0x110ae8, 0x10ede0, 0x106758, 0x7cdb8/9, 0x10ea92, 0x10e988) como
  espejos locales para el COORDINADOR (mismo patron de
  draw_item_info_start_y).
- **Golden**: modo `handlepopup` de tests/ingamemenu_golden.c (argc 26:
  23 args + s1hex) + `mirror_handlepopup` + 55 casos en
  tests/ingamemenu_test.py (todas las ramas de los 10 casos, nextStep
  0..9, cristales 0x12/0x1e+0x315, gates 0x10ede0/0x11c941/selidx,
  gems wrap, plantilla del change(0x22) pass/fail). Suite: 772 checks OK
  (718 + 54).
- **PENDIENTE**: los draw* llamados siguen bloqueados por regla 6 (sin
  REFERENCIA-VISUAL no se portean); wiring de los espejos externos por el
  COORDINADOR.

## Fase 0 — matriz pdc<->ASM del subsistema (2026-12-13, BRAVO)

Verificacion Fase 0 (metodologia del admin 2026-12-12) de las 16 funciones
MENU IN-GAME: `docs/fase0_menu_ingame.md` (numeros generados por
`tools/fase0_verify.py`). Puntos clave: jumptable de inGameMenuSelectKey NO
recuperada por Ghidra (@ELF 0x3b698) — decodificar a mano antes de portear;
doble convencion de keycodes (negativos y 0x30/0x32/0x34/0x35/0x36/0x38);
micro-helpers internos de changeInGameMenu @0x2d554/0x2d556/0x2d658 (no estan
en INDEX). Los 12 FALTANTE quedan listos para port con golden espejo
(sujetos a regla 6 de REFERENCIA-VISUAL los draw*).

## 17. Menú principal: newGame + help (key/touch) — u254 (CERRADO trazado 1:1, sin port)

Convención común: gate `(u8)*bKey (0x1066f8, slot 0x79254) == 0` -> return;
`k = *keyCode (0x1066f4, slot 0x79258)`. Touch: `t = getTouchEvent()
(0x22e24)`; `readyTouchPress()` (0x22d60) == 0 -> return. Hit-test con
`closePointToRect(px, py, rx, ry, rw, rh)` (0x22fac). Sonidos via
`play(id, 0)` (0x58a20). Cursor `m_byIndex (0x10edf1, slot 0x7925c)`.

### 17.1 newGameTouch 0x2b490..0x2b556 (198 B)

Pantalla de selección de slot de partida nueva. 3 slots i = 0..2, rects
`(CX − 0xa0, CY − 0x71 + i*0x54, 0x140, 0x50)`:
- Hit slot i: `*(u8*)currentSavePos (0x110a20, slot 0x7927c) = i`;
  `(s16)savePos[i] (0x110a22 s16[], slot 0x79278, idx i) == -1` (slot vacío)
  -> `setGameStatusGameMenu(0x17)` (0x29eac); ocupado -> `setPopupInfo(0, -1,
  "KEY_STR_1895" @0x75c94, 0xfff333, -1, 4)` + `*(u8*)selectKeyType
  (0x10ede0, slot 0x79238) = 1`. Luego `play(0x1b, 0)` y return.
- Back: rect `(SCRWIDTH − 0x1f, 0, 0x1f, 0x1f)` (esquina sup-dcha 31×31):
  `setGameStatusGameMenu(7)`; `m_byIndex = 0`; `play(0x1c, 0)`.

### 17.2 newGameKey 0x2b668..0x2b72e (198 B)

- k == -1 o 0x32 -> arriba: `m_byIndex = (m_byIndex == 0) ? 2 : m_byIndex-1`.
- k == -2 o 0x38 -> abajo: `m_byIndex = (m_byIndex == 2) ? 0 : m_byIndex+1`.
- k == -5 o 0x35 -> confirmar (igual que hit de touch): `currentSavePos =
  m_byIndex`; `savePos[m_byIndex] == -1` -> setGameStatusGameMenu(0x17);
  si no -> setPopupInfo(0, -1, coreano inline "저장데이터가 있습니다\n덮어..."
  @0x75cd9 — NO KEY_STR, literal propio del pool @0x2b748, 0xfff333, -1, 4)
  + selectKeyType = 1; luego play(0x1b, 0).
- k == -0x10 o 0x30 -> cancel: setGameStatusGameMenu(7); m_byIndex = 0;
  play(0x1c, 0).

QUIRK: touch usa KEY_STR_1895 @0x75c94, key usa el coreano inline @0x75cd9
(mensajes gemelos "hay datos guardados, ¿sobrescribir?" con literales
distintos).

### 17.3 mainMenuHelpKey 0x2a1ac..0x2a22e (130 B)

- k == -3 o 0x34 -> página previa: `m_byIndex = (m_byIndex == 0) ? 0x24 :
  m_byIndex - 1` (37 páginas 0..0x24).
- k == -4 o 0x36 -> página siguiente: `m_byIndex = (m_byIndex == 0x24) ? 0 :
  m_byIndex + 1`.
- k == -0x10 o 0x30 -> cancel: setGameStatusGameMenu(7); `m_byIndex = 3`;
  play(0x1c, 0).

### 17.4 mainMenuHelpTouch 0x2a238..0x2a30c (212 B)

- Flecha previa: rect `(CX − 0x41, CY + 0x53, 0x2d, 0x2d)`: `m_byIndex =
  (m_byIndex == 0) ? ((u8)*game_locale (0x106978, slot 0x793e8) == 1 ? 0x24
  : 0x23) : m_byIndex - 1`. QUIRK: el límite de wrap depende de game_locale
  (1 -> 37 páginas, otro -> 36).
- Flecha siguiente: rect `(CX + 0x14, CY + 0x53, 0x2d, 0x2d)`: si ya está
  en la última página (0x24 con locale 1, 0x23 con otro) -> `m_byIndex = 0`
  (el binario escribe r7 = resultado del closePoint previo = 0); si no ->
  m_byIndex + 1.
- Back: rect `(SCRWIDTH − 0x1f, 0, 0x1f, 0x1f)`: setGameStatusGameMenu(7);
  `m_byIndex = 3`; play(0x1c, 0).

Globals nuevas: ninguna (game_locale 0x106978 ya documentada en
contract_combate/paperdoll). Caller de 17.3/17.4: openPaint (contract §x:
drawMainMenuHelp bl @0x40dca → mainMenuHelpTouch bl @0x40dce →
mainMenuHelpKey (bl 0x2a1ac) @0x40dd2).

## 18. gameMenuPaint @ELF 0x420b8..0x434e4 (Ghidra 0x520b8), 0x142c B — u273

Dispatcher del menú in-game. Cierra el ÚLTIMO FALTANTE del inventario
(ia-read/SUBSISTEMAS.md TOTAL col3 1->0). El jumptable ya estaba
decodificado en docs/fase0_gamemenupaint_jt.md (BRAVO, 2026-12-13);
esta pasada verifica insn-a-insn el cuerpo completo contra esa tabla.

### 18.1 Prólogo y mecanismo de despacho

- 0x420bc bl getPopupType (0x277c8) -> r4 = tipo de popup activo
  (0 = sin popup). 0x420c0-c8: r5 = 0x79eb4 (base GOT, add r5,pc
  @0x420c6 con lit 0x37dea @pool 0x423d4); r3 = [r5+r3off] con
  r3off = 0xfffff520 (lit @0x423d8) -> slot GOT 0x793d4 -> bss
  0x10ea41; 0x420cc ldrsb r0,[r3] -> estado = (s8)*(u8*)0x10ea41
  (status_10ea41, ya nombrado en contract_shop §29.2).
- Gate 0x420ce: estado > 0x25 (unsigned, cmp/bls) -> bl 0x4349c.
- 0x420d6 bl __gnu_thumb1_case_uhi (0x6e9a4); tabla u16 de 38
  entradas @0x420da..0x42125 (target = 0x420da + tabla[i]*2). Tabla
  decodificada en fase0_gamemenupaint_jt.md §2 (38 estados, casos
  RED 11-19/33 OMITIDOS por decisión Ansmoun).
- 0x4349c = `add sp,#0x14; pop {r4-r7,pc}` (verificado insn a insn):
  SALIDA PURA del dispatcher. Todo `bl 0x4349c` dentro de los bloques
  = return de gameMenuPaint. Los bloques están en layout lineal y
  cada uno termina en la salida común; los casos default (3, 6, 8,
  25, 26) saltan directo a 0x4349c.
- Estructura común de cada bloque de pantalla: draw(...) ->
  `cmp r4,#0; beq touch/key` (solo procesa input si NO hay popup) ->
  bl 0x4349c (salir) -> [ruta popup: drawBasePopup 0x2b2d8 + salir].

### 18.2 Bloques verificados (target -> secuencia bl, direcciones ELF)

- 28 @0x42126: drawInGameMenuSelect 0x40534; r4==0 ->
  inGameMenuSelectTouch 0x3b7dc + inGameMenuSelectKey 0x3b5c8;
  checkExperienceNotRegist 0x1d34c gate (r0!=0 -> salir).
- 0/29/30 ruta común @0x42146: r4==4 -> drawQuestionPopup 0x27ab0 +
  questionPopupTouch 0x27b84 + questionPopupKey 0x2b1f8; r0==0 ->
  salir; flag (s8)*0x10ea41-ish slot [r5+lit] -> freePigDungeonInfo
  0x261dc si ldrsh==2; getCashDungeonPlayStruct 0x50d90 ->
  freeCashDungeonInfo 0x2626c; drawNetProcessPopup 0x1d1c8; r4!=4/6
  -> drawBasePopup 0x2b2d8 + freeCashItemListStruct 0x1f9e0 +
  freePackageItemStruct 0x1fb2c -> salir.
- 0 @0x421c0: drawInGameMenuCharInfo 0x2fc08; r4==0 ->
  inGameMenuCharInfoTouch 0x30918 + inGameMenuCharInfoKey 0x30738;
  drawStatUpgrade 0x30990 + statUpgradeTouch 0x30cb0 -> salir.
- 1 @0x421ea: drawInGameMenuEquipItem 0x31528; r4==0 ->
  inGameMenuEquipItemTouch 0x36034 + inGameMenuEquipItemKey 0x3571c;
  popup item-select (r4==0xb entra directo): gate byte*0x6a -> si
  ldrsh>=0 drawItemSelectPopup2 0x325a8 + itemSelectPopupTouch2
  0x2deb4 + itemSelectPopupKey 0x2db30 + getItemSelectIndex 0x28324
  (>=0) -> changeWeaponPopupSelect 0x2c92c; drawItemSelectPopup
  0x3221c + itemSelectPopupTouch 0x2dc50 + itemSelectPopupKey 0x2db30
  + getItemSelectIndex + changeWeaponPopupSelect; r4!=0 ->
  drawBasePopup -> salir.
- 2 @0x42268: drawInGameMenuInventory 0x31e00 + drawInGameBagButton
  0x3ba68 + handleItemInvenPopup 0x3e4ac(arg=r4); r4==0 ->
  drawCancelButton 0x60bdc -> salir.
- 4 @0x42286: drawInGameMenuSkillTree 0x333f8; r4==0xd ->
  drawQuickSlotPopup 0x3e324 + quickSlotPopupTouch 0x2aa58 +
  quickSlotPopupKey 0x2a874; r4==0x16 -> drawBladeSimpleInfo 0x32810
  + bladeSimpleInfoTouch 0x32d48 + bladeSimpleInfoKey 0x32c9c;
  r4==0 -> inGameMenuSkillTreeTouch 0x35ab0 + inGameMenuSkillTreeKey
  0x351fc; si no drawBasePopup -> salir.
- 5 @0x422ca: drawInGameMenuQuestBook 0x34144; r4!=0 -> drawBasePopup
  -> salir; inGameMenuQuestBookTouch 0x33c54 + inGameMenuQuestBookKey
  0x33e5c + drawCancelButton -> salir.
- 7 @0x422ea: drawInGameMenuSetSystem 0x41f80; r4==0 ->
  inGameMenuSetSystemTouch 0x3459c + inGameMenuSetSystemKey 0x34648 +
  drawCancelButton -> salir; checkExperienceNotRegist gate; r4==4 ->
  drawQuestionPopup triple; getPopupNextStepType 0x277e8: ==1 ->
  saveData 0x4cfb8 + saveList 0x494b4 + play(0x1b, slot) 0x58a20 +
  setPopupInfo 0x2b334; ==3 -> setLoadType 0x22884; luego
  setPopupNextStepType(0) 0x277d8 -> drawBasePopup -> salir.
- 20 @0x4238a: r4==4 -> drawQuestionPopup triple; canISave 0x34614:
  si puede -> saveData + saveList + play(0x1b, slot); luego
  setSimpleInfo 0x4bf24 + setGamePlayStatus(2) 0x22850 +
  setGameStatusGamePlaying(1) 0x4a8c4 -> salir; r4!=4 -> drawBasePopup
  o setGamePlayStatus/setGameStatusGamePlaying/play(0x1a?) @0x4242c-3e
  -> salir.
- 30/31 @0x42442: drawQuestionPopup triple @0x4245c;
  getPopupNextStepType: setGamePlayStatus(2) + setGameStatusGamePlaying
  (salir al juego) o setPopupInfo @0x424bc; drawBasePopup -> salir.
- 31 @0x424f0: drawQuestionPopup triple @0x424fc; setPopupType 0x29e14
  @0x4251e; setGamePlayStatus(2) + setGameStatusGamePlaying @0x4252e;
  bloque overlay GRP_SetColor(0xcccccc)/GRP_SetAlpha/GRP_FillBox
  @0x4253e-66; getRandom 0x6baf4 @0x425e0; removeCopyItem 0x62d60
  @0x42636; setUnitDirection 0x58de8 @0x42670; cOtP 0x60d04 x2
  @0x42680/8c; setPopupType + setGamePlayStatus(2) +
  setGameStatusGamePlaying @0x426ac-b8; drawBasePopup -> salir.
- 9 @0x426dc: drawInGameMenuSetSystem 0x41f80 (marco); drawOptionData
  0x2944c + optionDataTouch 0x2d7e8 + optionDataKey 0x2d660 -> salir.
- 37 @0x4270c: drawControlCustom 0x4ff78 + controlCustomTouch 0x50248;
  drawQuestionPopup triple @0x4271c; saveJoypad2File 0x49d3c +
  loadJoypadFromFile 0x49e30 + resetJoyPadTouchdata4iPad 0x4fb5c;
  changeInGameMenu 0x2cbb0 @0x4274e -> salir.
- 10 @0x427d8: drawInGameMenuSetSystem 0x41f80 + drawInGameMenuHelp
  0x3eb28 + inGameMenuHelpTouch 0x36218 + inGameMenuHelpKey 0x36194
  -> salir.
- 11 @0x427ec (RED OMITIDA): drawNetworkGiftMenu 0x1ecb8 +
  networkGiftMenuTouch 0x1edd8 + networkGiftMenuKey 0x1ee48;
  drawQuestionPopup triple; getGetGiftListStruct 0x1f614 x2;
  setPopupType; setNetConnectPointType 0x6b07c + NET_TCPConnect1
  0x6b29c; drawNetProcessPopup 0x1d1c8; drawBasePopup -> salir.
- 12 @0x4285e (RED OMITIDA): drawNetworkSendGift 0x1f1a0; sub-switch
  __gnu_thumb1_case_uqi @0x42868; networkSendGiftTouch 0x1f3dc +
  networkSendGiftKey 0x1f484; drawQuestionPopup triple; drawNet...
  popups 0x3e830/0x27dcc; getSendGiftInvenType 0x1efb0;
  drawItemSelectPopup triple + getItemSelectIndex +
  getMainInvenItemIndex 0x28334 + setSendGiftInvenIndex 0x1efc4 +
  setSendGiftItem 0x1efe4; setPopupType; freeTmpItemInven 0x638dc;
  play 0x58a20; drawBasePopup -> salir.
- 13 @0x4294c (RED OMITIDA): drawNetworkGetGift 0x1f660 +
  networkGetGiftTouch 0x1f910 + networkGetGiftKey 0x20f68;
  drawNetNoticePopup 0x1d524 triple; getGetGiftListStruct;
  drawQuestionPopup triple; sub-switch uqi @0x429bc;
  checkGetGiftItemInven 0x1f620; makeDataPacket 0x20914; setPopupType;
  setPopupInfo; NET_CloseSocket1 0x6b2a0; setNetConnectPointType +
  NET_TCPConnect1; setSelectIndex 0x28d70; setPopupNextStepType;
  drawNetProcessPopup; drawBasePopup -> salir.
- 14/16 @0x42a56 / 0x42c44 (RED OMITIDA): drawNetworkCashShop 0x204ac
  + networkCashShopTouch 0x20684 + networkCashShopKey 0x207b8;
  drawNetNoticePopup triple; drawCashItemPayQuestionPopup 0x1ff3c +
  cashItemPayquestionPopupTouch 0x203b4 + cashItemPayquestionPopupKey
  0x2042c; getCashItemListTempStruct 0x1fa18 + getSelectIndex 0x28d80;
  checkFullInven 0x65074; setPopupInfo; makeDataPacket; setPopupType;
  drawQuestionPopup triple; getPopupNextStepType; NET_CloseSocket1;
  setNetConnectPointType + NET_TCPConnect1; changeInGameMenu;
  freeCashItemListStruct + freePackageItemStruct; setPopupNextStepType;
  drawNetProcessPopup; drawBasePopup -> salir. Caso 16 añade
  handlePutCouponItemToInven 0x1fa28 @0x42ca6.
- 15/17 @0x42bca / 0x42d4a (RED OMITIDA): drawQuestionPopup triple;
  setNetConnectPointType + setPopupType + NET_TCPConnect1;
  setGamePlayStatus(2) + setGameStatusGamePlaying;
  drawNetProcessPopup; drawBasePopup -> salir.
- 18 @0x42db2 (RED OMITIDA): drawQuestionPopup triple;
  handleCashDungeonEntrance 0x22590; NET_CloseSocket1;
  changeInGameMenu; setGamePlayStatus(2) + setGameStatusGamePlaying +
  freeCashDungeonStruct 0x208cc; drawQuestionPopup triple;
  getPopupNextStepType; setPopupType + setNetConnectPointType +
  NET_TCPConnect1; changeInGameMenu; setGamePlayStatus +
  setGameStatusGamePlaying + freeCashDungeonStruct;
  setPopupNextStepType; drawNetProcessPopup; drawBasePopup -> salir.
- 19 @0x42eea (RED OMITIDA): drawNetNoticePopup 0x1d524 triple;
  setGamePlayStatus(2) + setGameStatusGamePlaying;
  startEventPlayTime 0x261a8; putEvent 0x245dc @0x42f32; drawQuestion
  Popup triple; setPopupType + setNetConnectPointType +
  NET_TCPConnect1; freeCashDungeonInfo 0x2626c; drawNetProcessPopup;
  drawBasePopup; freeCashDungeonInfo -> salir.
- 35 @0x42f84: drawPowerDungeonMenu 0x403c4 + powerDungeonMenuTouch
  0x4000c; drawQuestionPopup triple @0x42f9a; saveUseFreePowerDungeon
  0x49fd8 + removeItemFromInven 0x6301c; changeInGameMenu;
  getCashDungeonPlayStruct 0x50d90; saveData + saveList; cOtP x2
  @0x43032/3c; setUnitStatus 0x58df0 + initCashDungeonMonsterCount
  0x25afc; setGamePlayStatus(2) + setGameStatusGamePlaying +
  freeCashDungeonStruct; setUnitStatus + endEvenPlayTime 0x261c8;
  setPopupType; setGamePlayStatus + setGameStatusGamePlaying;
  drawBasePopup; freeCashDungeonInfo -> salir.
- 36 @0x4309e: drawSetDungeonMenu 0x40254 + setDungeonMenuTouch
  0x400e0; drawQuestionPopup triple @0x430b4; saveUseFreePowerDungeon
  + removeItemFromInven; changeInGameMenu; saveData + saveList;
  putEvent 0x245dc @0x43158; getRandom 0x6baf4 @0x43166; sub-switch
  uqi @0x431a0; setGamePlayStatus(2)/setUnitStatus/setPopupType/
  setGamePlayStatus(2)+setGameStatusGamePlaying; drawBasePopup;
  freePigDungeonInfo 0x261dc @0x43274 -> salir.
- 33 @0x4327a (RED OMITIDA): drawCashShop 0x3f05c + cashShopTouch
  0x3f284; drawCashItemPayQuestionPopupIphone 0x3f3f0 +
  cashItemPayquestionPopupIphoneTouch 0x3f7cc; drawQuestionPopup
  triple; changeInGameMenu; setPopupType; drawBasePopup -> salir.
- 34 @0x432d2: drawGemShop("KEY_STR_16") 0x3fc30 (contract_shop §30);
  r4==0 -> gemShopTouch 0x3fe44 (contract_shop §29); r4!=0 ->
  drawBasePopup -> salir.
- 21 @0x432ea: drawShop 0x36928 + handleShopPopup 0x37b5c +
  handleForge 0x41d30 -> salir.
- 22 @0x432f6: handleForge 0x41d30 + drawMiniMap 0x41098 +
  miniMapTouch 0x39bd4 + miniMapKey 0x39c78 -> salir.
- 23 @0x432fe: drawMiniMap 0x41098 + miniMapTouch 0x39bd4 +
  miniMapKey 0x39c78; drawQuestionPopup triple @0x43310;
  portalVisitCheck 0x47a04 @0x43370; setPopupInfo 0x2b334 @0x43384;
  putEvent 0x245dc @0x43394; setPopupInfo @0x433aa; setGamePlayStatus
  (2) + setGameStatusGamePlaying; drawBasePopup -> salir.
- 24 @0x433d4: drawWarpGate 0x407ec + warpGateTouch 0x3abbc +
  warpGateKey 0x3aa68 + drawCancelButton; drawQuestionPopup triple
  @0x433f0; cOtP 0x60d04 x2 @0x43432/4a; setGamePlayStatus(2) +
  setGameStatusGamePlaying + freeTmpImgs 0x6066c @0x4345e;
  drawBasePopup -> salir.
- 27 @0x4346a: drawInGameMenuStash 0x3c0ec; r4!=0 -> drawBasePopup ->
  salir; inGameMenuStashTouch 0x3c808 + inGameMenuStashKey 0x3c3a4
  (cae en bloque 29).
- 29 @0x43482: drawInGameMenuLostMemory 0x3cd6c; drawBasePopup;
  inGameMenuLostMemoryTouch 0x3d1b4 + inGameMenuLostMemoryKey 0x3d09c
  + drawCancelButton -> salir.
- 3/6/8/25/26 -> 0x4349c (salida directa).

### 18.3 Notas

- Las "bl sub_ffxxxx" y `sub_3cxx` que capstone muestra en zonas de
  pool (0x423d4-0x423f8, 0x42764-0x427d4, 0x431d0-0x43210,
  0x434a8-0x434e4) son DATOS (pools de literales de los bloques
  vecinos), no código: verificado por los saltos que las rodean.
- Todas las funciones llamadas están ya trazadas/porteadas en sus
  contratos (forja, shop, mapa, hud, save, items, inventario, eventos)
  o OMITIDAS (RED/CASH, decisión Ansmoun 2026-12-01).
- Cambio deWeaponPopupSelect 0x2c92c: llamada también desde el caso 1
  (ya trazada en contract_items).
- El dispatcher es 1:1 portable: switch(estado) con 38 casos, gate
  getPopupType() r4==0 para el input, y salida común inmediata tras
  cada bloque. Sin lógica nueva fuera de los bloques (verificado de
  0x420b8 a 0x434e4).
