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
| setDrawItemInfoStartY2 | 0x2cba0 | → 0x10eaf0 |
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
  tras el merge de la unidad M2b de ALFA (evita conflicto en el mismo punto
  de inserción; el golden no lo necesita, patrón tests/*_golden.c).
