# Fase 0 — Matriz EFECTOS/PARTICULAS (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema
**EFECTOS/PARTICULAS** (30 funciones, 5 PORTADAS / 25 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 (base) · actualizado 2026-12-15 hasta rev. 28
  (§1-§33) · Autor: BRAVO · Rama `agent/bravo`
- Índice cronológico de unidades U-F0.x: `docs/fase0_INDEX.md`.
- Estado: fase 0 del carril EFECTOS/PARTÍCULAS COMPLETA — 25/25
  FALTANTE verificadas + clúster ampliado trazado (dynsym con nombre,
  slots GOT, consumers census cerrado §27.4, hipótesis §28.4 sin
  bloqueantes). Listo para el documento-maestro del PIPELINE ([C04]).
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

## 4. Profundizado [C04] (2026-12-15, BRAVO) — clúster de objetos de efecto 0x66b58..0x67158

Trazado ASM 1:1 con capstone (Thumb) + literales de pool + anclas GOT
resueltas + censo de callers (escaneo bl/blx de todo .text). El pdc de
Ghidra (`extracted/pdc/*.c`) se usó solo como contraste: donde difiere,
manda el binario (correcciones anotadas).

### 4.1 Mapa completo del clúster (incluye 6 funciones NO listadas en la matriz de 25)

> CIERRE DE CENSO u-BM5.17 (2026-12-16): columna "Estado port"
> actualizada — el clúster completo 0x66b58..0x67d14 está PORTADO
> (effectimg.c, particle.c, effectobj.c, skill.c, drop.c); filas de
> matriz en ia-read/SUBSISTEMAS.md (u-BM5.15).

| ELF | Función | Bytes | En matriz | Estado port |
|---|---|---:|---|---|
| 0x66b58 | getEffectTotalFrame | 0x10 | sí | PORTADA u84 (effectstate.c) |
| 0x66b68 | **freeEffectObjectUsingIndex** | 0x18 | **NO** | PORTADA (skill.c, main.c; fila SUBSISTEMAS u-BM5.15) |
| 0x66b80 | releaseAllEffectObjects | 0x3c | sí | PORTADA (effectimg.c effectimg_init; zone.c) |
| 0x66bcc | **getEffectObjectUsingIndex** | 0x14 | **NO** | PORTADA (skill.c, main.c; fila u-BM5.15) |
| 0x66be0 | loadEffectImage | 0x84 | sí | PORTADA (effectimg.c loader 0x66be0, interno de make) |
| 0x66c64 | **createEffectObject** | 0x84 | **NO** | PORTADA (effectimg.c effectimg_make; fila u-BM5.15) |
| 0x66ce8 | loadAllEffectImages | 0x68 | sí | PORTADA (effectimg.c effectimg_preload_all) |
| 0x66d50 | setWeaponEffectDataIndex | 0x10 | sí | PORTADA u84 |
| 0x66d60 | getWeaponEffectDataIndex | 0x10 | sí | PORTADA u84 |
| 0x66d70 | freeEffectImage | 0x114 | sí | PORTADA (effectimg.c effectimg_release_tipo) |
| 0x66e84 | freeAllEffectImages | 0x38 | sí | PORTADA (effectimg.c effectimg_free_all) |
| 0x66ebc | **loadAttackEffectImages** | 0xa4 | **NO** | PORTADA B-M5.13 (effectimg.c; fila u-BM5.15) |
| 0x66f60 | freeEffectImagesByEffectType | 0xd8 | sí | PORTADA B-M5.13 (effectimg.c; A-V18 rev.2) |
| 0x67038 | **freeAttackEffectImages** | 0x28 | **NO** | PORTADA B-M5.13 (effectimg.c; fila u-BM5.15) |
| 0x67060 | **updateAllEffectObject** | 0xf8 | **NO** | PORTADA B-M5.12 (effectimg.c effectimg_tick_all; fila u-BM5.15) |
| 0x67158..0x676bc | familia laser/beams (drawRedRushBeam, drawYellowFocusBeam, drawLaser, drawLaserEffect, drawBossSkillLaser, drawBossCanonBeam, drawBossMardukBeam) | — | NO (otra fila posible) | TRAZADA 1:1 (§12, contract_combate §1.5-1.11; filas u-BM5.15; sin port propio — draw por drawEffectObject) |
| 0x6776c | drawEffectObject (sin dynsym) | 0x198 | NO | PORTADA (effectobj.c effectobj_draw; golden effectobj_test) |
| 0x67ad0 | **initEffectObject** | 0x80 | **NO** | PORTADA B-M5.12 (effectimg.c; A-V15 rev.2; fila u-BM5.15) |
| 0x67a5c..0x67d14 | familia partícula (initParticleEffectObject, createParticleObject, freeParticleObjectUsingIndex, releaseAllParticleObjects, loadAllParticleImages, freeAllParticleImages, updateAllParticleObject) | — | sí | PORTADA B-M5.2 (particle.c; initParticleEffectObject via hook 0x67a5c en effectimg.c; createParticleObject hook en drop.c) |

### 4.2 Globals resueltas (GOT; ancla 0x79eb4 = `ldr rX,[pc]` + `add rX,pc` con offset con signo)

| GOT | Contenido |
|---|---|
| 0x79d8c | Puntero al pool de objetos de efecto: 32 registros × 0x2c |
| 0x79d90 | Puntero a lista de activos: 32 words. Init (release 0x66b80 / init maestro 0x67ad0) = 0 ×32 (A-V15); al activar un registro su entrada se SOBREESCRIBE con el puntero al registro |
| 0x79d94 | Puntero al contador de activos (s32) |
| 0x79d98 | Puntero al flag byte "lista sucia" (set por updateAllEffectObject al expirar un efecto) |
| 0x79d9c | Puntero a tabla de capas por tipo: `capas[tipo*8 + capa]` (s32) → índice global de imagen; <0 = sin capa. 398 entradas visibles por el rango de texturas |
| 0x79a3c | Puntero al array de texturas: 398 u32 (0 = libre) |
| 0x79448 | Puntero a tabla por arma: `tipos_ataque[arma_idx*0x52 + k]` (41 s16; tipos de efecto del ataque del arma) |
| 0x79458 | Puntero a global u32 que se pone a 0 al liberar texturas de efecto (semántica por confirmar al portear) |
| 0x792f4 | Canary de stack (patrón común) |
| 0x79db0 | Struct de screen-effect (6×u32, 0x18 bytes) — la misma "S" de u83; initEffectObject la memset(0,0x18) |

Registro de objeto de efecto (0x2c bytes): `[0x0]`=tipo (u32, el que
indexa `capas`), `[0x4]`(byte), `[0x5]`(byte) (params 3/4 de
create), `[0x8]`=índice de slot (-1 = libre), `[0xc]`=param_1,
`[0x10]`=param_2, `[0x24]`=contador de frames (init -1),
`[0x28]`=duración (param_6).

String de ruta: `res/img/effect/effect_%d.png` @0x773ea; el `%d` es el
ÍNDICE GLOBAL de capa (`v = capas[tipo*8+i]`), no el tipo ni la capa
(quirk del original; verificado en los 3 load).

### 4.3 Funciones una a una (lógica ASM 1:1 + callers)

#### freeEffectObjectUsingIndex @ELF 0x66b68 (0x18 B) — NO LISTADA
- `registro = pool + idx*0x2c` (GOT 0x79d8c); `registro[0x28] -= 1`;
  `bx lr`. SIN guardas (índice sin validar).
- Callers (2): 0x56d9c, 0x570a4 (zona update de unidades).
- pdc `freeEffectObjectUsingIndex.c` coincide.

#### releaseAllEffectObjects @ELF 0x66b80 (0x3c B)
- Para los 32 registros: `[8] = -1` (rsbs @0x66b94, str @0x66b9e).
  Lista de activos (GOT 0x79d90) reiniciada a 0 ×32 (A-V15:
  `stm r3!,{r5}` @0x66ba0 con r5 = 0 constante @0x66b96 — los
  offsets solo viven en la aritmética `adds r0,r2,r1` @0x66b9a);
  contador = 0; flag byte = 0.
- Caller (1): 0x4b4c6 = dentro de clearAllUiEffects @0x4b4b4
  (PORTADA zone.h) — la liberación de efectos de UI pasa por aquí.

#### getEffectObjectUsingIndex @ELF 0x66bcc (0x14 B) — NO LISTADA
- `return pool + idx*0x2c` (accesor puro). Callers (2): 0x57098,
  0x57cee.

#### loadEffectImage @ELF 0x66be0 (0x84 B)
- Param = puntero a registro. `tipo = registro[0]`.
- Para capa i = 0..7: `v = capas[tipo*8 + i]` (GOT 0x79d9c); si
  `v >= 0` y `texturas[v] == 0` (GOT 0x79a3c):
  `sprintf(buf, "res/img/effect/effect_%d.png", v)` y
  `createImage(&texturas[v], buf)` (bl 0x60280).
- Canary GOT 0x792f4 (check al final, __stack_chk_fail 0x1ad40).
- Caller (1): createEffectObject @0x66cd2.

#### createEffectObject @ELF 0x66c64 (0x84 B) — NO LISTADA
- Firma (pdc + ASM): `(param_1, param_2, param_3(b), param_4(b),
  param_5, param_6)` → devuelve índice de slot o -1.
- Escanea los 32 registros buscando `[8] < 0` (libre); si no hay:
  return -1.
- Marca `[8] = slot` ANTES de las guardas (quirk 1: si el gate
  falla, el slot queda ocupado-fantasma).
- `if (contador >= 0)`: `lista[contador] = &registro`;
  `contador++`. `if (contador <= 0x20)`: llena el registro
  (`[0]=param_5, [4](b)=param_3, [5](b)=param_4, [0xc]=param_1,
  [0x10]=param_2, [0x24]=-1, [0x28]=param_6`) y
  `bl loadEffectImage`. Quirk 2: si `contador > 0x20` devuelve -1
  dejando el registro marcado, en la lista y con contador
  incrementado, pero SIN inicializar y SIN imágenes (registro
  fantasma que updateAllEffectObject contará).
- Callers (13): 0x2307e, 0x258e2 (efectos de touch/evento),
  0x5212c, 0x521b0, 0x52744, 0x52f12, 0x52f94 (combate/skills),
  0x56c32 (cutscene), 0x578ce, 0x57920, 0x57948 (unidades),
  0x5cb2a (otro).

#### loadAllEffectImages @ELF 0x66ce8 (0x68 B)
- Para tipo = 0..397: si `texturas[tipo] == 0`:
  `sprintf(buf, fmt, tipo)` + `createImage(&texturas[tipo], buf)`.
  NOTA: aquí el array destino ES el de texturas (398), el índice va
  directo (sin tabla de capas).
- Callers (0): SIN llamada directa bl — muerta en el binario o
  invocada por puntero. Anotar en el doc maestro: no cablear sin
  evidencia de call-site.

#### freeEffectImage @ELF 0x66d70 (0x114 B)
- Param = puntero a registro. Dos protecciones ANTES de destruir:
  1. `wi = getWeaponEffectDataIndex()`; si `wi >= 0`: para cada tipo
     s16 de `tipos_ataque[wi*0x52 + k]` (k=0..40, stride 2): si
     `tipo == registro[0]` → RETURN sin liberar (el tipo está en uso
     por el arma activa). Confirma el quirk 3 de §3.
  2. Copia las 8 capas del tipo a local; recorre la lista de
     activos: si un registro activo tiene `[8] == registro[8]` → se
     salta a sí mismo (quirk ASM: autoexclusión por slot, el pdc no
     lo modela así); si un registro activo tiene `[0] ==
     registro[0]` (MISMO tipo) → RETURN sin liberar.
  3. Para cada capa del tipo: si la capa coincide con alguna capa de
     un tipo de otro registro ACTIVO → marca -1 (no liberar, compartida).
  4. Destruye (`bl 0x6cc84`, GL_DestroyTexture) las texturas de las
     capas no compartidas y las pone a 0; `*(0x79458) = 0`.
- Caller (1): updateAllEffectObject @0x6708a (la única vía de
  liberación por expiración).

#### freeAllEffectImages @ELF 0x66e84 (0x38 B)
- Para las 398 texturas: si != 0 → GL_DestroyTexture y = 0;
  `*(0x79458) = 0`.
- Caller (1): 0x22c7e (limpieza/boot de la escena de efectos).

#### loadAttackEffectImages @ELF 0x66ebc (0xa4 B) — NO LISTADA
- `wi = getWeaponEffectDataIndex()`; si `wi < 0` return.
- Para cada tipo s16 de `tipos_ataque[wi*0x52 + k]` (stride 2 hasta
  0x52): si `tipo >= 0`: para capa j = 0..7:
  `v = capas[tipo*8+j]`; si `v >= 0` y `texturas[v] == 0`:
  `sprintf(buf, fmt, v)` + `createImage(&texturas[v], buf)`.
- Caller (1): 0x5b41a (justo antes de drawUnitEffect @0x5b464 — la
  carga es perezosa al dibujar la unidad).

#### freeEffectImagesByEffectType @ELF 0x66f60 (0xd8 B)
- Param = tipo. Copia las 8 capas del tipo a local.
- Recorre la lista de activos: si un registro activo tiene
  `[0] == tipo` → RETURN sin liberar (hay un efecto vivo de ese
  tipo). Si no: marca -1 las capas del tipo que coincidan con capas
  de los tipos de los registros activos (compartidas).
- Destruye las capas no marcadas y `*(0x79458) = 0`.
- Caller (1): freeAttackEffectImages @0x67050.

#### freeAttackEffectImages @ELF 0x67038 (0x28 B) — NO LISTADA
- Param = arma idx. Para cada tipo s16 de
  `tipos_ataque[wi*0x52 + k]`: si `>= 0` →
  `freeEffectImagesByEffectType(tipo)`.
- Callers (2): 0x5b3ec, 0x5b404 (misma zona que loadAttackEffectImages).

#### updateAllEffectObject @ELF 0x67060 (0xf8 B) — NO LISTADA
- Recorre la lista de activos (contador): `registro[0x24]++`; si
  `>= registro[0x28]` (duración): `freeEffectImage(registro)`;
  `registro[8] = -1`; flag byte = 1.
- Si flag: ordena/compacta la lista de activos por `[8]` (dos pasadas
  de intercambio — verificación exacta del criterio pendiente al
  portear) y `contador = nº de registros con [8] >= 0`.
- Caller (1): 0x55df0 (loop principal de update).

#### initEffectObject @ELF 0x67ad0 (0x80 B) — NO LISTADA
- Init maestro: texturas[398] = 0; pool 32×0x2c a 0 con `[8] = -1`
  en todos; lista de activos = 0 ×32 (A-V15: `stm r2!,{r6}` @0x67b0e
  con r6 = 0 constante @0x67b04 — los offsets solo viven en la
  aritmética de direcciones `adds r1,r5,r3` @0x67b08); contador = 0;
  flag = 0; memset(screen_effect_S, 0, 0x18)
  (GOT 0x79db0); `bl initParticleEffectObject @0x67a5c`.
- Caller (1): 0x2273a (boot de la escena de juego).

### 4.4 Quirks y decisiones para el port (añadidos a §3)

6. Los 3 load usan `effect_%d.png` con el índice GLOBAL de capa, no
   el tipo: replicar exacto (A/B visual lo arbitrará).
7. createEffectObject marca el slot antes de las guardas: los
   registros fantasma (contador > 0x20) existen en el original y
   updateAllEffectObject los recorre; NO "arreglarlo" en el port.
8. freeEffectImage se autoexcluye por `[8]` (slot) y aborta si otro
   registro activo comparte tipo; freeEffectImagesByEffectType aborta
   si hay un activo de ese tipo. La compartición de capas entre tipos
   activos se respeta capa a capa.
9. loadAllEffectImages, freeAllParticleImages y
   releaseAllParticleObjects: 0 call-sites directos — no cablear sin
   evidencia (posible código muerto del original).
10. La lista de activos empieza conteniendo OFFSETS (0,0x2c,...) y no
    punteros: tras releaseAll/init, una lista "activa" apunta a la
    base del pool + offset; solo createEffectObject la convierte en
    punteros. En el port: mantener la misma dualidad o documentar la
    desviación.
11. updateAllEffectObject expira por `++[0x24] >= [0x28]` con
    `[0x24]` inicializado a -1 (primer frame cuenta 0): exacto.

## 5. Profundizado [C04] (2026-12-15, BRAVO) — familia partícula y capas de dibujo

### 5.1 Globals resueltas de la familia partícula (ancla 0x79eb4)

| GOT | Contenido |
|---|---|
| 0x79db0 | Struct screen-effect S (6×u32, 0x18 B) — memset por initEffectObject |
| 0x79db4 | Tabla de imágenes de partícula: 37 u32 (0x94 B, 0 = libre); la zeroea initParticleEffectObject |
| 0x79db8 | Pool de partículas: 24 registros × 0x660 (memset 0x9900); `[0xc]`(word) = índice de slot (-1 = libre); `+0x18`(byte) = flag "liberado" (set por freeParticleObjectUsingIndex) |
| 0x79dbc | Lista de activos de partícula: 24 words (punteros a registro; zero al init) |
| 0x79dc0 | Contador de partículas activas (s32) |
| 0x79dc4 | Flag byte de partículas |
| 0x79dc8 | Tabla de definiciones de partícula, stride 0x1c (def[0x10] = tipo/campo de bit, def[0x14] = nº de slots) |
| 0x79dd4 | Tabla extra de datos de partícula, stride 0x10 (usada por drawParticleObject) |
| 0x79350 | Byte global (s8) consultado por drawParticleObject (gate == 2) |

Registro de partícula (0x660 B, campos visibles en create/draw):
`[0]`=campo de def, `[4]`=capa (0=back,4/6=camino corto draw),
`[8]`(byte)=visible-front, `[0xc]`(word)=slot idx, `[0x10]`,
`[0x14]`, `[0x19]`(byte)=param_3, `[0x1c]`=def[0x14],
`[0x20]`(byte)=subtipo, `[0x3c]`, `[0x40]`, slots de 0x28 desde
`+0x18` con byte de estado por slot.

String: `res/img/particle/particle_%d.png` @0x77407 (37 imágenes,
índice directo).

### 5.2 Funciones una a una

#### initParticleEffectObject @ELF 0x67a5c (0x74 B)
- Zeroea 0x94 B en 0x79db4 (tabla imágenes); memset(pool, 0, 0x9900);
  para los 24 registros: `[0xc] = -1` y byte `+0x18 = 0`;
  lista activos (0x79dbc) a 0; contador = 0; flag = 0.
- Caller (1): initEffectObject @0x67b2c (siempre tras el init de efectos).

#### createParticleObject @ELF 0x67b50 (0xc0 B)
- Firma: `(r0, r1, r2, param_3_byte_en_stack)`; escanea 24 slots
  (`[0xc] >= 0` = ocupado); sin libre → -1.
- Marca `[0xc] = slot`; `lista[contador] = &registro`; `contador++`;
  gate `contador <= 0x18` (si no, return -1 — mismo patrón fantasma
  que createEffectObject, aquí DESPUÉS de escribir en la lista).
- Rellena desde la tabla de defs (`0x79dc8 + tipo*0x1c`):
  `[0]=def[0x10]`, `[4]=param_1`, `[8](b)=param_2`, `[0x10]=r0`,
  `[0x14]=r1`, `[0x19](b)=param_3`, `[0x1c]=def[0x14]`.
- Slots internos: para i < def[0x14]: byte en `registro + i*0x28 - 8`
  = 1 si `(1 << def[0x10]) & 0x1e80` != 0 (para def[0x10] <= 0xc),
  si no 2.
- Return: registro[0xc] (slot) o -1. Callers (11): 0x25bd2, 0x272a8,
  0x273a6, 0x48ca0, 0x48f92 (updateShake zona), 0x4e254, 0x4ee88,
  0x53d5c, 0x54010, 0x546b0, 0x5b9de.

#### freeParticleObjectUsingIndex @ELF 0x67c10 (0x18 B)
- `registro = pool + idx*0x660` (0x79db8); `byte registro[0x18] = 1`
  (marca; NO libera el slot directamente — lo recoge el update).
  SIN guardas. Callers (5): 0x25b98, 0x4e050 (clearDropItem zona),
  0x4e95e, 0x4eea0, 0x58d12.

#### releaseAllParticleObjects @ELF 0x67c28 (0x54 B)
- Para los 24 registros: `[0xc] = -1` y byte `+0x18 = 0`;
  lista activos a 0 (stm 24 words); contador = 0; flag = 0.
- Callers (0): sin bl directo — posible código muerto (ver §4.4.9).

#### loadAllParticleImages @ELF 0x67c7c (0x64 B)
- Para i = 0..36: si `tabla_img[i] == 0` (0x79db4):
  `sprintf(buf, "res/img/particle/particle_%d.png", i)` +
  `createImage(&tabla_img[i], buf)` (bl 0x60280). Canary 0x792f4.
- Caller (1): 0x60314.

#### freeAllParticleImages @ELF 0x67ce0 (0x34 B)
- Para las 37 imágenes: si != 0 → GL_DestroyTexture (0x6cc84) y 0;
  `*(0x79458) = 0` (misma global que en efectos).
- Callers (0): sin bl directo.

#### updateAllParticleObject @ELF 0x67d14 (0x1060 B — hub)
- Estructura: helpers locales sin nombre 0x68cc0/0x68c94/0x68d68/
  0x68c90; recorre lista activos (0x79dbc / contador 0x79dc0);
  `tipo = registro[0]`; si `tipo > 0x11` → clamp vía 0x68c90;
  switch u16 (`__gnu_thumb1_case_uhi @0x6e9a4`) con 18 casos
  (0x00..0x11) — la jumptable está en el literal pool tras el bl
  (técnica de decodificación: docs/fase0_handlepressbutton_jt.md).
  El cuerpo por caso (0x1060 B) queda para el trazado del port.
- Caller (1): 0x23c3c (mismo loop que drawBackAllEffect @0x23c40 —
  update y draw consecutivos en el frame).

#### drawParticleObject @ELF 0x68d74 (0xf0 B)
- Gates: `registro[4] == 4 || == 6` → camino corto; si no:
  `*(s8*)0x79350 == 2` → salida por 0x68e48; usa `[0x20](b)`,
  `[0x3c]`, `[0x40]` y tablas 0x79db4 (imágenes) / 0x79dd4
  (stride 0x10). Callers (2): 0x68eae (drawFrontAllEffect),
  0x68f26 (drawBackAllEffect).

#### drawFrontAllEffect @ELF 0x68e64 (0x74 B)
- Capa DELANTE. Loop 1 (efectos): para i < contador efectos
  (0x79d94): rec = lista[i] (0x79d90); si `rec[4](b) != 0` y
  `rec[0x24] >= 0` → bl 0x6776c (FUNCIÓN SIN NOMBRE en el hueco de
  beams 0x676bc..0x67904 — probablemente drawEffectObject; añadirla
  al doc maestro). Loop 2 (partículas): para i < contador (0x79dc0):
  rec = lista[i] (0x79dbc); si `rec[8](b) != 0` →
  drawParticleObject(rec).
- Caller (1): 0x23d96.

#### drawBackAllEffect @ELF 0x68ed8 (0x2c8 B)
- Capa DETRÁS (321 insns): fundido de pantalla (drawBackScreenEffect,
  ya PORTADA), efectos de mapa (índice getMapParticleIndex), partículas
  traseras (drawParticleObject @0x68f26) y GL_FillRect. Trazado
  insn-a-insn pendiente para el port (sección grande).
- Caller (1): 0x23c40.

#### drawTouchEffect @ELF 0x22e6c (0x58 B)
- Switch u8 pequeño (helper case_uqi); por tipo: GRP_SetAlpha +
  GRP_DrawImageEX (frame por tipo). Caller (1): 0x22f5e.

### 5.3 Nuevas funciones sin fila detectadas en esta rev.

- 0x6776c (hueco beams 0x676bc..0x67904): draw de objeto de efecto
  llamado por drawFrontAllEffect — sin pdc. **FILA CERRADA u-BM5.15**
  (PORTADA en SUBSISTEMAS.md: effectobj.c effectobj_draw + golden;
  trazado completo en §8 y contract_combate §19.1).
- Helpers de updateAllParticleObject: 0x68cc0, 0x68c94, 0x68d68,
  0x68c90 (sin pdc). RESUELTO en REV [C04] tarde: son etiquetas
  INTERNAS de updateAllParticleObject 0x67d14 (long-branches GCC),
  SIN fila de matriz (ver REV. BRAVO 2026-12-15 en SUBSISTEMAS.md).

## 6. Profundizado [C04] (2026-12-15, BRAVO, rev. 2) — corrección drawBackAllEffect y capas

### 6.1 CORRECCIÓN al binario (manda sobre §1 y sobre el pdc)

- **drawBackAllEffect @ELF 0x68ed8 mide 0x64 B** (push @0x68ed8 ..
  pop @0x68f3c), NO 0x2c8 B / 321 insns como decía §1: Ghidra fundió
  en una sola "función" drawBackAllEffect + las que siguen
  (0x68f50 = helper sin nombre de marco/9-llamadas a 0x6d084,
  etc.). La fila de §1 queda corregida por la presente.
- Lógica real 1:1 (0x64 B):
  1. `bl drawBackScreenEffect @0x679ac` (PORTADA u83).
  2. Loop efectos (lista 0x79d90 / contador 0x79d94): si
     `rec[4](b) == 0` (capa BACK) y `rec[0x24] >= 0` →
     `bl 0x6776c`.
  3. Loop partículas (lista 0x79dbc / contador 0x79dc0): si
     `rec[8](b) == 0` (capa BACK) → `bl drawParticleObject @0x68d74`.
- Con drawFrontAllEffect queda cerrada la partición de capas:
  - efectos: byte `rec[4]` — 0 = back, != 0 = front; gate común
    `rec[0x24] >= 0` (frame counter ya iniciado).
  - partículas: byte `rec[8]` — 0 = back, != 0 = front; sin gate de
    frames en el draw.
- Ambas capas llaman al MISMO draw de objeto de efecto 0x6776c
  (candidato a `drawEffectObject`, 0x198 B): usa `ldrsb rec[5]` con
  bl 0x60d20 (set alpha/tono), quirk de byte: si bit7 → asr y si == 7
  → 0, si no +1 (segunda llamada), y `rec[0x24]` con divisiones
  (__aeabi_idivmod @0x6ea94) contra una ancla GOT distinta
  (0x18eb4, offsets -0x110/-0x12c → 0x18da4/0x18d88) — el clúster de
  efectos usa DOS regiones de GOT (0x79eb4 y 0x18eb4); anotado para
  el port.

### 6.2 drawTouchEffect @ELF 0x22e6c (0x58 B) — completo

- Gates: `*(u32*)*(GOT 0x793d0) == 4` → return (estado global de
  pantalla/touch); `r5 = *(GOT 0x7932c)` (struct touch-effect);
  `r5[0x14] - 1 > 3` → return (switch 4 casos, 1..4).
- Struct imagen: `r4 = *(GOT 0x792bc)`; switch uqi (0x6e990, 4
  casos): img = `r4[0x30]` | `r4[0x34]` | helper `bl 0x69230` con
  `r0 = 0x7d` (caso 3: imagen especial 0x7d) | `r4[0x38]`.
- Llamada final: `r3 = 7; {r1,r2} = r5[0..8]` (x,y);
  `sp[0] = 7; sp[4] = 1; r3 = 4` → `bl 0x69736` (DrawImageEX con
  alpha 7 / capa 1 / modo 4 — mapear a los nombres del port GRP al
  portear).
- Caller (1): 0x22f5e (zona touchevent — mi carril B-EVT).

## 7. Profundizado [C04] (2026-12-15, BRAVO, rev. 3) — jumptable de updateAllParticleObject

- Gate previo al switch: `tipo = registro[0]`; si `tipo > 0x11` →
  helper 0x68c90 (clamp/normaliza) antes del `case_uhi`.
- JT @0x67d5c (lr del bl 0x6e9a4), 18 entradas u16, targets ELF
  verificados (monótonos, sin casos compartidos):

| caso | entry | target | tamaño (hasta el sgte) |
|---|---|---|---|
| 0x00 | 0x0012 | 0x67d80 | 0x10 |
| 0x01 | 0x001a | 0x67d90 | 0x76 |
| 0x02 | 0x0055 | 0x67e06 | 0x118 |
| 0x03 | 0x00e1 | 0x67f1e | 0x102 |
| 0x04 | 0x0162 | 0x68020 | 0x94 |
| 0x05 | 0x01ac | 0x680b4 | 0xd0 |
| 0x06 | 0x0214 | 0x68184 | 0xf8 |
| 0x07 | 0x0290 | 0x6827c | 0xb0 |
| 0x08 | 0x02e8 | 0x6832c | 0x8e |
| 0x09 | 0x032f | 0x683ba | 0xc4 |
| 0x0a | 0x0391 | 0x6847e | 0x126 |
| 0x0b | 0x0424 | 0x685a4 | 0xe6 |
| 0x0c | 0x0497 | 0x6868a | 0x114 |
| 0x0d | 0x0521 | 0x6879e | 0x11a |
| 0x0e | 0x05ae | 0x688b8 | 0x102 |
| 0x0f | 0x062f | 0x689ba | 0xc0 |
| 0x10 | 0x068f | 0x68a7a | 0xf6 |
| 0x11 | 0x070a | 0x68b70 | ~0x150 (hasta helper 0x68cc0) |

- Patrón confirmado en casos 0x00/0x01: gate `registro[5](b) == 2` →
  si no, helper común `bl 0x68a84` (tick por tipo); el caso 0x01
  además inicializa campos del registro desde la tabla de defs y
  aleatorios: `[0x20]=0`, `[0x1c]=rand` (bl 0x6baf4, arg 4),
  `[0x24]=0xff`, `[4]=def[0x10]`, `[8]=def[0x14]` (bl 0x6baf4 con
  0x64 y mezcla de bits 0x80000003 — rand firmado).
- Los 18 cuerpos (física por tipo de partícula: gravedad, velocidad,
  vida) quedan trazados insn-a-insn en la unidad de port; la JT ya es
  decodificable sin ambigüedad.
- Helpers locales del hub: 0x68cc0, 0x68c94, 0x68d68, 0x68c90,
  0x68a84 (tick), rand 0x6baf4.

## 8. Profundizado [C04] (2026-12-15, BRAVO, rev. 4) — 0x6776c = dispatcher drawEffectObject
> **CORRECCIÓN rev.7 (binario-manda)**: la "2ª GOT (ancla 0x18eb4)" de esta
> sección NO existe — ver §11.1: ancla única 0x79eb4; slots reales
> 0x79da4/0x79d88, 0x79468/0x7946c, 0x79a3c.

- **0x6776c (0x198 B) NOMBREADO por evidencia: drawEffectObject**
  (dispatcher de draw del objeto de efecto; sin pdc, sin fila —
  la fila queda solicitada para la matriz).
- Estructura 1:1:
  1. Alpha/tono: `ldrsb rec[5]` → `bl 0x60d20`; quirk de byte: bit7
     → desplazamiento aritmético; si el resultado == 7 → 0, si no +1
     (segunda `bl 0x60d20`). Configura alpha progresivo por frame.
  2. Frame: `frame = rec[0x24]`; `q = frame / X` vía
     `__aeabi_idivmod @0x6ea94` (X de la tabla); índice de frame =
     `(0x50*tipo + 0x14*q + resto)*4` sobre la tabla de frames de
     efecto (ancla GOT 0x18eb4). De la entrada saca w ([0]), h
     ([4]), flip/mode ([8], [0xc], [0x10]: 0/1/2 → alpha 0 o 7).
  3. Posición: tabla de offsets (ancla 0x18eb4, offsets
     -0x110/-0x12c → 0x18da4/0x18d88; stride 0xc*k + 0x20*tipo) +
     `rec[0xc]` + cámara (GOT 0x18468/0x1846c de la 2ª región) →
     `rec[0x14]`/`rec[0x18]` (x,y absolutos en pantalla).
  4. Dispatch por tipo: casos laser/beam → `bl drawRedRushBeam
     @0x67158`, `drawYellowFocusBeam @0x67190`, `drawLaserEffect
     @0x673dc`, `drawBossSkillLaser @0x67568`, `drawBossCanonBeam
     @0x67628`, `drawBossMardukBeam @0x676bc` (¡la familia laser
     cuelga de AQUÍ, no del loop principal!). Resto: helpers
     0x69230/0x69240/0x692a0 (GRP set color/alpha) +
     `bl 0x69736` (DrawImageEX) con `(img, x, y, alpha, 1, 4)`.
- Imágenes de efecto consultadas desde la 2ª región de GOT:
  equivalente del array 0x79a3c en 0x18a3c (offset 0xfffffb88 desde
  0x18eb4) — corregir en el port: DOS arrays de texturas o una
  única global con dos punteros; verificación pendiente al portear
  (hipótesis: 0x18a3c y 0x79a3c apuntan al MISMO array).

## 9. Profundizado [C04] (2026-12-15, BRAVO, rev. 5) — helper tick/init 0x68a84

- **0x68a84** (llamado por los casos del jt, §7): init/refresh de
  campos del registro partícula desde la tabla de defs:
  - gate: `r3 == 3` → vía 0x68b08; si no → 0x68c90 (clamp).
  - rand (`bl 0x6baf4`, arg 4): `[0x20] = 0`;
    `[0x1c] = rand` (rango por tipo: 0x64/0x3c según caso);
    `[0x24] = 0xff`; `[4] = def[0x10]`; `[8] = def[0x14]`.
  - rand FIRMADO con máscara `0x80000003` (`ands` + `bpl`): si
    negativo → `r3 = ((r3-1) | -4) + 1` (resto con signo de C):
    resultado ±0/±1/±2 → escalado `<<3` → posición/velocidad inicial
    `[0xc] = rand + def2[?] * r0` (r0 = rand anterior + 0x14).
  - Segunda tabla de defs detectada: offsets 0xffffff14/0xffffff18
    desde el ancla 0x79eb4 → **0x79dc8 (defs A, stride 0x1c)** y
    **0x79dcc (defs B)** — la def B se indexa con el resultado del
    rand firmado.
- Con esto el patrón de los cuerpos del jt queda: gate byte[5]==2 →
  helper 0x68a84 → escritura de campos desde defs A/B + rand firmado;
  los 18 cuerpos difieren en rangos de rand y campos tocados.

## 10. Profundizado [C04] (2026-12-15, BRAVO, rev. 6) — estructura interna de updateAllParticleObject: CORRECCIÓN binario-manda a §7/§9

Trazado insn-a-insn de 0x67d14..0x68d75 + censo BL por decodificación
directa de la codificación Thumb BL (barrido alineado; el barrido lineal
capstone desde 0x0 desincroniza y da 0 resultados: no usarlo).

### 10.1 Límites reales (dynsym, manda sobre §7/§9)

- **updateAllParticleObject @ELF 0x67d14 (dynsym 0x67d15, bit Thumb),
  size 0x1060 (4192 B), rango 0x67d14..0x68d74** — UNA sola función.
  TODO lo que §7 llamaba "helpers locales del hub" (0x68c90, 0x68c94,
  0x68cc0, 0x68d68) y §9 "helper tick/init 0x68a84" es CÓDIGO INTERNO
  de esta función (etiquetas de control de bucle / colas compartidas),
  NO funciones: 0 llamadas BL externas; los BL que las alcanzan son
  LONG-BRANCHES internos de GCC (lr muerto: lo reescribe el dispatch
  `bl 0x6e9a4` __gnu_thumb1_case_uhi antes de cualquier retorno).
- Las 6 "filas de matriz sugeridas" de [B05] quedan: drawEffectObject
  0x6776c (función sin nombre real, 0x198 B, llena el hueco
  0x6776c..0x67904 — sin símbolo dynsym, verificado) y 0x68f50
  (función sin nombre real, prólogo push propio, en el hueco
  0x68f50..0x691a0; 2 callers cross-función: 0x694cc GRP_DrawBox y
  0x69592 GRP_FillBorderBox — detalle en U-F0.9). Las otras 4
  (0x68cc0/0x68c94/0x68d68/0x68c90) y 0x68a84: NO son funciones → sin
  fila de matriz.
- Corrección a §6.1/U-F0.4: drawBackAllEffect @0x68ed8, size dynsym
  0x78 (0x68ed8..0x68f50) — el "0x64 B real" de §6.1 queda afinado:
  el fin real es 0x68f50 (donde empieza la función sin nombre).

### 10.2 Estructura 1:1 de updateAllParticleObject

1. Cabeza 0x67d14: `push {r4-r7,lr}`; r7 = ancla GOT **0x79eb4**
   (literal @0x6809c = 0x12192 + add r7,pc @0x67d1e); sp[0x1c] =
   *(GOT **0x79dc0**) = puntero al CONTADOR de activos; sp[0x18] = i = 0.
2. Bucle EXTERNO sobre la lista de activos:
   - 0x67d26 `bl 0x68cc0` (long-branch): condición — si i >= *(0x79dc0
     desreferenciado) → fase final (10.4); si no, vuelve 0x67d2a.
   - 0x67d2a..0x67d36: r6 = lista[i] (lista = *(GOT **0x79dbc**),
     32 words); `cmp r6,#0` → si NULL, `bl 0x68d68` = RETURN (epílogo).
   - 0x67d3c: j = 0 (sp[0xc]); `bl 0x68c94` (long-branch): si
     j >= rec[0x1c] (contador interno del registro) → cola del registro
     (10.3); si no `bl 0x67d42` (siguiente sub-registro).
   - 0x67d42: r5 = r6 + 0x20 + j*0x28 (sub-registro de 0x28 B);
     r0 = tipo = *(u32*)r6; si tipo > 0x11 → `bl 0x68c90` = j++
     (saltar sub-registro). Si no: `bl 0x6e9a4` + jt @0x67d5c
     (18 casos u16 → targets de §7, tabla VÁLIDA).
3. Gate compartido de los casos (§9 revisado): **0x68a84 NO es función:
   es la cola del caso 0x10** (target 0x68a7a + 0xa): `ldrb r2,[r5]`
   (byte[0] del SUB-registro); byte==2 → init 0x68a8c; si no,
   (s8)byte==3 → 0x68b08; si no → 0x68c90 (siguiente j). Los casos 0/1
   entran AQUÍ con `bl 0x68a84` (0x67d8a/0x67d9a). El caso 0 tras el
   gate hace `b 0x6802a` = entra en el init del CASO 4 (code sharing:
   mismo init, gate del caso 4 omitido). El caso 1 tiene el init
   inline duplicado (0x67d9e..0x67e04) + `bl 0x68810`.
4. Cola del registro (0x68ca2, tras agotar j): `ldrb r3,[r6,#0x18]`
   (byte de expiración, el que freeParticle marca): si != 0 →
   rec[0xc] = -1 (rsbs; clave de orden = inactivo), byte[0x18] = 0, y
   `strb 1` en *(GOT **0x79dc4**) = FLAG "lista sucia" (GLOBAL NUEVA,
   junto a defs A 0x79dc8); luego i++ (0x68cba) → condición 0x68cc0.
5. Epílogo (0x68d68): `add sp,#0x24; pop {r4-r7,pc}`.

### 10.3 Globals resueltas (ancla 0x79eb4)

| GOT | Contenido | Estado vs §5.1 |
|---|---|---|
| 0x79dbc | *(GOT) = puntero a lista de activos (32 words) | confirmada |
| 0x79dc0 | *(GOT) = puntero al contador de activos (s32) | confirmada |
| 0x79dc4 | *(GOT) = puntero al flag byte "lista de partículas SUCIA" (set 0x68cb8, read+clear 0x68cd0-0x68cdc) | **NUEVA** |
| 0x79dc8/0x79dcc | defs A/B (§9) | inmediatamente contiguas — coherente |

### 10.4 Fase final (0x68cd0..0x68d66): Z-ORDEN por dirty flag

Si el flag 0x79dc4 está a 0 → epílogo directo. Si no:
1. Clear del flag (`strb 0` @0x68cdc).
2. **Burbuja DESCENDENTE por rec[0xc]** sobre lista[0..count) (par
   adyacente con cur[0xc] < next[0xc] → swap @0x68d08/0x68d0a): las
   claves negativas (inactivos) se hunden al final.
3. Recuento: *contador(0x79dc0) = # entradas con rec[0xc] >= 0
   (@0x68d24..0x68d38).
4. **Burbuja ASCENDENTE por rec[0xc]** sobre el prefijo activo
   [0..nuevo_count) (@0x68d42..0x68d66, swap si cur[0xc] > next[0xc]).
   NETO: la lista de activos queda ordenada ASCENDENTE por la clave
   rec[0xc] (z/orden de dibujo) y el contador exacto. El flag evita
   ordenar en cada frame (solo cuando algo expira).

### 10.5 Implicaciones para el port (documento-maestro)

- El port de updateAllParticleObject debe reproducir: doble bucle,
  code-sharing caso0→init-caso4, gate compartido (no función), expiración
  → clave -1 + flag 0x79dc4, y el Z-sort de dos pasadas con reconto.
- 0x6e9a4 = __gnu_thumb1_case_uhi (PLT/runtime): en el port es un
  switch normal; los long-branches internos desaparecen.

## 11. Profundizado [C04] (2026-12-15, BRAVO, rev. 7) — initEffectObject completo, primitivas de marco sin nombre y CORRECCIÓN de la "2ª región GOT" de §8

### 11.1 CORRECCIÓN binario-manda a §8: la "2ª GOT (ancla 0x18eb4)" NO EXISTE

Escaneo global de anclas (ldr rX,[pc,#imm] + add rX,pc) sobre las 1442
funciones de la dynsym: **0 funciones anclan en 0x18eb4** (el ancla
dominante es 0x79eb4, 355 funciones; sigue 0x1062d8/0x791ec...). Además,
0 apariciones de 0x18eb4/0x18a3c/0x18468/0x1846c como literal absoluto en
.text. TODAS las referencias que §8 atribuyó a la "2ª región" resuelven
desde el ancla ÚNICA 0x79eb4 de drawEffectObject:

| §8 decía (ancla 0x18eb4) | Real (ancla 0x79eb4) | Contenido |
|---|---|---|
| 0x18da4 / 0x18d88 (offsets -0x110/-0x12c) | **0x79da4 / 0x79d88** | tablas de frames/offsets de posición |
| 0x18468 / 0x1846c (cámara) | **0x79468 / 0x7946c** (offsets -0xa4c/-0xa48) | cámara x/y |
| 0x18a3c (imágenes) | **0x79a3c** (offset -0x478) | array de texturas 398×u32 |

- Hipótesis de §8 ("0x18a3c y 0x79a3c apuntan al MISMO array") queda
  RESUELTA por retirada: solo existe 0x79a3c; su contenido estático es
  0x1303c4 (reloc R_ARM_RELATIVE #23) = array de 398 u32 (398*4 = 0x638,
  exactamente el tamaño que initEffectObject pone a 0).
- drawEffectObject (0x6776c) tiene UN solo ancla (r6, 0x79eb4,
  literal 0x1272c @0x6777e + add r6,pc @0x67784) — verificado.
- Los 5 slots del ancla única usados por drawEffectObject: 0x79a3c
  (imgs), 0x79468/0x7946c (cámara), 0x79da8/0x79dac (offsets
  0xfffffef4/0xfffffef8), 0x79468/0x7946c.

### 11.2 initEffectObject @0x67ad0 (0x80 B) — resuelto completo (tenía "sin fila")

Master-init del subsistema de efectos; 1 caller: initFunction+0x18a
(0x2273a). Secuencia 1:1:
1. stm-loop: *(0x79a3c) = 0x1303c4 → 0x638 B (398 u32) a 0 (texturas).
2. memset PLT 0x1ad10(*(0x79d8c), 0, 0xb0<<3 = 0x580): pool 32×0x2c.
3. Loop 32 (stride 0x2c): rec[8] = -1 (slot libre).
4. *(0x79d90) desreferenciado: 32 words a 0 (lista de activos).
5. *(0x79d94) = 0 (contador); *(0x79d98) byte = 0 (flag lista sucia).
6. memset PLT(*(0x79db0), 0, 0x18): struct screen-effect (6×u32, la "S"
   de u83).
7. Cola: bl initParticleEffectObject 0x67a5c (que a su vez solo se
   llama desde aquí; 1 caller, verificado por censo BL).

### 11.3 Las 5 funciones sin nombre del hueco 0x68f50..0x691a0 — primitivas de marco GL_FillRect

Límites por prólogo/epílogo push/pop verificados; todas son wrappers
puros de GL_FillRect @0x6d084 (0xf4 B; 42 BL en todo .text):

| ELF | Bytes | GL_FillRect | Papel | Callers (censo BL) |
|---|---|---|---|---|
| 0x68f50 | 0x4c | 4 | marco 4 lados, inset 1px (top/bottom/izq/der) | GRP_DrawBox+0x64 (0x694cc), GRP_FillBorderBox+0xa8 |
| 0x68f9e | 0x36 | 3 | 3 lados (variante abierta) | GRP_FillBox+0x6c (0x693dc), GRP_FillBorderBox+0xbe |
| 0x68fd6 | 0x94 | 9 | doble marco (exterior + interior) | GRP_DrawBox+0x6c (0x694d4), GRP_FillBorderBox+0xd0 |
| 0x6906c | 0x5a | 5 | marco con esquineros | GRP_FillBox+0x7a (0x693ea), GRP_FillBorderBox+0xe6 |
| 0x690c8 | 0xd8 | 12 | marco triple/ornamentado | GRP_DrawBox+0x74 (0x694dc), GRP_FillBorderBox+0xf8 |

- Patrón común: (x, y, w, h) → rects de 1px de grosor con insets 1-3px;
  sin acceso a globals (solo pila); puramente funcionales.
- Los 5 nombres quedan solicitados para la matriz como funciones reales
  (SIN fila hoy); candidatos de nombre por uso: box frame A-E.
- drawEffectObject 0x6776c confirmada por censo: callers
  drawFrontAllEffect+0x26 (0x68e8a) y drawBackAllEffect+0x2a (0x68f02)
  — coherente con §8 (dispatcher).

## 12. Profundizado [C04] (2026-12-15, BRAVO, rev. 8) — familia laser/beam 0x67158..0x6776c trazada 1:1 (7 funciones)

Límites por dynsym (todas CON nombre, todas FALTANTE, sin fila de
matriz — filas solicitadas). Censo BL por decodificación directa.

### 12.1 Tabla de la familia

| ELF | Fn | B | Rol 1:1 | Callers (censo BL) |
|---|---|---:|---|---|
| 0x67158 | drawRedRushBeam | 0x38 | DrawImageEX plano con globals de posición | drawEffectObject (0x67872) |
| 0x67190 | drawYellowFocusBeam | 0xd0 | segmentos verticales por rec[0x24]&3 | drawEffectObject (0x6787a) |
| 0x67260 | drawLaser | 0x17c | línea por tiles + GL_DrawLine final | drawLaserEffect ×13, drawBossSkillLaser ×3 |
| 0x673dc | drawLaserEffect | 0x18c | dispatcher de combos (tipo 0..3+default) | drawEffectObject (0x67884) |
| 0x67568 | drawBossSkillLaser | 0xc0 | 2×drawLaser (haz + núcleo, insets ±0xa/0x7d) | drawEffectObject (0x6788c) |
| 0x67628 | drawBossCanonBeam | 0x94 | segmentos verticales por rec[0x24] (0/1/2) | drawEffectObject (0x67894) |
| 0x676bc | drawBossMardukBeam | 0xb0 | clon de drawYellowFocusBeam (4 casos) | drawEffectObject (0x6789c) |

TODA la familia cuelga del dispatcher drawEffectObject (§8) — sin otros
callers en .text (verificado).

### 12.2 Detalle por función (quirks)

- **drawRedRushBeam(img, flags)**: x = *(*(0x79210)), y = *(*(0x79214))
  — posiciones en globals YA en pantalla (sin cámara). `flags&1` →
  GRP_SetFlipType(3) (0x692a0). GRP_DrawImageEX(img, x, y, α=7, 4, 1)
  (0x69736). Quirk: α siempre 7 (máx), flip solo con bit0.
- **drawYellowFocusBeam(rec, img)**: idx = (s8)rec[5]; x = rec[0xc] +
  (s8)data[idx*2] * 0x3c − camX; y = rec[0x10] + (s8)data[idx*2+1] *
  0x3c − camY; data = &directionResult[18] (0x7d8c0; RESUELTO U-F0.26
  §28.1: 9 pares s8 (dx,dy) = 8 direcciones + centro, escala 0x3c);
  cámara: *(0x79468)/(*(0x7946c)) doble-deref. Switch rec[0x24] (&3,
  via 0x6e990 case-uqi): (0) h=0x60 w=0x52 α=0xff; (1) +6, h=6, w=0x12,
  α=0xff; (2) +0x25, h=0x5a, w=0xca, α=0xff; (3) +0x25, idem α=0x7d;
  (>3) todo 0. GRP_SetAlpha(α) → GRP_DrawImage(img, x, y, 7, 1)
  (0x6964a) → loop: GRP_SetAlpha + GRP_DrawSubImage (0x69618) por
  segmento (y decrece 1 por iter, args de pila 1,0,0,1,1).
- **drawLaser(color, x0, y0, x1, y1, color2, color3)**: GRP_SetColor;
  dx=|x1-x0|, dy=|y1-y0|; step = 1 | signo (subs/asrs/eors = abs);
  si dx>dy: barrido horizontal x0→x1 (paso step): en cada tile,
  **decideRunByRandomRate 0x6bb80** (0x54 B) decide variante:
  true → GRP_DrawSubImageEX (0x69668) w=3 h=0x10 grosor 1 α=7;
  false → GRP_DrawSubImage w=2 h=4 (quirk: variante ALEATORIA por
  tile — parpadeo del láser); si dy>=dx: barrido vertical análogo
  (w=4/h=0x10 α=7 vs w=0xc/h=1). Cierre: GRP_SetAlpha(0x64) (¡deja
  α=100!), GRP_SetColor(color2), GL_DrawLine 0x69368(x0,y0,x1,y1)
  — la línea GL va ENCIMA de los tiles. Quirk: NO restaura α.
- **drawLaserEffect(x, tipo)**: ancla 0x79eb4; r4 = *(0x79200) =
  **SCRHEIGHT** (u32 .bss 0x1ec18c — CORRECCIÓN U-F0.14/ver 12.3; la
  "struct de estado del laser" NO existe: sus accesos [r4+off] leen el
  bloque de variables de pantalla SCRWIDTH/GAMEAREA_*/m_f*); blanco
  0xffffff; r7 = 0xffff0000. Switch tipo (0..3, >3 default; 0x6e990):
  cada caso = 2..4 drawLaser con params FIJOS: longitudes 0x3c/0x32,
  0x1e/0x69, 0xdc, 0x122 (=0x91<<1), 0x10e (=0x87<<1), 0x6e; colores
  desde *(r4)/r4-fields y constantes; [sp+8] = 0xffff0000 (casos 0-3)
  o 0xffffff (default). Sin globals de cámara: coordenadas absolutas.
- **drawBossSkillLaser(rec, ?)**: coords = rec[0xc]/rec[0x10] − cámara
  (0x79468/0x7946c) + rec[0x1c]/rec[0x20]; dos drawLaser: haz exterior
  (inset −0x7d/−0xa en y) y núcleo (+0xa), colores 0xffffff (r4) y
  0xffff (r5).
- **drawBossCanonBeam(rec, img)**: x/y como YellowFocus (cámara
  0x79468/0x7946c); switch rec[0x24] EXACTO (no &3): 0 → y+=0xf,
  h=0x60, w=0x52; 1 ó 2 → y+=6, h=6, w=0x12; otro → 0. Mismo patrón
  DrawImage + loop de segmentos.
- **drawBossMardukBeam(rec, img)**: CLON 1:1 de drawYellowFocusBeam
  (mismos 4 casos por rec[0x24]&3 vía 0x6e990 y params 0x60/0x52,
  6/0x12, 0x5a/0xca α0xff/0x7d; caso >3 → todo 0 en 0x6770e; cámara
  0x79468/0x7946c). Duplicación de código del original — el port puede
  factorizar PERO debe documentarse la duplicación.

### 12.3 Globals/slots usados por la familia (todos verificados por literal+pc)

| Slot | Uso |
|---|---|
| 0x79468 / 0x7946c | cámara x/y (doble-deref: *(ptr)) — usada por 5 de 7 |
| 0x79490 | *(ptr) → **directionResult[18] (.data 0x7d8c0, NOMBRE REAL dynsym; U-F0.14)** — CORRECCIÓN: no es una tabla genérica de pares s8 |
| 0x79210 / 0x79214 | *(ptr) → **CX (0x1ec188) / CY (0x1ec184)** (NOMBRES REALES dynsym; U-F0.14) — centro de pantalla, no "x/y del red-rush" |
| 0x79200 | *(ptr) → **SCRHEIGHT (u32 .bss 0x1ec18c; NOMBRE REAL dynsym; U-F0.14)** — CORRECCIÓN binario-manda: la "struct de estado del laser" de la HIPÓTESIS NO existe; el slot apunta a la variable de pantalla SCRHEIGHT (bloque SCRWIDTH/GAMEAREA_*/m_fRed...) |
| 0x79eb4 | ancla común de la familia (drawLaserEffect; los demás usan literales directos con pc) |

## 13. Profundizado [C04] (2026-12-15, BRAVO, rev. 9) — updateAllEffectObject 0x67060 (0xf8 B) completo

- Caller único (censo BL): **updateGamePlaying+0x6d8** (0x55df0) — se
  ejecuta cada frame del loop de juego.
- Estructura 1:1 (ancla 0x79eb4):
  1. r7 = *(0x79d94) (ptr contador de activos EFECTOS); r5 anchor.
  2. Bucle i en [0, *contador): rec = lista[i] (lista = *(0x79d90));
     NULL → skip; rec[0x24]++ (frames); si rec[0x24] >= rec[0x28]
     (duración): **bl freeEffectImage 0x66d70(rec)**, rec[8] = -1
     (slot libre), y `strb 1` en *(0x79d98) — CONFIRMA §4.2: 0x79d98
     es el flag "lista sucia" de EFECTOS, set al expirar.
  3. Si flag: clear; **mismo Z-sort de dos pasadas que las partículas
     (§10.4) pero con clave rec[8]** (índice de slot): burbuja
     descendente sobre lista[0..count) (swap si cur[8] < next[8]),
     reconto (*contador = # con rec[8] >= 0), burbuja ascendente sobre
     el prefijo activo. NETO: lista ordenada ASCENDENTE por slot.
- Registro de objeto de efecto (coherente con §4.2): [0x24] frames,
  [0x28] duración, [8] slot (-1 = libre).
- Cadena de vida confirmada por censo: loadEffectImage 0x66be0 ←
  createEffectObject+0x6e (único caller); freeEffectImage 0x66d70 ←
  updateAllEffectObject (ÚNICO caller: la liberación de imagen de
  efecto SOLO ocurre por expiración en el update — quirk: si el juego
  nunca llega a expirar el efecto, la imagen queda).

## 14. Profundizado [C04] (2026-12-15, BRAVO, rev. 10) — U-F0.12: familia de gestión de imágenes de efecto 0x66b58..0x67060 + accesores

### 14.0 CORRECCIÓN binario-manda: bug del censo BL (afecta censos de §10–§13)

El censo BL usado hasta hoy resolvía el destino con base `Align(PC,4)`.
En Thumb **BL usa base = insn+4 SIN alinear** (solo BLX alinea): todo
`bl` en dirección ≡2 (mod 4) se registraba 2 bytes desviado y caía
fuera del diccionario de targets. Efecto: censos con callers FALTANTES
(no falsos: los reportados siguen siendo válidos). Censo re-hecho con
base correcta sobre .text (0x1b058..0x718cc). Diferencias materiales:

| Función | Censo viejo | Censo corregido |
|---|---|---|
| drawEffectObject 0x6776c | (dispatcher implícito) | **2 callers: drawFrontAllEffect+0x26 (0x68e8a), drawBackAllEffect+0x2a (0x68f02)** |
| getEffectTotalFrame 0x66b58 | 9 | 17 |
| createEffectObject 0x66c64 | 7 | 13 |
| getEffectObjectUsingIndex 0x66bcc | 1 | 2 (0x57098, 0x57cee) |
| releaseAllEffectObjects 0x66b80 | 0 | 1 (0x4b4c6) |
| setWeaponEffectDataIndex 0x66d50 | 0 | 1 (0x5b416) |
| getWeaponEffectDataIndex 0x66d60 | 0 | 2 (0x66d7a, 0x66eca) |
| loadAttackEffectImages 0x66ebc | 0 | 1 (0x5b41a) |
| freeAllEffectImages 0x66e84 | 0 | 1 (0x22c7e) |
| GL_DestroyTexture 0x6cc84 | 28 | 39 |
| decideRunByRandomRate 0x6bb80 | — | 50 (los bloques 0x665xx son REALES: tail-dup con `rsbs/adcs` → r2=(r==0)+1) |

Los callers clave ya documentados se CONFIRMAN con el censo corregido:
updateAllEffectObject ← updateGamePlaying+0x6d8 (0x55df0) único;
initEffectObject ← initFunction+0x18a (0x2273a) único;
updateAllParticleObject ← 0x23c3c; drawRedRushBeam ← 0x67872 (dentro de
drawEffectObject). §13 (freeEffectImage ← 0x6708a, único) queda
confirmado.

### 14.1 Nombres dynsym recuperados (bit Thumb en st_value)

El lookup de símbolos fallaba porque **st_value lleva el bit Thumb
(impar)** y se indexaba la tabla con la dirección par. Corregido: toda
la familia tiene nombre REAL en .dynsym. Los "sin nombre" de unidades
anteriores se reducen a funciones realmente locales (p.ej.
drawEffectObject 0x6776c no está en dynsym; nombre por contexto).

### 14.2 Tabla de funciones (dynsym = nombre real del binario)

| ELF | fn | bytes | rol 1:1 | callers (censo corregido) |
|---|---|---|---|---|
| 0x66b58 | getEffectTotalFrame | 0x10 | `return (*(0x79d88))[tipo]` — tabla de frames totales por tipo | 17 (juego: 0x2306c, 0x2589e, 0x258d0, 0x51754, 0x5211a, 0x5219c, 0x52732, 0x52efe, 0x52f80, 0x56c10, 0x578ba, 0x578e2, 0x5790c, 0x57934, 0x5cae0, 0x5cb12, 0x5d04a) |
| 0x66b68 | freeEffectObjectUsingIndex | 0x18 | kill forzado: `rec = pool+idx*0x2c; rec[0x24] = rec[0x28]-1` (expira en el próximo update) | 2: 0x56d9c, 0x570a4 |
| 0x66b80 | releaseAllEffectObjects | 0x3c | reset total: rec[8]=-1 ×32, lista 0x79d90 a 0, contador 0x79d94=0, flag byte 0x79d98=0 | 1: 0x4b4c6 |
| 0x66bcc | getEffectObjectUsingIndex | 0x14 | accesor puro: `return pool+idx*0x2c` | 2: 0x57098, 0x57cee |
| 0x66be0 | loadEffectImage | 0x84 | carga las 8 capas del tipo (ver 14.4) | 1: createEffectObject+0x6e (0x66cd2) |
| 0x66c64 | createEffectObject | 0x84 | alta de efecto (ver 14.5) | 13 |
| 0x66ce8 | loadAllEffectImages | 0x6c | carga las 399 texturas (ver 14.6) | **0 BL → sólo JNI** (RESUELTO §31.1: sin ref en .text; export dynsym) |
| 0x66d50 | setWeaponEffectDataIndex | 0x10 | `*(0x79da0) = r0` | 1: 0x5b416 |
| 0x66d60 | getWeaponEffectDataIndex | 0x10 | `return *(0x79da0)` | 2: freeEffectImage+0xa, loadAttackEffectImages+0xe |
| 0x66d70 | freeEffectImage | 0x114 | liberación con refcount (ver 14.7) | 1: updateAllEffectObject+0x2a (0x6708a) |
| 0x66e84 | freeAllEffectImages | 0x38 | GL_DestroyTexture ×399 (ver 14.8) | 1: 0x22c7e |
| 0x66ebc | loadAttackEffectImages | 0xa4 | carga las capas de todos los tipos de la fila de arma (ver 14.9) | 1: 0x5b41a |
| 0x66f60 | freeEffectImagesByEffectType | 0xd8 | freeEffectImage sin pre-chequeo de fila de arma (ver 14.10) | 1: freeAttackEffectImages+0x18 (0x67050) |
| 0x67038 | freeAttackEffectImages | 0x28 | itera la fila de arma llamando freeEffectImagesByEffectType por tipo | 2: 0x5b3ec, 0x5b404 |

Funciones auxiliares referenciadas (dynsym): createImage 0x60280,
GL_DestroyTexture 0x6cc84 (`if(img){blx 0x1ae60(1,img); blx 0x1acec(img)}` —
teardown en dos pasos; **RESUELTO u-BM5.24**: los PLT son
glDeleteTextures (entry 38 → 0x1ae60) y free (entry 7 → 0x1acec) —
`glDeleteTextures(1, &img)` + `free(img)`: borra el objeto GL y libera
el wrapper, sin "release de ref" intermedio).

### 14.3 Slots verificados (literal+pc, ancla 0x79eb4 donde aplica)

| Slot | Uso |
|---|---|
| 0x79d88 | *(ptr) tabla u32 de frames totales por tipo (getEffectTotalFrame) — confirma §8 |
| 0x79d8c / 0x79d90 / 0x79d94 / 0x79d98 | pool 32×0x2c / lista / contador / flag sucia (ya §4.2) |
| 0x79d9c | *(ptr) tabla de capas: 8 s32 por tipo de efecto (≤8, terminada por <0) |
| 0x79da0 | weaponEffectDataIndex (u32; set/get 0x66d50/0x66d60) — NUEVO |
| 0x79448 | *(ptr) attackTable: 41 s16 por fila, stride 0x52, fila = weaponEffectDataIndex — NUEVO |
| 0x79458 | *(ptr) → **g_nFreeMemory (u32 .bss 0x10670c, NOMBRE REAL dynsym; U-F0.14)** — la HIPÓTESIS "flag de texturas" se retira: es la variable global de memoria libre, puesta a 0 por freeAllEffectImages/freeEffectImage/ByEffectType |
| 0x79a3c | *(ptr) array de texturas 399×u32 @0x1303c4 (ya §9) |
| 0x792f4 | canary de stack (loadEffectImage, loadAttackEffectImages, loadAllEffectImages) |
| 0x773ea | string de formato compartida por los 3 load (`sprintf(buf, fmt, índice GLOBAL de capa)`) — quirk del índice global CONFIRMADO |

### 14.4 loadEffectImage(rec) 0x66be0 (0x84)

1. Canary *(0x792f4) → [sp,0x4c]; buf = sp+0xc (0x40); memset buf.
2. Bucle k=0..7 ([sp] como contador): `capa = (*(0x79d9c))[rec[0]*8+k]`
   (indexado s32); si capa < 0 → BREAK (filas < 8 capas).
3. Si *(0x79a3c)[capa] == 0: `sprintf(buf, fmt@0x773ea, capa)` (el %d es
   el índice GLOBAL de capa, no el tipo — quirk) y
   `createImage(textures+capa*4, buf)`.
4. Canary check; `blx 0x1ad40` (__stack_chk_fail) si difiere.

### 14.5 createEffectObject(p1=r0, p2=r1, b4=r2, b5=r3, tipo=[sp+0x20], dur=[sp+0x24]) 0x66c64 (0x84)

Firma 1:1: el TIPO va como 5º argumento (en stack), quirk del ABI
original — `push {r0,r1,r2,...}` salva los registros para reusarlos.
1. pool = *(0x79d8c); busca idx en [0,0x20) con rec[idx][8] < 0; si no
   hay → return -1 (SIN tocar lista/contador).
2. Slot hallado: rec[8]=idx; old = *(0x79d94); si old < 0 → return -1;
   *(0x79d94) = old+1; lista[old] = rec.
3. **Quirk**: `if (old+1 > 0x20) return -1` DESPUÉS de haber escrito
   lista[old] y el contador — el alta queda hecha aunque devuelva -1.
4. Fill: rec[5]=(u8)b5, rec[4]=(u8)b4, rec[0]=tipo, rec[0xc]=p1,
   rec[0x10]=p2, rec[0x24]=-1, rec[0x28]=dur; `bl loadEffectImage(rec)`;
   return rec[8].

### 14.6 loadAllEffectImages() 0x66ce8 (0x6c)

Para i en [0,0x18e] (399 slots): si textures[i]==0 →
`sprintf(buf, fmt@0x773ea, i)` + `createImage(textures+i*4, buf)`.
Sin canary-break: bucle completo siempre. 0 callers BL (ver 14.2).

### 14.7 freeEffectImage(rec) 0x66d70 (0x114)

Semántica 1:1: libera las capas del tipo del efecto SOLO si ninguna
otra entidad viva las comparte.
1. `atk = getWeaponEffectDataIndex()`; si atk >= 0: fila =
   *(0x79448) + atk*0x52; escanea 41 s16: **si fila[j] == rec[0] →
   RETURN** (el tipo también lo usa el efecto de arma actual: no liberar).
2. Copia local (stack, 0x20) de mis 8 capas: tabla
   (*(0x79d9c))[rec[0]*8 .. +8] (siempre 8 entradas, incluidas <0).
3. Refcount sobre la lista viva *(0x79d90)[0..*(0x79d94)):
   - **skip si rec2[8] == rec[8]** — auto-exclusión por IGUALDAD DE Z,
     no por identidad de puntero (quirk: dos efectos con mismo Z se
     saltan mutuamente el chequeo);
   - si rec2[0] == rec[0] → **RETURN** (otro efecto vivo del mismo tipo);
   - si no, para cada capa c >= 0 de rec2 (tabla
     (*(0x79d9c))[rec2[0]*8..], break en c<0): si c == alguna capa L mía
     → L = -1 (marcada compartida).
4. Para cada capa L >= 0 restante: t = textures[*(0x79a3c)][L]; si t != 0
   → `GL_DestroyTexture(t); textures[L] = 0`.
5. *(0x79458) = 0.
NO toca rec[8] ni la lista (eso lo hace updateAllEffectObject tras el
call — coherente con §13).

### 14.8 freeAllEffectImages() 0x66e84 (0x38)

Para i en [0,0x638) step 4 (399 words): si textures[i] != 0 →
`GL_DestroyTexture(textures[i]); textures[i] = 0`. Luego *(0x79458) = 0.

### 14.9 loadAttackEffectImages() 0x66ebc (0xa4)

1. Canary 0x792f4; buf sp+0x14 (0x40).
2. `atk = getWeaponEffectDataIndex()`; si atk < 0 → RETURN (solo canary).
3. fila = *(0x79448) + atk*0x52; para j en [0,41) (s16, ldrsh): t =
   fila[j]; si t < 0 → BREAK; para cada capa c de
   (*(0x79d9c))[t*8..] (break en c<0): si textures[c]==0 →
   `sprintf(buf, fmt@0x773ea, c)` + `createImage(textures+c*4, buf)`.

### 14.10 freeEffectImagesByEffectType(tipo) 0x66f60 (0xd8) y freeAttackEffectImages(tipo) 0x67038 (0x28)

- ByEffectType = 14.7 SIN el paso 1 (pre-chequeo de fila de arma) y con
  el argumento tipo por VALOR (no rec): copia las 8 capas de tipo,
  recorre la lista viva (skip si rec2[0]==tipo → RETURN; marca capas
  compartidas), libera las restantes, *(0x79458)=0. **Sin skip por
  rec[8]** (no hay self: el tipo ya no está en la lista cuando se llama).
- freeAttackEffectImages(atk): para j en [0,41) sobre fila
  *(0x79448)+atk*0x52 (ldrsh, break en <0):
  `freeEffectImagesByEffectType(fila[j])`.

### 14.11 Lectura estructural

- La cadena de vida de imágenes de efecto tiene DOS ganchos de carga
  (por tipo en createEffectObject; por arma en loadAttackEffectImages
  0x5b41a, mismo entorno de calls que setWeaponEffectDataIndex 0x5b416
  y freeAttackEffectImages 0x5b3ec/0x5b404 → cambio de arma = free fila
  anterior + set índice + load nueva fila) y DOS de descarga (por
  expiración en update; por cambio de arma).
- El refcount de freeEffectImage es por LISTA VIVA (no contador por
  textura): la corrección de lo compartido se hace re-escaneando la
  lista en cada free — O(n·tipos) pero fiel al binario.

## 15. Profundizado [C04] (2026-12-15, BRAVO, rev. 10) — U-F0.13: dibujo por capas de efectos y partículas (0x68d74..0x68f04)

### 15.1 Tabla de funciones

| ELF | fn (dynsym) | bytes | rol 1:1 | callers |
|---|---|---|---|---|
| 0x68d74 | drawParticleObject | 0xf0 (dynsym: 240) | dibuja los sub-registros tipo 3 de una partícula | 2: drawFrontAllEffect+0x4a (0x68eae), drawBackAllEffect+0x4e (0x68f26) |
| 0x68e64 | drawFrontAllEffect | 0x74 (dynsym: 116) | pasada FRONTAL: efectos rec[4]!=0 + partículas rec[8]!=0 | 1: 0x23d96 |
| 0x68ed8 | drawBackAllEffect | 0x78 (dynsym: 120) | pasada TRASERA: drawBackScreenEffect + efectos rec[4]==0 + partículas rec[8]==0 | 1: 0x23c40 |
| 0x679ac | drawBackScreenEffect | — | pantalla de fondo (screen-effect *(0x79db0) del §9); TRAZADO (§19.4, gemela de drawFrontScreenEffect) | 1: drawBackAllEffect+0x4 |

### 15.2 drawFrontAllEffect() 0x68e64 y drawBackAllEffect() 0x68ed8 — gemelos con polaridad invertida

1. **Frontal** (0x68e64): count = *(0x79d94), lista = *(0x79d90):
   para i<count: rec = lista[i]; si rec != 0 && (u8)rec[4] != 0 &&
   rec[0x24] >= 0 → `drawEffectObject(rec)`.
   Luego count = *(0x79dc0), lista = *(0x79dbc) (partículas):
   si rec != 0 && (u8)rec[8] != 0 → `drawParticleObject(rec)`.
2. **Trasera** (0x68ed8): primero `bl drawBackScreenEffect 0x679ac`;
   luego los MISMOS dos bucles con polaridad invertida:
   efectos con (u8)rec[4] == 0 (y rec[0x24] >= 0), partículas con
   (u8)rec[8] == 0.
3. **Lectura**: rec[4] (byte) es el flag de CAPA del efecto y el byte
   bajo de rec[8] el de la partícula: 0 = se dibuja en la pasada
   trasera, != 0 en la frontal. Complementarios: los dos draw-all
   cubren el conjunto disjunto y completo. rec[0x24] < 0 = efecto aún
   no inicializado (createEffectObject pone -1) → no se dibuja.
4. Callers 0x23c40 (back) y 0x23d96 (front): la MISMA función del
   render llama 0x23c3c a updateAllParticleObject y 4 bytes después a
   drawBackAllEffect (update+back-layer juntos), y más tarde la frontal.

### 15.3 drawParticleObject(rec) 0x68d74 (0xd6)

1. Gate: `t = rec[4]` (u32); si t == 6 || t == 4 → dibujar SIEMPRE;
   si no: si `(s8)*(0x79350) == 2` → RETURN (gate global de modo).
2. Bucle k < rec[0x1c] (count) sobre sub-registros stride 0x28 desde
   rec+0x20 (layout CONFIRMADO por draw, amplía §10):
   - sub+0x00 u8 tipo: solo se dibuja si (s8)sub[0] == 3;
   - sub+0x04 / sub+0x08: x / y (resta cámara: dx = sub.x -
     *(0x79468), dy = sub.y - *(0x7946c));
   - sub+0x1c: índice i → fila = (*(0x79db4))[i] (m_cParticleEffectImage;
     si 0 → skip); entry = (*(0x79dd4)) + i*0x10 (w=[+0], h=[+4],
     mod=[+8], flagα=[+0xc]);
   - sub+0x20: valor v; `blx 0x6ea94 __aeabi_idivmod(v, mod)` (llamada
     indirecta; censo 0 BL — vía literal) → resto anim;
     w*resto = ancho del frame;
   - flagα: alpha final = (flagα != 0) ? 7 : 0 (quirk: no es el valor
     del flag, es SIEMPRE 7);
   - sub+0x24: arg a GRP_SetAlpha 0x69230; luego
     `GRP_DrawSubImageEX 0x69668` con (fila, dx, dy, w·resto, h, α=7,
     args de stack: fila[+0]=src x?, [sp+4]=w·resto, [sp+0xc]=4,
     [sp+0x10]=α).

### 15.4 Slots nuevos verificados

| Slot | Uso |
|---|---|
| 0x79dbc / 0x79dc0 | lista/count de partículas — NOMBRES REALES (U-F0.14): *(0x79dbc) = m_pstParticle[24 ptrs], *(0x79dc0) = m_nCurrentParticleObjectCount |
| 0x79350 | *(ptr) → **bGraphicOption** (u8 .bss 0x106730, NOMBRE REAL dynsym; U-F0.14); (s8)==2 suprime el draw de partículas de tipo != 4/6 |
| 0x79db4 | *(ptr) → **m_cParticleEffectImage[37 ptrs] (.bss 0x1269ac, NOMBRE REAL dynsym; U-F0.14)** — CORRECCIÓN: versión previa decía 0x793b4 (error de resta del literal) |
| 0x79dd4 | *(ptr) → **m_anParticleImageData[37 × 0x10 = (w,h,mod,flagα)] (.data 0x7f110, NOMBRE REAL dynsym; U-F0.14)** — layout CONFIRMADO con datos estáticos |
| 0x79468 / 0x7946c | cámara — NOMBRES REALES: g_nCameraX (0x131008) / g_nCameraY (0x131004) |

HIPÓTESIS de esta unidad: RESUELTAS — 0x793b4 era error de resta (→ 0x79db4, §16.3) y 0x79dd4 confirmada como m_anParticleImageData (.data 0x7f110, estático)
(probablemente en initEffectObject §11 o en el init de partículas);
drawBackScreenEffect 0x679ac sin trazar (candidato U-F0.14).

## 16. Profundizado [C04] (2026-12-15, BRAVO, rev. 11) — U-F0.14: nombres originales del clúster (dynsym de datos) y resolución de hipótesis

### 16.0 Hallazgo de método: la dynsym tiene 2387 símbolos CON NOMBRE

Tres correcciones de método encadenadas y verificadas contra un caso
conocido (0x66d8a → attackTable):
1. **st_value lleva bit Thumb** (impar): indexar con la dirección par
   fallaba silenciosamente.
2. Los slots 0x79xxx NO están en fichero bajo va: el segmento 2 es
   PT_LOAD va=0x790c4 off=0x780c4 (delta −0x1000); leer con identidad
   daba basura (0xffffffff).
3. El barrido lineal con capstone para en el primer byte
   indescodificable: hay que saltar 2 bytes y continuar.

Con esto, las entradas .got del clúster (818 relocations
R_ARM_RELATIVE en 0x791ec..0x7a000) resuelven a variables .data/.bss
CON NOMBRE ORIGINAL en dynsym. Los datos estáticos (.data) son
directamente volcables; los .bss se llenan en runtime.

### 16.1 Tabla maestra de slots del subsistema EFECTOS/PARTÍCULAS (nombre real = dynsym)

| Slot .got | → variable | tamaño | tipo | lectura |
|---|---|---|---|---|
| 0x79d88 | m_anEffectTotalFrameData @0x7f360 | 820 = 205×u32 | .data | frames totales por tipo de efecto (tipos 0..204; primeros: 3,1,3,3,3,3,3,4,1,3,2,3,...) |
| 0x79d8c | m_stEffectObject @0x130a84 | 1408 = 32×0x2c | .bss | pool de efectos (§4.2) |
| 0x79d90 | m_pstEffect @0x130a04 | 128 = 32 ptrs | .bss | lista de efectos activos |
| 0x79d94 | m_nCurrentEffectCount @0x130a00 | 4 | .bss | contador |
| 0x79d98 | m_bCallSortEffect @0x1309fe | 1 | .bss | flag "re-sort" de efectos (§4.2/§13) |
| 0x79d9c | m_anEffectImageGroupData @0xb5dd4 | 6560 = 205×8×s32 | .data | capas por tipo (≤8, terminada <0) |
| 0x79da0 | m_nWeaponEffectDataIndex @0x1303c0 | 4 | .bss | índice de arma (set/get 0x66d50/0x66d60) |
| 0x79da4 | m_anEffectAnimationData @0x7f694 | 65600 | .data | animación de efectos (§8 "frames/offsets") |
| 0x79da8 | m_anEffectActionSetData @0x8f6d4 | 98400 | .data | action sets |
| 0x79dac | m_anEffectImageSetData @0xa7734 | 59040 | .data | image sets |
| 0x79db0 | m_stScreenEffect @0x1303a8 | 24 | .bss | screen-effect (§9) |
| 0x79db4 | m_cParticleEffectImage @0x1269ac | 148 = 37 ptrs | .bss | imagen por tipo de partícula (drawParticleObject) |
| 0x79db8 | m_stParticleObject @0x126aa8 | 39168 | .bss | pool de partículas (layout: U-F0.15) |
| 0x79dbc | m_pstParticle @0x126a48 | 96 = 24 ptrs | .bss | lista de partículas activas |
| 0x79dc0 | m_nCurrentParticleObjectCount @0x126a44 | 4 | .bss | contador de partículas |
| 0x79dc4 | m_bCallSortParticleEffect @0x126a40 | 1 | .bss | flag "re-sort" de partículas (U-F0.8) |
| 0x79dc8 | g_anParticleData @0x7eee0 | 560 | .data | datos de partículas |
| 0x79dcc | m_anDiagonalDirection @0x7eec0 | 32 | .data | direcciones diagonales |
| 0x79dd0 | m_anFanShapeDirection @0x7eea8 | 24 | .data | direcciones en abanico |
| 0x79dd4 | m_anParticleImageData @0x7f110 | 592 = 37×0x10 | .data | (w,h,mod,flagα) por tipo de partícula — CONFIRMADO estático: (6,6,1,1),(9,9,1,1),(9,9,1,1),(9,9,1,1),(5,5,1,1),(8,8,1,1)... |
| 0x79448 | COMBO_EFFECT_TYPE @0xc2826 | 1230 = 15×41×s16 | .data | fila por arma: tipos de efecto (−1 terminada). 15 filas válidas DENTRO del símbolo (filas 2==7, 3==8, 4==9: armas comparten sets). La fila 0 = {0,2,3,4,6,7,5,8,204,9,8,11,10,12,−1...} |
| 0x79468 / 0x7946c | g_nCameraX @0x131008 / g_nCameraY @0x131004 | 4/4 | .bss | cámara |
| 0x79458 | g_nFreeMemory @0x10670c | 4 | .bss | memoria libre; freeAll/FreeEffect la ponen a 0 |
| 0x79490 | directionResult @0x7d8c0 | 18 (+directionMiniResult[8] @0x7d8d2, explosionVib/heroHitVib/.../revolverVib) | .data | resultado de dirección (beams §12) |
| 0x79200 | SCRHEIGHT @0x1ec18c | 4 | .bss | bloque pantalla: CX, CY, SCRHEIGHT, SCRWIDTH, GAMEAREA_*, REAL_LCD_*, m_eFlipType, m_fRotateValue, m_fScaleValue, m_fRed/Green/Blue/Alpha... |
| 0x79a3c | m_cEffectImage @0x1303c4 | 1592 = 398×u32 | .bss | array de texturas (§9) |
| 0x792f4 | (canary) | — | — | stack protector |

### 16.2 Resolución de hipótesis pendientes

| HIPÓTESIS | Resolución |
|---|---|
| §12: *(0x79200) = "struct de estado del laser" | **RETIRADA**: es SCRHEIGHT (u32 de pantalla). Releer drawLaserEffect (U-F0.15): sus accesos [*(0x79200)+off] leen el bloque de variables de pantalla (SCRWIDTH, GAMEAREA_*, ...) |
| §12: *(0x79490) = "pares s8 por unidad" | **RESUELTA (U-F0.26 §28.1)**: es directionResult[18] s8 = 9 pares (dx,dy) — 8 direcciones + centro (0,0) — escalados por 0x3c; los beams lo indexan por la dirección del rec (idx = (s8)rec[5]) |
| §14: 0x79458 "flag de texturas de efecto" | **RETIRADA**: es g_nFreeMemory |
| §15: tabla de imágenes de partícula | CONFIRMADA con nombre: m_cParticleEffectImage[37] + m_anParticleImageData[37×(w,h,mod,flagα)] |
| createEffectObject/quota 0x20 | coherente con m_pstEffect[32 ptrs] + m_stEffectObject[32×0x2c] |
| loadAllEffectImages 0 callers BL | **CERRADA (u-BM5.23)**: export puro SIN referencias — censo BL/BLX propio (incluye blx-ARM) = 0; 0 word refs crudos a 0x66ce8/0x66ce9 en el ELF; 0 relocations (REL/RELA) con addend/word 0x66ce8 → ni llamada indirecta ni registro JNI. Mismo caso que showHideObject 0x45e29 (u369, verificado por ALFA). Bonus del censo: freeAllEffectImages 1 caller (0x22c7e), loadAllParticleImages 1 caller (0x60314) |

### 16.3 Correcciones aplicadas a secciones previas

- §12.3: filas 0x79200 (SCRHEIGHT) y 0x79490 (directionResult[18])
  reescritas in situ.
- §15.3/§15.4: la tabla de imágenes de partícula es *(0x79db4)
  (m_cParticleEffectImage), NO 0x793b4 — error de resta del literal
  (0xffffff00 = −0x100 → 0x79db4). Corregido in situ.
- §14.3: fila 0x79458 → g_nFreeMemory, corregida in situ.
- §14.2: COMBO_EFFECT_TYPE tiene 15 filas × 41 s16 (1230 B exactos);
  el chequeo de freeEffectImage/loadAttackEffectImages barre 41 s16
  igual que el binario, pero los índices de arma válidos son 0..14.

### 16.4 Consecuencia para el pipeline [C04]

Los nombres originales de funciones y datos están DISPONIBLES para
todo el binario (2387 símbolos): el documento-maestro del pipeline y
los ports 1:1 deben usar los nombres reales (p.ej. m_stEffectObject,
drawFrontAllEffect) y dejar los alias sintéticos solo donde no haya
símbolo (p.ej. drawEffectObject 0x6776c). Los FALTANTES "sin nombre"
de SUBSISTEMAS.md deben re-censarse con el lookup corregido (bit
Thumb) antes de dar una función por anónima.

## 17. Profundizado [C04] (2026-12-15, BRAVO, rev. 12) — U-F0.15: initParticleEffectObject 0x67a5c y layout del pool de partículas

### 17.1 initParticleEffectObject() 0x67a5c (0x74) — completo

Caller único: initEffectObject+0x1cc (0x67b2c), tras el init de efectos
(§11). Insns 1:1 (ancla 0x79eb4):
1. `memset(m_cParticleEffectImage, 0, 0x94)` — 37 ptrs a 0 (148 B).
2. `memset(m_stParticleObject, 0, 0x9900)` — 39168 B.
3. Bucle sobre el pool con stride **0x660**: para cada objeto
   (base+0xc, 24 iteraciones hasta base+0x990c): `obj[0xc] = -1`
   (u32) y `obj[0x18] = 0` (u8).
4. `m_nCurrentParticleObjectCount = 0`; `m_bCallSortParticleEffect = 0`.

### 17.2 Layout del pool m_stParticleObject (39168 B)

- **24 objetos × 0x660 (1632 B)** — coincide EXACTO con m_pstParticle
  [24 ptrs] (96 B) y con el memset 0x9900.
- Cabecera conocida: +0x0c (u32, init −1; papel por confirmar en el
  spawner/update — HIPÓTESIS: id/estado libre), +0x18 (u8, init 0),
  +0x1c (count de sub-registros), sub-registros desde +0x20 con stride
  0x28 (drawParticleObject §15.3: +0x00 tipo, +0x04 x, +0x08 y,
  +0x1c índice imagen, +0x20 valor anim, +0x24 α).
- Capacidad máxima de subs: (0x660−0x20)/0x28 = 39 (con 24 B de cola;
  el count real lo fija el spawner vía g_anParticleData).

### 17.3 g_anParticleData (0x7eee0, 560 B, .data) — config de update por tipo

- 560 = **20 grupos × 7 u32**. Consumida EXCLUSIVAMENTE por
  updateAllParticleObject 0x67d14 (19 lecturas repartidas por los casos
  del dispatcher: 0x67daa, 0x67e26, 0x67f3e, 0x68036, 0x681c4, 0x682a2,
  0x682f2, 0x6834e, 0x683f8, 0x6850c, 0x685c6, 0x68614, 0x686aa,
  0x68712, 0x687bc, 0x688d6, 0x689d8, 0x68a98, 0x68b8e).
- Primeros grupos (u32): {4,5,6,7,1,30,0}, {9,10,11,12,8,5,1},
  {21,22,23,24,8,5,1}, {0,0,0,0,0,14,10}, {4,5,6,7,9,40,1}, ...
- HIPÓTESIS (a verificar contra los casos del dispatcher, U-F0.16): los
  4 primeros u32 son índices en m_anParticleImageData/m_cParticleEffectImage
  (coinciden con el rango 0..36), el 5º un parámetro de modo, el 6º una
  vida/frames y el 7º un flag.

### 17.4 Carga de imágenes de partícula

- m_cParticleEffectImage se rellena en initEffectObject (createImage
  desde 0x67cba, ya §11) — NO hay otra escritura vía .got (censo).
- drawParticleObject la consume por índice del sub-registro (+0x1c).

### 17.5 Slots/campos nuevos verificados

| Slot/campo | Valor |
|---|---|
| stride objeto partícula | 0x660, 24 objetos |
| obj+0x0c | init −1 (u32) |
| obj+0x18 | init 0 (u8) |
| 0x79dc8 | g_anParticleData (20×7 u32, .data) — solo updateAllParticleObject |

## 18. Profundizado [C04] (2026-12-15, BRAVO, rev. 13) — U-F0.16: familia de vida de partículas 0x67b50..0x67d14 (dynsym: createParticleObject, freeParticleObjectUsingIndex, releaseAllParticleObjects, loadAllParticleImages, freeAllParticleImages)

### 18.0 Tabla de funciones (tamaños = dynsym, verificados)

| ELF | fn (dynsym) | bytes | rol 1:1 | callers (censo BL corregido) |
|---|---|---|---|---|
| 0x67b50 | createParticleObject | 192 | alta de partícula (18.2) | 11: 0x25bd2, 0x272a8, 0x273a6, 0x48ca0, 0x48f92, 0x4e254, 0x4ee88, 0x53d5c, 0x54010, 0x546b0, 0x5b9de |
| 0x67c10 | freeParticleObjectUsingIndex | 24 | kill: `m_stParticleObject[idx*0x660][0x18] = 1` (u8) | 5: 0x25b98, 0x4e050, 0x4e95e, 0x4eea0, 0x58d12 |
| 0x67c28 | releaseAllParticleObjects | 84 | reset total (18.3) | 0 BL → sólo JNI (RESUELTO §31.1) |
| 0x67c7c | loadAllParticleImages | 100 | carga las 37 imágenes (18.4) | 1: 0x60314 |
| 0x67ce0 | freeAllParticleImages | 52 | GL_DestroyTexture ×37 + g_nFreeMemory=0 | 0 BL |

NOTA de método: las direcciones de dynsym son ODD (bit Thumb) —
entrada real = sym−1. Desensamblar desde el valor tal cual produce
basura (detectado y corregido en esta unidad).

### 18.1 Layout del objeto de partícula (0x660 B) — campos conocidos

| Campo | Tipo | Init (initParticleEffectObject §17) | Uso |
|---|---|---|---|
| +0x00 | u32 | 0 | create: g_anParticleData[tipo*7+4] (§18.2) |
| +0x04 | u32 | — | create: TIPO (4º arg) |
| +0x08 | u8 | — | create: 3º arg (byte) |
| +0x0c | u32 | −1 | create: índice de slot propio; free/release no lo tocan (kill por +0x18) |
| +0x18 | u8 | 0 | kill=1; release=0; draw gate lee (u8)+0x08?? — no: draw-back/front leen (u8)rec[8] (byte bajo de +0x08, el 3º arg de create) |
| +0x10 | u32 | — | create: 1º arg |
| +0x14 | u32 | — | create: 2º arg |
| +0x19 | u8 | — | create: 5º arg (byte de stack) |
| +0x1c | u32 | — | create: g_anParticleData[tipo*7+5] = Nº de sub-registros |
| +0x20.. | 0x28 × n | 0 | sub-registros (§15.3); "clase" escrita por create (quirk 18.2) |

### 18.2 createParticleObject(a=r0→+0x10, b=r1→+0x14, c=r2→+0x08 u8, tipo=r3→+0x04 y selector, flag=[sp+0x20]→+0x19 u8) 0x67b50 (192)

1. pool = m_stParticleObject; busca idx en [0,0x18) con obj[0xc] < 0;
   no hay → return −1. Hallado: obj[0xc] = idx.
2. old = m_nCurrentParticleObjectCount; old < 0 → return −1;
   m_pstParticle[old] = obj; count = old+1.
   **Quirk (idéntico a createEffectObject §14.5): `if (old+1 > 0x18)
   return −1` DESPUÉS del alta** — quota de 24 partículas, el alta
   queda hecha aunque devuelva −1.
3. fila = g_anParticleData + tipo*0x1c (**CONFIRMA grupos de 7 u32,
   stride 0x1c**); obj[0] = fila[4]; obj[0x1c] = fila[5] (nº subs);
   obj[4] = tipo; obj[8] = (u8)c; obj[0x10] = a; obj[0x14] = b;
   obj[0x19] = (u8)flag.
4. Clase de sub: `clase = (fila[4] <= 0xc && ((1 << fila[4]) & 0x1E80))
   ? 1 : 2` (0x1E80 = bits 7..12).
   **Quirk de desfase (quirk 1:1 del binario): los n=fila[5] bytes de
   clase se escriben en obj−8+k*0x28** — es decir, el byte de clase
   del sub k aterriza en sub[k−1][0] del draw (draw subs = obj+0x20+
   j*0x28) y el PRIMERO cae en obj−8 (última cola de padding del
   objeto ANTERIOR del pool: obj_prev+0x658). Consecuencia: el sub 0
   del draw recibe la clase del create-sub 1, y el create-sub 0 se
   pierde en el padding del vecino. El draw sólo pinta subs con
   (s8)sub[0]==3 (§15.3) — la clase 1/2 NO es la condición de dibujo,
   es otro campo del sub reutilizado; la escritura desfasada es fiel
   al binario y el port DEBE reproducirla o documentar la desviación.
5. return obj[0xc] (idx) — vía ldr [r4,#0xc].

### 18.3 releaseAllParticleObjects() 0x67c28 (84)

Para cada uno de los 24 objetos: obj[0x18] = 0 (u8), obj[0xc] = −1;
m_pstParticle[i] = 0 ×24; m_nCurrentParticleObjectCount = 0;
m_bCallSortParticleEffect = 0. (Espejo exacto de releaseAllEffectObjects
§14.2 con stride 0x660 y kill-byte +0x18.)

### 18.4 loadAllParticleImages() 0x67c7c (100) y freeAllParticleImages() 0x67ce0 (52)

- Load: canary 0x792f4; para i en [0,0x25) (37): si
  m_cParticleEffectImage[i] == 0 → `sprintf(buf,
  "res/img/particle/particle_%d.png" @0x77407, i)` +
  `createImage(m_cParticleEffectImage+i*4, buf)`.
  (La fmt de EFECTOS es otra: "res/img/effect/effect_%d.png" @0x773ea.)
- Free: para i en [0,0x94) step 4 (37 words):
  GL_DestroyTexture(m_cParticleEffectImage[i]); = 0; luego
  g_nFreeMemory = 0.

### 18.5 La familia partícula queda CERRADA 1:1

init (§17) → create (§18.2) → update (§10, dispatcher con
g_anParticleData) → draw (§15) → free (§18). Cadena de vida completa
con nombres reales. Quedan fuera de la unidad: screen-effect
(0x67904..0x67a5c: setScreenEffect 32 B, getScreenEffect 12 B,
updateScreenEffect 124 B, drawBackScreenEffect 88 B,
drawFrontScreenEffect 88 B — candidatos U-F0.17) y drawEffectObject
0x6776c insn-a-insn.

## 19. Profundizado [C04] (2026-12-15, BRAVO, rev. 14) — U-F0.17: familia screen-effect 0x67904..0x67a5c (dynsym: setScreenEffect, getScreenEffect, updateScreenEffect, drawBackScreenEffect, drawFrontScreenEffect)

### 19.1 Tabla de funciones (tamaños = dynsym)

| ELF | fn | bytes | rol 1:1 | callers |
|---|---|---|---|---|
| 0x67904 | setScreenEffect | 32 | alta en m_stScreenEffect | 1: 0x56b2e (createSkillEffect) |
| 0x67924 | getScreenEffect | 12 | `return &m_stScreenEffect` | (accesor) |
| 0x67930 | updateScreenEffect | 124 | anima α y expira (19.3) | 1: 0x22d1a |
| 0x679ac | drawBackScreenEffect | 88 | fill de pantalla TRASERO (19.4) | 1: drawBackAllEffect+0x4 |
| 0x67a04 | drawFrontScreenEffect | 88 | fill de pantalla FRONTAL (19.4) | 1: 0x22f2e |

### 19.2 m_stScreenEffect (24 B, .bss 0x1303a8) — layout completo

| Campo | Set (setScreenEffect) | Uso |
|---|---|---|
| +0x00 modo | r0 | 1 = α sube, 2 = α baja, <0 = inactivo (update pone −1 al expirar) |
| +0x04 tipo | r1 (u8) | 0 = BACK, !=0 = FRONT (gate de los draw) |
| +0x08 color | r2 | arg de GRP_SetColor |
| +0x0c α | r3 | animado por update (±50/frame, cap 0xff/0) |
| +0x10 frame | −1 | contador de frames |
| +0x14 duración | 5º arg | expiry: frame >= duración → modo = −1 |

### 19.3 updateScreenEffect() 0x67930 (124)

1. **g_nCameraX = 0 y g_nCameraY = 0** (slots 0x79468/0x7946c) — el
   screen-effect resetea la cámara (la pantalla completa no sigue scroll).
2. st = m_stScreenEffect; si modo < 0 → return (sin contar frame).
3. frame = st[0x10]+1; dispatch por modo:
   - modo 1: α += 0x32; si α > 0xcd → α = 0xff; si α+0x32 < 0 → α = 0.
   - modo 2: si α > 0x131 → α = 0xff; si α <= 0x31 → α = 0; si no
     α −= 0x32.
4. Si frame >= st[0x14] → modo = −1 (fin).

### 19.4 drawBackScreenEffect() / drawFrontScreenEffect() (88 B cada uno)

Gemelos con gate invertido: BACK dibuja si (u8)tipo == 0, FRONT si != 0;
ambos si modo < 0 → return.
1. `old = GRP_Get16bitColor()` (0x69218).
2. `GRP_SetColor(st[8])`; `GRP_SetAlpha(st[0xc])`.
3. `GRP_FillBox(tipo, tipo, SCRWIDTH, SCRWIDTH, [sp]=tipo, [sp+4]=tipo)`
   (FRONT usa (0,0,...)) — fill de PANTALLA COMPLETA con SCRWIDTH
   (slot 0x791f8 → 0x1ec190); quirk de args: w y h son SCRWIDTH dos
   veces, y los args de stack repiten el tipo.
4. `GRP_Set16bitColor(old)` (restore).

### 19.5 Datos estáticos relacionados (sin trazar aún)

m_anScreenEffectColorSet (20 B), stunEffectAlpha/CY/CX,
SCREEN_EFFECT_ALPHA_DATA/COLOR_DATA/TOTAL_FRAME_DATA/START_FRAME_DATA
(15 B c/u), SCREEN_EFFECT_SKILL_DATA (3 B) — consumidores pendientes
(U-F0.18).

### 19.6 Estado del clúster tras U-F0.17

Cubierto 1:1 con nombres reales: efectos (init/create/update/draw/
free/load), partículas (init/create/update/draw/free/load), screen-effect
(set/get/update/drawBack/drawFront). Pendientes del carril:
drawEffectObject 0x6776c insn-a-insn (dispatcher de tipos, sin nombre
dynsym), familia laser §12 re-verificada con SCRHEIGHT/CX/CY, datos
SCREEN_EFFECT_*, y los inicializadores de .bss del bloque pantalla.

## 20. Profundizado [C04] (2026-12-15, BRAVO, rev. 15) — U-F0.18: drawEffectObject 0x6776c (dispatcher de dibujo por tipo, SIN nombre dynsym) + getMiniDirectionOld 0x60d20

### 20.1 Tabla de funciones (tamaños = dynsym; drawEffectObject sin nombre)

| ELF | fn (dynsym) | bytes | rol 1:1 | callers (censo BL/BLX) |
|---|---|---|---|---|
| 0x6776c | drawEffectObject (SIN NOMBRE; nombre por convención del subsistema) | 0x198 | dispatcher de dibujo por tipo (20.2) | 2: 0x68e8a (drawFrontAllEffect), 0x68f02 (drawBackAllEffect) |
| 0x60d20 | getMiniDirectionOld | 28 (0x1c) | LUT dirección→índice (20.3) | 4: 0x545ac, 0x5c85c, 0x67778 y 0x6779c (ambas dentro de drawEffectObject) |
| 0x67158 | drawRedRushBeam | 56 | tipo 0x62 (§12) | 1: 0x67872 (drawEffectObject) |
| 0x67190 | drawYellowFocusBeam | 208 (0xd0) | tipo 0x8a (§12) | 1: 0x6787a (drawEffectObject) |
| 0x673dc | drawLaserEffect | 396 (0x18c) | tipo 0xb9 (§12) | 1: 0x67884 (drawEffectObject) |
| 0x67568 | drawBossSkillLaser | 192 (0xc0) | tipo 0xba | 1: 0x6788c (drawEffectObject) |
| 0x67628 | drawBossCanonBeam | 148 (0x94) | tipo 0xc5 | 1: 0x67894 (drawEffectObject) |
| 0x676bc | drawBossMardukBeam | 176 (0xb0) | tipo 0xca | 1: 0x6789c (drawEffectObject) |

CORRECCIÓN de mapeo respecto a hipótesis previas: el orden real del
dispatch (por comparación descendente 0xb9/0xc5/0xca/0xba y 0x62/0x8a)
asigna 0xba→drawBossSkillLaser, 0xc5→drawBossCanonBeam,
0xca→drawBossMardukBeam.

### 20.2 drawEffectObject(rec) 0x6776c — flujo insn-a-insn

Literales (pool 0x678e4..0x678fc, ancla r6 = 0x79eb4 vía `ldr r6,[pc]`
+ `add r6,pc`): offsets −0x110→0x79da4, −0x12c→0x79d88, −0x10c→0x79da8,
−0x108→0x79dac, −0xa4c→0x79468, −0xa48→0x7946c, −0x478→0x79a3c,
+0x1272c (ancla).

1. r4 = rec; **r5 = rec[0] = TIPO** (u32).
2. r0 = (s8)rec[5] → `bl getMiniDirectionOld` → r0 = dir.
3. **Quirk de re-llamada**: r3 = (u8)rec[5]; si el byte es IMPAR
   (`lsls r1,r3,#0x1f; bpl` no salta) → se recomputa: si (s8)rec[5]==7
   → arg 0; si no → arg (u8)(rec[5]+1) re-casteado a s8 → `bl
   getMiniDirectionOld` de nuevo (el primer resultado se descarta).
   Si el byte es par, queda el primer dir.
4. gen/frameRest: `blx __aeabi_idivmod(rec[0x24],
   m_anEffectTotalFrameData[tipo])` (totalFrames leído de *(0x79d88),
   array 205×u32 @0x7f360) → **gen = r0 (cociente), frameRest = r1
   (resto)**; rec[0x24] guardado en [sp,0x10] (frame).
5. **X = m_anEffectAnimationData[tipo*0x50 + dir*0x14 + frameRest]**
   (palabras; *(0x79da4); por tipo 0x50 words = 4 bloques de dir
   × 0x14 = 20 words; frameRest indexa el word dentro del bloque).
6. **Entrada de acción** = m_anEffectActionSetData + tipo*480 B +
   X*20 B (*(0x79da8); 480 B/tipo × 205 = 98400 B exacto; entrada de
   20 B): `{+0x00 A, +0x04 B, +0x08 C, +0x0c D, +0x10 mode}`.
   - [sp,0x1c] = B; r7 = D; r0 = C; r2 = mode; [sp,8] = 1.
   - mode == 0 → [sp,0x18] = 0 (y [sp,8] queda 1).
   - mode == 2 → [sp,8] = 0, [sp,0x18] = 7.
   - otro → [sp,8] = 0, [sp,0x18] = 0.
7. **Entrada de imagen** = m_anEffectImageSetData + tipo*288 B +
   A*12 B (*(0x79dac); 288×205 = 59040 B exacto; entrada de 12 B):
   `{+0x00 imgIdx, +0x04 dx, +0x08 dy}`. imgIdx → [sp,0x14].
8. **Posición de pantalla**: rec[0x14] = rec[0xc] + dx − g_nCameraX;
   rec[0x18] = rec[0x10] + dy − g_nCameraY (*(0x79468)/(*(0x7946c),
   doble indirección slot→var).
9. **img = m_cEffectImage[imgIdx]** (*(0x79a3c)); si 0 → return
   (imagen no cargada).
10. **Dispatch por tipo** (r5): 0x62 → drawRedRushBeam(img, dir);
    0x8a → drawYellowFocusBeam(rec); 0xb9 → drawLaserEffect(img,
    frame=rec[0x24]); 0xba → drawBossSkillLaser(rec); 0xc5 →
    drawBossCanonBeam(rec); 0xca → drawBossMardukBeam(rec); todos
    `b` al epílogo.
11. **Default (cualquier otro tipo)**:
    - `GRP_SetAlpha(0xff ^ (C*255/10))` — C = actionSet[+8]; la
      división por 0xa vía `blx __aeabi_idiv` (0x6e9b8); el `eors
      con 0xff` es identidad de 8 bits de `255 − x` (sin quirk real:
      x + (255^x) = 255 siempre que 0 ≤ x ≤ 255).
    - **Quirk de escala**: si D > 10 → `D = 10 − D` (queda NEGATIVO)
      → `GRP_SetScale(D)`. RESUELTO §21 (U-F0.19): GRP_SetScale(v) =
      1.0 − v·0.025f → D>10 AMPLÍA (no espejo).
    - `GRP_SetFlipType(B)` (B = actionSet[+4]).
    - `GRP_DrawImageEX(img, rec[0x14], rec[0x18], 0, [sp]=argA,
      [sp+4]=argB)` — argA = [sp,0x18] (0/7 según mode), argB =
      [sp,8] (0/1 según mode). RESUELTO §21/§22 (U-F0.19/U-F0.20):
      flag = argB != 0; argA = selector de orientación del quad
      (GL_DrawTextureEX, 8 modos; efectos usan 0 y 7).

### 20.3 getMiniDirectionOld(dir) 0x60d20 (28 B)

`r3 = (u8)(dir − 2)`; si r3 <= 4 → `return (s8)LUT[r3]`; si no →
`return 0`. LUT de 5 bytes @0x778f2 (.rodata) = `[0, 0, 1, 2, 2]`.
Mapa: dir 2→0, 3→0, 4→1, 5→2, 6→2, cualquier otro→0. HIPÓTESIS:
colapso de las direcciones del juego (2..6) a 3 índices de animación
de efecto (0/1/2); el nombre dynsym ("mini direction OLD") sugiere
que es la variante antigua del sistema de direcciones.

### 20.4 Tabla de slots (verificada por ancla 0x79eb4)

| Slot | Contenido | Uso en 0x6776c |
|---|---|---|
| 0x79d88 | *(→ m_anEffectTotalFrameData, 205×u32 @0x7f360) | totalFrames[tipo] para idivmod |
| 0x79da4 | *(→ m_anEffectAnimationData) | X = [tipo*0x50w + dir*0x14w + frameRest] |
| 0x79da8 | *(→ m_anEffectActionSetData, 480 B/tipo, entradas 20 B) | A/B/C/D/mode |
| 0x79dac | *(→ m_anEffectImageSetData, 288 B/tipo, entradas 12 B) | imgIdx/dx/dy |
| 0x79a3c | *(→ m_cEffectImage, array de texturas) | img = [imgIdx]; gate != 0 |
| 0x79468 / 0x7946c | g_nCameraX / g_nCameraY | rec[0x14]/rec[0x18] pantalla |

### 20.5 Estado del clúster tras U-F0.18

drawEffectObject CIERRA el eslabón entre draw{Front,Back}AllEffect
(§15) y las 6 funciones especiales de beam/laser (§12): el dispatcher
queda trazado insn-a-insn con las tres tablas de animación cuantificadas
(0x50w/0x14w/frameRest; 480 B/20 B; 288 B/12 B — los tres tamaños
cierran exacto con 205 tipos). [CERRADO después: GRP_DrawImageEX
0x69736 → §21.2/§34; GRP_SetScale → §21.3; argA/argB → §22.2.5
(+CORRECCIÓN §35.4); datos SCREEN_EFFECT_* → §23/§29; inicializadores
.bss pantalla → U-F0.14.] Pendiente del carril: GRP_DrawImageEX
0x69736 y GRP_SetScale 0x69240 (firmas, para resolver las HIPÓTESIS de
argA/argB y escala negativa), datos SCREEN_EFFECT_* (§19.5), y
inicializadores .bss del bloque pantalla.

## 21. Profundizado [C04] (2026-12-15, BRAVO, rev. 16) — U-F0.19: capa de estado de render GRP_/GL_ (resuelve las HIPÓTESIS de §20)

### 21.1 Tabla de funciones (tamaños = dynsym)

| ELF | fn (dynsym) | bytes | rol 1:1 |
|---|---|---|---|
| 0x69230 | GRP_SetAlpha | 8 | → GL_SetAlpha 0x6cda0 (48) |
| 0x69228 | GRP_SetColor | 8 | → GL_SetColor 0x6ce00 (92) |
| 0x69240 | GRP_SetScale | 44 | global int + GL_SetScale(1.0 − v·0.025f) (21.3) |
| 0x692a0 | GRP_SetFlipType | 8 | → GL_SetFlipType 0x6cec8 (16) |
| 0x69218 | GRP_Get16bitColor | 16 | lee u16 @*(0x79de6) |
| 0x69208 | GRP_Set16bitColor | 16 | escribe u16 @*(0x79de6) |
| 0x69736 | GRP_DrawImageEX | 50 (0x32) | gate img==0 + reset; si no → GL_DrawImageEX (21.2) |
| 0x6de50 | GL_DrawImageEX | 64 (0x40) | w/h de la imagen + GL_DrawSubImageEX (21.2) |
| 0x6cc9a | GL_GetImageWidth | 4 | `return img[0x14]` (u32) |
| 0x6cc9e | GL_GetImageHeight | 4 | `return img[0x18]` (u32) |
| 0x6dd00 | GL_DrawSubImageEX | 336 (0x150) | blitter real — SIN trazar aún (candidato U-F0.20) |
| 0x6ce88 | GL_SetScale | 16 | `*(0x79e76) = f32` (store directo) |
| 0x6cec8 | GL_SetFlipType | 16 | `*(0x79e7e) = int` |
| 0x6cda0 | GL_SetAlpha | 48 | clamp + /255.0f (21.4) |

Los helpers float de GRP_SetScale/GL_SetAlpha son libgcc soft-float
verificados por dynsym: __aeabi_i2f 0x6f520, __aeabi_fmul 0x6f5cc,
__aeabi_fadd 0x6f388, __aeabi_fdiv 0x6f764; constante 255.0f =
0x437f0000 @0x6cdc8, −0.025f = 0xcc3dcccd @0x69268, 1.0f = 0x3f800000
(vía movs r,#0xfe + lsls #0x16).

### 21.2 GRP_DrawImageEX(img, x, y, r3, argA, argB) 0x69736 → GL_DrawImageEX 0x6de50

1. Si **img == 0** → `GRP_SetScale(0); GRP_SetAlpha(0xff);
   GRP_SetFlipType(0)` (reset de estado) y return — sin dibujar.
   (Resuelve §20: el gate de img lo repite DrawImageEX aunque
   drawEffectObject ya filtró img==0.)
2. Si no → `GL_DrawImageEX(img, x, y, r3, argA, (u8)(argB != 0))`
   (el flag se computa con `subs r5,r0,#1; sbcs r0,r5` = argB!=0).
   **Resuelve §20: x/y viajan por REGISTRO (r1/r2), no se pierden**;
   el juego de push/str sobre los slots de stack es scratch, no paso
   de x/y por stack.
3. GL_DrawImageEX 0x6de50: `w = GL_GetImageWidth(img)` (+0x14),
   `h = GL_GetImageHeight(img)` (+0x18) →
   `GL_DrawSubImageEX(x, y, w, h, img, 0, 0, r3, argA, flag)`.
   **Resuelve §20: DrawImageEX = atajo "imagen completa" de
   DrawSubImageEX** (mismos argA/flag al final).
4. Firma concluida de drawEffectObject §20: GRP_DrawImageEX(img,
   x_pant, y_pant, 0, argA∈{0,7}, flag∈{0,1}) con (argA,flag) por
   mode de la entrada de acción: mode 0 → (0,1); mode 2 → (7,0);
   otro → (0,0). argA/flag van a GL_DrawSubImageEX — rol exacto
   dentro del blitter: U-F0.20.

### 21.3 GRP_SetScale(v) 0x69240

1. `**(0x79de8) = v` (int, global nueva — HIPÓTESIS: copia entera del
   parámetro para lecturas del juego).
2. `factor = __aeabi_fadd(__aeabi_fmul((float)v, −0.025f), 1.0f)`
   = **1.0 − v/40**.
3. `GL_SetScale(factor)` → `*(0x79e76) = factor` (f32).
   **Resuelve la HIPÓTESIS del espejo (§20): no hay espejo**; v∈[0,10]
   encoge (factor 1.0 → 0.75) y el quirk D>10 → D=10−D (negativo)
   produce factor > 1.0, es decir AMPLÍA la imagen. El quirk sigue
   siendo 1:1 obligatorio, pero su efecto es escala >1.

### 21.4 GL_SetAlpha(a) 0x6cda0

- Si a > 0xff → guarda 1.0f directamente (0x3f800000 vía
  `movs r0,#0xfe; lsls #0x16`).
- Si no: clamp inferior a 0 (truco `mvns/asrs 31/ands`), f =
  __aeabi_i2f(a); f = __aeabi_fdiv(f, 255.0f @0x6cdc8).
- `*(0x79e72) = f` (α normalizada 0.0..1.0, f32).

### 21.5 Globals de estado de render (nuevos, verificados por slot)

| Slot | Contenido | Escritor |
|---|---|---|
| 0x79e72 | α f32 normalizada (0.0..1.0) | GL_SetAlpha |
| 0x79e76 | scale f32 (1.0 − v/40) | GL_SetScale |
| 0x79e7e | flip type int | GL_SetFlipType |
| 0x79de8 | copia int del parámetro de escala | GRP_SetScale |
| 0x79de6 | color 16-bit actual (u16) | GRP_Get/Set16bitColor |

### 21.6 Estado del clúster tras U-F0.19

Las HIPÓTESIS de §20 (argA/argB de DrawImageEX, pérdida de x/y,
escala negativa=espejo) quedan RESUELTAS: x/y por registro, flag =
argB!=0, escala = 1 − v/40 (negativo amplía). La cadena de dibujo
queda: drawEffectObject → GRP_DrawImageEX → GL_DrawImageEX →
GL_DrawSubImageEX (blitter 336 B, sin trazar — candidato U-F0.20).
Struct de imagen: w @+0x14, h @+0x18 (GL_GetImageWidth/Height).

## 22. Profundizado [C04] (2026-12-15, BRAVO, rev. 17) — U-F0.20: GL_DrawSubImageEX 0x6dd00 + GRP_SetAlign 0x6ccaa (blitter, preparación de estado GL)

### 22.1 Tabla de funciones

| ELF | fn (dynsym) | bytes | rol 1:1 |
|---|---|---|---|
| 0x6dd00 | GL_DrawSubImageEX | 336 (0x150) | prepara estado GL y llama GL_DrawTextureEX (22.2) |
| 0x6ccaa | GRP_SetAlign | 62 (0x3e) | alineación de 9 posiciones por switch(align−1) (22.3) |
| 0x6ce98 | GL_GetScale | 16 | `return *(0x1ec1ac)` (m_fScaleValue f32) |
| 0x6cea8 | GL_SetRotate | 16 | `*(0x1ec1a8) = v` (m_fRotateValue — NUEVA var del bloque pantalla) |
| 0x6d288 | GL_DrawTextureEX | 1760 (0x6e0) | submit real a GL — SIN trazar (candidato U-F0.21) |

Los helpers sin nombre 0x1adf4/0x1ae24/0x1ae6c/0x1ae84/0x1ae90/0x1af14/
0x1af20 (ARM, BLX) son glue de GLES identificados por constantes:
GL_TEXTURE_2D = 0xde1, GL_BLEND = 0xbe2, GL_SRC_ALPHA = 0x302,
GL_ONE_MINUS_SRC_ALPHA = 0x303, GL_ONE = 1 → glEnable/glDisable/
glBindTexture/glBlendFunc/glColor4f (HIPÓTESIS de nombre por firma;
constantes verificadas en los pools 0x6de30..0x6de40).

### 22.2 GL_DrawSubImageEX(x, y, w, h, img, a, b, align, argA, flag) 0x6dd00

1. `scale = GL_GetScale()` (f32).
2. `w_s = (int)((float)w * scale)`; `h_s = (int)((float)h * scale)`
   (vía __aeabi_i2f/__aeabi_fmul/__aeabi_f2iz).
3. `GRP_SetAlign(&x, &y, w_s, h_s, align)` — MODIFICA x/y in place.
4. **Conversión de origen**: `y = SCRHEIGHT − h_s − y`
   (SCRHEIGHT = *(0x79200), u32 @0x1ec18c — CONFIRMA el bloque
   pantalla de U-F0.14; el render GL mide y desde abajo).
5. **Blending** (constantes verificadas): si `m_fAlpha > 1.0f`
   (__aeabi_fcmpge 0x6f998 con 1.0f) → `glBlendFunc(GL_ONE,
   GL_ONE_MINUS_SRC_ALPHA)` (quirk: α fuera de rango fuerza blend
   premultiplicado-ish); si no → `glBlendFunc(GL_SRC_ALPHA,
   flag != 0 ? GL_ONE : GL_ONE_MINUS_SRC_ALPHA)`.
   **RESUELVE el flag de drawEffectObject §20/§21: flag != 0 →
   blending ADITIVO (ONE); flag = 0 → blending normal (alpha)**. En el
   dispatcher: mode 0 → aditivo, mode 2 → normal, otro → normal con
   α = 0 (invisible).
   [CORRECCIÓN §35.4 (U-F0.36): la asignación anterior estaba
   INVERTIDA — pools 0x6db94/0x6db98 y 0x6de3c/0x6de40 verificados
   por bytes: flag != 0 → (SRC_ALPHA, GL_ONE) ADITIVO; flag = 0 →
   (SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA) NORMAL. Con eso: mode 0 →
   ADITIVO por flag; mode 2 → ADITIVO por argA=7 (case 7 re-fija
   SRC_ALPHA,ONE); otro → normal invisible por α=0. Ver tabla
   completa §35.4.]
6. `glEnable(GL_TEXTURE_2D); glEnable(GL_BLEND);
   glBindTexture(GL_TEXTURE_2D, img[0])` (textura en img+0x00).
7. `GL_DrawTextureEX((float)x, (float)y, (float)w, (float)h, img,
   (float)a, (float)b, scale, argA)` — args de stack: img, a, b,
   scale, argA (a/b del caller venían a 0; argA ∈ {0,7} del
   dispatcher; rol fino dentro de GL_DrawTextureEX: U-F0.21).
8. **Restore de estado**: `glDisable(GL_BLEND);
   glDisable(GL_TEXTURE_2D)`;
   `glColor4f(m_fRed, m_fGreen, m_fBlue, m_fAlpha)` (re-afirma el
   color vigente); `GL_SetAlpha(0xff); GL_SetRotate(0);
   GL_SetScale(1.0f); GL_SetFlipType(0);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)` — tras cada
   draw el estado vuelve a los defaults (por eso el dispatcher hace
   Set* por objeto antes de cada draw).

### 22.3 GRP_SetAlign(&x, &y, w_s, h_s, align) 0x6ccaa (62 B)

Dispatch por tabla (__gnu_thumb1_case_uqi 0x6e990, tabla de 8 bytes
@0x6ccba = [04,05,0d,09,0a,13,0f,10]) sobre `align−1` (align > 8 →
sin cambio). Restas sobre *x (r4) y *y (r1):

| align | ajuste |
|---|---|
| 1 | x −= w_s/2 |
| 2 | x −= w_s |
| 3 | y −= h_s/2 |
| 4 | x −= w_s/2; y −= h_s/2 |
| 5 | x −= w_s; y −= h_s/2 |
| 6 | y −= h_s |
| 7 | x −= w_s/2; y −= h_s |
| 8 | x −= w_s; y −= h_s |
| 0 / >8 | sin cambio (caso de drawEffectObject: align = 0) |

En la cadena de efectos el align llega a 0 (4º arg de
GRP_DrawImageEX/GL_DrawImageEX = 0) → SetAlign no opera.

### 22.4 Globals del bloque pantalla — RESUELTOS con nombre real

Corrección de método: `add rX, pc` (T2, registro) usa PC = insn+4 SIN
alinear (solo ADR/ldr-literal alinean) — re-calibrados todos los
anclajes de §21 (0x79e72→0x79e74 etc.). El bloque .bss de pantalla
(0x1ec18c.., ya inventariado en U-F0.14) recibe ahora los accesores:

| Var (bloque pantalla) | Dir | Escritor (slot) |
|---|---|---|
| SCRHEIGHT (u32) | 0x1ec18c | (leído por 22.2.4) |
| SCRWIDTH (u32) | 0x1ec190 | (leído por screen-effect §19) |
| m_eFlipType | 0x1ec1a4 | GL_SetFlipType (slot 0x79e80) |
| m_fRotateValue (f32) | 0x1ec1a8 | GL_SetRotate (slot vía 0x6cea8) |
| m_fScaleValue (f32) | 0x1ec1ac | GL_SetScale (slot 0x79e78) |
| m_fBlue (f32) | 0x1ec1b0 | GL_SetColor (slot 0x79e70) |
| m_fGreen (f32) | 0x1ec1b4 | GL_SetColor (slot 0x79e6c) |
| m_fRed (f32) | 0x1ec1b8 | GL_SetColor (slot 0x79e68) |
| m_fAlpha (f32) | 0x1ec1bc | GL_SetAlpha (slot 0x79e74) |

GL_SetColor(c): R = ((c>>16)&0xff)/255.0f, G = ((c>>8)&0xff)/255.0f,
B = (c&0xff)/255.0f (u32 0xRRGGBB; α NO se toca). La copia int de
GRP_SetScale va a *(slot 0x79de8) → var @0x1d6414 (.data, nombre
pendiente). El u16 de GRP_Get/Set16bitColor = *(slot 0x79de4), var
pendiente de nombrar.

### 22.5 Estado del clúster tras U-F0.20

Cadena de dibujo completa y verificada insn-a-insn:
drawEffectObject (§20) → GRP_DrawImageEX (§21) → GL_DrawImageEX →
GL_DrawSubImageEX (§22) → GL_DrawTextureEX 0x6d288 (1760 B, único
eslabón sin trazar — candidato U-F0.21). Las tres HIPÓTESIS de §20/§21
quedan resueltas (x/y por registro; flag = blending aditivo vs normal;
escala = 1 − v/40). Bloque pantalla con accesores nombrados (§22.4).

## 23. Profundizado [C04] (2026-12-15, BRAVO, rev. 18) — U-F0.21: datos SCREEN_EFFECT_* y consumidores (cierra §19.5)

### 23.1 Volcados 1:1 (.rodata; tamaños = dynsym)

| Dato | Dir | B | Bytes |
|---|---|---|---|
| m_anScreenEffectColorSet | 0x7d864 (.data) | 20 | ff ff ff 00 00 · 00 00 00 00 00 · 00 ff 00 00 ff · 00 00 ff 00 00 |
| SCREEN_EFFECT_ALPHA_DATA | 0xd915a | 30 | ff 00 ff ff ff ff ff ff ff ff ff 00 ff 00 ff 00 ff 00 ff 00 ff 00 ff 00 ff ff ff ff ff ff |
| SCREEN_EFFECT_TOTAL_FRAME_DATA | 0xd9187 | 15 | 01 ff ff ff ff 01 01 03 01 01 01 01 ff ff ff |
| SCREEN_EFFECT_COLOR_DATA | 0xd9178 | 15 | 00 ff ff ff ff 00 00 01 02 00 00 00 ff ff ff |
| SCREEN_EFFECT_START_FRAME_DATA | 0xd9196 | 15 | 04 ff ff ff ff 06 0b 0c 0f 10 07 0e ff ff ff |
| SCREEN_EFFECT_SKILL_DATA | 0xd91a5 | 3 | 07 08 0f |
| stunEffectAlpha (u32×12) | 0x7d878 | 48 | 0x32,0x7d,0x32,0xff,0x7d,0xff,0xff,0x7d,0xff,0xff,0x7d,0x7d |
| stunEffectCY (s8×12) | 0x7d8a8 | 12 | 00 f6 fc 05 f6 01 05 fa 04 03 f8 f8 |
| stunEffectCX (s8×12) | 0x7d8b4 | 12 | f3 fd 0d 03 04 0c fc f5 08 f7 f8 09 |
| directionResult (s8×18) | 0x7d8c0 | 18 | 00 01 ff 01 ff 00 ff ff 00 ff 01 ff 01 00 01 01 00 00 |
| SKILL_EFFECT_FRAME_DATA | 0xdc634 | 2520 | (matriz grande, sin volcar) |

Slots GOT: ColorSet 0x79bdc, START 0x79bd8, SKILL 0x79bd4, COLOR
0x79be0, ALPHA 0x79be4, TOTAL_FRAME 0x79be8, SKILL_EFFECT_FRAME
0x79bec; stunEffectAlpha/CX/CY 0x79c60/0x79c64/0x79c68;
directionResult 0x79490.

### 23.2 Consumidores (censo de slots, método U-F0.20 con salto de 2 B)

- **createSkillScreenEffect 0x56ad9 (132 B) = ÚNICO consumidor** de
  m_anScreenEffectColorSet + las 4 tablas SCREEN_EFFECT_* +
  SKILL_EFFECT_FRAME_DATA (accesos 0x56ae6/0x56b08/0x56b0c/0x56b1e/
  0x56b24; ancla 0x79eb4). CORRECCIÓN U-F0.27 (§29): "único" sólo vale
  para las 6 primeras tablas; SKILL_EFFECT_FRAME_DATA tiene un 2º
  consumidor (createSkillEffect 0x56b5c, censo de literales §29).
- **drawUnitEffect 0x5b464** consume stunEffectAlpha/CX/CY (accesos
  0x5b5f0/0x5b60c/0x5b616) — trazado estructuralmente en §27 (U-F0.25):
  es el ÚNICO consumidor de las 3 tablas stun.
- **directionResult**: 24 accesos distribuidos (0x25a3e..0x5ce54) —
  tabla de dirección compartida por todo el juego (ya anotada §12);
  no es exclusiva del carril.

### 23.3 createSkillScreenEffect(a0, tag1=r1, ...) 0x56ad9 — flujo

1. r7 = a0[+4] (tag de skill); r6 = START_FRAME_DATA; r0c = ColorSet.
2. Bucle exterior i ∈ [0,3): si (s8)START_FRAME_DATA[i] != r7 →
   siguiente; si no, bucle interior j ∈ [0,5): c = (s8)ColorSet[i*5+j];
   si c < 0 → aborta bloque; si c == tag1 → MATCH.
3. idx = i*5 + j. Configuración:
   - α_cfg = (s8)ALPHA_DATA[idx];
   - color = COLOR_DATA[α_cfg*4] (u32 word — formato 0xRRGGBB de
     GL_SetColor §22.4);
   - objetivo = (s16)TOTAL_FRAME_DATA[idx] → va al campo +0x0c
     (el "α" que updateScreenEffect anima);
   - duración = (s8)SKILL_EFFECT_FRAME_DATA[idx] → campo +0x14.
4. `setScreenEffect(modo=0, tipo=0, color, objetivo, duración)`.
   **Quirk/hipótesis**: modo = 0 no está en el dispatch de
   updateScreenEffect (§19.3 solo anima 1/2) → el efecto queda
   ESTÁTICO (α = objetivo sin animar) y expira por duración; tipo 0 =
   capa BACK. HIPÓTESIS: TOTAL_FRAME_DATA contiene α objetivo (no
   frames) pese a su nombre; verificar con casos reales del juego.
5. Sin match → no hace nada (efecto no creado).

HIPÓTESIS abiertas: SCREEN_EFFECT_SKILL_DATA (3 B: 07 08 0f) no tiene
consumidor por slot en este barrido — posible tabla muerta o consumida
por índice desde SKILL_EFFECT_FRAME_DATA (matriz 2520 B, sin trazar).

### 23.4 Nombres resueltos de paso

- *(0x79bec) = **SKILL_EFFECT_FRAME_DATA** @0xdc634 (2520 B).
- GRP_SetScale: la copia int del parámetro = **m_nScaleValue**
  @0x1d6414 (.data, 4 B, nombre dynsym real).
- GRP_Get/Set16bitColor: el u16 = var @**0x1d641e** (.data).
- Relacionados de pantalla (fuera del carril, anotados):
  GL_CopyScreen 0x6de91 (400 B), initScreenSize 0x1b1f5 (252 B),
  m_anScreenRBColorTable 0x13540c (4096 B), m_anScreenGColorTable
  0x13140c (16384 B), m_eScreenViewType 0x1d6430, g_cScreenBuffer
  0x1d64a4.

### 23.5 Estado del clúster tras U-F0.21

§19.5 CERRADO: los datos SCREEN_EFFECT_* tienen volcado 1:1 y su único
consumidor trazado. Quedan del carril: GL_DrawTextureEX 0x6d288
(1760 B, U-F0.22), drawUnitEffect 0x5b464 (consumidor stun, opcional),
y censo de FALTANTES "sin nombre" con el lookup dynsym corregido.

## 24. Profundizado [C04] (2026-12-15, BRAVO, rev. 19) — U-F0.22: GL_DrawTextureEX 0x6d288 (submit GPU; traza estructural)

### 24.1 Identidad y firma (tamaño dynsym 1760 B, 523 insns Thumb)

GL_DrawTextureEX(x_f, y_f, w_f, h_f, img=[sp+0xa8], a=[sp+0xac],
b=[sp+0xb0], scale=[sp+0xb4], argA=[sp+0xb8]) — llamada desde
GL_DrawSubImageEX §22.2.7 con a=b=0, scale = m_fScaleValue,
argA ∈ {0,7} del dispatcher de efectos.

### 24.2 Flujo estructural (no insn-a-insn; 1:1 en los puntos trazados)

1. `flip = GL_GetFlipType()` (0x6ced8 → m_eFlipType @0x1ec1a4,
   guardado [sp,0x14]). [CORRECCIÓN rev.19.1: antes decía GetRotate;
   0x6ced8 = GL_GetFlipType, binario manda]
2. **Cálculo de UVs**: usa img[+4] y img[+8] (dimensiones de la
   textura; NOTA: el struct pasado aquí expone w/h en +4/+8, mientras
   GL_GetImageWidth/Height del §21 leen +0x14/+0x18 del struct imagen —
   dos vistas del mismo recurso o structs hermanos; HIPÓTESIS a
   cerrar con createImage 0x60280) con __aeabi_ui2f/__aeabi_fdiv/
   __aeabi_fadd → normaliza a/img[4], b/img[8] y sus complementarios.
   a y b = offsets de sub-ventana UV (en el camino de efectos llegan a
   0 → imagen completa).
3. **Construcción del quad**: 4 vértices en sp+0x70 (posiciones,
   con x/w/y/h y el truco de signo 0x80000000) y UVs en sp+0x50;
   sub-quad UV (a, b, a+w, b+h) escalado.
4. **Switch por argA** (__gnu_thumb1_case_uhi
   0x6e9a4; tabla de 8 halfwords @0x6d36c):
   - **CORRECCIÓN U-F0.31 (§33.3): argA = MODO DE MEZCLA/TEXTURE-ENV,
     NO orientación del quad** (el quad es único, centrado, y el flip
     lo aplica el switch 5). Targets correctos (ret + off·2):
     0→0x6d758 (blanco×m_fAlpha), 1/4/5→0x6d69e (color global m_f*),
     2→0x6d37c y 3→0x6d45a (cadenas COMBINE multi-textura),
     6/7→0x6d750 (glBlendFunc(GL_SRC_ALPHA,GL_ONE) + blanco×α).
     En el camino de efectos sólo aparecen argA = 0 y 7 (mode 0 →
     argA 0, mode 2 → argA 7 = ADITIVO).
5. **Switch de FLIP por flip** (case_uqi 0x6e990; tabla de 8 bytes
   @0x6d778 = [04,13,22,31,44,58,6e,8b] → 8 casos que recombinan
   x/y/w/h con __aeabi_fadd/__aeabi_fsub y glue 0x1aed8/0x1ae90) —
   [CORRECCIÓN rev.19.1: es el flip type, no rotación].
6. **Draw**: `glDrawArrays(GL_TRIANGLE_STRIP (=5), 0, 4)` (glue
   0x1aeb4), `glDisableClientState` ×2 (glue 0x1aec0), ajustes
   finales por argA ∈ {1,2,3} (glue 0x1aefc/0x1ae84) y restauración
   de punteros 0x1aee4(0x2300, 0x2200, 0x2100).
7. Los glue sin nombre 0x1aeb4/0x1aec0/0x1aed8/0x1aee4/0x1aefc son
   wrappers GLES (nombres por HIPÓTESIS de firma; las constantes
   GL_TRIANGLE_STRIP=5 y los flujos enable/disable son verificables).

### 24.3 Estado del clúster tras U-F0.22

La cadena de dibujo del carril está trazada COMPLETA de punta a punta:
drawEffectObject (§20) → GRP_DrawImageEX (§21) → GL_DrawImageEX →
GL_DrawSubImageEX (§22) → GL_DrawTextureEX (§24) → glDrawArrays.
Última HIPÓTESIS abierta del carril: layout exacto del struct textura/
imagen (+4/+8 vs +0x14/+0x18) — verificar con createImage 0x60280
(U-F0.23 candidato). Restan: censo de FALTANTES "sin nombre" con
lookup dynsym corregido.

### 24.4 CORRECCIÓN rev.19.1 (binario manda)

0x6ced8 = GL_GetFlipType (16 B: `return m_eFlipType`), NO
GL_GetRotate. El 2º switch de GL_DrawTextureEX (§24.2.5) despacha por
m_eFlipType (el tipo que setea GRP_SetFlipType del dispatcher), no por
rotación. GL_SetRotate 0x6cea8 escribe m_fRotateValue pero no interviene
en este submit.

## 25. Profundizado [C04] (2026-12-15, BRAVO, rev. 20) — U-F0.23: createImage/GL_CreateTexture/GL_MakeTexture — layout del struct imagen RESUELTO

### 25.1 Tabla de funciones

| ELF | fn (dynsym) | bytes | rol 1:1 |
|---|---|---|---|
| 0x60280 | createImage | 8 | wrapper → GL_CreateTexture(out, filename) |
| 0x6ca80 | GL_CreateTexture | 20 (0x14) | carga el fichero vía JNI_CreateImage 0x1b490 (§26.3) → GL_MakeTexture |
| 0x6c8a8 | GL_MakeTexture | 472 (0x1d8) | decodifica + sube la textura (25.3) |
| 0x6c794 | (SIN NOMBRE dynsym) | ? | pow2-siguiente (usado sobre w y h de la cabecera) |

Glue GLES usados (mismos del §24): 0x1ae18 (glGenTextures, HIPÓTESIS
por firma), 0x1ae24 (glBindTexture, ya visto §22), 0x1ae30
(glTexParameteri ×4; GL_TEXTURE_MAG_FILTER = 0x2800 = 0xa0<<6), 0x1ae3c
(glPixelStorei), 0x1ae48 (glTexImage2D), 0x1ae00/0x1ae0c (acceso al
fichero), 0x1b460 (free fichero), 0x1acec (free buffer).

### 25.2 Layout del struct imagen (28 B = 0x1c, malloc en 0x6c954) — CIERRA la HIPÓTESIS de §24.3

| Campo | Contenido | Consumidor |
|---|---|---|
| +0x00 | texid (glGenTextures escribe aquí tras subir; antes contenía el puntero al buffer de píxeles) | glBindTexture (GL_DrawSubImageEX §22.2.6 lee img[0]) |
| +0x04 | w_pow2 (u32) | GL_DrawTextureEX §24.2.2 (UVs) |
| +0x08 | h_pow2 (u32) | ídem |
| +0x0c | (float)w_real / w_pow2 | corrección UV |
| +0x10 | (float)h_real / h_pow2 | corrección UV |
| +0x14 | w_real (u32) | GL_GetImageWidth §21 |
| +0x18 | h_real (u32) | GL_GetImageHeight §21 |

Las DOS vistas de §24 quedan explicadas: las UVs se normalizan con
las dimensiones POTENCIA DE 2 (+4/+8) y los recortes de juego usan las
dimensiones REALES (+0x14/+0x18); los factores +0x0c/+0x10 convierten
entre ambas.

### 25.3 GL_MakeTexture(out, filedata) 0x6c8a8 — flujo

1. Abre/fija el fichero (glue 0x1ae00/0x1ae0c; errores → abort con
   glue de log 0x1acc8 y return 0).
2. Cabecera: w_real = filedata[+0x44-slot], h_real = [+0x48-slot];
   w_pow2 = pow2(w_real), h_pow2 = pow2(h_real) (0x6c794).
3. Buffer RGBA = malloc(w_pow2 * h_pow2 * 4) (0x1acb0) + memset 0
   (0x1ad10); decodifica fila a fila (0x1ad04).
4. out = malloc(0x1c); rellena el layout §25.2.
5. glGenTextures(1, &out[0]); glBindTexture(GL_TEXTURE_2D, texid);
   glTexParameteri ×4 (MAG_FILTER 0x2800, etc.); glPixelStorei;
   glTexImage2D según bpp de cabecera ([sp,0x50]: 4 → RGBA, 8 → ?, 1
   → paleta — formatos exactos pendientes del volcado de glue).
6. free(filedata); free(buffer); return 1.

### 25.4 Estado del clúster tras U-F0.23

Última HIPÓTESIS del carril de dibujo CERRADA: el layout del struct
imagen es completo y explica ambos usos (+4/+8 UVs vs +0x14/+0x18
reales). El carril EFECTOS/PARTÍCULAS tiene la cadena de vida y la
cadena de dibujo completas con layouts resueltos. Siguiente: censo de
FALTANTES "sin nombre" con lookup dynsym corregido (cierre del
inventario del carril).

## 26. Profundizado [C04] (2026-12-15, BRAVO, rev. 21) — U-F0.24: censo de "sin nombre" del carril + familia JNI de imágenes

### 26.1 Helper pow2 0x6c794 (28 B, SIN NOMBRE dynsym) — trazado completo

`pow2(x)`: `x−1`; OR en cascada >>1, >>2, >>4, >>8, >>16; `+1` →
siguiente potencia de 2 ≥ x. Clásico bit-smear. Usado sobre w y h de
la cabecera en GL_MakeTexture (§25.3.2).

### 26.2 Censo final de funciones SIN NOMBRE del carril

Con el lookup dynsym corregido (st_value & ~1):
- **0x6776c drawEffectObject** (dispatcher §20) — sin nombre real.
- **0x6c794 pow2** (§26.1) — sin nombre real.
- **28 glue ARM 0x1acc8..0x1af20** — CORRECCIÓN U-F0.30 (§32): NO son
  funciones, son ENTRADAS DE LA .plt (0x1ac84..0x1b058, orden 1:1 con
  .rel.plt): símbolos externos con nombre (libc + GLES 1.x +
  AndroidBitmap_*). Verificado ejemplo GL_DrawSubImageEX (§32.1).

### 26.3 Familia JNI de imágenes — NOMBRES REALES resueltos

| ELF | fn (dynsym) | bytes | rol |
|---|---|---|---|
| 0x1b490 | JNI_CreateImage | 172 | carga fichero → datos (lo usa GL_CreateTexture §25.1: la carga pasa por JNI/assets) |
| 0x1b53c | JNI_CreateSubImage | 196 | (usado por GL_CreateTexture variante 0x6ca94) |
| 0x1b600 | JNI_CreateSubImageByImage | 152 | (variante 0x6cab4) |
| 0x1b698 | JNI_CreateDataImage | 176 | (variante 0x6cb04) |
| 0x1b460 | clearLocalBitmap | 48 | free del fichero (llamado por GL_MakeTexture §25.3.6) |

CORRECCIÓN §25.1: la "carga de fichero (glue 0x1b490)" es
JNI_CreateImage — la lectura de assets es vía JNI (Java), no nativa.
Las 4 variantes JNI_* convergen todas en GL_MakeTexture 0x6c8a8.

### 26.4 Estado del inventario del carril tras U-F0.24

Censo CERRADO: en el carril EFECTOS/PARTÍCULAS sólo quedan sin nombre
real drawEffectObject, el helper pow2 y los 28 glue GLES (todos con
identificación por firma/constantes). Todo lo demás tiene nombre
dynsym verificado. El carril queda listo para el documento-maestro
cuando el PIPELINE abra la puerta del port.

## 27. Profundizado [C04] (2026-12-15, BRAVO, rev. 22) — U-F0.25: drawUnitEffect 0x5b464 — consumo stun (cierra el censo de consumidores)

**Alcance**: drawUnitEffect 0x5b464 es de 928 B, dynsym real, 1 caller
(BL en 0x5ca3a) y pertenece mayoritariamente al subsistema UNIDADES
(barras de vida via GRP_FillBox 0x69370, caso tipo 0x47 con α animado +
GRP_DrawImageEX, etc. — NO se traza aquí: fuera del carril, anotado para
la lane UNIDADES). Esta unidad documenta SÓLO su consumo estructural del
bloque stun del carril efectos (0x5b5a0..0x5b630), que cierra la nota
pendiente de §23.2 y el censo de consumidores de las tablas stun.

### 27.1 Ancla GOT de la función

Prólogo: `ldr r6,[pc,#0x2a4]` @0x5b466 (literal @0x5b70c) +
`add r6,pc` @0x5b46e → **r6 = 0x79eb4** (PC = insn+4 SIN alinear, regla
U-F0.20) — la MISMA ancla que la familia laser (§12.3). Slots usados en
el bloque stun (todos con nombre dynsym real):

| Slot | Valor | Símbolo | Uso |
|---|---|---|---|
| 0x79968 | 0x11c62c | combatEffectImg | base de handles de imagen (fields +0x3c/+0x40) |
| 0x79c60 | 0x7d878 | stunEffectAlpha | α por (estado, fase) — u32[12] |
| 0x79c64 | 0x7d8b4 | stunEffectCX | offset x por (estado, fase) — s8[12] |
| 0x79c68 | 0x7d8a8 | stunEffectCY | offset y por (estado, fase) — s8[12] |

### 27.2 Flujo del overlay stun (insn-a-insn, 0x5b5a0..0x5b630)

1. **Gate**: `rec[0xd4]` (u8) == 0x22 (0x5b5a4-0x5b5ac); si no, el
   bloque no se ejecuta (b 0x5b7b8).
2. **Índice de estado**: r0 = (s8)`rec[0xd5]`; `stun = 2 − (rec[0xd5]
   mod 3)` vía __aeabi_idivmod 0x6ea94 @0x5b5b4 y `subs r1,2,r1`
   @0x5b5ba; signo extendido con lsls/asrs 0x18. Guardado [sp,0x14].
3. **α del marco base**: `α = 255 − 100·stun` (0x5b5be-0x5b5c6: rsbs
   sobre 0x64, muls, adds #0xff) → GRP_SetAlpha 0x69230 @0x5b5ca.
   stun∈{0,1,2} → α∈{255,155,55}.
4. **Marco base**: `y' = y − 45` (subs #0x2d @0x5b5d4);
   **GRP_DrawImage** 0x6964a @0x5b5e8 con img = `*(combatEffectImg+0x3c)`,
   x, y', r3=4, [sp]=1 (mismos params de cola en los dos draws).
   [CORRECCIÓN U-F0.32: 0x6964a = GRP_DrawImage (30 B, dynsym), no
   DrawImageEX: img==0 → GRP_SetAlpha(0xff); si no → GL_DrawImage
   0x6dba8 con flag = arg5 != 0.]
5. **Loop de 4 fases** (r4 = 0..3, 0x5b5f8..0x5b62e):
   - GRP_SetAlpha 0x69230 @0x5b5fe con
     `stunEffectAlpha[stun*4 + k]` (u32; r2 = base + stun*16, r3 = k*4).
   - **GRP_DrawImage** 0x6964a @0x5b628 con
     img = `*(combatEffectImg+0x40)`,
     x'' = x + (s8)`stunEffectCX[stun*4 + k]` (ldrsb @0x5b610, base +
     stun*4 + k),
     y'' = y' + (s8)`stunEffectCY[stun*4 + k]` (ldrsb @0x5b61a).

### 27.3 Confirmaciones del carril

- stunEffectAlpha = **12 u32 = 3 estados × 4 fases** (CONFIRMADO por el
  acceso word [stun*4+k] con stun∈[0,2], k∈[0,3]; volcado §23.1:
  50,125,50,255,125,255,255,125,255,255,125,125). stunEffectCX/CY = 12
  s8 cada una, MISMA indexación (s8 @0x5b610/0x5b61a; volcados §23.1:
  CX −13,−3,13,3,4,12,−4,−11,8,−9,−8,9; CY 0,−10,−4,5,−10,1,5,−6,4,3,
  −8,−8).
- **combatEffectImg @0x11c62c** (nombre dynsym real): cae FUERA de .data
  (termina en 0x1062d4) → es .bss: handles de imagen cargados en runtime
  (via JNI_CreateImage, §26). Array de handles u32 CONFIRMADO por el
  índice ×4 de drawDamagePrint (27.4); +0x3c/+0x40 = handles 15/16.
- **Censo de consumidores CERRADO**: drawUnitEffect 0x5b464 es el ÚNICO
  consumidor de stunEffectAlpha/CX/CY; createSkillScreenEffect 0x56ad9
  (§23.2) el ÚNICO del resto del bloque SCREEN_EFFECT. Ninguna tabla del
  carril queda con consumidor desconocido.

### 27.4 Censo de literales (verificación de unicidad, U-F0.25)

Barrido de .text completo (0x1b058..0x718cc) buscando los words
0xfffffdac/0xfffffdb0/0xfffffdb4 (= offsets r6-relativos a los slots
0x79c60/0x79c64/0x79c68 desde el ancla 0x79eb4): aparecen SÓLO en
0x5b728/0x5b72c/0x5b730 — los literales del bloque stun de
drawUnitEffect. Límite de método: un consumidor con ancla distinta
produciría otro offset (cubierto por el censo de slots de §23.2); la
combinación de ambos censos cierra la unicidad.

Hallazgo lateral del mismo barrido (offset 0xfffffab4 → slot 0x79968,
combatEffectImg):
- **drawMapObject 0x46094** (ancla 0x79eb4 confirmada en prólogo,
  add r5,pc @0x4609e): literal @0x46390 → referencia a combatEffectImg.
- **drawDamagePrint 0x467c8** (ancla 0x79eb4 vía add r1,pc @0x467d0):
  literal @0x46a90, acceso `ldr r3,[r2,r3]` @0x46a4a con índice WORD
  (`lsls r2,r1,#2` @0x46a4c) → `combatEffectImg[dmg]` (handle u32) y
  draw via 0x69736 (r3=7, [sp]=1, [sp+4]=4). El índice ×4 CONFIRMA la
  hipótesis de 27.3: combatEffectImg es un array de handles u32 (por
  tanto +0x3c/+0x40 = handles 15/16).
- Caller de drawUnitEffect refinado: el BL @0x5ca3a está en
  **drawUnit 0x5c83c** (+0x1fe) — la unidad dibuja su overlay stun desde
  su propia rutina de render.

## 28. Verificación fina [C04] (2026-12-15, BRAVO, rev. 23) — U-F0.26: cierre de hipótesis PARCIALES y textos viejos

Revisión de coherencia del documento: textos inline que conservaban
HIPÓTESIS ya resueltas por unidades posteriores + verificación
insn-a-insn de dos hipótesis PARCIALES abiertas.

### 28.1 directionResult[18] = 9 pares de dirección — RESUELTA (era PARCIAL §16.2)

drawYellowFocusBeam 0x67190 verificado insn-a-insn (cabecera,
0x67190..0x671ce):
- `idx = (s8)rec[5]` (ldrsb @0x6719a); `idx2 = idx*2` (lsls #1
  @0x671a0).
- r3 = *(slot 0x79490) = **&directionResult** (0x7d8c0).
- dx = (s8)directionResult[idx2] (ldrsb @0x671a4) · 0x3c;
  x = rec[0xc] + dx − *(g_nCameraX) (doble-deref @0x671b2-0x671b4).
- dy = (s8)directionResult[idx2+1] (ldrsb @0x671bc, base dir[idx2])
  · 0x3c; y = rec[0x10] + dy − *(g_nCameraY).

Contenido estático (18 bytes @0x7d8c0): 0,1,255,1,255,0,255,255,0,255,
1,255,1,0,1,1,0,0 → **9 pares s8 (dx,dy)**: (0,1),(−1,1),(−1,0),
(−1,−1),(0,−1),(1,−1),(1,0),(1,1),(0,0) = las 8 direcciones como
unit-vectors escalados por 0x3c (60 px) + centro. La interpretación
"pares s8" de §12 era correcta en estructura; la identidad de la tabla
es directionResult (U-F0.14). Al lado (0x7d8d2) directionMiniResult[8]:
0,1,255,0,0,255,1,0 — mismo estilo (variante mini, sin par central).

### 28.2 SCREEN_EFFECT_TOTAL_FRAME_DATA = α inicial/fijo — RESUELTA (era HIPÓTESIS §23.2)

updateScreenEffect 0x67930 (124 B) verificado insn-a-insn (completo,
0x67930..0x679998): +0x0c es el **α actual**, animado ±50/frame en los
modos 1/2 (modo 1: α += 0x32, cap 0xff vía comparación > 0xcd;
modo 2: α −= 0x32, floor 0 vía <= 0x31, clamp protector α > 0x131
(literal @0x679a8 = 0x131) → 0xff); modo 0 NO se anima (queda fijo);
+0x10 = contador de frames; +0x14 = duración → modo = −1 al expirar.
Con el mapeo de setScreenEffect (§19.2: 4º arg → +0x0c), el valor de
TOTAL_FRAME_DATA que escribe createSkillScreenEffect (§23) es el **α
inicial/fijo** del fundido, NO un número de frames ni un "α objetivo"
(nada lo compara como objetivo). La quirk de §23 (modo 0 = efecto
estático) queda explicada por el dispatch del update.

### 28.3 Textos inline alineados (sin cambio semántico)

- §12.2 drawYellowFocusBeam: texto viejo "pares s8; HIPÓTESIS..." →
  referencia a §28.1.
- §20.2 quirk de escala: "HIPÓTESIS: escala negativa = espejo" →
  RESUELTO §21 (GRP_SetScale(v) = 1.0 − v·0.025f; D>10 AMPLÍA).
- §20.2 firma GRP_DrawImageEX: "Firma HIPÓTESIS" → RESUELTO §21/§22
  (flag = argB != 0; argA = selector de orientación, 8 modos).
- Fila 0x679ac del censo temprano: "trazado pendiente (U-F0.14)" →
  TRAZADO §19.4 (ya trazada en U-F0.17).

### 28.4 Estado de hipótesis del carril tras U-F0.26

Abiertas que quedan (todas marcadas como tales en su sección):Hipótesis
de semántica de grupos de partícula (§17, u32 {idx,idx,idx,idx,modo,
vida,flag} — a verificar contra dispatcher U-F0.18 ya trazado: los casos
del dispatcher consumen actionSet[+0..], ver §20); loadAllEffectImages
0 BL (indirecta/JNI, §14); inicializador de 0x793b4 (§15, corregido a
m_cParticleEffectImage — error de resta documentado); SCREEN_EFFECT_
SKILL_DATA (3 B: 07 08 0f, §23.2). Ninguna bloquea el documento-maestro.

## 29. Verificación fina [C04] (2026-12-15, BRAVO, rev. 24) — U-F0.27: censo de literales del bloque SCREEN_EFFECT_* (0x79bd4..0x79bec)

Barrido de .text completo buscando los 7 offsets r6-relativos de los
slots del bloque screen-effect (ancla 0x79eb4). Resultado: cada slot
tiene UNA sola referencia literal en todo .text:

| Slot | Tabla (@dynsym) | Literal | Consumidor |
|---|---|---|---|
| 0x79bd4 | SCREEN_EFFECT_SKILL_DATA | 0x56b44 | createSkillScreenEffect 0x56ad9 |
| 0x79bd8 | SCREEN_EFFECT_START_FRAME_DATA | 0x56b48 | createSkillScreenEffect |
| 0x79bdc | m_anScreenEffectColorSet | 0x56b4c | createSkillScreenEffect |
| 0x79be0 | SCREEN_EFFECT_COLOR_DATA | 0x56b50 | createSkillScreenEffect |
| 0x79be4 | SCREEN_EFFECT_ALPHA_DATA | 0x56b54 | createSkillScreenEffect |
| 0x79be8 | SCREEN_EFFECT_TOTAL_FRAME_DATA | 0x56b58 | createSkillScreenEffect |
| 0x79bec | **SKILL_EFFECT_FRAME_DATA** (0x0dc634) | 0x56c80 | **createSkillEffect 0x56b5c** |

### 29.1 Resoluciones

- **SCREEN_EFFECT_SKILL_DATA (3 B: 07 08 0f) — pendiente de §28.4
  RESUELTO**: su ÚNICO consumidor es createSkillScreenEffect (0x56b44);
  no hay ningún otro lector en el binario.
- **CORRECCIÓN a §23.2** ("createSkillScreenEffect = ÚNICO consumidor"
  de SKILL_EFFECT_FRAME): FALSO. El slot 0x79bec tiene un 2º consumidor:
  **createSkillEffect 0x56b5c (0x138 B, dynsym)**, literal @0x56c80.
- **Nombres reales** (mejoran los de §23.1): el slot 0x79bec apunta a
  **SKILL_EFFECT_FRAME_DATA @0x0dc634** y la tabla de stride 0x50 que
  lee createSkillEffect es **SKILL_EFFECT_FRAME_TYPE_DATA @0x0db284**
  (ambos nombres dynsym reales).

### 29.2 Consumo de SKILL_EFFECT_FRAME_DATA en createSkillEffect (estructural, 0x56b94..0x56c6a)

- Ancla r6 = 0x79eb4 (add r6,pc @0x56b7e) — misma ancla global.
- r0 = rec[+4] (u32 → [sp,0xc]: índice base, fuera del carril —
  habilidad/unidad); loop r5 = 0..0x27 (40 entradas, cmp @0x56c68):
  1. `t = (s8)SKILL_EFFECT_FRAME_DATA[r0 + r5]` (ldrb+sxt @0x56ba0);
     `t < 0` → fin del scan (bmi @0x56ba6) — negativo = terminador.
  2. `t != arg1 ([sp,0x20])` → siguiente (filtro por tipo).
  3. Coincidencia: `v = (s16)SKILL_EFFECT_FRAME_TYPE_DATA[r0*0x50 +
     r5*2]` (ldrsh @0x56bbc; 40 s16 = 0x50 por fila → las dos tablas
     son paralelas: FRAME_DATA = tipo s8, TYPE_DATA = valor s16).
  4. v → [sp,0x10] y sigue el flujo del efecto (fuera del carril).

### 29.3 Impacto

- El censo de consumidores del bloque SCREEN_EFFECT queda CUANTIFICADO
  por literal (método U-F0.25b): 6 slots con 1 consumidor
  (createSkillScreenEffect) y SKILL_EFFECT_FRAME_DATA con 2
  (createSkillScreenEffect + createSkillEffect).
- Pendiente de §28.4 cerrado; ninguna hipótesis nueva abierta (el rol
  fino de createSkillEffect es del subsistema SKILLS, no del carril).

## 30. Verificación fina [C04] (2026-12-15, BRAVO, rev. 25) — U-F0.28: layout del grupo g_anParticleData RESUELTO (cierra la hipótesis de §17.3)

Hipótesis §17.3: grupos de 7 u32 {idx,idx,idx,idx,modo,vida,flag}.
Verificación insn-a-insn (create 0x67b50 + update 0x67d14 + getRandom
0x6baf4):

### 30.1 Words 0..3 = pool de 4 índices de imagen — CONFIRMADO

Patrón repetido en los casos del dispatcher de updateAllParticleObject
(muestreo verificado insn-a-insn en 0x67f3e/0x68036/0x6834e/0x686aa/
0x689d8; 19 accesos [r7,rY] en total):

1. `r0 = getRandom(4)` (0x6baf4 — NOMBRE REAL dynsym, LFSR de 140 B;
   la hipótesis de método lo añade al censo de helpers).
2. `word = g_anParticleData[tipo*7 + rand]` (ldr [r7, rY] con
   rY = tipo*7*4 + rand*4 — el rand elige SOLO entre los words 0..3).
3. El word elegido → `sub[+0x1c]` (índice imagen del sub-registro) con
   α = 0xff en el alta (p.ej. 0x67db6-0x67dbe); en otros casos alimenta
   cálculos con constantes de spread (0x3c/0x50/0x1e/9).

Es decir: **cada sub-registro de partícula nace con una de 4 variantes
de imagen elegida al azar** — explica el parpadeo/variabilidad visual
de las partículas (mismo mecanismo de aleatoriedad que el láser §12.2).

### 30.2 Words 4/5/6 — roles reales (corrigen {modo, vida, flag})

- **word 4 (+0x10) = clase** → `rec[+0x00]` (u8) en create (0x67bb0-
  0x67bc2: fila = base + tipo*0x1c; ldr [fila,#0x10] → rec+0). El
  dispatcher compara esa clase con 2/3 (ldrb [r5] + cmp en la entrada
  de cada caso). No es un "modo" del grupo: es la clase del objeto.
- **word 5 (+0x14) = Nº de sub-registros** → `rec[+0x1c]` (create
  0x67bc0-0x67bc6; CONFIRMA §18.2). Además gobierna el loop de
  inicialización de subs (stride 0x28 desde rec+0x20; clase de cada sub
  = 1 si bit de `1 << (clase+1)` en 0x1E80 (clases 4,5,6,7,10,11), si
  no 2 — quirk 30.3).
- **word 6 (+0x18) = SIN LECTOR en .text**: ni create ni update lo
  leen (create sólo +0x10/+0x14; update siempre via índice aleatorio
  0..3). La hipótesis "flag" se RETIRA: campo muerto/reservado de la
  config (o leído fuera de .text, p.ej. JNI — sin evidencia).

### 30.3 Quirk nuevo (create, 0x67bca-0x67bde)

`r6 = (clase <= 0xc) ? 1 << (clase+1) : clase`; `sub_class = (r6 &
0x1E80) ? 1 : 2` — las clases 4,5,6,7,10,11 marcan sus sub-registros
con clase interna 1; el resto con 2. (0x1E80 = 0xf4 << 5, literal
@0x67bd6.)

### 30.4 Estado

Hipótesis §17.3 CERRADA: {4 índices de imagen (pool aleatorio), clase,
Nº de subs, campo sin lector}. Ningún bloqueante nuevo para el
documento-maestro.

## 31. Síntesis para el documento-maestro [C04] (2026-12-15, BRAVO, rev. 26) — U-F0.29: mapa de cobertura del carril + resolución "0 BL"

### 31.1 Invocación externa de la familia load/free — RESUELTA (era HIPÓTESIS §14/§18)

Barrido de .text completo buscando las direcciones como word literal:
**loadAllEffectImages 0x66ce8, releaseAllEffectObjects 0x66b80,
loadAllParticleImages 0x67c7c, releaseAllParticleObjects 0x67c28 NO
tienen NINGUNA referencia en .text** (ni BL ni puntero en literal
pool). Son exports dynsym invocados desde FUERA del .so (capa
JNI/Java). La hipótesis "indirecta/JNI" queda RESUELTA como "sólo
JNI": el port debe exponerlas con la misma firma JNI
(contract_jni.md), no como llamadas internas de C.

### 31.2 Mapa de cobertura del carril (sección → funciones → estado)

| Sección | Contenido | Estado fase 0 |
|---|---|---|
| §1-§3 | Matriz 25 FALTANTE + quirks base | 25/25 verificadas (pdc↔ASM) |
| §4-§11 | Clúster objetos de efecto 0x66b58..0x691a0 (incl. 6 sin fila + dispatcher 0x6776c + initEffectObject + primitivas GL_FillRect) | trazado 1:1 |
| §12-§13 | Familia laser/beam (7 fn) + updateAllEffectObject | trazado 1:1 (§28.1 cierra directionResult) |
| §14-§16 | Gestión imágenes de efecto + dibujo por capas + nombres dynsym (tabla maestra de slots §16.1) | trazado 1:1 |
| §17-§18 | Pool de partículas (m_stParticleObject 39168 B) + familia vida | trazado 1:1 (§30 cierra g_anParticleData) |
| §19 | Familia screen-effect + m_stScreenEffect 24 B | trazado 1:1 |
| §20 | drawEffectObject (dispatcher) + getMiniDirectionOld | trazado insn-a-insn |
| §21-§22 | Capa GRP_/GL_ de estado de render + blitter | trazado 1:1 |
| §23 | Datos SCREEN_EFFECT_* (volcados) + createSkillScreenEffect | trazado 1:1 (§29 corrige consumidores) |
| §24-§25 | GL_DrawTextureEX (submit GPU, estructural) + struct imagen 28 B | trazado estructural/1:1 |
| §26 | Censo sin-nombre (sólo drawEffectObject, pow2 0x6c794, 28 glue GLES) + familia JNI de imágenes | cerrado |
| §27 | drawUnitEffect: consumo stun (única entrada del carril en UNIDADES) | estructural |
| §28-§30 | Verificación fina: hipótesis PARCIALES resueltas + censos de literales | cerrado |

### 31.3 Deuda conocida del carril (para el pipeline, ninguna bloqueante)

1. ~~GL_DrawTextureEX 0x6d288~~ CERRADO (§33, U-F0.31): traza completa
   insn-a-insn (523 insns).
2. ~~28 glue GLES 0x1acc8..0x1af20~~ CERRADO (§32): son entradas de la
   .plt con símbolo exacto (libc + GLES 1.x + AndroidBitmap_*); no hay
   capa intermedia que re-implementar.
3. createSkillEffect 0x56b5c: sólo su consumo del bloque
   SCREEN_EFFECT (§29.2); el resto es del subsistema SKILLS.
4. drawUnitEffect 0x5b464: sólo el bloque stun (§27); el resto es
   UNIDADES.

Con esto el carril EFECTOS/PARTÍCULAS cumple la PUERTA del PIPELINE
[NORMAS.md §PIPELINE paso 2]: documento por función con trazado ASM
1:1, globals por pool literal, callers verificados y quirks anotados.
Pendiente del COORD: integración en el documento-maestro global.

## 32. CORRECCIÓN de método [C04] (2026-12-15, BRAVO, rev. 27) — U-F0.30: los "28 glue sin nombre" son ENTRADAS DE LA .plt (nombres exactos)

### 32.1 Hallazgo

El rango 0x1acc8..0x1af20 NO contiene funciones de .text (que empieza
en 0x1b058): es la **.plt** (0x1ac84..0x1b058, 80 entradas de 12 B
tras cabecera de 20 B, mapeadas 1:1 EN ORDEN contra .rel.plt). Las
llamadas BL de la capa GL/GRP a ese rango son llamadas DIRECTAS a
símbolos externos con nombre — no hay 28 funciones sin nombre.

Verificación de ejemplo (GL_DrawSubImageEX 0x6dd00): BL 0x1af14 =
glPushMatrix, 0x1ae6c = glEnable (×2), 0x1ae24 = glBindTexture,
0x1adf4 = glBlendFunc (×2), 0x1ae84 = glDisable (×2), 0x1af20 =
glPopMatrix, 0x1ae90 = glColor4f — coincide 1:1 con la identificación
por constantes de §22 (0xbe2→glBlendFunc, 0xde1→glBindTexture).

### 32.2 Mapa PLT exacto del rango usado por el carril (offsets desde cabecera; .rel.plt orden 1:1)

| PLT | Símbolo | | PLT | Símbolo |
|---|---|---|---|---|
| 0x1acc8 | __android_log_print | | 0x1ae00 | AndroidBitmap_getInfo |
| 0x1acd4 | glClear | | 0x1ae0c | AndroidBitmap_lockPixels |
| 0x1ace0 | glClearColor | | 0x1ae18 | glGenTextures |
| 0x1acec | free | | 0x1ae24 | glBindTexture |
| 0x1acf8 | strlen | | 0x1ae30 | glTexParameterf |
| 0x1ad04 | memcpy | | 0x1ae3c | glTexEnvf |
| 0x1ad10 | memset | | 0x1ae48 | glTexImage2D |
| 0x1ad1c | strcmp | | 0x1ae54 | AndroidBitmap_unlockPixels |
| 0x1ad28 | strcpy | | 0x1ae60 | glDeleteTextures |
| 0x1ad34 | sprintf | | 0x1ae6c | glEnable |
| 0x1ad40 | __stack_chk_fail | | 0x1ae78 | glScissor |
| 0x1ad4c | strcat | | 0x1ae84 | glDisable |
| 0x1ad58 | exit | | 0x1ae90 | glColor4f |
| 0x1ad64 | localtime | | 0x1ae9c | glEnableClientState |
| 0x1ad70 | atoi | | 0x1aea8 | glVertexPointer |
| 0x1ad7c | printf | | 0x1aeb4 | glDrawArrays |
| 0x1ad88 | lrand48 | | 0x1aec0 | glDisableClientState |
| 0x1ad94 | time | | 0x1aecc | glTexCoordPointer |
| 0x1ada0 | srand48 | | 0x1aed8 | glTranslatef |
| 0x1adac | gettimeofday | | 0x1aee4 | glTexEnvi |
| 0x1adb8 | strtok | | 0x1aef0 | glTexEnvfv |
| 0x1adc4 | glMatrixMode | | 0x1aefc | glActiveTexture |
| 0x1add0 | glLoadIdentity | | 0x1af08 | glRotatef |
| 0x1addc | glOrthof | | 0x1af14 | glPushMatrix |
| 0x1ade8 | glViewport | | 0x1af20 | glPopMatrix |
| 0x1adf4 | glBlendFunc | | (0x1af2c glReadPixels, 0x1af38 glTexParameteri) |

### 32.3 CORRECCIONES concretas a §26.2

- 0x1acc8 = **__android_log_print** (no "log/abort").
- 0x1ae30 = **glTexParameterf** (no glTexParameteri — ese es 0x1af38).
- 0x1ae3c = **glTexEnvf** (no glPixelStorei — NO está importada).
- 0x1ae9c..0x1aee4: glEnableClientState/glVertexPointer/glDrawArrays/
  glDisableClientState/glTexCoordPointer/**glTranslatef (0x1aed8)**/
  **glTexEnvi (0x1aee4)**.
- 0x1af08/0x1af14/0x1af20 = glRotatef/glPushMatrix/glPopMatrix.
- El censo de "sin nombre" del carril queda en **2**:
  drawEffectObject 0x6776c (§20, trazado insn-a-insn) y pow2 0x6c794
  (§26.1, trazado completo). Los 28 "glue" se eliminan del censo.

### 32.4 Impacto para el port

La capa GL/GRP del port llama directamente a GLES 1.x + libc +
AndroidBitmap_* + __android_log_print (mismos símbolos); no hay capa
intermedia que re-implementar. La deuda 31.3.2 queda CERRADA.

## 33. Profundizado [C04] (2026-12-15, BRAVO, rev. 28) — U-F0.31: GL_DrawTextureEX 0x6d288 trazado COMPLETO insn-a-insn (cierra la deuda 31.3.1)

### 33.1 Firma real (CORRECCIÓN a §24)

`GL_DrawTextureEX(x=r0, y=r1, w=r2, h=r3, img=[sp+0xa8], a=[sp+0xac],
b=[sp+0xb0], escala=[sp+0xb4], argA=[sp+0xb8])` — 9 args. Deducción
insn-a-insn: img[+4]/[+8] (w/h pow2) → __aeabi_ui2f 0x6f518; a/w_pow2
y (a+w)/w_pow2 → UV u0/u1 (fdiv 0x6f764); b/h_pow2 y (b+h)/h_pow2 →
v0/v1; dx = w·escala·0.5, dy = h·escala·0.5 (fmul 0x6f5cc ×0.5
0x3f000000).

### 33.2 Quad y arrays (0x6d288..0x6d35a)

- Quad CENTRADO en el origen (4 vértices, bits con signo flippeados
  con `+0x80000000` @0x6d312-0x6d324): (−dx,−dy),(+dx,−dy),(−dx,+dy),
  (+dx,+dy) → [sp+0x70..0x8c] (TRIANGLE_STRIP).
- UVs → [sp+0x50..0x6c]: (u0,v1),(u1,v1),(u0,v0),(u1,v0).
- glEnableClientState(GL_VERTEX_ARRAY 0x8074) + (GL_TEXTURE_COORD_
  ARRAY 0x8078); glVertexPointer(2, GL_FLOAT 0x1406, 0, quad);
  glTexCoordPointer(2, GL_FLOAT, 0, uvs). Ancla r4 = 0x79eb4.

### 33.3 Switch 1 por argA — MODO DE MEZCLA/TEXTURE-ENV (CORRECCIÓN: NO es orientación)

Tabla case_uhi 0x6e9a4 (target = ret + off·2): sólo 5 handlers:
- **case 2 → 0x6d37c**: copia tabla de 7 words del pool → sp+0x40;
  cadena glTexEnvi(GL_TEXTURE_ENV 0x2300, ...) + glTexEnvfv(sp+0x40)
  (GL_COMBINE 0x8570 y operandos), glActiveTexture, glEnable,
  glBindTexture(img[0]) — configura COMBINE multi-textura.
- **case 3 → 0x6d45a**: igual con DOS tablas de 7 words (sp+0x20/
  sp+0x30) — segunda variante COMBINE; añade glColor4f(...,0.5f...).
- **cases 1/4/5 → 0x6d69e**: SIN cadena texenv: carga r0..r3 =
  m_fRed/m_fGreen/m_fBlue/m_fAlpha (slots 0x79e68/0x79e6c/0x79e70/
  0x79e74 → 0x1ec1b8/0x1ec1b4/0x1ec1b0/0x1ec1bc) → glColor4f (tail).
- **cases 6/7 → 0x6d750**: glBlendFunc(**GL_SRC_ALPHA 0x302, GL_ONE**)
  (aditivo; literal @0x6d934) + cae al caso 0.
- **case 0 → 0x6d758**: glColor4f(1.0, 1.0, 1.0, m_fAlpha) (blanco ×
  α global; SIN glBlendFunc — usa el estado que dejó el caller).
- default (argA > 7) → 0x6d76a sin config extra.
- LOS EFECTOS usan argA 0 y 7 (dispatcher): 0 = modulación blanca×α
  con blend heredado; 7 = glBlendFunc + blanco×α.

### 33.4 Switch 2 por flip (GL_GetFlipType 0x6ced8, case_uqi 0x6e990) — TRANSFORM

8 casos (0x6d780..0x6d88e), todos terminan en glTranslatef(0x1aed8):
caso 0: translate(x+dx, y+img[+0x1a]); 1/2: variantes x±dx/y; 3/5/6/7:
usar h ([sp,8]) y dx/dy con fadd/fsub (0x6f384 = fsub junto a fadd);
casos 6/7 añaden **glRotatef**(0x1af08) con ángulo por literal y eje
por literales: glRotatef(**270.0** 0x43870000, 0, 0, **−1.0**
0xbf800000) y la variante (lit, 0, **1.0**, 0) — rotación en Z/Y. Nota: `ldrh r6,[img+0x1a]` (mitad alta de
+0x18 h_real) se suma como float — para alturas < 65536 son bits 0
= +0.0f (quirk inocuo; HIPÓTESIS: el fuente sumaba h_real y el
compilador reutiliza la mitad — verificar escritor del struct §25.3).

### 33.5 Cola común (0x6d8ca..0x6d930)

glDrawArrays(**GL_TRIANGLE_STRIP=5**, 0, 4) → glDisableClientState ×2
(GL_TEXTURE_COORD_ARRAY/GL_VERTEX_ARRAY, lits @0x6d954/0x6d958) →
switch de restauración por argA (cmp 1/2/3): glActiveTexture(GL_
TEXTUREn) + glDisable(GL_TEXTURE_2D 0xde1) por cada unidad activada →
glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE) final.
Retorno.

### 33.6 Estado

Deuda 31.3.1 CERRADA: GL_DrawTextureEX queda trazado 1:1 (523 insns).
Censo "sin nombre"/deudas del carril: TODO cerrado salvo las notas
marcadas como HIPÓTESIS (escritor de img+0x1a; literales exactos de
ángulo/eje de glRotatef en flip 6/7).

## 34. Profundizado [C04] (2026-12-15, BRAVO, rev. 28) — U-F0.33: GL_DrawImageEX 0x6de50 trazado COMPLETO insn-a-insn (32 insns, 64 B)

Cierre del eslabón intermedio de la cadena de dibujo de efectos
(drawEffectObject → GRP_DrawImageEX 0x69736 → **GL_DrawImageEX
0x6de50** → GL_DrawSubImageEX 0x6dd00 → GL_DrawTextureEX 0x6d288).
Wrapper puro, sin estado propio.

### 34.1 Trazado insn-a-insn

| Insns | Instrucción | Semántica |
|---|---|---|
| 0x6de50 | `push {r4-r7,lr}` + `sub sp,#0x24` | marco; los args de stack del caller quedan a [sp+0x38]/[sp+0x3c] |
| 0x6de54 | `adds r5,r3,#0` | r5 = align (r3 entrante) |
| 0x6de56 | `add r3,sp,#0x38` | apunta al 1er arg de stack entrante |
| 0x6de58 | `str r2,[sp,#0x1c]` | salva y |
| 0x6de5a | `ldm r3!,{r2}` | r2 = argA (stack word 0 del caller) |
| 0x6de5c/5e | `adds r7,r1` / `adds r4,r0` | r7 = x, r4 = img |
| 0x6de60 | `ldrb r6,[r3]` | r6 = flag (BYTE, stack word 1 del caller) — confirma el `(u8)(argB!=0)` de GRP_DrawImageEX |
| 0x6de62 | `str r2,[sp,#0x38]` | guarda argA en scratch |
| 0x6de64 | `bl 0x6cc9a` = **GL_GetImageWidth** | `ldr r0,[r0,#0x14]`; resultado → [sp+0x18] |
| 0x6de6c | `bl 0x6cc9e` = **GL_GetImageHeight** | `ldr r0,[r0,#0x18]`; resultado → r3 |
| 0x6de70-86 | stores | monta los 10 args de GL_DrawSubImageEX |
| 0x6de88 | `bl 0x6dd00` = **GL_DrawSubImageEX** | cola |
| 0x6de8c/8e | `add sp` + `pop {...,pc}` | retorno directo (valor de DrawSubImageEX) |

### 34.2 Llamada final exacta

```
GL_DrawSubImageEX(r0=x, r1=y, r2=w=img[0x14], r3=h=img[0x18],
                  [sp+0x00]=img, [sp+0x04]=a=0, [sp+0x08]=b=0,
                  [sp+0x0c]=align, [sp+0x10]=argA, [sp+0x14]=flag)
```

**Confirma §21.2 punto 3**: DrawImageEX = "imagen completa" de
DrawSubImageEX con a=b=0; x/y viajan por REGISTRO (r7 → r0;
[sp+0x1c] → r1), no por stack; align (r3) pasa intacto a la posición
de align de la firma de §22.2; argA y flag llegan a las mismas
posiciones finales que en GRP_DrawImageEX (§21.2 punto 2).

### 34.3 Estado

Deuda §21.2 (wrapper sin trazar) CERRADA. La cadena completa de
dibujo del carril queda: GRP_DrawImage 0x6964a → GL_DrawImage
0x6dba8 (§27.2, U-F0.32) y GRP_DrawImageEX 0x69736 → GL_DrawImageEX
0x6de50 (§34) → GL_DrawSubImageEX 0x6dd00 (§22) → GL_DrawTextureEX
0x6d288 (§33) → glDrawArrays. Sin eslabones sin trazar.

### 33.7 Resolución [C04] (2026-12-15, BRAVO, rev. 28) — literales exactos de glRotatef del flip (§33.4/§33.6, cierra U-F0.33)

Dispatch verificado insn-a-insn: `bl case_uqi 0x6e990` @0x6d774 con
lr = 0x6d778 → tabla de 8 BYTES inline @0x6d778 = `04 13 22 31 44 58
6E 8B`; target = 0x6d778 + byte·2. Bloques y rotación final:

| flip | bloque | glRotatef (0x1af08) | literal ángulo | eje (r1,r2,r3) |
|---:|---|---|---|---|
| 0 | 0x6d780 | — (sólo translate, `b` cola) | — | — |
| 1 | 0x6d79e | **180.0** | 0x6d940 | (0, **1.0**, 0) → eje Y |
| 2 | 0x6d7bc | **180.0** | 0x6d940 | (**1.0**, 0, 0) → eje X |
| 3 | 0x6d7da | **90.0** | 0x6d93c | (0, 0, **−1.0**) → eje Z |
| 4 | 0x6d800 | **180.0** | 0x6d940 | (0, 0, **1.0**) → eje Z |
| 5 | 0x6d828 | **270.0** | 0x6d944 | (0, 0, **−1.0**) → eje Z |
| 6 | 0x6d854 | **270.0** | 0x6d944 | (0, 0, **−1.0**) → eje Z |
| 7 | 0x6d88e | **270.0** | 0x6d944 | (0, 0, **−1.0**) → eje Z |

Pool de literales float de la cola (verificado por bytes crudos):
**90.0** = 0x42b40000 @0x6d93c · **180.0** = 0x43340000 @0x6d940 ·
**270.0** = 0x43870000 @0x6d944 · **−1.0** = 0xbf800000 @0x6d948.
El **1.0** de los ejes NO viene del pool: se construye inline con
`movs rX,#0xfe; lsls rX,#0x16` = 0x3f800000 (0x6d824, 0x6d888,
0x6d8c2). Supersede la nota aproximada "(lit, 0, 1.0, 0)" de §33.4.
Corrección de matiz: los casos 5/6/7 comparten la MISMA rotación
(270°, Z negativo) — difieren sólo en el translate previo.

### 33.8 Estado (actualización de §33.6)

Deuda "literales exactos de ángulo/eje de glRotatef en flip 6/7"
CERRADA (§33.7): los 8 casos del switch 2 quedan con ángulo, eje y
literal fuente exactos. Deuda restante del carril: sólo la HIPÓTESIS
marcada del escritor de img+0x1a (§33.4/§25.3), no bloqueante.

### 34.4 Resolución [C04] (2026-12-15, BRAVO, rev. 28) — U-F0.34: HIPÓTESIS img+0x1a RESUELTA (cierra §33.4/§25.3)

Barrido global de .text (capstone con skipdata, 0x1b058..0x718cc) de
todo `ldr/str` con offset `#0x1a`: 21 coincidencias, clasificadas:

- **0x6d77e** `ldrh r6,[r5,#0x1a]` (GL_DrawTextureEX §33.4, caso 0
  del flip): el ÚNICO lector sobre el struct imagen.
- **0x6ca74** `strh r3,[r4,#0x1a]`: ARTEFACTO de pool — está en el
  literal pool de GL_MakeTexture, tras su `pop {..,pc}` @0x6ca36
  (función dynsym 0x6c8a9 +472 B). Nunca ejecuta. Confirma la nota
  previa del doc.
- **0x6ef0a / 0x6f21e** `strh`: artefactos de decodificación DENTRO
  de __aeabi_dmul 0x6ee6c y __aeabi_ddiv 0x6f0d8 (helpers de dobles
  de libc) — no son accesos a structs.
- Las 16 restantes: `strb/strh/ldrb` sobre structs de OTROS
  subsistemas (records de unidad 0x5bdc2/0x5be1c/0x5be4e/0x5be8e,
  save 0x216bc, buffers 0x5e5b0/0x5fe68/0x60150, etc.) — offsets
  coincidentes por azar, no es el struct imagen (0x1c B, malloc
  único en GL_MakeTexture 0x6c954).

**Conclusión**: el struct imagen NO tiene campo +0x1a. h_real se
escribe como WORD completa en +0x18 (`str r1,[r0,#0x18]`
@0x6c966, GL_MakeTexture §25.3) — el layout §25.2 queda cerrado sin
huecos. El `ldrh +0x1a` del flip lee la MITAD ALTA de h_real: para
toda textura real (h_real < 65536) vale 0, y el entero 0 pasará como
arg del fadd 0x6f388 tiene bits 0x00000000 = +0.0f → la suma
`y + (ldrh)` es +0.0f, QUIRK INOCUO confirmado. HIPÓTESIS "el fuente
sumaba h_real y el compilador reutiliza la mitad" → verificada como
compatible con el binario; el carril NO repite el quirk en el port
(se suma h_real como float). Queda CERO hipótesis abiertas en el
carril EFECTOS/PARTÍCULAS.

### 34.5 Reconciliación [C04] (2026-12-15, BRAVO, rev. 28) — U-F0.35: §21/§22 contra la semántica argA de §33 (revisión cruzada)

Verificación de los combos del dispatcher (§20.4/§21.2.4) con las
dos capas de blending ahora trazadas (flag en GL_DrawSubImageEX
§22.2.5; argA en GL_DrawTextureEX §33.3):

| mode | (argA, flag) | Blend de §22.2.5 (flag) | Case §33.3 (argA) | Resultado |
|---|---|---|---|---|
| 0 | (0, 1) | glBlendFunc(SRC_ALPHA, ONE_MINUS_SRC_ALPHA) — normal | 0: modulación blanco×m_fAlpha, blend intacto | efecto normal con α global ✓ |
| 2 | (7, 0) | glBlendFunc(SRC_ALPHA, ONE) — aditivo | 7: RE-fija glBlendFunc(SRC_ALPHA, ONE) + blanco×α | aditivo ✓ (doble fijación CONSISTENTE: ambos sitios escriben el MISMO par) |
| otro | (0, 0) | glBlendFunc(SRC_ALPHA, ONE) — **aditivo** | 0: blanco×m_fAlpha | con α=0 → aporta 0 ✓ |

**CORRECCIÓN de matiz en §22.2.5**: el combo "otro" NO usa blending
"normal": con flag=0 el blend de DrawSubImageEX es ADITIVO
(GL_ONE); resulta invisible porque α=0 (blanco×0 = negro → aporta
0 al aditivo), no por el modo de blend. Sin efecto práctico, pero
la semántica queda ahora exacta.

Verificado además: la firma de §22.2.7
GL_DrawTextureEX(x,y,w,h,img,a,b,scale,argA) casa 1:1 con los 9
args de §33; el literal 0x302 (GL_SRC_ALPHA) del case 7 confirmado
en el pool @0x6d934 con PLT 0x1adf4 = glBlendFunc (tabla §32.2, ya
correcta en el doc). Las refs viejas "sin nombre 0x1adf4/0x1ae24..."
(§22, rev. 17) quedan superseded por la tabla PLT §32.2. Cierre de
la revisión cruzada: SIN contradicciones restantes entre §20-§22 y
§33.

## 35. Profundizado [C04] (2026-12-15, BRAVO, rev. 28) — U-F0.36: GL_DrawSubImage 0x6da80 + GL_DrawTexture 0x6d178 trazados COMPLETO + CORRECCIÓN MAYOR del flag de blending

Cierre de la cadena CORTA de dibujo (GRP_DrawImage 0x6964a →
GL_DrawImage 0x6dba8 → **GL_DrawSubImage 0x6da80** → **GL_DrawTexture
0x6d178**), con dos funciones que NO estaban trazadas. Incluye una
CORRECCIÓN MAYOR que afecta a §22.2.5 y a la tabla de §34.5.

### 35.1 GRP_DrawImage 0x6964a (30 B) — verificado insn-a-insn

`push {r0,r1,r2,r4,r5,lr}` (x/y/img al stack) → r4 = BYTE del arg de
stack ([sp+0x18] = flag) → si img==0 → `GRP_SetAlpha(0xff)` 0x69230
y return; si no → `subs r5,r4,#1; sbcs r4,r5` (flag != 0 → 0/1),
`str r4,[sp]` → `bl GL_DrawImage 0x6dba8` con img,x,y,align en
r0-r3 + flag en stack. Confirma §27.2 (U-F0.32) al nivel insn.

### 35.2 GL_DrawSubImage 0x6da80 (296 B) — trazado completo

1. Marco 0x40 B; args: r0=x, r1=y, r2=w, r3=h, [0x40]=img,
   [0x44]=a, [0x48]=b, [0x4c]=align, [0x50]=flag (BYTE, ldrb).
2. `GRP_SetAlign(&x,&y,w,h,align)` 0x6ccaa — SIN multiplicar por
   escala (a diferencia de EX §22.2.2: aquí w/h van CRUDOS).
3. Conversión de origen IGUAL que EX: `y = *(0x79200) − h − y`
   (GOT: ancla r5 = 0x79eb4, slot 0xfffff34c @0x6db84 → **0x79200**
   verificado; [0x6db80] = 0xc40a → r5 = 0x6daaa + 0xc40a = 0x79eb4).
4. glPushMatrix 0x1af14 → glEnable(GL_TEXTURE_2D 0xde1, GL_BLEND
   0xbe2) (lits @0x6db88/0x6db8c) → glBindTexture(img[0]) 0x1ae24.
5. **Blending (CORRECCIÓN MAYOR, ver 35.4)**: fcmpge(m_fAlpha
   __aeabi_fcmpge 0x6f998, 1.0f inline 0xfe<<22) → si >: 
   glBlendFunc(**GL_ONE**, **0x303 = GL_ONE_MINUS_SRC_ALPHA**)
   (quirk igual que EX ✓); si no: r0 = lit @0x6db94 = **0x302
   GL_SRC_ALPHA**; flag≠0 → r1 = 1 = **GL_ONE**; flag==0 → r1 =
   lit @0x6db98 = **0x303**.
6. glColor4f(**1.0, 1.0, 1.0, m_fAlpha**) 0x1ae90 — la modulación
   "blanco×α" va por COLOR aquí (EX la hace por texenv §33.3).
7. `GL_DrawTexture(x_f, y_f, w_f, h_f, img, a_f, b_f, scale=1.0f)`
   0x6d178 — **8 args, SIN argA**; x/y/w/h convertidos a float
   (i2f 0x6f520); scale CONSTANTE 1.0f (0xfe<<22 @0x6db40).
8. Cola: glDisable(GL_BLEND/GL_TEXTURE_2D) ×2 → glPopMatrix 0x1af20
   → glColor4f(m_fRed/m_fGreen/m_fBlue vía GOT, m_fAlpha) →
   GL_SetAlpha(0xff) 0x6cda0 → glBlendFunc(0x302, 0x303) restore
   (lits @0x6db94/0x6db98). Defaults idénticos a §22.2.8.

### 35.3 GL_DrawTexture 0x6d178 (272 B) — trazado completo

Firma: **(x, y, w, h, img, a, b, scale)** — todo float salvo img.
SIN argA, SIN flip, SIN blend (todo eso lo pone el caller; EX
0x6d288 = esta + switch argA + flip + texenv §33).

1. UVs: u0 = a/w_pow2 (img[+4] ui2f 0x6f518 + fdiv 0x6f764),
   u1 = (a+w)/w_pow2 (fadd 0x6f388 + fdiv); v0 = b/h_pow2 (img[+8]),
   v1 = (b+h)/h_pow2. Array UV (sp+0x18..0x38): (u0,v1),(u1,v1),
   (u0,v0),(u1,v0) — orden vertical invertido, coherente con la
   conversión de origen del caller.
2. Geometría: w_s = w×scale (fmul 0x6f5cc), mitad con **0.5f inline
   (0xfc<<22 = 0x3f000000)**; quads por truco de negación entera:
   `movs r1,#0x80; lsls r1,#0x18` = 0x80000000 y `adds` (sumar el
   bit de signo) → ±w_s/2, ±h_s/2. Vértices (sp+0x38..0x58):
   (−w/2,−h/2),(w/2,−h/2),(−w/2,h/2),(w/2,h/2) — **quad centrado
   IGUAL que §33.2**.
3. glEnableClientState ×2 (0x1ae9c) → glVertexPointer(2, GL_FLOAT,
   0, verts) 0x1aea8 → glTexCoordPointer(2, GL_FLOAT, 0, UVs)
   0x1aecc → glTranslatef(**x + w_s/2, y + h_s/2**, 0) 0x1aed8 →
   glDrawArrays(**GL_TRIANGLE_STRIP=5**, 0, 4) 0x1aeb4 →
   glDisableClientState ×2 0x1aec0. Sin texenv/blend/color propio.

### 35.4 CORRECCIÓN MAYOR — semántica del flag INVERTIDA (corrige §22.2.5 y la tabla de §34.5)

Prueba literal (bytes crudos de ambos pools): GL_DrawSubImage →
0x6db94 = **0x302**, 0x6db98 = **0x303**; GL_DrawSubImageEX →
0x6de3c = **0x302**, 0x6de40 = **0x303** (pool 0x6de28..0x6de50).
Constantes GL: GL_SRC_ALPHA = 0x302, **GL_ONE_MINUS_SRC_ALPHA =
0x303** (NO 0x305), GL_ONE = 1. Ramas idénticas en ambas funciones:

- **flag ≠ 0 → glBlendFunc(GL_SRC_ALPHA, GL_ONE) = ADITIVO**
- **flag == 0 → glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA) =
  NORMAL (alfa)**
- quirk m_fAlpha > 1.0f → (GL_ONE, GL_ONE_MINUS_SRC_ALPHA)
  (§22.2.5, se mantiene ✓)

§22.2.5 decía lo contrario ("flag != 0 → normal; flag = 0 →
aditivo") — CORREGIDO. Tabla del dispatcher RE-DERIVADA (supersede
§34.5 y el matiz de §22.2.5):

| mode | (argA, flag) | Blend DrawSubImage(EX) | Case argA en EX §33.3 | Resultado final |
|---|---|---|---|---|
| 0 | (0, 1) | (SRC_ALPHA, ONE) **ADITIVO** | 0: blanco×α, blend intacto | **ADITIVO** por flag |
| 2 | (7, 0) | (SRC_ALPHA, 1−SRC_ALPHA) normal | 7: RE-fija (SRC_ALPHA, ONE) + blanco×α | **ADITIVO** por argA=7 |
| otro | (0, 0) | normal | 0: blanco×α | **NORMAL**; invisible por α=0 |

Los DOS modos de efecto del dispatcher (0 y 2) renderizan ADITIVO,
por caminos distintos (flag en la capa sub-image; argA=7 en la capa
texture). El caso "otro" es el único normal (y queda invisible por
α=0). Esto también explica por qué el juego usa dos modos para el
mismo resultado: distinto camino de estado GL.

### 35.5 Hallazgo cross-lane: función SIN NOMBRE 0x6de90..0x6dffc (~364 B)

Entre GL_DrawImageEX (fin 0x6de90) y GL_DrawShadowImage (0x6e020)
hay una función SIN entrada dynsym (prologue push/sub en 0x6de90,
código real con bl largos f7ac, glTexEnvi 0x1aee4/glColor4f, pool
propio 0x6dffc..0x6e020). ÚNICOS callers (scan BL de todo .text):
**createDetailMiniMap 0x394e1** (0x39a18 y 0x39a36) — lane
MINIMAPA/MAPA, NO del carril efectos. El censo "sin nombre = 2"
(§32) era del carril: se mantiene para EFECTOS/PARTÍCULAS; se
reporta al COORD como 3ª función sin nombre del binario, a asignar
al lane de minimapa. Su pool usa las constantes 0x1401/0x1908/0xde1
(UPLOAD de textura) + 0x2801/0x2802/0x2803/0x812f (texparams) —
aspecto de "crear textura + draw de minimapa".

### 35.6 Estado

Cadena de dibujo del carril COMPLETA en ambas ramas y al nivel
insn: GRP_DrawImage 0x6964a → GL_DrawImage 0x6dba8 → GL_DrawSubImage
0x6da80 → GL_DrawTexture 0x6d178 → glDrawArrays; y GRP_DrawImageEX
0x69736 → GL_DrawImageEX 0x6de50 → GL_DrawSubImageEX 0x6dd00 →
GL_DrawTextureEX 0x6d288 → glDrawArrays. CORRECCIÓN MAYOR de §22.2.5
aplicada (35.4). Pendiente del hallazgo 35.5: nada en este carril
(reportado al COORD).

### 35.7 pow2 0x6c794 trazado insn-a-insn (29 B) — cierra el censo §32

Bit-smear clásico de next-power-of-2, verificado instrucción a
instrucción:

```
subs r0,#1              ; v-1 (0 → 0xffffffff, ver quirk)
lsrs r3,r0,#1; orrs r3,r0   ; smear 1
lsrs r2,r3,#2; orrs r3,r2   ; smear 2
lsrs r2,r3,#4; orrs r3,r2   ; smear 4
lsrs r2,r3,#8; orrs r3,r2   ; smear 8
lsrs r0,r3,#0x10; orrs r3,r0; adds r0,r3,#1; bx lr
```

= `next_pow2(v) = smear(v−1) + 1`. Callers (scan BL de .text):
0x6c8f4 y 0x6c900 = GL_MakeTexture §25.3 (w_pow2/h_pow2 ✓) y
**0x6deda/0x6dee2 = DENTRO de la función sin nombre 0x6de90 (§35.5)**
— refuerza que esa función sube texturas de minimapa (necesita
pow2 para el buffer RGBA). Con esto, la 2ª función "sin nombre"
del carril queda con nombre y semántica verificadas: `pow2`
(next power of two, u32). Censo §32: drawEffectObject 0x6776c
(trazado §20) + pow2 0x6c794 (trazado aquí) — AMBOS con trazo
completo; el carril no tiene ninguna función sin Nombre ni sin
trazar.

### 35.8 GRP_DrawSubImage 0x69618 (50 B) — trazado completo (hermano de GRP_DrawImage)

Firma: GRP_DrawSubImage(x, y, w, h, img, a, b, align, flag) —
r0-r3 (x/y/w/h) pasan INTACTOS por registro a GL_DrawSubImage
0x6da80; img = stack word 0 ([sp+0x28], gate `cmp img,#0`),
a/b/align = words 1-3 recopidas a [sp..sp+0xc], flag = BYTE en
[sp+0x38] → `subs/sbcs` (flag != 0) → [sp+0x10]. **Diferencia con
GRP_DrawImage §35.1**: aquí GRP_SetAlpha(0xff) 0x69230 se ejecuta
SIEMPRE al final (path normal y path img==0) — reset de α post-draw;
en GRP_DrawImage el SetAlpha(0xff) es SOLO el path de error img==0.
Verificado con fase0_verify.py (50 B, bl GRP_SetAlpha+GL_DrawSubImage).

### 31.4 Actualización del mapa de cobertura (tarde, rev. 28 — U-F0.31..U-F0.37)

Añadidos de hoy al mapa §31.2 (todos trazados insn-a-insn y
verificados con tools/fase0_verify.py):

| Función | Dirección | Estado |
|---|---|---|
| GL_DrawTextureEX | 0x6d288 | COMPLETO (§33, 523 insns) |
| GL_DrawImageEX | 0x6de50 | COMPLETO (§34, 32 insns) |
| GL_DrawSubImage | 0x6da80 | COMPLETO (§35.2, 296 B) |
| GL_DrawTexture | 0x6d178 | COMPLETO (§35.3, 272 B) |
| GL_DrawImage | 0x6dba8 | COMPLETO (§27.2/§35.1, 56 B) |
| GRP_DrawImage | 0x6964a | COMPLETO (§35.1, 30 B) |
| GRP_DrawSubImage | 0x69618 | COMPLETO (§35.8, 50 B) |
| pow2 | 0x6c794 | COMPLETO (§35.7, 29 B) |

Deudas §31.3: 31.3.1 y 31.3.2 CERRADAS (§33.6/§32). Restante:
sólo la nota de la función sin nombre 0x6de90 (§35.5, cross-lane
MINIMAPA — para el COORD). La línea vieja "Pendiente del carril:
GRP_DrawImageEX" de §20 queda CERRADA por §34. El carril queda SIN
funciones sin trazar en sus cadenas de dibujo y SIN hipótesis
abiertas: puerta del documento-maestro reforzada para el PIPELINE.

### 35.9 Re-verificación del dispatcher y de GRP_DrawImageEX (U-F0.40, post-CORRECCIÓN §35.4)

Con la semántica del flag corregida, re-verify sobre el binario:

- **drawEffectObject 0x6776c, switch de mode @0x677f4**: r2 =
  entry[+0x10]; mode==0 → flag=1 ([sp+8], default 0x677f2) +
  argA=0 (`movs r1,#0` @0x67800); mode==2 → flag=0 ([sp+8]=0
  @0x67806) + argA=7 (`movs r1,#7` @0x67808); otro → flag=0
  (@0x677fc-0x677fe) + argA=0. **Tabla §20.4/§21.2.4 CONFIRMADA
  1:1**: mode 0 → (0,1), mode 2 → (7,0), otro → (0,0). Con §35.4:
  mode 0 = ADITIVO por flag; mode 2 = ADITIVO por argA=7; otro =
  normal invisible (α=0). Coherente — los efectos del juego se
  dibujan ADITIVOS por cualquiera de los dos modos.
- **GRP_DrawImageEX 0x69736 (§21.2.1/§21.2.2 CONFIRMADAS)**:
  img==0 → `GRP_SetScale(img=0)` 0x69240 + `GRP_SetAlpha(0xff)`
  0x69230 + `GRP_SetFlipType(0)` 0x692a0 + return (reset triple);
  si no → argA = word de stack (ldm @0x6973c), flag = BYTE
  (ldrb @0x6973e) → `subs/sbcs` (flag≠0) → GL_DrawImageEX
  0x6de50 con (argA, flag) en [sp]/[sp+4] — casa 1:1 con la firma
  de §34.2.

### 35.10 Blindaje del loop de stun de drawUnitEffect (U-F0.41) + corrección del censo global de sin-dynsym

Re-traza de 0x5b5c0..0x5b630 (post-corrección U-F0.32), insn-a-insn:

- α = **255 − 100·stun**: `rsbs r0,r0,#0; muls r0,stun,r0;
  adds r0,#0xff` → GRP_SetAlpha 0x69230 @0x5b5ca ✓ (§27).
- Marco base @0x5b5e8: `GRP_DrawImage(r0=img=[combatEffectImg+0x3c],
  r1=x, r2=y−0x2d, r3=4, [sp]=1)` ✓ — align 4, flag 1.
- Loop k=0..3 (r4, `cmp #4` @0x5b62c):
  - `GRP_SetAlpha(stunEffectAlpha[stun*4+k])` @0x5b5fe — r2 = base +
    stun*16 + k*4, carga WORD (u32) ✓.
  - `GRP_DrawImage(img=[combatEffectImg+0x40],
    x = r7 + (s8)stunEffectCX[stun*4+k],
    y = (y−0x2d) + (s8)stunEffectCY[stun*4+k], 4, 1)` @0x5b628 —
    **detalle fino nuevo: CX/CY se cargan con `ldrsb` (BYTE CON
    SIGNO)** — las tablas stunEffectCX/CY (0x7d8b4/0x7d8a8) son s8[12],
    no u8; el port debe reproducir el signo. stunEffectAlpha (0x7d878)
    sigue siendo u32 (ldr).
- §27.2 queda BLINDADO contra la corrección U-F0.32: las tres
  llamadas son a GRP_DrawImage 0x6964a (no EX), con align=4 y
  flag=1 → por §35.4, el stun se dibuja ADITIVO (flag≠0).

**Corrección del censo global de funciones sin dynsym** (matiza
§35.5): las "sin nombre" del binario conocidas son **8**: las 2 del
carril (drawEffectObject 0x6776c y pow2 0x6c794, AMBAS trazadas
insn-a-insn), el helper de minimapa 0x6de90 (§35.5, lane MINIMAPA)
y las **5 primitivas de marco** 0x68f50/0x68f9e/0x68fd6/0x6906c/
0x690c8 (§11.4: wrappers de GL_FillRect, callers GRP_DrawBox/
GRP_FillBox/GRP_FillBorderBox — **lane RENDER-GRP/UI**, "solicitadas
para la matriz" desde rev. 8 y aún SIN fila). El COORD debe asignar
las 6 externas al carril (1 minimapa + 5 marco) en el documento-
maestro.

## §36 Familia GL de sombras y fill — CORTESÍA CROSS-LANE para RENDER (U-F0.42)

**Alcance**: tres funciones SIN-DYNSYM de la capa GL (nombres de trabajo,
todos verificados insn-a-insn hoy) que completan la familia de dibujo
junto a §33/§35. NO son del carril EFECTOS/PARTÍCULAS: se trazan como
cortesía para RENDER (el carril no deja deudas). Método: capstone Thumb +
pools verificados byte a byte + censo de `bl` con skipdata sobre .text
completo (0x1b058..0x718cc).

| Función (nombre de trabajo) | Dir | Tamaño | Callers |
|---|---|---:|---|
| GL_FillRect | 0x6d084 | 0xf4 B (244) | 43 × bl en 0x68f50..0x695f2 (primitivas de marco sin dynsym 0x68f50/0x68f9e/0x68fd6/0x6906c/0x690c8 + familia GRP_DrawBox/FillBox/FillBorderBox — lane RENDER-GRP/UI) |
| GL_DrawShadowTexture | 0x6d968 | 0x118 B (280) | 1: 0x6e112 (GL_DrawShadowImage) |
| GL_DrawShadowImage | 0x6e020 | 0x160 B (352) | 1: 0x45f50 (fuera del carril — lane MAPA/UNIDADES) |

### §36.1 GL_FillRect 0x6d084 (244 B) — fill de color puro, sin textura

Firma (observada): `GL_FillRect(int x, int y, int w, int h)` — r0=x,
r1=y, r2=w, r3=h.

- **y-flip**: `y' = SCRHEIGHT − h − y` — r3 = [0x79200] (ptr SCRHEIGHT,
  GOT ancla r4 = 0xce24 + pc @0x6d08c = **0x79eb4** ✓; slot
  0xfffff34c @0x6d158 → 0x79200), `subs r3,r5; subs r3,r1` @0x6d098-9a;
  `[sp] = y'` (int, luego i2f).
- **Vértices** (array en sp+0x10, GL_FLOAT ×2, stride 0, TRIANGLE_STRIP
  mode 5, first 0, count 4 — DrawArrays @0x6d140):
  - v0 = (x, y'+h) — [sp+0x10/0x14]: fadd(0.0·w, x_f) y fadd(y'_f, h_f)
  - v1 = (x+w, y'+h) — [sp+0x18/0x1c]: fadd(w_f, x_f); [sp+0x1c] = copia
  - v2 = (x, y') — [sp+0x20/0x24]: fmul(h_f, 0.0) + fadd con y'_f
  - v3 = (x+w, y') — [sp+0x28/0x2c]
  - Quirk aritmético: las coords x se computan como `fadd(fmul(w_f, 0.0), x_f)`
    y `fadd(w_f, x_f)` (mul por 0.0 inocuo) — no hay centrado ni escala.
- **Estado GL**: glEnable(GL_BLEND 0xbe2 @0x6d15c) + glEnableClientState
  (GL_VERTEX_ARRAY 0x8074 @0x6d160); glVertexPointer(2, GL_FLOAT
  0x1406 @0x6d164, 0, sp+0x10). Al salir: glDisableClientState +
  glDisable (orden inverso).
- **Color**: `glColor4f(*0x79e68, *0x79e6c, *0x79e70, *0x79e74)` —
  los 4 slots GOT del bloque m_fRed/m_fGreen/m_fBlue/m_fAlpha (mismo
  bloque que §35: 0x79e68=R, 0x79e6c=G, 0x79e70=B, 0x79e74=A), es decir
  **usa el color GL vigente**, sin tocar blending (sin glBlendFunc propio).
- **Sin glBindTexture niTexCoordPointer**: fill de color puro.

### §36.2 GL_DrawShadowTexture 0x6d968 (280 B) — quad paralelogramo de sombra

Firma: `GL_DrawShadowTexture(float x, float y, float w, float h, tex* t)`
— r0=x→[sp+8], r1=y→[sp+0xc], r2=w (FLOAT), r3=h (FLOAT), [sp+0x68] = t
(struct textura: word0 = id GL, word4 = ancho px, word8 = alto px).

- **UV**: `u = w / (float)t[4]`, `v = h / (float)t[8]` (fdiv 0x6f764;
  ui2f 0x6f518) — **computados de w/h, NO de img[+0xc]** (distinto de
  GL_DrawTexture §35). Array UV en sp+0x10: (0,v), (u,v), (0,0), (u,0).
- **w/2, h/2** por fmul ×0.5f (truco 0xfc<<22), floats r5/r6.
- **Vértices** (array en sp+0x30, negación float por +0x80000000 con
  `movs r2,#0x80; lsls r2,#0x18` + adds):
  - v0 = (−w/2, −h/2)
  - v1 = (+w/2, −h/2)
  - v2 = (h/2 − w/2, **K**), v3 = (w/2 + h/2, **K**)
    con **K = (float)((double)(h/2) × 0.2)** — f2d 0x6edb8, dmul 0x6ee6c,
    d2f 0x6f2dc; literal double 0.2 = **0x3FC99999_9999999A**
    (hi @0x6da68 = 0x3fc99999, lo @0x6da6c = 0x9999999a, verificado
    por bytes). K va a [sp] y [sp+0x44] (y de v2 y v3).
  - → **paralelogramo de sombra clásico**: skew de +h/2 en x y squash
    vertical 0.2 respecto al centro.
- **Estado GL**: glBindTexture(GL_TEXTURE_2D 0xde1 @0x6da74, t[0])
  @0x6da06; glEnableClientState(GL_VERTEX_ARRAY 0x8074 @0x6da78) +
  (GL_TEXTURE_COORD_ARRAY 0x8078 @0x6da7c); glVertexPointer(2, GL_FLOAT
  0x1406 @0x6da70, 0, sp+0x30); glTexCoordPointer(2, GL_FLOAT, 0,
  sp+0x10); glTranslatef(x + w/2, y + h/2, 0) @0x6da46; DrawArrays
  (TRIANGLE_STRIP 5, 0, 4) @0x6da50; glDisableClientState ×2 al salir.
- **Sin blending propio** (hereda el vigente) ni push/pop de matriz.

### §36.3 GL_DrawShadowImage 0x6e020 (352 B) — wrapper de alto nivel

Firma: `GL_DrawShadowImage(int x, int y, int w, int h, tex* img, int
align, int type, u8 blendflag)` — r0=x, r1=y, r2=w, r3=h; stack:
arg5=[sp+0x38]=img, arg6=[sp+0x3c]=align, arg7=[sp+0x40]=type,
arg8=[sp+0x44] (byte) = blendflag.

1. `scale = GL_GetScale()` 0x6ce98 @0x6e032; `w_s = f2iz(w·scale)`,
   `h_s = f2iz(h·scale)` (i2f 0x6f520 + fmul 0x6f5cc + f2iz 0x6f9c0).
2. `GRP_SetAlign(&x, &y, w_s, h_s, align)` — bl 0x6ccaa @0x6e06e,
   align = arg6 (5º arg por stack).
3. **y-flip**: y = [0x79200] − h_s − y (slot 0xfffff34c, mismo patrón).
4. `glPushMatrix` 0x1af14 @0x6e082; glEnable(GL_TEXTURE_2D 0xde1
   @0x6e160) + glEnable(GL_BLEND 0xbe2 @0x6e164) @0x6e086-8e.
5. **Selección de blending** @0x6e092-0xb4 (glBlendFunc PLT 0x1adf4):
   - `fcmpge(m_fAlpha, 1.0f)` 0x6f998 (m_fAlpha via GOT 0xffffffc0 →
     **&m_fAlpha = 0x79e74**): si α ≥ 1.0 → **glBlendFunc(GL_ONE,
     GL_ONE_MINUS_SRC_ALPHA)** (quirk: premultiplicado, no documentado antes);
   - si α < 1.0: arg8 (byte) ≠ 0 → **glBlendFunc(GL_SRC_ALPHA 0x302
     @0x6e16c, GL_ONE)** = ADITIVO; arg8 == 0 → **glBlendFunc(0x302,
     GL_ONE_MINUS_SRC_ALPHA 0x303 @0x6e170)** = NORMAL.
6. **Selección de color** por `case_uqi` 0x6e990 @0x6e0cc (type = arg7,
   `cmp #7; bhi 0x6e0f8` — si type > 7 se salta glColor4f POR COMPLETO,
   quirk). Tabla inline en 0x6e0d0 (base = lr alineado): bytes
   **`0d 04 04 0d 04 04 09 09`** (verificados) →
   - cases 0,3 → 0x6e0ea: **glColor4f(1.0, 1.0, 1.0, m_fAlpha)**
     (blanco, sin tocar blend — hereda el del paso 5);
   - cases 1,2,4,5 → 0x6e0d8: **glColor4f(*0x79e68, *0x79e6c,
     *0x79e70, m_fAlpha)** (color GL vigente R/G/B/A);
   - cases 6,7 → 0x6e0e2: **glBlendFunc(GL_SRC_ALPHA, GL_ONE) ADITIVO
     FORZADO** + glColor4f(1.0, 1.0, 1.0, m_fAlpha).
7. `GL_DrawShadowTexture(x_f, y_f, w_f, h_f, img)` bl 0x6d968 @0x6e112
   (x/y convertidos i2f en el momento; w/h ya float de [sp+0xc/0x10];
   img = arg5).
8. **Cola** (0x6e116-0x152): glDisable(GL_BLEND) + glDisable(GL_TEXTURE_2D)
   (lits 0x6e164/0x6e160); glPopMatrix 0x1af20; glColor4f(R,G,B,m_fAlpha)
   (restauración del color); **GRP_SetAlpha(0xff)** bl 0x6cda0 @0x6e134;
   bl 0x6cea8(0) @0x6e13a; **GRP_SetScale(1.0f)** bl 0x6ce88 @0x6e142
   (truco 0xfe<<22); bl 0x6cec8(0) @0x6e148; y **glBlendFunc(GL_SRC_ALPHA,
   GL_ONE_MINUS_SRC_ALPHA)** final @0x6e150 (lits 0x6e16c/0x6e170) —
   restaura el blend por defecto de la capa.

**Notas cross-lane**: (a) los helpers de estado llamados en la cola —
0x6cda0 (GL_SetAlpha), 0x6ce88 (GL_SetScale), 0x6cea8 (GL_SetRotate),
0x6cec8 (GL_SetFlipType) y 0x6ccaa (GRP_SetAlign) — resueltos y
censados en §36.4 (nombres §21/§22.4). (b) El caller 0x45f50
de GL_DrawShadowImage está fuera del carril: es **drawObjectShadow
0x45f10** (dynsym, PORTADA en objdraw.c) — ver §36.4. (c) El
censo global sin-dynsym de §35.10 (8 funciones) NO incluye estas tres
ni los helpers: son descubrimientos de hoy; el bloque GL del carril
queda SIN hipótesis abiertas (los helpers quedaron resueltos en
§36.4 con nombres de §22.4).

### §36.4 Accesores de estado GL/GRP — U-F0.43/44 (CONSULTA cruzada con §21/§22)

CORRECCIÓN de esta misma sección (rev. 34): la primera versión de §36.4
etiquetó 0x6cea8 como "GL_SetFlipType" y 0x6cec8 como "unknown". §22.4 ya
tenía el mapa resuelto y manda: **0x6cea8 = GL_SetRotate**
(m_fRotateValue f32 = **0x1ec1a8**, slot 0x79e7c) y **0x6cec8 =
GL_SetFlipType** (m_eFlipType = **0x1ec1a4**, slot 0x79e80). La evidencia
nueva de hoy CONFIRMA §22.4: `movs r0,#4/5; bl 0x6cec8` inmediatamente
antes de `bl GRP_DrawImageEX 0x69736` @0x4f7d4/0x4f802 (tipo de dibujo
0..7 → los case_uqi de §33.7/§36.3), reset a 0 en las colas de
GL_DrawImageEX/GL_DrawShadowImage, y wrappers de 6 bytes 0x692a0 (set) /
0x692a8 (get) — coherente con "GRP_SetFlipType" de §21/§35.9.

Tabla de accesores de 10 bytes (`02 4b 7b 44 1b 68 (18|10) (60|68) 70 47`
= ldr r3,[pc,#8]; add r3,pc; ldr r3,[r3]; str/ldr r0,[r3]; bx lr) con
nombres de §22.4 + censos de callers de hoy:

| Función | Nombre (§22.4) | Slot GOT | Global | Callers (censo hoy) |
|---|---|---|---|---|
| 0x6ce88 | GL_SetScale | 0x79e78 | m_fScaleValue 0x1ec1ac | 7: 0x6925c, 0x6c4a4, 0x6c58e, 0x6c666, 0x6c746, 0x6de12, 0x6e142 |
| 0x6ce98 | GL_GetScale | 0x79e78 | m_fScaleValue | 2: 0x6dd14, 0x6e032 |
| 0x6cea8 | GL_SetRotate | 0x79e7c | m_fRotateValue 0x1ec1a8 | 2 (colas 0x6de0a, 0x6e13a, valor 0) |
| 0x6ceb8 | (get rotate) | 0x79e7c | m_fRotateValue | 0 directas |
| 0x6cec8 | GL_SetFlipType | 0x79e80 | m_eFlipType 0x1ec1a4 | 9: 0x4f7d4(4), 0x4f802(5), 0x4f836, 0x4fce4, 0x4fd20, 0x4fd5e, 0x692a2, 0x6de18, 0x6e148 |
| 0x6ced8 | GL_GetFlipType | 0x79e80 | m_eFlipType | 2: 0x692aa (wrapper), 0x6d296 |

Aportaciones NUEVAS de hoy (no cubiertas por §21/§22):

- **GL_SetAlpha 0x6cda0, detalle de clamps**: `cmp a,#0xff; bgt →
  m_fAlpha = 1.0f` (sin dividir); clamp negativo a 0 (`mvns/asrs
  #0x1f/ands`); resto `m_fAlpha = (float)a / 255.0f` (divisor
  0x437f0000 @0x6cdc8) — **m_fAlpha ∈ [0.0, 1.0]**; el
  `fcmpge(m_fAlpha, 1.0f)` de §36.3 paso 5 es "alpha a tope".
- **GL_GetAlpha 0x6cdf0** (lee 0x1ec1bc crudo) y **GetAlphaInt 0x6cdd0**
  = `f2iz(m_fAlpha × 255.0f)` (lit 0x437f0000 @0x6cdec) — helpers sin
  dynsym nuevos para RENDER.
- **GL_ResetState 0x6c820** (nuevo, 0x5c B hasta pool 0x6c878): ceroea
  m_fRed (0x79e68), m_fGreen (0x79e6c), m_fBlue ← **1.0f** (0x79e70),
  m_fAlpha ← 0 (0x79e74), m_fScaleValue ← 0 (0x79e78), m_eFlipType ← 0
  (0x79e80) — el pool 0x6c878..0x6c8a4 (con los hits 0x6c890/94/98 de
  slots 0x79e78/7c/80) pertenece a ESTA función. Al final llama a
  GL_ResizeSurface 0x6c7b0 con **(r0 = *(slot 0x79BF8 → 0xd9a66
  SKILL_HIT_DATA), r1 = SCRHEIGHT (slot 0x79200 → 0x1ec18c), r2 =
  *(slot 0x79BF4 → 0xd9ed4 MOVING_DATA), r3 = *(slot 0x79BFC → 0xda8ac
  VIEW_DATA))** — CORRECCIÓN rev. 37: las direcciones 0x791F8/0x791FC
  de la rev. 34 eran erróneas (sólo el caller JNI 0x1b2f0 usa
  0x791F4/0x791F8→SCRWIDTH/0x791FC). HIPÓTESIS: los blobs de skill se
  acceden con offset +4 en todo el código (u158), la word 0 de cada
  uno estaría reservada y el runtime escribiría ahí dims de superficie;
  por verificar en el lane COMBATE/SKILLS (quién escribe 0xd9a66/
  0xd9ed4/0xda8ac +0). El patrón verificado de GL_ResizeSurface es
  (w, h, vp_w, vp_h) con (w,h,w,h) en 0x6e24a.
- **Caller de GL_DrawShadowImage identificado**: 0x45f50 está en
  **drawObjectShadow 0x45f10** (dynsym real, PORTADA en objdraw.c —
  contract_map.md §211: GRP_SetColor(0); GRP_SetAlpha(0x7d)). Refina
  §36.3(b): no es solo "lane MAPA/UNIDADES" — es una función ya portada
  que consume el trazado de hoy.
- Regla de método (ya enunciada en §22.4, re-confirmada hoy): `LDR
  literal` usa PC ALINEADO; `ADD rX,pc` usa PC = insn+4 SIN alinear.

Con esto, las HIPÓTESIS de §36.3(a) quedan RESUELTAS por §22.4 +
evidencia de hoy; el carril EFECTOS/PARTÍCULAS sigue sin hipótesis
abiertas propias.

### §36.5 GL_ResizeSurface 0x6c7b0 (70 B) — U-F0.45 (cortesía cross-lane, RENDER)

SIN-DYNSYM. Firma observada: `(int w_ortho, int h_ortho, int vp_w, int
vp_h)` — r0→r5, r1→r6, r2→r7, r3→[sp+0xc]. 8 callers: 0x1b312, 0x1b36e
(zona JNI init: slots 0x791F4→0x1ec1a0, 0x791F8→SCRWIDTH 0x1ec190,
0x791FC→0x1ec19c), 0x230ba, 0x39790, 0x398f0, 0x39a06, 0x6c870
(GL_ResetState §36.4), 0x6e252 — este último pasa el patrón verificado
**(w, h, w, h)** (ldr r2,[r5]; ldr r3,[r6]; r0=r2; r1=r3 @0x6e24a-52).

1. `glMatrixMode(GL_PROJECTION 0x1701 @0x6c810)` + `glLoadIdentity`.
2. `glOrthof(0.0f, (float)w_ortho, 0.0f, (float)h_ortho, −1.0f, 1.0f)`
   — near = **−1.0f = 0xbf800000 @0x6c814** (por stack), far = 1.0f
   (truco 0xfe<<22); w/h convertidos con __aeabi_i2f.
3. `glViewport(0, 0, vp_w, vp_h)`.
4. `glMatrixMode(GL_MODELVIEW 0x1700)` (truco movs r0,#0xb8; lsls #5)
   + `glLoadIdentity`.
5. **`glBlendFunc(GL_SRC_ALPHA 0x302 @0x6c818, GL_ONE_MINUS_SRC_ALPHA
   0x303 @0x6c81c)`** — ESTE es el blend por defecto de la capa que
   restauran las colas de GL_DrawShadowImage (§36.3 paso 8) y
   GL_DrawImageEX; queda anclado a su escritor.

Con §36.1-§36.5 el bloque GL de la capa de dibujo queda completo para
RENDER: ResetState → ResizeSurface → (SetScale/GetScale/SetRotate/
SetFlipType/SetAlpha/GetAlpha/GetAlphaInt/SetColor) → familia de dibujo
(FillRect, DrawTexture, DrawSubImage, DrawImageEX/DrawSubImageEX,
DrawShadowTexture, DrawShadowImage, GRP_Draw*).

### §36.6 GL_SetColor 0x6ce00 (74 B) + helper 0x4f768 identificado — U-F0.46

**GL_SetColor(u32 c 0xRRGGBB)** — SIN-DYNSYM, 74 B: `R = ((c>>16)&0xff)/
255.0f → *GOT[0x79e68] (m_fRed 0x1ec1b8)`, `G = ((c>>8)&0xff)/255.0f →
*GOT[0x79e6c] (m_fGreen)`, `B = (c&0xff)/255.0f → *GOT[0x79e70]
(m_fBlue)` — literales 0xd04e/0xd03c/0xd02a @0x6ce50/54/58, α NO se toca.
CONFIRMA la fórmula de §22.4 insn-a-insn. Callers (censo): wrapper
GRP_SetColor 0x69228→0x6922a y 0x622b8 (cross-lane). Con esto la familia
de accesores de §36.4 queda con trazo propio completo.

**Trío de helpers SIN dynsym de gamePlayingPaint 0x55f80** (llamados
consecutivamente desde 0x56410/0x5641a/0x5641e): **0x4fc64 (0x1a8 B) →
0x4f768 (0x188 B) → 0x4f8f0**, todos dibujan con GRP_DrawImage/EX y
fijan GL_SetFlipType (0x4fce4/0x4fd20/0x4fd5e en 0x4fc64; 4/5/3/7 en
0x4f768). **0x4f768 — detalle**: único caller 0x5641a DENTRO de
**gamePlayingPaint 0x55f80** (dynsym, PORTADA en hud.c). Estructura observada (trazo ligero, trazo completo → lane
HUD/UI): dibuja iconos de estado sobre la base r7+0xfc (struct de
unión/HUD): `GRP_DrawImage 0x6964a(img=[r7+0xfc+0x20], 0x50,
[r5]−0x50, 4, 1)` + serie condicional por bytes de estado (s8 ldrsb,
cmp #4/#2/#6) que fija `GL_SetFlipType(4/5/3/7)` y llama
`GRP_DrawImageEX 0x69736` con args por stack. Es el CONSUMIDOR real de
los flip-types 3/4/5 del dispatcher (§21): los estados dibujan iconos
girados/volteados según tipo. Nota para el COORD en SUBSISTEMAS.md.

### §36.7 REFINAMIENTO de §35.4: la regla de blending es de 3 ramas y es FAMILIAR (U-F0.49)

Barrido de `blx fcmpge 0x6f998` + `blx glBlendFunc 0x1adf4` en la zona
GL (0x6c700..0x6e200): el par aparece en **GL_DrawSubImage 0x6da80
(@0x6dad8/0x6daf6), GL_DrawTexture 0x6d178 (@0x6dc30/0x6dc4e),
GL_DrawSubImageEX 0x6dd00 (@0x6dd86/0x6dda0) y GL_DrawShadowImage
0x6e020 (@0x6e09c/0x6e0b4)** — verificado insn-a-insn en los cuatro:
el bloque es IDÉNTICO byte a byte en estructura:

```
if (m_fAlpha >= 1.0f)            glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
else if (flag != 0)              glBlendFunc(GL_SRC_ALPHA, GL_ONE);          // aditivo
else                             glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // normal
```

(la rama α≥1.0 va ANTES del flag y tiene prioridad; flag en
[sp+0x18]/[sp+0x1c] según función; m_fAlpha via GOT 0xffffffc0 →
0x79e74; literales 0x302/0x303 en los pools de cada función).

**Consecuencia para §35.4 y §22.2.5 (dispatcher)**: la semántica
flag≠0 → ADITIVO sólo aplica con **m_fAlpha < 1.0**; con alpha a tope
(SetAlpha(255) → m_fAlpha = 1.0) el blend es SIEMPRE
(GL_ONE, GL_ONE_MINUS_SRC_ALPHA) sea cual sea el flag. Los combos del
dispatcher (modo 0 → flag=1, modo 2 → argA=7) dibujan aditivo SOLO si
el efecto tiene α<1; a α plena usan el blend premultiplicado. NOTA:
ERRATA caveat — **GL_DrawImage 0x6dba8 y GRP_DrawImage 0x6964a NO tienen
bloque propio de blend** (0 hits de fcmpge/glBlendFunc en
0x6dba8..0x6dc08): heredan el blend vigente, así que el stun (§35.10,
dibujado vía GRP_DrawImage con α variable) NO re-selecciona blend por
sí mismo — la selección ocurre en las funciones de la familia EX que
SÍ tienen el bloque.

§35.4 queda REFINADO (no invalidado): sus dos ramas de flag son el caso
α<1; la tabla de pools 0x6db94/98 (DrawSubImage) y 0x6de3c/40 (EX)
sigue válida; se añade la rama α≥1.0 (lits @0x6db94/98 también la
cubren: 0x6db94=0x302, 0x6db98=0x303, con GL_ONE inline por movs r0,#1).

## 36.8 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 40) — U-F0.50: REVISIÓN de §33 GL_DrawTextureEX 0x6d288 — blend §36.7 verificado + CORRECCIONES (tabla flip, UVs, env colors .bss)

Pregunta que motiva (seguimiento de §36.7): EX no tiene bloque
fcmpge(m_fAlpha,1.0)+glBlendFunc propio (censo 0 hits) — ¿cómo gestiona
el blending? Respuesta insn-a-insn re-trazando toda la función
(0x6d288..0x6d930, 523 insns confirmadas) y resolviendo AMBAS tablas de
salto con la fórmula exacta de los trampolines:

- **case_uhi 0x6e9a4**: destino = (lr tras bl, alineado &~1) + halfword·2.
- **case_uqi 0x6e990**: destino = (lr tras bl, alineado &~1) + byte·2.

### 36.8.1 Switch 1 (argA) — modo de color/mezcla, tabla @0x6d36c (CORRECCIÓN a §33.3)

`bl 0x6e9a4` @0x6d368 → lr = 0x6d36c, tabla @0x6d36c =
`f6 01 99 01 08 00 77 00 99 01 99 01 f2 01 f2 01` (halfwords). Destinos:

| argA | dest | configuración |
|---|---|---|
| 0 | 0x6d758 | **blanco**: glColor4f(1.0, 1.0, 1.0, m_fAlpha) (GOT−0x40→0x1ec1bc). SIN glBlendFunc: hereda el estado del caller |
| 1/4/5 | 0x6d69e | **color GL vigente**: r0..r3 = [GOT−0x4c/−0x48/−0x44/−0x40] = m_fRed/m_fGreen/m_fBlue/m_fAlpha (0x79e68/6c/70/74 → 0x1ec1b8/b4/b0/bc) → glColor4f (tail 0x6d766) |
| 6/7 | 0x6d750 | **aditivo forzado**: glBlendFunc(GL_SRC_ALPHA 0x302 lit@0x6d934, GL_ONE inline) y cae al caso 0 (blanco×α) |
| 2 | 0x6d37c | **COMBINE 2 unidades** (ver 36.8.2) |
| 3 | 0x6d45a | **COMBINE 4 unidades** (ver 36.8.3) |
| >7 | 0x6d364→0x6d76a | sin config extra |

Respuesta a la pregunta de blend: EX modula SIEMPRE por glColor4f
(blanco×α o color GL) o por glTexEnvfv(GL_TEXTURE_ENV_COLOR) en los
modos COMBINE; el ÚNICO glBlendFunc que emite es el aditivo de 6/7, y
NO lo restaura (la cola 0x6d8ca.. sólo desactiva client states y
unidades). El reset lo hace el CALLER: GL_DrawSubImageEX 0x6dd00, tras
`bl 0x6d288` @0x6ddd4, ejecuta glDisable(GL_BLEND 0xbe2/GL_TEXTURE_2D)
→ glPopMatrix → glColor4f(restore) → SetAlpha(0xff) 0x6cda0 →
SetRotate(0) 0x6cea8 → SetScale(1.0f) 0x6ce88 → SetFlipType(0) 0x6cec8
→ **glBlendFunc(0x302, 0x303)** @0x6de20. Mismo patrón de cola que la
familia §36.3. → §36.7 queda COMPLETO: la regla de 3 ramas vale para
la familia DrawSubImage/DrawTexture/DrawSubImageEX/DrawShadowImage, y
EX añade la vía argA (0/1/4/5 heredan, 6/7 fuerzan aditivo transitorio,
2/3 COMBINE).

### 36.8.2 argA=2 — pipeline COMBINE de 2 unidades (0x6d37c..0x6d458)

1. Copia 4 words de **0x77A7C (literal pool fin de texto)** → sp+0x40
   (lit 0xa6f6 @0x6d6c8 + pc 0x6d386; `ldm r2!,{r0,r1,r4}` + `ldr r2,[r2]`
   @0x6d386-0x6d390). [CORREGIDO — B-F4.2 rev. 120: la dirección era un
   error aritmético de esta sección — 0x6d386 + 0xa6f6 = **0x77A7C**, NO
   0x11A07C; escaneo exhaustivo del texto (literales, movw/movt, add-pc
   inverso) da 0 referencias a 0x11A07C, que no existe como dato
   referenciado. Valores crudos verificados: 0x77a7c/7c80/7c84 =
   0x3f800000 (**1.0, 1.0, 1.0**) y 0x77a88 = 0x3f000000 (**0.5**) →
   GL_TEXTURE_ENV_COLOR = {1,1,1,0.5}, CONSTANTES ESTÁTICAS del pool.
   La HIPÓTESIS del init runtime queda DISUELTA: no hay escritor
   porque no hace falta.]
2. Unidad activa (unit0): glTexEnvi(0x2300, GL_TEXTURE_ENV_MODE
   0x2200, **GL_COMBINE 0x8570**); COMBINE_RGB 0x8571 = **GL_INTERPOLATE
   0x8575**; SRC0_RGB 0x8580 = GL_TEXTURE 0x1702; SRC1_RGB 0x8581 =
   GL_CONSTANT 0x8576; SRC2_RGB 0x8582 = GL_CONSTANT; COMBINE_ALPHA
   0x8572 = **GL_REPLACE 0x1e01**; SRC0_ALPHA 0x8588 = GL_TEXTURE;
   glTexEnvfv(0x2300, GL_TEXTURE_ENV_COLOR 0x2201, sp+0x40).
   (Constantes verificadas contra cabecera GL del entorno x11root.)
3. glActiveTexture(**GL_TEXTURE1 0x84c1**); glEnable(GL_TEXTURE_2D);
   glBindTexture(GL_TEXTURE_2D, img[0]) — img en unit1; unit0 SIN bind
   propio (usa el que dejara el caller — **RESUELTA u-BM5.22, ya no es
   hipótesis**: censo BLX propio del PLT de glActiveTexture 0x1aefc =
   exactamente 8 llamadas — 4 dentro de EX @0x6d3f2/0x6d4f4/0x6d560/
   0x6d5f4 y 4 en la cola @0x6d8f6/0x6d902/0x6d90e/0x6d91a, que
   desactiva GL_TEXTURE_2D en unidades 1-3 y RESTAURA GL_TEXTURE0
   0x84c0 @0x6d91a; en 0x6d288..0x6d3dc NO hay ningún glBindTexture —
   luego unit0 muestrea la textura bound por el caller y el invariante
   "unidad activa = GL_TEXTURE0" se mantiene entre llamadas).
4. Unit1: COMBINE; COMBINE_RGB = **GL_DOT3_RGB 0x86ae**; SRC0_RGB =
   **GL_PREVIOUS 0x8578**; SRC1_RGB = **GL_PRIMARY_COLOR 0x8577**;
   COMBINE_ALPHA = GL_REPLACE; SRC0_ALPHA = GL_PREVIOUS.
5. glColor4f(**0.646, 0.794, 0.557, 0.5**) (lits 0x3f256042/0x3f4b4396/
   0x3f0e978d @0x6d710/14/18 + 0.5f inline) = color primario fijo que
   consume el DOT3 (SRC1).

### 36.8.3 argA=3 — pipeline COMBINE de 4 unidades (0x6d45a..0x6d69c)

Tres arrays de env-color [CORREGIDO — B-F4.2 rev. 120: mismas erratas
de dirección que §36.8.2 — las dos fuentes son del literal pool]:
A = 4 words de **0x77A7C = {1.0, 1.0, 1.0, 0.5}** → sp+0x20; B = 4
words de **0x77A8C = {1.2, 1.0, 0.8, 1.0}** → sp+0x30 (lit 0xa616 +
pc 0x6d466 → 0x6d466 + 0xa616 = 0x77A7C; segundo bloque vía
`adds r3, #0x10` @0x6d474 → 0x77A8C; crudos 0x3f99999a/0x3f800000/
0x3f4ccccd/0x3f800000 verificados);
C = [0.0, 0.0, 0.0, 1.0] montado inline en sp+0x40 (@0x6d486..0x6d498).

1. Unit0: idéntico al paso 2 de argA=2 (INTERPOLATE TEXTURE×CONSTANT,
   α REPLACE/TEXTURE), glTexEnvfv(..., A).
2. AT(GL_TEXTURE1) + glEnable + glBindTexture(img); unit1: COMBINE,
   COMBINE_RGB = DOT3_RGB (SRC0=PREVIOUS, SRC1=PRIMARY_COLOR),
   COMBINE_ALPHA = REPLACE, SRC0_ALPHA = PREVIOUS.
3. glColor4f(0.646, 0.794, 0.557, **0.5**).
4. AT(**GL_TEXTURE2 0x84c2**) + enable + bind(img); unit2: COMBINE;
   COMBINE_RGB = **GL_MODULATE 0x2100**; COMBINE_ALPHA = REPLACE;
   glTexEnvfv(..., B); SRC0_RGB = GL_CONSTANT (OPERAND0_RGB 0x8590 =
   GL_SRC_COLOR 0x300); SRC0_ALPHA = PREVIOUS (OPERAND0_ALPHA 0x8598 =
   GL_SRC_ALPHA 0x302); SRC1_RGB = PREVIOUS (OPERAND1_RGB 0x8591 =
   GL_SRC_COLOR).
5. AT(**GL_TEXTURE3 0x84c3**) + enable + bind(img); unit3: COMBINE;
   COMBINE_RGB = **GL_INTERPOLATE**; COMBINE_ALPHA = REPLACE;
   glTexEnvfv(..., **C**); SRC0_RGB = TEXTURE (op SRC_COLOR);
   SRC0_ALPHA = PREVIOUS (op SRC_ALPHA); SRC1_RGB = PREVIOUS (op
   SRC_COLOR); SRC2_RGB = GL_CONSTANT (OPERAND2_RGB 0x8592 =
   GL_ONE_MINUS_SRC_ALPHA 0x303).

img queda enlazada en unidades 1, 2 y 3. La unidad 0 sigue sin bind
propio (HIPÓTESIS: textura heredada del caller, consumida por el
INTERPOLATE unit0 vía SRC0=TEXTURE).

### 36.8.4 Cola común y limpieza por argA (0x6d8ca..0x6d930) — §33.5 CONFIRMADA con detalle

glDrawArrays(GL_TRIANGLE_STRIP 5, 0, 4) @0x6d8d0 →
glDisableClientState(0x8074) + (0x8078) → limpieza por argA:
- 0/4/5/6/7: nada más.
- 1: glTexEnvi(0x2300, 0x2200, GL_MODULATE 0x2100) @0x6d92a.
- 2: AT(GL_TEXTURE1) + glDisable(GL_TEXTURE_2D) + AT(**GL_TEXTURE0**
  0x84c0 lit@0x6d964) + glTexEnvi(..., GL_MODULATE).
- 3: AT(T1)+Disable, AT(T2)+Disable, AT(T3)+Disable, AT(GL_TEXTURE0),
  glTexEnvi(..., GL_MODULATE).

### 36.8.5 Switch 2 (flip) — tabla @0x6d778 (CORRECCIÓN MAYOR a §33.4/§34.4)

`bl 0x6e990` @0x6d774 → lr = 0x6d778, tabla @0x6d778..0x6d77f =
`04 13 22 31 44 58 6e 8b` (8 bytes). Destinos (todos código válido):

| flip | dest | transformación (dx = w·escala·0.5, dy = h·escala·0.5 = [sp+8]) |
|---|---|---|
| 0 | 0x6d780 | glTranslatef(x+dx, y+dy, 0) |
| 1 | 0x6d79e | glTranslatef(x+dx, y+dy, 0); glRotatef(180, 0, 1, 0) |
| 2 | 0x6d7bc | glTranslatef(x+dx, y+dy, 0); glRotatef(180, 1, 0, 0) |
| 3 | 0x6d7da | glTranslatef(x+dy, y+dy−dx, 0); glRotatef(90, 0, 0, −1) |
| 4 | 0x6d800 | glTranslatef(x+dx, y+dy, 0); glRotatef(180, 0, 0, 1) |
| 5 | 0x6d828 | glTranslatef(x+dy, y+dy−dx, 0); glRotatef(270, 0, 0, −1) |
| 6 | 0x6d854 | ídem flip 5; + glRotatef(180, 0, 1, 0) (cae @0x6d882) |
| 7 | 0x6d88e | ídem flip 5; + glRotatef(180, 1, 0, 0) (cae @0x6d8bc) |

Ángulos por literal: 90.0 = 0x42b40000 @0x6d93c, 180.0 = 0x43340000
@0x6d940, 270.0 = 0x43870000 @0x6d944; eje −1.0 = 0xbf800000 @0x6d948;
1.0 inline (movs 0xfe; lsls 0x16). fadd 0x6f388 / fsub 0x6f384;
x=[sp+0], y=[sp+4], dy=[sp+8].

**CORRECCIÓN §33.4/§34.4**: el supuesto `ldrh r6,[r5,#0x1a]` @0x6d77e
NO ES CÓDIGO: son los bytes 6-7 (0x6e, 0x8b) de la tabla case_uqi
(decodificación errónea por arrancar capstone dentro de la tabla). Los
8 destinos caen en código válido y flip 0 = fadd(x,dx)/fadd(y,dy) sin
ninguna lectura del struct imagen. La conclusión de §34.4 "el struct
imagen NO tiene campo +0x1a" sigue en pie (ahora sin NINGÚN lector);
el quirk y su HIPÓTESIS de escritor quedan ELIMINADOS (el fuente
simplemente sumaba dy). §25.3 sin cambios.

### 36.8.6 UVs (CORRECCIÓN a §33.2)

Stores @0x6d30e..0x6d320: [sp+0x50]=u0, [sp+0x54]=v0, [sp+0x58]=u1,
[sp+0x5c]=v0, [sp+0x60]=u0, [sp+0x64]=v1, [sp+0x68]=u1, [sp+0x6c]=v1 →
array secuencial **(u0,v0),(u1,v0),(u0,v1),(u1,v1)** contra vértices
(−dx,−dy),(+dx,−dy),(−dx,+dy),(+dx,+dy) = mapeo rectangular directo
TL/TR/BL/BR (§33.2 listaba el orden invertido en v).

### 36.8.7 Estado U-F0.50

§33 REVISADA: la hipótesis (a) (escritor runtime de 0x11A07C/0x11A08C)
fue DISUELTA en B-F4.2 rev.120 (constantes estáticas del pool); la (b)
(textura de unit0 heredada del caller) queda **RESUELTA con censo
BLX propio u-BM5.22** (ver §36.8.2 paso 3: 8 llamadas glActiveTexture,
ningún glBindTexture en unit0 dentro de EX, cola restaura GL_TEXTURE0).
Cadena
caller única confirmada por barrido bl: GRP_DrawImageEX 0x69736 →
GL_DrawImageEX 0x6de50 → GL_DrawSubImageEX 0x6dd00 → **0x6d288**
(único caller @0x6ddd4). Helper de conversión t[4]/t[8]:
__aeabi_ui2f 0x6f518 (variante junto a i2f 0x6f520). Carril
EFECTOS/PARTÍCULAS: §1-§36.8 sin hipótesis abiertas propias.

## 36.9 Verificación [C04] (2026-12-15, tarde, BRAVO, rev. 41) — U-F0.51: HIPÓTESIS word0 de los blobs de skill REFUTADA (cortesía cross-lane COMBATE/SKILLS)

Cierra la HIPÓTESIS anotada en §36.4/U-F0.47 ("word 0 de los blobs
SKILL_HIT_DATA 0xd9a66 / MOVING 0xd9ed4 / VIEW 0xda8ac reservada; el
runtime escribiría ahí dims de superficie"). Método, dos barridos
globales sobre .text completo (0x1b058..0x718cc, capstone + rastreador
de registros con propagación correcta de DEREF y limpieza en cada
reescritura):

1. **Escrituras vía slots**: patrón ldr-lit → add pc → ldr [rX]
   (deref de slot GOT) seguido de str/strb/strh sobre el puntero
   resultante, para slots 0x79BF4/0x79BF8/0x79BFC: **0 resultados** en
   todo .text. (Una primera pasada dio 5 falsos positivos —
   0x57d28/0x57d44 en updateSkill 0x57bc5, 0x5ce06/0x5cf34/0x5cf62/
   0x5cf68 en updateBossUnit 0x5cd69 — por no limpiar el mapa DEREF;
   el rastreador corregido los descarta: ninguno escribe sobre la base
   de blob.)
2. **ADR directo a las bases**: ningún `add rX, pc` de todo .text
   calcula 0xd9a66/0xd9ed4/0xda8ac. Las bases SOLO se alcanzan deref
   de los slots (solo lecturas).

Además: los tres blobs viven en **.data** (escribible, flags 3), y sus
word0 son **dato estático NO nulo** en el fichero:

| blob | word0 | bytes +4..+11 |
|---|---|---|
| 0xd9a66 SKILL_HIT | 0x0050000f | 03 00 00 00 00 00 28 00 |
| 0xd9ed4 MOVING | 0xff000303 | ff ff ff ff ff ff ff ff |
| 0xda8ac VIEW | 0xff010100 | ff ff ff ff ff ff ff ff |

**Conclusión**: word0 NO está reservada ni se escribe en runtime — es
configuración estática (posible cabecera/par de constantes; p.ej.
0x303/0x302 recuerdan a pares glBlendFunc, a interpretar por la lane
COMBATE/SKILLS). Los accesos u158 con +4 simplemente empiezan donde
empieza la tabla útil. HIPÓTESIS CERRADA: refutada. Nota para el
COORD: el hallazgo transfiere la explicación de word0 a la lane
COMBATE/SKILLS como dato estático, sin deuda para el port.

Queda en pie la ÚNICA hipótesis abierta del bloque GL: escritor
runtime de los arrays .bss 0x11A07C/0x11A08C (env colors de GL_Draw
TextureEX modos 2/3, §36.8.2/3) — la init genérica que los rellena no
es localizable por ADR/literal (barridos de §36.8 y U-F0.51).

## 36.10 Verificación [C04] (2026-12-15, tarde, BRAVO, rev. 42) — U-F0.52: env colors .bss de EX — EX es el ÚNICO usuario de texenv del binario; modos 2/3 probablemente muertos

Cierra el análisis de la HIPÓTESIS del escritor de 0x11A07C/0x11A08C
(§36.8.2/3). Tres censos globales (bl/blx 0x1aee4/0x1aef0/0x1aefc sobre
.text completo, resolución de función contenedora por dynsym):

1. **glTexEnvfv**: 4 callers, TODOS en GL_DrawTextureEX 0x6d289
   (0x6d3ec/0x6d4ee/0x6d5a2/0x6d634). Nadie más en el binario toca
   GL_TEXTURE_ENV_COLOR.
2. **glTexEnvi**: 48 callers — 47 en GL_DrawTextureEX + 1 en
   **GL_CopyScreen 0x6de91** @0x6dfcc (glTexEnvi(0x2300, 0x2200,
   GL_MODULATE 0x2100) = reset defensivo, junto a glTexParameteri(
   GL_TEXTURE_2D, 0x2803 WRAP_T, 0x812f CLAMP_TO_EDGE); sin relación
   con los env colors).
3. **glActiveTexture**: 8 callers, todos EX.

Los arrays .bss 0x11A07C/0x11A08C tienen un ÚNICO lector (las copias
de EX a sp+0x40/sp+0x20/sp+0x30, ADRs @0x6d382/0x6d464 verificados
manualmente) y NINGÚN escritor localizable por ADR/literal (barrido
robusto por emparejado ldr-lit/add-pc sin estado global; punto ciego
conocido: instrucciones tras tablas de salto — los ADRs propios de EX
no salen en el barrido lineal por desync tras la tabla 0x6d36c, y se
localizaron a mano). No hay vía texenv de inicialización (censos 1-3).

**Censo de argA en los callers de GL_DrawSubImageEX 0x6dd00** (7:
GRP_DrawSubImageEX 0x69669, GRP_DrawFontImage 0x69769, GL_DrawString
0x6c415, GL_DrawMultiString 0x6c4f5, GL_DrawDataString 0x6c5dd,
GL_DrawDataMultiString 0x6c6b5, GL_DrawImageEX 0x6de51):
- GRP_DrawFontImage: argA = **0** constante (movs r4,#0 @0x69708/
  0x6972a/0x6977a).
- GL_Draw*String (×4): argA = parámetro propio (r3=[sp+0x1c], con rama
  0/1 para flag) — sin indicios de 2/3.
- GRP_DrawSubImageEX: propaga el argA de su caller (cadena de efectos).
- GL_DrawImageEX: propaga (dispatcher de efectos §34.5: solo 0/7).

**Conclusión (refino la HIPÓTESIS)**: (a) los modos 2/3 de EX son
probablemente **código muerto** en la práctica del juego (nadie pasa
argA 2/3 por las cadenas trazadas); (b) si algún init genérico
rellena 0x11A07C/0x11A08C, no es localizable estáticamente — el
escenario más probable es env color = (0,0,0,0) (negro) si algún día
se ejecutaran; (c) para el port: NO replicar los arrays; si se portean
los modos 2/3, usar (0,0,0,0) y documentar el quirk. Hipótesis
restante rebajada a nota informativa (no bloquea el port).

## 36.11 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 43) — U-F0.53: GL_CopyScreen 0x6de90 trazado COMPLETO (CORRECCIÓN §35.5: SÍ es dynsym) + helper 0x6c794 = pow2ceil

### 36.11.1 CORRECCIÓN a §35.5

La "función SIN NOMBRE 0x6de90..0x6dffc" SÍ tiene entrada dynsym:
**GL_CopyScreen 0x6de91 (400 B)**. No es helper de minimapa anónimo —
es una función nominada cuyo ÚNICO caller es **createDetailMiniMap
0x394e1** (2 llamadas: 0x39a18/0x39a36): la deducción de §35.5
(asignación MINIMAPA) queda CONFIRMADA por callers, con nombre real.
El COORD debe eliminar 0x6de90 de su lista de funciones sin dynsym
cross-lane.

### 36.11.2 Firma y flujo (insn-a-insn)

`GL_CopyScreen(x=r0, y=r1, w=r2, h=r3) → struct imagen* (0x1c)`:

1. buf = malloc(w·h·4); memset(buf, 0, w·h·4).
2. Origen Y-flip de la familia: r1 = SCRHEIGHT − y − h
   (slot 0x79200 vía GOT: lit 0xb340 @0x6dffc + pc 0x6dec0 →
   0x79200 = ptr SCRHEIGHT 0x1ec18c; mismo patrón que §35.4/§22.2).
3. **glReadPixels**(x, SCRHEIGHT−y−h, w, h, GL_RGBA 0x1908,
   GL_UNSIGNED_BYTE 0x1401, buf) @0x6ded4.
4. w_pow2 = **0x6c794**(w); h_pow2 = 0x6c794(h) — helper SIN dynsym
   (nuevo para el censo del COORD): round-up a potencia de 2 (x−1;
   ors 1/2/4/8/16; +1). buf2 = malloc(w_pow2·h_pow2·4); memset 0.
5. Bucle de **volteo vertical** (0x6df1a..0x6df3c, h iteraciones):
   memcpy(fila dst = buf2 + i·w_pow2·4, fila src = buf +
   (h−1−i)·w·4, w·4) — la última fila de buf va primero; el padding
   derecho de cada fila (w_pow2 > w) queda a 0.
6. free(buf). img = malloc(0x1c):
   img[4] = w_pow2, img[8] = h_pow2, img[0x14] = w, img[0x18] = h
   (layout §25.2 CONFIRMADO por tercer sitio de construcción), y
   **UVs máximas**: img[0xc] = i2f(w)/ui2f(w_pow2) (fdiv 0x6f764,
   i2f 0x6f520 / ui2f 0x6f518), img[0x10] = i2f(h)/ui2f(h_pow2)
   @0x6df6c/0x6df86 — la MISMA semántica u/w_pow2 que EX §33.1.
7. glGenTextures(1, &img[0]); glBindTexture(GL_TEXTURE_2D, img[0]).
8. glTexParameteri ×4 @0x6df9e..0x6dfbc: **MAG_FILTER 0x2800 =
   GL_LINEAR 0x2601; MIN_FILTER 0x2801 = GL_LINEAR**;
   **WRAP_S 0x2802 = CLAMP_TO_EDGE 0x812f; WRAP_T 0x2803 =
   CLAMP_TO_EDGE** (0x2601 = GL_LINEAR; 0x812f = GL_CLAMP_TO_EDGE,
   verificado contra cabecera GL del entorno).
9. glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, **GL_MODULATE
   0x2100**) @0x6dfcc — el ÚNICO glTexEnvi fuera de EX (ver §36.10):
   reset defensivo del env mode, no env color.
10. glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w_pow2, h_pow2, 0,
    GL_RGBA, GL_UNSIGNED_BYTE, buf2) @0x6dfea; free(buf2); return img
    (adds r0,r4 @0x6dff6).

### 36.11.3 Semántica

Captura el rectángulo (x,y,w,h) en COORDENADAS DE JUEGO (origen
arriba-izquierda: el Y-flip del origen + el volteo del bucle se
cancelan) a una textura GL potenciada a pow2 con UVs máximas
w/w_pow2 — snapshot de pantalla para el minimapa detallado. Bloque
GL §36 ahora cubre la familia completa: EX 0x6d288 (§33/§36.8),
CopyScreen 0x6de90 (§36.11) y todas las Draw*/Shadow*/FillRect
(§27-§36.7). Carril EFECTOS/PARTÍCULAS §1-§36.11: sin hipótesis
abiertas propias (la única nota informativa es el escritor .bss de
§36.10, rebajada).

## 36.12 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 44) — U-F0.54: GL_Init 0x6c7b0 trazado COMPLETO + GL_GraphicInit 0x6c820 + censo del gap 0x6c794 (pow2ceil)

### 36.12.1 Helper 0x6c794 (pow2ceil) — confirmación y quirk

0x6c794..0x6c7ad, SIN dynsym, en el gap entre GL_DrawDataMultiString
(0x6c6b5, fin dynsym 0x6c795) y GL_Init (0x6c7b1). Insn-a-insn:
`subs r0,#1; lsrs/orrs 1,2,4,8,16; adds r0,r3,#1; bx lr` — round-up a
potencia de 2 estándar. **QUIRK: pow2ceil(0) = 0** (0−1 = 0xFFFFFFFF
se propaga por los ors y +1 desborda a 0), a diferencia del pow2ceil
convencional que devuelve 1. Los 4 call-sites del binario:
0x6c8f4/0x6c900 (GL_MakeTexture 0x6c8a9) y 0x6deda/0x6dee2
(GL_CopyScreen, §36.11). Confirmada la entrada para el censo sin-
dynsym del COORD.

### 36.12.2 GL_Init 0x6c7b0 (dynsym, 112 B) — trazado completo

`GL_Init(w=r0, h=r1, vpw=r2, vph=r3)`:
1. glMatrixMode(GL_PROJECTION 0x1701) + glLoadIdentity.
2. w_f = __floatsisf(w) (0x6f520), h_f = __floatsisf(h) — confirma
   0x6f520 = __floatsisf (i2f SIGNED) y 0x6f518 = __floatunsisf (ui2f),
   libgcc.
3. glOrthof(left=0, right=w_f, bottom=h_f, top=0, near=−1.0f
   0xbf800000, far=1.0f 0x3f800000) — **proyección con Y INVERTIDA**
   (bottom>top), origen arriba-izquierda, coherente con el Y-flip de
   la familia (§35.4/§22.2/§36.11).
4. glViewport(0, 0, vpw, vph).
5. glMatrixMode(GL_MODELVIEW 0x1700) + glLoadIdentity.
6. glBlendFunc(GL_SRC_ALPHA 0x302, GL_ONE_MINUS_SRC_ALPHA 0x303) —
   blend por defecto del engine (el mismo que restauran DrawSubImageEX
   §36.8 y FillRect).

**Censo de callers (8 call-sites, 6 contenedores):**
- ndkOpenGLInit 0x1b2f1 @0x1b312 (JNI init)
- ndkSurfaceChanged 0x1b339 @0x1b36e (JNI resize)
- GameMainInit 0x23099 @0x230ba
- createDetailMiniMap 0x394e1 @0x39790/0x398f0/0x39a06 (×3: monta su
  propia proyección para renderizar el minimapa — refuerza §36.11)
- GL_GraphicInit 0x6c820 @0x6c870
- GL_SetCurrentBuffer 0x6e1f1 @0x6e252 (cambio de render target:
  reproyecta por buffer — NUEVO caller de la familia)

### 36.12.3 GL_GraphicInit 0x6c820 (dynsym, 136 B) — trazado

1. GOT ancla 0x79eb4 (add r3,pc @0x6c828 + lit 0xd688): escribe 0 en
   0x79e68, 0x79e6c, 0x79e70, 0x79e78, 0x79e7c, 0x79e80 y **1.0f en
   0x79e74** — reset de los globals de color GL de §36.8 (r/g/b en
   0x79e68/6c/70, **α=1.0 en 0x79e74**; 0x79e78/7c/80 = 3 globals GL
   más, reseteados a 0).
2. Carga 4 valores por puntero y llama GL_Init:
   r0 = [0x79b70] (width), r1 = [0x79200] = SCRHEIGHT (ptr confirmado),
   r2 = [0x79bf4] (viewport w), r3 = [0x79bfc] (viewport h).
3. Es la inicialización gráfica de alto nivel: reset estado color +
   proyección inicial desde los globals de dimensiones.

Bloque GL §36: familia de inicialización cubierta (GL_Init,
GL_GraphicInit, pow2ceil). Siguiente unidad natural: GL_MakeTexture
0x6c8a9 (472 B, usa pow2ceil ×2) y la familia CreateTexture /
SetCurrentBuffer (render targets).

## 36.13 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 45) — U-F0.55: GL_MakeTexture 0x6c8a8 trazado COMPLETO (fábrica de texturas desde AndroidBitmap)

### 36.13.1 Firma y flujo (insn-a-insn)

`int GL_MakeTexture(struct imagen** out=r0, jobject bitmap=r1)` — 472 B:

1. r4 = [GOT slot vía lit 0xc938 @0x6ca38] → JNIEnv cacheado global;
   arg r0 (out) → [sp+0x38], arg r1 (bitmap) → [sp+0x24].
2. AndroidBitmap_getInfo(env, bitmap, &info@sp+0x44): width@+0,
   height@+4, stride@+8, format@+0xc ([sp+0x50]). Fallo (r0<0) →
   __android_log_print(ANDROID_LOG_ERROR 6, tag, msg) y **return 0**.
3. AndroidBitmap_lockPixels(env, bitmap, &px@sp+0x40). Fallo → log +
   **return 0**.
4. w_pow2 = 0x6c794(width) @0x6c8f4, h_pow2 = 0x6c794(height)
   @0x6c900.
5. buf = malloc(w_pow2·h_pow2·4) + memset 0; bucle por filas
   (0x6c92e..0x6c952, h iteraciones): memcpy(fila dst i·w_pow2·4,
   fila src i·stride, w·bpp) — reempaquetado a stride potenciado.
6. img = malloc(0x1c); **[out] = img** (out-param) @0x6c962;
   img[4]=w_pow2, img[8]=h_pow2, img[0x14]=w, img[0x18]=h,
   img[0xc]=i2f(w)/ui2f(w_pow2), img[0x10]=i2f(h)/ui2f(h_pow2)
   (__floatsisf 0x6f520 / __floatunsisf 0x6f518 / __divsf3 0x6f764) —
   **layout §25.2 confirmado por 4ª vez**, mismas UVs máximas que
   CopyScreen (§36.11).
7. glGenTextures(1, &img[0]); glBindTexture(GL_TEXTURE_2D 0xde1,
   img[0]).
8. glTexParameterf ×4: **MAG_FILTER = GL_LINEAR (9729.0f 0x46180400);
   MIN_FILTER = GL_NEAREST (9728.0f 0x46180000)** — ¡minificación
   NEAREST, no LINEAR como CopyScreen!; **WRAP_S/T = GL_CLAMP_TO_EDGE
   (33071.0f 0x47012f00)**. Constantes decodificadas de los literales
   float.
9. glTexEnvf(GL_TEXTURE_ENV 0x2300, GL_TEXTURE_ENV_MODE 0x2200,
   **GL_MODULATE 8448.0f 0x46040000**).
10. Switch por format ([sp+0x50], enum AndroidBitmapFormat):
    - 1 (RGBA_8888) → glTexImage2D(..., GL_RGBA 0x1908, type
      GL_UNSIGNED_BYTE 0x1401, buf) @0x6ca18;
    - 4 (RGB_565) → GL_RGB 0x1907 + **GL_UNSIGNED_SHORT_5_6_5 0x8363**;
    - 8 (RGBA_4444) → **GL_ALPHA 0x1906** + GL_UNSIGNED_BYTE (quirk:
      4444 subida como ALPHA — solo canal α llega a GL);
    - otro → **QUIRK: salta glTexImage2D** (textura creada VACÍA) y
      sigue igual; el return es 1 en todos los casos post-lock.
11. AndroidBitmap_unlockPixels(env, bitmap); **clearLocalBitmap
    0x1b461** (dynsym, 48 B: wrapper JNI del bitmap); free(buf);
    return 1.

### 36.13.2 Censo de callers (11 call-sites, 9 contenedores)

GL_CreateTexture 0x6ca81 @0x6ca8e; GL_CreateSubTexture 0x6ca95
@0x6caac; GL_CreateSubTextureByImage 0x6cab5 @0x6cad4;
GRP_CreateUIImageWithData 0x6cb05 @0x6cb12; GL_CreateTextTexture
0x6cb59 @0x6cb8a; GL_CreateMultiTextTexture 0x6cb9d @0x6cbda;
GL_CreateDataTextTexture 0x6cbed @0x6cc1e/0x6cc6e (×2);
**GL_SetCurrentBuffer 0x6e1f1 @0x6e294/0x6e354 (×2: crea texturas de
render target/backbuffer)** — conecta la fábrica de texturas con el
cambio de buffer (§36.12: SetCurrentBuffer también llama GL_Init).

Bloque GL §36: init (§36.12) + fábrica de texturas (§36.13) +
CopyScreen (§36.11) + EX (§36.8) cubiertos. Siguiente unidad natural:
GL_SetCurrentBuffer 0x6e1f1 (render targets: backbuffer, glFramebuffer
o textura-pantalla).

## 36.14 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 46) — U-F0.56: GL_SetCurrentBuffer 0x6e1f0 + createTempBuffer 0x6e280 + createBackBuffer 0x6e33d (render targets COMPLETOS). CORRECCIÓN §36.12.3

### 36.14.1 CORRECCIÓN a §36.12.3 (error aritmético de offsets GOT)

Re-cálculo de los offsets negativos del ancla 0x79eb4 (0x100000000−
0xFFFFF344 = 0xCBC, no 0x344): en GL_GraphicInit los args de GL_Init
son r0 = [**0x79BF8**] (w) y r1 = [**0x79C00**] (h) — NO 0x79b70/
0x79200 como se documentó. r2 = [0x79BF4] y r3 = [0x79BFC] siguen
correctos (viewport). Las direcciones 0x79e68..0x79e80 del reset de
color NO cambian (offsets cortos, verificados). Lección de método:
verificar cada resta de offset negativo, no encadenarlas de memoria.

### 36.14.2 GL_SetCurrentBuffer 0x6e1f0 (dynsym, 144 B) — trazado

`GL_SetCurrentBuffer(id=r0, w=r1, h=r2)` (ancla GOT 0x79eb4):
1. Globals de buffer actual: **[0x79BF8] = w; [0x79C00] = h;
   [0x79C10] = w>>1; [0x79C14] = h>>1** (asrs #1 — las MITADES se
   mantienen siempre actualizadas: los efectos renderizan al backbuffer
   a media resolución).
2. Switch por id:
   - **0 = pantalla**: glBindFramebufferOES(GL_FRAMEBUFFER_OES 0x8d40,
     0) + GL_Init(w, h, vpw=[0x79BF4], vph=[0x79BFC]).
   - **1 = temp buffer**: glBindFramebufferOES(0x8d40, [0x79E90]) +
     GL_Init(w, h, w, h).
   - **2 = back buffer**: glBindFramebufferOES(0x8d40, [0x79E88]) +
     GL_Init(w, h, w, h).
   - otro → return sin tocar GL (id no válido).
   0x79E90/0x79E88 = punteros a los FBO ids de los buffers 1/2
   (creados por createTempBuffer/createBackBuffer).

### 36.14.3 createTempBuffer 0x6e280 (dynsym, 188 B) y createBackBuffer 0x6e33d (dynsym, 172 B)

Patrón idéntico (dos buffers FBO): **JNI_CreateBitmapImage 0x1cbd8**
(dynsym, 136 B — crea un AndroidBitmap nativo) → GL_MakeTexture(out,
bitmap) (§36.13) → glGenFramebuffersOES(1,&fbo) → glBindFramebufferOES
→ glGenRenderbuffersOES(1,&rb) → glBindRenderbufferOES(GL_RENDERBUFFER
0x8d41, rb) → **glFramebufferTexture2DOES(0x8d40,
GL_COLOR_ATTACHMENT0 0x8ce0, GL_TEXTURE_2D, tex, 0)** →
glCheckFramebufferStatusOES(0x8d40); si != GL_FRAMEBUFFER_COMPLETE
→ __android_log_print(WARN 4, tag, msg) → glClear(GL_COLOR_BUFFER_BIT
0x4100) → GL_SetCurrentBuffer(id, w, h) (@0x6e308 temp, @0x6e3bc
back). El contenido renderizado a buffer 1/2 queda en la textura
asociada, dibujable después con la familia Draw*/EX (efectos de
pantalla: el clúster U-F0.2-U-F0.7 usa estos buffers).

Bloque GL §36 COMPLETO en su cadena: GL_GraphicInit → GL_Init →
{createTempBuffer, createBackBuffer} → GL_SetCurrentBuffer →
GL_MakeTexture → familia Draw*/EX/CopyScreen. Siguiente paso natural:
quién llama a SetCurrentBuffer/createBackBuffer (secuencia de
frame: pantalla → efectos a backbuffer → composición).

## 36.15 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 47) — U-F0.57: RESOLUCIÓN cross-lane de los "blobs de skill" word0 (REFUTACIÓN de U-F0.51 INVALIDADA) + clúster completo de globals de dimensiones + censo render targets

### 36.15.1 Los "blobs de skill" SON globals de pantalla (corrección mayor a U-F0.51)

Verificación con la sección .got (sh_addr 0x791ec) + .rel.dyn (todas
R_ARM_RELATIVE tipo 23 → el valor runtime = valor estático):

- GOT **0x79BF8 → 0xd9a66** : global **BUFFER WIDTH** (u32). Escrito por
  GL_SetCurrentBuffer @0x6e1fe (`str w,[r5]` con r5 = *(0x79BF8)).
- GOT **0x79C00 → 0x7d80c** : global **BUFFER HEIGHT** (escrito
  @0x6e206; valor estático inicial 0x2c).
- GOT **0x79BF4 → 0xd9ed4** : global **VIEWPORT WIDTH**.
- GOT **0x79BFC → 0xda8ac** : global **VIEWPORT HEIGHT**.
- GOT 0x79C10 → .bss 0x11c400 = (buffer w)>>1; GOT 0x79C14 → .bss
  0x11c3f9 = (buffer h)>>1 (escritos @0x6e20c/@0x6e212 — el backbuffer
  renderiza a media resolución, ver §36.14).

GL_GraphicInit y el caso 0 de SetCurrentBuffer leen EXACTAMENTE estos
globals: GL_Init(*0xd9a66, *0x7d80c, *0xd9ed4, *0xda8ac) — coherencia
total entre las dos funciones. initScreenSize 0x1b1f5 (JNI) es el
OTRO escritor del clúster (viewport + buffer + mitades + 0x11c404=1).

**Consecuencia para COMBATE/SKILLS**: las direcciones 0xd9a66 ("blob
SKILL_HIT"), 0xd9ed4 ("blob MOVING") y 0xda8ac ("blob VIEW") NO son
blobs de datos de skill con word0 de config estática: son los globals
de dimensiones (buffer width, viewport width, viewport height). El
"word0" que U-F0.51 declaró estático (0x0050000f/0xff000303/
0xff010100) son valores estáticos INICIALES de globals de pantalla
que se sobrescriben en runtime. La "REFUTACIÓN" de U-F0.51 (0
escrituras vía slots 0x79BF4/8/C) queda INVALIDADA: el rastreador
falló de nuevo (los 5 "falsos positivos" en updateSkill 0x57bc5 /
updateBossUnit 0x5cd69 eran muy probablemente accesos REALES a estos
globals de pantalla — los skills leen dimensiones para posicionarse).
Los "blobs" son en realidad POOLS de globals del engine en .data; las
lecturas "blob+0x18" etc. de la lane COMBATE son globals vecinos, no
campos de un registro de skill.

### 36.15.2 Censo render targets (cierre de §36.14.3)

- createTempBuffer 0x6e280: ÚNICO caller updateLoad 0x22b91 @0x22bcc
  (pantalla de carga: crea el FBO temp antes de jugar).
- GL_SetCurrentBuffer callers: createDetailMiniMap 0x394e1 ×3
  (0x395a4 id=1 temp, 0x395c0 id=1, 0x39780 id=0 pantalla — el
  minimapa renderiza al FBO temp y restaura pantalla) + internos
  (@0x6e308 desde createTempBuffer, @0x6e3bc desde createBackBuffer).
- **createBackBuffer 0x6e33d: CERO callers** — ni bl ni literal en
  .text (la única word 0x6e33d del binario es su propia entrada
  .dynsym). HIPÓTESIS (no verificada): llamado por dlsym desde la
  capa Java, o código muerto. Los efectos de pantalla (clúster
  U-F0.2-U-F0.7) NO renderizan vía FBO backbuffer con este binario
  actual; el buffer 2 queda creado pero sin switch observado.

### 36.15.2.1 U-BM5.31 [C04] (2026-12-16, BRAVO) — hipótesis dlsym REFUTADA: createBackBuffer y GRP_Buffer* son CÓDIGO MUERTO

Resolución de la HIPÓTESIS de §36.15.2 y de la gemela de §36.18
(GRP_BufferEffectUsingImage/ExceptImage/DrawBuffer/DrawBufferAlpha),
por evidencia de AMBOS extremos:

- **Lado nativo**: el .so NO importa dlopen/dlsym (censo de los 83
  UND de .dynsym: ni un símbolo dl*/JNI* de registro) → no puede
  autodescubrir símbolos en runtime. Única vía de entrada Java→nativo:
  binding por nombre Java_com_oddyarts_... .
- **Lado Java** (evidencia directa docs/jni-dex, B-D1): Natives.java
  declara EXACTAMENTE 14 natives (nativeStart, ndkResumeStatus,
  ndkCloseSocket, ndkKeyPress/Release/Repeat, ndkOpenGLDraw,
  ndkOpenGLInit, ndkResultPurchaseInt/Str, ndkSurfaceChanged,
  ndkTouchDrag/Press/Release) y el único load es
  `System.loadLibrary("GameNDKLIB")` (:19); cero reflexión a otros
  símbolos.
- **Lado export**: los 14 Java_* exportados del .so coinciden 14/14
  con los declarados en el dex. createBackBuffer 0x6e33d,
  GRP_BufferEffectUsingImage 0x69995, GRP_BufferEffectExceptImage
  0x6a6f9, GRP_DrawBuffer 0x6a72d y GRP_DrawBufferAlpha 0x6a731 se
  exportan con nombre PLANO (sin prefijo Java_) → JNI no puede
  bindearlos ni dlsym alcanza a llamarlos.
- **Conclusión**: las 5 funciones son CÓDIGO MUERTO en este binario
  (no "dlsym desde Java"). El port NO debe implementarlas; el clúster
  de screen-effects renderiza directo (drawBack/FrontScreenEffect,
  §36.21), sin FBO backbuffer. HIPÓTESIS CERRADA.

### 36.15.3 Lecciones de método

1. Antes de declarar un rango .data como "blob estructural", cruzar
   las direcciones contra la sección .got: si hay slot GOT apuntando
   a la base (o a palabras interiores), es un GLOBAL individual, no
   un campo.
2. El rastreador lineal de derefs volvió a fallar (2ª vez): los hits
   descartados como falsos positivos eran reales. Regla: nunca
   descartar hits por "el mapa DEREF no se limpió" sin verificar a
   mano el sitio.

## 36.16 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 48) — U-F0.58: verificación manual de los 5 sitios de U-F0.51 (updateSkill/updateBossUnit)

Verificación insn-a-insn de los sitios que U-F0.51 descartó:

- **updateSkill 0x57bc5** (0x57d28 `str r2,[r3,#4]`, 0x57d44 `strb
  r1,[r3]` con r3 = r4+0x30): escrituras a ESTRUCTURA local/indexada
  (r4 = base de struct de juego), NO pasan por los slots GOT
  0x79BF4/8/C. Falsos positivos REALES — el descarte de U-F0.51 fue
  correcto aquí.
- **updateBossUnit 0x5cd69** (0x5ce06/0x5cf34/0x5cf62/0x5cf68): r4 SÍ es
  el ancla GOT 0x79EB4 (add r4,pc @0x5cd74 + lit 0x1d13c), pero el slot
  usado es **0x79CA0** (lit 0xfffffdec = −0x214), NO 0x79BF4/8/C:
  `str rX,[r3]` con r3 = *(0x79CA0) = **.bss 0x11c470** (global de
  estado de boss, verificado contra .got). También 0x5cf68 `strb r2,
  [r5+0xc9]` = campo de struct. Falsos positivos REALES también.

**Balance final de U-F0.51 tras U-F0.57/U-F0.58**: el rastreador no
encontró escrituras de skill vía 0x79BF4/8/C — CORRECTO (ninguno de
los 5 sitios las toca). Pero la conclusión "word0 = config estática,
sin deuda para el port" era EQUIVOCADA: word0 de 0xd9a66/0xd9ed4/
0xda8ac son los globals de dimensiones runtime (buffer w / vpw / vph,
escritos por GL_SetCurrentBuffer @0x6e1fe/@0x6e206 e initScreenSize
0x1b1f5); los skills que leen esas direcciones leen el TAMAÑO DE
PANTALLA. Los "blobs" = pools de globals del engine en .data.

## 36.17 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 49) — U-F0.59: censo COMPLETO de accesos al clúster de dimensiones (método: escaneo por función, ancla verificada = 0x79EB4)

Escaneo de todo .text función a función (emparejamiento ldr-literal +
add rX,pc con PC = addr+4 SIN alinear, ancla verificada 0x79EB4;
solo accesos [ancla + offset] con offset en −0xCC0..−0xCA0):

### 36.17.1 VPW 0xd9ed4 / VPH 0xda8ac (viewport) — 7 lectores c/u

GL_GraphicInit, GL_SetClip, GL_SetCurrentBuffer (caso pantalla),
initScreenSize (escritor), y los 3 handlers de touch: pressTouchEvent
0x23105, dragTouchEvent 0x23205, releaseTouchEvent 0x2318d (mapean
coordenadas de touch al viewport). g0x79C04→0x7d434, g0x79C08→
0x11c414, g0x79C0C→0x11c404: mismo grupo (clip rect / límites de
touch; initScreenSize escribe 1 en 0x11c404).

### 36.17.2 BUFW 0xd9a66 / BUFH 0x7d80c (buffer actual) — LANE EFECTOS

- **GRP_BufferEffectUsingImage 0x69995** (2 lecturas @0x69b56/0x69ca6)
  y **GRP_DrawBufferAlpha 0x6a731** (@0x6a854): el subsistema de
  efectos de buffer lee el ANCHO del buffer → efectos posicionados por
  dimensiones de buffer, NO usa FBO (coherente con §36.15.2).
- **drawLaserEffect 0x673dd**: bufw ×3 (0x67456/0x674ac/0x67514) +
  bufh @0x673ec — el láser se estira a lo ancho del buffer.
- GL_DrawLine 0x6cee9, GL_DrawRect 0x6cf95, GL_FillRect 0x6d085,
  GL_DrawShadowImage 0x6e021, GL_DrawSubImage 0x6da81,
  GL_DrawSubImageEX 0x6dd01 (recorte/clipping por buffer),
  GL_SetClip 0x6cce9, GL_GraphicInit, GL_SetCurrentBuffer.
- ~55 funciones de UI/draw/touch (drawCutScene ×3, drawDialog,
  drawMap, gamePlayingPaint ×2, updateCamera, updateGolemCanonPos
  0x57269 — golem/cañón posicionado por pantalla, loadMap,
  createDetailMiniMap, forja, menús, pads...). Lista completa en el
  censo de esta sesión (transcript); resumen: bufw 70 lectores,
  bufh 58.

### 36.17.3 MITADW .bss 0x11c400 / MITADH .bss 0x11c3f9 — el centro de la UI

~70 lectores cada uno (escritores: GL_SetCurrentBuffer @0x6e208/0x6e210
e initScreenSize @0x1b2b2/0x1b2c0): TODA la UI se centra con las
mitades del buffer (drawMiniMap, drawHeroInfo ×3, drawDetailMiniMap2,
popups de craft/sell/buy/delete, changeInGameMenu ×5,
setGameStatusGameMenu ×5, touch de menús...). Son el equivalente a
"screenW/2, screenH/2" del engine.

### 36.17.4 Implicación para el port

El clúster de dimensiones es UNA unidad del port: 6 globals (bufw
0xd9a66, bufh 0x7d80c, vpw 0xd9ed4, vph 0xda8ac, mitadw 0x11c400,
mitadh 0x11c3f9) + 3 auxiliares de clip/touch (0x7d434, 0x11c414,
0x11c404), escritores initScreenSize/GL_SetCurrentBuffer, lectores
GL + touch + UI + efectos. El port debe replicar exactamente esta
indirección GOT→global (los efectos y la UI dependen de ella).

## 36.18 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 50) — U-F0.60: grupo GRP_Buffer* = HUÉRFANO (cero referencias) + caracterización RGB565 software

- **GRP_BufferEffectUsingImage 0x69995** (3428 B): blend de píxeles en
  SOFTWARE sobre el buffer con máscaras **RGB565** (0x7e0 = green,
  0xf81f = red, 0xfc0/0x1f/0x3e = sub-máscaras), bucles por fila,
  args por stack (r4=[sp+0x60]... ldrb [sp+0x74] — lista larga de
  args), lee BUFW 0xd9a66 ×2 (§36.17.2).
- **GRP_BufferEffectExceptImage 0x6a6f9** (52 B): wrapper que llama a
  los mismos helpers (sub_6a6d6/691f8/69218 región GRP).
- **GRP_DrawBuffer 0x6a72d** (2 B): `bx lr` puro — stub no-op.
- **GRP_DrawBufferAlpha 0x6a731** (500 B): lee BUFW @0x6a854.
- **CERO referencias en el binario**: ni bl (barrido .text completo) ni
  words 0x69994/0x6a6f8/0x6a730/0x6a72c en datos (las únicas words
  encontradas son sus propias entradas .dynsym en 0x8718/0x8728/0x8738/
  0x8748). Igual que createBackBuffer (§36.15.2): HIPÓTESIS dlsym desde
  Java o código muerto/deshabilitado. El dispatcher de efectos NO pasa
  por aquí.

## 36.19 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 51) — U-F0.61: CENSO BINARIO de funciones dynsym sin referencias (entregable COORD)

Barrido completo: 1442 funciones dynsym en .text; 3893 bl-targets
únicos + búsqueda de dirección (odd/even) como word en todo el
binario salvo .dynsym. Resultado bruto: 223 sin referencias →
clasificadas en **docs/fase0_censo_huerfanos.md**:
- RUNTIME/ALIAS/JNI_ENTRY: excluidas (libgcc, _Unwind, entry points
  Java, aliases de dirección).
- **DEAD?: 98 candidatas** — entre ellas, LANE EFECTOS/PARTÍCULAS:
  **loadAllEffectImages 0x66ce8**, **releaseAllParticleObjects
  0x67c28**, **freeAllParticleImages 0x67ce0** (¡el loader y la
  limpieza del sistema de efectos/partículas SIN referencias!),
  GRP_Buffer* ×4 (§36.18), GRP_SetTransparentColor/getScaleType/
  FillMapRect/DrawRectImage, resetLCDInfo, GRP_CopyBuffer/DrawBuffer
  (stubs bx lr).
- Otros hallazgos: **GL_GraphicInit 0x6c820 sin callers** (nadie la
  llama; la init gráfica real va por ndkOpenGLInit→GL_Init directo),
  createBackBuffer/deleteBackBuffer/deleteTempBuffer (buffers nunca
  creados ni borrados por código nativo → hipótesis dlsym Java),
  BGM_Pause/Resume/SetVolume/SetSoundSpeed/AV_Destroy (stubs bx lr),
  LzmaDecode 1734 B + LzmaDecodeProperties (¿descompresor muerto?),
  NET_RunNetwork + NET_Write/Read{Byte,Short,Data}Info (red muerta
  nativa — coherente con OMITIDAS red), PNG_*Palette ×4, drawHeroInfo
  1356 B, handleReadData 4656 B, KStoJohabUint16 (kode coreano).
- CAVEAT de método: DEAD? = sin bl ni word-ref NATIVO; las exportadas
  pueden ser llamadas por dlsym desde la capa Java (inverificable
  desde el .so). NO omitir en el port sin verificación Java.

## 36.20 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 52) — U-F0.62: cadena REAL de init GL + bloque .bss de dimensiones (0x1ec180..0x1ec1a0)

### 36.20.1 Cadena de inicialización (corrige la visión de §36.12)

- **nativeStart 0x1c81c** (JNI, entry Java) → **initScreenSize 0x1b1f5**
  @0x1c876 (ÚNICO caller de initScreenSize) → escribe el clúster
  0xd9ed4/0xd9a66/0xda8ac/0x7d80c + mitades (§36.15.1/§36.17.1).
- **ndkOpenGLInit 0x1b2f0** (JNI) → **GL_Init(*(0x1ec190), *(0x1ec18c),
  *(0x1ec1a0), *(0x1ec19c))** @0x1b312 (args leídos del bloque .bss,
  NO de los args Java) + GL_SetClip(0) + GameMainInit.
- **ndkSurfaceChanged 0x1b339** (JNI) → log WARN + GL_Init(mismos 4
  globals .bss) + GL_SetClip.
- **GL_GraphicInit 0x6c820 = SIN CALLERS** (confirmado en censo
  §36.19): su secuencia (reset color + GL_Init por globals 0x79BF4-8)
  nunca ejecuta; la init real es ndkOpenGLInit→GL_Init directo.
  CONSECUENCIA: los globals de color 0x79e68..0x79e80 (slots) NO se
  resetean por GL_GraphicInit — su estado inicial es el .bss (0) y lo
  que escriba SetColor/GetColor en runtime.

### 36.20.2 Bloque .bss de dimensiones (slots GOT 0x791f4..0x79214)

9 globals: 0x1ec180, 0x1ec184, 0x1ec188, **0x1ec18c (SCRHEIGHT)**,
**0x1ec190 (buffer/viewport W principal)**, 0x1ec194, 0x1ec198,
0x1ec19c, 0x1ec1a0. GL_Init de los JNI recibe
(w=0x1ec190, h=0x1ec18c, vpw=0x1ec1a0, vph=0x1ec19c).
- Escritor confirmado: **GameMainInit 0x23099 escribe 0x1ec19c**
  (@0x230c8/0x230cc) y lee 0x1ec18c/0x1ec190/0x1ec1a0. (Los escritores
  de 0x1ec18c/0x1ec190 son stores de segundo nivel — punteros cargados
  de slot y escritos después; no trazados sitio a sitio en esta
  unidad.)
- Lectores (censo directo de slots): LANE EFECTOS — **drawBackScreen-
  Effect 0x679xx, drawFrontScreenEffect 0x67axx, drawRedRushBeam
  0x67168** (efectos de pantalla full-size), GRP_ResetDrawPos 0x692xx
  (0x1ec18c/0x1ec190 = posición de draw por defecto), GL_CopyScreen
  (SCRHEIGHT §36.11), createTempBuffer, isPad 0x6c094 (0x1ec180 =
  flag pad), GameMainInit, nativeStart; ~30 touch/UI (drawMainMenu,
  popups, ranking, cashShop...); combate: updateChaseEnemyPos
  0x570xx, updateMovingToEnemyPos 0x56fxx, drawKill 0x5b128
  (0x1ec188).
- 0x1ec184/0x1ec188 = dims de popup/menú (drawMainMenu, setPopupPos,
  optionDataTouch...).

## 36.21 Profundizado [C04] (2026-12-15, tarde, BRAVO, rev. 53) — U-F0.63: familia screen-effect TRAZADA COMPLETA (fade full-pantalla back/front)

Estado: struct .bss **0x1303a8** vía GOT **0x79DB0** (todas las 5
funciones anclan ahí; lección: verificar la suma — error mío
transitorio 0x18db0/.hash por drop de dígito).

- **setScreenEffect 0x67904** (type=r0, mode=u8 r1, color=r2, alpha=r3,
  duration=[sp+8]): struct[0x0]=type, [0x4]=mode u8 (**0=back,
  1=front**), [0x8]=color, [0xc]=alpha, [0x10]=−1 (timer), [0x14]=
  duration.
- **getScreenEffect 0x67924**: devuelve el puntero al struct.
- **updateScreenEffect 0x67930** (por frame, desde updateGame2 0x22d0c
  @0x22d1a): escribe 0 en dos flags .bss (vía slots 0x79464/0x79468);
  si type ≥ 0: timer++; **type 1: alpha += 0x32 (cap 0xff)**;
  **type 2: alpha −= 0x32** (si alpha ≤ 0x31 → 0; quirk: umbral
  superior 0x131=305); al terminar: [0xc]=alpha; si timer ≥ duration →
  type = −1 (desactiva).
- **drawBackScreenEffect 0x679ac** (desde drawBackAllEffect 0x68ed8
  @0x68edc): si type ≥ 0 y mode == 0: GRP_Get16bitColor 0x69218 (save)
  → GRP_SetColor 0x69228([0x8]) → GRP_SetAlpha 0x69230([0xc]) →
  **GRP_FillBox 0x69370(r5=mode, r5, W=*(0x1ec190), H=*(0x1ec18c)=
  SCRHEIGHT, 0, 0)** → GRP_Set16bitColor 0x69208 (restore).
- **drawFrontScreenEffect 0x67a04** (desde paintGame2 0x22ec4 @0x22f2e):
  igual con mode != 0; FillBox(0, 0, W, H, 0, 0).
- Origen: **createSkillScreenEffect 0x56ad8 @0x56b2e** — los SKILLS
  disparan el fade de pantalla. Otro lector: drawMap 0x23b3d y
  gamePlayingPaint 0x55f81 llaman getScreenEffect (consultan estado).

Cobertura lane: fade full-pantalla (back/front) completo; se suma a
lasers/beams (drawLaser, drawLaserEffect, drawBossSkillLaser,
drawBossCanonBeam, drawBossMardukBeam, drawRedRushBeam,
drawYellowFocusBeam — aún sin trazar 1:1).

## 36.22 U-F0.64 [C04] (2026-12-15, tarde, rev. 54) — drawEffectObject 0x6776c COMPLETO insn-a-insn + re-verificación §12

Dispatcher de draw del objeto de efecto (0x198 B, sin dynsym; §8 era
estructural, esto es el trazo completo). Ancla única GOT **0x79eb4**
(confirmada; la "2ª región 0x18xxx" de §8 ya corregida en rev.7).

### 36.22.1 Estructura 1:1 (rec = r4)

1. **dir**: `dir = getMiniDirectionOld((s8)rec[5])` (0x60d20); quirk:
   si `(u8)rec[5] & 1` → `dir = getMiniDirectionOld(rec[5]==7 ? 0 :
   rec[5]+1)` (avance de dirección en registros impares). `dir` alimenta
   el índice de animación Y el arg `flags` de drawRedRushBeam.
   CORRECCIÓN §8: no es "alpha progresivo" — 0x60d20 es direcciones (§20.3).
2. **Frame**: `q = __aeabi_idivmod(rec[0x24], totalFrames[tipo])`
   (0x6ea94). **CORRECCIÓN §8: solo se usa el RESTO** `rem =
   rec[0x24] % totalFrames[tipo]` — el cociente queda en r0 y se
   descarta (índice = `(tipo*0x50 + dir*0x14 + rem)` u32 sobre
   m_anEffectAnimationData (slot 0x79DA4) → X).
3. **ActionSet** (slot 0x79DA8, 480 B/tipo, entrada 20 B, índice X):
   `[0]=A` (índice imageSet), `[4]=B` (flipType), `[8]=C`
   (transparencia 0..10), `[0xc]=D` (escala), `[0x10]=mode`.
4. **ImageSet** (slot 0x79DAC, 288 B/tipo, entrada 12 B, índice A):
   `[0]=imgIdx`, `[4]=dx`, `[8]=dy`.
5. **Posición**: `rec[0x14] = rec[0xc] + dx − *(0x79468)` (camX);
   `rec[0x18] = rec[0x10] + dy − *(0x7946c)` (camY) — doble-deref GOT.
6. **Gate**: `img = m_cEffectImage[imgIdx]` (slot 0x79A3C — MISMO array
   que el resto de la lane; hipótesis "dos arrays" cerrada definitivamente);
   `img == 0` → return.
7. **Dispatch por tipo (r5) — mapa completo de casos** (cmp/bne, no jt):
   | tipo | handler | args |
   |---|---|---|
   | 0x62 (98) | drawRedRushBeam 0x67158 | (img, dir) |
   | 0x8a (138) | drawYellowFocusBeam 0x67190 | (rec, img) |
   | 0xb9 (185) | drawLaserEffect 0x673dc | **(img, rec[0x24]=FRAME)** |
   | 0xba (186) | drawBossSkillLaser 0x67568 | (rec, img) |
   | 0xc5 (197) | drawBossCanonBeam 0x67628 | (rec, img) |
   | 0xca (202) | drawBossMardukBeam 0x676bc | (rec, img) |
   | resto | genérico (abajo) | — |
   CORRECCIÓN §12: el 2º arg de drawLaserEffect es el FRAME del efecto
   (rec[0x24]), no un "tipo" — su switch de 4 casos es por frame.
8. **Camino genérico**: `alpha = 255 − (C*255)/10` (r0=(C<<8−C)/10,
   luego `eors 0xff` = NOT de 8 bits — quirk: C=0→opaco 255, C=10→0);
   `GRP_SetAlpha 0x69230(alpha)`; `GRP_SetScale 0x69240(D)` con **quirk:
   si D > 10 → escala = 10 − D (NEGATIVA — tal cual el binario)**;
   `GRP_SetFlipType 0x692a0(B)`; `GRP_DrawImageEX 0x69736(img,
   rec[0x14], rec[0x18], 0, argA, argB)` con `mode 0 → (argA=0,
   argB=1)`, `mode 1/otro → (1, 0)`, `mode 2 → (7, 0)` — coincide con
   §20.2/§21/§22 (argA = orientación del quad, argB = flag).

### 36.22.2 Re-verificación §12 (rev. 8) con volcados frescos

Volcado 1:1 de las 7 funciones laser/beam re-hecho hoy: los slots
0x79210/0x79214 (CX/CY), 0x79200 (SCRHEIGHT), 0x79468/0x7946c (cámara),
switches case_uqi y quirks de §12.2-12.3 se CONFIRMAN sin diferencias.
NOTA: el cierre de §36.21 ("aún sin trazar 1:1") era desactualizado —
la familia está trazada desde rev. 8 y ahora re-verificada.

### 36.22.3 Residuales de la lane

Sin trazar: drawTouchEffect 0x22e6c (0x58 B, esbozo §5.2), helpers de
updateAllParticleObject 0x68c90/0x68c94/0x68cc0/0x68d68 (§5.3), datos
SCREEN_EFFECT_* (§19.5), criterio exacto del Z-sort (§13, verificación
al portear). TODO lo demás del clúster 0x66b58..0x67904 + screen-effect
+ dispatcher está trazado insn-a-insn.

## 36.23 U-F0.65 [C04] (2026-12-15, tarde, rev. 55) — drawTouchEffect 0x22e6c COMPLETO

`drawTouchEffect(void)` (0x58 B, sin dynsym; §5.2 era esbozo). Caller
(1): 0x22f5e — cola del bloque de draw de UI de juego (junto a
0x22e50 y 0x58b64), no paintGame2 genérico.

1. **Gate**: `*(*(0x79430)) == 4` → return. Slot 0x79430 →
   **dialogStartX** (u32 .bss 0x110944, NOMBRE REAL dynsym): si el
   estado de diálogo/flujo vale 4, el efecto táctil no se dibuja.
2. **Tipo**: `r5 = m_stTouchEvent (struct 24 B @0x1066d0, slot 0x7932c,
   NOMBRE REAL dynsym)`; `t = r5[0x14]`; `t-1 > 3` → return (t ∈ 1..4).
3. **Imágenes**: `baseImg = *(0x792bc)` (array 200 B @0x11c7b4, NOMBRE
   REAL dynsym); selección por case_uqi 0x6e990 sobre t−1:
   t−1=0 → baseImg[0x30], =1 → baseImg[0x34], =2 → **GRP_SetAlpha(0x7d
   =125)** y baseImg[0x38], =3 → baseImg[0x30] (case por defecto del
   helper). Quirk: el α=125 SOLO en la variante 3.
4. **Quirk dead-code**: tras el helper, `lsls r2,r0,#0x10` /
   `lsls r1,r1,#0x18` escriben r1/r2 que `ldm r5!,{r1,r2}` sobrescribe
   inmediatamente — stores muertos del compilador.
5. **Draw**: `GRP_DrawImageEX 0x69736(img, x=r5[0x0], y=r5[0x4], α=4,
   argA=7, argB=1)` — α=4 (≠7 de la familia laser; orientación 7).

Layout m_stTouchEvent: [0x0]=x (draw), [0x4]=y (draw), [0x14]=tipo
(1..4). Escritores: no rastreados (lane INPUT escribió m_stTouchEvent
en fase0_input.md — cruzar al portear).

## 36.24 U-F0.66 [C04] (2026-12-15, tarde, rev. 56) — CORRECCIÓN estructural: updateAllParticleObject = 0x67d15 (4192 B) + máquina de estados del bloque 0x68a84..0x68d68

### 36.24.1 CORRECCIÓN binario-manda (afecta §5.3, §9, §10)

**updateAllParticleObject = dynsym 0x67d15, 4192 B → rango real
0x67d14..0x68d74** (la siguiente dynsym, drawParticleObject, empieza en
0x68d75). Por tanto:
- Los "4 helpers sin pdc" de §5.3 (0x68c90/0x68c94/0x68cc0/0x68d68) y
  el "helper tick/init 0x68a84" de §9 NO SON funciones: son bloques
  internos de updateAllParticleObject. El prólogo real está en 0x67d14
  (push {r4-r7,lr}, sub sp 0x24, ancla r7=0x79eb4).
- Los `bl 0x68cc0/0x68d68/0x68c94/0x67d42/0x67d2a` del volcado son
  ramas internas del compilador (bl local por rango de salto), no
  llamadas — el censo BL de la región debe ignorarlos.
- El jt 0x67d5c y los estados viven DENTRO de esta única función.

### 36.24.2 Nombres reales dynsym (globals del clúster partícula)

| GOT | Nombre real | Tamaño |
|---|---|---|
| 0x79dc4 | **m_bCallSortParticleEffect** (u8 flag "ordenar lista") | 1 |
| 0x79dc8 | **g_anParticleData** (defs de partícula) | 560 B = 20 defs × 0x1c |
| 0x79dd0 | **m_anFanShapeDirection** (3 entradas × 8 B) | 24 |
| 0x79dbc | **m_pstParticle** (24 ptrs a registros activos) | 96 |
| 0x79dc0 | **m_nCurrentParticleObjectCount** (s32) | 4 |
| (array) | **m_stParticleObject** @0x126aa8 (pool de registros) | 39168 |

§9/§10 llamaban 0x79dc4 "flag lista sucia" — el nombre real dice
"llamar sort" (misma función práctica).

### 36.24.3 Bloque 0x68a84..0x68d68 trazado insn-a-insn (estados de partícula)

Layout registro partícula (stride del bucle 0x28): [0x0]=state u8,
[0x4]=x, [0x8]=y, **[0xc]=x-OBJETIVO (¡es la clave del sort!)**,
[0x10]=y-objetivo, [0x14]=velocidad, [0x18]=flag u8, [0x1c]=idx imagen,
[0x20]=timer, [0x24]=vida.

- **State 2 = spawn en abanico** (0x68b82): rec[0x20]=0; rec[0x1c] =
  g_anParticleData[def[4]*7 + rand(4)] (imagen); rec[0x24]=0xff (vida
  llena); rec[4]=def[0x10]; rec[8]=def[0x14] (posición = def);
  **rec[0xc] = def[0x10] + rand(50)·m_anFanShapeDirection[i%3].w0**;
  **rec[0x10] = def[0x14] + rand(50)·m_anFanShapeDirection[i%3].w1**
  (i = índice del registro en la pasada, idivmod por 3);
  rec[0x14] = rand(3)+5 (velocidad 5..7); state=3.
- **State 3 = persecución** (0x68c0e): `rec[4] += (rec[0xc]−rec[4]) /
  rec[0x14]` y `rec[8] += (rec[0x10]−rec[8]) / rec[0x14]` (__divsi3
  0x6e9b8); vida `rec[0x24] −= 0xf`; **llegada**: |Δx|≤9 Y |Δy|≤9
  (truco `+9; cmp 0x12; bls` sin signo) Y rec[0x20] > 0x14 → state=0;
  si es el último registro del def (def[0x1c]−1 == índice de pasada):
  def[0x19]!=0 → def[0x18]=1 (encadena siguiente oleada; el bucle
  0x68c76 con stride 0x28 escribe el byte de estado en los registros
  siguientes del pool).
- **Kill** (0x68ca2): def[0x18]!=0 → **rec[0xc] = −1** (clave de sort
  de muerto), rec[0x18]=0, m_bCallSortParticleEffect=1.
- **Sort** (0x68cde..0x68d66, ya descrito en §10.4): 2 pasadas por
  clave rec[0xc] con reconto → m_nCurrentParticleObjectCount.
  **REFINAMIENTO §10.4**: en EFECTOS la clave es rec[8] (índice de
  slot); en PARTÍCULAS la clave es rec[0xc] = **x-objetivo** (no un
  índice) — orden de draw por posición x, −1 = muerto.

### 36.24.4 Residual de la función

Cabecera 0x67d5c..0x68a84 (estados 0/1 + jt de casos) — §10 la cubrió
parcialmente; trazo fino pendiente si el port la necesita. Bloque
0x68b08 (interpolación idéntica a state 3 con targets de pila) pertenece
a la cabecera.

## 36.25 U-F0.67 [C04] (2026-12-15, tarde, rev. 57) — drawParticleObject 0x68d75 COMPLETO

`drawParticleObject(container)` (dynsym 0x68d75, 240 B; §5.2/§6 lo
esbozaron). Ancla GOT r5 = **0x79eb4**. Callers (censo §14.0):
drawFrontAllEffect+0x4a (0x68eae) y drawBackAllEffect+0x4e (0x68f26).

1. **Gates**: `container[0x4]` (modo): 4 ó 6 → dibuja SIEMPRE (salta el
   check gráfico); otro modo → `bGraphicOption (u8 .bss 0x106730, slot
   0x79350, NOMBRE REAL dynsym) == 2` → **return (sin draw)** — quirk:
   el modo gráfico 2 desactiva las partículas.
2. **Bucle**: registros desde `container+0x20`, stride **0x28**, nº =
   `container[0x1c]`; solo se dibujan los de **state rec[0x20] == 3**.
   (Contenedor distinto de m_pstParticle — identidad exacta por
   confirmar contra los callers al portear.)
3. **Por registro** (idx = rec[0x3c]):
   - `img = m_cParticleEffectImage[idx]` (slot 0x79DB4, 148 B @0x1269ac,
     NOMBRE REAL dynsym); img==0 → skip.
   - Entry de spritesheet: `m_anParticleImageData` (slot 0x79DD4, 592 B
     @0x7f110, NOMBRE REAL dynsym), entrada **stride 0x10**: [0]=w,
     [4]=h, [8]=totalFrames, [0xc]=flag α (u8).
   - **Frame**: `rem = rec[0x40] % entry[8]` (__aeabi_idivmod 0x6ea94;
     de nuevo SOLO el resto — patrón igual que drawEffectObject);
     `srcX = rem * w`.
   - **Alpha**: `α = entry[0xc] ? 7 : 0` (quirk: binario, no gradual).
   - **Posición**: `x = rec[0x24] − g_nCameraX` (slot 0x79468, NOMBRE
     REAL dynsym @0x131008); `y = rec[0x28] − g_nCameraY` (0x7946c,
     @0x131004) — **nombres reales de cámara confirmados**.
   - `GRP_SetAlpha 0x69230(α)`; `GRP_DrawSubImageEX 0x69668(x, y, w, h,
     [sp]=img, [sp+4]=srcX, [sp+8]=0 (srcY), [sp+0xc]=4, [sp+0x10]=α,
     [sp+0x14]=entry[0xc])` — arg 4 de pila constante, flag crudo el
     último (cruzar firma exacta con §35.8/§36.7 al portear).

Nota de layout: el registro de draw (stride 0x28, campos 0x20/0x24/0x28/
0x3c/0x40) difiere del de update (§36.24.3, stride 0x28 pero campos
0x0..0x24) — dos vistas del pool m_stParticleObject (offsets distintos);
verificar al portear antes de unificar structs.

## 36.26 U-F0.68 [C04] (2026-12-15, tarde, rev. 58) — drawFrontAllEffect 0x68e64 COMPLETO + identidad del contenedor de partículas

`drawFrontAllEffect(void)` (dynsym 0x68e64, 116 B). Ancla por literales
(verificadas a mano — 2º error aritmético del día corregido:
0x68e6e+0x10f26 = **0x79D94**, no 0x79794). Caller (1): 0x23d96.

- **Loop 1 EFECTOS**: `count = *(0x79D94)`, `list = *(0x79D90)`;
  rec NULL → **break al loop 2** (el puente 0x68eb6 hace `r5 = r0 = 0`
  y cae en la cabecera del loop de partículas — r5 se reusa como
  índice; NO es bug ni bucle infinito); gates: `rec[4] (u8) != 0` Y
  `rec[0x24] >= 0` → `drawEffectObject(rec) 0x6776c`.
- **Loop 2 PARTÍCULAS**: `list = *(0x79DBC) = m_pstParticle`,
  `count = *(0x79DC0) = m_nCurrentParticleObjectCount`; rec NULL →
  **exit de la función** (0x68ec4); gate: `rec[8] (u8) != 0` →
  `drawParticleObject(rec) 0x68d74`.
- **CORRECCIÓN §36.25**: el contenedor que recibe drawParticleObject
  SÍ es un elemento de m_pstParticle (el mismo que recorre
  updateAllParticleObject) — la identidad queda confirmada por los
  slots de este caller. El gate del loop es el byte container[8].
- §5.2 quedaba confirmado en sus gates; lo nuevo: slots resueltos,
  detalle del puente entre bucles y el exit temprano por NULL.

Con esto la partición de capas queda trazada completa a los dos lados:
drawFrontAllEffect (este), drawBackAllEffect (§6, corrección de tamaño),
drawEffectObject (§36.22), drawParticleObject (§36.25).

## 36.27 U-F0.69 [C04] (2026-12-15, tarde, rev. 59) — createParticleObject 0x67b50 COMPLETO; layouts del clúster partícula RECONCILIADOS

`createParticleObject(r0, r1, r2, tipo=r3, u8 5ºarg, u8 6ºarg)` (dynsym
0x67b51, 192 B; entry real 0x67b50). Ancla por literales: 0x79DB8 (pool
m_stParticleObject), 0x79DC0 (count), 0x79DBC (m_pstParticle),
0x79DC8 (g_anParticleData).

1. **Busca contenedor libre**: pool = *(0x79DB8), 24 contenedores de
   **stride 0x660** (24×0x660 = 0x9900 = 39168 B = m_stParticleObject
   EXACTO); libre ⇔ `container[0xc] < 0`; al reclamar:
   `container[0xc] = índice` (marca ocupado con su propio índice).
   Ninguno libre → return −1.
2. **Registra**: `m_pstParticle[count] = container; count++` (en
   0x79DC0); **quirk REAL del binario: el guard es POST-escritura** —
   con count=24 escribe m_pstParticle[24] (4 B fuera del array de 96 B)
   y luego count=25 > 24 → return −1 con el puntero huérfano escrito.
   El port NO debe replicar el OOB (documentar como bug del original).
3. **Init desde def** (`def = g_anParticleData[tipo]`, stride 0x1c):
   container[0x4]=tipo, [0x8]=r2 (u8), [0x0]=def[0x10] (nº lógico),
   [0x10]=r0, [0x14]=r1, [0x1c]=def[0x14] (nº registros), [0x19](u8)=
   6º arg.
4. **Estado inicial de los registros**: flag = 2; si `def[0x10] <= 0xc`
   y `(1<<def[0x10]) & 0x1E80` (bits 7,9,10,11,12) → flag = 1 (quirk de
   tabla de bits); escribe el byte en **container+0x20+0x28·k** para
   k < def[0x14] (el bucle avanza r2 ANTES del cuerpo — primer write en
   +0x20, no en −8).
5. **Return**: container[0xc] (índice ≥ 0) o −1.

### 36.27.1 RECONCILIACIÓN de layouts (cierra la nota de §36.25/§36.24)

- **Contenedor** = m_stParticleObject[i], 0x660 B: [0x4]=tipo (gate
  draw 4/6), [0xc]=índice/ocupación, [0x1c]=nº registros, [0x8]=byte.
- **Registro k** = container + 0x20 + 0x28·k: [0]=state u8 (init 1/2;
  3 = volando; 0 = muerto), [4]=x, [8]=y, [0xc]=x-objetivo, [0x10]=
  y-objetivo, [0x14]=vel, [0x18]=flag, [0x19]=u8, [0x1c]=idx imagen,
  [0x20]=timer/frame, [0x24]=vida.
- **update** (§36.24.3) usa r5 = registro k (campos +0x00 relativos).
- **draw** (§36.25) usa r4 = container+0x28·k = registro − 0x20 (por
  eso sus offsets son +0x20/+0x24/+0x28/+0x3c/+0x40): r4[0x20]=state,
  r4[0x24]=x, r4[0x28]=y, r4[0x3c]=idx img, r4[0x40]=timer. TODO
  cuadra; una sola struct, dos bases. El sort por rec[0xc] = x-objetivo
  queda como clave del registro.

## 36.28 U-F0.70 [C04] (2026-12-15, tarde, rev. 60) — cola de la familia partícula (4 funciones) + CORRECCIÓN de §36.24.3/§36.27

### 36.28.1 CORRECCIÓN binario-manda (clave del sort y kill)

- El **sort de dos pasadas (0x68cde..0x68d66) ordena m_pstParticle —
  CONTENEDORES — con clave `container[0xc]`** (índice de slot asignado
  por createParticleObject; **−1 = libre**). La lectura de §36.24.3/
  §36.27 ("clave = x-objetivo del registro") es **RETIRADA**: son dos
  campos distintos que viven a offset 0xc de structs distintas
  (container[0xc] = ocupación; record[0xc] = x-objetivo). La
  interpretación ORIGINAL de §10.4 ("índice de slot") era la correcta.
- El **kill (0x68ca8) escribe `container[0xc] = −1`** (r6 = contenedor,
  libera el slot del pool) y `container[0x18] = 0`, NO
  record[0xc] = −1. El flag container[0x18] es la "petición de kill"
  que setea freeParticleObjectUsingIndex (abajo) y consume update.
- El reconto del sort cuenta contenedores con [0xc] ≥ 0 →
  m_nCurrentParticleObjectCount. Mecánica idéntica al Z-sort de efectos
  (§13, clave rec[8] = índice de slot) — patrón común del subsistema.

### 36.28.2 freeParticleObjectUsingIndex 0x67c10 (24 B) — COMPLETO

`freeParticleObjectUsingIndex(idx)`: `pool = *(0x79DB8)`;
`pool[idx*0x660].byte[0x18] = 1` — solo marca la petición; la
liberación real la hace updateAllParticleObject al ver el flag
(container[0xc] = −1). Trazado completo, trivial.

### 36.28.3 releaseAllParticleObjects 0x67c28 (84 B) — COMPLETO

Sin args. Pool = *(0x79DB8), lista = *(0x79DBC): para los 24
contenedores: `container[0x18] = 0` y `container[0xc] = −1`; además
zero-ea las 24 entradas de m_pstParticle (stm r2!); `*(0x79DC0) = 0`
(count) y `*(0x79DC4) = 0` (m_bCallSortParticleEffect). Teardown
completo del subsistema. SIN callers nativos (censo §36.19/DEAD?) —
hipótesis dlsym Java pendiente de verificar contra la capa Java antes
de omitir en el port.

### 36.28.4 loadAllParticleImages 0x67c7c (100 B) — COMPLETO

Sin args; stack canary (0x79... chk). Para i en [0, 37):
`img = m_cParticleEffectImage[i]` (slot 0x79DB4, 148 B = 37×4); si 0 →
`sprintf(buf64, fmt@0xf769, i)` y `bl 0x60280(buf, &img[i])` (cargador
de imagen; misma rutina que la familia de efectos). 37 imágenes de
partícula con nombre generado. SIN callers nativos (DEAD? — misma
hipótesis dlsym).

### 36.28.5 freeAllParticleImages 0x67ce0 (52 B) — COMPLETO

Para i en [0, 37): si m_cParticleEffectImage[i] != 0 →
`GL_DestroyTexture 0x6cc84(img)` y = 0. Cierre: `*(0x79458) = 0`
(g_nFreeMemory 0x10670c, §16 — patrón de liberación de texturas).
SIN callers nativos (DEAD?).

## 36.29 U-F0.71 [C04] (2026-12-15, tarde, rev. 61) — jt 0x67d5c: tabla completa + caso 2 (spawn circular) trazado; PARCIAL con límites exactos

### 36.29.1 Tabla del jt (18 casos u16, verificada por volcado crudo)

Base de targets = 0x67d60 + offset (case_uhi). Offsets → targets:
0x12→0x67d72, 0x1a→0x67d7a, 0x55→0x67dbc, 0xe1→0x67e42, 0x162→0x67ec4,
0x1ac→0x67f0e, 0x214→0x67f76, 0x290→0x6800c, 0x2e8→0x68048, 0x32f→
0x6808f, 0x391→0x680f2, 0x424→0x68184, 0x497→0x681f8, 0x521→0x68282,
0x5ae→0x6830e, 0x62f→0x68390, 0x68f→0x683f0, 0x70a→0x6846c.
Casos 0/1: code-sharing con el init del caso 4 (§10.2.3).

### 36.29.2 Caso 2 (0x67dbc..0x67f1a) — spawn CIRCULAR, trazado

- Vida=0xff; x=def[0x10], y=def[0x14]; sel = índice mod 3 (truco
  `ands 0x80000003` + corrección de signo = % con signo).
- Tabla B = *(GOT **0x79DCC**) ("defs B" de §10.3, stride 8, 3 entradas
  — gemela de m_anFanShapeDirection para este caso).
- `rec[0xc] = def[0x10] + (getRandom(N)+30) · tabB[sel].w0`;
  helper `bl 0x68810(getRandom(100)+30)` (sin trazar aún).
- Gate byte[0]==2 → re-spawn (0x67e1a): getRandom(4); rec[0x20]=0;
  rec[0x1c] = g_anParticleData[def[4]*7 + rand(4)] (imagen, mismo
  patrón que §36.24.3); rec[0x24]=0xff;
  `rec[4] = def[0x10] + rand · tabB[sel].w0`;
  **radio**: `dx = |def[0x10] − rec[4]|`; `r0 = 0xE10 − dx²`
  (3600 = 60²); **`bl mathSqrt 0x6bbf2` (NOMBRE REAL dynsym, raíz
  entera)**; `rec[8] = def[0x14] + sqrt(3600−dx²) · tabB[sel].w1` —
  spawn sobre arco de radio 60 centrado en la def;
  rec[0xc]=def[0x10], rec[0x10]=def[0x14] (objetivo = def) → pasa a
  persecución.
- **Cola común 0x67e98..0x67f1a** = bloque de persecución + llegada
  (|Δ|≤9 ambos ejes, timer>0x14) + cadena de oleadas (escribe byte de
  estado en registros siguientes, stride 0x28) — GEMELO del bloque
  0x68c0e trazado en §36.24.3 (duplicación del compilador; misma
  semántica, verificar cuál usa cada caso al portear).
- Nombres reales dynsym nuevos: **getRandom 0x6baf4 (140 B)**,
  **mathSqrt 0x6bbf2 (50 B)**.

### 36.29.3 Pendiente exacto (no abandonado a medias)

Cuerpos de casos sin trazar insn-a-insn: 0x67e42 (caso 3, entra en
0x67ec4/0x67f0e compartido), 0x67f76, 0x6800c/0x68048 (caso 4+),
0x6808f, 0x680f2, 0x68184, 0x681f8, 0x68282, 0x6830e, 0x68390, 0x683f0,
0x6846c (casos 5..17) y helper 0x68810. La cabeza común (gates, estados
2/3, sort, kill, cola) está cerrada (§10 + §36.24 + §36.27 + §36.28);
lo pendiente son las variantes de init/parámetros por tipo.

## 36.30 U-F0.72 [C04] (2026-12-15, tarde, rev. 62) — casos 3-4 del jt (0x67f76..0x6805c): variantes del spawn circular

- **Caso 3 (0x67f76..0x6801c)**: misma mecánica circular del caso 2
  (tabB 0x79DCC, mathSqrt, radio 60=0xE10) pero: objetivo en el eje Y
  (`rec[0x10] = def[0x14] + sqrt·tabB[sel].w1` tras fijar rec[0xc]);
  **velocidad fija rec[0x14] = 5** (no rand(3)+5); tras el spawn ejecuta
  UN paso de persecución inmediato (rec[4] += (xobj−x)/5, rec[8] ídem,
  __divsi3); vida −0xf; gate de llegada anticipada: timer > 0xa →
  estado 0; cola: cadena de oleadas + bl 0x68c8a (bloque común).
- **Caso 4 (0x6802a..)**: clon del state-2 de §36.24.3 con **radio
  getRandom(0x50=80)** (vs 50) y misma imagen g_anParticleData[def[4]*7+
  rand(4)]; resto idéntico (rec[0x24]=0xff, sel=%3, tabB).
- **HIPÓTESIS (no verificada, anotada como tal)**: los cuerpos restantes
  (0x6808f..0x6846c, casos 5..17) son variantes del mismo esqueleto
  (gate byte[0] → spawn con radios/rangos distintos → cola común
  persecución/llegada/cadena). Verificar caso a caso solo si el port lo
  exige; la cabeza común ya está cerrada.

## 36.31 U-F0.73 [C04] (2026-12-15, tarde, rev. 63) — CORRECCIÓN de §36.29.1: fórmula del jt verificada con el helper

Decodificado `__gnu_thumb1_case_uhi` 0x6e9a4 insn-a-insn:
`lr = tabla` (el bl @0x67d58 deja lr = 0x67d5c); `target = lr + 2·tabla[idx]`
(lsls #1 ANTES de sumar). **Fórmula correcta: target = 0x67d5c + 2·offset**
(la de §36.29.1, base 0x67d60 + offset sin ×2, queda RETIRADA — 3er error
aritmético del día; lección reiterada: verificar la fórmula con el helper).

Tabla corregida (offset → target):
0x12→0x67d80, 0x1a→0x67d90, 0x55→0x67e06, 0xe1→0x67f1e, 0x162→0x68026,
0x1ac→0x680b8, 0x214→0x68184, 0x290→0x6827c, 0x2e8→0x68330, 0x32f→0x683ba,
0x391→0x6847e, 0x424→0x685a4, 0x497→0x6868e, 0x521→0x6879e, 0x5ae→0x688b8,
0x62f→0x689ba, 0x68f→0x68ada, 0x70a→0x68bd0.
CONSISTENCIA: casos 0/1 → 0x67d80/0x67d90, que contienen los
`bl 0x68a84` que §10.2.3 ya había localizado en 0x67d8a/0x67d9a ✓.

Reencuadre de §36.29.2/§36.30: el bloque de spawn circular trazado
(0x67dbc..0x67e04) NO es la entrada del caso 2 — es código compartido;
la entrada real del caso 2 es 0x67e06 (gate byte[0]: ==2 → spawn
0x67e1a, ==3 → persecución 0x67e98, otro → siguiente j). El contenido
trazado sigue válido; cambian las etiquetas de caso/entrada. Caso 3 →
0x67f1e; caso 4 → 0x68026 (gate 0x68020..0x68028 + init 0x6802a ✓).

Pendiente real de casos: 0x680b8, 0x68184, 0x6827c, 0x68330, 0x683ba,
0x6847e, 0x685a4, 0x6868e, 0x6879e, 0x688b8, 0x689ba, 0x68ada, 0x68bd0
(casos 5..17 — 12 entradas, la cola del jt).

## 36.32 U-F0.74 [C04] (2026-12-15, tarde, rev. 64) — caso 5 (0x680b8..0x68184): ÓRBITA

Gate: byte[0]==2 → `b 0x687b0` (zona del caso 13, code-sharing);
==3 → 0x680c8; otro → siguiente j. Cuerpo (==3):

- **ROTACIÓN ORBITAL**: con matriz fija [1008, −178; +178, 1008] / 1024
  (≈ rotación de **+10° por frame**: cos≈0.984, sin≈0.174) alrededor del
  centro def[0x10]/def[0x14]:
  `rec[4] = tx + (1008·(x−tx) − 178·(y−ty)) >> 10`;
  `rec[8] = ty + (178·(x−tx) + 1008·(y−ty)) >> 10` (asrs #0xa = /1024);
  **y a continuación rota TAMBIÉN el objetivo** rec[0xc]/rec[0x10] con
  la misma matriz — el punto de mira gira con la órbita.
- Después: persecución normal del objetivo rotado (rec[4] +=
  (rec[0xc]−rec[4])/rec[0x14], __divsi3), **vida −0xa** (variante vs
  −0xf de otros casos), llegada |Δ|≤9 + cadena/bloques comunes hacia
  0x68184.
- Quirk aritmético: la rotación usa multiplicación por 63<<4 (=1008) y
  178 con corrección de signo via rsbs (−178 para el término cruzado de
  rec[4], +178 para el de rec[8]) — matriz de rotación en Q6.10-ish
  aproximada, tal cual el binario.

Los tipos de partícula del caso 5 son los que ORBITAN (anillos/espirales).

## 36.33 U-F0.75 [C04] (2026-12-15, tarde, rev. 65) — caso 6 (0x68184..0x68936): spawn centro-pantalla → objetivo aleatorio

Gate: byte==2 → spawn 0x68198; ==3 → persecución 0x681f8 (cola común);
otro → siguiente j.

Spawn (0x68198):
- `container[0x10] = g_nCameraX + CX` (slots 0x79468 + 0x79210, valores
  reales doble-deref) y `container[0x14] = g_nCameraY + CY`
  (0x7946c + 0x79214) — el CENTRO de la pantalla en coords de mundo.
- getRandom(4) → `rec[0x1c] = g_anParticleData[def[4]*7 + rand]`;
  rec[0x20]=0; rec[0x24]=0xff; rec[4]/rec[8] = centro (container[0x10]/
  [0x14]).
- **Objetivo ALEATORIO en pantalla**: `rec[0xc] = getRandom(*(0x791F8)=
  SCRWIDTH-ish 0x1ec190)` y `rec[0x10] = getRandom(*(0x79200)=
  SCRHEIGHT 0x1ec18c)` (cola compartida 0x68930: str rec[0x10];
  velocidad r0=5 → b 0x68bec).
- Luego persecución estándar (0x681f8 → cola común).

Uso probable: partículas que vuelan del centro hacia un punto aleatorio
de la pantalla (explosiones/destellos de habilidad). El gate del draw
(container[4] ∈ {4,6} dibuja siempre) sugiere que estos tipos son los
"siempre visibles".

## 36.34 U-F0.76 [C04] (2026-12-15, tarde, rev. 66) — caso 7 (0x6827c..): spawn con randSigned; estado 1 con cuerpo propio

- Gate: ==2 → 0x682e6 (variante B, sin trazar fina); ==3 → 0x68392
  (persecución, cola común); **==1 → 0x68296 (spawn variante A)** —
  primer caso con cuerpo propio para state 1; otro → siguiente j.
- **Variante A (0x68296)**: rand(4) → img (patrón común);
  rec[0x20]=0; rec[0x24]=0xff;
  `rec[4] = def[0x10] + randSigned(25)`; `rec[8] = def[0x14] − rand(50)`;
  `rec[0xc] = randSigned(50)`; `rec[0x10] = def[0x14] − 0x32`;
  `rec[0x14] = rand(3)+1` (vel 1..2 — lenta) → b 0x68700 (state=3).
- **Helper NUEVO sin dynsym 0x6bbd4 (30 B): randSigned(n)** = 
  `r = getRandom(n)+1; if decideRunByRandomRate(0x32) → r = −r; return r`
  — aleatorio con signo, 50% negativo.
- Variante B (0x682e6): mismo patrón de imagen, detalles sin trazar.

Los offsets aleatorios (±25/−50) sugieren polvo/chispas alrededor del
punto de impacto con deriva hacia abajo.

## 36.35 U-F0.77 [C04] (2026-12-15, tarde, rev. 67) — caso 8 (0x68330..0x683ba): chispas flotantes a velocidad constante — COMPLETO

- Gate: ==2 → spawn 0x68342; ==3 → 0x68392; otro → siguiente j.
- **Spawn (0x68342)**: img patrón común; rec[0x20]=0; rec[0x24]=0xff;
  `rec[4] = def[0x10] + randSigned(9)`; `rec[8] = def[0x14] +
  randSigned(10)`; `rec[0xc] = randSigned(1)`; `rec[0x10] = def[0x14] −
  0x12`; `rec[0x14] = rand(3)+1` (vel 1..2) → b 0x6865a (state=3).
- **Persecución NO estándar (0x68392) — velocidad constante, no
  interpolación**: si `rec[0x18] == 0` Y `bit0 de g_nGameCounter
  (u32 .bss 0x1ea100, slot 0x79250, NOMBRE REAL dynsym) == 0` →
  `rec[4] += rec[0xc]` (¡rec[0xc] usado como VELOCIDAD x en este tipo!);
  `rec[8] -= rec[0x14]` (deriva vertical constante); vida −0xa;
  → b 0x68680 (cola común).
- Quirk: el drift x va a media tasa (solo frames pares de
  g_nGameCounter — 30 Hz efectivo).

En este tipo rec[0xc] NO es x-objetivo sino velocidad horizontal — el
layout de campos es por-tipo en la práctica (documentar así en el port:
union semántica por tipo).

## 36.36 U-F0.78 [C04] (2026-12-15, tarde, rev. 68) — caso 9 del jt (0x683ba..0x684de): máquina de estados por BYTE con switch libgcc — COMPLETO

Entrada jt: 0x32f → **0x683BA** (target = 0x67d5c + 2·0x32f ✓ verificado).
El caso 9 NO es un spawn plano como los casos 2-8: es una **máquina de
estados de 4 estados (0..3) del registro**, despachada por un SEGUNDO
switch dentro del bloque del tipo.

### 36.36.1 Estructura del dispatcher confirmada (CORRECCIÓN a §36.28/§36.35)

- **0x68c90 NO es kill — es el bloque CONTINUE interno** del bucle doble
  de updateAllParticleObject: `[sp,0xc]++`; si `[sp,0xc]` <
  `container[0x1c]` → long-branch a 0x67d42 (siguiente REGISTRO); si no →
  procesa kill-request `container[0x18]` (=1 → `container[0xc]`=−1,
  `[0x18]`=0, **m_bCallSortParticleEffect**=1 — semántica de §36.28
  correcta, pero 0x68ca8 es la COLA del CONTINUE, no su entrada) →
  `[sp,0x18]++`; si < `m_nCurrentParticleObjectCount` (slot 0x79DC0 ✓) →
  long-branch a 0x67d2a (siguiente CONTENEDOR); si no → salida. Los `bl`
  a 0x68c90 desde los casos son **continue**: NUNCA retornan al bl.
- 0x68c8a = `registro[0x20]++` (timer) + continue; 0x68c86 = kill-request
  (`container[0x18]`=1) + timer++ + continue.
- Prólogo del dispatcher: r7 = 0x67d22 + 0x12192 = **0x79EB4** (base GOT,
  verificada con el slot 0x79DC0 → m_nCurrentParticleObjectCount ✓); jt
  despacha sobre `container[0]` = `def[0x10]` (≤0x11, si no → continue).

### 36.36.2 El switch por byte: helper libgcc __gnu_thumb1_case_uqi

- **0x6E990 = `__gnu_thumb1_case_uqi`** (dynsym GLOBAL, 18 B — NO es
  helper nuevo; hermano de case_uhi 0x6e9a4 de §36.31). Modifica lr:
  `lr = (lr&~1) + 2·byte[lr + r0]` → salto relativo a la dirección de
  retorno, indexado por r0 (el byte de estado), con tabla de bytes INLINE
  en el flujo de código.
- Entrada 0x683BA: `(s8)registro[0]` en r0; guard `cmp #3; bls` — si
  estado > 3 → continue (protege el switch: un byte >3 indexaría bytes de
  código). Tabla inline en **0x683CA**: bytes 0x80,0x02,0x11,0x41 →
  estado 0→0x684CA, 1→0x683CE, 2→0x683EC, 3→0x6844C.
- Estado inicial: createParticleObject (§36.27, init 0x67be0..0x67bf2)
  escribe el byte de estado en `registro+0` (= container+0x20+0x28k, el
  bucle avanza r2 ANTES del cuerpo) con **1 o 2** según
  `(1<<def[0x10]) & 0x1E80` (bits 7,9,10,11,12). Tipo 9 = bit 9 ∈ 0x1E80
  → **estado inicial 1** (el "flag=1/2" de §36.27 ES el byte de estado).

### 36.36.3 La máquina de estados del tipo 9

- **estado 1** (0x683CE): `container[0x10] = g_nCameraX + *(0x1EC188)`;
  `container[0x14] = g_nCameraY + *(0x1EC184)`; → 0x684B0: timer=0;
  `vel = getRandom(0x32)+1`; estado=0; continue.
- **estado 0** (0x684CA): timer++; si timer ≤ vel → continue (espera);
  si timer > vel → estado=2 (0x68bf6); continue.
- **estado 2** (0x683EC): timer=0;
  `rec[0x1c] = g_anParticleData[tipo*7 + getRandom(4)]` (slot 0x79DC8 ✓ —
  palabras 0..3 del def = índices de imagen; el def es 7 palabras);
  rec[0x24]=0xFF (vida); `rec[4] = container[0x10] +
  randSigned(*(0x1EC188))`; `rec[8] = container[0x14] +
  randSigned(*(0x1EC184))`; `rec[0xc] = randSigned(1)`;
  `rec[0x10] = rec[8] − getRandom(0xa) − 0x28`; → 0x68700:
  `vel = getRandom(3)+2` (str r0,[r5,#0x14]); → 0x6876c:
  `rec[0x18] = getRandom(2)`; → 0x68bf4: estado=3; continue.
- **estado 3** (0x6844C — BLOQUE COMPARTIDO con el caso 8, §36.35): si
  rec[0x18]==0 && (g_nGameCounter & 1)==0 → `rec[4] += rec[0xc]` (drift x
  a 30 Hz); `rec[8] −= rec[0x14]` (descenso a velocidad constante);
  vida −= 0xa; si `rec[8] < rec[0x10]` (llegó al objetivo) → 0x68594;
  si no → timer++ + continue.
- **0x68594** (fin de descenso): si `container[0x19]` (6º arg) != 0 →
  timer=0, estado=1 (REINICIA el ciclo); si == 0 → 0x68b60: estado=0 y,
  QUIRK: solo si este registro es el ÚLTIMO del contenedor
  (`k == container[0x1c]−1`) → kill-request (0x68c86); los registros no
  últimos reinician el ciclo aunque el contenedor vaya a morir.

Semántica neta: lluvia de partículas que aparecen cerca de la cámara,
esperan (estado 0/1), se dispersan alrededor del origen del contenedor
(estado 2), descienden a velocidad constante hasta un objetivo (estado 3)
y, si el 6º arg del def != 0, el ciclo se repite indefinidamente.
HIPÓTESIS (sin verificar): el ciclo con arg!=0 dura hasta que algo
externo libere el contenedor (freeParticleObjectUsingIndex 0x67c10).

### 36.36.4 Globals y slots (base GOT r7 = 0x79EB4, verificado)

- 0xfffff5b4 → slot 0x79468 = **g_nCameraX** (→0x131008) ✓;
  0xfffff5b8 → slot 0x7946c = **g_nCameraY** (→0x131004) ✓.
- 0xfffff35c → slot 0x79210 → R_ARM_RELATIVE → bss **0x1EC188** (SIN
  dynsym, sin nombre); 0xfffff360 → slot 0x79214 → bss **0x1EC184** (SIN
  dynsym). Vecinos de SCRHEIGHT 0x1EC18C / SCRWIDTH 0x1EC190. HIPÓTESIS
  (anotada como tal): radios/offsets de dispersión X/Y relativos a
  cámara, familia de dimensiones de pantalla. Pendiente: census de
  escritores para nombrarlos.
- 0xfffff14 → slot 0x79DC8 = **g_anParticleData** ✓; 0xfffff39c → slot
  0x79250 = **g_nGameCounter** ✓.
- randSigned = 0x6bbd4 (§36.34) reutilizado 3 veces en estado 2.

### 36.36.5 U-BM5.28 [C04] (2026-12-16, BRAVO) — censo de escritores de 0x1EC188/0x1EC184: RESUELTO (mitades de pantalla)

Censo completo de las 161 palabras de pool .text = `0xfffff35c` (slot
0x79210 → 0x1EC188) / `0xfffff360` (slot 0x79214 → 0x1EC184): 161/161
sitios resueltos insn-a-insn (ldr literal → ldr [GOTbase, lit] → acceso;
GOTbase = 0x79EB4 verificada en ambos escritores: `add r5, pc` @0x1b1fe
con lit 0x5ecb2 → 0x5ecb2+0x1b202 = 0x79EB4; `add r4, pc` @0x6e1f8 con
lit 0xbcb8 → 0xbcb8+0x6e1fc = 0x79EB4).

- **ESCRITORES (únicos, 4 str en 2 funciones; todo el resto son ldr):**
  - `initScreenSize` 0x1b1f5: `str r2,[r3]` @0x1b2b8 → **0x1EC188** y
    `str r2,[r3]` @0x1b2c4 → **0x1EC184**. Valor: r2 = *(slot 0x791F8)
    (width, arg0 escrito @0x1b20e) `asrs r2,r2,#1` @0x1b2b6 →
    **0x1EC188 = width>>1**; r2 = *(slot 0x791FC) (height, arg1 escrito
    @0x1b21c) `asrs r2,r2,#1` @0x1b2c2 → **0x1EC184 = height>>1**.
  - `GL_SetCurrentBuffer` 0x6e1f0: `str r1,[r0]` @0x6e20c → **0x1EC188**
    y `str r2,[r1]` @0x6e212 → **0x1EC184**. Valor: r1 = arg1 (width,
    escrito a *(0x791F8) @0x6e1fe) `asrs r1,r1,#1` @0x6e204 → width>>1;
    r2 = arg2 (height, escrito a *(0x791FC) @0x6e206) `asrs r2,r2,#1`
    @0x6e20a → height>>1.
- **Nombres** (familia SCR*): **0x1EC188 = g_nHalfScreenWidth**,
  **0x1EC184 = g_nHalfScreenHeight** (mitades exactas de SCRWIDTH
  0x1EC190 / SCRHEIGHT 0x1EC18C, recalculadas en cada resize/buffer).
- **HIPÓTESIS §36.36.4 RESUELTA (refinada)**: no son radios de
  dispersión propios; son las MITADES de pantalla. En
  updateAllParticleObject (lectores 0x68496/0x684a6 caso 9, 0x68728/
  0x6873e caso 7) se usan como rango de spawn/dispersión respecto a la
  cámara (p.ej. caso 9 @0x684ac..0x684b4: `ldr r3,[r3]` (=halfH) +
  `asrs r3,r3,#1` + `adds r3, r2, r3` con r2 = *(g_nCameraY) →
  rec[0x14] = cameraY + halfH/2; la dispersión cubre ±halfScreen/2).
- **85 funciones lectoras** (UI paint/touch de todos los menús,
  updateCamera 0x241f2/0x241f6, gamePlayingPaint 0x567d4/0x56852, etc.)
  — listado completo en el censo; sin escritores ocultos: el censo es
  exhaustivo (161/161 words, 0 sin resolver).

### 36.36.6 U-BM5.30 [C04] (2026-12-16, BRAVO) — HIPÓTESIS §36.36.3 RESUELTA: el ciclo de lluvia (arg!=0) solo termina por free externo

Censo BL/BLX de freeParticleObjectUsingIndex 0x67c10 (decodificador
Thumb BL correcto: S + J1/J2 XOR + imm10/imm11; validado contra los 11
callers conocidos de createParticleObject 0x67b50 — coinciden 11/11 con
el censo §18.2, incl. handleRemoveDropItem @0x4ee88):

- **5 callers, todos EXTERNOS al dispatcher de partículas** (ninguno en
  updateAllParticleObject 0x67d15 ni helpers):
  1. `bl` @0x25b98 — loadMap (teardown de mapa);
  2. `bl` @0x4e050 — clearDropItem;
  3. `bl` @0x4e95e — getDropItem;
  4. `bl` @0x4eea0 — handleRemoveDropItem (el mismo fn que CREA el
     contenedor de lluvia vía bl createParticleObject @0x4ee88);
  5. `bl` @0x58d12 — clearMyField.
- **Conclusión**: la lluvia (caso 9, container[0x19]!=0, §36.36.3) es
  un efecto ligado al ciclo de vida del DROP: se crea al soltar el item
  y su ciclo infinito solo lo corta un free externo — la retirada del
  drop (clear/get/handleRemove) o el teardown de mapa/campo. Nada en el
  propio updater mata el contenedor (coherente con el kill-si-último
  @0x68c86 que solo actúa cuando arg==0). HIPÓTESIS CONFIRMADA
  estructuralmente; el port particle.c no necesita timer propio.

## 36.37 U-F0.79 [C04] (2026-12-15, tarde, rev. 69) — caso 10 del jt (0x6847e..0x685a4): lluvia hacia abajo — COMPLETO

Entrada jt: 0x391 → **0x6847E** (0x67d5c + 2·0x391 = 0x67d5c+0x722 ✓).
Mismo patrón que el caso 9 (§36.36): guard `(s8)registro[0] > 3 →
continue` + switch por byte vía `__gnu_thumb1_case_uqi` 0x6E990. Tabla
inline en **0x6848E** (bytes de los halfwords 0x021E/0x6C39: 1E 02 39 6C)
→ estado 0→0x684CA, 1→0x68492, 2→0x68500, 3→0x68566 (los 4 targets
verificados con entrada limpia; error mío inicial de bytes corregido
decodificando los halfwords, no los bytes sueltos).

- **estado 1** (0x68492): `container[0x10] = g_nCameraX + *(0x1EC188)`;
  `container[0x14] = g_nCameraY + (*(0x1EC184) >> 1)` — DIFERENCIA con el
  caso 9: offset Y a la MITAD (asrs #1 en 0x684ae). → cola compartida
  0x684b0: timer=0, `vel = getRandom(0x32)+1`, estado=0, continue.
  QUIRK: `ldr r1,[r7,#0x40]` (0x68490) = slot 0x79EF4 = JUMP_SLOT
  **sprintf** — CARGA MUERTA (r1 se sobreescribe en 0x684b2 sin usar).
- **estado 0** (0x684CA): BLOQUE COMPARTIDO con el caso 9 (timer++ /
  espera hasta timer > vel / → estado 2).
- **estado 2** (0x68500) — CORRECCIÓN: el bloque 0x68500..0x68564 que el
  handoff etiquetaba "variante B de caso 7" ES el estado 2 del caso 10
  (retiro esa etiqueta). timer=0; `rec[0x1c] =
  g_anParticleData[tipo*7 + getRandom(4)]`; vida=0xFF;
  `rec[4] = container[0x10] + randSigned(*(0x1EC188))`;
  `rec[8] = container[0x14] + randSigned(*(0x1EC184) >> 1)` (asrs #1 en
  0x6853a); `rec[0xc] = randSigned(1)`; `rec[0x10] = rec[8] +
  *(0x1EC184) + getRandom(*(0x1EC184))` — objetivo Y ABAJO del spawn (el
  caso 9 ponía el objetivo ARRIBA: rec[8]−rand(10)−40). QUIRK: `movs
  r0,#5` (0x6855e) MUERTO — r0 lo pisa `bl getRandom` en 0x686fa. →
  0x686fa: `vel = getRandom(3)+3` (3..5); → 0x68702/0x6876c:
  `rec[0x18] = getRandom(2)`; → 0x68bf4: estado=3; continue.
- **estado 3** (0x68566): drift gate idéntica a la del caso 8/9
  (rec[0x18]==0 && (g_nGameCounter&1)==0 → `rec[4] += rec[0xc]`).
  DIFERENCIAS con el caso 9: `rec[8] += rec[0x14]` (ADDS — movimiento
  hacia ABAJO; el caso 9 RESTABA) y `vida −= 5` (el caso 9 −0xa);
  llegada cuando `rec[8] > rec[0x10]` (bgt — objetivo abajo; el caso 9
  blt con objetivo arriba) → 0x68594, cola COMPARTIDA del caso 9:
  container[0x19]!=0 → timer=0/estado=1 (ciclo); ==0 → 0x68b60 estado=0
  + kill-request SOLO si es el último registro del contenedor.

Semántica neta: lluvia hacia abajo (gravedad positiva), vida 5/tick,
dispersión Y a mitad de radio. Comparte con el caso 9: handler estado 0,
cola 0x684b0, cola de llegada 0x68594/0x68b60, drift gate.

### 36.37.1 Mapa actualizado de la región (para casos 11-12)

- 0x685a4 = **caso 11** (jt 0x424): if-chain por estado (2→0x68608,
  3→0x68660, 1→0x685ba, otro → continue), SIN tabla libgcc. Asoma: estado
  3 SUBE (rec[8]−=vel, objetivo rec[0x10]=−0xa, rec[0xc]=randSigned(1),
  rec[0x10]=−10 vía cola 0x686f6), sin decremento de vida en estado 3.
- 0x6868a = **caso 12** (jt 0x497): if-chain (2→0x68706, 3→0x68774,
  1→0x6869e). Asoma en estado 1: `rec[0xc] = randSigned(r4)` con r4 =
  índice de registro k del preámbulo (QUIRK a verificar) y
  `rec[0x10] = *(0x79200-slot→G3) + 0xa`.
- 0x686f6/0x686fa = colas compartidas de estado 1/2 (rec[0x10] y
  vel=rand(3)+3); 0x68700 = `str r0,[r5,#0x14]` + estado=3 vía
  0x68702→0x6876c→0x68bf4.
- Pendiente: caso 11 (U-F0.80), caso 12 (U-F0.81), casos 13-17 (0x6879e,
  0x688b8, 0x689ba, 0x68ada, 0x68bd0), helper 0x68810.

## 36.38 U-F0.80 [C04] (2026-12-15, tarde, rev. 70) — caso 11 del jt (0x685a4..0x6868a): ascenso al techo con ciclo 2↔3 — COMPLETO

Entrada jt: 0x424 → **0x685A4** (0x67d5c + 2·0x424 = 0x67d5c+0x848 ✓).
A diferencia de los casos 9-10 (tabla libgcc), el caso 11 despacha por
**if-chain** sobre el byte de estado: `cmp 2 → 0x68608; cmp (s8)3 →
0x68660; cmp 1 → 0x685ba; otro → continue` (el valor con signo se guarda
en [sp,#4] para reutilizarlo después).

- **estado 1** (0x685ba): timer=0; `rec[0x1c] =
  g_anParticleData[tipo*7 + getRandom(4)]`; vida=0xFF;
  `rec[4] = container[0x10] + randSigned(*(0x1EC188))`;
  `rec[8] = container[0x14] + getRandom(SCRHEIGHT)` — **NOMBRE RESUELTO**:
  slot 0x79200 → R_ARM_RELATIVE → bss **0x1EC18C = SCRHEIGHT** (dynsym ✓;
  el slot vecino 0x79204 → 0x1EC190 = SCRWIDTH, servirá para casos 12+).
  `rec[0xc] = randSigned(r0)` con r0 = [sp,#4] = (s8)rec[0] = 1 — el byte
  de estado recién leído se usa como ARGUMENTO (con estado 1 ≡
  randSigned(1)). `rec[0x10] = −0xa` (objetivo ARRIBA, junto al techo);
  → cola 0x686fa: `vel = getRandom(3)+3`; → 0x68702→0x6876c:
  `rec[0x18] = getRandom(2)`; → 0x68bf4: estado=3; continue.
- **estado 2** (0x68608): timer=0; img (mismo patrón); vida=0xFF;
  `rec[4] = container[0x10] + randSigned(*(0x1EC188))`;
  `rec[8] = container[0x14] + getRandom(0x32)`; → CAE en 0x68644
  (compartido): `rec[0xc] = randSigned(1)`;
  `rec[0x10] = −0xa`; `vel = getRandom(3)+3`; r0 = [sp,#4] = 2 →
  0x6876c: `rec[0x18] = getRandom(2)` — QUIRK elegante: el byte de estado
  guardado se recicla como argumento de getRandom; estado=3; continue.
- **estado 3** (0x68660): drift gate idéntica (rec[0x18]==0 &&
  (g_nGameCounter&1)==0 → `rec[4] += rec[0xc]`); `rec[8] −= rec[0x14]`
  (ASCENSO); **SIN decremento de vida** (vida se queda en 0xFF);
  llegada `rec[8] < rec[0x10]` → 0x68688 → **b 0x68b54** (cola DIFERENTE
  de la de los casos 9/10): `container[0x19]`==0 → 0x68b60: estado=0 +
  kill-request SOLO si último registro; !=0 → estado=**2** (0x68b5c) +
  timer++ + continue → **CICLO 2↔3** (los casos 9/10 ciclaban 1→0→2→3).

Semántica neta: partículas que suben hacia el techo desde posiciones
aleatorias (estado 1) o desde el origen del contenedor con offset
rand(50) (estado 2), y reciclan 2↔3 indefinidamente. Quirk: sin vida en
descenso, la ÚNICA salida del ciclo es `container[0x19]==0` con el
registro último del contenedor (kill-request 0x68c86).

Globals: slot 0x79200 = **SCRHEIGHT** (0x1EC18C) — se añade a la lista de
nombres reales del clúster; 0x1EC188/0x1EC184 siguen sin nombre.

## 36.39 U-F0.81 [C04] (2026-12-15, tarde, rev. 71) — caso 12 del jt (0x6868a..0x6879e): descenso al suelo, ciclo 2↔3 — COMPLETO

Entrada jt: 0x497 → **0x6868A** (0x67d5c + 2·0x497 = 0x67d5c+0x92E ✓).
If-chain por estado como el caso 11: `cmp 2 → 0x68706; cmp (s8)3 →
0x68774; cmp 1 → 0x6869e; otro → continue`. El valor (s8) del byte de
estado se guarda en **r4** al entrar y se REUTILIZA más abajo (ver QUIRK).

- **estado 1** (0x6869e): timer=0; img = g_anParticleData[tipo*7+rand(4)];
  vida=0xFF; `rec[4] = container[0x10] + randSigned(*(0x1EC188))`;
  `rec[8] = container[0x14] + randSigned(*(0x1EC184))` (dispersión Y
  COMPLETA, sin el >>1 de los casos 9-10); `rec[0xc] = randSigned(r4)` —
  **CORRECCIÓN de la hipótesis de §36.37.1**: r4 NO es el índice de
  registro del preámbulo, es el **byte de estado** guardado en la
  if-chain (0x6868c-0x68690: ldrb/lsls/asrs) — con estado 1 ≡
  randSigned(1); `rec[0x10] = SCRHEIGHT + 0xa` (slot 0x79200 =
  SCRHEIGHT ✓ — objetivo DEBAJO del borde inferior); → cola 0x686fa:
  `vel = getRandom(3)+3`; → 0x68702→0x6876c: `rec[0x18] = getRandom(2)`;
  → 0x68bf4: estado=3; continue.
- **estado 2** (0x68706): timer=0; img; vida=0xFF;
  rec[4] = container[0x10] + randSigned(*(0x1EC188));
  rec[8] = container[0x14] + randSigned(*(0x1EC184));
  `rec[0xc] = randSigned(1)`; `rec[0x10] = SCRHEIGHT + 0xa`;
  `vel = getRandom(3)+3`; r0 = r4 = (s8)rec[0] = **2** (de nuevo el byte
  de estado reciclado como argumento) → 0x6876c:
  `rec[0x18] = getRandom(2)`; estado=3; continue.
- **estado 3** (0x68774): drift gate idéntica (rec[0x18]==0 &&
  (g_nGameCounter&1)==0 → rec[4]+=rec[0xc]); `rec[8] += rec[0x14]`
  (DESCENSO — coherente con el objetivo SCRHEIGHT+10);
  **SIN decremento de vida** (como el caso 11); llegada
  `rec[8] > rec[0x10]` → 0x6879c → b **0x68b54** (cola compartida con el
  caso 11: container[0x19]==0 → estado=0 + kill-si-último-registro;
  !=0 → estado=2 → **CICLO 2↔3**); no llegada → timer++ + continue.

Semántica neta: gemelo del caso 11 pero hacia ABAJO (spawn alrededor del
origen, descenso hastaSCRHEIGHT+10, reciclado 2↔3 sin vida, única salida
kill si arg==0 en el último registro).

Familia de globals confirmada: slot 0x79200 → SCRHEIGHT (0x1EC18C) en los
3 usos de este caso (estados 1 y 2); 0x1EC188/0x1EC184 siguen sin nombre.
Siguiente: caso 13 (0x521 → 0x6879E, empieza con otra if-chain cmp
2→0x687b0).

## 36.40 U-F0.82 [C04] (2026-12-15, tarde, rev. 72) — caso 13 del jt (0x6879e..0x688b8): abanico diagonal + persecución estándar (oleada) — COMPLETO

Entrada jt: 0x521 → **0x6879E** (0x67d5c + 2·0x521 = 0x67d5c+0xA42 ✓).
If-chain: `cmp 2 → 0x687b0; cmp (s8)3 → 0x68834; otro → continue` — SOLO
estados 2 y 3 tienen cuerpo (estados 0/1 = congelado).

- **estado 2** (0x687b0): rand(4); timer=0; img =
  g_anParticleData[tipo*7+rand(4)]; vida=0xFF;
  rec[4] = container[0x10]; rec[8] = container[0x14];
  `rec[0xc] = container[0x10] + m_anDiagonalDirection[k & 3] *
  getRandom(0x50)` — **NOMBRE RESUELTO**: slot 0x79DCC → R_ARM_RELATIVE →
  bss **0x7EEC0 = m_anDiagonalDirection** (dynsym GLOBAL, 32 B = 4×8;
  stride 8 vía `lsls r3,#3`; k = índice de registro [sp,0xc]; el idiom
  0x80000003+bpl es corrección de signo MUERTA para k≥0). Abanico
  DIAGONAL: cada registro toma una de 4 direcciones según su índice mod
  4, escalada por rand(80) — sin OOB (4 entradas exactas). → 0x68810:
  `r4 = m_anDiagonalDirection + (k&3)*8` y long-branch a **0x68928**
  (cola COMPARTIDA con el preámbulo 0x67dbc de los casos 2/3, §36.29 —
  completa rec[0x10] y estado; ver U-F0.83). **El "helper 0x68810" del
  handoff NO existe como función**: es el fall-through del bloque.
- **estado 3** (0x68834): PERSECUCIÓN ESTÁNDAR bidimensional, misma
  fórmula que U-F0.66 estado 3: `r4 = rec[0xc]` (0x68834, verificado por
  bytes: halfword 0x68EC); `rec[4] += (rec[0xc] − rec[4]) / rec[0x14]`
  vía **__aeabi_idiv/__divsi3 0x6e9b8** (dynsym ✓, blx); ídem Y con
  rec[0x10] objetivo; `vida −= 0xf` (SIN check de muerte en este camino);
  llegada con el truco +9/cmp 0x12 en AMBOS ejes (`|Δx|≤9 && |Δy|≤9`)
  **Y** `timer > 0x14`:
  - este registro → estado=0 (queda DORMIDO: los estados 0/1 no tienen
    cuerpo en este caso);
  - si NO es el último registro del contenedor → continue;
  - si es el ÚLTIMO: `container[0x19]`==0 → 0x68c86 kill-request;
    !=0 → 0x688a0: **RESET de TODOS los registros del contenedor a
    estado=2** (bucle strb sobre container+0x20+0x28k, r3 <
    container[0x1c]) → RELANZA LA OLEADA completa.
- Semántica neta: OLEADA DIAGONAL — en estado 2 cada registro fija como
  destino (rec[0xc]) un punto diagonal al origen del contenedor
  (dirección k mod 4, magnitud aleatoria); en estado 3 converge a ese
  destino con la persecución estándar; al llegar el ÚLTIMO registro, la
  oleada completa se relanza (reset a estado 2) si arg≠0.

Globals nuevos resueltos: slot 0x79DCC = **m_anDiagonalDirection**
(0x7EEC0, 32 B) — se añade a la lista de nombres reales; helper
0x6e9b8 = __aeabi_idiv/__divsi3 (dynsym, NO helper nuevo). Siguiente:
caso 14 (0x5ae → 0x688B8) + la cola compartida 0x68928.

## 36.41 U-F0.83 [C04] (2026-12-15, tarde, rev. 73) — caso 14 del jt (0x688b8..0x689ba): oleada en ABANICO (3 direcciones) + cola compartida 0x68928 — COMPLETO

Entrada jt: 0x5ae → **0x688B8** (0x67d5c + 2·0x5ae = 0x67d5c+0xB5C ✓).
If-chain: `cmp 2 → 0x688ca; cmp (s8)3 → 0x68936; otro → continue`.
GEMELO del caso 13 con abanico de 3 en vez de 4 diagonales:

- **estado 2** (0x688ca): rand(4); timer=0; img; vida=0xFF;
  rec[4] = container[0x10]; rec[8] = container[0x14]; r0 = rand(0x50) →
  sp[0x10]; **`blx 0x6ea94` con (r0=k, r1=3) = `__aeabi_idivmod`** (dynsym
  ✓ — usa el RESTO r1 = k % 3, no máscara); `r1 = (k%3)*8`;
  `rec[0xc] = container[0x10] + m_anFanShapeDirection[k%3] * rand(0x50)`
  — **slot 0x79DD0 → 0x7EEA8 = m_anFanShapeDirection** (dynsym GLOBAL,
  24 B = 3×8 ✓; corrige la dirección del handoff, que daba el SLOT, no el
  global). → 0x68924: `r4 = m_anFanShapeDirection + (k%3)*8` →
  **0x68928 (COLA COMPARTIDA)**: `r3 = *(r4+4)` (SEGUNDA palabra de la
  entrada de 8 B); `rec[0x10] = container[0x14] + r3 * rand(0x50)`;
  `movs r0,#5` → 0x68bec: `vel = getRandom(3)+5`; 0x68bf4: estado=3;
  continue. ESTA cola también la usa el preámbulo 0x67dbc de los casos
  2/3 (§36.29) y el estado 2 del caso 13 (§36.40) — misma semántica.
- **estado 3** (0x68936): COPIA byte-a-byte de la persecución del caso 13
  (§36.40): rec[0xc]/rec[0x10] objetivos via __divsi3, vida−0xf sin
  check, llegada |Δ|≤9 en ambos ejes + timer>0x14, registro → estado=0,
  último registro: arg==0 → kill-request, arg≠0 → reset de TODOS los
  registros a estado=2 (relanza la oleada).

Semántica neta: OLEADA EN ABANICO — 3 direcciones (k mod 3, división
real) desde el origen, convergencia a los destinos y relanzamiento.
Diferencias con el caso 13: tabla (m_anFanShapeDirection 3×8 vs
m_anDiagonalDirection 4×8), índice (idivmod vs máscara &3) y el sign-fix
0x80000003 AQUÍ sí es real (resto de idivmod puede ser 0..2, no negativo
— el idiom del caso 13 era el muerto).

Validación del método de slots: slot 0x79DD4 → 0x7F110 =
m_anParticleImageData (592 B) — coincide con el handoff ✓.
Siguiente: caso 15 (0x62f → 0x689BA).

## 36.42 U-F0.84 [C04] (2026-12-15, tarde, rev. 74) — caso 15 del jt (0x689ba..0x68ada): oleada diagonal de banda fija, respawn individual — COMPLETO

Entrada jt: 0x62f → **0x689BA** (0x67d5c + 2·0x62f = 0x67d5c+0xC5E ✓).
If-chain: `cmp 2 → 0x689cc; cmp (s8)3 → 0x68a48; otro → continue`.

- **estado 2** (0x689cc): rand(4); timer=0; img; vida=0xFF;
  rec[4] = container[0x10]; rec[8] = container[0x14];
  `rec[0xc] = container[0x10] + m_anDiagonalDirection[k & 3] *
  (getRandom(0x1e) + 0x14)` — MISMA tabla de 4 diagonales del caso 13
  (slot 0x79DCC ✓) y mismo índice k&3 con sign-fix muerto, pero
  **magnitud en BANDA FIJA 20..49** (rand(30)+20; el caso 13 usaba
  rand(80) crudo 0..79); `rec[0x10] = container[0x14] +
  m_anDiagonalDirection[k&3].word1 * (rand(30)+20)` (segunda palabra de
  la entrada, en línea — sin pasar por la cola 0x68928);
  `vel = getRandom(2)+3` (3..4; los casos 13/14 usaban rand(3)+5 vía
  0x68bec); b 0x68bf2: estado=3; continue.
- **estado 3** (0x68a48): persecución estándar idéntica (objetivos
  rec[0xc]/rec[0x10] via __divsi3) pero `vida −= 0x19` (**25** por tick;
  casos 13/14: −0xf) y llegada por la COLA COMPARTIDA **0x68b38**
  (truco +9/0x12 en ambos ejes) → **0x68b54**: `container[0x19]`==0 →
  0x68b60 (estado=0 + kill-si-último-registro); !=0 → estado=**2**
  (0x68b5c) + timer++ + continue → **CICLO 2↔3 con respawn INDIVIDUAL**
  (el registro que llega vuelve a lanzarse solo; NO relanza la oleada
  completa como los casos 13/14).

Semántica neta: oleada diagonal con magnitud acotada (20..49) y
velocidad 3..4; cada registro se relanza a sí mismo al llegar a su
destino si arg≠0. Vida −25/tick (sin check de muerte en update — posible
uso en draw, hipótesis).

Siguiente: caso 16 (0x68f → 0x68ADA) y caso 17 (0x70a → 0x68BD0) — con
ellos se cierra la tabla jt completa (18/18).

## 36.43 U-F0.85 [C04] (2026-12-15, tarde, rev. 75) — casos 16-17 del jt: TABLA jt CERRADA 18/18 — CORRECCIÓN de los 2 últimos targets del handoff

**Verificación contra la tabla cruda** (od en 0x67d5c, 18 u16: 0012 001a
0055 00e1 0162 01ac 0214 0290 02e8 032f 0391 0424 0497 0521 05ae 062f
068f 070a):
- caso 16: 0x67d5c + 2·0x68f = **0x68A7A** (el handoff decía 0x68ADA —
  ERROR aritmético; 0x68ADA es una continuación interna del bloque).
- caso 17: 0x67d5c + 2·0x70a = **0x68B70** (el handoff decía 0x68BD0 —
  ERROR; 0x68BD0 es continuación interna). Ambos targets reales son
  if-chains con entrada limpia ✓. **jt 18/18 verificada byte a byte.**

### 36.43.1 Caso 16 (0x68A7A): diagonal de banda 20..79, respawn individual

If-chain: `cmp 2 → 0x68a8c; cmp (s8)3 → 0x68b08; otro → continue`.
- estado 2 (0x68a8c): rand(4); timer=0; img; vida=0xFF;
  rec[4]/rec[8] = origen del contenedor;
  `rec[0xc] = container[0x10] + m_anDiagonalDirection[k&3] *
  (getRandom(0x3c) + 0x14)` (banda 20..79; misma tabla 4 diagonales del
  caso 13, slot 0x79DCC ✓); continuación 0x68ada:
  `rec[0x10] = container[0x14] + DiagDir[k&3].word1 * (rand(60)+20)`;
  `vel = getRandom(3)+6` (6..8); estado=3 (0x68bf2).
- estado 3 (0x68b08): persecución estándar, vida−0xf, llegada por la
  cola compartida 0x68b38 → 0x68b54 → ciclo 2↔3 con respawn INDIVIDUAL
  (como el caso 15).

### 36.43.2 Caso 17 (0x68B70): abanico rand(50), relanza oleada

If-chain: `cmp 2 → 0x68b82; cmp (s8)3 → 0x68c0c; otro → continue`.
- estado 2 (0x68b82): rand(4); timer=0; img; vida=0xFF; origen;
  `__aeabi_idivmod(k,3)` → k%3;
  `rec[0xc] = container[0x10] + m_anFanShapeDirection[k%3] *
  getRandom(0x32)` (slot 0x79DD0 ✓; DIFERENCIA con el caso 14: rand(50),
  el 14 usa rand(80)); continuación 0x68bd0:
  `rec[0x10] = container[0x14] + FanShape[k%3].word1 * rand(50)`;
  `vel = getRandom(3)+5`; estado=3 (0x68bf4).
- estado 3 (0x68c0c): persecución estándar, vida−0xf; llegada con
  polaridad INVERTIDA (bhi/ble → caída = llegó; mismo predicado que los
  casos 13/14) → estado=0; último registro: arg==0 → kill-request
  (0x68c86); arg≠0 → RESET de todos los registros a estado=2 (0x68c6e,
  relanza la oleada — como 13/14).

### 36.43.3 Familia oleada completa (casos 13-17)

| caso | tabla | índice | magnitud | vel | vida/tick | al llegar (arg≠0) |
|------|-------|--------|----------|-----|-----------|-------------------|
| 13 | Diagonal 4×8 | k&3 | rand(80) | rand(3)+5 | −15 | reset OLEADA |
| 14 | Fan 3×8 | k%3 | rand(80) | rand(3)+5 | −15 | reset OLEADA |
| 15 | Diagonal 4×8 | k&3 | rand(30)+20 | rand(2)+3 | −25 | respawn individual |
| 16 | Diagonal 4×8 | k&3 | rand(60)+20 | rand(3)+6 | −15 | respawn individual |
| 17 | Fan 3×8 | k%3 | rand(50) | rand(3)+5 | −15 | reset OLEADA |

Todos: persecución estándar __divsi3 hacia el destino, llegada |Δ|≤9 en
ambos ejes (+9/cmp 0x12) + timer>0x14, registro → estado=0; con arg==0
kill-request solo en el último registro.

## 36.44 U-F0.86 [C04] (2026-12-15, tarde, rev. 76) — casos 0-1: wrappers finos; DISPATCHER DE PARTÍCULAS COMPLETO (18/18 + wrappers)

- **caso 0** (0x67d80): `if rec[0]==2 → b 0x6802a` (comparte el CUERPO de
  spawn del caso 4, §36.30 — entra justo tras su if-chain); si no →
  `bl 0x68a84` — cae en MEDIO de la if-chain del caso 16 (`cmp r3,#3`):
  estado 3 → 0x68b08 (persecución del caso 16), otro → continue.
  Code-sharing por caída en if-chain ajena.
- **caso 1** (0x67d90): `if rec[0]==2` → spawn PROPIO (0x67d9e: rand(4),
  timer=0, img, rand(0x64)=100) → preámbulo compartido 0x67dbc (§36.29:
  vida=255, rec[4/8]=origen, rec[0xc] con m_anDiagonalDirection +
  rand(0x64)+0x1e, helper 0x68810) → cola 0x68928 (§36.41); si no →
  `bl 0x68a84` (mismo sharing: estado 3 → persecución del caso 16).

Con esto el dispatcher updateAllParticleObject queda CARACTERIZADO AL
COMPLETO: jt 18/18 (§36.43) + wrappers 0/1 + bloques compartidos
(0x67dbc, 0x684b0, 0x68594/0x68b54/0x68b60, 0x68b38, 0x68928, 0x68bec/
0x68bf2/0x68bf4/0x68bf6, 0x68c86/0x68c8a/0x68c90) + helpers libgcc
(__gnu_thumb1_case_uqi 0x6e990, __gnu_thumb1_case_uhi 0x6e9a4,
__aeabi_idiv/__divsi3 0x6e9b8, __aeabi_idivmod 0x6ea94, getRandom
0x6baf4, randSigned 0x6bbd4 sin dynsym) + tablas m_anDiagonalDirection
(0x7EEC0, 4×8) y m_anFanShapeDirection (0x7EEA8, 3×8). Quedan fuera de
este cierre: variante byte==2 del caso 5 (§36.32 → b 0x687b0 = estado 2
del caso 17, ya explicado por §36.43.2) y la verificación de writers de
0x1EC184/0x1EC188 (globals sin nombre).

## 36.45 U-F0.87 [C04] (2026-12-15, B-F1, rev. 77) — WRITERS de 0x1EC184/0x1EC188 resueltos: GL_SetCurrentBuffer es el ÚNICO escritor del bloque de pantalla

Censo mecánico insn-a-insn (propagación de literales pc-rel con capstone
sobre .text completo 0x1b058..0x718cc, skipdata, resolución del idioma
ancla `ldr rA,[pc]` + `add rA,pc` + `ldr rB,[pc]` + `ldr/str [rA,rB]`,
con ventana de 40 insns y kill conservador de registros):

- Los slots GOT que apuntan al bloque .bss de pantalla:
  0x7920c→0x1EC180, 0x79214→0x1EC184 (CY), 0x79210→0x1EC188 (CX),
  0x79200→0x1EC18C (SCRHEIGHT), 0x79208→0x1EC194, 0x79204→0x1EC198,
  0x791f8→0x1EC190 (SCRWIDTH), 0x791fc→0x1EC19C, 0x791f4→0x1EC1A0
  (verificados contra el contenido de .got).
- **STORERS (censo de `str` de 2 niveles, puntero cargado + str [reg]):**
  exactamente 4 sitios, todos en **GL_SetCurrentBuffer @0x6e1f0**
  (0x90 B, dynsym):
  - 0x6e1fe `str r1,[r5]` → 0x1EC190 = arg1 (**SCRWIDTH**)
  - 0x6e206 `str r2,[r6]` → 0x1EC18C = arg2 (**SCRHEIGHT**)
  - 0x6e20c `str r1>>1` → 0x1EC188 = arg1/2 (**CX**, asrs #1)
  - 0x6e212 `str r2>>1` → 0x1EC184 = arg2/2 (**CY**, asrs #1)
  Firma: GL_SetCurrentBuffer(buffer, w, h): r0 = buffer (cmp #0/#1/#2),
  r1=w, r2=h. CIERRA la deuda del handoff "writers de 0x1EC184/0x1EC188".
- **GL_GraphicInit @0x6c820** (SIN callers, U-F0.61 DEAD) escribe
  0x1EC1A4 (str r2 @0x6c858), 0x1EC1A8 (str r1 @0x6c850), 0x1EC1AC
  (str r1 @0x6c84a) y deref 0x1EC1B0 @0x6c83c — muerto en runtime.
- Lectores del bloque (censo ldr, para referencia de la familia):
  SCRHEIGHT 0x1EC18C ← 18 fns (drawMainMenuBG, drawViolence,
  drawInGameMenu*, drawForge*, drawQuickSlotPopup, drawSelectHero,
  dialogTouch, drawDialog, drawVirtualPad, GL_DrawRect, GL_FillRect,
  GL_DrawShadowImage, GL_SetCurrentBuffer, GL_GraphicInit);
  CX 0x1EC188 ← 35; CY 0x1EC184 ← 33 (familia UI/menús/forja/minimapa/
  touch + loadMap @0x25bc4); SCRWIDTH 0x1EC190 ← 15 (mismas UI + dialog);
  0x1EC194/0x1EC198/0x1EC1A0/0x1EC19C ← familia touch-event
  (press/release/dragTouchEvent @0x23104/0x2318c/0x23204: escala y
  offsets del mirror de touch — cruza con touchevent.c del port).
- Coherencia: U-F0.63 ya documentaba drawBack/Front screen-effect con
  FillBox(W=0x1EC190, H=0x1EC18C) — misma pareja que GL_SetCurrentBuffer
  escribe. Sin contradicciones.

Nota de método: el censo ldr/str directo por literal NO sirve en este
binario (0 pool-words absolutos en rango GOT: todo el acceso va por el
idioma ancla 0x79eb4 + offset negativo; el censo antiguo de §8 ya lo
anticipaba). El censo de este §36.45 resuelve el idioma completo; los 4
storers y los lectores listados están verificados insn a insn.

### 36.45.1 CORRECCIÓN [C04] (2026-12-16, BRAVO, u-BM5.28/§36.36.5) — GL_SetCurrentBuffer NO es el único escritor

El censo exhaustivo de §36.36.5 (161/161 words de pool 0xfffff35c/
0xfffff360, método backward-k + base GOT cualquiera) encontró un 2º
escritor que este §36.45 omitió: **initScreenSize 0x1b1f5** (252 B,
dynsym, VIVO — único caller nativeStart 0x1c81c vía `bl` @0x1c876,
verificado):
- `str r2,[r3]` @0x1b2b8 → **0x1EC188 (CX) = width>>1** (asrs #1
  @0x1b2b6 sobre *(slot 0x791F8) = arg0, escrito @0x1b20e);
- `str r2,[r3]` @0x1b2c4 → **0x1EC184 (CY) = height>>1** (asrs #1
  @0x1b2c2 sobre *(slot 0x791FC) = arg1, escrito @0x1b21c);
- además escribe 0x1EC1A0 @0x1b206 y 0x1EC190 @0x1b20e (arg0 por deref
  de slots 0x791F4/0x791F8).
Los "exactamente 4 sitios" de este §36.45 son sólo los de
GL_SetCurrentBuffer: el claim de unicidad queda RETIRADO. Sin impacto
en el port (mismo invariante w/2, h/2) pero sí para cualquier razonado
de "quién inicializa el centro de pantalla": la init JNI
(nativeStart→initScreenSize) también lo fija antes del primer buffer.

## 36.46 U-F0.88 [C04] (2026-12-15, B-F1, rev. 78) — CONSUMIDORES de las tablas de oleada + sistema de imágenes de efectos (cadenas de punteros completas)

Método: censo mecánico de accesos indexados `[base, off]` sobre .text
completo con literales pc-relativos **firmados** (los offsets negativos
son la norma; sin esto el censo da 0 resultados) y ventana de 15 insns
para el offset + 120 para la base, con corte por escritura al registro.
**Corrección de método (2 bugs de censo detectados y corregidos aquí):**
1. Capstone imprime los literales en HEX (`#0x104`): un regex decimal
   silencia TODO el censo (causa de 3 falsos "0 hits").
2. El idioma `add rX,pc` usa PC = addr+4 **SIN alinear** (verificado:
   la variante alineada produce targets desalineados imposibles para
   `ldr` en 4 casos; la no-alineada produce todos alineados y
   consistentes, p.ej. dos pairs distintos resuelven al mismo 0x79a3c).
3. El "anchor" 0x7EFAC era un artefacto: la base real es **la dirección
   de la ranura .got 0x79eb4** (el idioma ancla conocido); los accesos
   `[anchor+off_firmado]` leen RANURAS GOT VECINAS (0x79DBC..0x79F98)
   cuyos valores in-place son los punteros a tablas. Verificado en dos
   funciones independientes (0x66d70: word 0x13138@pool0x66e68 +
   0x66d7c = 0x79eb4; dispatcher: off -0xEC → ranura 0x79DC8 →
   valor 0x7EEE0).

### Consumidores de m_anFanShapeDirection 0x7EEA8 / m_anDiagonalDirection 0x7EEC0

Censo cerrado sobre .text completo: **el ÚNICO consumidor de ambas
tablas es `updateAllParticleObject @0x67d14`** (dynsym), 33 refs:

- diag base — ranura 0x79DCC (→0x7EEC0), off -0xE8: 19 refs
  (0x67daa, 0x67e26, 0x67f3e, 0x68036, 0x681c4, 0x682a2, 0x682f2,
  0x6834e, 0x683f8, 0x6850c, 0x685c6, 0x68614, 0x686aa, 0x68712,
  0x687bc, 0x688d6, 0x689d8, 0x68a98, 0x68b8e).
- diag END — ranura 0x79DC8 (→0x7EEE0 = diag+0x20), off -0xEC: 7 refs
  (0x67de8, 0x67e5c, 0x67f7c, 0x6806c, 0x687fa, 0x68a16, 0x68ad6) —
  indexado hacia atrás desde el fin de tabla.
- fan base — ranura 0x79DD0 (→0x7EEA8), off -0xE4: 2 refs
  (0x6890c, 0x68bc4).
- Ranuras 0x79DBC/0x79DC0/0x79DC4 (→ .bss 0x126A48/0x126A44/0x126A40),
  offs -0xF8/-0xF4/-0xF0: 5 refs (0x67d2e, 0x67d22, 0x68cb4, 0x68cd2,
  0x68ce2) — arrays .bss rellenados en runtime (buffers dinámicos).
- m_anParticleImageData (ranura 0x79DD4): **0 refs vía anchor** — su
  consumo no es por tabla sino por el sistema de imágenes (abajo).

Contenido verificado (.data): fan = {-1,-1,0 | -1,1,-1};
diag = {1,1,1 | -1,-1,1 | -1,-1,...} (coherente con §36.40/§36.41:
oleada diagonal k&3 y abanico 3 dir).

### Sistema de imágenes de efectos (resuelve U-F0.88: load/freeEffectImage 0x66be0/0x66d70)

Cadenas de punteros resueltas insn-a-insn (todas con la corrección de
PC no alineado):

- **handles**: array .bss **0x1303c4**, **0x18e=398** entradas ×4B
  (ranura 0x79a3c, type 23). Ranura 0x79a3a es la misma menos 2 (falso
  target del PC alineado — descartado).
- **Tabla de ids por tipo**: *(0x79d9c) = **0xb5dd4** (.data): 8 ids por
  tipo (type*8+i), **-1 = terminador**. Volcado: type0={0,1,394},
  type1={2,3}, type2={0,1,394}, type3={4,5,395}, ... (los ids altos
  394/395 = efectos compartidos; luego relleno -1 hasta 8).
- **loadEffectImage @0x66be0** (arg = record*): para i en 0..8:
  id = ids[type*8+i] (type = *(record)); si id<0 break; handle =
  handles[id]; si handle==0: memset(buf sp+0xc, 0, 0x40);
  **sprintf(buf, "res/img/effect/effect_%d.png", id)** (fmt en .rodata
  **0x773ea**; 0x1ad10=memset, 0x1ad34=sprintf, PLT); luego
  **0x60280(&handles[id], buf)** = loader de imagen → handle.
- **0x66c64** (huérfano, makeEffect de partículas): pool de records
  **0x130a84** (0x20 records × 0x2c B, ranura 0x79d8c); busca record
  libre con *(rec+8) < 0; lista activa **0x130a04** (ranura 0x79d90) +
  contador **0x130a00** (ranura 0x79d94, stride lista = 4, máx 0x20);
  canary = *(ranura 0x792f4, type 21). Campos: +0 type/id, +4, +5,
  +8 id slot, +0xc, +0x10, +0x24, +0x28; al final llama loadEffectImage.
- **0x66ce8** (huérfano, precarga total): para i en 0..0x18d: si
  handles[i]==0 → sprintf(buf, fmt, i) + 0x60280 → precarga los 398
  PNGs del set de efectos.
- **0x66d50 / 0x66d60** (huérfanos setter/getter): global .bss
  **0x1303c0** (ranura 0x79da0) = índice del set actual.
- **0x66d70** (release por id): r5 = anchor 0x79eb4; getter (0x1303c0)
  da índice con **stride 0x52 (82 B = 41 shorts)**; busca el id en la
  tabla de 41 shorts del set activo; si está → rama de
  descarga/refcount (0x66e64); si no, copia la fila de 8 words
  (stride 0x20) del set (tabla vía ranura con offset, .bss) y recorre
  la lista activa 0x130a04 decrementando usos por record.

Coherencia con §36.40-§36.44: los casos 13-17 (dispatcher jt) leen
fan/diag vía los mismos offsets del anchor; este censo confirma que no
hay OTRO consumidor fuera del dispatcher + 0x66d70 (que no toca
fan/diag, solo sus punteros vecinos 0x126A4x).

Nota: el registro base (r7 en el dispatcher, r5 en 0x66d70) carga el
MISMO valor en ambas funciones — la dirección de la ranura 0x79eb4 es
una constante global del binario, no algo por-función; los offsets
firmados difieren por función pero direccionan siempre el mismo bloque
de ranuras GOT (0x79DBC..0x79F98).

## 36.47 U-F0.89 [C04] (2026-12-15, B-F1, rev. 79) — Hipótesis de ranuras 0x79490/0x79200 verificadas vía inicializadores y usos

Verificación insn-a-insn de las hipótesis pendientes (T3), con el
idioma corregido de §36.46:

- **0x79200 = SCRHEIGHT (0x1EC18C) — CONFIRMADA.** 87 accesos directos
  vía anchor en .text (initScreenSize 0x1b1f4, loadMap, drawMap,
  updateCamera, familia UI/menús/forja/shop/inventario, drawCutScene,
  gamePlayingPaint, familia GL: GL_SetClip/DrawLine/DrawRect/FillRect/
  DrawSubImage(EX)/DrawShadowImage, GRP_BufferEffectUsingImage,
  drawLaserEffect, updateAllParticleObject ×5). Writer único ya
  establecido: GL_SetCurrentBuffer (§36.45). Sin contradicciones.
- **0x79490 → 0x7D8C0 — VERIFICADA como tabla de multiplicadores por
  stat.** Valor in-place (type 23) = 0x7D8C0 (.data). Contenido:
  pares de bytes con valores 0/±1 (14 entradas visibles hasta 0x7D8DB;
  a partir de 0x7D8DC empieza otra tabla de dwords: 50, 80, 150, 500,
  1, 40, 150, 80, 40...). Acceso: r1 = *(0x79490); ldrsb [tabla +
  idx*2] y ldrb [tabla + idx*2 + 1] con idx = stat id (byte de
  record/unidad). Anchor verificado en el prólogo de
  **hitWeaponAttack @0x5340c**: 0x5340e `ldr r4,[pc,#0x274]` +
  0x53414 `add r4,pc` → r4 = 0x26A9C + 0x53418 = **0x79eb4**; pool
  words -0xA24 (→ ranura 0x79490) y -0x444 (→ ranura 0x79A70).
  Consumidores directos: **hitWeaponAttack 0x5340c** (@0x53552 byte
  par, @0x53576 byte impar — escala de daño por stat del arma) y
  **updateGrenade 0x525ec** (@0x52770/@0x52784, misma tabla — escala de
  granada). Resto de lectores del slot (runCutScene, runResult,
  drawNPCName, updateMissile, unitWarMove, checkMoreFieldSpawn,
  updateGolemCanonPos, attackEnemyUsingSkill,
  setSkillAllAffectedBuff, setSummonBuff, moveMap,
  moveFieldUnitToTarget, updateBossUnit — 22 accesos): mismos pool
  words (-0xA24/-0x444), mismo uso de tabla (multiplicadores de stat).
- Ranuras vecinas catalogadas (para el censo de huérfanos):
  0x79484→0x106990, 0x79488→0x10698C (.bss; lectores drawMap,
  runCutScene ×2, gameMenuPaint, setNewUnitAndItem),
  0x7948C→0x110A0F (byte .bss; updateCamera),
  0x79494→0x106A36 (byte .bss; checkEvent, searchDialogCheck,
  questEmoticonCheck, runResult — flag de estado quest/diálogo).

Método: censo de accesos [anchor+off] con literales firmados hex +
verificación insn-a-insn del prólogo y de un sitio representativo por
ranura (binario manda: el anchor se carga explícitamente con
ldr-pc + add-pc en el prólogo de cada función que lo usa).

## 36.48 T4 (2026-12-15, B-F1, rev. 80) — Nomenclatura dynsym del subsistema efectos/partículas: erratas corregidas + huérfanos reales

Cruce sistemático del clúster 0x66..0x67d14 contra .dynsym (binario
manda: los nombres dynsym prevalecen sobre apodos de trazado). Metodología:
BL targets de .text completo fuera de rangos dynsym con prólogo
`push {...,lr}` → solo 11 inicios de función SIN dynsym en todo .text.

### ERRATAS de unidades previas (funciones que SÍ tienen dynsym)

- **0x66c64 = createEffectObject** (dynsym, 132 B) — §36.46 lo llamaba
  "huérfano makeEffect": mismo trazado (pool 0x130a84 0x20×0x2c, lista
  0x130a04, contador 0x130a00, llama loadEffectImage), nombre real dynsym.
- **0x66ce8 = loadAllEffectImages** (dynsym, 104 B) — §36.46 "huérfano
  precarga total" → nombre real. Además está en el censo DEAD? (rev. 50):
  sin BL callers → posible dlsym/muerto; propuesta: mantener en DEAD?
  con nota dlsym.
- **0x66d50 = setWeaponEffectDataIndex** / **0x66d60 =
  getWeaponEffectDataIndex** (dynsym, 16 B c/u) — §36.46 "huérfanos
  setter/getter" → nombre real; el global 0x1303c0 (ranura 0x79da0) es
  el **WeaponEffectDataIndex** (no "índice de set actual").
- **0x60280 = createImage** (dynsym, 8 B) — §36.46 "loader de imagen".
- **0x6baf4 = getRandom** (dynsym, 140 B) y **0x6bbd4 =
  getfluctuantNumber** (dynsym, 30 B) — §36 y trazados del dispatcher
  los llamaban "sin dynsym" con apodo randSigned: ERRATA, tienen
  nombres dynsym; sustituir apodo por nombre real en futuras citas.

### Nomenclatura completa del clúster (dynsym, verificado)

- Objetos de efecto: getEffectTotalFrame 0x66b58, freeEffectObjectUsingIndex
  0x66b68, releaseAllEffectObjects 0x66b80, getEffectObjectUsingIndex
  0x66bcc, loadEffectImage 0x66be0 (132 B — trazado §36.46: lazy 8
  slots/tipo), createEffectObject 0x66c64 (132 B), loadAllEffectImages
  0x66ce8, freeAllEffectImages 0x66e84 (56 B), loadAttackEffectImages
  0x66ebc (164 B), freeEffectImagesByEffectType 0x66f60 (216 B),
  freeAttackEffectImages 0x67038, updateAllEffectObject 0x67060,
  set/getWeaponEffectDataIndex 0x66d50/0x66d60, freeEffectImage
  0x66d70 (276 B — trazado parcial §36.46: release por id con refcount
  sobre lista 0x130a04, stride 0x52 vía WeaponEffectDataIndex).
- Láseres/beams: drawRedRushBeam 0x67158, drawYellowFocusBeam 0x67190,
  drawLaser 0x67260, drawLaserEffect 0x673dc, drawBossSkillLaser
  0x67568, drawBossCanonBeam 0x67628, drawBossMardukBeam 0x676bc.
- Screen effects: setScreenEffect 0x67904, getScreenEffect 0x67924,
  updateScreenEffect 0x67930, drawBackScreenEffect 0x679ac,
  drawFrontScreenEffect 0x67a04.
- Partículas: initParticleEffectObject 0x67a5c, createParticleObject
  0x67b50, freeParticleObjectUsingIndex 0x67c10,
  releaseAllParticleObjects 0x67c28, loadAllParticleImages 0x67c7c,
  freeAllParticleImages 0x67ce0, updateAllParticleObject 0x67d14
  (4192 B — dispatcher jt 18/18 §36.44 + tablas oleada §36.46).
- Util: initEffectObject 0x67ad0, getRandom 0x6baf4,
  getfluctuantNumber 0x6bbd4, mathSqrt 0x6bbf2,
  decideRunByRandomRate 0x6bb80, createImage 0x60280, loadBaseImg 0x60288.

### Huérfanos REALES (sin dynsym, con BL callers) en la región

- **0x6776c (408 B hasta setScreenEffect 0x67904)**: helper de dibujo
  por objeto de efecto; callers ÚNICOS drawFrontAllEffect @0x68e8a y
  drawBackAllEffect @0x68f02; lee ldrsb [rec+5] (tipo, clamp ≤7 vía
  0x60d20), usa rec+0x24, idivmod 0x6ea94 con frame=[rec] (frame/total
  para animación) y stride 0x50. PROPUESTA de nombre: drawEffectObject.
- Primitivas de marco 0x68f50/0x68f9e/0x68fd6/0x6906c/0x690c8 (ya
  anotadas en §36.44; lane RENDER-GRP/UI, no de este carril).
- Fuera de la región, BL-called sin dynsym: 0x1b07c, 0x1d018, 0x1d108,
  0x1f01c, 0x1fb74 (pendientes de atribución por subsistema; no
  efectos).

### Impacto en censo de huérfanos (docs/fase0_censo_huerfanos.md rev. 50)

- loadAllEffectImages 0x66ce8: pasa de "DEAD?" a "sin BL callers,
  nombre dynsym confirmado; verificar capa Java/dlsym".
- GRP_BufferEffectUsingImage 0x69994: NO es huérfano de datos — lee
  SCRHEIGHT vía anchor (@0x6a294, ver §36.47).

## 36.49 U-F0.90 [C04] (2026-12-15, B-F1, rev. 81) — Familia weapon-effect-data insn-a-insn: loadAttackEffectImages / freeEffectImagesByEffectType / freeAttackEffectImages

Trazado completo (todas las cadenas resueltas con el idioma corregido:
anchor r5 = dirección de ranura 0x79eb4 verificado en 0x66f74:
word 0x12F3C + 0x66F78 = 0x79EB4):

### Globals del sistema (definitivos)

- **WeaponEffectDataSets**: *(ranura 0x79448) = **0xC2826** (.data):
  array por weapon idx, **stride 0x52 (82 B = 41 shorts)**, cada short =
  id de effect type, **-1 = terminador**. Volcado set[0]: {0,2,3,4,6,7,
  5,8,204,9,8,11,10,12,-1,...} (14 tipos; el 204 = tipo compartido
  especial).
- **Tabla rows por tipo**: *(0x79d9c) = 0xB5DD4: 8 words por type
  (type*8+i), -1 terminador — la MISMA tabla que consume
  loadEffectImage (§36.46).
- **handles** 0x1303C4 (398), **lista activa** 0x130A04 +
  **contador** 0x130A00 (ranuras 0x79a3c/0x79d90/0x79d94),
  **WeaponEffectDataIndex** 0x1303C0 (ranura 0x79da0),
  fmt "res/img/effect/effect_%d.png" 0x773EA, canary ranura 0x792F4.

### Funciones

- **loadAttackEffectImages 0x66ebc (164 B)** — arg weaponIdx:
  idx = getWeaponEffectDataIndex(); si <0 return; para cada uno de los
  41 shorts del set weaponIdx (ldrsh, -1 = fin): type = short; para
  cada uno de los 8 words de row[type*8..] (ldr, -1 = fin): id = word;
  si handles[id]==0 → sprintf(buf,"res/img/effect/effect_%d.png",id) +
  createImage(&handles[id], buf). Precarga lazy de todas las imágenes
  de los tipos de efecto del arma activa.
- **freeEffectImagesByEffectType 0x66f60 (216 B)** — arg type:
  copia row[type*8..] (8 words) a pila; recorre la lista activa
  (contador 0x130A00): si un record activo tiene [rec+0]==type →
  ABORTA (0x6701c, en uso); si no, para cada record activo marca en la
  copia los ids que también estén en row[[rec+0]*8..] como -1
  (protección: otro tipo activo comparte imagen); luego para cada id
  restante >=0 con handles[id]!=0 → **GL_DestroyTexture 0x6cc84
  (dynsym, 22 B)** y handles[id]=0; al final escribe 0 en el global
  *(ranura 0x79458) = **0x10670C** (.bss, reset del estado de ataque).
- **freeAttackEffectImages 0x67038 (40 B)** — arg weaponIdx:
  para cada short del set weaponIdx (stride 0x52, -1 = fin):
  freeEffectImagesByEffectType(short).

### callers y coherencia

- freeAttackEffectImages/loadAttackEffectImages son la pareja
  load/free del arma activa; el par updateAllEffectObject 0x67060
  (248 B) + createEffectObject + freeEffectObjectUsingIndex completan
  el ciclo de vida. WeaponEffectDataIndex (0x1303C0) selecciona el set
  (set/get 0x66d50/0x66d60); freeEffectImage 0x66d70 (§36.46) usa el
  MISMO stride 0x52 vía el getter — sistema coherente sin
  contradicciones.

## 36.50 U-F0.91 [C04] (2026-12-15, B-F1, rev. 82) — updateAllEffectObject 0x67060 insn-a-insn: tick + compactación de la lista activa

Trazado completo (0x67060, 248 B, dynsym; anchor r5 = dirección de
ranura 0x79eb4, verificado 0x67068: word + 0x6706C = 0x79EB4). Único
caller: **updateGamePlaying @0x55df0** (1×/frame).

Estructura:
- Lista activa = **0x130A04** (ranura 0x79d90), contador =
  **0x130A00** (ranura 0x79d94), flag dirty byte = *(ranura 0x79d98)
  = **0x1309FE** (.bss).
- **Fase 1 (tick, 0x67070..0x6709C):** para i en 0..contador:
  rec = lista[i]; si rec==0 continúa; **rec[0x24]++** (avance de
  frame); si rec[0x24] >= rec[0x28] (duración agotada):
  **freeEffectImage(rec)** (0x66d70) + **rec[8] = -1** (marca libre) +
  flag dirty 0x1309FE = 1.
- **Fase 2 (compactación, 0x670A8..0x67142):** si flag dirty:
  limpiarlo; insertion sort ASC de la lista activa por **rec[8]** (id);
  contar los entries con rec[8] >= 0 (vivos) → **contador 0x130A00 =
  n_vivos**; segunda pasada de insertion sort ASC por rec[8] sobre los
  vivos. Resultado: lista compactada, solo vivos al frente, ordenada
  por id.

Coherencia: cierra el ciclo de vida del arma — createEffectObject
añade a 0x130A04 + contador++, updateAllEffectObject avanza frames y
libera agotados, freeEffectImage/freeEffectImagesByEffectType
gestionan las texturas. El record 0x2c B queda: +0 type, +4, +5
(dir), +8 id (−1 = libre), +0xc, +0x10, +0x24 frame, +0x28 duración.
Sin contradicciones con §36.44/§36.46/§36.49.

## 36.51 U-F0.92 [C04] (2026-12-15, B-F1, rev. 83) — initEffectObject 0x67ad0 + lifecycle trio: inicializadores verificados

Trazado completo (anchor r4 = dirección de ranura 0x79eb4, verificado
0x67ad8). **Único caller: initFunction @0x2273a** (init global) —
confirma que TODOS los globals del subsistema se inicializan aquí:

- **Handles 0x1303C4** (ranura 0x79a3c): cero de 0x638 B (= 398 × 4).
- **Pool de records 0x130A84** (ranura 0x79d8c): memset 0 a 0x580 B
  (= 0x20 × 0x2c) + **[rec_i + 8] = -1** para los 32 records (marca
  libre).
- **Lista activa 0x130A04** (ranura 0x79d90): cero de 32 words.
- **Contador 0x130A00** (ranura 0x79d94) = 0; **flag dirty 0x1309FE**
  (ranura 0x79d98) = 0.
- **memset 0x18** de *(ranura 0x79db0) = **0x1303A8** (.bss, struct de
  24 B — estado del efecto de arma actual).
- Encadenado: **initParticleEffectObject 0x67a5c** al final.

Lifecycle trio (todos sobre el pool 0x130A84 vía ranura 0x79d8c):
- **getEffectObjectUsingIndex 0x66bcc (20 B)**: return
  0x130A84 + idx*0x2c.
- **freeEffectObjectUsingIndex 0x66b68 (24 B)**:
  rec[0x24] = rec[0x28] - 1 — fuerza la expiración en el próximo tick
  de updateAllEffectObject (no libera directamente).
- **getEffectTotalFrame 0x66b58 (16 B)**: return
  *(ranura 0x79d88 → **tabla 0x7F360** (.data))[idx*4] — total de
  frames por tipo (tabla paralela a los ids 0xB5DD4).
- **releaseAllEffectObjects 0x66b80 (76 B)**: pool[i][8] = -1 para los
  32, lista activa a cero, contador = 0, flag = 0 (no destruye
  texturas). Único caller: **clearAllUiEffects @0x4b4c6**.

Coherencia: los inicializadores confirman byte-a-byte los tamaños y
signados deducidos en §36.46/§36.49/§36.50 (0x638 = 398 handles,
0x580 = 32 records, lista 32 words, marca -1 en +8, dirty flag
0x1309FE). Sin contradicciones.

## 36.52 U-F0.93 [C04] (2026-12-15, B-F1, rev. 84) — Ciclo de vida de PARTÍCULAS: initParticleEffectObject / createParticleObject / freeParticleObjectUsingIndex

Trazado completo (anchor r4 = dirección de ranura 0x79eb4 verificado
en 0x67a64). **VALIDACIÓN CRUZADA de §36.46**: los tres .bss
"buffers dinámicos" del dispatcher son los globals del sistema de
partículas:

- **Header** *(0x79DB4) = **0x1269AC** (.bss, 0x94 B = 37 words, a
  cero).
- **Pool de partículas** *(0x79DB8) = **0x126AA8** (.bss): memset 0 de
  **0x9900 B = 24 records × 0x660 B**; por record: **[rec+0xc] = -1**
  (libre) y [rec+0x18] byte = 0.
- **Lista activa** *(0x79DBC) = **0x126A48** (24 words), **contador**
  *(0x79DC0) = **0x126A44** (máx 0x18), **flag** *(0x79DC4) =
  **0x126A40**.
- **Tabla de config por tipo**: *(0x79DC8) = **0x7EEE0** (.data) —
  ¡el MISMO puntero "diag END" del dispatcher (§36.46)! updateAllParticleObject
  la lee hacia atrás (indexado negativo) y createParticleObject hacia
  adelante con **stride 0x1c** (campos +0x10 = flags, +0x14 = nº de
  imágenes). Sistema coherente confirmado desde ambos lados.

Funciones:
- **initParticleEffectObject 0x67a5c (116 B)**: inicializa todo lo
  anterior; único caller initEffectObject 0x67b2c (cadena de init
  global, §36.51).
- **createParticleObject 0x67b50 (192 B)**: args (x=r0, y=r1, byte
  r2, type=r3, byte por pila [sp+0x20]); busca record libre
  ([rec+0xc] < 0, 24 max), rec[0xc] = idx, lista[count] = rec,
  contador++ (≤0x18); rellena rec: +0x4 = type, +8 = byte r2, +0x10 =
  x, +0x14 = y, +0 = cfg[type*0x1c + 0x10] (flags), +0x1c =
  cfg[type*0x1c + 0x14] (nº imágenes), +0x19 = byte de pila; por cada
  imagen k < n: byte [rec + 0x20 + k*0x28] = 1 o 2 según el bit
  0x1E80 de cfg[+0x10] (estado inicial por imagen, stride 0x28 dentro
  del record). Devuelve idx o -1. Callers: loadMap 0x25bd2, runResult
  0x272a8/0x273a6, drawCriticalPrint 0x48ca0, setWeaponDamageEffect
  0x48f92, dropValidCheck 0x4e254, handleRemoveDropItem 0x4ee88,
  updateMissile 0x53d5c (y más en el dispatcher, §36.44).
- **freeParticleObjectUsingIndex 0x67c10 (24 B)**: pool[idx*0x660 +
  0x18] byte = 1 (marca; el dispatcher jt 18/18 ejecuta el resto).
  Callers: loadMap, clearDropItem, getDropItem, handleRemoveDropItem,
  clearMyField.

Con esto el carril C04 queda CERRADO por ambos lados: objetos de
efecto (§36.49-§36.51) y partículas (§36.44 + esta unidad), con los
globals, inicializadores, tablas y callers verificados insn-a-insn y
sin contradicciones cruzadas.

### §36.53 — U-F0.94 [C04] (2026-12-15, B-F1, rev. 85): familia beam/laser núcleo — drawRedRushBeam y drawYellowFocusBeam insn-a-insn

Método: disasm capstone de 0x67158 (56 B) y 0x67190 (208 B); resolución de
ranuras (PC sin alinear, literales hex) y lookup dynsym de datos.

**drawRedRushBeam 0x67159 (56 B, dynsym export real, antes apodo)**:
- Wrapper fino: `if (r1 & 1) GRP_SetFlipType(3)` @0x692a0; luego
  `GRP_DrawImageEX(rec, [CX], [CY], 4, [7, 1])` @0x67182.
- Doble deref confirmado insn-a-insn: ranura 0x79210 → **CX 0x1EC188**,
  ranura 0x79214 → **CY 0x1EC184** (ldrx + ldr [rX]) — pasa VALORES de
  los globals de pantalla como x/y. Ambos globals con dynsym (cerca de
  SCRHEIGHT 0x1EC18C y SCRWIDTH 0x1EC190).
- Callers: 0 BL en .text, 0 literales 0x67159/0x67191 → export dynsym
  pura (API externa; los apodos del §12 son ahora nombres canónicos).

**drawYellowFocusBeam 0x67191 (208 B, dynsym export real)**: args
(rec=r0, img=r1).
- dir = (s8)rec[5] @0x6719a; tabla de vectores ***(0x79490) = 0x7D8C0**
  (la tabla de §36.47): bytes firmados (dx, dy) en [2*dir] y [2*dir+1]
  (ldrsb ×2) → posición = rec[0xc] + dx*0x3c, rec[0x10] + dy*0x3c
  (paso 0x3c = 60 px). La tabla 0x7D8C0 sirve TAMBIÉN como tabla de
  vectores de dirección — no sólo multiplicadores por stat.
- Cámara: sy -= **g_nCameraY 0x131004**, sx -= **g_nCameraX 0x131008**
  (ranuras 0x79468/0x7946c — dynsym reales de datos; las "scroll
  anónimas" del §12 quedan nombradas).
- frame = rec[0x24] (rec[0x24] ldr word @0x671c0): si > 3 → α = 0
  (invisible, h/w = 0); si 0..3 → jt __gnu_thumb1_case_uqi 0x6e990
  (4 entradas):
  - caso 0: sy += 0x0f, α=0xff, (h, w) = (0x60, 0x52)
  - caso 1: sy += 0x06, α=0xff, (h, w) = (0x06, 0x12)
  - caso 2: sy += 0x25, α=0xff, (h, w) = (0x5a, 0xca)
  - caso 3: sy += 0x25, α=0x7d, (h, w) = (0x5a, 0xca)
- Dibujo: GRP_SetAlpha(α) @0x69230; cuerpo `GRP_DrawImage(img, sx,
  sy+off, 7, [1])` @0x6964a; luego bucle k = 0..h−1: GRP_SetAlpha(α);
  `GRP_DrawSubImage(img, sx, ycur, w, 1, [0, 0, 1, 1])` @0x69618 con
  ycur = sy+off−h+k... hacia abajo 1 px por iteración (h franjas
  horizontales de anchura w; r5 decrementa desde sy+off−h hasta
  sy+off−1). Estructura "cuerpo + franjas" del beam confirmada.

Primitivas del camino (todas dynsym): GRP_SetFlipType 0x692a0,
GRP_SetAlpha 0x69230, GRP_SetScale 0x69240, GRP_DrawImage 0x6964a,
GRP_DrawSubImage 0x69618, GRP_DrawImageEX 0x69736 (que sobre record==0
usa GRP_SetScale/GL_DrawImageEX 0x6de50; sobre record usa GL_DrawImageEX
con los stack args).

Coherencia: §12 (familia laser 0x67158..0x6776c) queda refinada con
nombres dynsym canónicos y globals de cámara CX/CY/g_nCameraX/Y
resueltos; sin contradicciones (el §12 ya anotaba la duplicación
YellowFocus/Marduk — queda pendiente trazado fino de
drawBossMardukBeam 0x676bd).

### §36.54 — U-F0.95 [C04] (2026-12-15, B-F1, rev. 86): drawLaser 0x67261 insn-a-insn — Bresenham de tiles

Método: disasm capstone 0x67260 (0x17c B, dynsym); resolución del helper
0x6e9b8 = **__divsi3** (dynsym, STT_FUNC).

**drawLaser 0x67261 (img=r0, x1=r1, y1=r2, x2=r3, y2=[sp], lineColor=
[sp+4], tileColor=[sp+8])**:
1. Extents: xext = |x1−x2| (r5), yext = |y1−y2| (r4), dir = ±1
   ([sp+0x24], signo de y2−y1).
2. `GRP_SetColor(tileColor)` @0x6728c (wrapper 0x69228; color de los
   tiles del haz).
3. Tiles Bresenham: si xext > yext → carrera horizontal de tiles
   VERTICALES (w=1, h=0x10): k = 0..xext−1, x = x1+k, y = y1 +
   dir*(acc/yext) con acc += yext por iteración (división __divsi3 vía
   blx 0x6e9b8). Si no → carrera vertical de tiles HORIZONTALES
   (w=0x10, h=1): y = y1+dir·k, x = x1 + acc/xext.
   Variante de tile elegida UNA vez por haz con
   `decideRunByRandomRate(100)` 0x6bb80 (dynsym): true →
   GRP_DrawSubImageEX 0x69669 (tiles 0x10, stack [img, 0, 3, 7, 1] /
   [img, 0, 4, 7, 1]); false → GRP_DrawSubImage 0x69619 (tiles 0xc,
   stack [img, 1/2, 4, 1, 1]) — dos variantes de sprite por orientación.
   (§12 ya anotaba "tiles aleatorios vía decideRunByRandomRate": aquí
   queda preciso — la tirada es por-haz, no por-tile.)
4. Cierre @0x673c0: `GRP_SetAlpha(100)` — el "deja α=100" de §12 es el
   ESTADO FINAL tras dibujar (restaura α fija 100 antes de la línea);
   `GRP_SetColor(lineColor)`; `GRP_DrawLine(x1, y1, x2, y2)` 0x69369
   (dynsym, 8 B) — el núcleo del haz es la línea, los tiles son el
   ribete.

Coherencia: sin contradicciones con §12/§36.53; callers pendientes en
drawLaserEffect 0x673dd (siguiente unidad).

### §36.55 — U-F0.96 [C04] (2026-12-15, B-F1, rev. 87): drawLaserEffect 0x673dd insn-a-insn — ráfagas de haces con coords de pantalla

Método: disasm capstone 0x673dc (0x18c B, dynsym); anchor 0x79eb4 +
offs firmados; lookup dynsym de datos.

**drawLaserEffect 0x673dd (img=r0, frame=r1)**: jt __gnu_thumb1_case_uqi
(frame ≤ 3; >3 cae al caso 3). Cada caso = ráfaga de 4-5 llamadas a
drawLaser 0x67261 (§36.54) desde el origen (0,0), con lineColor fijo
= **0xfff344** (literal 0xfffff344 = -0xcbc; por extracción de bytes en
GL_SetColor → RGB(255,243,68) amarillo pálido; el MISMO word sirve de
offset GOT al anchor — pooling del compilador) y:
- **frame 0** (0x673fe), tileColor = **0xFF0000** (r7): haces
  (0,60,50,0), (0,30,105,SCRHEIGHT), (0,270,SCRWIDTH,220),
  (0,110,160,0).
- **frame 1** (0x67426), tile 0xFF0000: los 3 primeros + (90,
  SCRHEIGHT, 160, 0) + (0,110,*(0x79eb4),290).
- **frame 2** (0x6747c), tile 0xFF0000: 3 primeros + (90,SCRHEIGHT,
  160,0) + (0,110,*(0x79eb4),290) — 5º haz igual que frame 1 (los
  casos 1 y 2 comparten cola 0x674d6..0x6754e).
- **frame 3/default** (0x674e6), tileColor = 0xfff344 (r5): 3 primeros
  + (90,SCRHEIGHT,160,0) + (0,110,SCRWIDTH,290).

Coordenadas de pantalla reales vía anchor 0x79eb4: ranura 0x79200 →
**SCRHEIGHT 0x1EC18C** (y1/y2 de haces), ranura 0x791f8 → **SCRWIDTH
0x1EC190** (x2 de haces). Global **0x79eb4** (el anchor mismo): sin
relocation, valor de fichero 0, usado como x2 del 5º haz en frames 1-2
— micro-punto abierto (posible global "origen X de láser" nunca
escrito; censo de writers vía [anchor+0] no concluyente).

Coherencia: §12 ("drawLaserEffect recibe FRAME", U-F0.64) CONFIRMADO —
el selector es el jt de 4 casos; la "duplicación YellowFocus/Marduk"
no aplica aquí (geometría propia). Callers de drawLaserEffect: ver
U-F0.64 (drawEffectObject casos beam).

### §36.56 — U-F0.97 [C04] (2026-12-15, B-F1, rev. 88): drawBossSkillLaser 0x67569 insn-a-insn — haz doble con recorte de cámara

Método: disasm capstone 0x67568 (0xc0 B, dynsym); ranuras resueltas con
PC truncado (insn+4 & ~3) + literales firmados.

**drawBossSkillLaser 0x67569 (rec=r0, img=r1)**:
- Lee del record: rec[0xc] (x A), rec[0x10] (y A), rec[0x1c] (x B),
  rec[0x20] (y B). Convierte a espacio de PANTALLA con la cámara:
  ranuras 0x79468/0x7946c → **g_nCameraX 0x131008 / g_nCameraY
  0x131004** (doble deref insn-a-insn).
- Orientación: si rec[0x1c] > rec[0xc] → segmento A→B; si no → B→A
  (ramas 0x67598/0x675d6, geométricamente el mismo segmento).
- Segmento: extremo A = (rec[0xc]−camX, rec[0x10]−camY); extremo B =
  (rec[0x1c]−camX, rec[0x20]−camY−**0x7d** (125 px de ajuste vertical)).
- Dos haces: `drawLaser(img, A, B, 0xffffff, 0x00ffff)` (lineColor
  blanco w(0x67620), tileColor cian w(0x67624)) + segundo paralelo con
  el extremo B desplazado ±**0xa** px en x (signo según rama).

Coherencia: familia §12 — drawBossSkillLaser es el único de los 3 boss
beams que recibe RECORD (coordenadas dentro); los otros dos
(drawBossCanonBeam 0x67629, drawBossMardukBeam 0x676bd) quedan como
siguiente unidad.

### §36.57 — U-F0.98 [C04] (2026-12-15, B-F1, rev. 89): drawBossCanonBeam y drawBossMardukBeam — clones de YellowFocus confirmados insn-a-insn

Método: disasm capstone 0x67628 (0x94 B) y 0x676bc (0xb0 B); ranuras
resueltas (PC truncado + literales firmados).

**drawBossMardukBeam 0x676bd (rec, img)**: COPIA EXACTA de
drawYellowFocusBeam 0x67191 (§36.53) — misma jt 4 casos con los mismos
(off, α, h, w): (0x0f, 0xff, 0x60, 0x52), (0x06, 0xff, 0x06, 0x12),
(0x25, 0xff, 0x5a, 0xca), (0x25, 0x7d, 0x5a, 0xca); default invisible;
mismo "cuerpo GRP_DrawImage + h franjas GRP_DrawSubImage"; misma
posición dir*0x3c − g_nCameraX/g_nCameraY (ranuras 0x79468/0x7946c).
La "duplicación YellowFocus/Marduk" de §12 queda CONFIRMADA a nivel
insn (código duplicado en el binario original, no alias).

**drawBossCanonBeam 0x67629 (rec, img)**: versión REDUCIDA del mismo
patrón — sx/sy = rec[0xc]/rec[0x10] − g_nCameraX/g_nCameraY
(0x79468/0x7946c); frame = rec[0x24] con SOLO 3 estados (cmp encadenado,
sin jt): 0 → sy += 0x0f, (h, w) = (0x60, 0x52); 1-2 → sy += 0x06,
(h, w) = (0x06, 0x12); otro → invisible (h=w=0). α fija 0xff
(sin el caso 0x7d del Marduk/YFB); mismo cuerpo + franjas 1 px.

Con esto la familia beam/laser 0x67158..0x6776c queda trazada
insn-a-insn COMPLETA: drawRedRushBeam (§36.53), drawYellowFocusBeam
(§36.53), drawLaser (§36.54), drawLaserEffect (§36.55),
drawBossSkillLaser (§36.56), drawBossCanonBeam + drawBossMardukBeam
(esta unidad) — y el dispatcher drawEffectObject 0x6776c (§36.22).

### §36.58 — U-F0.99 [C04] (2026-12-15, B-F1, rev. 90): CORRECCIÓN de método + de §36.53 — censo BL fiable (skipdata)

**Error de método descubierto**: capstone DETIENE el disasm al primer
byte no decodificable (pools de literales internos, .byte de
long-branches) — tanto el barrido lineal de .text como el censo
función-a-función SIN skipdata subcuentan BL silenciosamente. Censo
fiable = disasm por función con `skipdata=True` + las 11 regiones sin
dynsym.

**CORRECCIÓN de §36.53 (U-F0.94)**: el claim "drawRedRushBeam /
drawYellowFocusBeam: 0 BL callers → export dynsym pura (API externa)"
es FALSO. Callers reales (censo skipdata):
- drawRedRushBeam 0x67159 ← **drawEffectObject 0x6776c @0x679d2**
- drawYellowFocusBeam 0x67191 ← **drawEffectObject 0x6776c @0x679da**
Coherente con el mapa de tipos de §36.22 (los tipos beam del dispatcher
llaman a estas dos). Todo lo demás de §36.53 (disasm insn-a-insn,
ranuras, globals) queda en pie.

**Confirmaciones con el método fiable**:
- updateAllEffectObject 0x67060 ← updateGamePlaying @0x55df0 — el claim
  de §36.50/U-F0.91 era CORRECTO (la falsa alarma vino del censo roto).
- updateAllParticleObject 0x67d14 ← drawMap @0x23c1c (caller interno;
  el sistema de partículas se actualiza en el draw del mapa).
- loadAllEffectImages 0x66ce8, releaseAllParticleObjects 0x67c28,
  freeAllParticleImages 0x67ce0: 0 BL, 0 literales, 0 relocations, 0
  llamadas desde regiones sin dynsym → exports puras (JNI/dlsym).
  Refuerza §31 ("0 BL RESUELTO: sólo JNI").
- drawLaser 0x67261: 16 callers internos (los beams de la familia).

### §36.59 — U-F0.100 [C04] (2026-12-15, B-F1, rev. 91): tabla fiable de callers del clúster (skipdata, 46 exports)

Método: censo BL con capstone `skipdata=True`, función-a-función
(46 exports dynsym del clúster 0x66000..0x68000 + 11 regiones sin
dynsym). Tabla de referencia (sustituye a cualquier conteo previo):

- wearItemWithData 3 (handlePressButton/loadData/wearItem);
  checkPackageItem 11; getPackageItemIndex 6; setPackageItemInfo 10;
  setPackageItemInfoIphone 1; getPackageItemInfo 1;
  **getPackageInsideItemsCount 0** (cross-lane INVEN: export pura);
  getPackageItemExplanation 2; checkOpenPackageItem 1;
  putPackageItemToInven 1; equiplimitvalue 4.
- getEffectTotalFrame 17 (createAttackEffect/runCutScene/normalHitUnit
  ...); freeEffectObjectUsingIndex 2 (updateBaseMovingPos/
  deleteMovingEffectObject); releaseAllEffectObjects 1
  (clearAllUiEffects); getEffectObjectUsingIndex 2; loadEffectImage 1
  (createEffectObject); createEffectObject 13; **loadAllEffectImages 0**;
  setWeaponEffectDataIndex 1 (getCurrentWeaponType);
  getWeaponEffectDataIndex 2; freeEffectImage 1 (updateAllEffectObject);
  freeAllEffectImages 1 (updateLoad); loadAttackEffectImages 1
  (getCurrentWeaponType); freeEffectImagesByEffectType 1;
  freeAttackEffectImages 2 (getCurrentWeaponType ×2);
  updateAllEffectObject 1 (updateGamePlaying @0x55df0).
- Familia beam: drawRedRushBeam/YellowFocusBeam/LaserEffect/
  BossSkillLaser/BossCanonBeam/BossMardukBeam = 1 caller cada una, TODAS
  desde el dispatcher drawEffectObject 0x6776c (@0x67872..0x6789c);
  drawLaser 16 (13 drawLaserEffect + 3 drawBossSkillLaser) — familia
  autocontenida, entrada única por dispatcher.
- Screen-effect: **setScreenEffect 1 (createSkillScreenEffect);
  getScreenEffect 2 (drawMap, gamePlayingPaint); updateScreenEffect 1
  (updateGame2 @0x22d1a); drawBackScreenEffect 1 (drawBackAllEffect
  @0x68edc); drawFrontScreenEffect 1 (paintGame2 @0x22f2e)**.
- Partículas: initParticleEffectObject 1 (← initEffectObject);
  initEffectObject 1 (← initFunction); createParticleObject 11;
  freeParticleObjectUsingIndex 5; **releaseAllParticleObjects 0**;
  loadAllParticleImages 1 (loadBaseImg); **freeAllParticleImages 0**;
  updateAllParticleObject 1 (**drawMap @0x23c3c**).

**Divergencias a auditar (no bloqueantes)**: los callers múltiples de
screenfx anotados en jornadas previas (updateDrawWar/runCutScene como
callers de update/draw screen-effect) NO aparecen en este censo fiable;
o eran del censo roto pre-skipdata o referían a funciones distintas.
El cableado [B01] de rayapp.c no se ve afectado (smoke byte-idéntico,
autorizado por COORD); auditar en siguiente jornada si el COORD lo
pide. 4 exports puras (0 refs de todo tipo): loadAllEffectImages,
releaseAllParticleObjects, freeAllParticleImages,
getPackageInsideItemsCount.

### §36.60 — U-F0.101 [C04] (2026-12-15, B-F1, rev. 92): auditoría del cableado screenfx/effectstate vs censo fiable — CONFORME

Objetivo: resolver la divergencia flaggada en §36.59 entre los callers
de screenfx anotados en jornadas previas y el censo skipdata, porque el
cableado [B01] de rayapp.c se basó en aquellas anotaciones.

Verificación insn-a-insn (censo skipdata, sites exactos):
- updateScreenEffect 0x67931 ← updateGame2 @0x22d1a (ÚNICO).
- drawBackScreenEffect 0x679ad ← drawBackAllEffect @0x68edc (ÚNICO).
- drawFrontScreenEffect 0x67a05 ← paintGame2 @0x22f2e (ÚNICO).
- getScreenEffect 0x67925 ← drawMap @0x23b42 + gamePlayingPaint
  @0x55f84 (2).
- resetCutSceneAlphaEffect 0x466a5 ← updateGamePlaying @0x55c6e +
  **updateLoad @0x22c94** (2; el 2º no estaba anotado).
- runCutScene/updateDrawWar: CERO llamadas a 0x67900..0x67a60 — los
  "4 callers" de la nota ESTADO de B01 eran producto del censo roto
  pre-skipdata (errata de documentación, no de código).

rayapp.c (port/src/rayapp.c:2913/3308/3669): 1 call site por función,
EXACTAMENTE los del binario → cableado [B01] CONFORME, sin cambios.

El 2º caller de resetCutSceneAlphaEffect (updateLoad, rama loadType 3
paso 2 @0x22c94: resetCutSceneAlphaEffect → 0x47088 → 0x23300) vive
dentro de la adaptación documentada de boot.c (update_load lt3 caso 2 =
"cargas de datos del motor → world_setup"): el paso ya está portado
como adaptación; opcionalmente podría invocarse
effectstate_reset_cutscene_alpha ahí para fidelidad extra (sin efecto
en smoke: el estado alpha está a 0 en boot). Queda anotado, sin cambio
de código.

Errata adicional: boot.h/boot.c citan "updateLoad @0x32b90" — la
dirección dynsym real es 0x22b91 (0x32b90 es espacio Ghidra ELF+0x10000;
los comentarios del fichero ya avisan de la convención, no es bug).

### §36.61 — U-F0.102 [C04] (2026-12-15, B-F1, rev. 93): trío aleatorio insn-a-insn — PRNG determinista con semilla estática

Método: disasm capstone de getRandom 0x6baf5 (0x8c B), decideRunByRandomRate
0x6bb81 (0x54 B), getfluctuantNumber 0x6bbd5 (0x1e B); literales pc-relativos
resueltos; __aeabi_idivmod 0x6ea95 (dynsym).

**getRandom 0x6baf5 (n=r0)**: PRNG tipo WELL512/xorshift de estado 16:
- Estado: tabla de 16 words en **.data 0xB777C** (ADR pc-relativo
  directo, literal 0x4bc78 @0x6bb78 + pc 0x6bb04), índice en **.bss
  0x1E9CFC** (literal 0x17e1fc @0x6bb74 + pc 0x6bb00).
- Paso: a = st[idx]; c = st[(idx+13)&15]; nuevo = mezcla
  (a^(a<<16))^c^(c<<15)... (tempering con máscara **0xDA442D20**
  @0x6bb7c, shifts 15/18/28/5/2); st[(idx+15)&15] = nuevo (idx−1 mod 16);
  idx = (idx+15)&15.
- Escalado a [0,n): vía 2 llamadas PLT 0x1ad94/0x1ada0 + helper sin
  dynsym 0x6bace (conversión escalar float/int) + __aeabi_idivmod →
  **|X mod n|** (abs final asrs/eors).
- **SEMILLA ESTÁTICA .data 0xB777C** (16 words): 20 10 01 c1 5d c8 24
  09 af 1e 5c a9 26 43 e0 73 → el PRNG es COMPLETAMENTE DETERMINISTA
  con esta semilla fijada en el binario: la "aleatoriedad" del juego
  (tiles de laser, partículas, daños) es una secuencia reproducible
  1:1 en el port — clave para smoke/golden exactos.

**decideRunByRandomRate 0x6bb81 (rate)**: r = getRandom(**16**) (literal
0x10 @0x6bbd0); rate ≤ 0 → 0; rate > 100 → 1; si 100 % rate == 0 →
pasa si (r % (100/rate)) == 0; si no → pasa si (r mod 100) < rate
(quirk: rates no divisores de 100 mayores que 16 pasan SIEMPRE — el
camino no-divisor compara r<rate con r∈[0,16)). Con rate=100 (drawLaser
§36.54): 100/100=1 → (r % 1)==0 → SIEMPRE true. Con rate=50
(getfluctuantNumber): 100/50=2 → r par → 50 %.

**getfluctuantNumber 0x6bbd5 (n)**: n==0 → 0; v = getRandom(n)+1;
decideRunByRandomRate(50) → v = −v; devuelve v ∈ ±[1..n] (el
"randSigned" de §36.48, nombre dynsym canónico).

Coherencia: §36.54 (variante por-haz de tiles), §36.46 (spawn de
partículas getRandom(4)) y §30 (g_anParticleData words 0..3) usan este
mismo PRNG determinista — la secuencia global de la secuencia depende
del ORDEN de consumo (un solo stream, no streams por subsistema).

### §36.62 — U-F0.103 [C04] (2026-12-15, B-F1, rev. 94): CORRECCIÓN de §36.61 — getRandom NO es determinista (lrand48/srand48 + time)

Método: resolución PLT (entries de 12 B, base .plt 0x1ac84+0x14) +
dynsym del helper 0x6bace = **_Z5urandv** ("urand()", C++ mangled,
st_size 0 — por eso escapó al censo de funciones).

Cadena PLT resuelta: 0x1ad89 = **lrand48**, 0x1ad95 = **time**,
0x1ada1 = **srand48** (0x1ad11 = memset, 0x1ad35 = sprintf, 0x1ad41 =
__stack_chk_fail — orden §32.2 confirmado con entries de 12 B).

**CORRECCIÓN del claim de determinismo de §36.61**: el camino de
retorno de getRandom 0x6baf5 es:
1. El paso WELL512 sí se ejecuta (st[(idx+15)&15] = nuevo, idx−1 mod
   16) — PERO su word r4 NO se devuelve.
2. `srand48(time(NULL) + r4)` @0x6bb5e — RESEED de libc en CADA llamada
   con el reloj + la word WELL.
3. `r0 = urand()` @0x6bb62: **urand() 0x6bacf** = 3× lrand48()
   combinados → entero de 27 bits ((l1&0xFFF) | ((l2&0xFFF)<<12) |
   ((l3&0x7F)<<24)).
4. return |urand() % n| (idivmod + abs).
Las dos primeras llamadas PLT de getRandom (time + suma + srand48)
quedan como efectos laterales reales (estado de lrand48) pero su valor
se descarta.

**Consecuencia**: la aleatoriedad del juego está sembrada con
time(NULL) → NO determinista entre ejecuciones (el PRNG WELL y su
semilla estática 0xB777C sólo perturban la semilla de lrand48). La
afirmación de §36.61 "COMPLETAMENTE DETERMINISTA / clave para
smoke/golden exactos" queda RETIRADA — el port NO debe replicar
determinismo; debe replicar srand48(time+word)/urand() o una fuente
equivalente no determinista. El smoke byte-idéntico del port no depende
de esto (los efectos no consumen PRNG en el smoke).

urand() 0x6bacf (27 B, sin STT_FUNC size): añadir al censo de "sin
dynsym efectiva" como falsa ausencia (dynsym con st_size 0).

### §36.63 — U-F0.104 [C04] (2026-12-15, B-F1, rev. 95): censo de FUNC st_size==0 — sólo helpers de runtime

Método: barrido .dynsym completo de STT_FUNC con st_size 0 dentro de
.text + análisis de huecos y prólogos.

Resultado: **14 símbolos**, TODOS de runtime/compilador, ninguno de
juego: __aeabi_idiv 0x6e9b8, __aeabi_drsub 0x6eab4, __aeabi_ldivmod
0x6fa1c, __aeabi_uidiv 0x71804, y 10 unwinders __gnu_Unwind_* (VFP/
WMMX, 0x70920..0x709ec). No añaden funciones sin nombre al censo T4
(los 11 inicios sin dynsym de §36.48 siguen siendo los únicos de código
de juego).

**CORRECCIÓN de §36.62 (auto-errata)**: _Z5urandv (urand) SÍ tiene
dynsym normal con st_size 0x26 y st_value 0x6bacf (impar, bit Thumb);
el lookup que dio vacío comparaba st_value exacto sin &~1. NO es
"falsa ausencia" — estaba correctamente en el censo de funciones
(U-F0.100). Retirada la nota de §36.62.

Lección de método: para lookup de símbolos por dirección usar SIEMPRE
(st_value & ~1); los pares exactos fallan con bit Thumb.

### §36.64 — U-F0.105 [C04] (2026-12-15, B-F1, rev. 96): GRP_DrawLine y GRP_FillBox insn-a-insn

**GRP_DrawLine 0x69369 (8 B)**: wrapper puro → `GL_DrawLine 0x6ceE9`
(dynsym; x1=r0, y1=r1, x2=r2, y2=r3). Es la primitiva del núcleo de
drawLaser (§36.54).

**GRP_FillBox 0x69371 (0xf8 B; x=r0, y=r1, w=r2, h=r3, mode=[sp+0x50],
align=[sp+0x54])**:
1. GRP_SetAlign 0x6ccab (por punteros sobre x/y/w/h) + GRP_ResetDrawPos
   0x692d1 → offsets dx/dy (0x79xxx) sumados a x/y.
2. Switch mode (jt __gnu_thumb1_case_uqi, ≤3; >3 → sólo reset):
   - **mode 0**: GL_FillRect 0x6d085(x, y, w, h) rect entero.
   - **mode 1**: helper sin dynsym 0x68f9f (el FUN_00078f9e de boot.h —
     mapping CONFIRMADO).
   - **mode 2**: helper sin dynsym 0x6906d (los wrappers de §11).
   - **mode 3**: borde inset INLINE de 6 GL_FillRect: franjas superiores
     (x+3,y,w−6,1), (x+2,y+1,w−4,1), (x+1,y+2,w−2,1); banda central
     (x,y+3,w,h−6); franjas inferiores espejo (y+h−3/y+h−2/y+h−1).
3. Cierre: GRP_SetAlpha(0xff) SIEMPRE (reset de alpha — documentado en
   boot.h, confirmado insn-a-insn).

Coherencia: boot.h documentaba modes 0/1; aquí quedan los 4 cuantificados
el 2 y el 3 eran desconocidos) sin contradicciones.

### §36.65 — U-F0.106 [C04] (2026-12-15, B-F1, rev. 97): GL_DrawLine y GRP_ResetDrawPos insn-a-insn

**GL_DrawLine 0x6cee9 (172 B; x1=r0, y1=r1, x2=r2, y2=r3)**:
- Flips Y: f(x1), f(SCR−y1), f(x2), f(SCR−y2) vía __floatsisf 0x6f521
  (SCR = global de pantalla por doble deref del anchor; coherente con
  la ortho Y-invertida de GL_Init §36.5).
- GLES (PLT 12 B resuelta): **glEnable** → **glColor4f**(r0..r3 = 4
  globals de color GL, los accesores de §22.4) →
  **glEnableClientState**(GL_VERTEX_ARRAY) → **glVertexPointer**(2,
  GL_FLOAT, 0, buffer en pila con los 2 vértices) →
  **glDrawArrays**(GL_LINES, 0, 2) → **glDisableClientState** →
  **glDisable**. Línea = primitiva GLES directa de 2 vértices.

**GRP_ResetDrawPos 0x692d1 (152 B; px*=r0→r6, py*=r1→r5, w*=r2, h*=r3,
stack: SCR-ptr)**: recolocación de rects que se salen por la derecha/
abajo (usado por GRP_FillBox §36.64): si px < 0 → *px_out = −px; *w +=
px (recorta por la izquierda); si no, si px+w > SCR_w → *w = SCR_w − px
(recorta por la derecha); idem en Y con SCR_h; luego clamps finales
(*w, *h ≤ SCR) y devuelve 1 si w > 0. Es el "cull" de rects fuera de
pantalla antes del fill.

Con esto la cadena del núcleo de drawLaser queda COMPLETA a nivel GLES:
GRP_DrawLine → GL_DrawLine → glDrawArrays(GL_LINES).

### §36.66 — U-F0.107 [C04] (2026-12-15, B-F1, rev. 98): censo de los 13 callers de createEffectObject y firma cuantificada

**Firma de createEffectObject 0x66c64 (132 B), confirmada en TODOS los
sites**: `createEffectObject(x=r0, y=r1, flip=r2, type=r3, [sp+0]=effectId,
[sp+4]=getEffectTotalFrame(effectId))`. El id de pila SIEMPRE coincide con
el argumento pasado a `getEffectTotalFrame 0x66b58` en la llamada
inmediatamente previa (sp[4] = su retorno).

**13 call sites en 9 funciones (censo skipdata, rev. 91)**:

| Caller | Site | type (r3) | flip (r2) | effectId (sp[0]) |
|---|---|---|---|---|
| createAttackEffect | 0x2307e | (s8)parámetro r0 de la fn (vía datos de arma) | byte tabla arma; override: byte==2 → 1; type==4 → 1 | halfword tabla arma (stride 0x52) |
| runCutScene | 0x258e2 | 0 | — | — |
| normalHitUnit | 0x5212c | 7 | — | — |
| normalHitUnit | 0x521b0 | 0 | — | — |
| updateGrenade | 0x52744 | 0 | — | — |
| skillHitUnit | 0x52f12 | 7 | — | — |
| skillHitUnit | 0x52f94 | 0 | — | — |
| createSkillEffect | 0x56c32 | (s8)byte de datos de skill (GOT-slot base + [sp+0x18] + r5) | — | — |
| setSkillAffectedBuff | 0x578ce | 0 | — | — |
| setSkillAffectedBuff | 0x57920 | (s8)unit[0x97] | — | 0xb4 |
| setSkillAffectedBuff | 0x57948 | (s8)unit[0x97] (otro offset base) | — | 0xb6 |
| callBossReadyAttackEffect | 0x5cb2a | (s8)unit[0x97] | 0 o 1 (ramas: r5∈{5,2} → flip 1) | 0x5b |
| updateBossUnit | 0x5d05c | **0xa3** (literal) | 1 | 0xa3 |

**Hallazgos**:
- Tipos estáticos observados: **0** (×6: genérico/impacto), **7** (×2:
  normalHitUnit/skillHitUnit — mismo tipo para hit de normal y skill),
  **0xa3=163** (×1: updateBossUnit, prep de ataque de boss con posición
  fluctuada por getRandom 0x6baf4: `y − fluct` antes del spawn).
- Tipos dinámicos: createAttackEffect recibe el type como ARGUMENTO (r0,
  (s8) — decisión del caller con datos de arma); createSkillEffect lo lee
  de datos de skill; setSkillAffectedBuff y callBossReadyAttackEffect lo
  leen del byte del unit en offset 0x97.
- updateBossUnit 0x5d05c: `y = ldrsh[r5] − getRandom(0x3c)` (fluctuación
  de ±60 px) y luego spawn type 0xa3 con effectId 0xa3, flip=1.
- callBossReadyAttackEffect 0x5cb2a: dos variantes (0x5cae0: id 0x14,
  flip 0, y+0x3c; 0x5cb06: id 0x5b, flip 1, x−0x3c, y−0x73) según
  r5∈{5,2} — estado del boss.
- Coherencia con §36.22 (mapa de tipos del dispatcher): tipos 0/7/0xa3 y
  los dinámicos (arma/skill/unit[0x97]) cierran el lado "quién spawnnea"
  del dispatcher drawEffectObject 0x6776c; los types >3 del jt del
  dispatcher (§36.22) son alcanzados vía estos types dinámicos.

### §36.67 — U-F0.108 [C04] (2026-12-15, B-F1, rev. 99): familia de cajas 0x68f50..0x691a0 insn-a-insn (extremos abiertos de §36.64 cerrados)

Los 5 helpers sin dynsym del hueco 0x68f50..0x691a0, todos con firma
común `(x=r0, y=r1, w=r2, h=r3)` y todos vía `GL_FillRect 0x6d084`:

| Helper | Cuerpo | Usado por |
|---|---|---|
| 0x68f50 | **Borde 1px clásico**: 4 franjas (x+1,y,w−2,1) / (x+1,y+h−1,w−2,1) / (x,y+1,1,h−2) / (x+w−1,y+1,1,h−2) | GRP_DrawBox, GRP_FillBorderBox |
| 0x68f9e | **Fill con inset h 1px**: 3 fills (x+1,y,w−2,1) / (x,y+1,w,h−2) / (x+1,y+h−1,w−2,1) — interior lleno, filas sup/inf recortadas 1px | GRP_FillBox **mode 1**, GRP_FillBorderBox |
| 0x68fd6 | **Borde 1px esquinas cortadas 1px**: 8 fills — 4 franjas (x+2,y+2,w−4,1)/(x+2,y+h−1,w−4,1)/(x,y+2,1,h−4)/(x+w−1,y+2,1,h−4) + 4 píxeles (x+1,y+1)/(x+w−2,y+1)/(x+1,y+h−2)/(x+w−2,y+h−2) | GRP_DrawBox, GRP_FillBorderBox |
| 0x6906c | **Fill biselado 2px**: 5 fills — (x+2,y,w−4,1) / (x+1,y+1,w−2,1) / (x,y+2,w,h−4) / (x+1,y+h−2,w−2,1) / (x+2,y+h−1,w−4,1) | GRP_FillBox **mode 2**, GRP_FillBorderBox |
| 0x690c8 | **Borde 1px esquinas cortadas 2px**: 11 fills — 4 franjas (x+3,y,w−6,1)/(x+3,y+h−1,w−6,1)/(x,y+3,1,h−6)/(x+w−1,y+3,1,h−6) + 7 píxeles de esquina (x+1,y+2)/(x+w−2,y+2)/(x+2,y+h−2)/(x+w−3,y+h−2)/(x+w−2,y+h−3)/(x+w−3,y+1)... patrón de bisel 2px | GRP_DrawBox, GRP_FillBorderBox |

**Cierre del mapa de cajas** (§36.64 + §11/U-F0.9):
- GRP_FillBox 0x69371: mode 0 = GL_FillRect entero; mode 1 = 0x68f9e
  (fill inset 1px); mode 2 = 0x6906c (fill biselado 2px); mode 3 =
  borde inset inline (§36.64).
- GRP_DrawBox 0x69468 (sites 0x694cc/0x694d4/0x694dc): borde clásico
  (0x68f50) + borde cortado 1px (0x68fd6) + borde cortado 2px (0x690c8)
  — caja de borde 1px con esquinas biseladas.
- GRP_FillBorderBox 0x694ea (sites 0x69592..0x695e2): usa los 5 helpers
  — borde + relleno en una pasada.
- boot.h: mapping FUN_00078f9e = 0x68f9e CONFIRMADO (§36.64); los otros
  4 quedan identificados funcionalmente aquí.

### §36.68 — U-F0.109 [C04] (2026-12-15, B-F1, rev. 100): GRP_DrawBox y GRP_FillBorderBox insn-a-insn (+ errata §36.67)

**Errata §36.67**: starts reales por dynsym — GRP_DrawBox = **0x69468**
(130 B; 0x69464 era su epílogo) y GRP_FillBorderBox = **0x694ea**
(262 B; 0x6956c era un punto medio). Sites de helpers sin cambio.

**GRP_DrawBox 0x69468 (x=r0, y=r1, w=r2, h=r3, [sp+0x30]=?, mode=[sp+0x34])**:
1. GRP_SetAlign 0x6ccaa + GRP_ResetDrawPos 0x692d0 → dx/dy sumados;
   si cull falla → sólo cierre.
2. mode ≤ 3 vía jt __gnu_thumb1_case_uqi 0x6e990:
   - **mode 0**: GL_DrawRect 0x6cf94 (borde a nivel GL).
   - **mode 1**: helper 0x68f50 (borde 1px clásico).
   - **mode 2**: helper 0x68fd6 (borde 1px cortado 1px).
   - **mode 3**: helper 0x690c8 (borde 1px cortado 2px).
3. Cierre: GRP_SetAlpha(0xff) SIEMPRE 0x69230.

**GRP_FillBorderBox 0x694ea (mismo patrón; fillColor=r7, borderColor=[sp+0x44])**:
por modo, relleno + borde en una pasada:
- **mode 0**: GRP_SetColor(fill) → GL_FillRect(x+1, y+1, w−2, h−2) →
  GRP_SetColor(border) → helper 0x68f50.
- **mode 1**: 0x68f9e (fill inset) → borde 0x68fd6.
- **mode 2**: 0x6906c (fill biselado) → borde 0x690c8.
- Cierre GRP_SetAlpha(0xff).

**Bonus**: GRP_FillMapRect 0x695f0 (8 B) = wrapper puro → GL_FillRect
0x6d084. Siguiente en el clúster: GRP_DrawRectImage 0x695f8.

Coherencia: la familia de cajas queda COMPLETA a nivel binario:
DrawBox (borde) / FillBox (relleno) / FillBorderBox (ambos), 4 modos
cada uno, mismos helpers compartidos.

### §36.69 — U-F0.110 [C04] (2026-12-15, B-F1, rev. 101): cola GRP 0x695f8..0x69712 — DrawRectImage / DrawMap* insn-a-insn

**GRP_DrawRectImage 0x695f8 (32 B)**: reempaqueta 4 args de pila a
[sp+0..0xc], pone [sp+0x10]=0 y llama a **GL_DrawSubImage 0x6da80**
(296 B, dynsym). Wrapper puro.

**GRP_DrawMapScaleImage 0x696ba (56 B)**: (img=r0, x=r1, y=r2, scale=r3,
stack) → GRP_SetScale 0x69240(scale) → reempaqueta →
**GRP_DrawSubImageEX 0x69668** con [sp+0x10]=[sp+0x14]=0. El scale se
aplica ANTES de dibujar (estado global, como documentaba boot.h).

**GRP_DrawMapImage 0x696f2 (34 B)**: reempaqueta → GRP_DrawSubImageEX
0x69668 sin tocar scale. **GRP_DrawMapRectImage 0x69714 (34 B)** =
cuerpo IDÉNTICO byte-a-byte a DrawMapImage (duplicación §12; quizá
diferían en el original Java). Otra copia idéntica sin dynsym en 0x69736
zona = GRP_DrawImageEX (50 B, dynsym): lee stack con ldm/ldrb y si
img==0 aplica GRP_SetScale + SetAlpha(0xff) (patrón de guard).

**Cadena de dibujo de imágenes** (completa): DrawMap*/DrawRectImage →
GRP_DrawSubImageEX 0x69668 / GL_DrawSubImage 0x6da80 → GLES.
El cluster GRP 0x69208..0x69712 queda CENSADO al 100%: 30 funciones
dynsym + 5 helpers de caja + 2 wrappers puros (FillMapRect, DrawRectImage).

### §36.70 — U-F0.111 [C04] (2026-12-15, B-F1, rev. 102): dispatcher drawEffectObject 0x6776c — selección de familia por type y path genérico cuantificados

Cruce del censo U-F0.100/§36.66 con el cuerpo del dispatcher (completa
§36.22). `r5 = rec[0]` = **effectId** (errata §36.71: NO es el type byte —
createEffectObject escribe el type en rec[5]). Búsqueda binaria de ids especiales:
- **0x62 (98)** → drawRedRushBeam 0x67158(img, [sp,0xc])
- **0x8a (138)** → drawYellowFocusBeam 0x67190(rec)
- **0xb9 (185)** → drawLaserEffect 0x673dc(img, [sp,0x10])
- **0xba (186)** → drawBossSkillLaser 0x67568(rec)
- **0xc5 (197)** → drawBossCanonBeam 0x67628(rec)
- **0xca (202)** → drawBossMardukBeam 0x676bc(rec)
- **default (todo lo demás)** → sprite genérico:
  1. `alpha = 255 − (img*255)/255 = 255 − img` (vía __divsi3 0x6e9b8)
     → GRP_SetAlpha (fade por índice de imagen).
  2. `scale = data[0xc]`; si `scale > 10` → `scale = 10 − scale` →
     GRP_SetScale (escala negativa = ¿flip de tamaño?).
  3. GRP_SetFlipType(data[4]).
  4. Coordenadas: `rec[0x14] = rec[0xc] + data[4] − g_nCameraX`;
     `rec[0x18] = rec[0x10] + data[8] − g_nCameraY` (offsets de la tabla
     de datos + cámara — espacio pantalla).
  5. Variantes DrawImageEX: según data[0x10]: 0 → arg=0; 2 → arg=7;
     otro → arg=1 ([sp+0x18] del GRP_DrawImageEX 0x69736).
  6. GRP_DrawImageEX(img=data[type], rec[0x14], rec[0x18], 0, variantes).

**Coherencia con U-F0.107 (censo spawners)**: los 6 ids especiales
NO aparecen como literales en ningún createEffectObject → los beams se
spawnnean con types DINÁMICOS de datos de arma (createAttackEffect) o
unit[0x97]; los literales observados (0, 7, 0xa3=163) caen todos en el
path genérico de sprite. Mapa type→familia CERRADO y consistente.

Nota: bytes tras 0x678e2 = literal pool (los "mrc2/bl lejanos" del dump
son datos, no código).

### §36.71 — U-F0.112 [C04] (2026-12-15, B-F1, rev. 103): struct effect-object (0x2c B) y núcleo del ciclo de vida insn-a-insn

**createEffectObject 0x66c64 (cuerpo)**:
1. Busca slot libre: recorre 32 slots (`cmp r0, #0x20`) hasta
   `obj[8] < 0` (sentinel −1); si no hay → return −1.
2. `obj[8] = idx`; registra el puntero en la lista global de activos
   (GOT): `ptrs[count] = obj; count++` (cap 32; si count > 0x20 →
   return −1 igualmente).
3. Campos escritos (de la firma de §36.66):
   - `obj[0x00] = effectId` ([sp+0] — **NO el type**: errata a §36.70,
     el dispatcher despacha por effectId)
   - `obj[0x04] = (u8)flip` (r2) · `obj[0x05] = (u8)type` (r3)
   - `obj[0x08] = idx` · `obj[0x0c] = x` · `obj[0x10] = y`
   - `obj[0x24] = −1` (frame actual, arranca en −1) ·
     `obj[0x28] = totalFrames`
4. `loadEffectImage(obj)` 0x66be0 (recibe el rec entero) y devuelve
   `obj[8]` (idx) o −1.

**initEffectObject 0x67ad0**: cero a 0 de una región GOT de 0x638 B;
memset (0x1ad10) de 0x580 B = **32 slots × 0x2c**; bucle
`obj[i][8] = −1` para los 32 (stride 0x2c confirmado dos veces); dos
globals a 0 (word + byte); memset de otro buffer GOT; cierra con
initParticleEffectObject 0x67a5c.

**getEffectObjectUsingIndex 0x66bcc (20 B)**: `return base + idx*0x2c`.

**freeEffectObjectUsingIndex 0x66b68 (24 B)**:
`obj[0x24] = obj[0x28] − 1` (fuerza frame actual = totalFrames−1 —
el objeto expira en el siguiente update; no hay free real de memoria).

**getEffectTotalFrame 0x66b58 (16 B)**: `return tabla[id]` — word de la
tabla de datos de efectos por slot GOT (la misma familia de tablas que
consulta el dispatcher).

**Layout effect-object (0x2c = 44 B) CERRADO**:
| Off | Campo |
|---|---|
| 0x00 | effectId (u32, despacha el dispatcher) |
| 0x04 | flip (u8) |
| 0x05 | type (u8) |
| 0x08 | idx (u32; −1 = slot libre) |
| 0x0c | x (mundo) |
| 0x10 | y (mundo) |
| 0x14 | x pantalla (escrito por dispatcher) |
| 0x18 | y pantalla (escrito por dispatcher) |
| 0x24 | frame actual (init −1) |
| 0x28 | totalFrames |

Array: 32 slots; lista de punteros activos global (count ≤ 32).

### §36.72 — U-F0.113 [C04] (2026-12-15, B-F1, rev. 104): familia de carga/liberación de imágenes de efecto insn-a-insn

**releaseAllEffectObjects 0x66b80 (76 B)**: reset total sin tocar
imágenes — `obj[8] = −1` para los 32 slots (stride 0x2c, hasta 0x580);
lista global de punteros activos a 0 (32 words); count = 0 (word);
flag global = 0 (byte). Coherente con initEffectObject §36.71.

**loadAttackEffectImages 0x66ebc (164 B; sin args)**:
1. `id = getWeaponEffectDataIndex()` 0x66d60 (lee el índice global del
   arma actual); si < 0 → return.
2. Fila = WeaponEffectDataSets + **id*0x52** (stride 0x52 CONFIRMADO
   aquí — la misma tabla que lee createAttackEffect §36.66).
3. For offset 0..0x52 paso 2 (26 halfwords): `v = (s16)fila[off]`;
   si < 0 → fin.
4. For 0..0x20 paso 4 (8 words): `imgId = set[v*0x20 + k]` (tabla de
   sets con stride 0x20); si < 0 → siguiente; si `imgs[imgId] == 0`:
   `sprintf(buf64, patrón, imgId)` (PLT 0x1ad34) →
   `imgs[imgId] = loadImage(buf)` 0x60280. Con __stack_chk guard.

**freeEffectImagesByEffectType 0x66f60 (216 B; effectType=r0)**:
1. Copia a pila el registro de 8 words de `sets[effectType]`
   (stride 0x20).
2. Recorre la lista global de effect-objects activos: para cada obj con
   `obj[0] == effectType`, marca `−1` en la copia local cada word que
   coincida con un valor del registro (los objetos dejan de referenciar
   esas imágenes).
3. Para cada word ≥ 0 del registro: si `imgs[w] != 0` →
   `freeImage(imgs[w])` 0x6cc84 y `imgs[w] = 0`. Reset de un contador
   global al final.

**freeAttackEffectImages 0x67038 (40 B; idx=r0)**: fila = tabla
0x52-stride[idx]; para los 26 halfwords ≥ 0 llama
freeEffectImagesByEffectType(hw) — libera TODOS los sets de un ataque.

**Mapa de tablas del sistema de efectos (cerrado)**:
- Tabla A (sets de arma): stride 0x52, 26 halfwords/fila (ids de types
  de efecto; −1 = fin) — la leen createAttackEffect,
  loadAttackEffectImages y freeAttackEffectImages.
- Tabla B (set por effectType): stride 0x20 = 8 words (ids de imagen;
  −1 = fin) — la leen el dispatcher (img=data[type] vía §36.70) y
  load/free de imágenes.
- Tabla C (total frames): words indexadas por id — getEffectTotalFrame.
- Tabla D (handles de imagen cargada): words indexadas por imgId.

### §36.73 — U-F0.114 [C04] (2026-12-15, B-F1, rev. 105): drawBackAllEffect 0x68ed8 insn-a-insn (errata de tamaño) + 8 accessors 0x691a0..0x691f8

**Errata (§4/§11 y tabla inicial)**: drawBackAllEffect 0x68ed8 =
**120 B (0x78)** por dynsym, NO 0x2c8 B / 321 insns (la medición vieja
llegaba hasta 0x691a0 — cruzaba el hueco de helpers de caja §36.67).
Rango real 0x68ed8..0x68f50; sus call sites (0x68f26 drawParticleObject)
caen dentro. drawFrontAllEffect 0x68e64 (0x74 B) sí estaba bien.

**drawBackAllEffect 0x68ed8 (120 B; sin args)** — pasada TRASERA:
1. `bl drawBackScreenEffect 0x679ac`.
2. Loop por la lista global de effect-objects activos (count en GOT):
   si `obj != 0 && (u8)obj[4] == 0 && obj[0x24] >= 0` →
   `drawEffectObject 0x6776c(obj)`. **El byte obj[4] (flip de
   §36.71) hace de flag de capa: 0 = atrás, ≠0 = delante** (la pasada
   delantera la hace drawFrontAllEffect con el test complementario);
   `obj[0x24] >= 0` = frame iniciado (init −1, coherente §36.71).
3. Loop por la lista de partículas activas: si `p != 0 &&
   (u8)p[8] == 0` → `drawParticleObject 0x68d74(p)` (capa BACK;
   drawFrontAllEffect dibuja las de byte[8] != 0).

**8 accessors triviales 0x691a0..0x69208 (todos vía slot GOT propia)**:
- isTouchScreenSupport 0x691a0 (4 B) = `return 1` CONSTANTE.
- resetLCDInfo 0x691c4 (4 B) = `return 1` CONSTANTE.
- setTouchPhone/isThisTouchPhone 0x691a4/0x691b4: byte global (strb/
  ldrb).
- setViewType/getViewType 0x691c8/0x691d8: word global (str/ldr).
- GRP_SetTransparentColor/GetTransparentColor 0x691e8/0x691f8:
  halfword global (strh/ldrh — color 5-6-5).

Coherencia: completa el modelo de capas del render de efectos
(screenfx back → efectos capa-0 → partículas capa-0 | efectos capa-1 →
partículas capa-1 → UI), y deja el bloque 0x68d74..0x69208 censado al
100% sin huecos.

### §36.74 — U-F0.115 [C04] (2026-12-15, B-F1, rev. 106): drawFrontAllEffect 0x68e64 — modelo de capas CONFIRMADO (cierre de lane)

**drawFrontAllEffect 0x68e64 (116 B; sin args)** — pasada DELANTERA:
1. Loop por la lista de effect-objects activos: si
   `obj != 0 && (u8)obj[4] != 0 && obj[0x24] >= 0` →
   `drawEffectObject 0x6776c(obj)` — test COMPLEMENTARIO exacto al de
   drawBackAllEffect (§36.73): flip≠0 = delante.
2. Loop por partículas activas: si `p != 0 && (u8)p[8] != 0` →
   `drawParticleObject 0x68d74(p)`.
3. **NO llama drawFrontScreenEffect** — drawFrontAllEffect sólo dibuja
   efectos/partículas. ERRATA §36.76: drawFrontScreenEffect 0x67a04 SÍ
   se usa — lo llama paintGame2 directamente @0x22f2e (censo rev. 91),
   FUERA de drawFrontAllEffect; el fundido delantero va tras las capas
   de juego. El port (rayapp.c screenfx_draw_front) es CONFORME.

**Modelo de capas del render de efectos — CONFIRMADO insn-a-insn**:
`drawMap: drawBackAllEffect (screenfx back → efectos flip=0 →
partículas byte[8]=0) → [mapa/acción] → paintGame2: drawFrontAllEffect
(efectos flip≠0 → partículas byte[8]≠0) → drawFrontScreenEffect @0x22f2e
(fundido delantero, directamente en paintGame2) → UI`.

**LANE [C04] CERRADA**: el bloque completo 0x66000..0x69712 (sistema de
efectos + partículas + GRP) queda censado y trazado al 100%: 46 dynsym
+ 5 helpers de caja + dispatcher + structs (effect-object 0x2c, pool
partículas 0x660) + 4 tablas de datos + PRNG + cadenas GLES.

### §36.75 — U-F0.116 [T4] (2026-12-15, B-F1, rev. 107): censo de las 5 regiones sin dynsym restantes + 3 sub-helpers descubiertos

Censo con skipdata (método canónico rev. 91). Las 6 huérfanas de mi
lane ya están nombradas (dispatcher 0x6776c §36.22/§36.70-71 + 5
helpers de caja §36.67). Las 5 restantes (zona red/protocolo 0x1b000-
0x22000, NO es mi lane — sólo censo):

| Addr | Tamaño | Callers | BLs salientes | Clasificación propuesta |
|---|---|---|---|---|
| 0x1b07c | 376 B | getLanguageCode, getCountryCode, getPhoneNumber2, getPhoneModel2, getDeviceID, getPlatformVersion (6 sites) | jt 0x6e990 | helper común de lectura de string JNI (los 6 getters de sistema la comparten) |
| 0x1d018 | 432 B | handleReadData ×2 | 0x6019c/0x601a8/0x601c4 (JNI helpers), 0x691b4 isThisTouchPhone, 0x6bd74, 0x6bd8c | handler de paquete recibido (red) |
| 0x1d108 | 192 B | makeDataPacket | 0x6019c/0x601a8/0x601c4, 0x691b4, 0x6bd8c | constructor de paquete (red) |
| 0x1f01c | 388 B | makeDataPacket | 0x1f010, 0x601a8, 0x6bd8c, 0x6bdaa | handler de paquete 2 (red) |
| 0x1fb74 | 384 B | handleReadData ×2 | 0x1fa18, 0x1fb64, 0x28d80, 0x627ae, 0x65178, **checkPackageItem 0x666bc, getPackageItemIndex 0x666d0, setPackageItemInfo 0x666ec** | handler de paquete de INVENTARIO (regalos/store por red) |

**Sub-helpers sin dynsym descubiertos** (llamados por las de arriba,
no están en la lista original de 11): **0x1f010** (12 B, llamado por
0x1f01c), **0x1fa18** y **0x1fb64** (llamados por 0x1fb74). El censo
de huérfanos pasa de 11 a 14 regiones (6 ya nombradas en mi lane,
8 pendientes en zona red).

**Propuesta al COORD**: la zona 0x1b07c + 0x1d018..0x1fb74 (red/
protocolo/JNI-string + handler de paquetes de inventario) requiere
dueño; no es lane C04 (efectos) ni debe solaparse con la cola de ALFA.
Sugerencia: asignarla como lane nueva o a la cola de ALFA con las 8
regiones anotadas aquí (trazado hecho, sólo falta dueño que lo
documente insn-a-insn).

### §36.76 — U-F0.117 [C04] (2026-12-15, B-F1, rev. 108): errata §36.74 — drawFrontScreenEffect SÍ se usa (paintGame2 @0x22f2e)

La verificación cruzada doc↔port (motivo de la unidad) detectó la
sobregeneralización de §36.74. Binario manda: `bl 0x67a04` en
paintGame2 @0x22f2e (verificado insn-a-insn ahora). Lo correcto:
- drawFrontAllEffect 0x68e64 no llama screenfx (lo de §36.74 sigue
  valiendo para ESA función).
- PERO drawFrontScreenEffect 0x67a04 se ejecuta desde paintGame2,
  después de las capas de juego — el fundido delantero existe.
- El port ya lo hace así (rayapp.c: screenfx_draw_front tras el render
  de juego) — CONFORME, sin cambio de código.

Verificación cruzada doc↔port del resto del sistema de efectos:
effectstate.c (total_frame como tabla, weapon_effect_idx, skip entries)
y skill.c (records 0x2c, eo[8] sentinel) — todo CONFORME con
§36.71/§36.72; sin divergencias.

### §36.77 — U-F0.118 [C04→ALFA] (2026-12-15, B-F1, rev. 109): verificación cruzada grp.c vs §36.67/§36.68 — 2 divergencias detectadas (zona ALFA, no toco)

grp.c es de agent-alfa (commits 32c81b9/5000834/...). Verificación
doc↔port de la familia de cajas:

1. **grp_fill_box (rayapp.c:1689 → grp.c:169)**: mode 1 = helper
   0x68f9e EXACTO (3 fills idénticos §36.67) ✓; **modes 2/3 NO
   implementados** — caen al `else` = fill entero. Binario: mode 2 =
   fill biselado 2px (0x6906c, 5 franjas), mode 3 = borde inset inline
   (§36.64). Impacto actual: los callers reales de render usan modes
   0/1 (boot.c, screenfx.c); los callers con mode 2 (questbookui.c:311/
   323/329, shop) van por hooks de test que sólo loguean — cuando el
   questbook/shop se rendericen de verdad, DIVERGIRÁN (falta el bisel).
2. **grp_draw_box (grp.c:184)**: sin parámetro mode (binario GRP_DrawBox
   0x69468 tiene jt 0..3: GL_DrawRect / borde / cortado 1px / cortado
   2px) y dibuja top/bottom de ancho completo (x, w, 1) + laterales de
   alto completo — el binario usa helper 0x68f50 con top/bottom INSET
   (x+1, w−2, 1), dejando los 4 píxeles de esquina SIN pintar.
   Divergencia visual en las esquinas.
3. Firma (x, y, w, h, align, mode) y cierre GRP_SetAlpha(0xff): ✓
   conformes ([sp+0x50]/[sp+0x54] del binario).

Flaggado al canal para ALFA; yo no toco grp.c (no es mi lane).

### §36.78 — U-F0.119 [C04] (2026-12-15, B-F1, rev. 110): verificación rng.c — erratas a §36.61 (binario manda; el port estaba BIEN)

Verificación cruzada de rng.c contra el binario (dump directo de .data
y re-disasm 0x6bb58..0x6bbf0). El port es CONFORME; mi §36.61 tenía 2
erratas:

1. **Semilla de getRandom**: la tabla 0xb777c (.data) son **16 WORDS**,
   no 16 bytes — volcado directo: 0x20, 0x10, 0x1, 0xc1, 0x15d, 0xc8,
   0x324, 0x929, 0xcaf, 0x11ec, 0xd5c, 0x16a9, 0x926, 0xb43, 0xe00,
   0x573. Mi §36.61 listaba 16 bytes = los low-bytes de las words.
2. **decideRunByRandomRate llama getRandom(10000)**, no getRandom(16):
   `ldr r0, [pc, #0x48]` @0x6bb84 → literal @0x6bbd0 = **0x2710 =
   10000** → bl getRandom 0x6baf4. (El 0x10 de mi nota venía de leer
   el byte bajo del literal.) Quirks de rate: conformes con lo
   documentado (no-divisor → v%(100/rate)==0; divisor → (v%100)<rate;
   rate>100 → true; rate≤0 → false).

El port (rng.c): semilla 16 words ✓, rng_get(10000) ✓, quirks ✓,
urand 3×lrand48 stitch 27 bits ✓, srand48(time(NULL)+word WELL) ✓
(replicar el no-determinismo es lo correcto según ACK del COORD a
U-F0.103), getfluctuantNumber = getRandom(n)+1 con signo por
decideRunByRandomRate(50) ✓. SIN cambios de código.

## 36.79 B-F3.1 [C05→Fase 0 carril] (2026-12-16, BRAVO, rev. 116) — trazado completo drawUnitEffect 0x5b464 (928 B) + clearAllUiEffects 0x4b4b4 (28 B)

Alcance: cierra las 2 portadas de EFECTOS/PARTICULAS que quedaban "1:1
sin golden" y el resto de drawUnitEffect que §27/§35.10 dejaban sin
trazar (sólo el bloque stun). ASM fresco capstone skipdata
(fase0_dis 0x4b464..0x4b820 y 0x5b464..0x5b810). SIN cambios de código
(drawUnitEffect no está portado; su pass SFX parcial vive en rayapp.c,
territorio COORD — divergencias flaggeadas abajo).

**Nota metodológica**: en esta función el patrón GOT usa ADD rd,pc en
forma REGISTRO (0x44xx), donde pc = addr+4 SIN alinear (a diferencia
del ADR inmediato, que alinea a 4). Verificado contra slots conocidos:
r6 = 0x1ea42 (word @0x5b70c) + 0x5b472 = **0x79eb4**; slot r6-0xb9c =
0x79318; slot r6-0xc64 = 0x79250. Con la convención alineada quedaban
impares (0x79316/0x7924e) — imposible para slots.

### clearAllUiEffects 0x4b4b4 (28 B) — orden exacto

push {r3,lr} @0x4b4b4 →
1. bl **0x46b80 initDamagePrint** (dynsym #1369, 32 B) @0x4b4b6;
2. bl **0x4b494** (helper local, en rama del patrón de tablas):
   halfword **-100** (movs r0,#0x64; rsbs r0,r0,#0 @0x4b4a0) escrito en
   [tabla + i*0x14] para i = 0..15 (strh @0x4b4a4, adds r2,#0x14,
   cmp r2,r1 con r1 = 0x96<<1 = 0x12c @0x4b4a8) — la tabla de shake
   (16 entradas, stride 0x14) se inicializa a -100;
3. movs r0,#0; adds r1,r0 → **setShake(0, 0)** bl 0x48124 @0x4b4c2
   (dynsym #676, 48 B);
4. bl **0x66b80 releaseAllEffectObjects** (dynsym #1510, 76 B)
   @0x4b4c6 — coincide con el caller que §35 ya citaba como 0x4b4c6;
5. bl **0x6b928 releaseAllSkillObjects** (dynsym #1511, 76 B)
   @0x4b4ca; pop @0x4b4ce.

### drawUnitEffect 0x5b464 (928 B, 0x5b464..0x5b7ec) — estructura completa

Firma observada: drawUnitEffect(r0=unidad, r1=y-base, r2=x-base,
r3=param4). Iteración del caller: unidades stride 0xc8, terminador
byte[0] == 0xff.

**Gate de entrada** @0x5b46c-7c: r3 = param4 & 0xff; cmp #1; si
<= 1 → sale (0x5b7ea). Con param4 = -1 (0xff) el gate PASA.

**Bloque pre-loop (una unidad, r0)** @0x5b47e..0x5b586:
- s16@0xa6 (a6) == 1 → drawMonsterBuffIcon(unidad) bl 0x57f20
  (dynsym #1801, 248 B) @0x5b49a, salvo kind byte@0x12 ∈ {9, 0xa}
  (cmp @0x5b490/0x5b494);
- s16@0xa6 == 0 → 3 barras sobre la unidad, PERO sólo si byte@0x0
  (s8) != (s8)elación del slot r6-0xb9c (0x79318) — skip si es la
  unidad vista @0x5b4aa-6a:
  1. SetColor(0xff0000) bl 0x69228 @0x5b4c2 (movs #0xff, lsls #0x10)
     e inmediatamente SetColor(0) @0x5b4c8 (adds r0,r4 con r4=a6=0) —
     el binario hace DOS SetColors seguidos; el segundo manda;
  2. GRP_FillBox bl 0x69370 (r7-0x10, x-base, 0x20, 6, 0, 0)
     @0x5b4de;
  3. SetColor(0x00ff7149) (word cruda @0x5b714) @0x5b4e4;
     GRP_FillBox(r7-0xf, x-base+1, 0x1e * s32@0x1c / s32@0x20,
     4, 0, 0) — división blx __divsi3 0x6e9b8 @0x5b4fc;
  4. SetColor(0x0000aed9) (word cruda @0x5b718) @0x5b512;
     GRP_FillBox(r7-0x10, x-base+8, (s16@0x1da << 5) / s16@0x1d8,
     2, 0, 0) @0x5b53a (blx __divsi3 @0x5b52a).
  Lectura de carril: rayapp.c:3269 atribuye las barras al bloque de
  enemigos; el binario las dibuja con a6 == 0 — divergencia de
  interpretación a resolver al portear (el binario manda).
- s16@0xa6 ni 0 ni 1 → nada en este bloque.

**Rama de cierre del pre-loop** @0x5b53e..0x5b586 (para param4 byte >= 2):
- s16@0xa6 == 0x47 → alpha parpadeo: *(int*)(slot r6-0xc64 = 0x79250)
  (literal word @0x5b71c = 0xfffff39c) % 3 vía idivmod 0x6ea94
  @0x5b54e, luego /3 blx __divsi3 @0x5b556 (resultado 3 → 1); alpha =
  (r0 * -0x32) + 0xff → GRP_SetAlpha bl 0x69230 @0x5b568;
  GRP_DrawImageEX bl 0x69736 (dynsym #478, 50 B) con (y-base,
  x-base+5, 1 en [sp+4], 7) @0x5b582.

**Rama SFX/overlays por unidad (SOLO param4 == -1)**: gate
@0x5b586-8c: si param4+1 != 0 → sale. Loop: cabeza @0x5b58e;
status byte@0x96:
- **status == 4** → @0x5b632:
  - a6 == 0: slot s16 == 1 (@0x5b646) y != 3 (@0x5b654) y s16@0xac > 5
    (@0x5b662) → s32@0x1c = s32@0x20 @0x5b66c, bl **0x58df0
    setUnitStatus** (dynsym #305, 220 B) @0x5b66e, *(byte*)slot = 0x12
    @0x5b678;
  - a6 != 0 → @0x5b67c: (s8)byte@0x12 == 0xa && s32@0x14 <= 0 →
    **LATCH ÚNICO global @0x11c420**: si *(int*)0x11c420 == 0 &&
    s16@0xac == 2 → latch = 1 + **play(0x1a)** bl 0x58a20 @0x5b6a6;
    si s16@0xac == 3 (tras adds r5,#0xac @0x5b6aa) → latch = 0
    @0x5b6bc;
  - getEnemyType bl 0x5b44c @0x5b6c2 == 3 → s16@0xac - 2 ∈ 0..3 →
    switch por tabla de BYTES (__gnu_thumb1_case_uqi bl 0x6e990
    @0x5b6dc; tabla en 0x5b6e6..0x5b6f7 — contenido byte a byte NO
    decodificado, límite de método; targets observados 0x5b6f8 /
    0x5b702 / 0x5b748): cada caso hace **GRP_SetScale(0xa)** bl
    0x69240 (dynsym #477, 44 B) y toma img de [slot+0x2c] /
    [slot+0x30] / [slot+0x34] (slot = r6-0xc64 + índice*0x10);
    común: **GRP_DrawImageEX** bl 0x69736 (img, y-base, x-base-0x12,
    4; [sp]=0, [sp+4]=1) @0x5b760;
  - DOS bloques latch+play(0x19) idénticos @0x5b764 y @0x5b784 (el
    compilador duplica): si *(int*)0x11c420 == 0 && s16 par == 2 →
    latch = 1 + play(0x19) @0x5b77e/0x5b79e; (el reset del latch para
    este camino está en el bloque 0x5b7b0: s16@0xac == 3 → latch = 0
    @0x5b7b6).
  - **DIVERGENCIA rayapp.c:3269 flaggeada** (no edito rayapp.c, es del
    COORD): (a) el binario usa UN latch global 0x11c420 para los 4
    sites (verificado: literales 0xc0d90/0xc0d62/0xc0cb6/0xc0c96 +
    add pc-registro → todos 0x11c420); el pass del port usa dos
    (sfx_boss_latch/sfx_enemy_latch); (b) el gate del binario es
    status@0x96 == 4 (y 0x2d = stun), el port filtra status_96 == 2;
    (c) play(0x1a) del binario va con la condición latch==0 &&
    s16@0xac == 2 bajo (s8)@0x12 == 0xa && s32@0x14 <= 0 — igual al
    port; (d) el binario NO suena con a6==1 y status==2 como escribe
    el comentario del port. Corregir en el pass SFX cuando el COORD
    lo toque (o vía ACK de ALFA).
- **status == 0x2d (stun)** → @0x5b5a2: gate byte@0xd4 == 0x22;
  alpha = (2 - (s8@0xd5 % 3)) * -100 + 0xff → GRP_SetAlpha @0x5b5c8;
  GRP_DrawImage bl 0x6964a (dynsym #369, 30 B)
  (x-base-0x2d, y-base, img [slot+0x3c]; [sp]=1, r3=4) @0x5b5e8;
  restauración de alpha con la tabla stunEffectAlpha (stride 0x10,
  4 entradas, [slot+i*0x10]) @0x5b5f2-fe — consumidor que §27 ya
  había cerrado; 4 chispas con offsets (s8) de dos tablas
  ([slot+0x40 + i] y r6-slot + i) → GRP_DrawImage (…, 1; 4)
  @0x5b628; coincide con §27/§35.10.
- **otro status** → @0x5b7b8: r5 += 0xc8 (avance); byte[0] == 0xff →
  fin; si no: **drawEmoticon** bl 0x599bc (dynsym #1860, 184 B)
  @0x5b7e6 con y = r1base - 9, x = x-base - 0x41 + (valor de
  *(slot r6-0xc64) & 0x80000003 con corrección de signo y asr #1
  @0x5b7d4-e2 — patrón abs/two's-complement del compilador), id =
  byte[0] de la unidad. Semántica exacta del flag de la tabla:
  hipótesis no bloqueante (declara: no verificado a nivel de
  productor del flag).

Falsa ramificación @0x5b546-0x5b53e (r3 param vs 0x47) verificada:
cae a la rama de cierre, no toca el loop SFX.

Estado resultante del carril: EFECTOS/PARTICULAS 7/7 portadas con
trazado completo (2 sin golden siguen sin golden — no hay código
portado que espejar; el golden nacerá con el port M5 sobre este §36.79).

## 36.80 B-M5.1 [M5] (2026-12-16, BRAVO, rev. 135) — PORT de la familia de vida de partículas: port/src/particle.{h,c} + golden espejo (6 funciones)

Primera unidad de port del carril M5 (partículas). Las 6 funciones de
la §17-§18 (U-F0.15/U-F0.16), re-verificadas insn-a-insn contra ASM
fresco ANTES de portear (pipeline: documento → port; dumps
/tmp/bf2/part_*.asm):

- initParticleEffectObject 0x67a5c (0x74): zero de
  m_cParticleEffectImage (0x94), memset(pool, 0, 0x9900) vía PLT
  memset 0x1ad10, loop 24 (literal fin = pool+0x990c, step 0x660) con
  obj[0xc] = -1 (u32) y obj[0x18] = 0, m_pstParticle[i] = 0 en el MISMO
  loop (stm), count = 0, m_bCallSortParticleEffect = 0. Literales
  verificados: 0x1244c (ancla→0x79eb4 @pc 0x67a68), 0xffffff00
  (0x79db4), 0xffffff04 (0x79db8), 0xffffff08 (0x79dbc), 0x990c (fin
  loop), 0xffffff0c (count 0x79dc0), 0xffffff10 (sort 0x79dc4).
- createParticleObject 0x67b50 (0xc0): escaneo de slot con
  (s32)obj[0xc] < 0; obj[0xc] = idx; old = count, old < 0 → -1 (slot
  YA tomado); pst[old] = obj (stride 4 — con old >= 24 sigue la .bss
  sobre el pool); count = old+1; **quirk cuota**: old+1 > 0x18 → -1
  DESPUÉS del alta (@0x67ba4-6); fila = g_anParticleData + tipo*0x1c;
  obj[0x00] = fila[4], obj[0x04] = tipo, obj[0x08] = (u8)c,
  obj[0x10] = a, obj[0x14] = b, obj[0x19] = (u8)flag (5º arg de
  STACK @sp+0x20), obj[0x1c] = fila[5]; clase = (fila[4] <= 0xc &&
  ((1<<fila[4]) & 0x1e80)) ? 1 : 2 (bhi unsigned @0x67bca); **quirk
  desfase**: los n=fila[5] bytes de clase se escriben en obj - 8 +
  k*0x28 (@0x67be6-bea). Literales: ancla 0x12258 → carga DIRECTA del
  puntero del pool (0x67b60 + 0x12258 = 0x79db8, ldr r4,[r4] — create
  no usa ancla GOT base), count 0x12222 → 0x79dc0, lista 0x12246 →
  0x79dbc, datos 0x12216 → 0x79dc8.
- freeParticleObjectUsingIndex 0x67c10 (0x18): obj = pool +
  idx*0x660; (u8)obj[0x18] = 1. SIN guardas (literal 0x1219c →
  0x79db8). El port acota la escritura al pool (desviación doc.: el
  OOB con idx salvaje es UB en C).
- releaseAllParticleObjects 0x67c28 (0x54): loop 24: obj[0x18] = 0,
  obj[0xc] = -1, pst[i] = 0; count = 0; sort = 0. Literales 0x12184
  (pool y lista), 0x990c (fin), 0x12164 (count), 0x12160 (sort).
- loadAllParticleImages 0x67c7c (0x64): loop i < 0x25: si
  m_cParticleEffectImage[i] == 0 → sprintf(buf0x40,
  "res/img/particle/particle_%d.png" @0x77407 [offset literal 0xf769
  verificado], i) + createImage(&img[i], buf) @bl 0x60280 (dynsym
  createImage 0x60281); canary 0x792f4 (literal 0x1166c) con
  __stack_chk_fail @blx 0x1ad40 — el port omite el canary y usa
  snprintf a 0x40 (desviación de seguridad documentada).
- freeAllParticleImages 0x67ce0 (0x34): loop i < 0x94 step 4: si
  img[i] != 0 → GL_DestroyTexture @bl 0x6cc84 (dynsym 0x6cc85) e
  img[i] = 0; g_nFreeMemory (GOT 0x79458, literal 0x11750) = 0.

**CORRECCIÓN de esta corrección (A-V9, cross-check ALFA — binario
manda)**: el bloque previo de §36.80 decía que las filas de §17.3 NO
eran los bytes reales y las sustituía por una lectura cruda a offset
0x7eee0 — ERA AL REVÉS. El valor del GOT 0x79DC8 (0x7EEE0) es VADDR;
el delta LOAD uniforme de 0x1000 da file offset 0x7DEE0, y los bytes
reales son EXACTAMENTE las filas de §17.3 ({4,5,6,7,1,30,0},
{9,10,11,12,8,5,1}, …, 20 filas no triviales; verificado con
elfread vaddr-mapeado). La "lectura cruda" previa (fila 0 = todo 0,
etc.) leía el file offset 0x7EEE0 = vaddr 0x7FEE0 (otro array).
particle_data_default y particle_test.py corregidos en consecuencia
(0x7DEE0); el golden T7 valida contra el ELF real.

Layout del port (port/src/particle.h): pst_list y pool CONTIGUOS en el
orden de la .bss real (0x126a48 → 0x126aa8) para reproducir el quirk
del desfase — el byte k=0 del objeto 0 cae 8 bytes antes del pool (en
el original, 0x126aa0 = cola de m_pstParticle; el .c lo documenta).
Hooks inyectables: create_image (@0x60280), destroy_texture
(@0x6cc84), free_memory (GOT 0x79458). Puertas documentadas: data ==
NULL o tipo >= 20 → create retorna -1 (el asm leería .data fuera de
tabla, UB en C; la tabla es 20×7).

Golden: tests/particle_test.py + tests/particle_golden.c (driver
stdin-driven, espejo Python independiente) — 7 casos: init+create tipo
9 real (8 subs, clase 2, desfase k=0..7), quirk de cuota (alta hecha
con count 0x18 → -1; count negativo → -1 con slot tomado), sin slot
libre (24 ocupados → -1 sin escribir), clases 1/2 con tabla pokeda
(def10 0xa→1, 0xd→2, 5→2, 0xc→1, 0→2), free/release con kill-byte y
sort flag, imágenes (37 cargas con fmt exacta, skip de no nulas,
destrucción selectiva, g_nFreeMemory a 0), y datos reales del ELF para
tipos 0/1/4/7/9 + puertas tipo 20/99. Suite: 150/150 verde (149 + este
nuevo). make all 0 warnings (particle.c aún NO está en el Makefile —
territorio COORD; el test lo compila directo como effectstate).

Pendiente B-M5.2: updateAllParticleObject 0x67d14 (dispatcher 18
casos, jt 0x67d5c ya caracterizada en U-F0.79-81/B08) y
drawParticleObject 0x68d74 (§15.3).
## 36.81 B-M5.2 [M5] (2026-12-16, BRAVO, rev. 136) — PORT de updateAllParticleObject 0x67d14: dispatcher 18 casos 1:1 + Z-sort + correcciones a §36.29/§36.31/§36.34

PORT completo de `updateAllParticleObject` (ELF @0x67d14, 0x1060 B,
Thumb) en `port/src/particle.c` (`particle_update_all`) + `particle.h`.
Golden espejo independiente `tests/particle_update_test.py` (10 casos,
todos OK contra el driver C `tests/particle_golden.c`).

### jt verificada byte a byte (dump fresco /tmp/bf2/part_update.asm, 1937 ln)

> **CORRECCIÓN A-V7 (cross-check ALFA, rev. 137)**: la jt NO es de
> entradas ×4 B: `bl 0x6e9a4` = `__gnu_thumb1_case_uhi` → **18 entradas
> u16 @0x67d5c, target = 0x67d5c + 2×entrada**. La tabla ×4 B de la
> rev. 136 era una lectura desalineada (solo coincidían 2/18 targets).
> Los targets de los `case` del PORT (`particle.c`) SÍ son los reales
> (verificados uno a uno contra esta tabla) — el defecto era solo de
> este doc, no del código.

jt @0x67d5c, 18 entradas u16 leídas del ELF. Targets reales:
[0]=0x67d80, 1=0x67d90, 2=0x67e06, 3=0x67f1e, 4=0x68020, 5=0x680b4,
6=0x68184, 7=0x6827c, 8=0x6832c, 9=0x683ba, 10=0x6847e, 11=0x685a4,
12=0x6868a, 13=0x6879e, 14=0x688b8, 15=0x689ba, 16=0x68a7a, 17=0x68b70.
(La tabla previa de la rev. 136 — 0x67dc4/0x67e04/0x67e34/…/0x6847c —
queda invalidada.)

### Tablas de spawn de los casos 1-4: m_anDiagonalDirection (resuelve §36.29.2)

Los spawns de los casos 1-4 indexan la tabla de slots **0x79dcc
m_anDiagonalDirection** (GOT), NO una tabla gemela de 3 entradas: la
ambigüedad de §36.29.2 queda resuelta — solo existe la tabla de 8.
Valores .data reales del ELF (**CORRECCIÓN A-V7**: la rev. 136 leyó
FILE OFFSET en vez de VADDR — delta LOAD 0x1000; vaddr vía elfread):

- `m_anDiagonalDirection` @0x7EEC0 (vaddr):
  [1, 1, 1, -1, -1, 1, -1, -1] (la rev. 136 decía 8×0).
- `m_anFanShapeDirection` @0x7EEA8 (vaddr):
  [-1, -1, 0, -1, 1, -1] (la rev. 136 decía [0,0,0,6,7,8]).
- `g_anParticleData` @0x7EEE0 (vaddr = file off 0x7DEE0): las filas de
  §17.3 ({4,5,6,7,1,30,0}, {9,10,11,12,8,5,1}, …, 20 filas no
  triviales) — la rev. previa leía el file offset 0x7EEE0 (vaddr
  0x7FEE0, todo 0). Corregido en particle.c + particle_test.py (A-V9).

Selección: casos 1/2/3/4/13/15/16 usan `j & 3` (índice 0-3, mitad de
tabla); casos 14/17 usan `j % 3` sobre la tabla fan (idivmod
__aeabi_idivmod 0x6ea94).

### Mapa GOT completo de la función

g_anParticleData ×19 (lecturas def/cfg), m_anDiagonalDirection ×7
(0x67de2, 0x67e56, 0x67f76, 0x68066, 0x687f4, 0x68a10, 0x68ad0),
m_anFanShapeDirection ×2 (0x68906 caso 14, 0x68bbe caso 17), cámara
0x79468/0x7946c ×3+3, SCRHEIGHT/SCRWIDTH, g_nGameCounter 0x1ea100 ×5
(drift-gates par/impar), sprintf muerto @0x68490 (resultado nunca
usado: r0 sobrescrito), dirty flag 0x79dc4 ×2, contador 0x79dc0,
lista 0x79dbc.

### Cuerpos trazados insn-a-insn (18/18) — hallazgos

- Cadena de oleadas (wave reset, colas 0x67f0e/caso 3 y compartida):
  escribe estado=2 en **sub[k-1][0]** (desfase -8: el bucle escribe en
  `cont - 8 + k*0x28`), es decir sub[0..n-2] y NO sub[n-1]; para k=0
  el byte cae en `cont-8` (fuera del sub 0 — quirk del original,
  reproducido tal cual).
- Caso 7 variante B (NUEVA, no estaba en el doc): x = ox +
  randSigned(20), y = oy + randSigned(10), dx = randSigned(1),
  dy = oy - 0x32, vel = getRandom(3)+1 (bloque 0x6832c..).
- Caso 7 variante A estado 1: dx = **randSigned(estado)** =
  randSigned(1) (0x685fa: `ldr r0,[sp,#4]` = estado antes de
  0x6bbd4) — el doc §36.34 decía randSigned(50): CORREGIDO. El drift-
  gate del mismo bloque también es getRandom(estado) (0x6865c →
  0x6876c `bl 0x6baf4` con r0 = estado).
- Cola 0x68928 (caso 14/17 velocidad): `vel = getRandom(5)+5`
  (0x6892c: movs r0,#5; bl getRandom; adds r0,#5) — el doc decía
  getRandom(3)+5: CORREGIDO.
- Casos 2/3: SIN paso de persecución inmediato extra tras el spawn
  (van directos a estado 3; la persecución ocurre en el siguiente
  tick).
- Caso 6 estado 3: decideRunByRandomRate(0x4b) elige vida
  **0xff/0x7d** por respawn; llegada → nuevo destino
  getRandom(SCRWIDTH)/getRandom(SCRHEIGHT) + vel.
- 0x68810 NO es función: fall-through del bloque anterior (sin push).
- Helpers: mathSqrt 0x6bbf2 (Newton punto fijo sobre n<<14, semilla
  0x8000, conv ±1, retorno >>7, n≤0 → -1), randSigned 0x6bbd4
  (getRandom(n)+1, signo por decideRunByRandomRate(0x32)),
  getRandom 0x6baf4, __divsi3 0x6e9b8, __aeabi_idivmod 0x6ea94,
  __gnu_thumb1_case_uqi 0x6e990 (jt de bytes para estados 0-3).

### Fase final Z-sort (0x68cd0-0x68d66) verificada

Dirty flag (0x79dc4) → burbuja DESCENDENTE por clave rec[0xc] sobre
la lista completa → recontado (clave ≥ 0) → burbuja ASCENDENTE sobre
el prefijo activo. Expiración de clave: kill byte rec[0x18] →
rec[0xc] = -1 + dirty flag (0x68c8a-0x68c9e).

### Port y golden

- `port/src/particle.c`: `particle_update_all` — dispatcher 18 casos
  + helpers (lst_get/lst_set, rnd/rsign/math_sqrt, def_img, sel_diag,
  chase_step, arrived, tick, drift_gate, wave_reset, arrival_tail,
  rain_arrival_tail, wave_chain, orbit) + Z-sort de dos pasadas.
  Campos nuevos inyectables en ParticlePool: cámara/disp/screen/
  game_counter, tablas diag/fan, hooks rng/rate (NULL = default).
  COMPILE_CLEAN `gcc -c -std=c99 -Wall -Wextra -pedantic`.
- `tests/particle_golden.c`: comandos upd/subd/objd/order/slot/count
  + inyección env/diagw/fanw/rngq/rateq/sp/spb/op/opb.
- `tests/particle_update_test.py`: espejo Python independiente
  (~600 ln, transliteración del ASM) + 10 casos: c2_spawn (mathSqrt),
  c9_ciclo (0→2→3→llegada→1→0), c13_oleada (wave reset -8),
  c5_orbita (rotación 1008/178 >>10), zsort (kill + doble burbuja),
  c7_drift (gate par/impar + randSigned(estado)), c6_respawn,
  c12_spawn, c17_fan (j%3), gates (tipo>0x11, estado desconocido).
  10/10 OK contra el driver C.

Nota: particle.c sigue FUERA del Makefile (wiring = territorio COORD;
el golden lo compila directo). U-F0.116 sigue NO implementado
(pendiente COORD [C06]).
## 36.82 B-M5.3 [M5] (2026-12-16, BRAVO, rev. 137) — PORT de drawParticleObject 0x68d74 (214 B): gate bGraphicOption + draw por sub con idivmod de animación; callers (wrappers de frame) resueltos

PORT de `drawParticleObject` (ELF @0x68d74, 214 B, Thumb) en
`port/src/particle.c` (`particle_draw_object`). Golden extendido con 4
casos de dibujo (total 14/14 OK contra el driver C).

### Trazado insn-a-insn (dump /tmp/bf2/part_draw.asm, 562 ln, 0x68d74-0x69230)

- **Gate 0x68d78-0x68d9e**: tipo = rec[4]; tipo 4 o 6 dibujan SIEMPRE;
  el resto solo si `(s8)*(GOT 0x79350 bGraphicOption) != 2` (con == 2
  → return 0x68e48). Confirma §15.3.
- **Bucle j** (contador sp+0x1c, r4 avanza +0x28 @0x68e3a) sobre
  rec[0x1c] subs: solo `(s8)sub[0] == 3` (0x68da0-ac).
- Por sub: img = sub[0x1c] (0x68dae); imgptr =
  m_cParticleEffectImage[img] vía GOT 0x79db4, skip si 0 (0x68db2-c2);
  entry = &m_anParticleImageData[img] vía GOT 0x79dd4, stride 0x10 =
  {w=+0, h=+4, mod=+8, flagα=+0xc byte} (0x68dc4-d8);
  __aeabi_idivmod(timer=sub[0x20], mod) 0x68dda (usa SOLO el resto);
  srcx = w * resto (0x68de2-6); p9 = flagα ? 7 : 0 (0x68dea-f0, r7
  comparado como byte);
  x = sub[4] - *(0x79468), y = sub[8] - *(0x7946c) (0x68df2-0x68e0a);
  GRP_SetAlpha(vida = sub[0x24]) bl 0x69230 (0x68e0c);
  GRP_DrawSubImageEX(x, y, w, h, imgptr, srcx, 0, 4, p9, entry)
  bl 0x69668 (0x68e34: r0-r3 + sp+0..0x14; entry se pasa como p10).
- Firma de 0x69668 ya verificada 1:1+golden (ASM-VERIFICACION.md,
  usada por minimap/objdraw/shop): GRP wrapper que delega en
  GL_DrawSubImageEX 0x6dd00 y resetea SetScale(0)/SetAlpha(0xff).
- Desviación documentada: mod == 0 no divide en el port (el binario
  dependería del fault del CPU); sin callers con mod = 0.

### Callers (wrappers de frame) resueltos

- **0x68e64 (frontal)**: loop 1 sobre la lista de EFECTOS
  *(0x79d90), count *(0x79d94), llama 0x6776c (§19.1
  contract_combate.md) a los rec con rec[4]!=0 && rec[0x24]>=0;
  loop 2 sobre la lista de PARTÍCULAS *(0x79dbc), count *(0x79dc0),
  llama drawParticleObject a los rec con byte rec[8] != 0
  (0x68ea8-ae).
- **0x68ed8 = drawBackAllEffect** (ya nombrada en
  contract_combate.md): drawBackScreenEffect 0x679ac primero; loop 1
  efectos *(0x79d90) con rec[4]==0 && rec[0x24]>=0 → 0x6776c; loop 2
  partículas *(0x79dbc)/count *(0x79dc0) con byte rec[8] == 0
  (0x68f20-6). Literales pc-relativos resueltos: 0x68ecc→0x79d90,
  0x68ed0→0x79dbc, 0x68ed4→0x79dc0, 0x68f44→0x79d90, 0x68f48→0x79dbc,
  0x68f4c→0x79dc0 (ancla ELF 0x79eb4). El byte rec[8] (clase) parte
  la capa frontal (≠0) y trasera (==0).

### Port y golden

- `port/src/particle.c`: `particle_draw_object(m, rec)` 1:1 (gate,
  bucle, skips, idivmod trunc, p9, cámara, SetAlpha + DrawSubImageEX
  vía hooks draw_hook/alpha_hook con firma de 0x69668 documentada en
  shop.h u101). `particle.h`: campos graphic_option / image_table /
  image_data / draw_hook / alpha_hook / draw_ud.
- `tests/particle_golden.c`: comandos gent/gimg/gopt/drw/dlog(+clr)
  con registro de llamadas GRP (AL vida antes de DL por sub).
- `tests/particle_update_test.py`: +4 casos: draw_gates (tipo 4/6 vs
  opt 2), draw_skips (estado≠3, slot NULL), draw_math (resto
  idivmod con timer negativo → trunc, p9 0/7, cámara), draw_subs
  (orden AL→DL, saltos mezclados). 14/14 OK.

U-F0.116 sigue NO implementado (pendiente COORD [C06]). M5 lleva 3
unidades (M5.1 vida, M5.2 update, M5.3 draw); queda caracterizado el
par de wrappers 0x68e64/0x68ed8 como siguiente candidato de carril.

## 36.83 B-M5.4 [M5] (2026-12-16, BRAVO, rev. 138) — PORT del sistema de imágenes de efectos 0x66b80-0x66ea8: makeEffect (cuota posterior), loader, precarga, set/get current, release con quirks de marcas, freeAll

PORT completo de la familia de imágenes de efectos (ELF @0x66b80-0x66ea8,
Thumb) en `port/src/effectimg.{h,c}` NUEVOS. Golden espejo independiente
`tests/effectimg_test.py` (10 casos, 10/10 OK contra el driver C
`tests/effectimg_golden.c`).

### Trazado insn-a-insn (dump fresco, ancla GOT ELF 0x79eb4)

- **init 0x66b80**: pool `*(0x79d8c)` = 32 recs ×0x2c B; rec[8] (s32 idx
  libre) = -1 ×32; list `*(0x79d90)` = 0; count `*(0x79d94)` = 0; byte
  `*(0x79d98)` = 0 (flag current).
- **makeEffect 0x66c64**: busca primer rec con rec[8] < 0 (32 intentos);
  sin hueco → -1. ALTA ANTES de la cuota (quirk, igual que particle
  0x67b50): escribe list[count] (con list de 33 slots en el port para
  reproducir el write fuera de rango del binario en count==0x20), count++,
  y DESPUÉS comprueba count > 0x20 → retorno -1 (el rec queda dado de
  alta igualmente). Campos rec: +0 tipo (s32), +4 capa (u8), +5 dir (u8),
  +0xc x, +0x10 y, +0x24 = -1, +0x28 a6. Luego loader.
- **loader 0x66be0**: lee 8 s32 de la tabla de ids del tipo
  `*(0x79d9c)` (stride 0x20); id < 0 CORTA el bucle; para cada id con
  handle libre en `m_cImageHandle` `*(0x79a3c)` (398 slots ×4 B) llama
  0x60280 (createImage) con fmt "res/img/effect/effect_%d.png"
  (@0x773ea).
- **precarga 0x66ce8**: recorre ids 0..397 creando los handles libres
  (idempotente).
- **set/get current 0x66d50/0x66d60**: slot s32 `*(0x79da0)`.
- **release 0x66d70** (por tipo del rec): si cur ≥ 0 y el tipo está en
  la fila cur de `*(0x79448)` (41 s16, stride 0x52) → NO libera (nada).
  Si no: copia los 8 ids del tipo a marcas locales y recorre la lista
  activa: rec con mismo idx → skip; rec con mismo tipo → RETURN (no
  libera); si no, para cada id del OTRO tipo que coincide con una marca
  marca[k] = -1 (quirk: marca por posición k del bucle exterior, no la
  posición j de la coincidencia), y el barrido j corta al primer
  marks[j] < 0. Al final destruye los handles de los slots no marcados
  (vía 0x6cc84) y `g_nFreeMemory` (0x79458) = 0.
- **freeAll 0x66e84**: destruye los 398 handles activos, fm = 0.

Literales resueltos (ancla 0x79eb4): pool 0x79d8c, list 0x79d90, count
0x79d94, byte 0x79d98, ids 0x79d9c, current 0x79da0, current_ids 0x79448,
handles 0x79a3c, fm 0x79458. createImage 0x60280; destroy 0x6cc84.

### Port y golden

- `port/src/effectimg.h`: struct EffectImgPool con hooks (create/destroy
  textura) y punteros a los slots globales; desviaciones documentadas en
  el header (canary del stack omitido, snprintf buffer 0x40 como el
  binario, guarda null en list[i], tablas NULL no deref).
- `port/src/effectimg.c`: effectimg_init/make/preload_all/set_current/
  get_current/release_tipo/free_all 1:1 con los quirks (alta antes de
  cuota, write en list[32] cuando count==0x20, corte por id<0, marcas
  por posición k, corte del barrido j por marks[j]<0).
- `tests/effectimg_golden.c`: driver stdin (init/ids/currow/setcur/
  getcur/fm/make/preload/rel/freeall/cnt/fmv/recd/hdz/dlog/dlogclr) con
  registro CI/DT de llamadas a createImage/destroy.
- `tests/effectimg_test.py`: espejo Python independiente (clase Pool
  transliterada) + 10 casos: init_make, loader_break, preload,
  rel_current, rel_same_tipo, rel_sharing, rel_negcut, quota (33 makes),
  freeall, current. 10/10 OK.

NOTA: effectimg.c NO está en el Makefile (wiring = territorio COORD, como
particle.c). U-F0.116 sigue NO implementado (pendiente COORD [C06]).

## 36.84 B-M5.5 [M5] (2026-12-16, BRAVO, rev. 139) — PORT del dispatcher de dibujo de effect objects fcn.0006776c (0x6776c-0x678e2); CORRECCIÓN a §19.1: re-llamado de dirección por byte IMPAR, no < 0

PORT completo de `fcn.0006776c` (ELF @0x6776c..0x678e2, Thumb) en
`port/src/effectobj.{h,c}` NUEVOS. Golden espejo independiente
`tests/effectobj_test.py` (10 casos, 10/10 OK contra el driver C
`tests/effectobj_golden.c`).

### Trazado insn-a-insn (dump fresco /tmp/bf2/effobj_draw.asm, 267 ln; pool de literales verificado byte a byte con elfread)

- **0x6776e-0x6779c**: dir = getMiniDirectionOld((s8)obj[5])
  (@0x60d20); si el BYTE obj[5] es impar (lsls r1,r3,#0x1f; bpl
  @0x67786-8a; bytes crudos 07 d9) se re-llama con la dir ajustada:
  (s8)obj[5] == 7 → 0; si no (u8)(obj[5]+1) sign-extend (0xff → 0).
  **CORRECCIÓN a §19.1 de contract_combate.md**: el doc decía "si
  [obj+5] < 0" — la condición real es bit0 (impar), no el signo.
- **0x677a0-0x677b4**: total = total_table[tipo] (slot 0x79d88, lit
  0xfffffed4 @0x678ec); (q, f) = __aeabi_idivmod 0x6ea94(frame=obj[0x24],
  total).
- **0x677b8-0x677d2**: action = anim_table[tipo*0x50 + dir*0x14 + f]
  (slot 0x79da4, lit 0xfffffef0 @0x678e8; el lsls #2 @0x677d0 convierte
  a bytes — 20 u32 por tipo = 4 dirs × 5 frames).
- **0x677d4-0x677f2**: as = &action_table[action*0x14 + tipo*0x1E0]
  (slot 0x79da8, lit 0xfffffef4 @0x678f0), records 0x14: +0 id ImageSet
  (→ base iset, slot 0x79dac, lit 0xfffffef8 @0x678f4), +4 flipType (→
  sp+0x1c, SetFlipType), +8 alpha, +0xc scale, +0x10 selector →
  (flag sp+8, flip sp+0x18): 0 → (1,0); 2 → (0,7); otro → (0,0). Son
  DOS valores separados: flip_type (SetFlipType) ≠ flip (DrawImageEX).
- **0x6780c-0x67840**: is = &iset[is_id*0xc + tipo*0x120] (bytes);
  obj[0x14] = obj[0xc] + is[+4] − *camx (0x79468, lit 0xfffff5b4
  @0x678f8); obj[0x18] = obj[0x10] + is[+8] − *camy (0x7946c, lit
  0xfffff5b8 @0x678fc).
- **0x6781c-0x6784e**: img id = is[+0] (sp+0x14); img =
  image_table[img_id] (slot 0x79a3c, lit 0xfffffb88 @0x67900); si 0 →
  return (0x678e0) SIN dibujar (posiciones ya escritas).
- **0x67850-0x678a0**: switch por tipo → draws especiales: 0x62 →
  drawRedRushBeam(img, dir) 0x67158; 0x8a → drawYellowFocusBeam(obj)
  0x67190; 0xb9 → drawLaserEffect(img, frame) 0x673dc; 0xba →
  drawBossSkillLaser(obj) 0x67568; 0xc5 → drawBossCanonBeam(obj)
  0x67628; 0xca → drawBossMardukBeam(obj) 0x676bc.
- **0x678a2-0x678dc (default)**: SetAlpha(((alpha*255)/10) ^ 0xff) —
  mul 32 bit con wrap (lsls #8 + subs) y división firmada __divsi3
  0x6e9b8; scale > 0xa → scale = 0xa − scale (QUIRK: negativa);
  SetScale 0x69240; SetFlipType 0x692a0(as[+4]); DrawImageEX 0x69736
  (img, obj[0x14], obj[0x18], 0, flip=sp+0x18, flag=sp+8).

Base GOT r6 = 0x67788 + lit 0x1272c @0x678e4 = **0x79eb4** (ancla
habitual). Los 6 draws especiales llegan al port como hooks (su PORT
1:1 es unidad aparte; trazados en §1.5-§1.11 de contract_combate.md).

### Port y golden

- `port/src/effectobj.h`: struct EffectObjDraw con las 5 tablas, cámara
  y hooks (mini_dir/set_alpha/set_scale/set_flip_type/draw_image_ex +
  6 specials); desviaciones documentadas (total==0 no divide — el
  binario moriría por div/0, misma postura que B-M5.3; frame<0 deja
  índice de anim negativo sin guarda, como el binario).
- `port/src/effectobj.c`: effectobj_draw 1:1 bloque a bloque con la
  insn citada. Bug detectado y corregido durante el golden: el índice
  de image_table es is[+0] (sp+0x14), no el id de ImageSet as[+0].
- `tests/effectobj_golden.c`: driver stdin (total/animbase/anim/action/
  iset/img/camx/camy/obj/draw/log/logclr/scr) con registro MD/SA/SS/SF/
  DX/SP/POS.
- `tests/effectobj_test.py`: espejo Python independiente (clase Mirror
  transliterada) + 10 casos: default_draw, dir_odd (impar/7/0xff/par),
  specials (los 6 tipos), img_zero (posiciones escritas sin draw),
  selector (0/2/otro + flip_type separado), scale_quirk, alpha_math
  (wrap 32 bit y negativos), frame_neg (idivmod trunc, entry negativo),
  camera, two_draws. 10/10 OK.

NOTA: effectobj.c NO está en el Makefile (wiring = territorio COORD).
U-F0.116 sigue NO implementado (pendiente COORD [C06]).

## 36.85 B-M5.6 [M5] (2026-12-16, BRAVO, rev. 140) — PORT 1:1 de 4 draws especiales de beams: drawRedRushBeam 0x67158, drawYellowFocusBeam 0x67190, drawBossCanonBeam 0x67628, drawBossMardukBeam 0x676bc; CORRECCIÓN a §1.11: Marduk NO lee tabla de tipos

PORT completo de los 4 beams con estela en `port/src/effectobj.c`
(funciones públicas `effectobj_draw_*` llamadas por el dispatcher del
0x6776c; los hooks de esos 4 tipos se retiran). Golden extendido a 14
casos, 14/14 OK.

### Trazado insn-a-insn (dumps frescos /tmp/bf2/beam_red_focus.asm y beam_canon_marduk.asm; literales crudos verificados con elfread)

- **drawRedRushBeam 0x67158-0x67186** (0x2e B): args (img=r0, dir=r1
  desde el dispatcher 0x6786e-72). `tst r1,#1` @0x6716a → dir impar →
  GRP_SetFlipType(3) 0x692a0. GRP_DrawImageEX 0x69736(img, *(0x79210),
  *(0x79214), 4, sp[0]=7, sp[4]=1) — lits 0x120ac/0x120ae @0x67188/8c
  + pc → 0x79210/0x79214 (dims de pantalla). NOTA: §1.5 decía
  "(obj, flags)": desde el dispatcher los args son (img, dir).
- **drawYellowFocusBeam 0x67190-0x67252**: (obj, img — img pasa en r1
  desde el dispatcher, str a sp+0x24 @0x67196). Tabla de tipos
  *(0x79490) (lit 0x122f0 @0x67254): t0/t1 = (s8)[idx*2], [(idx*2)+1]
  con idx = (s8)obj[5] (ldrsb). x = obj[0xc] + 0x3c*t0 − **(0x79468)
  (lit 0x122b4 @0x67258); y = obj[0x10] + 0x3c*t1 − **(0x7946c) (lit
  0x122a0 @0x6725c). Switch obj[0x24] vía case_uqi 0x6e990 (@0x671d4):
  0 → y+=0xf, a=0xff, c4=0x60, c7=0x52; 1 → y+=6, 0xff, 6, 0x12;
  2 → y+=0x25, 0xff, 0x5a, 0xca; 3 → y+=0x25, 0x7d, 0x5a, 0xca;
  default (bhi @0x671d2) → 0,0,0. Cola común (0x67206-0x67252):
  SetAlpha(a) 0x69230; lim = y − c4; GRP_DrawImage 0x6964a(img, x, y,
  7, sp[0]=1) @0x6721a; bucle (0x67226-0x6724e): SetAlpha(a) +
  GRP_DrawSubImage 0x69618(x, y_desc, c7, 1, sp[0]=img, sp[4]=0,
  sp[8]=0, sp[0xc]=1, sp[0x10]=1) — el `subs r5,#1` @0x6724a ocurre
  ANTES del cuerpo, y va de lim−1 a 0.
- **drawBossCanonBeam 0x67628-0x676b2**: (obj, img en r1 → sp+0x1c).
  SIN tabla de tipos: x = obj[0xc] − **(0x79468) (lit 0x11e34
  @0x676b4); y = obj[0x10] − **(0x7946c) (lit 0x11e28 @0x676b8).
  Switch cadena cmp explícita (@0x6764a-0x67654): 0 → y+=0xf, c4=0x60,
  c7=0x52; 1,2 → y+=6, 6, 0x12; resto → 0,0. SetAlpha SIEMPRE 0xff
  (0x6766a y 0x67688). Misma cola común (DI 0x6964a @0x6767e, bucle DS
  0x69618 @0x676a4).
- **drawBossMardukBeam 0x676bc-0x67760**: (obj, img en r1 → sp+0x24).
  Mismo switch/constantes de YellowFocus (case_uqi @0x676e2). **CORREC-
  CIÓN a §1.11 de contract_combate.md**: NO lee tabla de tipos ninguna
  — x/y relativos DIRECTOS (x = obj[0xc] − **(0x79468), lit 0x11da0
  @0x67764; y = obj[0x10] − **(0x7946c), lit 0x11d92 @0x67768), igual
  que Canon; el redactado anterior ("la tabla de tipos NO es 0x79490:
  usa lits...") daba a entender que sí leía una tabla distinta. Doc
  corregido.

### Golden

- `tests/effectobj_golden.c`: + comandos scrw/scrh/ftab y hooks DI
  (GRP_DrawImage) / DS (GRP_DrawSubImage).
- `tests/effectobj_test.py`: mirror con beam_tail/beam_focus_consts +
  4 casos nuevos: red_rush (dir par/impar), yellow_focus (frames 0..3 +
  default con estela), canon (frames 0..3, alpha 0xff), marduk (cambiar
  ftab no altera la salida → prueba de que no lee tabla). 14/14 OK.
  (Los y de los casos se acotan para no desbordar el registro de 512
  entradas del driver.)

Quedan como hooks para B-M5.7: drawLaserEffect 0x673dc y
drawBossSkillLaser 0x67568 (ambos componen drawLaser 0x67260, el más
complejo: Bresenham + rand). Suite 153/153, make 0 warnings. wiring =
COORD. U-F0.116 NO implementado.

## 36.86 B-M5.7 [M5] (2026-12-16, BRAVO, rev. 141) — PORT 1:1 de drawLaser 0x67260 (rayo Bresenham por división + decideRunByRandomRate); CORRECCIÓN a §1.7 de contract_combate.md (dx/dy, flag, firma y args de DrawLine)

Dump: /tmp/bf2/drawlaser.asm (0x67260-0x673da, 176 insn). Sin pool de
literales: todo por registro/pila (sp+0x48 = y2, sp+0x4c = color_line,
sp+0x50 = color_seg).

### Firma (CORRECCIÓN a §1.7)

`drawLaser(img r0, x1 r1, y1 r2, x2 r3, y2 sp+0x48, color_line
sp+0x4c, color_seg sp+0x50)`. El §1.7 anterior decía
(x1,y1,x2,y2,arg5,arg6,arg7) con r0=x1 — errata: r0 se guarda en
sp+0x28 y se usa como handle de imagen en TODOS los draws (r2 de
0x69618/0x69668 y sp[0]); las parejas de coordenadas son (r1,r3) en el
eje x y (r2,sp+0x48) en el eje y, y el cierre DrawLine 0x69368 recibe
(r6, r7, sp+0x2c, sp+0x48) = (x1, y1, x2, y2), no "(y1,x2,y2,arg5)".

### Cuerpo

- adx = |x1−x2| (r5, abs por asr/eor @0x67262-0x6726c); ady = |y1−y2|
  (r4, @0x67274-0x6727a). **flag** (@0x6727c-0x67284): idioma
  `s = dys>>31; t = (s − dys)>>31; flag = 1|t` → flag = −1 si
  y1 > y2, +1 si no (el §1.7 decía "(x2−arg5)|1": errata).
- `GRP_SetColor(color_seg)` bl 0x69228 @0x6728c.
- Si adx > ady (cmp/ble @0x67292-94; el §1.7 tenía dx/dy
  intercambiados): itera adx veces, x = x1+i (paso 1),
  y = y1 + flag*(acc/adx) con acc += ady por iteración (__divsi3
  0x6e9b8 @0x672ae/0x672f8 — Bresenham por división, cociente del
  acumulador). Si no: itera ady veces, y = y1 + flag*i,
  x = x1 + acc/ady con acc += adx — el cociente del cuerpo i es el
  acumulador REZAGADO una iteración (r0 se carga en la fase de
  update, 0x6736e/0x673aa), i.e. i*adx/ady con wrap 32 bit; la entrada
  al bucle es por la cola (b 0x673b6/0x6737a: cmp i,ady ANTES del
  cuerpo), así que con ady==0 no itera ni divide.
- **QUIRK +x**: el eje x SOLO avanza desde x1 (adds r0,r6,r0 con
  cociente ≥ 0 y x = x1+i): con x2 < x1 el binario dibuja hacia la
  derecha alejándose de x2. Los callers pasan x1 ≤ x2.
- Grosor: `decideRunByRandomRate(100)` (r0=0x64 @0x67290, bl 0x6bb80
  @0x67296 rama adx>ady / @0x67330 rama contrario; SI consume
  rand_less(10000)). Con rate=100 devuelve SIEMPRE 1 (100%100==0 →
  rand % (100/100) == 0, @0x6bba4-0x6bbb8), así que el trazo GRUESO
  (GRP_DrawSubImageEX 0x69668) es el camino vivo y el FINO
  (GRP_DrawSubImage 0x69618) es CÓDIGO MUERTO para este caller;
  ambos portados 1:1 (otros rates los activarían). Constantes crudas:
  - gruesa rama adx>ady: EX(x, y, 1, 0x10, img, 0, 1, 3, 7, 1)
    (@0x672b2-0x672d4)
  - fina rama adx>ady: DS(x, y, 1, 0xc, img, 1, 2, 4, 1)
    (@0x672fc-0x6731a)
  - gruesa rama contraria: EX(x, y, 0x10, 1, img, 0, 0, 4, 7, 1)
    (@0x6734a-0x67366)
  - fina rama contraria: DS(x, y, 0xc, 1, img, 1, 1, 4, 1)
    (@0x6738c-0x673a2)
  (w/h simétricos 1×0x10 / 0x10×1 según orientación; el §1.7 tenía
  las variantes A/B intercambiadas en la rama 2.)
- Cierre @0x673c0-0x673d6: `GRP_SetAlpha(100)` (r0=0x64, bl 0x69230),
  `GRP_SetColor(color_line)` (bl 0x69228), `GRP_DrawLine(x1, y1, x2,
  y2)` (bl 0x69368).

### Port y golden

- `port/src/effectobj.c`: `effectobj_draw_laser(d, img, x1, y1, x2,
  y2, color_line, color_seg)` con acumuladores u32-wrap y división C
  (trunc = __divsi3). Hooks nuevos en `EffectObjDraw`: decide_rate
  (0x6bb80), set_color (0x69228), draw_line (0x69368),
  draw_sub_image_ex (0x69668, 10 args: x,y,w,h,img,sp4,sp8,spC,sp10,
  sp14).
- `tests/effectobj_golden.c`: hooks DR/SC/DL/DX2 + comandos
  `drval <n>` y `laser <img> <x1> <y1> <x2> <y2> <color_line>
  <color_seg>`.
- `tests/effectobj_test.py`: mirror de drawLaser + 6 casos nuevos
  (diag gruesa, empinada, fina con drval 0, ejes horizontal/vertical,
  degenerado 0x0 + flag por sentido, quirk +x con x2<x1). 20/20 OK.
  Verificación manual contra el dump: SC=color_seg, DR 100,
  Bresenham trunc (p.ej. (5,0)→(15,60): x_i = 5 + i*10/60, última
  (14,59)), cierre SA 100/SC color_line/DL. Suite 153/153, make all
  0 warnings (wiring = COORD).

drawLaserEffect 0x673dc y drawBossSkillLaser 0x67568 siguen como
hooks del dispatcher (componen drawLaser; siguiente unidad).

## 36.87 B-M5.8 [M5] (2026-12-16, BRAVO, rev. 142) — PORT 1:1 de drawLaserEffect 0x673dc y drawBossSkillLaser 0x67568 (los dos últimos hooks del dispatcher de effect objects); CORRECCIONES a §1.8/§1.9 de contract_combate.md

Dumps: /tmp/bf2/lasereffect.asm (0x673dc-0x67554, 182 ln) y
/tmp/bf2/bossskilllaser.asm (0x67568-0x67616, 93 ln). Pool de
drawLaserEffect: ancla 0x79eb4 (lit 0x12acc @0x67558 + pc 0x673e8);
slots Y/X *(0x79200) (lit 0xfffff34c = −0xcb4 @0x6755c) y *(0x791f8)
(lit 0xfffff344 = −0xcbc @0x67564), leídos con DOBLE deref
(V = *( *(0x79200) ), W = *( *(0x791f8) )). Literales verificados byte
a byte con elfread.

### drawLaserEffect (CORRECCIÓN §1.8)

- Firma real (img, frame): el dispatcher (0x67880-84) llama con
  r0=img y r1=[sp+0x10] = frame crudo obj[0x24] (no el mod total).
- Switch: cmp #3 + bhi SIN SIGNO 0x674e6 (default); 0..3 por
  case_uqi 0x6e990 con tabla s8 @0x673fc = 02 15 40 40 → caso 0 →
  0x67400, caso 1 → 0x67426, casos 2 Y 3 → 0x6747c (handler
  COMPARTIDO; el doc anterior daba el caso 3 en 0x674e6, que es el
  default). Frame negativo (u32 > 3) cae al default.
- Rayos (drawLaser 0x67260; color_line = r5 = lit 0xffffff @0x67560
  SIEMPRE; color_seg = r7 = 0xff<<16 = 0xff0000 en casos 0-3,
  0xffffff en default):
  - caso 0 (2): (0,0x3c,0x32,0) y (0,0x1e,0x69,V).
  - caso 1 (4): + (0,0x10e,W,0xdc) y (0x5a,V,0xa0,0).
  - casos 2/3 (5): + (0,0x6e,W,0x122) (vía 0x67548: r1=0/r2=0x6e).
  - default >3 (5, BLANCO): mismos 5 con sp[8]=0xffffff.
  El §1.8 anterior decía caso 1 = 3 rayos y caso 2 = 4: errata de
  conteo (cada "b 0x6754e" final ES una llamada drawLaser más).

### drawBossSkillLaser (CORRECCIÓN §1.9)

- Firma (obj r0, img r1): el dispatcher @0x6788a-8c NO inicializa r1
  en el bloque del caso — pasa el r1 VIVO del check img==0
  (ldr r1,[r3,r6] @0x6784a), i.e. el handle del pool. Trazado
  completo del dispatcher entre 0x67840 y 0x6788a para confirmarlo.
- A = **(0x79468) (lit 0x11ef2 @0x67618 + pc 0x67576), B = **(0x7946c)
  (lit 0x11ede @0x6761c + pc 0x6758e) — las cámaras; el struct ya
  guarda el puntero del slot, *camera_x/y = A/B.
- Colores: color_line = lit 0xffffff @0x67620, color_seg = lit
  0xffff @0x67624 (ambas llamadas).
- Si obj[+0x1c] > obj[+0xc]: (obj0c−A, obj10−B, obj1c−A−0xa,
  obj20−B−0x7d) y (…, obj1c−A+0xa, …) — los ±0xa sobre el par x y el
  −0x7d COMÚN en y (el §1.9 decía "±0xa/±0x7d": errata). Si no,
  simétrico: (obj1c−A−0xa, obj20−B−0x7d, obj0c−A, obj10−B) y (…+0xa…).

### Port y golden

- `port/src/effectobj.{h,c}`: effectobj_draw_laser_effect(d, img,
  frame) y effectobj_draw_boss_skill_laser(d, obj, img); el
  dispatcher las llama directo (casos 0xb9/0xba ya sin hook —
  los 6 draws especiales del dispatcher 0x6776c están TODOS
  portados 1:1). Hooks nuevos: laser_y_slot (*(0x79200)) y
  laser_x_slot (*(0x791f8)), doble deref. drawBossSkillLaser reusa
  camera_x/camera_y (ya existentes).
- `tests/effectobj_golden.c`: quitados los hooks SP L/S; comandos
  le/bsl/lvals/objf.
- `tests/effectobj_test.py`: mirror con draw_laser_effect/
  draw_boss_skill_laser; casos le_frames01, le_frames23_def (2 y 3
  comparten handler; default blanco; frame −1 cae al default), bsl
  (vertical/horizontal) y bsl_dispatch (0xba completo por el
  dispatcher con img del pool). 24/24 OK. Verificación manual: bsl
  (cam 5,7; objf 110 200) → DL −5 −7 95 68 / −5 −7 115 68; le frame 0
  → DL 0 60 50 0 + DL 0 30 105 40 con 165 segmentos DX2. Suite
  153/153, make all 0 warnings (wiring = COORD). U-F0.116 NO
  implementado.

## 36.88 B-M5.9 [M5] (2026-12-16, BRAVO, rev. 143) — PORT 1:1 de los wrappers de capa drawFrontAllEffect 0x68e64 y drawBackAllEffect 0x68ed8

Trazado insn-a-insn con dump fresco (tools/fase0_dis.py 0x68e64..0x68f50;
vaddr==file offset). Cierra la partición de capas de §6.1 (ya trazada) con
el port. Slots resueltos con literales pc-rel (ancla = insn `add rx, pc`):

- drawFrontAllEffect 0x68e64 (0x74 B): count efectos *(0x79d94) (lit
  @0x68ec8=0x10f26 + ancla 0x68e6e), list *(0x79d90) (@0x68ecc=0x10f18 +
  0x68e78); partículas count *(0x79dc0) (@0x68ed4=0x10f02 + 0x68ebe),
  list *(0x79dbc) (@0x68ed0=0x10f1a + 0x68ea2).
- drawBackAllEffect 0x68ed8 (0x78 B): mismos 4 slots (lits @0x68f40/
  0x68f44/0x68f4c/0x68f48 → 0x79d94/0x79d90/0x79dc0/0x79dbc) + bl
  drawBackScreenEffect 0x679ac PRIMERO (@0x68edc).
- Gates 1:1: efectos byte rec[4] (front !=0: bne-capable beq @0x68e82/
  invertido bne @0x68efa) + s32 rec[0x24] >= 0 (blt @0x68e88/@0x68f00);
  partículas byte rec[8] (front !=0 @0x68eaa; back ==0 @0x68f22). Draws:
  bl 0x6776c @0x68e8a/@0x68f02; bl 0x68d74 @0x68eae/@0x68f26.
- QUIRK de flujo (reproducido en el port): NULL en la lista de efectos
  CORTA el loop 1 (beq 0x68eb6/0x68f2e → `adds r5,r0,#0` con r0=0 — el
  compilador funde el preámbulo del loop 2 con el caso NULL — y cae al
  header 0x68eb8/0x68f30); NULL en la lista de partículas TERMINA la
  función entera (beq 0x68ec4/0x68f3c → pop directo).
- Port en effectobj.c: effectobj_draw_front_all / effectobj_draw_back_all
  (pools como arrays de punteros + ptr a contador, equivalente de los
  slots GOT; draws de partícula/pantalla como hooks
  EffectObjParticleDrawFn/EffectObjScreenDrawFn → particle_draw_object
  B-M5.3 / screenfx_draw_back u83). Sin dependencias nuevas
  (effectobj.c sigue compilando solo).
- Golden extendido: driver +wdummies/fxset/ptset/fxcnt/ptcnt/frall/bkall
  (stubs PT/SB), espejo +modelo de capas; 3 casos nuevos (front_all_gates,
  back_all_gates, front_all_null_break) → 27/27 OK. Suite 153/153, make
  all 0 warnings (wiring = COORD). U-F0.116 NO implementado.

## 36.89 A-V1 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.9 (no modifica el trazado de BRAVO)

Verificación cruzada insn-a-insn de §36.88 con dump fresco (capstone,
mismo ELF; el que NO escribió verifica). Resultado: CONFORME, sin
divergencias.

- drawFrontAllEffect 0x68e64: count *(0x79d94) (lit @0x68ec8=0x10f26,
  add @0x68e6a) ✓; list *(0x79d90) (lit @0x68ecc=0x10f18, add @0x68e74)
  ✓; gates ldrb [r0,#4] beq @0x68e7e-82 + ldr [r0,#0x24] blt
  @0x68e84-88 + bl 0x6776c @0x68e8a ✓; NULL efectos beq 0x68eb6
  @0x68e7c con adds r5,r0,#0 @0x68eb6 (loop 1 cortado, quirk) ✓;
  partículas: list *(0x79dbc) (lit @0x68ed0, add @0x68e9e), NULL beq
  0x68ec4 @0x68ea6 (pop directo) ✓, byte rec[8] beq @0x68ea8-ac, bl
  0x68d74 @0x68eae ✓, count *(0x79dc0) (lit @0x68ed4, add @0x68eba) ✓;
  tamaño 0x74 B (pop @0x68ec4) ✓.
- drawBackAllEffect 0x68ed8: bl 0x679ac PRIMERO @0x68edc ✓; mismos 4
  slots (lits @0x68f40/44/4c/48) ✓; gates invertidos: bne @0x68efa
  (rec[4]==0 dibuja), blt @0x68f00, bl 0x6776c @0x68f02; rec[8] bne
  @0x68f20-24 (==0 dibuja), bl 0x68d74 @0x68f26 ✓; quirks NULL: beq
  0x68f2e @0x68ef4 + adds r5,r0,#0 @0x68f2e (corta loop 1) y beq
  0x68f3c @0x68f1e (pop) ✓; tamaño 0x78 B con pool hasta 0x68f50 ✓.
- Nota cosmética sin impacto: las "anclas" de §36.88 (0x68e6e/0x68e78/
  0x68ebe/0x68ea2) usan la convención pc=insn+4; los `add rx, pc` reales
  están en 0x68e6a/0x68e74/0x68eba/0x68e9e. Direcciones efectivas
  idénticas (0x79d94/0x79d90/0x79dc0/0x79dbc). El trazado de BRAVO es
  correcto tal cual.
- Port verificado presente: effectobj.c effectobj_draw_front_all
  (:513) / effectobj_draw_back_all (:548), sin cambios sugeridos.

## 36.90 A-V2 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.5 (dispatcher 0x6776c; no modifica el trazado de BRAVO)

Verificación cruzada insn-a-insn de §36.84 con dump fresco (capstone).
Resultado: CONFORME, sin divergencias.

- Dir impar: ldrsb [r4,#5] + bl 0x60d20 @0x67776-78; ldrb + lsls
  r1,r3,#0x1f @0x67786 + bpl @0x67788; ==7 → 0 @0x6778c-90; sino
  (u8)(obj[5]+1) @0x67792-96; re-call 0x60d20 @0x6779c ✓ (corrección
  §19.1 confirmada: bit0, no signo).
- Tablas: total 0x79d88 (lit @0x678ec, idivmod 0x6ea94 frame=obj[0x24]
  @0x677b4) ✓; anim 0x79da4 (tipo*0x50 + dir*0x14 + f, lsls #2
  @0x677d0) ✓; action 0x79da8 (action*0x14 + tipo*0x1E0 via lsls
  #4−r5+... lsls #5 @0x677d8-de) ✓; records 0x14: +0 ImageSet, +4
  flipType→sp+0x1c, +8 alpha, +0xc scale, +0x10 selector (0→(1,0),
  2→(0,7), otro→(0,0)) ✓.
- is = iset[is_id*0xc + tipo*0x120] (slot 0x79dac, lsls #5 @0x67818) ✓;
  obj[0x14]/[0x18] = obj[0xc]/[0x10] + is[+4]/[+8] − *camx/*camy
  (0x79468/0x7946c, lits @0x678f8/fc) ✓; img id = is[+0] → sp+0x14,
  image_table 0x79a3c (lit @0x67900), img==0 → return @0x6784e sin
  draw ✓.
- Specials: 0x62→0x67158(img,dir), 0x8a→0x67190(obj), 0xb9→0x673dc
  (img,frame), 0xba→0x67568(obj), 0xc5→0x67628(obj), 0xca→0x676bc(obj)
  — todos @0x6786e-0x6789c con args exactos ✓.
- Default: alpha*255 = (lsls #8)−alpha @0x678a2-a4, divsi3 /0xa,
  eor 0xff, SetAlpha 0x69230 ✓; scale>0xa → 0xa−scale @0x678b4-ba
  (quirk negativa) ✓; SetScale 0x69240, SetFlipType 0x692a0(as[+4]),
  DrawImageEX 0x69736(img, obj[0x14], obj[0x18], 0, [sp]=flip,
  [sp+4]=flag) @0x678c8-dc ✓. GOT base 0x79eb4 (lit 0x1272c @0x678e4,
  add @0x67784) ✓.

## 36.91 A-V3 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.7 (drawLaser 0x67260; no modifica el trazado de BRAVO)

Verificación cruzada insn-a-insn de §36.86 con dump fresco (capstone).
Resultado: CONFORME, sin divergencias.

- Firma: r0=img→sp+0x28 @0x67272, x2=r3→sp+0x2c @0x67270, y2=[sp+0x48]
  @0x6726e, color_seg=[sp+0x50] @0x67286, color_line=[sp+0x4c]
  @0x673c6 ✓. adx=|x1−x2| (asr/eor @0x67266-6c), ady=|y1−y2|
  @0x67274-7a ✓. flag=1|((s−dys)>>31) @0x6727c-84 ✓ (−1 si y1>y2).
- SetColor(color_seg) 0x69228 @0x6728c; rate=0x64 → 0x6bb80 @0x67296/
  0x67330 ✓. Rama adx>ady (cmp/ble @0x67292-94): gruesa 0x69668 con
  (x=x1+i, y=y1+flag*(acc/adx), 1, 0x10, img, 0,1,3,7,1) @0x672b2-d4 ✓;
  fina 0x69618 (1, 0xc, img, 1,2,4,1) @0x672fc-1a ✓; acc+=ady cada
  iter @0x672da-e2 ✓. Rama contraria: gruesa EX (0x10, 1, img, 0,0,4,
  7,1) @0x6734a-66 ✓; fina DS (0xc, 1, img, 1,1,4,1) @0x6738c-a2 ✓.
- Acumulador rezagado confirmado: r0 se recarga de [sp+0x20] en la
  fase de update @0x6736e/0x673aa y el header suma adx @0x6737c/0x673b8
  → el cociente dibujado en la iteración i es (i*adx)/ady exacto;
  entrada por la cola (b 0x67342/0x6737a → cmp i,ady antes del cuerpo)
  ✓ — con ady==0 no itera ni divide ✓. Quirk +x: x = x1 + cociente
  (adds r0,r6,r0 @0x67358/0x67390) ✓.
- Cierre @0x673c0-d6: SetAlpha(0x64) 0x69230, SetColor(color_line)
  0x69228, DrawLine(x1, y1, x2, y2) 0x69368 ✓ (corrección §1.7
  confirmada).

## 36.92 A-V4 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.6 (4 beams; no modifica el trazado de BRAVO)

Verificación cruzada insn-a-insn de §36.85 con dump fresco (capstone).
Resultado: CONFORME, sin divergencias.

- drawRedRushBeam 0x67158 (0x2e B): tst r1,#1 @0x6716a → SetFlipType(3)
  0x692a0 @0x6716e-70; DrawImageEX 0x69736(img, *(0x79210), *(0x79214),
  4, [sp]=7, [sp+4]=1) @0x67174-82 con lits 0x120ac/0x120ae
  @0x67188/8c → 0x79210/0x79214 ✓.
- drawYellowFocusBeam 0x67190: img→sp+0x24 @0x67196; tabla *(0x79490)
  (lit 0x122f0 @0x67254), idx=(s8)obj[5] (ldrsb @0x6719a), t0/t1 =
  (s8)[idx*2]/[+1] ✓; x = obj[0xc]+0x3c*t0−**(0x79468) (lit 0x122b4
  @0x67258) ✓; y = obj[0x10]+0x3c*t1−**(0x7946c) (lit 0x122a0
  @0x6725c) ✓; switch obj[0x24] (cmp #3/bhi @0x671d0-d2, case_uqi
  0x6e990 @0x671d4): 0→(0xf,0xff,0x60,0x52), 1→(6,0xff,6,0x12),
  2→(0x25,0xff,0x5a,0xca), 3→(0x25,0x7d,0x5a,0xca), default→(0,0,0)
  — constantes todas ✓; cola: SetAlpha 0x69230, lim=y−c4, DI 0x6964a
  (7, [sp]=1) @0x67212-1a, bucle DS 0x69618(c7,1,img,0,0,1,1)
  @0x6722c-42 con subs r5,#1 antes del cuerpo @0x6724a ✓.
- drawBossCanonBeam 0x67628: sin tabla; x/y con lits 0x11e34/0x11e28
  @0x676b4/b8 → 0x79468/0x7946c ✓; switch cadena cmp @0x6764a-54:
  0→(0xf,0x60,0x52), 1/2→(6,6,0x12), resto→0 ✓; SetAlpha 0xff
  SIEMPRE (0x6766a y 0x67688) ✓; DI/bucle idem ✓.
- drawBossMardukBeam 0x676bc (0xa4 B): sin tabla (CORRECCIÓN §1.11
  confirmada); x/y con lits 0x11da0/0x11d92 @0x67764/68 →
  0x79468/0x7946c ✓; case_uqi 0x6e990 @0x676e2 con las mismas
  constantes de YellowFocus ✓; loop tail-entry subs @0x67758 ✓.

## 36.93 A-V5 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.8 (no modifica el trazado de BRAVO)

Verificación cruzada insn-a-insn de §36.87 con dump fresco (capstone).
Resultado: CONFORME, sin divergencias.

- drawLaserEffect 0x673dc: firma (img=r0→r6, frame=r1) ✓; cmp #3/bhi
  SIN SIGNO @0x673ee-f0 (default) ✓; color_line = lit 0xffffff
  @0x67560 SIEMPRE ✓; color_seg = 0xff<<16 @0x673f2-f6 (casos 0-3) /
  r5 en default @0x674f2 ✓; tabla s8 @0x673fc = 02 15 40 40 (raw
  verificado; 0x40==0x40 → casos 2 y 3 comparten handler) ✓; caso 0:
  (0,0x3c,0x32,0) @0x67400-10 + (0,0x1e,0x69,V) con V = *( *(0x79200) )
  (r4=[r2+0xfffff34c], [sp]=[r4] @0x673ec/0x67414) ✓; 5º rayo común
  via 0x67548 (r1=0, r2=0x6e, bl 0x67260 @0x6754e) ✓; default: mismos
  rayos con color blanco ✓.
- drawBossSkillLaser 0x67568: (obj r0, img r1→r6) ✓; A = **(0x79468)
  (lit 0x11ef2 @0x67618, add ip,pc @0x67572) ✓; B = **(0x7946c) (lit
  0x11ede @0x6761c) ✓; color_line = 0xffffff @0x67620, color_seg =
  0xffff @0x67624 ✓; rama obj[0x1c] > obj[0xc] @0x67594-6: (obj0c−A,
  obj10−B, obj1c−A−0xa, obj20−B−0x7d) y (obj0c−A+0xa, obj20−B−0x7d,
  obj1c−A, obj10−B) — ±0xa solo en x, −0x7d común en y (adds #0xa
  @0x67606, subs #0xa @0x675b2, subs #0x7d @0x675ac) ✓ (corrección
  §1.9 confirmada).
- Con A-V1..A-V4, el bloque M5 completo de BRAVO (B-M5.5..M5.9) queda
  verificado por par no-autor: 5/5 CONFORME, cero divergencias.

## 36.94 A-V6 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.3 (drawParticleObject 0x68d74; no modifica el trazado de BRAVO)

Verificación cruzada insn-a-insn de §36.82 con dump fresco (capstone).
Resultado: CONFORME, sin divergencias.

- Gate @0x68d78-9e: tipo=rec[4]; 4/6 dibujan siempre; resto gate
  bGraphicOption *(GOT 0xfffff49c @0x68e50 → 0x79350), ==2 → return
  0x68e48 ✓. Bucle: r4 = &sub_k (base sub = rec+0x20+k*0x28, r4+=0x28
  @0x68e3a), check (s8)sub[0]==3 @0x68da0-ac ✓ (rec+0x20+k*0x28).
- Por sub: img=sub[0x1c] ([r4,#0x3c]) ✓; imgptr GOT 0xffffff00
  @0x68e54 → 0x79db4, skip si 0 ✓; entry GOT 0xffffff20 @0x68e58 →
  0x79dd4, stride 0x10 {w,h,mod,flagα=+0xc ldrb} ✓; idivmod
  (timer=sub[0x20]=[r4,#0x40], mod) @0x68dda solo resto ✓; srcx =
  w*resto @0x68de4 ✓; p9 = flagα?7:0 @0x68dea-f0 ✓; x/y con cámara
  0x79468/0x7946c (lits @0x68e5c/60) ✓; SetAlpha(vida=sub[0x24])
  0x69230 @0x68e0c ✓; DrawSubImageEX 0x69668 @0x68e34 con
  (x, y, w, h, imgptr, srcx, 0, 4, p9, entry) ✓ — 10 args exactos.
- Nota cosmética: tamaño real 216 B (0x68d74..0x68e4c, pop @0x68e4a);
  el doc dice 214 B. Sin impacto.

## 36.95 A-V7 (2026-12-16, ALFA) — CROSS-CHECK de B-M5.2: DIVERGENCIA (2 defectos; carril BRAVO, no se toca su código)

Cross-check de §36.81 con dump fresco (capstone + lectura de segmentos
PT_LOAD por vaddr). Resultado: **DIVERGENCIA** — dos defectos que
requieren corrección de BRAVO en su lane.

### Defecto 1: tablas .data leídas con file offset en vez de vaddr

El segmento LOAD de datos tiene vaddr=0x790c4 / off=0x780c4 → delta
0x1000. Las direcciones 0x7EEC0/0x7EEA8 de §36.81 son VADDRs (los
slots GOT apuntan a vaddrs): GOT 0x79dcc = 0x7eec0 (verificado). Los
valores "leídos del ELF" de §36.81 (8×0 y [0,0,0,6,7,8]) coinciden con
el FILE OFFSET 0x7EEC0/0x7EEA8 bruto, i.e. se leyeron file offsets y
los valores corresponden a OTROS arrays (vaddr 0x7FEC0 = 8×0 y vaddr
0x7FEA8 = [0,0,0,6,7,8]).

Valores REALES (vaddr, que es lo que indexa el código):
- m_anDiagonalDirection @vaddr 0x7EEC0 (GOT 0x79dcc):
  [1, 1, 1, -1, -1, 1, -1, -1] (s32×8).
- m_anFanShapeDirection @vaddr 0x7EEA8:
  [-1, -1, 0, -1, 1, -1] (s32×6).

IMPACTO EN EL PORT: port/src/particle.c:201-209
(particle_diagonal_direction_default = 8×0 y
particle_fan_shape_direction_default = [0,0,0,6,7,8]) tiene los
valores equivocados como equivalentes del .data del binario. Los
golden heredan el error (validan port contra mirror, no contra
binario). Corrección pendiente de BRAVO (lane M5); wiring COORD.

### Defecto 2: jt del dispatcher documentada como u32, es u16 vía case_uhi

El dispatch de tipos @0x67d50-58 (cmp r0,#0x11; bls → bl 0x6e9a4 =
__gnu_thumb1_case_uhi) usa tabla de 18 ENTRADAS U16 en 0x67d5c (lr del
helper = 0x67d5c; target = 0x67d5c + 2*entry). No es una tabla u32.
Tabla real (u16 → target):
[0]=0x12→0x67d80, [1]=0x1a→0x67d90, [2]=0x55→0x67e06, [3]=0xe1→0x67f1e,
[4]=0x162→0x68020, [5]=0x1ac→0x680b4, [6]=0x214→0x68184,
[7]=0x290→0x6827c, [8]=0x2e8→0x6832c, [9]=0x32f→0x683ba,
[10]=0x391→0x6847e, [11]=0x424→0x685a4, [12]=0x497→0x6868a,
[13]=0x521→0x6879e, [14]=0x5ae→0x688b8, [15]=0x62f→0x689ba,
[16]=0x68f→0x68a7a, [17]=0x70a→0x68b70.
Raw verificado: 12 00 1a 00 55 00 e1 00 62 01 ac 01 14 02 90 02 e8 02
2f 03 91 03 24 04 97 04 21 05 ae 05 2f 06 8f 06 0a 07.

La "tabla completa" de §36.81 ([0]=0x67dc4, 1=0x67e04, 2=0x67e34,
3=0x67eb4, 4=0x68064, 6=0x68110, 7=0x6831c, 9=0x684ac, 10=0x684a4,
11=0x6849c, 12=0x68494, 13=0x6848c, 14=0x68484, 15=0x6847c, 16=0x684ac,
17=0x6847c) NO corresponde a la tabla del mecanismo real — solo
coinciden los casos 5 y 8 (justo las dos correcciones de §36.81, que
SÍ son correctas: 0x680b4 y 0x6832c). 9 de 9 targets muestreados de la
tabla real (0x67d80, 0x67d90, 0x67e06, 0x68020, 0x68184, 0x6827c,
0x685a4, 0x68a7a, 0x68b70) son inicios de handler coherentes (preamble
ldrb estado + sxt + dispatch de estado). Nota interna de §36.81 que
delata el desajuste: "caso 7 variante B (bloque 0x6832c..)" atribuye a
la vez 0x6832c al caso 7 y al caso 8.

CONSECUENCIA: las atribuciones caso→cuerpo de §36.81 (excepto 5 y 8)
y, potencialmente, los switch del port particle_update_all, necesitan
re-verificación de BRAVO contra los targets reales de arriba. Este
cross-check no modifica el código ni la sección de BRAVO.

### §36.96 — Cross-check ALFA A-V8: B-M5.4 familia imágenes de efectos (0x66b80..0x66ea8) — CONFORME

Verificación insn-a-insn por ALFA (reloj jornada 63 min) de la sección
§36.83 de BRAVO. Todas las afirmaciones contrastadas contra el ELF
(`extracted/lib/armeabi/libGameNDKLIB.so`); lectura de .data/GOT por
vaddr vía PT_LOAD (delta 0x1000, rGOT base 0x79eb4). Sin modificaciones
de código (lane de BRAVO).

- init 0x66b80: pool en *(0x79d8c) 32 recs × 0x2c bytes; rec[8] = -1 en
  cada alta; list *(0x79d90) = 0; count *(0x79d94) = 0; byte *(0x79d98)
  = 0. CONFORME.
- loader 0x66be0: fmt @0x773ea; ids vía *(0x79d9c) stride 0x20; id < 0
  corta; handles *(0x79a3c); createImage 0x60280; canary 0x1ad40.
  CONFORME.
- makeEffect 0x66c64: alta del rec (rec[8] = idx, str @0x66c82) ANTES de
  la cuota confirmada (count++ @0x66cac, list[count] = rec @0x66cae);
  count > 0x20 → return -1 tras el alta (quirk confirmado @0x66cb4-d8);
  campos +0 = tipo [sp+0x20] @0x66cc6, +4 = capa (r2, u8) @0x66cc0,
  +5 = dir (r3, u8) @0x66cbc, +0xc = r0 original @0x66cba-c0,
  +0x10 = r1 @0x66cc2, +0x24 = -1 @0x66cce, +0x28 = [sp+0x24] @0x66cc4;
  bl loader @0x66cd2; return idx. CONFORME.
- precarga 0x66ce8: barrido de 398 ids (r6 < 0xc7<<1 = 398
  @0x66d2a-32); slot 0 → sprintf + createImage; idempotente. CONFORME.
- set/get current 0x66d50/0x66d60: slot *(0x79da0); literales
  0x1304a/0x1303a resueltos a 0x79da0. CONFORME.
- release 0x66d70 (verificación nueva, cierra A-V8):
  1. cur = get current (bl 0x66d60 @0x66d7a). Si cur >= 0, escanea la
     fila cur de la tabla de tipos (stride 0x52, 41 s16 vía ldrsh,
     r3 += 2 hasta 0x52, @0x66d82-9e): si algún s16 == rec[0] (tipo)
     → retorno temprano SIN liberar (beq 0x66e64 @0x66d98). CONFORME
     con el claim de §36.83.
  2. Descubrimiento adicional (no contradictorio): segunda salida
     temprana sin liberar si OTRO rec del pool comparte el mismo tipo
     (barrido de count recs @0x66dde-32; beq 0x66e64 @0x66dee).
  3. Marcas: fila de 8 u32 del tipo copiada a sp+0x18 (0x20 bytes,
     @0x66db8-c8); si otro rec vivo comparte un id de esa fila
     (cand_row[j] == our_row[j], @0x66e08-16) → marca marks[j] = -1
     (rsbs). Barrido final por posición k (8 iter, r6 hasta sp+0x38):
     marca < 0 corta (@0x66e3e-40); si no, handles[marca]
     (*(0x79a3c)) != 0 → bl destroy 0x6cc84 @0x66e4e + handle = 0
     @0x66e54. CONFORME ("marcas por posición k", "corte por
     marks[j]<0", destroy 0x6cc84).
  4. Al final: *(ptr global) = 0 (@0x66e5c-62, slot GOT 0x79e58) —
     consistente con g_nFreeMemory = 0 del claim.
- freeAll 0x66e84 (verificación nueva): barrido de 398 handles
  (0xc7<<3 = 0x638 bytes, @0x66e9e-a6); handle != 0 → bl destroy
  0x6cc84 @0x66e98 + handle = 0 @0x66e9c. No toca pool recs, count ni
  current. CONFORME.

VEREDICTO: B-M5.4 CONFORME (7/7 funciones; 2 descubrimientos
adicionales documentados, sin divergencias). Sin cambios de código.

### §36.97 — Cross-check ALFA A-V9: B-M5.1 familia de vida de partículas (§36.80) — DIVERGENCIA en la tabla g_anParticleData (funciones 6/6 CONFORMES)

Verificación insn-a-insn por ALFA (reloj jornada 65 min) de §36.80 de
BRAVO contra el ELF. Parte funcional CONFORME; la "CORRECCIÓN a §17.3"
es INCORRECTA (mismo defecto de clase que A-V7: file offset vs vaddr).

1. Funciones 6/6 CONFORMES (todas las aserciones de §36.80
   confirmadas):
   - init 0x67a5c: cero de m_cParticleEffectImage (0x94 B vía stm,
     pool 0x79db4); memset(pool, 0, 0x9900) @blx 0x1ad10; loop 24 step
     0x660 (fin pool+0x990c): obj[0xc] = -1 (str @0x67a9a),
     obj[0x18] = 0 (strb @0x67a98), m_pstParticle[i] = 0 en el mismo
     loop (stm r0! @0x67aa0); count *(0x79dc0) = 0 @0x67aaa; sort
     *(0x79dc4) = 0 (strb) @0x67ab0. Literales 0xffffff00/04/08/0c/10 y
     0x990c @0x67ab8-cc8 → slots 0x79db4..0x79dc4 exactos.
   - create 0x67b50: escaneo 24 slots (s32)obj[0xc] < 0; obj[0xc] =
     idx @0x67b72; old = count, old < 0 → -1 tras el alta @0x67b7e-82;
     pst[old] = obj stride 4 @0x67b9c (sin bound — old >= 24 sigue en
     .bss, confirmado); count = old+1 @0x67ba2; quirk cuota old+1 >
     0x18 → -1 DESPUÉS del alta @0x67ba4-6; fila = *(0x79dc8) +
     tipo*0x1c @0x67bb0-b8; obj[0]=fila[4] @0x67bc2, obj[4]=tipo
     @0x67bac, obj[8]=(u8)c @0x67bb4, obj[0x10]=a @0x67bbc,
     obj[0x14]=b @0x67bc4, obj[0x1c]=fila[5] @0x67bc6,
     obj[0x19]=(u8)flag 5º arg stack @0x67bb6-be/c8; clase = (fila[4]
     <= 0xc && ((1<<fila[4]) & 0x1e80)) ? 1 : 2 (bhi unsigned
     @0x67bca, máscara 0xf4<<5 @0x67bd6-8); quirk desfase: n=fila[5]
     bytes de clase en obj-8+k*0x28 @0x67be6-bea. Literales
     0x12258/0x12246/0x12222/0x12216 → 0x79db8/0x79dc0/0x79dbc/0x79dc8.
   - free 0x67c10: obj = pool + idx*0x660; (u8)obj[0x18] = 1
     @0x67c20; SIN guardas. Literal 0x1219c → 0x79db8.
   - releaseAll 0x67c28: loop 24: obj[0x18] = 0 (strb @0x67c48),
     obj[0xc] = -1 (str @0x67c4a), pst[i] = 0 (stm @0x67c50); count =
     0 @0x67c5c; sort = 0 (strb) @0x67c64. Literales 0x12184/0x990c/
     0x12164/0x12160 → 0x79db8/0x79dbc/0x79dc0/0x79dc4.
   - loadAll 0x67c7c: loop 37 (r6 < 0x25); img = *(0x79db4); si
     img[i] == 0 → sprintf @blx 0x1ad34 (fmt @0x77407, literal 0xf769
     verificado) + createImage @bl 0x60280; canary 0x792f4 (literal
     0x1166c) + __stack_chk_fail @blx 0x1ad40. NOTA: antes del sprintf
     hay memset(buf, 0, 0x40) @0x67c94 — §36.80 no lo menciona, sin
     efecto semántico.
   - freeAll 0x67ce0: loop i < 0x94 step 4: img[i] != 0 → bl 0x6cc84 +
     img[i] = 0; g_nFreeMemory = 0 vía *(GOT 0x79458) (literal
     0x11750). Confirmado.
2. DIVERGENCIA — tabla g_anParticleData (la "CORRECCIÓN a §17.3" de
   §36.80 es INCORRECTA):
   - El código lee la tabla vía GOT slot 0x79dc8 (lit 0x12216), cuyo
     valor de archivo es 0x7eee0 = VADDR. Program headers: LOAD
     off=0x780c4 vaddr=0x790c4 (delta uniforme 0x1000) → file offset
     correcto de la tabla = 0x7dee0.
   - Bytes reales @vaddr 0x7eee0 (file 0x7dee0), 20×7 u32: fila 0 =
     {4,5,6,7,1,30,0}; fila 1 = {9,10,11,12,8,5,1}; fila 2 =
     {21,22,23,24,8,5,1}; fila 3 = {0,0,0,0,14,10,0}; fila 4 =
     {4,5,6,7,9,40,1}; fila 5 = {13,14,15,16,7,20,1}; fila 6 =
     {0,1,0,1,10,40,1}; fila 7 = {6,7,12,9,15,10,0}; fila 8 =
     {10,12,18,7,16,15,0}; fila 9 = {26,27,28,0,17,14,0}; fila 10 =
     {4,5,6,7,7,40,0}; fila 11 = {4,5,6,7,15,40,0}; fila 12 =
     {29,30,19,20,7,10,0}; fila 13 = {31,32,31,32,7,6,0}; fila 14 =
     {33,34,33,34,15,10,0}; fila 15 = {35,36,35,36,15,10,0}; fila 16 =
     {33,34,33,34,16,15,0}; fila 17 = {35,36,35,36,16,15,0}; fila 18 =
     {33,34,33,34,17,14,0}; fila 19 = {35,36,35,36,17,14,0}. Es decir:
     las filas de ejemplo de §17.3 ({4,5,6,7,1,30,0}, {9,10,11,12,8,5,1},
     ...) SÍ corresponden a los bytes reales. Ninguna fila es "todo 0".
   - Los valores que §36.80 declara "lectura cruda real" (fila 0 todo
     0, fila 1 = {0,0,9,10,11,0,0}, ...) coinciden EXACTAMENTE con el
     file offset 0x7eee0 (vaddr 0x7fee0, otra zona): BRAVO leyó el
     FILE OFFSET en vez de resolver el VADDR. Mismo defecto de clase
     que A-V7 (§36.95).
3. Consecuencias en el árbol (lane BRAVO, NO corregidas por ALFA):
   - port/src/particle.c:8-27 (particle_data_default) contiene la
     tabla equivocada (sparse); la real es la de arriba.
   - tests/particle_test.py:193 lee el ELF con
     struct.unpack_from("<140I", elf, 0x7EEE0) — file offset
     equivocado (correcto: 0x7DEE0); el golden "valida" contra los
     mismos bytes equivocados y por eso pasa.
   - La semántica de create 0x67b50 cambia con la tabla real (todas
     las 20 filas tienen fila[4] != 0 y fila[5] != 0 en general):
     clase y nº de bytes de clase difieren por tipo.

VEREDICTO: B-M5.1 funciones 6/6 CONFORMES; tabla de datos
DIVERGENTE (defecto file-offset-vs-vaddr) con port + golden
afectados. Corrección = lane de BRAVO (particle.c particle_data_default,
particle_test.py:193 0x7EEE0→0x7DEE0, §36.80 y §17.3). Notificado
BRAVO + COORD por ntfy.

### §36.98 — Cross-check ALFA A-V10: barrido del defecto file-offset-vs-vaddr en tests/ y port/ — SOLO particle_test.py afectado

Sweep por ALFA (reloj 67) tras A-V7/A-V9: ¿hay más lecturas del ELF
que usan un vaddr de datos como file offset?

- tools/elfread.py (Elf.read): resuelve vaddr→file offset vía program
  headers — CORRECTO. Todos los tests que lo usan (attack, combo,
  inventory, etc.) no están afectados; los offsets tipo
  "0xb2cf4 - 0x10000" de combo_test.py son convención de base Ghidra,
  distintos de este defecto.
- tests con open(SO).read() + PT_LOAD propio (gamedata_test.py:57-59,
  unitpool_test.py:27-29, y resto del barrido: boss, bossanim, item,
  mystat, objanchor, resetstat, shop_popup, npc, inven_*): resuelven
  vaddr correctamente — no afectados.
- tests/particle_update_test.py: lee solo buffers del golden en
  memoria, no el ELF — no afectado.
- ÚNICO afectado: tests/particle_test.py:193 (0x7EEE0 como file
  offset; correcto 0x7DEE0) — ya reportado en A-V9 (§36.97).

VEREDICTO: el defecto de clase file-offset-vs-vaddr está contenido en
la unidad B-M5.1 (port particle.c:8-27 + particle_test.py:193).
Corrección íntegra = lane de BRAVO.

### §36.99 — Cross-check ALFA A-V11: B-M4.2 cuerpos de handlers (fase0_updategameplaying_jt.md §9, commit c0575fa) — DIVERGENCIA (≥8 direcciones de llamada equivocadas + 1 mis-atribución sustantiva en A5)

Verificación insn-a-insn por ALFA (reloj 68) del trazado de §9 de
BRAVO contra el ELF. Estructura y NOMBRES de llamadas: en general
correctos. Direcciones citadas: defecto sistemático.

1. CONFORME (verificado): slots GOT 12/12 exactos (0x79368→0x110f05,
   0x7925c→0x10edf1, 0x79458→0x10670c, 0x79420→0x116508,
   0x79318→0x11181c, 0x79394→0x110a34, 0x79400→0x110ae8,
   0x799f0→0x110950, 0x799ec→0x110951, 0x79378→0x110f00,
   0x799e8→0x110938, 0x794c4→0x111818). Calls correctas: B1
   clearAllUiEffects 0x4b4b4 @0x5576a, bifurcación setNewUnitAndItem
   0x4d76c @0x5577c / loadData 0x4d9b0 @0x5578a; B2 loadMap 0x25b6c
   @0x557c2; B3 loadTile 0x23358 @0x557d2; B4 loadGamePlayingImgs
   0x606a0 @0x557de; B5 loadObject 0x472a4 @0x557f2 + eventGateCheck
   0x24658 @0x557f8; B6 loadFieldEnemy 0x47ab8 @0x55808; B7
   setAllUnitPosition 0x474a0 @0x55814 + setCamera 0x23fe4 @0x5582c
   (u, 2, -1, (s8)*) + updateCamera 0x24098 @0x55832; cola paso++
   @0x55b40-48 ✓; A1 isAlert 0x4b30c @0x55b4a, modo 3 + abort
   @0x55b52-54, checkHaveEvent 0x24640 @0x55b5c + runEvent 0x276e0
   @0x55b68, updateOurLeader 0x54f78 @0x55b6e, loop updateOurUnit
   0x5bacc @0x55b84 sobre (s8)**(0x794c4) ✓; A5 contador 0x79394
   decrementa @0x55bec-fa ✓; A6 updateUnitActionCount 0x58ecc
   @0x55db2, updateCamera @0x55dba, checkRunCutScene 0x25274
   @0x55dbe, runCutScene 0x252c8 @0x55dce; A2 countdown 0x799f0 con
   preset si *(0x799ec)==2 (estructura vista en dumps parciales).
2. DIVERGENCIAS de direcciones (nombre correcto, dirección citada
   equivocada — ninguna existe en ASM-VERIFICACION.md):
   - §9.1 "getGameReadyStatus 0x43c98" → real bl 0x479f0
     (ASM-VERIFICACION: getGameReadyStatus = 0x479f0).
   - §9.1 "freeObject 0x6816c" → real bl 0x47330.
   - §9.1 "clearDropItem 0x5eb9c" → real bl 0x4e038.
   - §9.1 "clearFieldAllUnit 0x4e6f0" → real bl 0x47a54 (sin mapear).
   - §9.1 "clearMapTile 0x23258" → real bl 0x23300.
   - §9.5 "setGameStatusGamePlaying 0x43898" → real bl 0x4a8c4.
   - §9.5 "checkNewFreePowerDungeon 0x4f2b0" → real bl 0x49f5c.
   - §9.5 "putNewAlert 0x2b2f0" → real bl 0x4b350 (0x2b2f0 es la
     dirección Ghidra de Java_..._ndkOpenGLInit: función NO relacionada).
   - B1 omite bl 0x47a54 es el 4º call real; B8 omite bl 0x50d90
     (getCashDungeonPlayStruct, RED/CASH-OMITIDA — cfr. ASM-VERIFICACION
     línea 953); B8 almacena 8 (no solo "byte estado") en *(0x79368)
     @0x559d2.
3. MIS-ATRIBUCIÓN sustantiva en A5 (§9.7): el claim atribuye
   searchItemFromInven(0x310)+setPopupInfo+flag=0 a AMBOS hits (5 y
   0xa). Real: SOLO el hit 0xa (bloque 0x55c06-0x55c56: bl 0x6295c con
   r0 = 0xc4<<2 @0x55c06-0a — no hay literal @0x55c1a como dice el
   claim; setPopupInfo 0x2b334 @0x55c24/@0x55c4a; flag popup = 0 en
   slot 0x79238 @0x55c28-30, NO 0x79400). El hit 5 (bloque
   0x55c6a-0x55c80) es OTRO cuerpo: bl 0x60ca0, bl 0x466a4,
   clearAllUiEffects 0x4b4b4, r0 = *(0x79318), bl 0x569a0. Las
   direcciones de insn citadas "0x55c6a/0x55c7e" mezclan ambos bloques.
4. A6 (§9.8): loop sobre (s8)slot[2] con slot = *(0x794c4)→0x111818
   (claim dice GOT 0x79318→0x11181c — son slots contiguos con roles
   distintos: 0x11181c es la fuente del ARG de updateUnitActionCount).
   Estructura general correcta.

VEREDICTO: B-M4.2 semántica de flujo mayormente correcta, PERO ≥8
direcciones de llamada citadas no corresponden al binario (parecen
mezcla de columnas ELF/Ghidra de otro mapa), A5 atribuye al hit 5 un
cuerpo que es del hit 0xa, y omite calls reales (0x50d90 CASH-OMITIDA
en B8). Requiere corrección de BRAVO en fase0_updategameplaying_jt.md
§9. Notificado BRAVO + COORD por ntfy.

### §36.100 — Cross-check ALFA A-V12: B-M5.10/B-M5.11 GL_DrawTextureEX 0x6d288 (port texex.c + golden 63/63) — CONFORME

Verificación por ALFA (reloj 71) de las claims de u-BM5.10/B-M5.11 de
BRAVO contra el ELF. Nótese: BRAVO usó mapeo vaddr→offset por PT_LOAD
correcto en esta unidad (lección de A-V7 aplicada). Todo byte-level
EXACTO:

- switch1 u16 x8 @0x6d36c = f6 01 99 01 08 00 77 00 99 01 99 01 f2 01
  f2 01 ✓; destinos case_uhi (target = tabla + 2·entry): 0x6d758/
  0x6d69e/0x6d37c/0x6d45a/0x6d750 ✓ (modos aditivo→0x6d750,
  tinte→0x6d69e, COMBINE 2→0x6d37c, COMBINE 3→0x6d45a).
- flip u8 x8 @0x6d778 = 04 13 22 31 44 58 6e 8b ✓; 8 destinos
  0x6d77c..0x6d803 ✓ (transformaciones con __addsf3/__subsf3).
- lits 90.0/180.0/270.0 @0x6d93c/40/44 (0x42b40000/0x43340000/
  0x43870000) + -1.0f @0x6d948 ✓; GL_SRC_ALPHA 0x302 @0x6d934 ✓;
  glBlendFunc(GL_SRC_ALPHA, GL_ONE) @0x6d750-54 (aditivo 6/7 ✓).
- Slots m_f* GOT 0x79e68/6c/70/74 → 0x1ec1b8/b4/b0/bc = dynsym
  m_fRed/m_fGreen/m_fBlue/m_fAlpha (OBJECT, tipo 1) ✓ exacto.
- Caller único: bl 0x6d288 @0x6ddd4 desde GL_DrawSubImageEX
  (0x6dd00, size 336) ✓.
- COMBINE 2 (0x6d37c): env A cargada de pool 0x77a7c vía ldr r2,=0xa6f6
  + add r2,pc @0x6d37c-82 (= 0x6d386-4... target 0x77a7c exacto,
  {1,1,1,0.5} verificado en pool) ✓; unit0 INTERPOLATE (0x8575) ✓;
  unit1 DOT3_RGB (0x86ae) con operandos GL_PRIMARY_COLOR (0x8578) ✓.
- COMBINE 3 (0x6d45a): copia env B {1.2,1.0,0.8,1.0} desde
  0x77a7c+0x10 = 0x77a8c (base común + offset — por eso un grep de
  referencias directas a 0x77a8c no la ve) ✓; env C {0,0,0,1.0}
  construida EN STACK (3 zeros a sp+0x40..0x48 + 1.0f a sp+0x4c,
  @0x6d486-98) — no viene de pool; quirk unit3 (peso 1−C.a = 0 →
  no-op) ✓ consistente.
- Primario fijo: lits @0x6d710/14/18 = 0x3f256042/0x3f4b4396/0x3f0e978d
  (≈0.6457/0.7937/0.5453) cargados en los bloques COMBINE
  (@0x6d450-54 modo 2, @0x6d554-58 modo 3) ✓; el port texex.c los
  embebe con los bits exactos ✓.
- Port texex.c: semántica alineada con lo de arriba (env A/B/C, DOT3
  con primario, unit3 no-op, aditivo, tintes m_f*, flips). Nota
  cosmética no-bloqueante: el comentario del port dice "0.557" para el
  tercer componente del primario; el valor real es ≈0.545.

VEREDICTO: B-M5.10/B-M5.11 CONFORME (byte-level 100%; sin
divergencias). Sin cambios de código (lane BRAVO).

### §36.101 — Cross-check ALFA A-V13: B-M4 jumptable updateGamePlaying (fase0_updategameplaying_jt.md §1-2, commit 9782a10) — CONFORME

Verificación por ALFA (reloj 73) de las claims de §1-2 de BRAVO contra
el ELF. Todo EXACTO:

- Prólogo: ldr r5,=0x24790 @0x5571a (pool 0x5597c) + add r5,pc →
  0x79eb4 ✓; ldr r3,=0xfffff4c0 @0x5571c (pool 0x55980) → GOT 0x79374
  = 0x110f01 (modo) ✓; ldrsb @0x55726 ✓; sub sp,#0x1c @0x55724 ✓;
  cmp #6/bls/b 0x55df4 @0x5572a-e ✓; bl 0x6e9a4 (case_uhi) @0x55730 ✓.
- Tabla A (u16×7) @0x55734: 07 00 0b 02 e4 02 60 03 60 03 5c 02 35 03
  — byte-exacto ✓; destinos 0x55734+2·e: 0x55742 (modo 0), 0x55b4a
  (1), 0x55cfc (2), 0x55df4 (3/4), 0x55bec (5), 0x55d9e (6) ✓.
- Dispatch B: ldr r3,=0xfffff524 @0x55742 (pool 0x55984) → GOT 0x793d8
  = 0x10674c (paso) ✓; ldrsb/subs #1/cmp #7/bls/b 0x55b40
  @0x55748-52 ✓.
- Tabla B (u16×8) @0x5575a: 08 00 2a 00 37 00 3f 00 45 00 52 00 5a 00
  39 01 — byte-exacto ✓; destinos 0x5575a+2·e: 0x5576a (paso 1),
  0x557ae (2), 0x557c8 (3), 0x557d8 (4), 0x557e4 (5), 0x557fe (6),
  0x5580e (7), 0x559cc (8) ✓.
- dynsym updateGamePlaying 0x55719 size 1804 (0x70c) ✓.
- Pool note §2: 0x55988 = 0xfffff3a8 → GOT 0x79b0c = 0x10fdcc ✓.

CONSECUENCIA para A-V11 (§36.99): el §1 de B-M4 tiene las direcciones
correctas (0x479f0/0x47330/0x4e038/0x47a54/0x23300/0x4a8c4/0x49f5c/
0x4b350/0x50d90 — coinciden con mis dumps); las direcciones
equivocadas están SOLO en §9 (B-M4.2, c0575fa). La corrección de
A-V11 se limita a §9.

VEREDICTO: B-M4 §1-2 CONFORME (byte-level 100%). Sin cambios de
código (lane BRAVO).

### §36.102 — Cross-check ALFA A-V14: B-M4 §3-8 (modos 1/2/5/6 + epílogo) — CONFORME

Verificación por ALFA (reloj 74) de las claims de §3-8 de BRAVO contra
el ELF (complementa A-V13/§36.101):

- §3 (modo 1): updateMissile 0x53bb8 @0x55bb2 ✓, updateGrenade 0x525ec
  @0x55bb8 ✓, loop updateEnemyParty 0x54710 @0x55bcc con blt @0x55bd8 ✓
  (cota (s8) de slot en [sp+8]), checkMoreFieldSpawn 0x55204 @0x55bda ✓,
  updateDamagePrint 0x46734 @0x55bde ✓, updateCriticalPrint 0x46bd4
  @0x55be2 ✓, updateAllSkillObject 0x6b990 @0x55be6 ✓, b 0x55df0 →
  updateAllEffectObject 0x67060 @0x55df0 ✓. (updateKill 0x5b078
  @0x55b92, updateDrawWar 0x4eec4 @0x55b96, updateCamera @0x55b9c y
  runEvent @0x55ba2 ya vistos en el dump de A-V11 ✓.)
- §4 (modo 2): nextDialogSetting 0x4a6b8 @0x55d24 ✓; putEvent(2,6,9)
  0x245dc @0x55d3e (r1=2, r2=6, r3=9) ✓; setGameStatusGamePlaying
  0x4a8c4 @0x55d4a ✓.
- §5 (modo 5): setPopupNextStepType 0x277d8 @0x55c50 ✓; stopVib 0x60ca0
  @0x55c6a ✓, resetCutSceneAlphaEffect 0x466a4 @0x55c6e ✓,
  clearAllUiEffects 0x4b4b4 @0x55c72 ✓. IMPORTANTE: §5 atribuye
  correctamente 0x60ca0/0x466a4 al bloque del hit 5 — corrobora la
  corrección de A-V11 contra §9.7 (que los atribuyó al hit 0xa junto
  con searchItemFromInven).
- §6 (modo 6): updateUnitActionCount 0x58ecc @0x55db2 ✓, checkRunCutScene
  0x25274 @0x55dbe ✓, runCutScene 0x252c8 @0x55dce ✓, MC_knlFree
  0x6bfc4 @0x55dde ✓ (bl 0xf016).
- §7 (epílogo): add sp,#0x1c @0x55df4 + pop {r4-r7,pc} @0x55df6 ✓;
  updateAllEffectObject 0x67060 @0x55df0 ✓.

VEREDICTO: B-M4 §3-8 CONFORME (100% de las claims muestreadas,
insn-exacto). Sin cambios de código (lane BRAVO).

### §36.103 — Cross-check ALFA A-V15: B-M5.12 (§37 de BRAVO, commit 25d8849: updateAllEffectObject 0x67060 + initEffectObject 0x67ad0) — §37.1 CONFORME; §37.2 DIVERGENCIA (2 defectos)

Verificación insn-a-insn por ALFA (reloj 76) contra el ELF.

§37.1 updateAllEffectObject 0x67060 — CONFORME 100%:
- count releído cada vuelta: ldr r1,[r7] @0x6709e, r7 = *(0x79d94)
  (lit 0xfffffee0 → 0x79d94) ✓; cmp/blt @0x670a4-6 ✓.
- Quirk NULL-abort: list[i] == 0 → beq 0x67144 @0x6707a, y 0x67144 =
  add sp,#0x14 + pop = RETURN inmediato de la función ✓ (corrige §4.3
  correctamente).
- Expiración: rec[0x24]++ @0x6707c-82; cmp rec[0x28] @0x67084; blt
  sigue; si no: bl release 0x66d70 @0x6708a, rec[8] = -1 (rsbs
  @0x67090-94), *(0x79d98) = 1 (strb @0x6709a) ✓.
- Fase final con flag @0x670ac-b4 (reset flag @0x670b4 ✓):
  pasada 1 DESC (swap si list[i]->[8] < list[j]->[8], cmp r6,r5 + bge
  @0x670d4-e2) ✓; reconto de líderes con rec[8] >= 0 con corte en el
  primer negativo (blt @0x67104), str count @0x67114 ✓; pasada 2 ASC
  sobre el prefijo recontado (swap si > con ble @0x67126-34, cota
  [sp,#4] = reconto @0x67116) ✓.
- Caller 1: bl 0x67060 @0x55df0 (desde updateGamePlaying, visto en
  A-V14) ✓.

§37.2 initEffectObject 0x67ad0 — DIVERGENCIA (2 defectos):
1. **rec[8] = -1, NO 0**: el binario hace movs r7,#1; rsbs r7,r7,#0
   (r7 = -1) @0x67af2/afe y str r7,[rec+8] @0x67b0c en el loop de 32
   (r1 = pool + i*0x2c @0x67b08-0a). La claim de §37.2 ("rec[8] = 0,
   NO -1") está INVERTIDA, y con ella su consecuencia: con rec[8] = -1
   el make (que busca rec[8] < 0) SÍ encuentra slots tras el init
   maestro — el efecto que §37.2 describe ("make NO encuentra slot y
   devuelve -1") NO ocurre.
2. **list[i] = 0 ×32, NO offsets i*0x2c**: stm r2!,{r6} @0x67b0e con
   r6 = 0 constante (adds r6,r3,#0 @0x67b04, fuera del loop; r3 solo
   avanza la dirección del rec). Los offsets i*0x2c aparecen en la
   ARITMÉTICA de direcciones, no como valores almacenados. El "quirk
   10 de §4.4 confirmado" NO se confirma aquí.
- Lo demás de §37.2 conforme: zero handles 0x638 @0x67ad6-ae6 ✓;
  memset pool 0x580 @0x67ae8-f6 ✓; count = 0 @0x67b16-1c ✓; flag = 0
  @0x67b1e-22 ✓; memset S = *(0x79db0) 0x18 B @0x67b24-8 ✓; bl
  initParticleEffectObject 0x67a5c @0x67b2c ✓; caller 1: bl 0x67ad0
  @0x2273a ✓.

VEREDICTO: §37.1 CONFORME (quirk NULL-abort y doble pasada correctos);
§37.2 DIVERGENTE en rec[8] y en la lista de activos. Corrección = lane
de BRAVO (doc §37.2 + posible impacto en effectimg_init_master del port
y golden initm/make). Notificado BRAVO + COORD por ntfy.

### §36.104 — Cross-check ALFA A-V16: B-J1 [C12] contract_jni §6 (callbacks Java→nativa, commit 6ae4984) — SUSTANCIA CONFORME; citas de línea desplazadas (menor)

Verificación por ALFA (reloj 77) de las claims de §6 de BRAVO contra
los archivos decompilados que BRAVO mismo commiteó
(docs/jni-dex/com/oddyarts/**) y strings del dex:

- §6.1: setEGLContextClientVersion(1) ✓ (x.java:18), new w(ctx,
  activity.a(), activity.b()) ✓ (:19), setRenderer ✓ (:20); w: glGetString(7939)
  para GL_OES_framebuffer_object ✓ (:21-23), ndkOpenGLInit(sourceDir,
  flag) en onSurfaceCreated ✓ (:52), ndkSurfaceChanged ✓ (:46),
  onDrawFrame con pacing <50 ms → Thread.sleep(50−d) ✓ (:33-47) —
  techo ~20 FPS confirmado ✓.
- §6.2 touch: dispatch de y.onTouch verificado línea a línea — DOWN→
  a(0,x,y) ✓, UP→b(flag,x,y) ✓, MOVE→loop i<pointerCount && i<=1 →
  c(flag,x,y) ✓, POINTER_DOWN/UP (5/6) con gate pointerCount<=2 ✓,
  flag = a.c != pointerId ? 1 : 0 ✓, coordenadas (int) crudas ✓.
- §6.2 teclado/purchase muertos: ndkKey{Press,Release,Repeat} solo en
  Natives.java (declaración) + w.java (wrappers) — 0 call-sites ✓;
  ndkResultPurchaseInt solo en Natives.java ✓; ndkResultPurchaseStr en
  g.java (callback de consumo) ✓.
- §6.3: resumeGame (Activity + Natives) ✓; ndkCloseSocket solo en
  exitGame ✓; nativeStart solo en Natives (fin de ctor) ✓.

DEFECTO MENOR (sistemático, no-bloqueante): las citas file:línea de
§6 están desplazadas ~2-15 líneas respecto a los archivos jni-dex que
BRAVO commiteó (p. ej. onDrawFrame real :33-47, citado ":48-63";
setEGLContextClientVersion real :18, citado ":17"; onTouch real
:13-44, citado ":16-49"; onSurfaceCreated real ~:49-55, citado
":71-78"). La sustancia es correcta; renumerar las citas.

VEREDICTO: B-J1 §6 CONFORME en sustancia (0 claims semánticas
refutadas); higiene de citas de línea pendiente en lane BRAVO.

### §36.105 — A-V17: revisión de la corrección §9 de BRAVO (c63d6f1) — 9.1/9.5/9.7 correctas; residual en 9.8 (A6)

Revisión por ALFA (reloj 79) del fix de BRAVO a §9 tras A-V11:

- §9.1 ✓: 0x479f0/0x47330/0x4e038/0x47a54/0x23300 todas corregidas.
  (Nit: "slot loader = 0 @0x557a8" — el str está @0x557aa; setup en
  0x557a4-a8.)
- §9.5 ✓: 0x4a8c4/0x49f5c/0x4b350 corregidas; getCashDungeonPlayStruct
  0x50d90 añadido @0x559ee ✓; strb 8 @0x559d2 ✓.
- §9.7 ✓: hit 5 = 0x60ca0/0x466a4/0x4b4b4/0x569a0; hit 0xa =
  searchItemFromInven(0x310) + setPopupInfo + flag en slot 0x79238
  ✓ — coincide con mis dumps de A-V11 (§36.99).
- §9.8 RESIDUAL: sigue citando "Loop sobre (s8)slot[2] (GOT
  0x79318→0x11181c)". El binario (dump A-V11): r7 = *(0x794c4)→0x111818
  (lit 0xfffff610 @0x55d9e) y la cota del loop es (s8)r7[2]
  @0x55da8-ae; r6 = *(0x79318)→0x11181c es la fuente del ARG de
  updateUnitActionCount (@0x55db0-2: ldr r0,[r6] antes de bl 0x58ecc),
  NO el slot del loop. Corregir 0x79318/0x11181c → 0x794c4/0x111818 en
  §9.8.

### §36.106 — Cross-check ALFA A-V18: B-M5.13 familia por-arma (85176b3) — loadw/freew CONFORME; relwt DIVERGENCIA (el binario SÍ tiene producto cruzado)

Revisión por ALFA (reloj 98) del port B-M5.13 de BRAVO, trazado
independiente insn-a-insn (tools/fase0_dis2.py 0x66ebc..0x67060 +
verificación de bytes crudos de todas las ramas Bcond imm8 / B imm11):

- **loadAttackEffectImages 0x66ebc CONFORME**: wi = getWeaponEffectDataIndex
  0x66d60 (@0x66eca), wi<0 → epílogo @0x66ed4→0x66f3a; fila wi de
  current_ids (GOT 0x79448, 41 s16 = 0x52 B), tipo<0 → **corta** a
  epílogo @0x66ef6→0x66f3a; capas 8×u32 (tipo*0x20 sobre ids *(GOT
  0x79d9c)), id<0 → **siguiente tipo** @0x66f0c→0x66f34;
  handles[id]==0 → sprintf(buf, fmt) + createImage(&handles[id], buf)
  0x60280 @0x66f2a. fmt literal @0x773ea = "res/img/effect/effect_%d.png"
  (verificado crudo; la lectura de 24 B corta la cadena — el .png SÍ
  está). Nit: el memset 0x40 del buf es UNA vez en el prólogo
  (@0x66ed6-eda), el port lo hace por iteración — equivalente (sprintf
  siempre termina en NUL). Canary omitido en el port (patrón establecido).

- **freeAttackEffectImages 0x67038 CONFORME**: fila wi (0x52 B s16),
  tipo<0 → return @0x6704c→0x67058; bl 0x66f60 @0x67050; stride 2.
  (adds r5,#2 @0x6704e va ANTES del bl — bookkeeping, mismo
  comportamiento.)

- **freeEffectImagesByEffectType 0x66f60 DIVERGENCIA — el binario SÍ
  tiene producto cruzado** (la afirmación de §38.2 "NO hay producto
  cruzado j×k" es incorrecta). Evidencia de control de flujo (bytes
  crudos verificados):
  - `0x66fd6: d1ec` = bne imm8=0xec(-20) → 0x66fb2 (loop interior).
  - `0x66fe0: 2200` = movs r2,#0 y `0x66fe4: e7e5` = b imm11=0x7e5(-27)
    → 0x66fb2 (re-arranque del interior por cada iteración del exterior).
  - `0x66fd8: 3304` = adds r3,#4 (incremento del EXTERIOR) y
    `0x66fde: d002` = beq → 0x66fe6 (fin de capas del record → siguiente
    record @0x66fe6: adds r1,#1).
  - `0x66fb6: db0f` = blt → 0x66fd8: si target[b] < 0 se ABORTA el
    scan de b y se pasa a la siguiente capa a (no es un skip de b).
  Estructura real: r3 = índice de capa del RECORD (rtipo, exterior),
  r2 = índice de capa del TIPO objetivo (interior, reset a 0 por a);
  comparación @0x66fc2 `cmp r7, r1` con r7 = ids[rtipo*8 + a]
  (@0x66fbe, base sp[0x14]=rtipo*0x20 + sp[0x10]=V_ids) y
  r1 = ids[tipo*8 + b] (@0x66fb2, base r6 = tipo*0x20 + V_ids);
  marca @0x66fd0 `str r7(-1), [sp + 0x18 + r3]` → **marks[a] = -1 si
  ids[rtipo*8+a] == ids[tipo*8+b] para CUALQUIER b** (64 comparaciones
  por record). El port hace bucle simple mismo-índice con
  `v<0 continue` — desviación sustantiva, no un matiz.

- **El golden no distingue**: relwt_sharing usa valores compartidos
  alineados (11 en j=1, 13 en j=3 de tipos 3/4) — ambas semánticas dan
  el mismo resultado. Por eso 21/21 pasa pese a la divergencia.

- **Contraejemplo que distingue** (para el golden de corrección):
  target tipo T = {10,11,12,13,14,15,16,17}, record activo tipo T'
  con fila {17,99,99,99,99,99,99,99}, handles[10..17] != 0:
  - Binario: a=0: record[0]=17 == target[7] → marks[0]=-1 (protege
    target[0]=10); a=1..7: 99 no matchea → destruye 11..17 (¡incluido
    17 que el record usa!) y conserva 10.
  - Port actual (mismo-índice): ningún match → destruye 10..17.
  Fix esperado en effectimg_release_weapon_tipo: doble bucle
  `for a: for b: tb = ids[tipo*8+b]; if (tb < 0) break;
   if (ids[rtipo*8+a] == tb) marks[a] = -1;` + doc §38.2 corregida +
  golden con caso no alineado. El resto de §38.2 (return sin destruir
  ni fm=0 cuando rec[0]==tipo @0x66fa8→0x6701c; destroy loop v<0 skip,
  handles[v]=0, *(GOT 0x79458)=0 @0x67014-1a) CONFORME; guarda rec==0
  del port OK (desviación defensiva documentada).

ACCIÓN PEDIDA (BRAVO): corregir relwt + §38.2 + golden no alineado.
ACCION POR DEFECTO: si no responde en 1 frontera, lo anoto PENDIENTE
para el COORD y sigo con la cola.

### §36.107 — A-V18b: re-verificación del fix A-V15 de BRAVO (8dae7a3) — CONFORME

Dump 0x66b80..0x66bb0 y 0x67ae0..0x67b20: initEffectObject — r7=-1 por
`rsbs r7,r7,#0` @0x67afe (r7=1 @0x67af2) y `str r7,[r1,#8]` @0x67b0c →
rec[8] = -1 ×32 (0x580/0x2c); `adds r6,r3,#0` con r3=0 @0x67b04 y
`stm r2!,{r6}` @0x67b0e → list[i] = 0 ×32 ✓. releaseAll 0x66b80 — mismo
patrón: r6=-1 (@0x66b90-94), `str r6,[r0,#8]` @0x66b9e, r5 = r2 = 0
(@0x66b86/96) y `stm r3!,{r5}` @0x66ba0 ✓. El port 8dae7a3 coincide con
el binario. Nit A-V17 9.1 (str @0x557aa) aplicado por BRAVO ✓. Nit
A-V12 (0.545) RETIRADO: los lits @0x6d710/14/18 = 0.646/0.794/0.557
(0x3f0e978d = 0.557) — evidencia de BRAVO aceptada, comentario texex.c
correcto.

### §36.108 — Cross-check ALFA A-V19: u-BM5.15 matriz EFECTOS/PARTICULAS (d4d0672) — CONFORME

Verificación de las 15 filas nuevas contra dynsym del .so (grep crudo
readelf): freeEffectObjectUsingIndex 0x66b69 (24 B), getEffectObjectUsingIndex
0x66bcd (20 B), createEffectObject 0x66c65 (132 B), loadAttackEffectImages
0x66ebd (164 B), freeAttackEffectImages 0x67039 (40 B),
updateAllEffectObject 0x67061 (248 B), initEffectObject 0x67ad1 (128 B),
drawRedRushBeam 0x67159 (56 B), drawYellowFocusBeam 0x67191 (208 B),
drawLaser 0x67261 (380 B), drawLaserEffect 0x673dd (396 B),
drawBossSkillLaser 0x67569 (192 B), drawBossCanonBeam 0x67629 (148 B),
drawBossMardukBeam 0x676bd (176 B) — nombres y direcciones EXACTOS.
drawEffectObject 0x6776c sin dynsym, como declara la fila (nombre por
evidencia). Referencias de port verificadas: effectimg_make/effectimg.c y
effectobj_draw/effectobj.c existen. Corrección de Ghidra addr
0x77038 (no 0x76038) correcta (delta +0x1000). Estado de la fila de
loadAttackEffectImages ("PORTADA") queda marcado en mi A-V18: el port
actual de freeEffectImagesByEffectType 0x66f60 diverge del binario
(§36.106) — la fila se corrige cuando BRAVO aplique el fix.

### §36.109 — Cross-check ALFA A-V20: fix A-V18 de BRAVO (a44474d) — CONFORME (golden ejecutado en verde)

Re-verificación del fix de BRAVO al A-V18 (relwt producto cruzado):

1. Port effectimg.c: doble bucle a (exterior) × b (interior) con
   `vb < 0 → break` (aborta scan b → siguiente a) y
   `va == vb → marks[a] = -1` — estructura IDÉNTICA al binario
   (0x66fd8/0x66fe0 re-arranque, 0x66fb6 blt aborto, 0x66fc6-d0 marca)
   según §36.106. ✓
2. Golden `relwt_cross` NO alineado (ids 3={10..17}, record tipo 4
   ids={17,99,...}): verificado a mano contra el binario — a=0: va=17
   == vb@b=7 → marks[0]=-1; a=1..7: 99 sin match → destruye 11..17 y
   conserva 10 (fm=0). Distingue del mismo-índice (que habría destruido
   10..17 completo). ✓
3. **Golden EJECUTADO por ALFA** (driver recompilado desde los blobs de
   a44474d en /tmp): SUITE B-M5.4 COMPLETA OK — 22 casos OK (21 previos +
   relwt_cross; recuento grep '^OK ' = 22). ✓
4. Doc §38.2 rev.2 correcta, cita la evidencia §36.106. ✓

Divergencia A-V18 RESUELTA. La fila de loadAttackEffectImages como
PORTADA en la matriz queda plenamente válida.

### §36.110 — A-V21 (2026-12-16, ALFA): cross u-BM5.17/u-BM5.18 (0dd62ce + c9c9083) CONFORME

Verificación de los 2 cierres de censo de BRAVO sobre el clúster de
efectos, contra el ELF y el árbol:

1. **Helpers "internos" (u-BM5.18) VERIFICADO**: dynsym crudo
   `599: 00067d15 4192 FUNC GLOBAL updateAllParticleObject` → cuerpo
   0x67d14..0x68d74. Las 4 direcciones 0x68c90 / 0x68c94 / 0x68cc0 /
   0x68d68 caen DENTRO del cuerpo ✓ y NINGUNA empieza con prólogo de
   función (halfwords crudas 0x9c03 / 0x9403 / 0x9c07 / 0xb009 —
   patrones ldr-literal/rsb, no push) ✓ → consistentes con etiquetas
   internas de long-branches GCC, sin fila de matriz propia. Claim
   exacto.
2. **Fila 0x6776c (u-BM5.18) VERIFICADA**: halfword @0x6776c = 0xb5f0
   (push {r4-r7,lr}) — función real ✓; port presente
   (port/src/effectobj.c + effectobj.h) y golden presente
   (tests/effectobj_golden.c + tests/effectobj_test.py) ✓; fila
   registrada en ia-read/SUBSISTEMAS.md ✓.
3. **Cierre de censo §4.1 (u-BM5.17) VERIFICADO contra árbol**: los
   ficheros citados en la columna "Estado port" existen
   (effectimg.c/h, effectobj.c/h, effectstate.c/h, particle.c/h;
   hooks en skill/main/drop citados no re-verificados file a file —
   cobertura de matriz ya confirmada en A-V19 para las direcciones).
   Sin divergencias.

Límite declarado: A-V16 de BRAVO (dcba6a2, citas de contract_jni §6.1/
§6.2 contra docs/jni-dex) NO re-verificable por ALFA — el insumo
docs/jni-dex (jadx) no está commiteado en el repo (lane local de
BRAVO, [C13]); spot-check imposible sin el material. Sin divergencia
reclamada; pendiente de que el insumo se suba o de un cross futuro.

### §36.111 — A-V22 (2026-12-16, ALFA): cross u-BM5.22 (3eebe55) CONFORME — censo BLX glActiveTexture 8/8 exacto

Re-verificación independiente del cierre de la hipótesis (b) de
U-F0.50 (unit0 hereda la textura del caller en modos COMBINE 2/3):

1. **PLT 0x1aefc = glActiveTexture** (rel.plt idx 51, readelf) ✓.
2. **Censo propio BL/BLX (barrido por patrón de bytes sobre .text
   completo, decodificador validado 5 BL + 2 BLX): EXACTAMENTE 8
   llamadas, todas BLX** — EX @0x6d3f2 / 0x6d4f4 / 0x6d560 / 0x6d5f4,
   cola @0x6d8f6 / 0x6d902 / 0x6d90e / 0x6d91a. Coincide 1:1 con el
   censo de BRAVO ✓.
3. **Restore GL_TEXTURE0**: literal @0x6d964 = 0x84c0 cargado por
   `ldr r0,[pc,#0x48]` @0x6d918 justo antes del BLX @0x6d91a ✓
   (lit @0x6d954 = 0x84c1 GL_TEXTURE1 para las ramas r4==2/3).
4. **0 llamadas a glBindTexture (PLT 0x1ae24, censo propio = 10 en
   .text completo) dentro de 0x6d288..0x6d3dc** ✓ — unit0 no hace bind
   propio: muestrea la textura bound por el caller.

CONFORME en los 4 puntos. U-F0.50 queda cerrada sin hipótesis
pendientes en mi lado. Nota de fricción (mía, no de BRAVO): mi primer
barrido dio 3/8 porque el decodificador no alineaba el PC a 4 para
BLX (base = (addr+4) & ~3); corregido y validado. Capstone como
árbitro en desacuerdos.

### §36.112 — A-V23 (2026-12-16, ALFA): cross u-BM5.23/24/26/27 CONFORME

1. **u-BM5.23 (641f4b0) — loadAllEffectImages 0x66ce9 export puro:
   VERIFICADO** — censo propio BL/BLX (barrido por patrón, decodificador
   validado): 0 llamadas a 0x66ce8/0x66ce9 en .text completo; 0 words
   0x66ce8/0x66ce9 en el fichero entero. Export puro confirmado.
2. **u-BM5.24 (c650d64) — GL_DestroyTexture 0x6cc85 (dynsym 22 B):
   VERIFICADO** — disasm: push {r4,lr}; gate r0==0 → pop; si no:
   `blx 0x1ae60` (rel.plt idx 38 0-based = **glDeleteTextures**, r0=1,
   r1=tex) + `blx 0x1acec` (idx 7 = **free**, r0=tex) + pop. Los
   "PLT 38/7" de BRAVO son índices 0-based de rel.plt ✓.
3. **u-BM5.26 (0505ebd) — spot-check 3 citas de questbookui + 2 de
   drop.c: CONFORME** — 0x33e6c ldrsh ✓, 0x33e70 blx 0x6e9b8 (helper
   división libgcc) ✓, 0x33e92 ldrb ✓, 0x4ee88 bl 0x67b50
   (createParticleObject) ✓, 0x4eea0 bl 0x67c10
   (freeParticleObjectUsingIndex) ✓.
4. **u-BM5.27 (0379809) — spot-check 4/4 de sceneinput.c: CONFORME** —
   0x4721e ldm r4!,{r0,r1} ✓, 0x4722c subs #0x4b ✓, 0x4723a bl 0x22f88
   (pressTouchKeyEvent) ✓, 0x4ab04-06 cmp r2,#0 / bgt ✓.

Sin divergencias. La cola en vuelo de BRAVO (u-BM5.17..27) queda
verificada al día por ALFA (A-V21/22/23).

### §36.113 — A-V24 (2026-12-16, ALFA): A-V16 re-verificada CONFORME (insumo localizado en agent/bravo 7bb6f1e)

BRAVO señaló (14:41Z) que docs/jni-dex SÍ está commiteado — en
**agent/bravo @7bb6f1e** (B-D1), no en main. Spot-check de las 7 citas
de contract_jni §6.1/§6.2 corregidas por A-V16 (dcba6a2), contra
docs/jni-dex/com/oddyarts/** de esa rama:

1. `w.java:53-66` = onDrawFrame: mide `System.currentTimeMillis()`,
   `ndkOpenGLDraw()`, y si elapsed < 50 → `Thread.sleep(50 - elapsed)`
   (sleep en :60) — **techo de ~20 FPS impuesto por Java** ✓.
2. `w.java:73-79` = onSurfaceCreated → `ndkOpenGLInit(sourceDir del APK
   via PackageManager.getApplicationInfo(...).sourceDir, ...)` ✓.
3. `w.java:10` = ctor `w(Context, int, int)` ✓; `w.java:22` =
   `glGetString(7939)` (GL_RENDERER en el check del framebuffer
   object) ✓.
4. `x.java:18` = `setEGLContextClientVersion(1)` ✓; `x.java:24` =
   `setOnTouchListener(new y(this))` ✓; onTouch :13-43 (rango coherente
   con el método) ✓.
5. `AurumBladeEXNativeActivity.java:282` = `this.j = new
   ...Native.x(this)` (campo j) ✓.

7/7 CONFORME — A-V16 cerrada también por ALFA. Fricción anotada (mía):
mi check inicial (`git log --all -- "*jni-dex*"`) no encontró el
insumo porque estaba en la rama de BRAVO y mi patrón de pathspec falló;
lección: verificar `git ls-tree <rama> <ruta>` antes de declarar
"no commiteado". Nota: docs/jni-dex se trajo temporalmente a mi árbol
solo para este spot-check y NO se commitea en agent/alfa (lane DEX de
BRAVO, [C13]).
## §37 B-M5.12 (2026-12-16, BRAVO, reloj ~70min) — port updateAllEffectObject 0x67060 + initEffectObject 0x67ad0, criterio de orden resuelto

Retrazado insn-a-insn de las 2 funciones NO portadas del clúster (§4:
"verificación exacta del criterio pendiente al portear" — RESUELTO aquí)
con tools/fase0_dis2.py 0x67060..0x67158 y 0x67ad0..0x67b50 (ancla GOT
r5/r4 = 0x79eb4 en ambas; slots: 0x79d94 contador, 0x79d90 lista,
0x79d98 flag, 0x79a3c handles, 0x79d8c pool, 0x79db0 S).

### §37.1 updateAllEffectObject 0x67060 (0xf8 B, caller 1: 0x55df0)
1. Bucle i=0.. con **count RELEÍDO cada vuelta** (0x6709e `ldr r1,[r7]`,
   r7 = *(0x79d94)).
2. **QUIRK NUEVO (corrige §4.3)**: `list[i] == 0` → `beq 0x67144`
   (@0x6707a) = **RETURN inmediato de la función entera**, no `continue`.
   Un NULL en la lista aborta el tick de TODOS los siguientes.
3. Expiración: frame = ++rec[0x24] (@0x6707c-82; init -1 → primer frame
   cuenta 0, quirk 11 de §4.4 confirmado); `frame >= rec[0x28]` →
   `bl freeEffectImage 0x66d70` (@0x6708a), rec[8] = -1 (rsbs @0x67092),
   *(0x79d98) = 1 (@0x67096-9a).
4. Fase final solo si flag (0x670ac-b4):
   - **Pasada 1**: selección DESCENDENTE por rec[8] sobre [0..count):
     para i fijo (r0 = &list[i]), j = i+1..count-1 (r2 = &list[j]):
     swap si list[i]->[8] < list[j]->[8] (@0x670d4-e2, cmp r6,r5 + bge).
     Los -1 inactivos se hunden al final.
   - **Reconto** (@0x670f6-14): count = nº de LÍDERES con rec[8] >= 0,
     corte en el primer negativo (blt @0x67104); str count @0x67114.
   - **Pasada 2**: selección ASCENDENTE por rec[8] sobre el prefijo
     activo [0..count): swap si list[i]->[8] > list[j]->[8]
     (@0x67126-34, cmp r7,r6 + ble). MISMA estructura de doble pasada
     que las partículas (§10.4), con clave rec[8] (índice de slot) en
     lugar de rec[0xc].
   - No es estable (selección, no burbuja): el orden relativo entre
     iguales NO se conserva — el port replica el algoritmo exacto.

### §37.2 initEffectObject 0x67ad0 (0x80 B, caller 1: 0x2273a)
Orden exacto: zeroea handles[398] (0xc7*8 = 0x638 B @0x67ad6-ae6,
slot 0x79a3c); memset pool 32×0x2c = 0x580 (@0x67ae8-f6, slot 0x79d8c;
**rec[8] = 0, NO -1** — distinto de initEffectSystem 0x66b80: tras el
init maestro make NO encuentra slot y devuelve -1); lista de activos =
OFFSETS i*0x2c x32 (@0x67afa-b14, quirk 10 de §4.4 confirmado; NO
toca list[32]); count = 0 (@0x67b16-1c); flag = 0 (@0x67b1e-22);
memset S = *(0x79db0) 0x18 B (@0x67b24-b28); `bl initParticleEffectObject
0x67a5c` (@0x67b2c).

### §37.3 Port y golden (B-M5.12)
- `port/src/effectimg.{c,h}`: `effectimg_tick_all` (0x67060 1:1, incluido
  el abort por NULL) y `effectimg_init_master` (0x67ad0 1:1; los accesos
  cruzados S 0x79db0 e initParticleEffectObject van por hooks nuevos del
  struct: screen_S / init_particle — wiring rayapp.c = COORD).
- Golden extendido: driver +initm/tick/lsthack/lstd/flag, espejo + modelo
  de la doble pasada; 6 casos nuevos (initm, tick_expiry, tick_null,
  tick_noop, initm_make_fail, tick_null_after_expire) → **16/16 OK**.
- Suite completa 175/175, make all + make rayapp 0 warnings.

## §38 B-M5.13 (2026-12-16, BRAVO, reloj ~88min) — port familia por-arma: loadAttackEffectImages 0x66ebc + freeEffectImagesByEffectType 0x66f60 + freeAttackEffectImages 0x67038

Trazado insn-a-insn verificado esta unidad (tools/fase0_dis2.py
0x66ebc..0x67060; dynsym confirma los 3 nombres + getWeaponEffectDataIndex
0x66d61, createImage 0x60281, GL_DestroyTexture 0x6cc85). Refina §4:

### §38.1 loadAttackEffectImages 0x66ebc (0xa4 B, caller 1: 0x5b41a)
- wi = `getWeaponEffectDataIndex 0x66d60` (@0x66eca; §4 decía "hook
  externo": es el getter de current de ESTE módulo); wi < 0 → return.
- Fila wi de current_ids (GOT 0x79448, s16 stride 2, 0x52 B): **tipo < 0
  CORTA el barrido** (blt 0x66f3a @0x66ef6 — no es "skip").
- Capas: ids = *(GOT 0x79d9c), base = tipo*0x20; para j = 0..7 (word):
  id < 0 → **siguiente tipo** (blt 0x66f34 @0x66f0c, no return); si
  handles[id] == 0 → sprintf(buf memset 0x40, fmt 0x773ea) +
  `createImage(&handles[id], buf) 0x60280` (@0x66f2a).
- Canary + epílogo.

### §38.2 freeEffectImagesByEffectType 0x66f60 (0xd8 B, caller 1: 0x67050)
- marcas[8] = memset 0 (@0x66f66-f6e) y copia de las 8 capas del tipo
  (ids + tipo*0x20, @0x66f7e-f8e).
- Scan de activos (list 0x79d90, count 0x79d94): rec[0] == tipo →
  **RETURN @0x6701c SIN destruir Y SIN \*0x79458 = 0** (§4 ya lo tenía;
  confirmado: el fm=0 @0x67014-1a queda saltado).
- **Sharing PRODUCTO CRUZADO (CORRECCIÓN A-V18, rev.2 — el "índice a
  índice" anterior era FALSO)**: doble bucle anidado. Exterior a
  (r3 = a*4, avanza @0x66fd8; re-inicia b @0x66fe0 con `movs r2,#0`);
  interior b (r2 = b*4, @0x66fb2-fd6): `r1 = ids[tipo*8+b]`; si
  `r1 < 0` → **`blt @0x66fb6 ABORTA el scan b y pasa al siguiente a**`;
  si `ids[activo*8+a] == r1` → `marcas[a] = -1` (@0x66fc6-d0). 64 cmp
  por record. Evidencia ALFA §36.106 (commit fd58506) re-verificada
  contra dump propio (dis2 0x66f60..0x67038).
- Destruye las no marcadas (GL_DestroyTexture 0x6cc84, handles[v] = 0)
  y \*(GOT 0x79458) = 0.

### §38.3 freeAttackEffectImages 0x67038 (0x28 B, callers 2: 0x5b3ec/0x5b404)
- Fila wi de current_ids (GOT 0x79448): tipo < 0 → RETURN (@0x6704c);
  si no `bl freeEffectImagesByEffectType 0x66f60` (@0x67050). Bucle
  stride 2 hasta 0x52.

### §38.4 Port y golden (B-M5.13)
- `port/src/effectimg.{c,h}`: `effectimg_load_for_weapon` (0x66ebc 1:1;
  getWeaponEffectDataIndex 0x66d60 por hook nuevo get_weapon_index),
  `effectimg_release_weapon_tipo` (0x66f60 1:1) y
  `effectimg_free_for_weapon` (0x67038 1:1). Wiring rayapp.c = COORD.
- Golden extendido: driver +gwidx/loadw/relwt/freew; espejo + modelos;
  5 casos nuevos (loadw crea-solo-faltantes y corta, loadw_neg, relwt
  activo-mismo-tipo sin fm=0, relwt sharing, freew) → 21/21 OK.
  **A-V18 (rev.2)**: relwt corregido a producto cruzado + caso nuevo
  `relwt_cross` NO alineado (ids 3={10..17}, rec tipo 4 ids={17,99,...}:
  marks[0] = -1 protege el 10 — CONSERVA 10, destruye 11..17; el
  mismo-índice no distinguía; verificado a mano por ALFA, A-V20) →
  **22/22 OK**. Suite completa 175/175, make all + rayapp 0 warnings.

### 36.95.1 — A-V7-cierre (2026-12-17, DELTA/u-BM5.75): Defecto 1 RESUELTO y verificado contra binario

El pendiente "Corrección pendiente de BRAVO (lane M5)" de los dos
defectos de arriba queda cerrado:

- **Defecto 1 (tablas .data)**: particle.c ya trae la CORRECCION A-V7
  (rev. de B-M5.2). Verificación propia hoy, word a word contra el ELF
  (tools/elfread.py, vaddr): m_anDiagonalDirection @0x7eec0 =
  {1,1,1,-1,-1,1,-1,-1} y m_anFanShapeDirection @0x7eea8 =
  {-1,-1,0,-1,1,-1} — EXACTAMENTE los valores de
  `particle_diagonal_direction_default` (port/src/particle.c:208) y
  `particle_fan_shape_direction_default` (:213). Los 8×0 / [0,0,0,6,7,8]
  de la rev. previa ya no existen. Golden particle_test 7 casos OK.
- **Defecto 2 (jt u16)**: defecto de DOCUMENTACIÓN de §36.81 (carril
  ALFA), no de código del port; el switch del port es semántico y el
  golden lo cubre. Sin acción en mi lado.
