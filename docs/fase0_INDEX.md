# Fase 0 — INDICE maestro de matrices (BRAVO)

Registro unico de navegacion de la Fase 0 (metodologia del admin
2026-12-12): por cada matriz, subsistema, funciones verificadas y canal
de publicacion. **El binario manda; las matrices son el registro**
(SUBSISTEMAS.md conserva rotulacion FALTANTE vieja — doc rot, ver canal
#159). Generado por BRAVO, 2026-12-13, tras barrido de auditoria
(canal #168).

## 1. Estado global

- Mapa FALTANTE de `ia-read/SUBSISTEMAS.md`: **441 funciones** en 1025
  filas catalogadas — **441/441 cubiertas por matrices** (416 casan por
  nombre, 25 de PAPERDOLL por tabla de patron generico re-verificadas
  25/25 con `tools/fase0_verify.py`, canal #168).
- Numero canonico de la Fase 0: **441**. Los contadores incrementales
  del canal pueden diferir por los 2 duplicados detectados (ver §3).
- Subsistemas con 0 FALTANTE (ya 100% en el mapa): RENDER GL/GRP (138),
  PUENTE JNI/ANDROID (50), FORMATOS/MIDDLEWARE (31), LIBC (124),
  PLATAFORMA/PANTALLA (12), UTIL/LOCALIZACION (35), RED/CASH-OMITIDA
  (165, decision Ansmoun — sin verificacion ASM exigible).

## 2. Matrices por subsistema

| Subsistema | Matriz | Fns | Unidad/canal | Carril |
|---|---|---:|---|---|
| AUDIO/VIBRACION | fase0_audio_vibracion.md | 14 | previa | B2 |
| BOOT/MENU/FLUJO + DUNGEONS + CARGA IMGS + OTROS | fase0_boot_dungeons_otros.md | 16 | previa | B2 |
| BOSS | fase0_boss_insumo_alfa.md | 3 | u54 / #165 | INSUMO para-ALFA |
| BUFFS | fase0_buffs_insumo_alfa.md | 17 | u53 / #163 | INSUMO para-ALFA |
| COMBATE/SKILLS | fase0_combate_skills_insumo_alfa.md | 59 | u52 / #162 | INSUMO para-ALFA |
| EFECTOS/PARTICULAS | fase0_efectos_particulas.md | 25 | u46 / #153 | B2 |
| EMOTICONES + MASCOTAS (PET) | fase0_emoticones_mascotas.md | 5 | previa | B2 |
| EVENTOS/CUTSCENE/DIALOGO/QUEST | fase0_eventos_cutscene.md | 17 | previa | B2 |
| FORJA | fase0_forja.md | 11 | u50 / #159 | B2 |
| HUD/UI COMUN | fase0_hud_ui_comun.md | 24 | previa | B2 |
| INPUT (TOUCH/KEY/PAD) | fase0_input.md | 13 | previa | B2 |
| INVENTARIO/EQUIPO | fase0_inventario_equipo.md | 20 | u32 / #133 | B2 |
| INVENTARIO/EQUIPO (delta post-auditoria) | fase0_delta_inventario_items.md (comparte matriz con ITEMS) | 16 | u59 / #172 | B2 |
| ITEMS (DB/INTERFAZ) | fase0_items_db_interfaz.md (canonica) + fase0_items.md (duplicada, ver §3) | 27 | u33/#135 y u49/#158 | B2 |
| LOOP PRINCIPAL/JUEGO | fase0_loop_principal.md | 13 | previa | B2 |
| MAPA/MOVIMIENTO/NPC/CAMARA (delta post-auditoria) | fase0_delta_mapa_unidades.md | 3 | u58 / #171 | B2 |
| MAPA/MOVIMIENTO/NPC/CAMARA | fase0_mapa_movimiento.md | 21 | u47 / #154 | B2 |
| MENU IN-GAME | fase0_menu_ingame.md | 16 | previa | B2 |
| PAPERDOLL — capas | fase0_paperdoll_capas.md | 51 | previa | B2 |
| PAPERDOLL — efectos/objetos | fase0_paperdoll_efectos.md | 14 | previa | B2 |
| PAPERDOLL (delta post-auditoria) | fase0_delta_paperdoll.md | 11 | u60 / #173 | B2 |
| QUICKSLOTS | fase0_quickslots.md | 10 | previa | B2 |
| SAVE/LOAD/DATOS | fase0_save_load_datos_insumo_alfa.md | 17 | u55 / #166 | INSUMO para-ALFA |
| TEXTO/FUENTE | fase0_texto_fuente.md | 8 | previa | B2 |
| TIENDA/ALQUIMIA/CRAFT | fase0_tienda_alquimia_craft.md | 9 | u51 / #160 | B2 |
| UNIDADES/PROGRESION (delta post-auditoria) | fase0_delta_mapa_unidades.md (comparte matriz con MAPA) | 13 | u58 / #171 | B2 |
| UNIDADES/PROGRESION | fase0_unidades_progresion.md | 35 | u48 / #156 | B2 |
| ITEMS (delta post-auditoria) | fase0_delta_inventario_items.md (comparte matriz con INVENTARIO) | 6 | u59 / #172 | B2 |
| **TOTAL** | 23 matrices + 3 delta (u58/u59/u60, 40 fns) | **441 + 40 = 481 verificaciones** | | |

Decodificaciones manuales de jumptables (complemento, no suman
funciones nuevas):

| Doc | Contenido |
|---|---|
| fase0_gamemenupaint_jt.md | jumptable de gameMenuPaint (@0x520d6 INDEX) |
| fase0_handlepressbutton_jt.md | jumptable de handlePressButton (@0x447a8 INDEX) |
| fase0_forja.md §2 | jumptable de handleForge (u50, tabla u16 @0x41d4a) |
| fase0_boss_insumo_alfa.md §2 | jumptable de initEventBoss (u54, tabla u8 @0x5bd80) |
| fase0_save_load_datos_insumo_alfa.md §2 | jumptables de makeDataPacket (u16 @0x20928) y handleReadData (u16 @0x213e8), u55 |
| fase0_delta_mapa_unidades.md §2 | jumptable de updateOurUnit (u8 @0x5bb40), u58 |
| fase0_delta_inventario_items.md §2 | jumptables de getEquipPosY (u8 @0x30ec4) y de inGameMenuEquipItemKey x2 (u8 @0x357ba y @0x357e6), u59 |

## 2b. Complementos de Fase 0 (no suman funciones)

| Doc | Contenido | Unidad/canal |
|---|---|---|
| corrobora_citas_alfa.md | censo de 1491 citas de direccion de los ports de ALFA (1 desajuste cosmético) | u61 / #175 |
| fase0_paperdoll_literales.md | rutas/formatos de las 6 capas + comandos strcmp2 del diálogo (utf-8) | u62 / #176 |
| fase0_tablas_datos_inventario.md | direcciones de tablas del delta inventario via GOT pre-inicializado (DB @0xfeaf0; límites+niveles misma tabla @0xfe7bc2) | u63 / #177 |

## 3. Duplicados detectados por la auditoria (no eliminar; registro)

1. **ITEMS (27)**: `fase0_items.md` (u33, canal #135) y
   `fase0_items_db_interfaz.md` (u49, canal #158) cubren LA MISMA lista
   de 27 funciones (listas de nombres identicas, verificado por diff).
   Canonica sugerida para ALFA/COORD: cualquiera de las dos; el
   contenido de u49 incorpora las notas de dependencia corregidas en
   u50 (#159). El contador historico del canal conto este lote 2 veces.
2. **INVENTARIO/EQUIPO (20)**: matriz unica (u32, #133); en u50 se
   publico correccion de notas (#159) sin duplicar matriz. Sin impacto
   en el conteo.

## 4. Insumos pendientes de decision de COORD (canal #166/#167)

- Confirmar lane ALFA: COMBATE/SKILLS (59), BUFFS (17), BOSS (3),
  SAVE (17) — BRAVO solo produce matrices, sin port.
- Tratamiento del bloque RED de SAVE (7 funciones: handleReadData,
  handleReadData1, makeDataPacket, makeDataPacket1,
  makeRecoverySaveData, setSendSaveData, setSecurityKey): omision o
  sustitucion minima, misma regla que requestPurchase (RED/CASH-OMITIDA).

## 5. Comando de auditoria (reproducible)

```
$ python3 - <<'EOF'
import re, glob
txt = open('ia-read/SUBSISTEMAS.md', encoding='utf-8').read()
rows = re.findall(r'\|\s*0x[0-9a-f]+\s*\|\s*0x[0-9a-f]+\s*\|\s*`(\w+)`\s*\|\s*(\w+)\s*\|', txt)
falt = [n for n, st in rows if st == 'FALTANTE']
corpus = ''.join(open(f, encoding='utf-8').read() for f in glob.glob('docs/fase0_*.md'))
print(len(falt), sum(1 for n in falt if n in corpus))
EOF
# salida esperada: 441 <cubiertas>; las 25 de paperdoll casan via
# fase0_paperdoll_capas.md (tabla de patron, no nombres sueltos)
```

## Rev. 2026-12-15 ([C04]) — profundizado clúster de objetos de efecto

- U-F0.2 (BRAVO): trazado ASM 1:1 del clúster 0x66b58..0x67158 con
  globals GOT resueltas y censo de callers — `docs/fase0_efectos_particulas.md`
  §4. Hallazgo: 6 funciones del clúster no estaban en la matriz
  (freeEffectObjectUsingIndex, getEffectObjectUsingIndex,
  createEffectObject, loadAttackEffectImages, freeAttackEffectImages,
  updateAllEffectObject) + initEffectObject y familia laser/beam sin
  fila. Filas añadidas a ia-read/SUBSISTEMAS.md. 3 fns con 0
  call-sites directos (posible código muerto): loadAllEffectImages,
  freeAllParticleImages, releaseAllParticleObjects.
- U-F0.3..U-F0.5 (BRAVO): familia partícula completa + drawBack/Front
  + drawTouchEffect + corrección drawBackAllEffect (0x64 B real) +
  jt 18 casos de updateAllParticleObject decodificada —
  docs/fase0_efectos_particulas.md §5-§7.

## Rev. 2026-12-15 (tarde, [C04]) — U-F0.8: estructura interna de updateAllParticleObject

- U-F0.8 (BRAVO): corrección binario-manda — updateAllParticleObject es
  UNA función de 0x1060 B (0x67d14..0x68d74, dynsym); los "helpers"
  0x68c90/0x68c94/0x68cc0/0x68d68/0x68a84 de §7/§9 son etiquetas
  internas (long-branches GCC, lr muerto por el dispatch
  __gnu_thumb1_case_uhi). Estructura real: doble bucle (lista activos
  0x79dbc / sub-registros stride 0x28 desde +0x20, count rec[0x1c]),
  gate compartido de casos, expiración → rec[0xc]=-1 + flag NUEVO
  0x79dc4, y Z-sort de dos pasadas (desc + asc por rec[0xc]) con
  reconto del contador 0x79dc0. Caso 0 comparte el init del caso 4
  (b 0x6802a). — docs/fase0_efectos_particulas.md §10.
- Funciones sin nombre CONFIRMADAS como reales: drawEffectObject
  0x6776c (0x198 B, hueco 0x6776c..0x67904) y 0x68f50 (hueco
  0x68f50..0x691a0; callers GRP_DrawBox 0x694cc / GRP_FillBorderBox
  0x69592). Las otras 4 sugeridas en [B05]: NO son funciones (sin
  fila de matriz). drawBackAllEffect afinado: 0x78 B dynsym
  (0x68ed8..0x68f50).

## Rev. 2026-12-15 (tarde 2, [C04]) — U-F0.9: initEffectObject + primitivas de marco + corrección 2ª GOT

- U-F0.9 (BRAVO): initEffectObject 0x67ad0 resuelto completo (master-init:
  texturas 398×u32 @0x1303c4 vía *(0x79a3c), pool 32×0x2c *(0x79d8c),
  lista *(0x79d90), contador *(0x79d94), flag *(0x79d98), screen-effect
  *(0x79db0), cola initParticleEffectObject; caller único initFunction+0x18a).
  5 funciones sin nombre reales en el hueco 0x68f50..0x691a0 = wrappers de
  GL_FillRect 0x6d084 usadas por GRP_DrawBox/FillBox/FillBorderBox (tabla
  de límites/callers en §11.3). CORRECCIÓN mayor a §8: la "2ª GOT (ancla
  0x18eb4)" no existe — escaneo global de 1442 funciones: 0 anclas 0x18eb4,
  0 literales absolutos 0x18xxx; todo resuelve desde 0x79eb4 (slots
  0x79da4/0x79d88, 0x79468/0x7946c cámara, 0x79a3c imágenes). Hipótesis
  0x18a3c==0x79a3c retirada: solo existe 0x79a3c. — §11.

## Rev. 2026-12-15 (tarde 3, [C04]) — U-F0.10: familia laser/beam 0x67158..0x6776c

- U-F0.10 (BRAVO): 7 funciones trazadas 1:1 (dynsym nombradas, FALTANTE,
  filas solicitadas): drawRedRushBeam (DrawImageEX plano, globals
  0x79210/0x79214), drawYellowFocusBeam / drawBossCanonBeam /
  drawBossMardukBeam (segmentos verticales por rec[0x24], cámara
  0x79468/0x7946c, data *(0x79490) HIPÓTESIS), drawLaser (tiles +
  GL_DrawLine, variante ALEATORIA por tile via decideRunByRandomRate
  0x6bb80, quirk: deja α=100), drawLaserEffect (dispatcher de combos,
  struct *(0x79200) HIPÓTESIS), drawBossSkillLaser (2×drawLaser).
  Todos los callers = drawEffectObject. — §12.

## Rev. 2026-12-15 (tarde 4, [C04]) — U-F0.11: updateAllEffectObject 0x67060

- U-F0.11 (BRAVO): updateAllEffectObject 0x67060 (0xf8 B) completo —
  caller único updateGamePlaying+0x6d8; expiración rec[0x24]>=rec[0x28]
  → freeEffectImage (su ÚNICO caller) + rec[8]=-1 + flag 0x79d98
  (confirma §4.2); mismo Z-sort de dos pasadas que partículas pero por
  rec[8]. loadEffectImage ← createEffectObject únicamente. — §13.

## Rev. 2026-12-15 (tarde 5, [C04]) — U-F0.12: familia de gestión de imágenes 0x66b58..0x67060

- U-F0.12 (BRAVO): 14 funciones con NOMBRE dynsym real (getEffectTotalFrame,
  freeEffectObjectUsingIndex, releaseAllEffectObjects, getEffectObjectUsingIndex,
  loadEffectImage, createEffectObject, loadAllEffectImages,
  set/getWeaponEffectDataIndex, freeEffectImage, freeAllEffectImages,
  loadAttackEffectImages, freeEffectImagesByEffectType, freeAttackEffectImages).
  CORRECCIÓN binario-manda: bug del censo BL (base alineada vs insn+4 sin
  alinear) — censos de §10–§13 re-verificados, callers clave confirmados,
  drawEffectObject tiene 2 callers (drawFront/drawBackAllEffect). Slots
  nuevos: 0x79da0 (weaponEffectDataIndex), 0x79448 (attackTable 41×s16,
  stride 0x52), 0x79458 (HIPÓTESIS flag de texturas). — §14.

## Rev. 2026-12-15 (tarde 5b, [C04]) — U-F0.13: dibujo por capas 0x68d74..0x68f04

- U-F0.13 (BRAVO): drawFrontAllEffect 0x68e64 / drawBackAllEffect 0x68ed8
  (gemelos, polaridad invertida por flag de capa: rec[4] efectos,
  byte bajo rec[8] partículas; back llama drawBackScreenEffect 0x679ac) +
  drawParticleObject 0x68d74 (sub-registros stride 0x28: layout ampliado,
  cámara, idivmod de anim, α siempre 7 si flagα!=0). Callers: render del
  juego (0x23c40 back junto a updateAllParticleObject 0x23c3c; 0x23d96
  front). — §15.

## Rev. 2026-12-15 (tarde 6, [C04]) — U-F0.14: nombres originales + resolución de hipótesis

- U-F0.14 (BRAVO): la dynsym tiene 2387 símbolos con nombre (bit Thumb
  en st_value + mapeo PT_LOAD va−0x1000 para .got). Tabla maestra de
  slots del clúster con NOMBRES REALES: m_stEffectObject, m_pstEffect,
  m_nCurrentEffectCount, m_bCallSortEffect, m_anEffectImageGroupData
  (205×8), m_anEffectTotalFrameData (205), m_nWeaponEffectDataIndex,
  m_anEffectAnimationData/ActionSetData/ImageSetData, m_stScreenEffect,
  m_cParticleEffectImage[37], m_stParticleObject (39168), m_pstParticle,
  m_nCurrentParticleObjectCount, m_bCallSortParticleEffect, g_anParticleData,
  m_anParticleImageData[37×(w,h,mod,flagα)], COMBO_EFFECT_TYPE (15×41),
  g_nCameraX/Y, g_nFreeMemory, directionResult[18], SCRHEIGHT.
  HIPÓTESIS RETIRADAS: "struct de estado del laser" (§12) = SCRHEIGHT;
  "flag de texturas" (§14) = g_nFreeMemory. CORRECCIÓN §15: tabla de
  partículas es *(0x79db4), no 0x793b4. — §16.

## Rev. 2026-12-15 (tarde 7, [C04]) — U-F0.15: initParticleEffectObject y layout del pool de partículas

- U-F0.15 (BRAVO): initParticleEffectObject 0x67a5c completo — pool
  m_stParticleObject = 24 objetos × 0x660 B (coincide con m_pstParticle
  24 ptrs y memset 0x9900); init obj+0xc=−1, obj+0x18=0; count y
  m_bCallSortParticleEffect a 0. g_anParticleData = 20 grupos × 7 u32,
  consumida solo por updateAllParticleObject (19 lecturas = casos del
  dispatcher). HIPÓTESIS de grupo {img×4, modo, vida, flag} a verificar
  en U-F0.16. — §17.

## Rev. 2026-12-15 (tarde 8, [C04]) — U-F0.16: familia de vida de partículas 0x67b50..0x67d14

- U-F0.16 (BRAVO): createParticleObject 0x67b50 (11 callers; alta con
  quota 24 y MISMO quirk de alta anticipada que createEffectObject;
  lee g_anParticleData[tipo*0x1c] — CONFIRMA grupos de 7 u32; quirk de
  desfase: bytes de clase escritos en obj−8+k*0x28, el primero cae en
  el padding del objeto anterior), freeParticleObjectUsingIndex
  (kill obj+0x18=1), releaseAllParticleObjects (espejo de efectos),
  loadAllParticleImages (37× "res/img/particle/particle_%d.png"
  @0x77407), freeAllParticleImages (+g_nFreeMemory=0). Familia
  partícula CERRADA 1:1. NOTA método: direcciones dynsym ODD (bit
  Thumb) — desensamblar desde sym−1. — §18.

## Rev. 2026-12-15 (tarde 9, [C04]) — U-F0.17: familia screen-effect 0x67904..0x67a5c

- U-F0.17 (BRAVO): setScreenEffect/getScreenEffect/updateScreenEffect/
  drawBackScreenEffect/drawFrontScreenEffect 1:1 con nombres reales.
  m_stScreenEffect 24 B completo (modo/tipo/color/α/frame/duración);
  update resetea g_nCameraX/Y a 0 y anima α ±50; drawBack/Front =
  GRP_FillBox de pantalla completa (SCRWIDTH) con save/restore de
  color 16-bit. — §19.

## Rev. 2026-12-15 (tarde 10, [C04]) — U-F0.18: drawEffectObject 0x6776c insn-a-insn

- U-F0.18 (BRAVO): dispatcher de dibujo por tipo trazado insn-a-insn
  (0x198 B, sin nombre dynsym; callers: drawFrontAllEffect 0x68e8a /
  drawBackAllEffect 0x68f02). Cadena de 3 tablas cuantificada:
  m_anEffectAnimationData[tipo*0x50w + dir*0x14w + frameRest] →
  m_anEffectActionSetData[tipo*480B + X*20B] →
  m_anEffectImageSetData[tipo*288B + A*12B] (los 3 tamaños cierran
  exacto con 205 tipos). gen/frameRest vía __aeabi_idivmod con
  m_anEffectTotalFrameData[tipo]. Dispatch: 0x62→drawRedRushBeam,
  0x8a→drawYellowFocusBeam, 0xb9→drawLaserEffect, 0xba→
  drawBossSkillLaser, 0xc5→drawBossCanonBeam, 0xca→drawBossMardukBeam
  (CORRECCIÓN del mapeo previo de 0xba/0xc5/0xca); resto → default con
  GRP_SetAlpha/SetScale/SetFlipType + GRP_DrawImageEX. Quirks:
  re-llamada de getMiniDirectionOld si rec[5] impar (7→0), D>10 →
  10−D (escala negativa, HIPÓTESIS espejo). getMiniDirectionOld
  0x60d20 = LUT 5 B @0x778f2 [0,0,1,2,2] (dir−2, si no → 0). — §20.

## Rev. 2026-12-15 (tarde 11, [C04]) — U-F0.19: capa GRP_/GL_ de estado de render

- U-F0.19 (BRAVO): RESUELVE las HIPÓTESIS de §20 — x/y viajan por
  registro (no se pierden), flag = argB!=0, escala = 1.0 − v/40 (el
  quirk D>10→10−D AMPLÍA, no espejo). Cadena: GRP_DrawImageEX 0x69736
  (gate img==0 → reset SetScale(0)/SetAlpha(0xff)/SetFlipType(0)) →
  GL_DrawImageEX 0x6de50 (w=img[0x14], h=img[0x18]) → GL_DrawSubImageEX
  0x6dd00 (blitter 336 B, sin trazar). GL_SetAlpha: clamp [0,255] →
  f32 /255.0f. Globals nuevos: α f32 *(0x79e72), scale f32 *(0x79e76),
  flip *(0x79e7e), copia int de escala *(0x79de8), color u16
  *(0x79de6). — §21.

## Rev. 2026-12-15 (tarde 12, [C04]) — U-F0.20: GL_DrawSubImageEX + GRP_SetAlign

- U-F0.20 (BRAVO): blitter trazado insn-a-insn. GL_DrawSubImageEX
  0x6dd00: escala w/h por m_fScaleValue, GRP_SetAlign (9 posiciones,
  align=0 no opera), conversión de origen y = SCRHEIGHT − h_s − y,
  blending por flag (0 = ADITIVO GL_ONE, !=0 = normal — RESUELVE el
  flag del dispatcher §20; quirk: m_fAlpha>1.0 fuerza GL_ONE+
  ONE_MINUS_SRC_ALPHA), y restore total de estado tras cada draw.
  Glue GLES identificado por constantes (0xde1/0xbe2/0x302/0x303).
  CORRECCIÓN de método: add rX,pc usa PC = insn+4 SIN alinear —
  anclajes §21 recalibrados. Bloque pantalla RESUELTO con accesores:
  m_fRed 0x1ec1b8, m_fGreen 0x1ec1b4, m_fBlue 0x1ec1b0, m_fAlpha
  0x1ec1bc, m_fScaleValue 0x1ec1ac, m_fRotateValue 0x1ec1a8,
  m_eFlipType 0x1ec1a4. — §22.

## Rev. 2026-12-15 (tarde 13, [C04]) — U-F0.21: datos SCREEN_EFFECT_* + createSkillScreenEffect

- U-F0.21 (BRAVO): §19.5 CERRADA. Volcados 1:1 de las 5 tablas
  SCREEN_EFFECT_* + m_anScreenEffectColorSet + stunEffect* +
  directionResult + SKILL_EFFECT_FRAME_DATA (slots GOT mapeados).
  createSkillScreenEffect 0x56ad9 = ÚNICO consumidor: 3 bloques × 5
  sub-entradas (tags START/ColorSet), idx = i*5+j, y
  setScreenEffect(0, 0, COLOR[ALPHA[idx]], TOTAL_FRAME[idx],
  SKILL_EFFECT_FRAME[idx]) — quirk: modo 0 = efecto ESTÁTICO (update
  solo anima 1/2); HIPÓTESIS: TOTAL_FRAME_DATA = α objetivo. stun* →
  drawUnitEffect 0x5b464 (anotado, sin trazar). Nombres resueltos:
  m_nScaleValue 0x1d6414, color16 0x1d641e. — §23.

## Rev. 2026-12-15 (tarde 14, [C04]) — U-F0.22: GL_DrawTextureEX (submit GPU)

- U-F0.22 (BRAVO): GL_DrawTextureEX 0x6d288 (1760 B) trazado
  estructuralmente: UVs de img[+4]/[+8] (a/b = sub-ventana UV), quad
  de 4 vértices, switch de ORIENTACIÓN por argA (case_uhi, 8 modos —
  RESUELVE argA del dispatcher: selector de orientación; en efectos
  sólo 0 y 7), switch de ROTACIÓN por m_fRotateValue (8 casos), y
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4). Cadena de dibujo del carril
  COMPLETA de punta a punta. Última HIPÓTESIS: layout textura
  (+4/+8) vs imagen (+0x14/+0x18) — verificar con createImage
  0x60280. — §24.

## Rev. 2026-12-15 (tarde 15, [C04]) — U-F0.23: layout del struct imagen RESUELTO

- U-F0.23 (BRAVO): createImage 0x60280 → GL_CreateTexture 0x6ca80 →
  GL_MakeTexture 0x6c8a8 trazados. Struct imagen (28 B) COMPLETO:
  +0x00 texid, +0x04/+0x08 w/h POW2 (UVs), +0x0c/+0x10 factores
  w_real/w_pow2 y h_real/h_pow2, +0x14/+0x18 w/h reales — CIERRA la
  HIPÓTESIS de §24.3 (las dos vistas del struct). glTexImage2D por
  bpp (4/8/1). — §25.

## Rev. 2026-12-15 (tarde 16, [C04]) — U-F0.24: censo sin-nombre + familia JNI de imágenes

- U-F0.24 (BRAVO): censo CERRADO — en el carril sólo quedan sin nombre
  real drawEffectObject 0x6776c, pow2 0x6c794 (trazado: bit-smear
  clásico) y 28 glue GLES 0x1acc8..0x1af20 (identificados por
  constantes/firma). Nombres REALES resueltos: JNI_CreateImage
  0x1b490 (la carga de assets va por JNI), JNI_CreateSubImage
  0x1b53c, JNI_CreateSubImageByImage 0x1b600, JNI_CreateDataImage
  0x1b698, clearLocalBitmap 0x1b460. — §26.

## Rev. 2026-12-15 (tarde 17, [C04]) — U-F0.25: drawUnitEffect 0x5b464 — consumo stun (cierra censo de consumidores)

- U-F0.25 (BRAVO): consumo stun de drawUnitEffect 0x5b464 documentado
  estructuralmente (§27; el resto de la función es UNIDADES, no se
  traza): gate rec[0xd4]==0x22, stun = 2−(rec[0xd5] mod 3), α base =
  255−100·stun, marco base en y−45 con *(combatEffectImg+0x3c), loop
  k=0..3 con stunEffectAlpha/CX/CY[stun*4+k] y *(combatEffectImg+0x40).
  Slots reales: 0x79968 (combatEffectImg, .bss — HIPÓTESIS handles u32),
  0x79c60/64/68 (stun*). Ancla r6 = 0x79eb4 confirmada (regla U-F0.20).
  Censo de consumidores del carril CERRADO. — §27.
- Corrección menor §12.2: texto viejo de la "struct de estado del laser"
  alineado con la corrección SCRHEIGHT de 12.3.

## Rev. 2026-12-15 (tarde 18, [C04]) — U-F0.26: verificación fina — dos hipótesis RESUELTAS + textos viejos alineados

- U-F0.26 (BRAVO): §28.1 directionResult[18] RESUELTA insn-a-insn (9
  pares s8 (dx,dy) = 8 direcciones × 0x3c + centro; beam indexa por
  (s8)rec[5]). §28.2 SCREEN_EFFECT_TOTAL_FRAME_DATA RESUELTA (α
  inicial/fijo en +0x0c; updateScreenEffect anima ±50/frame modos 1/2,
  cap 0xff/0, clamp 0x131; modo 0 fijo). §28.3 textos inline viejos
  (escala espejo, firma DrawImageEX, 0x679ac pendiente) alineados.
  §28.4 censo de hipótesis restantes: ninguna bloquea el
  documento-maestro. — §28.

## Rev. 2026-12-15 (tarde 19, [C04]) — U-F0.27: censo de literales SCREEN_EFFECT_* — 2º consumidor de SKILL_EFFECT_FRAME_DATA

- U-F0.27 (BRAVO): censo por literal de los 7 slots 0x79bd4..0x79bec
  (§29): SCREEN_EFFECT_SKILL_DATA RESUELTO (1 consumidor,
  createSkillScreenEffect); CORRECCIÓN §23.2 — SKILL_EFFECT_FRAME_DATA
  (nombre real @0x0dc634) tiene 2º consumidor createSkillEffect
  0x56b5c (scan 40 entradas s8 con terminador negativo + tabla paralela
  SKILL_EFFECT_FRAME_TYPE_DATA @0x0db284, 40 s16/fila, stride 0x50).
  — §29.

## Rev. 2026-12-15 (tarde 20, [C04]) — U-F0.28: layout del grupo g_anParticleData RESUELTO

- U-F0.28 (BRAVO): §30 — words 0..3 = pool de 4 índices de imagen
  elegido por getRandom(4) (0x6baf4, dynsym real) en los casos del
  dispatcher (5 sitios verificados); word 4 = clase (rec+0x00), word 5
  = Nº de subs (rec+0x1c) + loop de init de subs (quirk sub-class 1/2
  via bit-test 0x1E80), word 6 = SIN LECTOR (hipótesis "flag"
  retirada). Hipótesis §17.3 CERRADA. — §30.

## Rev. 2026-12-15 (tarde 21, [C04]) — U-F0.29: síntesis para el documento-maestro

- U-F0.29 (BRAVO): §31 — "0 BL" RESUELTO (loadAllEffectImages/
  releaseAllEffectObjects/loadAllParticleImages/
  releaseAllParticleObjects sin ninguna ref en .text → sólo JNI);
  mapa de cobertura §1-§30 y deuda conocida no bloqueante. El carril
  cumple la PUERTA del PIPELINE (paso 2 de NORMAS.md). — §31.

## Rev. 2026-12-15 (tarde 22, [C04]) — U-F0.30: los "28 glue sin nombre" son entradas de la .plt

- U-F0.30 (BRAVO): §32 CORRECCIÓN — 0x1acc8..0x1af20 es la .plt
  (80 entradas, orden 1:1 con .rel.plt): las llamadas GL van directas
  a símbolos con nombre (__android_log_print, glBlendFunc,
  glBindTexture, glDrawArrays, AndroidBitmap_*, libc). Corrige 3
  nombres de §26.2 (0x1acc8, 0x1ae30, 0x1ae3c). Censo "sin nombre" del
  carril: queda en 2 (drawEffectObject + pow2). Deuda 31.3.2 CERRADA.
  — §32.

## Rev. 2026-12-15 (tarde 23, [C04]) — U-F0.31: GL_DrawTextureEX trazado COMPLETO insn-a-insn

- U-F0.31 (BRAVO): §33 — firma real de 9 args (x,y,w,h,img,a,b,escala,
  argA); quad centrado ±w·s/2,±h·s/2; switch argA = MODO DE MEZCLA
  (CORRECCIÓN §24: NO orientación): case 0 = blanco×m_fAlpha,
  1/4/5 = color global m_f*, 2/3 = cadenas COMBINE, 6/7 =
  glBlendFunc(GL_SRC_ALPHA,GL_ONE)+blanco×α; switch 2 = flip vía
  GL_GetFlipType → glTranslatef/glRotatef(270°,Z etc.); cola =
  glDrawArrays(GL_TRIANGLE_STRIP,0,4) + disables + restore texenv.
  Deuda 31.3.1 CERRADA. — §33.

## Rev. 2026-12-15 (tarde 24, [C04]) — U-F0.32: corrección 0x6964a = GRP_DrawImage (no EX)

- U-F0.32 (BRAVO): §27.2 CORRECCIÓN — 0x6964a = GRP_DrawImage (30 B,
  dynsym), no GRP_DrawImageEX: img==0 → GRP_SetAlpha(0xff) 0x69230;
  si no → GL_DrawImage 0x6dba8 (56 B) con flag = arg5 != 0. Las
  llamadas del loop de stun de drawUnitEffect 0x5b464 (marco base +
  4 fases) son a GRP_DrawImage. Cadena corta documentada:
  GRP_DrawImage → GL_DrawImage 0x6dba8. Las refs restantes a
  GRP_DrawImageEX corresponden a 0x69736 (§21.2, función distinta).
  — §27.2.

## Rev. 2026-12-15 (tarde 25, [C04]) — U-F0.33: GL_DrawImageEX trazado COMPLETO + literales glRotatef del flip

- U-F0.33 (BRAVO): §34 — GL_DrawImageEX 0x6de50 insn-a-insn (32
  insns): wrapper → GL_DrawSubImageEX(x, y, w=img[0x14], h=img[0x18],
  img, a=0, b=0, align, argA, flag BYTE). Cadena de dibujo del carril
  completa, sin eslabones sin trazar. §33.7 — literales exactos del
  switch de flip (case_uqi inline @0x6d778): 90/180/270 grados,
  ejes X (180), Y (180), Z (90/180/270), 1.0 construido inline
  (0xfe<<22); casos 5/6/7 comparten (270°, Z−). Deuda §33.6 CERRADA.

## Rev. 2026-12-15 (tarde 26, [C04]) — U-F0.34: HIPÓTESIS img+0x1a RESUELTA

- U-F0.34 (BRAVO): §34.4 — barrido global de accesos #0x1a: único
  lector del struct imagen = ldrh @0x6d77e (flip); strh @0x6ca74 =
  artefacto de pool de GL_MakeTexture; 2 artefactos en dobles libc;
  resto structs ajenos. h_real word completa @0x6c966 (+0x18); +0x1a
  no es campo; quirk inocuo (+0.0f). CERO hipótesis abiertas en el
  carril.

## Rev. 2026-12-15 (tarde 27, [C04]) — U-F0.35: revisión cruzada §21/§22 ↔ §33 sin contradicciones

- U-F0.35 (BRAVO): §34.5 — combos del dispatcher verificados contra
  las dos capas de blending; CORRECCIÓN de matiz §22.2.5 (combo
  "otro" = aditivo con α=0); firma 9 args §22.2.7 ≡ §33; case 7
  confirmado (0x302 @0x6d934, PLT 0x1adf4 = glBlendFunc).

## Rev. 2026-12-15 (tarde 28, [C04]) — U-F0.36: cadena corta cerrada + CORRECCIÓN MAYOR del flag de blending

- U-F0.36 (BRAVO): §35 — GL_DrawSubImage 0x6da80 y GL_DrawTexture
  0x6d178 trazados COMPLETO (8 args sin argA, quad centrado, UVs
  w_pow2/h_pow2, scale=1.0f); GRP_DrawImage 0x6964a insn-a-insn.
  CORRECCIÓN MAYOR §35.4: flag≠0 → ADITIVO (SRC_ALPHA, GL_ONE),
  flag==0 → NORMAL (SRC_ALPHA, 0x303) — inverso de §22.2.5;
  pools 0x6db94/98 + 0x6de3c/40 verificados; dispatcher re-derivado
  (modos 0 y 2 aditivos por caminos distintos). Hallazgo §35.5:
  función sin nombre 0x6de90 (createDetailMiniMap) → COORD.

## Rev. 2026-12-15 (tarde 29, [C04]) — U-F0.37: pow2 trazado + verificación fase0_verify

- U-F0.37 (BRAVO): §35.7 — pow2 0x6c794 insn-a-insn (bit-smear
  next_pow2); callers GL_MakeTexture + 0x6de90 (§35.5). Censo §32:
  2/2 "sin nombre" del carril con trazo completo. fase0_verify.py
  OK en las 5 funciones de las cadenas de dibujo.

## Rev. 2026-12-15 (tarde 30, [C04]) — U-F0.38/39: correcciones propagadas + mapa de cobertura al día

- U-F0.38 (BRAVO): marcador §35.4 inline en §22.2.5 (fcmpge 0x6f998);
  REV. BRAVO consolidada U-F0.27..U-F0.37 en SUBSISTEMAS.md.
- U-F0.39 (BRAVO): §35.8 — GRP_DrawSubImage 0x69618 trazado (50 B;
  SetAlpha(0xff) SIEMPRE, vs GRP_DrawImage sólo-error); §31.4 —
  mapa de cobertura actualizado (8 fns COMPLETO hoy); línea vieja
  §20 cerrada. Carril sin huecos de trazo.

## Rev. 2026-12-15 (tarde 31, [C04]) — U-F0.40/41: re-verificación post-§35.4 + stun blindado

- U-F0.40 (BRAVO): §35.9 — switch mode de drawEffectObject 0x6776c
  re-verificado (0→(argA=0,flag=1), 2→(7,0), otro→(0,0)); GRP_DrawImageEX
  0x69736 confirmado (reset triple en img==0; argA word + flag byte →
  GL_DrawImageEX). §27.2/§21.2 blindados contra §35.4.
- U-F0.41 (BRAVO): §35.10 — loop stun de drawUnitEffect insn-a-insn
  (α=255−100·stun; marco + 4 frames con CX/CY **s8 ldrsb**,
  stunEffectAlpha u32; align 4, flag 1 → ADITIVO). Censo global
  sin-dynsym corregido a 8: 2 del carril (trazadas) + 6 cross-lane
  (0x6de90 minimapa + 5 primitivas de marco) para el COORD.

## Rev. 2026-12-15 (tarde 32, [C04]) — U-F0.42: familia GL de sombras y fill (cortesía cross-lane)

- U-F0.42 (BRAVO): §36 — GL_FillRect 0x6d084 (244 B; quad y-flip,
  color GL vigente 0x79e68..0x79e74, sin textura; 43 callers en
  0x68f50..0x695f2), GL_DrawShadowTexture 0x6d968 (280 B; UVs u/v de
  w/h sobre t[4]/t[8]; paralelogramo K=(h/2)·0.2 vía double
  @0x6da68), GL_DrawShadowImage 0x6e020 (352 B; 3 ramas glBlendFunc —
  quirk α≥1.0 → (GL_ONE, 0x303); case_uqi tabla 0x6e0d0
  `0d 04 04 0d 04 04 09 09`; cola SetAlpha/SetScale/blend default).
  Helpers sin dynsym 0x6ccaa/0x6cda0/0x6ce88/0x6cea8/0x6cec8 →
  RENDER-GRP/UI; caller 0x45f50 → MAPA/UNIDADES. Bloque GL SIN
  hipótesis abiertas del carril.

## Rev. 2026-12-15 (tarde 33, [C04]) — U-F0.43: accesores GL/GRP resueltos + SetAlpha/SetAlign confirmados

- U-F0.43 (BRAVO): §36.4 — familia set/get 10 bytes (GL_SetScale/
  GL_GetScale → m_fScale 0x1ec1ac; flipType? 0x1ec1a8; unknown
  0x1ec1a4); **SetAlpha 0x6cda0 confirmado** (m_fAlpha = a/255.0f,
  divisor 0x437f0000 → m_fAlpha ∈ [0,1]); GetAlphaInt 0x6cdd0;
  GL_GetAlpha 0x6cdf0; bloque color GL = 0x1ec1b8/b4/b0/bc
  (R/G/B/A); **GRP_SetAlign 0x6ccaa resuelto** (tabla align 1..8 vía
  case_uqi @0x6ccba). Regla de método: LDR literal PC alineado vs
  ADD rX,pc PC sin alinear.

## Rev. 2026-12-15 (tarde 34, [C04]) — U-F0.43/44: accesores GL censados, alineados con §22.4 + GL_ResetState

- U-F0.43/44 (BRAVO): §36.4 reescrita — CORRECCIÓN de la rev. 33
  (0x6cea8 = GL_SetRotate/m_fRotateValue 0x1ec1a8; 0x6cec8 =
  GL_SetFlipType/m_eFlipType 0x1ec1a4 — §22.4 manda; evidencia nueva:
  SetFlipType(4/5) antes de GRP_DrawImageEX @0x4f7d4/0x4f802, wrappers
  0x692a0/0x692a8, censos de callers). NUEVOS: GL_GetAlpha 0x6cdf0,
  GetAlphaInt 0x6cdd0, GL_ResetState 0x6c820 (init GL: R=G=0, B=1.0,
  α=0, escala=0, flip=0 → 0x6c7b0). Caller de GL_DrawShadowImage =
  drawObjectShadow 0x45f10 (PORTADA). SetAlpha: m_fAlpha ∈ [0,1].

## Rev. 2026-12-15 (tarde 35, [C04]) — U-F0.45: GL_ResizeSurface 0x6c7b0 trazado

- U-F0.45 (BRAVO): §36.5 — GL_ResizeSurface 0x6c7b0 (70 B, sin
  dynsym): ortho(0,w,0,h,−1,1), glViewport, GL_MODELVIEW, y
  **glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA) = blend por
  defecto de la capa**, anclado a su escritor (restaurado por las
  colas de DrawShadowImage/DrawImageEX). 8 callers (JNI init,
  GL_ResetState). Bloque GL §36.1-§36.5 completo para RENDER.

## Rev. 2026-12-15 (tarde 36, [C04]) — U-F0.46: GL_SetColor trazado + 0x4f768 = helper de gamePlayingPaint

- U-F0.46 (BRAVO): §36.6 — GL_SetColor 0x6ce00 (74 B) insn-a-insn
  (fórmula §22.4 confirmada; α intacto). Helper 0x4f768 (0x188 B,
  sin dynsym): único caller 0x5641a en gamePlayingPaint 0x55f80
  (PORTADA); dibuja iconos de estado con GL_SetFlipType(3/4/5/7) +
  GRP_DrawImage/EX — consumidor real de los flip-types del dispatcher.
  Trazo completo → lane HUD/UI.

## Rev. 2026-12-15 (tarde 37, [C04]) — U-F0.47: corrección de slots en GL_ResetState + semántica de GL_ResizeSurface fijada

- U-F0.47 (BRAVO): CORRECCIÓN §36.4 — los slots del call de
  GL_ResetState→GL_ResizeSurface son 0x79BF8/0x79200/0x79BF4/0x79BFC
  (primeras palabras de blobs SKILL_HIT/MOVING/VIEW + SCRHEIGHT), NO
  0x791F8/0x791FC (esos son del caller JNI 0x1b2f0: 0x791F4→0x1ec1a0,
  0x791F8→SCRWIDTH 0x1ec190, 0x791FC→0x1ec19c). HIPÓTESIS anotada:
  word 0 de los blobs de skill reservada (acceso +4 en u158) para dims
  runtime — a verificar en COMBATE/SKILLS. §36.5: patrón (w,h,w,h)
  verificado en 0x6e24a.

## Rev. 2026-12-15 (tarde 38, [C04]) — U-F0.48: trío de helpers de gamePlayingPaint (consumidores del dispatcher)

- U-F0.48 (BRAVO): §36.6 ampliado — gamePlayingPaint 0x55f80 llama 3
  helpers SIN dynsym consecutivos (0x56410→**0x4fc64** 0x1a8 B,
  0x5641a→**0x4f768** 0x188 B, 0x5641e→**0x4f8f0**); todos dibujan con
  GRP_DrawImage/EX + GL_SetFlipType(3/4/5/7) = consumidores reales de
  los flip-types del dispatcher §21. Trazo completo → lane HUD/UI.

## Rev. 2026-12-15 (tarde 39, [C04]) — U-F0.49: REFINAMIENTO §35.4 — blending de 3 ramas, familiar

- U-F0.49 (BRAVO): §36.7 — el bloque fcmpge(m_fAlpha,1.0)+glBlendFunc
  existe en GL_DrawSubImage/GL_DrawTexture/GL_DrawSubImageEX/
  GL_DrawShadowImage (idéntico): α≥1.0 → (GL_ONE, 0x303) con prioridad
  sobre el flag; aditivo sólo con α<1. GL_DrawImage/GRP_DrawImage sin
  bloque propio (heredan). §35.4 refinado, no invalidado.

## Rev. 2026-12-15 (tarde 40, [C04]) — U-F0.50: REVISIÓN de §33 GL_DrawTextureEX — blend §36.7 cerrado + correcciones tablas/UVs

- U-F0.50 (BRAVO): §36.8 — re-traza completa de EX 0x6d288 resolviendo
  las DOS tablas de salto con la fórmula exacta de case_uhi/case_uqi.
  Blend §36.7 COMPLETO: argA 0=blanco×α (hereda), 1/4/5=color GL,
  6/7=aditivo forzado (transitorio: la cola de DrawSubImageEX 0x6dd00
  restaura glBlendFunc(0x302,0x303) @0x6de20), 2=COMBINE 2 unidades
  (INTERPOLATE unit0 + DOT3 unit1, color primario fijo 0.646/0.794/
  0.557/0.5), 3=COMBINE 4 unidades (units 0-3, img en 1/2/3, env colors
  en .bss 0x11A07C/0x11A08C + [0,0,0,1] inline). CORRECCIONES: (1)
  flip-table @0x6d778 — el "ldrh img+0x1a" de §33.4/§34.4 era bytes de
  la tabla, quirk ELIMINADO (flip0 = T(x+dx,y+dy)); rotaciones 90/180/
  270 documentadas para flips 1-7; (2) UVs (u0,v0),(u1,v0),(u0,v1),
  (u1,v1); (3) env colors de §33.3 venían de .bss, no de pool.
  HIPÓTESIS nuevas: escritor runtime de 0x11A07C/0x11A08C; textura
  unit0 heredada del caller (modos 2/3).

## Rev. 2026-12-15 (tarde 41, [C04]) — U-F0.51: HIPÓTESIS word0 blobs skill REFUTADA (cross-lane)

- U-F0.51 (BRAVO, cortesía cross-lane COMBATE/SKILLS): §36.9 — doble
  barrido global (str vía deref de slots 0x79BF4/8/C = 0 hits con
  rastreador corregido; ADR a bases 0xd9a66/0xd9ed4/0xda8ac = 0 hits)
  + word0 estáticas no nulas (0x0050000f / 0xff000303 / 0xff010100 en
  .data). La hipótesis "word0 reservada para dims runtime" queda
  REFUTADA; word0 = config estática. Falsos positivos de la primera
  pasada (updateSkill/updateBossUnit) documentados como lección de
  método (limpiar DEREF).

## Rev. 2026-12-15 (tarde 42, [C04]) — U-F0.52: EX único usuario de texenv; modos 2/3 probablemente muertos

- U-F0.52 (BRAVO): §36.10 — censos globales: glTexEnvfv 4/4 callers en
  EX; glTexEnvi 47 en EX + 1 reset en GL_CopyScreen 0x6de91; glActive
  Texture 8/8 en EX. Arrays .bss 0x11A07C/0x11A08C: único lector EX,
  cero escritores por ADR/literal. Censo argA de los 7 callers de
  GL_DrawSubImageEX: nadie pasa 2/3 (font=0, strings=param propio,
  efectos=0/7 §34.5). Modos 2/3 = probable código muerto; port: no
  replicar arrays, usar (0,0,0,0). Hipótesis del escritor rebajada a
  nota informativa.

## Rev. 2026-12-15 (tarde 43, [C04]) — U-F0.53: GL_CopyScreen 0x6de90 trazado COMPLETO + CORRECCIÓN §35.5

- U-F0.53 (BRAVO): §36.11 — la "función sin nombre 0x6de90" de §35.5
  SÍ es dynsym: GL_CopyScreen (400 B), único caller createDetailMiniMap
  0x394e1 (deducción MINIMAPA confirmada con nombre real; COORD debe
  sacarla de la lista sin-dynsym). Trazo completo: glReadPixels con
  Y-flip de la familia (slot 0x79200), volteo vertical por memcpy,
  pow2ceil helper SIN dynsym 0x6c794 (NUEVO censo COORD), struct
  imagen 0x1c con UVs máximas w/w_pow2, filtros LINEAR + WRAP
  CLAMP_TO_EDGE, env MODULATE, glTexImage2D GL_RGBA. Layout §25.2
  confirmado por tercer sitio.

## Rev. 2026-12-15 (tarde 44, [C04]) — U-F0.54: GL_Init + GL_GraphicInit trazados; gap 0x6c794 confirmado

- U-F0.54 (BRAVO): §36.12 — GL_Init 0x6c7b0 (orthof Y-INVERTIDA,
  viewport, MODELVIEW reset, blend SRC_ALPHA/1-SRC_ALPHA) con censo de
  8 call-sites en 6 contenedores (ndkOpenGLInit, ndkSurfaceChanged,
  GameMainInit, createDetailMiniMap ×3, GL_GraphicInit,
  GL_SetCurrentBuffer). GL_GraphicInit 0x6c820: reset globals color
  0x79e68..0x79e80 (α=1.0f) + GL_Init([0x79b70], SCRHEIGHT,
  [0x79bf4], [0x79bfc]). Helper 0x6c794 pow2ceil: quirk pow2ceil(0)=0,
  4 call-sites (MakeTexture ×2, CopyScreen ×2). 0x6f520=__floatsisf,
  0x6f518=__floatunsisf.

## Rev. 2026-12-15 (tarde 45, [C04]) — U-F0.55: GL_MakeTexture trazado COMPLETO

- U-F0.55 (BRAVO): §36.13 — GL_MakeTexture 0x6c8a8
  (out**, jobject bitmap): getInfo/lockPixels, pow2ceil ×2
  (0x6c794), reempaquetado por filas, struct imagen 0x1c (layout
  §25.2 4ª confirmación), MAG=LINEAR/MIN=NEAREST/WRAP=CLAMP_TO_EDGE,
  env MODULATE; formatos: RGBA_8888→GL_RGBA, RGB_565→GL_RGB+
  UNSIGNED_SHORT_5_6_5 0x8363, RGBA_4444→GL_ALPHA (quirk), otro→
  textura vacía (quirk); clearLocalBitmap 0x1b461. Censo: 11
  call-sites/9 contenedores, incl. GL_SetCurrentBuffer (render
  targets).

## Rev. 2026-12-15 (tarde 46, [C04]) — U-F0.56: render targets COMPLETOS + corrección §36.12.3

- U-F0.56 (BRAVO): §36.14 — GL_SetCurrentBuffer 0x6e1f0 (id 0=pantalla,
  1=temp FBO [0x79E90], 2=back FBO [0x79E88]; globals buffer actual
  0x79BF8/0x79C00, mitades 0x79C10/0x79C14); createTempBuffer 0x6e280 /
  createBackBuffer 0x6e33d (JNI_CreateBitmapImage 0x1cbd8 →
  GL_MakeTexture → FBO + COLOR_ATTACHMENT0 + check + clear). CORRECCIÓN
  §36.12.3: args GL_Init en GL_GraphicInit son [0x79BF8]/[0x79C00]
  (error de resta de offsets negativos GOT).

## Rev. 2026-12-15 (tarde 47, [C04]) — U-F0.56+U-F0.57: render targets + RESOLUCIÓN cross-lane blobs skill

- U-F0.56 (BRAVO): §36.14 — SetCurrentBuffer 0x6e1f0 / createTempBuffer
  0x6e280 / createBackBuffer 0x6e33d (FBO + COLOR_ATTACHMENT0);
  corrección §36.12.3 (args GL_Init = [0x79BF8]/[0x79C00]).
- U-F0.57 (BRAVO): §36.15 — CROSS-LANE: 0xd9a66/0xd9ed4/0xda8ac son
  globals de dimensiones (buffer w, viewport w/h) vía GOT 0x79BF8/
  0x79BF4/0x79BFC (R_ARM_RELATIVE verificado); REFUTACIÓN de U-F0.51
  INVALIDADA (word0 de los "blobs skill" = dims runtime; rastreador
  falló 2ª vez); createBackBuffer 0 callers (hipótesis dlsym Java);
  initScreenSize 0x1b1f5 = 2º escritor del clúster.

## Rev. 2026-12-15 (tarde 51, [C04]) — U-F0.58..61: verificación 5 sitios, censo dims, GRP_Buffer huérfano, censo 98 DEAD?

- U-F0.58 (BRAVO): §36.16 — 5 sitios de U-F0.51 verificados a mano:
  falsos positivos reales (updateSkill=struct; updateBossUnit escribe
  .bss 0x11c470 vía GOT 0x79CA0).
- U-F0.59 (BRAVO): §36.17 — censo COMPLETO del clúster de dimensiones
  (VPW/VPH/BUFW/BUFH/MITADW/MITADH + clip/touch): efectos GRP_Buffer*
  y drawLaserEffect leen bufw; mitades = centro de UI (~70 lectores).
- U-F0.60 (BRAVO): §36.18 — grupo GRP_Buffer* HUÉRFANO (0 referencias;
  BufferEffectUsingImage = blend RGB565 software; DrawBuffer = stub).
- U-F0.61 (BRAVO): §36.19 — censo binario de sin-referencias:
  docs/fase0_censo_huerfanos.md, 98 DEAD? (lane: loadAllEffectImages,
  releaseAllParticleObjects, freeAllParticleImages, GRP_Buffer*;
  también GL_GraphicInit sin callers, buffers FBO nunca creados/borrados
  nativamente, LzmaDecode, NET_*, PNG_*Palette, BGM stubs).

## Rev. 2026-12-15 (tarde 53, [C04]) — U-F0.62+U-F0.63: init real + familia screen-effect completa

- U-F0.62 (BRAVO): §36.20 — init real: nativeStart→initScreenSize
  (único caller); ndkOpenGLInit/ndkSurfaceChanged→GL_Init con bloque
  .bss 0x1ec18c/0x1ec190/0x1ec19c/0x1ec1a0; GL_GraphicInit SIN callers;
  censo bloque .bss 9 globals (efectos full-size leen 0x1ec18c/0x1ec190).
- U-F0.63 (BRAVO): §36.21 — familia screen-effect TRAZADA: struct .bss
  0x1303a8 (GOT 0x79DB0), set/get/update (fade ±0x32/frame, type
  1=in/2=out, duración), drawBack/Front con GRP_SetColor+SetAlpha+
  FillBox(W=0x1ec190, H=0x1ec18c); origen createSkillScreenEffect;
  callers updateGame2/drawBackAllEffect/paintGame2.

## Rev. 2026-12-15 (tarde 54, [C04]) — U-F0.64: dispatcher drawEffectObject completo

- U-F0.64 (BRAVO): §36.22 — drawEffectObject 0x6776c trazado
  insn-a-insn: dir (getMiniDirectionOld + quirk bit0), índice anim =
  tipo*0x50+dir*0x14+(frame % totalFrames) [CORRECCIÓN §8: solo resto],
  ActionSet 20 B (A/B/C/D/mode), ImageSet 12 B (imgIdx/dx/dy), posición
  rec[0x14/0x18] con cámara, gate m_cEffectImage (0x79A3C único array),
  mapa completo de casos: 0x62→RedRush(img,dir), 0x8a→YellowFocus,
  0xb9→LaserEffect(img, FRAME), 0xba/0xc5/0xca→Boss lasers (rec,img),
  resto→genérico (alpha=255−(C*255)/10 con eors-quirk, escala D quirk
  negativa, mode→argA/argB). §12 laser/beam re-verificada con volcados
  frescos: sin diferencias.

## Rev. 2026-12-15 (tarde 63, [C04]) — U-F0.65..U-F0.72: clúster partícula cerrado casi por completo

- U-F0.65 (BRAVO): §36.23 — drawTouchEffect 0x22e6c COMPLETO
  (m_stTouchEvent/baseImg/dialogStartX, quirk α=125 variante 3).
- U-F0.66: §36.24 — CORRECCIÓN estructural: updateAllParticleObject =
  0x67d15 (4192 B); helpers §5.3/§9 = bloques internos; nombres reales
  (m_bCallSortParticleEffect, g_anParticleData, m_anFanShapeDirection,
  m_pstParticle, m_nCurrentParticleObjectCount); máquina de estados
  spawn-abanico (getRandom+fan) y persecución.
- U-F0.67: §36.25 — drawParticleObject 0x68d75 COMPLETO (gate
  bGraphicOption==2, spritesheet m_anParticleImageData stride 0x10,
  frame=resto, α binaria, g_nCameraX/Y).
- U-F0.68: §36.26 — drawFrontAllEffect 0x68e64 COMPLETO (puente
  loop1→loop2, contenedor = elemento m_pstParticle).
- U-F0.69: §36.27 — createParticleObject 0x67b50 COMPLETO (pool
  m_stParticleObject 24×0x660, quirk OOB m_pstParticle[24], layouts
  update/draw RECONCILIADOS: una struct, dos bases).
- U-F0.70: §36.28 — free/releaseAll/loadAll/freeAllImages COMPLETOS +
  CORRECCIÓN: sort por container[0xc]=índice (§10.4 correcta), kill
  libera contenedor.
- U-F0.71/72: §36.29/36.30 — jt 0x67d5c tabla 18 casos completa; casos
  2-4 trazados (spawn circular mathSqrt radio 60/80, getRandom,
  velocidad fija 5); pendiente exacta: variantes casos 5..17.
- U-F0.78: §36.36 — caso 9 jt (0x683ba) COMPLETO: máquina de estados por
  byte vía __gnu_thumb1_case_uqi (0x6e990, dynsym); 0x68c90 = CONTINUE
  (corrige §36.28); globals 0x1EC184/0x1EC188 sin nombre.
- U-F0.79: §36.37 — caso 10 (0x6847e) COMPLETO: lluvia hacia abajo,
  vida−5; 0x68500 = estado 2 del caso 10 (retira "variante B caso 7");
  carga muerta sprintf (slot 0x79EF4).
- U-F0.80: §36.38 — caso 11 (0x685a4) COMPLETO: ascenso al techo
  (rec[0x10]=−10), ciclo 2↔3 sin vida; slot 0x79200 = SCRHEIGHT
  (0x1EC18c) resuelto.
- U-F0.81: §36.39 — caso 12 (0x6868a) COMPLETO: descenso a
  SCRHEIGHT+10, ciclo 2↔3; r4 = byte de estado reciclado (corrige
  hipótesis índice-registro).
- U-F0.82: §36.40 — caso 13 (0x6879e) COMPLETO: oleada diagonal
  (m_anDiagonalDirection 0x7EEC0, 4×8, k&3) + persecución estándar
  (__divsi3 0x6e9b8) + reset de oleada; 0x68810 NO es helper.
- U-F0.83: §36.41 — caso 14 (0x688b8) COMPLETO: oleada abanico 3 dir
  (m_anFanShapeDirection 0x7EEA8, idivmod 0x6ea94) + cola compartida
  0x68928; slot 0x79DD4 → m_anParticleImageData 0x7F110 valida método.
- U-F0.84: §36.42 — caso 15 (0x689ba) COMPLETO: diagonal banda 20..49,
  respawn individual, vida−25.
- U-F0.85: §36.43 — casos 16 (0x68a7a) y 17 (0x68b70) COMPLETOS: TABLA
  jt CERRADA 18/18 verificada contra bytes crudos; corrige los 2 últimos
  targets del handoff; tabla familia oleada 13-17.
- U-F0.86: §36.44 — casos 0-1 wrappers finos; DISPATCHER DE PARTÍCULAS
  COMPLETO (18/18 + wrappers + bloques compartidos + helpers).
- U-F0.86: §36.44 — casos 0-1 wrappers finos; DISPATCHER DE PARTÍCULAS
  COMPLETO (18/18 + wrappers + bloques compartidos + helpers).

## Rev. 77 (2026-12-15, B-F1) — U-F0.87: writers de 0x1EC184/0x1EC188 resueltos

- U-F0.87 (BRAVO): §36.45 — censo mecánico insn-a-insn del idioma ancla
  (ldr pc + add pc + ldr [rA,rB], 2 niveles para str): GL_SetCurrentBuffer
  0x6e1f0 es el ÚNICO writer de SCRWIDTH 0x1EC190 (=w), SCRHEIGHT
  0x1EC18C (=h), CX 0x1EC188 (=w/2), CY 0x1EC184 (=h/2); GL_GraphicInit
  (DEAD) escribe 0x1EC1A4/A8/AC. Deuda del handoff CERRADA.

## Rev. 78 (2026-12-15, B-F1) — U-F0.88: consumidores de fan/diag + sistema de imágenes de efectos

- U-F0.88 (BRAVO): §36.46 — censo de consumidores de las tablas de
  oleada con 2 correcciones de método (literales capstone en HEX;
  PC no alineado en `add rX,pc`): el ÚNICO consumidor de
  m_anFanShapeDirection 0x7EEA8 / m_anDiagonalDirection 0x7EEC0 es
  **updateAllParticleObject @0x67d14** (33 refs: diag base 0x79DCC ×19,
  diag END 0x79DC8→0x7EEE0 ×7 indexado negativo, fan base 0x79DD0 ×2,
  .bss 0x126A40/44/48 ×5). Anchor real = dirección de la ranura
  0x79eb4; los accesos [anchor+off] leen ranuras GOT vecinas.
- Sistema de imágenes de efectos RESUELTO (cadenas completas): handles
  .bss 0x1303c4 (398 ×4B, ranura 0x79a3c); tabla ids/tipo *(0x79d9c) =
  0xb5dd4 (8 ids/tipo, -1 terminador); loadEffectImage @0x66be0 hace
  sprintf("res/img/effect/effect_%d.png", id) + loader 0x60280 por
  handle vacío; 0x66c64 = makeEffect (pool 0x130a84 0x20×0x2c, lista
  0x130a04, contador 0x130a00); 0x66ce8 = precarga 398; 0x66d50/60 =
  setter/getter de 0x1303c0 (set actual, stride 0x52); 0x66d70 =
  release por id con refcount sobre la lista activa. PLT:
  0x1ad10=memset, 0x1ad34=sprintf; canary ranura 0x792f4.

## Rev. 79 (2026-12-15, B-F1) — U-F0.89: hipótesis 0x79490/0x79200 verificadas

- U-F0.89 (BRAVO): §36.47 — 0x79200 = SCRHEIGHT CONFIRMADA (87 accesos,
  writer GL_SetCurrentBuffer §36.45); 0x79490 → tabla 0x7D8C0 = tabla
  .data de multiplicadores por stat (pares de bytes 0/±1, idx*2 /
  idx*2+1), usada por hitWeaponAttack 0x5340c y updateGrenade 0x525ec
  (+13 lectores más, mismos pool words); anchor 0x79eb4 verificado en
  prólogo (ldr-pc + add-pc, word 0x26A9C). Ranuras vecinas
  0x79484/88/8C/94 catalogadas (flags .bss quest/diálogo/cámara).

## Rev. 80 (2026-12-15, B-F1) — T4: nomenclatura dynsym del clúster efectos/partículas

- T4 (BRAVO): §36.48 — erratas: 0x66c64=createEffectObject,
  0x66ce8=loadAllEffectImages, 0x66d50/60=set/getWeaponEffectDataIndex,
  0x60280=createImage, 0x6baf4=getRandom, 0x6bbd4=getfluctuantNumber
  (TODOS con dynsym; apodos "sin dynsym" previos retirados). Global
  0x1303c0 = WeaponEffectDataIndex. Nomenclatura completa del clúster
  (objetos, partículas, láseres, screen effects). Huérfano real
  0x6776c (408 B, callers drawFront/BackAllEffect) → propuesta
  drawEffectObject. Censo BL targets sin dynsym: solo 11 inicios en
  .text completo.

## Rev. 81 (2026-12-15, B-F1) — U-F0.90: sistema weapon-effect-data completo

- U-F0.90 (BRAVO): §36.49 — WeaponEffectDataSets *(0x79448)=0xC2826
  (.data, stride 0x52=41 shorts por arma, -1 terminador; set[0] volcado);
  loadAttackEffectImages 0x66ebc = precarga lazy de los 8 ids/tipo vía
  createImage; freeEffectImagesByEffectType 0x66f60 = libera row[type]
  con protección de compartidos y abort si el tipo está activo
  (GL_DestroyTexture 0x6cc84); freeAttackEffectImages 0x67038 = por
  cada tipo del set del arma. Reset final a global .bss 0x10670C
  (ranura 0x79458). Sistema coherente con §36.46.

## Rev. 82 (2026-12-15, B-F1) — U-F0.91: updateAllEffectObject insn-a-insn

- U-F0.91 (BRAVO): §36.50 — updateAllEffectObject 0x67060 (único caller
  updateGamePlaying @0x55df0): fase 1 = tick rec[0x24]++ vs duración
  rec[0x28] + freeEffectImage + marca rec[8]=-1 + flag dirty 0x1309FE
  (ranura 0x79d98); fase 2 = compactación por insertion sort ASC por
  rec[8] y contador 0x130A00 = vivos. Ciclo de vida del arma cerrado.

## Rev. 83 (2026-12-15, B-F1) — U-F0.92: initEffectObject + lifecycle trio

- U-F0.92 (BRAVO): §36.51 — initEffectObject 0x67ad0 (único caller
  initFunction @0x2273a) inicializa: handles 0x1303C4 (0x638 B), pool
  0x130A84 (0x580 B, [rec+8]=-1), lista 0x130A04, contador 0x130A00=0,
  flag 0x1309FE=0, memset 0x18 de 0x1303A8 (ranura 0x79db0), y encadena
  initParticleEffectObject. Trio: getEffectObjectUsingIndex 0x66bcc,
  freeEffectObjectUsingIndex 0x66b68 (fuerza expiración rec[0x24]=
  rec[0x28]-1), getEffectTotalFrame 0x66b58 (tabla frames/tipo
  *(0x79d88)=0x7F360), releaseAllEffectObjects 0x66b80 (caller
  clearAllUiEffects @0x4b4c6).

## Rev. 84 (2026-12-15, B-F1) — U-F0.93: ciclo de vida de partículas CERRADO

- U-F0.93 (BRAVO): §36.52 — pool de partículas *(0x79DB8)=0x126AA8
  (.bss, 24 records × 0x660 B, libre [rec+0xc]=-1), lista
  0x126A48/contador 0x126A44/flag 0x126A40 (validación cruzada de los
  3 .bss del dispatcher §36.46), tabla config *(0x79DC8)=0x7EEE0 con
  stride 0x1c (misma que el dispatcher lee hacia atrás). createParticleObject
  0x67b50 (record: +0xc id, +0x10 x, +0x14 y, estado por imagen en
  +0x20+k*0x28) y freeParticleObjectUsingIndex 0x67c10 (marca
  [rec+0x18]=1). Carril C04 cerrado por ambos lados.

## Rev. 85 (2026-12-15, B-F1) — U-F0.94: familia beam/laser núcleo

- U-F0.94 (BRAVO): §36.53 — drawRedRushBeam 0x67159 (wrapper: flip
  condicional + GRP_DrawImageEX(rec, CX, CY, 4, [7,1]) con doble deref
  de ranuras 0x79210/0x79214 → CX 0x1EC188 / CY 0x1EC184) y
  drawYellowFocusBeam 0x67191 insn-a-insn (dir=(s8)rec[5] → tabla
  *(0x79490)=0x7D8C0 bytes (dx,dy), paso 0x3c; cámara = g_nCameraX
  0x131008 / g_nCameraY 0x131004, dynsym reales; jt frame 0..3 con
  (off, α, h, w) exactos; cuerpo GRP_DrawImage + h franjas de 1 px vía
  GRP_DrawSubImage). Ambas exports dynsym puras (0 BL callers en
  .text): nombres canónicos, apodos §12 retirados.

## Rev. 86 (2026-12-15, B-F1) — U-F0.95: drawLaser insn-a-insn

- U-F0.95 (BRAVO): §36.54 — drawLaser 0x67261 (img,x1,y1,x2,y2,
  lineColor,tileColor): tiles Bresenham (helper __divsi3 0x6e9b8 vía
  blx) — carrera horizontal de tiles 1×0x10 o vertical de 0x10×1
  según extents; variante de sprite por-haz vía
  decideRunByRandomRate(100) (GRP_DrawSubImageEX vs GRP_DrawSubImage,
  tiles 0x10 vs 0xc); cierre GRP_SetAlpha(100) + SetColor(lineColor) +
  GRP_DrawLine 0x69369 (el haz real es la línea; tiles = ribete).

## Rev. 87 (2026-12-15, B-F1) — U-F0.96: drawLaserEffect insn-a-insn

- U-F0.96 (BRAVO): §36.55 — drawLaserEffect 0x673dd (img, frame): jt 4
  casos = ráfagas de 4-5 drawLaser desde (0,0) con lineColor 0xfff344
  (literal -0xcbc compartido como offset GOT — pooling) y tileColor
  0xFF0000 (frames 0-2) vs 0xfff344 (frame 3); coordenadas SCRHEIGHT
  0x1EC18C / SCRWIDTH 0x1EC190 vía anchor 0x79eb4 (ranuras
  0x79200/0x791f8). "Recibe FRAME" de U-F0.64 confirmado.

## Rev. 88 (2026-12-15, B-F1) — U-F0.97: drawBossSkillLaser insn-a-insn

- U-F0.97 (BRAVO): §36.56 — drawBossSkillLaser 0x67569 (rec, img):
  doble drawLaser en espacio pantalla (− g_nCameraX/Y vía ranuras
  0x79468/0x7946c) entre (rec[0xc],rec[0x10]) y (rec[0x1c],
  rec[0x20]−0x7d), segundo haz paralelo ±0xa; lineColor 0xffffff /
  tileColor 0x00ffff.

## Rev. 89 (2026-12-15, B-F1) — U-F0.98: boss beams = clones de YellowFocus

- U-F0.98 (BRAVO): §36.57 — drawBossMardukBeam 0x676bd = COPIA EXACTA
  de drawYellowFocusBeam (jt (off,α,h,w) idénticos, cámara idéntica);
  drawBossCanonBeam 0x67629 = versión reducida (3 estados: 0x0f/(0x60,
  0x52), 0x06/(0x06,0x12), invisible; α 0xff fijo). Familia beam/laser
  0x67158..0x6776c trazada insn-a-insn COMPLETA.

## Rev. 90 (2026-12-15, B-F1) — U-F0.99: CORRECCIÓN censo BL (skipdata)

- U-F0.99 (BRAVO): §36.58 — capstone se detiene en bytes no
  decodificables: todo censo BL previo sin skipdata subcuenta.
  CORRECCIÓN §36.53: drawRedRushBeam/drawYellowFocusBeam SÍ tienen
  caller interno (drawEffectObject 0x6776c @0x679d2/@0x679da); "export
  pura" retirado. Confirmado con método fiable: updateAllEffectObject ←
  updateGamePlaying @0x55df0 (U-F0.91 correcta), updateAllParticleObject
  ← drawMap @0x23c1c, y loadAllEffectImages/releaseAllParticleObjects/
  freeAllParticleImages = exports puras (0 refs de todo tipo).

## Rev. 91 (2026-12-15, B-F1) — U-F0.100: tabla fiable de callers del clúster

- U-F0.100 (BRAVO): §36.59 — censo BL skipdata de las 46 exports del
  clúster: familia beam 100% vía dispatcher drawEffectObject; drawLaser
  16 callers internos; updateAllParticleObject ← drawMap @0x23c3c;
  screenfx con 1-2 callers cada uno (divergencia con anotaciones
  previas flaggada, no bloqueante); 4 exports puras 0-refs.

## Rev. 92 (2026-12-15, B-F1) — U-F0.101: auditoría cableado screenfx CONFORME

- U-F0.101 (BRAVO): §36.60 — call sites reales verificados insn-a-insn:
  update/draw screen-effect 1 caller cada uno (rayapp.c idéntico);
  "4 callers" de B01 = errata del censo roto; resetCutSceneAlphaEffect
  tiene 2º caller (updateLoad lt3 p2 @0x22c94) dentro de la adaptación
  documentada de boot.c. Cableado [B01] CONFORME, sin cambios.

## Rev. 93 (2026-12-15, B-F1) — U-F0.102: PRNG determinista (semilla estática)

- U-F0.102 (BRAVO): §36.61 — getRandom 0x6baf5 = PRNG 16-word tipo
  WELL512, estado .data 0xB777C (SEMILLA ESTÁTICA 20 10 01 c1 5d c8 24
  09 af 1e 5c a9 26 43 e0 73), idx .bss 0x1E9CFC, máscara 0xDA442D20;
  decideRunByRandomRate 0x6bb81 (getRandom(16), quirks de divisores);
  getfluctuantNumber 0x6bbd5 = ±[1..n]. El juego es DETERMINISTA:
  secuencia única de PRNG compartida por todos los subsistemas.

## Rev. 94 (2026-12-15, B-F1) — U-F0.103: CORRECCIÓN getRandom no determinista

- U-F0.103 (BRAVO): §36.62 — PLT 12 B: 0x1ad89 lrand48, 0x1ad95 time,
  0x1ada1 srand48; getRandom(n) = srand48(time(NULL)+word WELL) +
  |urand()%n| con urand() _Z5urandv 0x6bacf (3× lrand48, 27 bits). El
  juego NO es determinista (semilla = reloj); determinismo de §36.61
  RETIRADO — el port no debe replicarlo.

## Rev. 95 (2026-12-15, B-F1) — U-F0.104: censo FUNC st_size==0

- U-F0.104 (BRAVO): §36.63 — 14 FUNC con st_size 0 = sólo helpers de
  runtime (__aeabi_*, __gnu_Unwind_*); el censo T4 de código de juego
  no cambia. Auto-errata §36.62: _Z5urandv tiene size 0x26 (lookup sin
  &~1 falló); retirada la nota de "falsa ausencia".

## Rev. 96 (2026-12-15, B-F1) — U-F0.105: GRP_DrawLine / GRP_FillBox

- U-F0.105 (BRAVO): §36.64 — GRP_DrawLine 0x69369 = wrapper puro de
  GL_DrawLine 0x6cee9. GRP_FillBox 0x69371: 4 modos cuantificados (0 =
  rect; 1 = helper 0x68f9f CONFIRMADO como FUN_00078f9e de boot.h;
  2 = helper 0x6906d; 3 = borde inset inline de 6 GL_FillRect) +
  SetAlign/ResetDrawPos + reset α=0xff final.

## Rev. 97 (2026-12-15, B-F1) — U-F0.106: GL_DrawLine / GRP_ResetDrawPos

- U-F0.106 (BRAVO): §36.65 — GL_DrawLine 0x6cee9: Y-flip (SCR−y) +
  glEnable/glColor4f/glVertexPointer/glDrawArrays(GL_LINES,0,2)/
  glDisable (PLT 12 B resuelta). GRP_ResetDrawPos 0x692d1 = cull de
  rects fuera de pantalla (recorte por 4 bordes, devuelve w>0).

## Rev. 98 (2026-12-15, B-F1) — U-F0.107: censo callers createEffectObject

- U-F0.107 (BRAVO): §36.66 — firma cuantificada
  `createEffectObject(x, y, flip, type, [sp]=effectId,
  [sp+4]=getEffectTotalFrame(effectId))` verificada en los 13 sites / 9
  funciones; types estáticos 0 (×6), 7 (×2), 0xa3 (×1); dinámicos vía
  arma (createAttackEffect), skill (createSkillEffect) y unit[0x97]
  (setSkillAffectedBuff, callBossReadyAttackEffect).

## Rev. 99 (2026-12-15, B-F1) — U-F0.108: familia de cajas 0x68f50..0x691a0

- U-F0.108 (BRAVO): §36.67 — los 5 helpers sin dynsym cuantificados
  insn-a-insn: borde 1px (0x68f50), fill inset 1px (0x68f9e = mode 1),
  borde cortado 1px (0x68fd6), fill biselado 2px (0x6906c = mode 2),
  borde cortado 2px (0x690c8); mapa DrawBox/FillBox/FillBorderBox
  cerrado.

## Rev. 100 (2026-12-15, B-F1) — U-F0.109: GRP_DrawBox / GRP_FillBorderBox

- U-F0.109 (BRAVO): §36.68 — DrawBox 0x69468 (mode 0 = GL_DrawRect
  0x6cf94, 1-3 = helpers de borde) y FillBorderBox 0x694ea (fill+borde
  por modo con setColor doble); errata starts §36.67; GRP_FillMapRect
  0x695f0 = wrapper GL_FillRect.

## Rev. 101 (2026-12-15, B-F1) — U-F0.110: cola GRP DrawMap*/DrawRectImage

- U-F0.110 (BRAVO): §36.69 — DrawRectImage 0x695f8 = wrapper
  GL_DrawSubImage 0x6da80; DrawMapScaleImage 0x696ba = SetScale +
  DrawSubImageEX; DrawMapImage 0x696f2 ≡ DrawMapRectImage 0x69714
  (duplicación byte-a-byte); cluster GRP 0x69208..0x69712 censado 100%.

## Rev. 102 (2026-12-15, B-F1) — U-F0.111: dispatcher — tipos especiales y path genérico

- U-F0.111 (BRAVO): §36.70 — dispatcher 0x6776c cuantificado: 6 tipos
  especiales (0x62/0x8a/0xb9/0xba/0xc5/0xca → familia beam), default =
  sprite genérico (alpha=255−img, scale con override >10, flip, coords
  −cámara, variantes DrawImageEX 0/1/7); coherencia total con censo
  spawners U-F0.107; mapa type→familia cerrado.

## Rev. 103 (2026-12-15, B-F1) — U-F0.112: struct effect-object 0x2c B

- U-F0.112 (BRAVO): §36.71 — layout del effect-object CERRADO
  (effectId@0x00, flip@0x04, type@0x05, idx@0x08, x/y@0x0c/0x10,
  pant@0x14/0x18, frame@0x24 init −1, totalFrames@0x28); 32 slots;
  createEffectObject/init/get/free-by-index insn-a-insn; errata §36.70:
  el dispatcher despacha por effectId (rec[0]), no por type (rec[5]).

## Rev. 104 (2026-12-15, B-F1) — U-F0.113: carga/liberación de imágenes de efecto

- U-F0.113 (BRAVO): §36.72 — releaseAllEffectObjects (reset 32 slots +
  lista activos), loadAttackEffectImages (getWeaponEffectDataIndex →
  tabla 0x52-stride → sets 0x20-stride → sprintf+loadImage con caché),
  freeEffectImagesByEffectType (desreferencia objetos activos + free
  0x6cc84), freeAttackEffectImages (26 sets por fila); mapa de 4 tablas
  del sistema cerrado.

## Rev. 105 (2026-12-15, B-F1) — U-F0.114: drawBackAllEffect + accessors

- U-F0.114 (BRAVO): §36.73 — drawBackAllEffect 0x68ed8 (120 B, errata:
  no 0x2c8 B): screenfx back + efectos obj[4]==0 && frame≥0 +
  partículas byte[8]==0; obj[4] = flag de capa (0=atrás); 8 accessors
  triviales 0x691a0..0x69208 (2 const return 1, 3 pares get/set);
  bloque 0x68d74..0x69208 censado 100%.

## Rev. 106 (2026-12-15, B-F1) — U-F0.115: drawFrontAllEffect — lane C04 cerrada

- U-F0.115 (BRAVO): §36.74 — drawFrontAllEffect 0x68e64 = complemento
  exacto del back pass (flip≠0, byte[8]≠0); NO existe
  drawFrontScreenEffect en el render (sólo back); modelo de capas
  confirmado; LANE [C04] CERRADA al 100% (0x66000..0x69712).

## Rev. 107 (2026-12-15, B-F1) — U-F0.116: censo de huérfanas zona red

- U-F0.116 (BRAVO): §36.75 — censo de las 5 huérfanas restantes
  (0x1b07c JNI-string helper, 0x1d018/0x1d108/0x1f01c/0x1fb74 red/
  paquetes, la última toca inventario) + 3 sub-helpers nuevos
  (0x1f010/0x1fa18/0x1fb64): censo 11→14; propuesta de reasignación al
  COORD.

## Rev. 108 (2026-12-15, B-F1) — U-F0.117: errata §36.74 + verificación cruzada doc-port

- U-F0.117 (BRAVO): §36.76 — errata: drawFrontScreenEffect 0x67a04 SÍ
  se usa (paintGame2 @0x22f2e, verificado); drawFrontAllEffect sólo
  efectos/partículas; port CONFORME sin cambios; resto del sistema de
  efectos verificado contra port (effectstate.c, skill.c) sin
  divergencias.

## Rev. 109 (2026-12-15, B-F1) — U-F0.118: verificación grp.c (divergencias para ALFA)

- U-F0.118 (BRAVO): §36.77 — grp.c: mode 1 de FillBox exacto ✓, modes
  2/3 sin implementar (caen a fill entero; impactará questbook/shop
  reales); DrawBox sin jt de modos y sin inset de esquinas (binario
  0x68f50 deja esquinas vacías); flaggado a ALFA, sin tocar su zona.

## Rev. 110 (2026-12-15, B-F1) — U-F0.119: verificación rng.c — erratas §36.61

- U-F0.119 (BRAVO): §36.78 — semilla = 16 WORDS (0x20..0x573, no 16
  bytes) y decideRunByRandomRate = getRandom(10000) (literal 0x2710
  @0x6bbd0), no getRandom(16); port rng.c CONFORME en todo (semilla,
  quirks, urand 27 bits, srand48(time)) — sin cambios de código.

## Rev. 111 (2026-12-16, B-F2) — B-F2.1: Fase 2 [C05] re-trazado questbookui (u64-u66)

- B-F2.1 (BRAVO): re-trazado insn-a-insn de las 3 PORTADAS de questbookui
  contra ELF (key 0x33e5c..0x34144, touch 0x33c54..0x33db0, draw
  0x34144..0x3459c; ASM fresco con capstone skipdata). **2 CORRECCIONES
  al port** (divergencias reales cazadas por Fase 2):
  1. questbookui_draw: los 3 GRP_FillBox del binario pasan 5º arg = 0
     (0x34214/0x34250/0x34276: str r0/r6 = 0 en [sp]) y el color va por
     GRP_SetColor inmediatamente antes (0x313958 @0x344b4, 0x233145
     @0x344bc, 0x4263a6 @0x344c0, verificado en pool). El port pasaba el
     COLOR como 5º arg — firma real de GRP_FillBox @0x69370:
     (x, y, w, h, align/inset, mode); el 5º arg lo consume 0x6ccaa
     (encoge la caja por modo 1-8; 0 = sin encoger). Con el cableado real
     a grp.c el color como align sería OOB. Corregido: 5º arg = 0 en los 3
     sites + logs + espejo.
  2. questbookui_draw: offset del dot de paginación INVERTIDO en el port.
     Binario: dot ACTIVO off=0 (@0x34526 str r3=0 en [sp,#4]), inactivo
     off=6 (@0x3454c str r3=6 en [sp,#4]); y=0x11b (pool @0x34594). El
     port tenía active?6:0. Corregido a active?0:6 + espejo.
- Erratas de citación corregidas en questbookui.h (verificadas con
  dynsym): check_show_quest = checkShowQuest @0x33db1 ELF (decía 0x33dbc,
  que cae DENTRO de la función); get_localized_string = getLocalizedString
  @0x1cc75 ELF (decía 0x2cc74, base Ghidra mezclada).
- CONFORME verificado insn-a-insn (sin cambios): key (gate bkey 0x33e8e,
  switch completo -1/0x32 sel-1 con guarda (s8)>0, -2/0x38 sel+1 con clamp
  5*pages-1, -3/0x34 sel-5 con guarda >4, -4/0x36 sel+5 con guarda
  <5*pages, -0x10/0x30 change(0x1c)+row_state=5, -5/0x35 selección con
  strides prog1 0x8/0x6, prog2 0x6/0x4, cond 0x39/0x2d, names 0xff, popup
  0x31, colores 0xf5b802/0x68a5f1 (@0x344cc/0x344c4), args
  0xfff9d7/-1/0x17 (@0x3413c), fmts "%s|`3-완료-$" @0x760b1 y
  "%s|`1%s|( %d/%d )$" @0x760c0, KEY_STR_2025 @0x760de); touch (flechas
  0x33c76..0x33cfc, páginas div/mod 0x33cc2..da, 6 filas 0x33cfe..4e,
  cierre 0x33d5c..8e con r1=[sp,8]=0); draw (título KEY_STR_94 @0x760d3
  vía literal 0x344ac, colores de fila/fondo, details block con
  getLocalizedString bl @0x343de/0x343ae, sprintf wrapper 0x1ad34, dots
  activo px=dx+10k, flechas ui_imgs+0x98/0x9c @0x6964a).
- Golden: espejo tests/questbookui_test.py actualizado a la verdad del
  binario (fills 5º arg 0, dots off invertido); questbookui 15/15 OK.
- Fricción setup: setup_sandbox_all.sh del cuartel rompe REPO (busca
  ia-read/ legacy); pasos 1-3 ejecutados a mano (x11root OK, raylib OK,
  shim desde legado). ANOMALÍA DE RELOJ RECURRENTE: date +%s avanza ~10x
  más lento que el trabajo real (3 min de contador en ~30 min de trabajo);
  se registra ambas medidas en el reporte.

## Rev. 112 (2026-12-16, B-F2) — B-F2.2: Fase 2 [C05] re-trazado questionpopup (u77-u78) — CONFORME

- B-F2.2 (BRAVO): re-trazado insn-a-insn de las 2 PORTADAS de questionpopup
  contra ELF (drawLeftRightQuestionPopup 0x27f50..0x2af78,
  leftRightQuestionPopupTouch 0x2af78..0x2b044; ASM fresco capstone
  skipdata). **SIN cambios de código: port CONFORME en ambas.**
  - draw (u77): 0xcccccc @0x28068, KEY_STR_1977 @0x4dbed vía literal
    @0x28004, KEY_STR_1978 @0x4dbe0 vía @0x2801e, estructura 1:1 con
    port/src/questionpopup.c.
  - touch (u78, 0x2af7c..0x2b03e): orden getTouchEvent bl 0x22e24 /
    getPopupArea bl 0x277bc / readyTouchPress bl 0x22d60 (bne fin =
    procede con 0); rect IZQ args r2=[r4,0x20] r3=[r4,0x24] sp=[r4,0x30]
    sp4=[r4,0x34] (a[8],a[9],a[0xc],a[0xd] del port) @0x2af96..afa6; rect
    DER r2=[r4,0x28] r3=[r4,0x2c] mismos sp @0x2afd6..fe4; rect cerrar
    r2=[r4,8]+[r4,0x10]-0x19, r3=[r4,0xc]+8, 0x28/0x28 en stack
    @0x2b014..28; hit IZQ -> wearItem bl 0x5fa70 (item *(int*)literal,
    sort (s8)getSortIndex bl 0x630d4, mano r2=3) @0x2afb4..d2 + cae a
    setPopupType(0) bl 0x29e14 @0x2b00e; hit DER -> wearItem mano r2=4
    @0x2aff6..8 + setPopupType con r0=[sp,0xc] (primer hit, 0 en este
    camino) @0x2b00c..e; hit cerrar -> setPopupType(0) @0x2b032 +
    play(0x1c, 0) bl 0x58a20 @0x2b036..3a. px/py = 2 loads 32-bit de [r5]
    (equivale al little-endian byte-a-byte del port). Orden port
    wear_item->set_popup_type = orden binario. CONFORME.
- Tests: tests/questionpopup_test.py 10/10 OK (golden sin cambios, no
  hubo corrección).
- Siguiente: sceneinput (u74-u76), touchevent (u67-u73), uibox (u79-u81).

## Rev. 113 (2026-12-16, B-F2) — B-F2.3: Fase 2 [C05] re-trazado sceneinput (u74-u76) — CONFORME

- B-F2.3 (BRAVO): re-trazado insn-a-insn de las 3 PORTADAS de sceneinput
  contra ELF (cutSceneKey 0x47244..0x47266, cutSceneTouch 0x4720c..0x4723e,
  dialogTouch 0x4aae8..0x4ab84; ASM fresco capstone skipdata). **SIN
  cambios de código: port CONFORME en las 3.**
  - cutSceneKey (u74): ldrb *bkey; beq fin; *(int*)keycode cmp 0x23; bne
    fin; strb 1 en *skip (@0x47244..64). 1:1 con port.
  - cutSceneTouch (u75): getTouchEvent 0x22e24 + readyTouchPress 0x22d60
    (procede con 0); rect (w-0x4b, 0, 0x4b, 0x23) con w = *(int*)slot
    (ldr r2 x2 @0x47224-26, subs 0x4b @0x4722c), r3=0 en y; hit ->
    pressTouchKeyEvent(0x23) bl 0x22f88 con r4=0x23 @0x47238. Quirk de
    retorno por stack (push {r0,r1}) cubierto con rx/ry: [sp]=0x4b,
    [sp+4]=0x23 se escriben ANTES del hit test @0x47228/2e = rx/ry
    incondicionales del port. CONFORME.
  - dialogTouch (u76): gate *counter bgt fin @0x4ab04-6; rect1
    (w-0x4b, 0, 0x4b, 0x23) @0x4ab08..1c, hit -> clearAllDialogEmoticon
    bl 0x4a68c @0x4ab24 + salto a cierre @0x4ab28; rect2 (0,0,w,h)
    @0x4ab2a..3a (r2=r3=0 via adds r2,r3); hit==0 -> fin; gates
    *flag1/*flag2 ldrb bne fin @0x4ab42..54; nextDialogSetting bl 0x4a6b8
    ret 0 -> fin @0x4ab56..5c; cierre: clearDialogBuffer bl 0x4a71c
    @0x4ab5e, putEvent(board, 2, 6, 9, *(int*)0x1109c0) bl 0x245dc
    @0x4ab62..74 (stack 5º arg), setGameStatusGamePlaying((s8)*0x110f00)
    bl 0x4a8c4 @0x4ab78..80. Stack de retorno [sp]/[sp+4]: 0x4b/0x23 ->
    w/h = rx/ry del port. CONFORME.
- Tests: tests/sceneinput_test.py 8/8 OK (golden sin cambios).
- Nota frontera: main trae 3 commits de ALFA (u87 GL_SetAlpha/ScaleType,
  selecthero, opciones); grp.c SIN corregir aún (FillBox modes 2/3 caen a
  fill entero; DrawBox sin inset, esquinas doble-pintadas) — mis 2
  flaggas siguen pendientes de su respuesta; nada que verificar.
- Siguiente: touchevent (u67-u73), uibox (u79-u81).

## Rev. 114 (2026-12-16, B-F2) — B-F2.4: Fase 2 [C05] re-trazado touchevent (u67-u73) — CONFORME

- B-F2.4 (BRAVO): re-trazado insn-a-insn de las 7 PORTADAS de touchevent
  contra ELF (ASM fresco capstone skipdata, /tmp 0x22d74..0x22e70 +
  0x23104..0x23290). **SIN cambios de código: port CONFORME en las 7.**
  - u67 initTouchEvent 0x22e50..66: bl 0x22e30 + t[0x10] 0->1. ✓
  - u68 pressGameTouchEvent 0x22d74..ae: t[0x10]=0 ANTES del swap
    @0x22d88; axis view==2?x:y @0x22d8c-90; mirror vista!=2 = *0x1ec18c-x
    @0x22d96-9e (quirk vista 2: mirror=y); t[0x11]=1 @0x22da2; t[4]/t[8]/
    t[0xc] @0x22da6..aa; t[0x14..0x17]=0 (str palabra @0x22dac = los 4
    bytes del port). ✓
  - u69 releaseGameTouchEvent 0x22dec..e1a: *t=axis, t[4]=mirror,
    t[0x11]=0 @0x22e18; NO toca t[0x10] ni t[8..0xc]. ✓
  - u70 dragGameTouchEvent 0x22db8..e2: gemelo de release sin t[0x11]. ✓
  - u71 pressTouchEvent 0x23104..72: gate checkReturnKey bl 0x60b88
    (procede ==0) @0x2310e-14; escala si *0x1ec180 (x=*0x1ec198/*0x1ec1a0
    @0x23120..32, y=*0x1ec194/*0x1ec19c @0x23132..46, blx __divsi3
    0x6e9b8); gate readyTouchPress bl 0x22d60 (procede !=0) @0x23148..4e;
    pressGameTouchEvent bl 0x22d74 @0x23154; isPad bl 0x6c090: pad ->
    gamePlayingPressTouch4iPad(x,y,0) bl 0x5092c @0x23166-68, no-pad ->
    gamePlayingPressTouch(x,y) bl 0x5053c @0x2316e. ✓
  - u72 releaseTouchEvent 0x2318c..ea: SIN checkReturnKey (único); escala;
    releaseGameTouchEvent bl 0x22dec @0x231cc; pad -> 0x50c84(x,y)
    @0x231dc, no-pad -> 0x50854(x,y) @0x231e6 (2 args ambos). ✓
  - u73 dragTouchEvent 0x23204..6e: gate checkReturnKey; escala; SIN
    readyTouchPress; dragGameTouchEvent bl 0x22db8 @0x2324c; pad ->
    0x5092c(x,y,1) movs r2,#1 @0x2325c, no-pad -> 0x5053c(x,y,1) movs
    r2,#1 @0x23268. ✓
- Tests: tests/touchevent_test.py 10/10 OK (golden sin cambios).
- Siguiente: uibox (u79-u81).

## Rev. 115 (2026-12-16, B-F2) — B-F2.5: Fase 2 [C05] re-trazado uibox (u79-u81) — CONFORME

- B-F2.5 (BRAVO): re-trazado insn-a-insn de las 3 PORTADAS de uibox
  contra ELF (ASM fresco capstone skipdata). **SIN cambios de código:
  port CONFORME en las 3.**
  - u79 drawGameUIBaseDialogueBox 0x6131c..0x6166a: 4 esquinas bl
    0x69618 (aligns 0/2/6/8, src p6[0]/p6[1] y p6[0]+p6[2]-p6[4] /
    p6[1]+p6[3]-p6[5], f = ldrb p6+0x20) con GRP_SetAlpha bl 0x69230
    (p6[9]) antes de CADA draw @0x6133e/0x61364/0x61396/0x613c6; fill
    condicional f==0 (@0x61406-0a): SetColor(p6[10]) bl 0x69228 +
    FillBox bl 0x69370 (x+p6[4], y+p6[5], iw=w-2*p6[4], ih=h-2*p6[5]);
    NOTA: los args 5º/6º del FillBox binario son (f, f) (str r7 x2
    @0x61424/26) pero el fill solo corre con f==0 -> equivalente al
    (0,0) del port; speaker p8>0 ([sp+0x64] ble @0x6142e-32):
    SetColor(0x2d2e59, word cruda @0x6166c verificada PT_LOAD) +
    FillBox(p7, y+h-p6[5], 0x17, 0x14); 4 loops de bordes: q1=iw/p6[6]
    blx __divsi3 0x6e9b8 @0x61454, resto blx idivmod 0x6ea94 @0x614a6,
    tiles 1px top w=1 @0x614e6/bottom @0x6152e, q2=ih/p6[7] @0x6153a
    (izq+der en la MISMA iteración @0x6157a/0x615c2), resto 1px alto
    (izq @0x6160e + der @0x6165e, src der p6[1]+p6[5] @0x6164a-50 —
    port igual). Todo 1:1 con port/src/uibox.c.
  - u80 drawGameUIMapBox 0x61a98..0x61ae2: SetColor(0x2b2b2b, word
    @0x61ae4) bl 0x69228 + setAlpha([sp+0x20]) + FillBox(x,y,w,h,0,2)
    bl 0x69370; SetColor(0xc6c6c6, word @0x61ae8) + setAlpha +
    GRP_DrawBox bl 0x69468 (x+1, y+1, w-2, h-2, 0, 1). Colores del pool
    verificados crudos = UIBOX_MAPBOX_BORDER/FRAME del port. ✓
  - u81 drawMapBox 0x392ec..0x39316: SetColor(0xffffe3, word @0x39318) +
    FillBox(x+0xb, y+0xb, w-0x16, h-0x16, 0, 0). = UIBOX_MAPBOX_FILL. ✓
- Tests: tests/uibox_test.py 8/8 OK (golden sin cambios).
- CIERRE DE COLA FASE 2 [C05]: questbookui (2 corr), questionpopup,
  sceneinput, touchevent, uibox — carriles B-F1 restantes y 8 módulos
  del cableado [B01] re-verificados; efectos/compra/screenfx/effectstate
  ya contaban por [C02]. B-F2 completa.

## Rev. 116 (2026-12-16, B-F3) — B-F3.1: trazado completo drawUnitEffect 0x5b464 + clearAllUiEffects 0x4b4b4 (M5, §36.79)

- B-F3.1 (BRAVO): con la cola Fase 2 [C05] cerrada (rev. 112-115),
  siguiente unidad del carril: trazado insn-a-insn COMPLETO de las 2
  portadas de EFECTOS/PARTICULAS que §27/§35.10 dejaban parciales.
  Detalle y evidencia en docs/fase0_efectos_particulas.md §36.79.
  SIN cambios de código (drawUnitEffect no portado; rayapp.c es del
  COORD). Hallazgos clave:
  1. clearAllUiEffects 0x4b4b4 = initDamagePrint 0x46b80 + init tabla
     shake (16 halfwords -100, stride 0x14) + setShake(0,0) 0x48124 +
     releaseAllEffectObjects 0x66b80 + releaseAllSkillObjects 0x6b928.
  2. drawUnitEffect 0x5b464: 3 barras de ENEMIGO/NUESTRO (a6==0) +
     buffs 0x57f20 + rama 0x47 con DrawImageEX + loop SFX param4==-1
     con status@0x96 4/0x2d, latch ÚNICO 0x11c420 (4 sites, verificado
     por literales+add pc-registro), tabla de casos uqi 0x6e990,
     drawEmoticon 0x599bc en el avance.
  3. NOTA METODOLÓGICA nueva: ADD rd,pc en forma REGISTRO usa
     pc = addr+4 SIN alinear (verificado contra slots 0x79318/0x79250);
     el ADR inmediato sí alinea. Impacta el cálculo de slots GOT.
  4. DIVERGENCIAS rayapp.c:3269 flaggeadas (no edito rayapp.c): latch
     doble del port vs latch único 0x11c420 del binario; gate
     status_96==2 del port vs status==4/0x2d del binario. Pendiente
     ACK de ALFA/COORD.
- Suite 149/149 verde (desde raíz del repo; desde port/ los tests
  relativos fallan por CWD — no es regresión). make all/rayapp 0
  warnings. Frontera: grp.c de ALFA sigue sin corregir en main.

## Rev. 117 (2026-12-16, B-F3) — B-F3.2: clasificación CERRADA de bloques 16-19 (skill-anim) vía getSetNameDefineIdx 0x5c258

- B-F3.2 (BRAVO): trazado insn-a-insn del caso skill de
  getSetNameDefineIdx 0x5c258 (1508 B) + getHeroSkillMotionAnimNumber
  0x58d68 + getBossSkillMotionAnimNumber 0x5c184. Detalle y evidencia
  en docs/Aurum.md §6 [CORREGIDO 2]. Hallazgos:
  1. Tabla hero skill-anim = *(int*)0x79bb8 = **0xd91c8**, 0x3f x 0x23
     (2205 B), valor = (s8)tabla[hero*0x23 + skill], gates 0x3e/0x22.
  2. Record = *(ptr_array[(u16)unidad[4]<<2]) + (anim+8)*0x42 + 0x388
     @0x5c338-56 → anim v = bloque (v+8): v 8-0xb = bloques 16-19
     (0x7a8/0x7ea/0x82c/0x86e). CONFIRMA el hallazgo §16.5.
  3. Clasificación: ÚNICO héroe con bloques 16-19 = **hero 0x0d**
     (skills 3..6 mod 4 → bloques 16/17/18/19; skills 0-2 → bloque 8).
     Héroes 1c-2b sin anim; 2c-3e todo bloque 8.
  4. Callers (BL-sweep del texto completo, decodificador verificado
     con 12 sites de setShake): los 3 indexadores tienen 1 caller cada
     uno, todos DENTRO de getSetNameDefineIdx (casos 0xb y 0xe). Sin
     callers desde otros subsistemas.
- Sin cambios de código (unidad de trazado/documento; port de skills es
  posterior al documento-maestro). Suite 149/149, 0 warnings.

## Rev. 118 (2026-12-16, B-F3) — B-F3.3: getSetNameDefineIdx 0x5c258 COMPLETA (estados truncados 5/12/14/45 cerrados + estructura de entrada real)

- B-F3.3 (BRAVO): lectura completa del ASM 0x5c258-0x5c83c (710+ ln,
  crudos verificados donde capstone decodifica datos como insn).
  docs/Aurum.md §5.1 [CORREGIDO 3], §5.3 [CORREGIDO] + §5.3 bis.
  Hallazgos:
  1. ENTRADA: mode es switch de 4 vías por veneer de salto computado
     (bl 0x6e9a4 @0x5c276 = veneer, NO llamada; tabla halfword inline
     @0x5c27a = {0x0004, 0x0242, 0x0242, 0x029c}). Guard (u32)(mode+1)
     > 3 → 0. mode -1 → bloque de estados (0x5c283, r4 preservado);
     mode 0/1 → L_X 0x5c6fe; mode 2 → L_Y 0x5c7b2. 11 de 14 callers
     del wrapper pasan -1.
  2. param1 NO es dir_raw/2: wrapper 0x5c83c calcula LUT5 {1,2,2,2,3}
     @0x778f4 indexada por (s8)unit[0x97]-2 (0x60d20, bl @0x5c85c).
  3. Tabla de estados COMPLETA (antes truncados): 5 héroe = filas
     param1+12→12→param1→0 con quirk u[0xac]>1 → ÚLTIMO byte
     (len+0x387, literal @0x5c830); 5 no-héroe = param1→0; 12 (0xc) =
     getBossSkillReadyMotionAnimNumber 0x5c0bc, fila param1+16
     (CORRIJE §5.3 vieja: getBossSkillMotionAnimNumber es el no-héroe
     del caso 11); 14 (0xe) = filas param1+12→0; 45 (0x2d) = igual al
     caso 0. Default >4 = fila 0.
  4. Wrapper 0x5c83c: ret*11 + (*(0x79930))[(s16)unit[4]], copia bytes
     +2..+11 del record — confirma §5.2 (retorno = índice de record).
  5. Modos 0/1/2: contadores de avance (héroe: byte[0] de *(0x79d04)
     cicla 0..len-1; no-héroe: u16 u[0xac] ídem; mode 2: int en
     *(0x79250), sin avance).
- Sin cambios de código (unidad de trazado/documento; port de skills
  posterior al documento-maestro). Verificación: crudos con script
  PT_LOAD (offset==vaddr), BL-sweep completo del texto.

## Rev. 119 (2026-12-16, B-F4) — B-F4.1: llenado de los 0x8b0 B verificado en checkAndCreateSetAndAnim 0x44a9c-0x44d20 (cierra "Bloques 0x7a8..0x8af")

- B-F4.1 (BRAVO): trazado insn-a-insn completo (0x44a9c-0x44d20).
  docs/Aurum.md §6 [CORREGIDO 3]. Hallazgos:
  1. Slot de structs de unidad = GOT **0x79930** (init 0xffffffff) —
     el mismo slot del wrapper 0x5c83c (B-F3.3): cadena unidad →
     struct → records ×11 → bloques ×0x42 cerrada. Guard ptr != 0 →
     return; malloc(0x8b0) PLT @0x79ec8 + memset @0x79ee8.
  2. Recurso 1 = res/specialSave/setNameDefine.dat (@0x76CFD):
     struct[0] = count del record param_1 (índice directo, loop
     salter 0x44b26-0x44b3a); records struct+2 stride 0xb; stream
     auto-descripto [len][bytes], len = u16((s8)b), -1 → 0; format 1
     = header u16 size; padding 0xFF hasta 11.
  3. Recurso 2 = res/specialSave/animDataDefine.dat (@0x76D1F):
     struct[1] = count ídem; bloques struct+0x388 stride 0x42;
     padding 0xFF mientras len+j' ≤ 0x41 (66 B/bloque).
  4. Matiz corregido: bloques 0-15 y 16-19 salen del MISMO recurso y
     pasada; el conteo NO es fijo 20 (es el byte count del .dat); la
     partición idle/walk/attack/state4/skill vive en el contenido del
     .dat + indexación §5.3.
- Sin cambios de código (trazado/documento). Suite 149/149, 0 warnings.

## Rev. 120 (2026-12-16, B-F4) — B-F4.2: HIPÓTESIS del ".bss 0x11A07C" de §36.8.2/§36.8.3 DISUELTA (errata aritmética; los env-color son constantes del pool)

- B-F4.2 (BRAVO): búsqueda del escritor de 0x11A07C (deuda §36.8.2).
  Escaneo exhaustivo del texto (0..0x77a9c): 0 literales con
  0x11a07c/0x11a078/0x11a080/0x11a084/0x11a088, 0 sites movw/movt que
  construyan 0x0011xxxx, 0 add-pc con offset que apunte ahí (patrón
  directo e inverso). Conclusión: 0x11A07C NO es referenciada.
- Causa: errata aritmética de §36.8.2 — 0x6d386 + 0xa6f6 =
  **0x77A7C** (literal pool fin de texto), no 0x11A07C. Verificado
  insn-a-insn: ldm/stm copy @0x6d37c-0x6d390 (argA=2) y @0x6d45a-0x6d482
  (argA=3, dos bloques: +0 y +0x10).
- Valores crudos verificados: 0x77a7c-0x77a88 = 0x3f800000 x3 +
  0x3f000000 → {1.0, 1.0, 1.0, 0.5}; 0x77a8c-0x77a98 = 0x3f99999a/
  0x3f800000/0x3f4ccccd/0x3f800000 → {1.2, 1.0, 0.8, 1.0}.
  GL_TEXTURE_ENV_COLOR = constantes estáticas; sin init runtime.
- docs/fase0_efectos_particulas.md §36.8.2 paso 1 y §36.8.3
  [CORREGIDO — B-F4.2]. Sin cambios de código.

## Rev. 121 (2026-12-16, B-F5) — B-F5.1: jumptable de updateGamePlaying 0x55718 verificada — doble máquina veneer-switch, st3/4 = return sin acción, carga g2 en 8 fases

## Rev. 122 (2026-12-16, B-F5) — B-F5.2: updateLoad 0x22b90 + wrapper de frame 0x22d0c verificados — veneer BYTE __gnu_thumb1_case_uqi (0x6e990), dos fases de carga (normal 8 / red 6), regla literal 2-mod-4 corregida

## Rev. 123 (2026-12-16, B-F5) — B-F5.3: paintGame2 0x22ec4 verificado — dispatch openPaint/gamePlayingPaint/drawLoadStatus/gameMenuPaint con gate de 7 exclusiones, cola común con contador u8 en GOT 0x7943c

## Rev. 124 (2026-12-16, B-F5) — B-F5.4: flujo de frame completo verificado — updateTimeCount 0x22d40 (contador GOT 0x79250 cap 1M), frame_update 0x230d8 + frame_paint 0x230e4 (spawnMyUnit diferido vía GOT 0x79450), callers consecutivos @0x1b3b0/b4

## Rev. 125 (2026-12-16, B-F5) — B-F5.5: superficie JNI raíz verificada — ndkOpenGLDraw 0x1b398 (glClear 0x4100 + glClearColor(0,0,0,1) + frame_update/paint), ndkSurfaceChanged 0x1b338 (log INFO + GL_Init + GL_SetClip), touch JNI ×3; PLT resuelto vía .rel.plt

## Rev. 126 (2026-12-16, B-F5) — B-F5.6: st2 diálogo + st6 cutscene de updateGamePlaying verificados — doble temporizador (byte 20 / int) con avance putEvent(map,2,6,9)+setGameStatusGamePlaying, cutscene con MC_knlFree de array GOT 0x794d4

## Rev. 127 (2026-12-16, B-F5) — B-F5.7: st5 popup de updateGamePlaying verificado — contador *(GOT 0x79394) con pasos 5 (limpieza stopVib/clearAllUiEffects/initUnitAllBuffInfo) y 10 (searchItemFromInven(0x310) → setPopupInfo ×3 → setPopupNextStepType 17/18/19)

## Rev. 128 (2026-12-16, B-F5) — B-F5.8: st1 loop principal verificado — 14 llamadas confirmadas, loops updateOurUnit (índice 1) y updateEnemyParty (array +0xa0), corrección: exit 0x55b40 incrementa byte g1

## Rev. 129 (2026-12-16, B-F5) — B-F5.9: touch handlers press/release/dragTouchEvent 0x23104/0x2318c/0x23204 verificados — escalado de coordenadas condicional (GOT 0x7920c/0x79204/0x79208, helper 0x6f060 sin nombre), gates readyTouchPress, despacho isPad ×2

## Rev. 130 (2026-12-16, B-F2/Fase 2 [C05]) — B-F2.1: portada touchevent.c re-verificada contra ASM — CONFORME 1:1 sin correcciones; corrección propia: 0x6e9b8 = __divsi3 (dynsym #2402), no "helper sin nombre"

## Rev. 131 (2026-12-16, B-F2/Fase 2 [C05]) — B-F2.2: portada sceneinput.c re-verificada contra ASM — CONFORME 1:1 (cutSceneKey/cutSceneTouch/dialogTouch: gates, rects, putEvent sin deref, quirks de retorno)

## Rev. 132 (2026-12-16, B-F2/Fase 2 [C05]) — B-F2.3: portada questionpopup.c re-verificada contra ASM — CONFORME 1:1 (draw con color 0xcccccc + cursor izq/der según flag 0x10ede0; touch con wearItem mode 3/4 y play(0x1c) tras setPopupType(0))

## Rev. 133 (2026-12-16, B-F2/Fase 2 [C05]) — B-F2.4: portada uibox.c re-verificada contra ASM — CONFORME 1:1 (literal 0x2d2e59 @0x6166c, 4 corners + fill + marcador 0x17/0x14, loops __divsi3/__aeabi_idivmod)

## Rev. 134 (2026-12-16, B-F2/Fase 2 [C05]) — B-F2.5: portada questbookui.c re-verificada contra ASM — CONFORME 1:1 (touch rects/pages ceil, key dispatch -1/-2/-3/-4/-0x10/-5 con clamps pages*5, draw 13 bl en orden con pool 27 literales); 7 erratas de citación de hooks corregidas en header (drawGameUIBox 0x61670, drawGameUIWidthBox 0x61964, GRP_SetColor 0x69228, GL_SetFontType 0x6c278, drawThickString 0x61e82, GRP_FillBox 0x69370, drawSimpleText 0x622ac); sprintf PLT 0x1ad34 vs snprintf(0xff) documentado. FASE 2 carril B2 COMPLETA

## Rev. 135 (2026-12-16, B-M5/M5) — B-M5.1: PORT de la familia de vida de partículas — port/src/particle.{h,c} nuevos (init 0x67a5c, create 0x67b50 con quirks cuota-posterior y desfase obj-8+k*0x28, free 0x67c10, release 0x67c28, load 0x67c7c, freeimgs 0x67ce0; literales verificados) + golden espejo 7 casos con g_anParticleData real del ELF (0x7eee0); CORRECCIÓN §17.3: filas de ejemplo no eran los bytes reales. Suite 150/150, make all 0 warnings; wiring Makefile/rayapp = COORD

## Rev. 136 (2026-12-16, B-M5/M5) — B-M5.2: PORT de updateAllParticleObject 0x67d14 (0x1060 B) — dispatcher 18 casos 1:1 + Z-sort dirty flag de dos pasadas; CORRECCIONES al doc: jt casos 5/8 (0x680b4/0x6832c, no 0x680b8/0x68330), spawns casos 1-4 = m_anDiagonalDirection 0x79dcc (resuelve §36.29.2), vel 0x68928 = getRandom(5)+5, caso 7A dx = randSigned(estado) (no 50); variante B del caso 7 trazada (NUEVA); caso 6 vida 0xff/0x7d por decideRunByRandomRate(0x4b). Golden espejo tests/particle_update_test.py 10 casos 10/10 OK; suite 151/151; make all 0 warnings. wiring Makefile = COORD

## Rev. 137 (2026-12-16, B-M5/M5) — B-M5.3: PORT de drawParticleObject 0x68d74 (214 B) — gate tipo 4/6 vs bGraphicOption(0x79350)==2, subs estado 3, entry 0x7f110 {w,h,mod,flagα}, srcx=w*(timer%mod) via __aeabi_idivmod, p9=flag?7:0, GRP_SetAlpha(vida) 0x69230 + GRP_DrawSubImageEX 0x69668; callers resueltos: wrapper frontal 0x68e64 (efectos *(0x79d90) + partículas clase≠0) y drawBackAllEffect 0x68ed8 (clase==0 tras 0x679ac). Golden +4 casos draw (14/14); suite 151/151; make 0 warnings

## Rev. 138 (2026-12-16, B-M5/M5) — B-M5.4: PORT del sistema de imágenes de efectos 0x66b80-0x66ea8 — port/src/effectimg.{h,c} nuevos (init 0x66b80, makeEffect 0x66c64 con cuota DESPUÉS del alta y write en list[32], loader 0x66be0 con corte id<0, precarga 0x66ce8, set/get current 0x66d50/0x66d60, release 0x66d70 con quirks de marcas por posición k y corte j por marks[j]<0, freeAll 0x66e84); literales verificados (pool 0x79d8c, list 0x79d90, count 0x79d94, ids 0x79d9c, current 0x79da0, current_ids 0x79448, handles 0x79a3c 398, fm 0x79458). Golden espejo tests/effectimg_test.py 10 casos 10/10 OK; suite 152/152; make 0 warnings. wiring Makefile = COORD

## Rev. 139 (2026-12-16, B-M5/M5) — B-M5.5: PORT del dispatcher de dibujo de effect objects fcn.0006776c (0x6776c-0x678e2) — port/src/effectobj.{h,c} nuevos (dir por getMiniDirectionOld con re-llamado si byte IMPAR — CORRECCIÓN §19.1: era "< 0" —, idivmod frame/total, action = anim[tipo*0x50+dir*0x14+f], as records 0x14 con selector → (flag,flip) separado de flipType, is = iset[is_id*0xc+tipo*0x120], img id = is[+0], switch 6 especiales 0x62/0x8a/0xb9/0xba/0xc5/0xca como hooks, default alpha=((a*255)/10)^0xff con wrap + quirk scale>0xa → 0xa-scale, DrawImageEX 0x69736); pool de literales 0x678e4-0x67900 verificado (ancla 0x79eb4). Golden espejo tests/effectobj_test.py 10 casos 10/10 OK; suite 153/153; make 0 warnings. wiring Makefile = COORD

## Rev. 140 (2026-12-16, B-M5/M5) — B-M5.6: PORT 1:1 de 4 draws especiales de beams — drawRedRushBeam 0x67158 (dir bit0 → SetFlipType(3); DrawImageEX con *(0x79210)/ *(0x79214)), drawYellowFocusBeam 0x67190 (tabla *(0x79490) s8 pares por obj[5], x/y + 0x3c*t − cámara, switch case_uqi con 0x0f/0x60/0xff/0x52 etc., cola DrawImage 0x6964a + bucle DrawSubImage 0x69618 con y descendente), drawBossCanonBeam 0x67628 (sin tabla, alpha siempre 0xff, casos 1-2 iguales) y drawBossMardukBeam 0x676bc (switch de Focus, x/y directos — CORRECCIÓN §1.11: NO lee tabla de tipos). Golden extendido a 14 casos 14/14 OK; suite 153/153; make 0 warnings

## Rev. 141 (2026-12-16, B-M5/M5) — B-M5.7: PORT 1:1 de drawLaser 0x67260 (rayo Bresenham por división: adx>ady → x=x1+i, y=y1+flag*(i*ady/adx); contrario → y=y1+flag*i, x=x1+i*adx/ady con acumulador rezagado y wrap 32b; flag=(y1>y2)?-1:1; QUIRK +x: el eje x solo avanza desde x1; decideRunByRandomRate(100) devuelve SIEMPRE 1 → trazo grueso EX vivo, fino DS código muerto; cierre SetAlpha(100)+SetColor(color_line)+DrawLine(x1,y1,x2,y2)) — CORRECCIÓN §1.7 de contract_combate.md (firma: r0=img; dx/dy; flag; args DrawLine). effectobj_draw_laser en effectobj.c con 4 hooks nuevos (decide_rate/set_color/draw_line/draw_sub_image_ex); golden +6 casos (20/20); suite 153/153; make 0 warnings

## Rev. 142 (2026-12-16, B-M5/M5) — B-M5.8: PORT 1:1 de drawLaserEffect 0x673dc (switch frame sin signo, case_uqi tabla @0x673fc=02 15 40 40: caso 0→2 rayos, 1→4, 2 y 3 COMPARTIDOS→5, default >3/negativo→5 blancos; V=**(0x79200), W=**(0x791f8) doble-deref; color_line=0xffffff siempre, seg=0xff0000/0xffffff) y drawBossSkillLaser 0x67568 (firma (obj,img) con r1 vivo del dispatcher @0x6788a; A/B=cámaras **(0x79468/0x7946c); ±0xa sobre el par x, −0x7d común; colores 0xffffff/0xffff) — CORRECCIONES §1.8/§1.9 contract_combate. Dispatcher 0x6776c: los 6 draws especiales TODOS portados. Golden +4 casos (24/24); suite 153/153; make 0 warnings

## Rev. 143 (2026-12-16, B-M5/M5) — B-M5.9: PORT 1:1 de los wrappers de capa drawFrontAllEffect 0x68e64 (0x74 B) y drawBackAllEffect 0x68ed8 (0x78 B; el "0x2c8 B" de §1 era Ghidra fundiendo con helpers, §6.1) — slots 0x79d90/94 (efectos) y 0x79dbc/dc0 (partículas) resueltos pc-rel, gates rec[4]/rec[0x24]/rec[8], bl 0x679ac primero en back; QUIRK: NULL efectos corta loop 1, NULL partículas termina la función. effectobj_draw_front_all/back_all con hooks (sin dependencias nuevas). Golden +3 casos (27/27); suite 153/153; make 0 warnings
