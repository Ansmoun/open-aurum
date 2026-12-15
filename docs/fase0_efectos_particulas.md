# Fase 0 — Matriz EFECTOS/PARTICULAS (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**EFECTOS/PARTICULAS** (30 funciones, 5 PORTADAS / 25 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <25 nombres>` (25/25 OK),
  contraste 1:1 con `extracted/pdc/*.c`.
- ESTADO DEL PORT (u83/u84, 2026-12-14): portadas 13/25 — familia de
  fundidos + shake en `port/src/screenfx.c/.h` con golden espejo
  `tests/screenfx_test.py` (9 casos, driver `tests/screenfx_golden.c`):
  setScreenEffect, getScreenEffect, updateScreenEffect,
  drawBackScreenEffect, drawFrontScreenEffect (§2 "Accessors y estado
  de pantalla" + §2 "drawBack/FrontScreenEffect"), updateShake;
  accessors y estado en `port/src/effectstate.c/.h` con golden espejo
  `tests/effectstate_test.py` (6 casos, driver
  `tests/effectstate_golden.c`): getEffectTotalFrame,
  get/setMapParticleIndex, get/setWeaponEffectDataIndex,
  resetCutSceneAlphaEffect, skipMakeEffect (§2 "Getters/setters y
  helpers"). Pendientes 12/25 (capas de efectos y carga/liberacion de
  imagenes).

## 1. Resumen (25/25 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| drawBackAllEffect | 0x68ed8 | 0x2c8 | 321 | draw |
| drawBackScreenEffect | 0x679ac | 0x58 | 39 | draw |
| drawFrontAllEffect | 0x68e64 | 0x74 | 56 | draw |
| drawFrontScreenEffect | 0x67a04 | 0x58 | 39 | draw |
| drawTouchEffect | 0x22e6c | 0x58 | 41 | draw/switch |
| freeAllEffectImages | 0x66e84 | 0x38 | 27 | logica |
| freeAllParticleImages | 0x67ce0 | 0x34 | 25 | logica |
| freeEffectImage | 0x66d70 | 0x114 | 127 | logica |
| freeEffectImagesByEffectType | 0x66f60 | 0xd8 | 99 | logica |
| getEffectTotalFrame | 0x66b58 | 0x10 | 8 | pura |
| getMapParticleIndex | 0x23b2c | 0x10 | 8 | getter |
| getScreenEffect | 0x67924 | 0xc | 6 | getter |
| getWeaponEffectDataIndex | 0x66d60 | 0x10 | 8 | getter |
| loadAllEffectImages | 0x66ce8 | 0x68 | 48 | logica |
| loadAllParticleImages | 0x67c7c | 0x64 | 42 | logica |
| loadEffectImage | 0x66be0 | 0x84 | 62 | logica |
| releaseAllEffectObjects | 0x66b80 | 0x4c | 38 | logica |
| releaseAllParticleObjects | 0x67c28 | 0x54 | 42 | logica |
| resetCutSceneAlphaEffect | 0x466a4 | 0x1c | 14 | logica |
| setMapParticleIndex | 0x23b1c | 0x10 | 8 | setter |
| setScreenEffect | 0x67904 | 0x20 | 16 | setter |
| setWeaponEffectDataIndex | 0x66d50 | 0x10 | 8 | setter |
| skipMakeEffect | 0x56a9c | 0x3c | 30 | pura |
| updateScreenEffect | 0x67930 | 0x7c | 62 | logica |
| updateShake | 0x48fa8 | 0x50 | 40 | logica |

## 2. ASM + logica por funcion

### Accessors y estado de pantalla

#### get/setScreenEffect, updateScreenEffect @ELF 0x67924/0x67904/0x67930
- `set(v, tipo, w, h, duracion)`: llena struct de 6 campos
  (`[0]=tipo?, [1](byte)=modo, [2]=w, [3]=nivel, [4]=0xffffffff,
  [5]=duracion`).
- `updateScreenEffect`: resetea 2 globals; si activo `++contador`;
  tipo 1 = fundido de entrada (nivel `-0x33 < n < 0xce` -> `n + 0x32`,
  si no 0/0xff); tipo 2 = fundido de salida (`n > 0x31` ->
  `n - 0x32`); al superar duracion -> `-1` (inactivo). Pasos de 50
  (0x32) sobre nivel 0..255.
- **PORT u83 (2026-12-14, binario manda — correcciones al pdc):** la
  firma real es `set(tipo, modo, color, nivel, duracion)` — S[2] es el
  COLOR del fundido (va a GRP_SetColor en los draws), no "w"; S[4] se
  inicia a -1 con `rsbs`. En tipo 2 el gate superior es `n > 0x131`
  (literal pool @0x679a8) -> 0xff, y `n <= 0x31` -> 0. Los draws
  distinguen la capa por el byte modo (back dibuja con modo == 0,
  front con modo != 0) y W/H salen de la doble deref
  **(GOT 0x791f8)/**(GOT 0x79200). Estado S ancla GOT 0x79db0; las 2
  globals reseteadas por update: GOT 0x79468/0x7946c. Quirk de
  retorno de los draws: `pop {r0,r1,...}` devuelve los r0/r1 de
  entrada (ignorado por callers; el port devuelve void).

#### drawBackScreenEffect / drawFrontScreenEffect @ELF 0x679ac / 0x67a04
(0x58 B, 39 insns — gemelas)
- bl: GRP_Get16bitColor, GRP_SetColor, GRP_SetAlpha, GRP_FillBox,
  GRP_Set16bitColor
- Fundido a negro/claro a pantalla completa segun nivel del struct
  (guarda y restaura color 16bit). Identicas entre si.

#### updateShake @ELF 0x48fa8 (0x50 B, 40 insns)
- bl: ninguno
- Logica (pdc 0x58fa8): maquina de shake: si `contador > 0`:
  `contador--` y apaga flag; si flag activo: decrementa byte de trigger;
  al agotarse -> flag 0 y `contador = 0x1e` (30 frames). Estado de
  temblor de pantalla (el offset real lo aplica el render, ya PORTADO).

### Capas de efectos

#### drawBackAllEffect @ELF 0x68ed8 (0x2c8 B, 321 insns)
- bl: drawBackScreenEffect, drawParticleObject, GL_FillRect
- Logica: capa DETRAS de unidades: efectos de mapa (indice global via
  getMapParticleIndex), particulas traseras y el fundido de pantalla.
#### drawFrontAllEffect @ELF 0x68e64 (0x74 B, 56 insns)
- bl: drawParticleObject · capa DELANTE: solo particulas frontales.
- Ambas consumen el mismo pool (stride 0x660, ver u45).

#### drawTouchEffect @ELF 0x22e6c (0x58 B, 41 insns)
- bl: `__gnu_thumb1_case_uqi` (switch pequeno, casos resueltos por
  helper), GRP_SetAlpha, GRP_DrawImageEX
- Efecto de toque en pantalla: frame por tipo (switch u8) dibujado con
  DrawImageEX (escalado).

### Ciclo de vida de imagenes/objetos

#### loadEffectImage / loadAllEffectImages / loadAllParticleImages
@ELF 0x66be0 / 0x66ce8 / 0x67c7c
- bl: createImage · carga 1 / todas las de efectos / todas las de
  particulas (mismo patron lazy createImage ya visto).

#### freeEffectImage @ELF 0x66d70 (0x114 B, 127 insns)
- bl: getWeaponEffectDataIndex, GL_DestroyTexture
- Logica (pdc 0x76d70): liberacion selectiva: si el efecto esta en uso
  por el arma (getWeaponEffectDataIndex) lo conserva; libera texturas
  del resto. Proteccion del efecto de arma activo.

#### freeEffectImagesByEffectType @ELF 0x66f60 (0xd8 B, 99 insns)
- bl: GL_DestroyTexture · libera por tipo de efecto.

#### freeAllEffectImages / freeAllParticleImages @ELF 0x66e84 / 0x67ce0
- bl: GL_DestroyTexture · liberacion total (patron comun de free*Imgs).

#### releaseAllEffectObjects / releaseAllParticleObjects @ELF 0x66b80 /
0x67c28
- bl: ninguno · reset del pool activo (contadores a 0 / flags libres),
  sin tocar texturas (las liberan las free*).

### Getters/setters y helpers

#### getEffectTotalFrame @ELF 0x66b58 (0x10 B)
- `return tabla_efectos[idx]` (u32 por indice). Pura (golden).

#### get/setMapParticleIndex, get/setWeaponEffectDataIndex @ELF
0x23b2c / 0x23b1c / 0x66d60 / 0x66d50 (0x10 B, 8 insns c/u)
- Getter/setter pares sobre globals u32. Puras (golden directo).

#### skipMakeEffect @ELF 0x56a9c (0x3c B, 30 insns)
- bl: ninguno
- Logica (pdc 0x66a9c): busca el par `(id, ...)` en tabla de short
  (stride 8); retorna true si el efecto de esa unidad ya existe (no
  duplicar). Pura salvo tabla global.

#### resetCutSceneAlphaEffect @ELF 0x466a4 (0x1c B, 14 insns)
- bl: ninguno · reset del alpha de efectos de cutscene (2 globals).

## 3. Quirks y decisiones para el port

1. Fondidos de pantalla: pasos de 50 (0x32) sobre nivel 0..255,
  entrada (tipo 1) vs salida (tipo 2), duracion en campo [5] —
  replicar exacto (efecto visible 1:1).
2. Shake: contador 30 frames + byte trigger; el offset de render ya
  esta en el port.
3. freeEffectImage protege el efecto del arma activo — orden de
  liberacion importa al port.
4. drawTouchEffect/updateAllParticleObject: sub-switches case_uqi
  decodificables con la tecnica de `docs/fase0_handlepressbutton_jt.md`
  al portar.
5. Pool compartido con u45 (stride 0x660): capas back/front por campo
  del slot.
