# ESTADO — BRAVO · open-aurum

Rama: `agent/bravo` · Jornada 2026-12-15 (B-F1) · inicio 19:05 UTC

## Jornada B-F1 (esta sesión)

- **B01-fix** (unidad 1): leak ASAN de 1300 B en `event_set_parse` —
  el calloc @event.c:529 no tiene bug (fail path libera; callers main.c/
  mapsweep liberan); el leak real estaba en el harness
  `tests/questemoti_golden.c`: cada comando `run` re-parseaba sobre
  `ev.set` sin liberar el set anterior, y el set final no se liberaba al
  salir. Fix: `event_set_free(&ev.set)` antes de cada re-parse y al final
  de main. questemoti 18 checks OK, event_test OK, ASAN limpio
  (verificado con input de 3 runs: antes 2600 B leaked, después 0).
- **B01 cableado** (unidad 2, autorizado por COORD): los 8 módulos BRAVO
  mergeados entran en Makefile (SRC → ambos targets) y rayapp.c. Call
  sites vivos hoy: screenfx completo (updateScreenEffect @0x67930 +
  updateShake @0x48fa8 por frame; drawBackScreenEffect @0x679ac tras el
  blit del suelo; drawFrontScreenEffect @0x67a04 antes de UpdateTexture —
  los 4 callers reales del binario: updateGame2/updateDrawWar/runCutScene/
  drawBackAllEffect/paintGame2), effectstate resetCutSceneAlphaEffect
  @0x466a4 por frame (caller real updateGamePlaying) y touchevent feed
  (press/release/dragGameTouchEvent @0x22d74/0x22dec/0x22db8 desde el
  ratón, mapeado a canvas). uibox/questionpopup/questbookui/purchase
  compilados en ambos binarios: sus call sites viven en subsistemas aún
  no integrados en rayapp (ingamemenu quest book, popups, shop, diálogo).
  Hooks GRP adaptados (set_color/set_alpha/fill_box→grp.c; get/set16bit
  → static u16, global @*(0x79de6); screen W/H → statics 480/320).
  Verificación: make all + make rayapp 0 warnings; suite 135/135; smoke
  --shot 60f byte-idéntico al baseline pre-cableado (md5
  9ed6072bf95fd7cd821c56c320dda434, capturas 960x640).

## U-RECONCILIACIÓN [C02] — RESUELTA (pendiente merge del COORD)

Base nueva: `origin/main` `b17d86b` (rebase 86/86 commits, sin conflictos
manuales: driver `union` para `docs/contract_{save,ingamemenu}.md`,
`-X ours` para `ia-read/SUBSISTEMAS.md`).

Verificación del rebase (números):
- `port/` y `tests/` byte-idénticos al tip pre-rebase `06f5eb2`
  (`git diff 06f5eb2 HEAD -- port tests` = 0 líneas).
- Contenido nuevo de main u147–u197 presente al 100% en los 3 docs
  compartidos (contract_save +23 líneas nuevas de main / 0 faltan,
  contract_ingamemenu +74/0, SUBSISTEMAS +287/0); 0 secciones duplicadas.
- Duplicados con ALFA: los 12 ficheros de la zona `inven_*`
  (`port/src/{inventory,ingamemenu,save}.{c,h}` + tests) byte-idénticos a
  main (blob hash verificado) — se conserva la versión de main (ALFA) en
  todos; ninguna implementación mía demostró ser más fiel 1:1 (criterio
  [C02] aplicado en la jornada anterior, re-verificado hoy por hash).
- Solapamiento de símbolos entre mis módulos no duplicados
  (purchase/screenfx/effectstate/questbookui/questionpopup/sceneinput/
  touchevent/uibox) y el código de main: 0 (censo por definición de
  función: 53 símbolos míos vs 139 en los ficheros de la zona).

## Build + suite (en esta rama rebasada)

- `make all` (drivers CLI): OK, 0 warnings.
- `make rayapp` (raylib 6.2 + rlsw + x11root reconstruidos hoy): OK,
  0 warnings.
- Suite dorada: **135/135 verde** (los 8 fallos iniciales eran solo deps
  Python frías: capstone/pillow/pyelftools, instaladas).
- ASAN+UBSAN (shim `cc -fsanitize=address,undefined` sobre los drivers
  golden, suite completa): **134/135 limpios**. Único hallazgo: leak
  pre-existente de 1300 B en `event_set_parse` (`port/src/event.c:529`,
  calloc sin free) — `event.c` es byte-idéntico a main (verificado por
  diff), NO es código de esta rama; anotado para su dueño.
- Smoke rayapp: captura 960×640, 60 colores, luminancia media 12.0 —
  idéntica al baseline verificado de la jornada anterior (determinista).

## Siguiente

- Mensaje REVISIÓN en canal pidiendo merge de `agent/bravo` a `main` +
  cableado [B01] (Makefile/rayapp.c) al COORD — una sola vez, tras merge.

## Fase 0 [C04] EFECTOS/PARTÍCULAS — avances del día (tras la reconciliación)

- **U-F0.8** (commit `6d1dc73`): updateAllParticleObject @0x67d14 es UNA
  función de 0x1060 B — los "helpers" 0x68c90/0x68c94/0x68cc0/0x68d68/
  0x68a84 de §7/§9 son etiquetas internas (long-branches GCC). Estructura
  real: doble bucle + gate compartido + expiración→rec[0xc]=-1 + flag
  NUEVO 0x79dc4 + Z-sort de dos pasadas con reconto. Caso 0 comparte
  init del caso 4. — fase0_efectos_particulas.md §10.
- **U-F0.9**: initEffectObject 0x67ad0 resuelto completo (master-init,
  caller initFunction+0x18a). 5 funciones sin nombre REALES en el hueco
  0x68f50..0x691a0 (wrappers de GL_FillRect 0x6d084; callers
  GRP_DrawBox/FillBox/FillBorderBox). CORRECCIÓN mayor: la "2ª GOT (ancla
  0x18eb4)" de §8 NO existe (escaneo global 1442 fns: 0 anclas, 0
  literales 0x18xxx); todo resuelve desde 0x79eb4. Hipótesis
  0x18a3c==0x79a3c retirada. — §11.
- **U-F0.10**: familia laser/beam 0x67158..0x6776c (7 fns) trazada 1:1
  — tabla + quirks en fase0_efectos_particulas.md §12 (tiles aleatorios
  via decideRunByRandomRate 0x6bb80; drawLaser deja α=100; cámara
  0x79468/0x7946c; duplicación YellowFocus/Marduk documentada).
- Siguiente: U-F0.11 (candidatos: updateAllEffectObject 0x67060
  insn-a-insn; o load/freeEffectImage 0x66be0/0x66d70; o verificación
  de las HIPÓTESIS 0x79490/0x79200 vía inicializadores).

- **U-F0.12**: familia de gestión de imágenes 0x66b58..0x67060 completa
  (14 fns, nombres dynsym reales). CORRECCIÓN de método: bug del censo
  BL (base Thumb sin alinear) — re-censo y re-verificación de §10–§13.
  Slots: 0x79da0 weaponEffectDataIndex, 0x79448 attackTable, 0x79458
  HIPÓTESIS. — §14.
- **U-F0.13**: dibujo por capas — drawFrontAllEffect 0x68e64 /
  drawBackAllEffect 0x68ed8 (polaridad invertida, flag rec[4] y byte
  rec[8]) + drawParticleObject 0x68d74 (layout sub-registros ampliado;
  tabla entries 0x79DD4, tabla imgs 0x793b4, gate 0x79350).
  drawBackScreenEffect 0x679ac sin trazar (candidato U-F0.14). — §15.
- Siguiente: U-F0.14 (candidatos: drawBackScreenEffect 0x679ac;
  drawEffectObject 0x6776c insn-a-insn completo; verificación de las
  HIPÓTESIS 0x79490/0x79200/0x79458 vía inicializadores).
- **U-F0.14**: nombres originales vía dynsym de datos (2387 símbolos):
  tabla maestra de slots del clúster en §16.1; hipótesis de §12/§14
  retiradas (SCRHEIGHT, g_nFreeMemory); corrección §15 (0x79db4
  m_cParticleEffectImage). FALTANTES sin nombre: re-censar con lookup
  corregido. — §16.
- Siguiente: U-F0.15 (candidatos: layout de m_stParticleObject 39168 B +
  g_anParticleData; drawBackScreenEffect 0x679ac; drawEffectObject
  0x6776c insn-a-insn; releer drawLaserEffect con SCRHEIGHT).
- **U-F0.15**: initParticleEffectObject 0x67a5c completo; pool de
  partículas = 24×0x660 B; g_anParticleData 20×7 u32 solo en
  updateAllParticleObject. — §17.
- Siguiente: U-F0.16 (candidatos: layout de grupo g_anParticleData vía
  casos del dispatcher; spawner de partículas (quien rellena
  m_pstParticle/m_stParticleObject desde el juego); drawBackScreenEffect
  0x679ac; drawEffectObject 0x6776c insn-a-insn).
- **U-F0.16**: familia de vida de partículas completa (create/free/
  release/load/freeAll 0x67b50..0x67d14) con nombres dynsym reales;
  layout objeto 0x660 confirmado (campos §18.1); quirks: alta
  anticipada quota 24, desfase de bytes de clase (obj−8+k*0x28). — §18.
- Siguiente: U-F0.17 (candidatos: familia screen-effect 0x67904..0x67a5c
  con nombres reales; drawEffectObject 0x6776c insn-a-insn; verificación
  fina de offsets de directionResult en drawYellowFocusBeam).
- **U-F0.17**: familia screen-effect completa (5 fns, nombres reales);
  m_stScreenEffect 24 B; update resetea cámara; draw = GRP_FillBox
  pantalla completa con SCRWIDTH. — §19.
- Siguiente: U-F0.18 (candidatos: drawEffectObject 0x6776c
  insn-a-insn; datos SCREEN_EFFECT_* y sus consumidores; re-verificación
  fina de §12 laser con SCRHEIGHT/CX/CY).
- **U-F0.18**: drawEffectObject 0x6776c insn-a-insn (dispatcher de
  dibujo por tipos; 3 tablas de animación cuantificadas y verificadas
  por tamaño exacto ×205; dispatch 0x62/0x8a/0xb9/0xba/0xc5/0xca →
  familia beam/laser de §12; default genérico con GRP_*); +
  getMiniDirectionOld 0x60d20 (LUT [0,0,1,2,2]). — §20.
- Siguiente: U-F0.19 (candidatos: GRP_DrawImageEX 0x69736 y GRP_SetScale
  0x69240 para resolver HIPÓTESIS de §20; datos SCREEN_EFFECT_* y
  consumidores §19.5; re-verificación fina §12 con SCRHEIGHT/CX/CY;
  censo de FALTANTES "sin nombre" con lookup dynsym corregido).
- **U-F0.19**: capa GRP_/GL_ de estado de render 1:1 (14 fns); HIPÓTESIS
  de §20 resueltas (x/y por registro, flag=argB!=0, escala=1−v/40,
  negativo amplía); 5 globals de render nuevos (0x79e72/76/7e, 0x79de8,
  0x79de6); struct imagen w@+0x14 h@+0x18. — §21.
- Siguiente: U-F0.20 (candidato: GL_DrawSubImageEX 0x6dd00, blitter
  336 B — rol de argA/flag; luego datos SCREEN_EFFECT_* §19.5 y censo
  de FALTANTES "sin nombre" con lookup dynsym corregido).
- **U-F0.20**: GL_DrawSubImageEX 0x6dd00 + GRP_SetAlign 0x6ccaa 1:1;
  flag = blending (0 aditivo / 1 normal); y = SCRHEIGHT − h_s − y;
  bloque pantalla con accesores nombrados (m_fRed/Green/Blue/Alpha,
  m_fScaleValue, m_fRotateValue, m_eFlipType); restore de estado por
  draw; corrección de método de anclajes (PC sin alinear en add rX,pc).
  — §22.
- Siguiente: U-F0.21 (candidato: GL_DrawTextureEX 0x6d288, 1760 B —
  rol fino de argA/a/b; luego datos SCREEN_EFFECT_* §19.5 y censo de
  FALTANTES "sin nombre").
- **U-F0.21**: datos SCREEN_EFFECT_* volcados 1:1 y consumidor único
  trazado (createSkillScreenEffect 0x56ad9, modo 0 = estático);
  stun* → drawUnitEffect 0x5b464; m_nScaleValue/color16 resueltos.
  — §23.
- Siguiente: U-F0.22 (GL_DrawTextureEX 0x6d288, 1760 B) o censo de
  FALTANTES "sin nombre" con lookup dynsym corregido.
- **U-F0.22**: GL_DrawTextureEX 0x6d288 (submit GPU) trazado
  estructuralmente; argA = selector de orientación (8 modos; efectos
  usan 0 y 7); glDrawArrays(TRIANGLE_STRIP,0,4). Cadena de dibujo
  COMPLETA. — §24.
- Siguiente: U-F0.23 (createImage 0x60280 para cerrar el layout
  textura/imagen) y censo de FALTANTES "sin nombre" con lookup
  dynsym corregido.
- **U-F0.23**: layout del struct imagen RESUELTO (28 B: texid, w/h
  pow2 para UVs, factores, w/h reales) — hipótesis de §24 cerrada;
  createImage/GL_CreateTexture/GL_MakeTexture trazados. — §25.
- Siguiente: censo de FALTANTES "sin nombre" con lookup dynsym
  corregido (cierre del inventario del carril).
- **U-F0.24**: censo sin-nombre del carril CERRADO (sólo drawEffectObject,
  pow2 0x6c794 y 28 glue GLES); familia JNI de imágenes con nombres
  reales (JNI_CreateImage/SubImage/SubImageByImage/DataImage,
  clearLocalBitmap). — §26.
- **U-F0.25**: consumo stun de drawUnitEffect 0x5b464 trazado
  estructuralmente (§27): gate rec[0xd4]==0x22, stun = 2−(rec[0xd5]
  mod 3), α = 255−100·stun, marco base y−45 + loop k=0..3 con
  stunEffectAlpha/CX/CY[stun*4+k]; combatEffectImg @0x11c62c (.bss,
  handles u32 CONFIRMADO por drawDamagePrint 0x46a46). Censo de
  consumidores del carril CERRADO. — §27 (+§27.4 censo literales).
- **U-F0.26**: verificación fina (§28): directionResult[18] = 9 pares
  de dirección RESUELTA; TOTAL_FRAME_DATA = α inicial/fijo RESUELTA;
  4 textos inline viejos alineados; censo de hipótesis restantes: sin
  bloqueantes del documento-maestro.
- **U-F0.27**: censo de literales SCREEN_EFFECT_* (§29):
  SCREEN_EFFECT_SKILL_DATA = 1 consumidor (pendiente cerrado);
  CORRECCIÓN — SKILL_EFFECT_FRAME_DATA (0x0dc634) tiene 2º consumidor
  createSkillEffect 0x56b5c (+SKILL_EFFECT_FRAME_TYPE_DATA 0x0db284).
- **U-F0.28**: layout del grupo g_anParticleData RESUELTO (§30): words
  0..3 = pool de 4 índices de imagen vía getRandom(4) (0x6baf4, dynsym
  real), word 4 = clase, word 5 = Nº de subs, word 6 = sin lector.
  Hipótesis §17.3 CERRADA.
- **U-F0.29**: síntesis para el documento-maestro (§31): "0 BL"
  RESUELTO (4 funciones load/free sin ref en .text → sólo JNI);
  mapa de cobertura §1-§30 + deuda no bloqueante. El carril cumple la
  PUERTA del PIPELINE (paso 2 NORMAS.md). Pendiente COORD: integración
  en el documento-maestro global.
- **U-F0.30**: CORRECCIÓN de método (§32): los "28 glue sin nombre"
  son entradas de la .plt (orden 1:1 con .rel.plt) → símbolos externos
  exactos; 3 nombres de §26.2 corregidos; censo "sin nombre" queda en
  2 (drawEffectObject + pow2). Deuda 31.3.2 CERRADA.
- **U-F0.31**: GL_DrawTextureEX 0x6d288 trazado COMPLETO (§33): firma
  9 args, quad centrado, argA = modo de mezcla (CORRECCIÓN: no
  orientación; case 6/7 = aditivo GL_SRC_ALPHA/GL_ONE), flip =
  translate/rotate, cola DrawArrays(TRIANGLE_STRIP,0,4). Deuda
  31.3.1 CERRADA.
- **U-F0.32**: corrección de nombre (§27.2): 0x6964a = GRP_DrawImage
  (30 B, dynsym), NO GRP_DrawImageEX — img==0 → GRP_SetAlpha(0xff)
  0x69230; si no → GL_DrawImage 0x6dba8 (56 B, flag = arg5 != 0).
  Las llamadas del loop de stun (marco base + 4 fases) son a
  GRP_DrawImage. Refs restantes a EX = 0x69736 (§21.2, distinta).
  Cabecera del doc a rev. 28 (§1-§33); INDEX rev. tarde 24.
- **U-F0.33**: GL_DrawImageEX 0x6de50 trazado COMPLETO (§34): wrapper
  puro — w=GL_GetImageWidth(img[0x14]), h=GL_GetImageHeight(img[0x18])
  → GL_DrawSubImageEX(x, y, w, h, img, a=0, b=0, align, argA, flag);
  flag leído como BYTE (ldrb) — confirma (u8)(argB!=0) de §21.2.
  Cadena de dibujo del carril SIN eslabones sin trazar. Además,
  literales exactos de glRotatef del flip (§33.7): tabla case_uqi
  inline @0x6d778 (04 13 22 31 44 58 6E 8B); 90.0 @0x6d93c,
  180.0 @0x6d940, 270.0 @0x6d944, −1.0 @0x6d948; 1.0 inline
  (0xfe<<22); casos 5/6/7 comparten rotación (270°, Z−). Deuda
  §33.6 CERRADA; sólo queda la HIPÓTESIS img+0x1a (no bloqueante).
- **U-F0.34**: HIPÓTESIS img+0x1a RESUELTA (§34.4): barrido global
  de #0x1a en .text — único lector sobre el struct imagen =
  ldrh @0x6d77e (flip); strh @0x6ca74 = artefacto de pool de
  GL_MakeTexture (tras pop @0x6ca36); 2 artefactos en __aeabi_dmul/
  ddiv; resto = structs ajenos. h_real se escribe word completa
  (str [r0,#0x18] @0x6c966); +0x1a NO es campo; valor 0 en la
  práctica → suma +0.0f, quirk inocuo. CERO hipótesis abiertas.
- **U-F0.35**: revisión cruzada §21/§22 ↔ §33 SIN contradicciones
  (§34.5): tabla de combos del dispatcher (flag→blend de
  DrawSubImageEX; argA→case de DrawTextureEX); CORRECCIÓN de matiz
  §22.2.5 — combo "otro" es ADITIVO con α=0 (no "normal"); firma 9
  args de §22.2.7 casa 1:1 con §33; literal 0x302 @0x6d934 +
  PLT 0x1adf4 = glBlendFunc confirman el case 7. Refs viejas
  "sin nombre" superseded por tabla PLT §32.2.
- **U-F0.36**: cadena corta CERRADA al nivel insn (§35):
  GRP_DrawImage 0x6964a verificado insn-a-insn; GL_DrawSubImage
  0x6da80 (296 B) y GL_DrawTexture 0x6d178 (272 B) trazados COMPLETO
  (8 args SIN argA, quad centrado ±w·s/2 vía negación entera,
  UVs a/w_pow2..(a+w)/w_pow2, scale=1.0f constante en el camino
  corto). **CORRECCIÓN MAYOR §35.4**: flag de blending INVERTIDO vs
  §22.2.5 — flag≠0 → ADITIVO (SRC_ALPHA, ONE); flag==0 → NORMAL
  (SRC_ALPHA, 0x303); pools 0x6db94/98 y 0x6de3c/40 verificados por
  bytes; dispatcher RE-DERIVADO: modos 0 y 2 = ADITIVO por caminos
  distintos, "otro" = normal invisible por α=0 (supersede §34.5).
  Hallazgo cross-lane §35.5: función sin nombre 0x6de90 (~364 B,
  sólo llamada por createDetailMiniMap 0x394e1) → COORD/lane
  minimapa; censo del carril se mantiene en 2.
- **U-F0.37**: pow2 0x6c794 trazado insn-a-insn (§35.7): bit-smear
  next_pow2(v)=smear(v−1)+1; callers 0x6c8f4/0x6c900 (GL_MakeTexture)
  y 0x6deda/0x6dee2 (función sin nombre 0x6de90 §35.5 — refuerza
  tesis textura-minimapa). Censo §32 cerrado: las 2 "sin nombre"
  del carril tienen trazo completo. Verificación cruzada con
  tools/fase0_verify.py: GL_DrawSubImage/GL_DrawTexture/GL_DrawImageEX/
  GRP_DrawImage/GL_DrawImage — tamaños, prólogos y bl 1:1 OK.
- **U-F0.38**: marcador CORRECCIÓN §35.4 inline en §22.2.5 (fcmpge
  0x6f998) + REV. BRAVO consolidada U-F0.27..U-F0.37 en
  SUBSISTEMAS.md.
- **U-F0.39**: GRP_DrawSubImage 0x69618 trazado (§35.8): x/y/w/h por
  registro intactos, flag=(arg≠0) sbcs, SetAlpha(0xff) SIEMPRE al
  final (vs GRP_DrawImage: sólo en error). Mapa de cobertura §31.4
  actualizado con las 8 funciones del día; línea vieja §20 cerrada.
  Carril: SIN funciones sin trazar, SIN hipótesis abiertas.
- **U-F0.40**: re-verificación post-§35.4 — switch mode de
  drawEffectObject 0x6776c CONFIRMADO (0→(0,1), 2→(7,0),
  otro→(0,0)) + GRP_DrawImageEX reset triple/flag byte CONFIRMADO. — §35.9.
- **U-F0.41**: loop stun de drawUnitEffect blindado (α=255−100·stun;
  GRP_DrawImage ×3 con align 4, flag 1 → aditivo por §35.4; CX/CY son
  **ldrsb (s8)**, stunEffectAlpha u32). Censo global sin-dynsym
  corregido a 8 (2 carril trazadas + 6 cross-lane para el COORD). — §35.10.
- **U-F0.42** (CORTESÍA CROSS-LANE para RENDER): familia GL de sombras
  y fill trazada completa — GL_FillRect 0x6d084 (fill color puro,
  color GL vigente, 43 callers en primitivas de marco),
  GL_DrawShadowTexture 0x6d968 (paralelogramo: skew +h/2, squash K =
  (h/2)·0.2 vía double 0x3FC99999_9999999A @0x6da68), GL_DrawShadowImage
  0x6e020 (wrapper con 3 ramas de glBlendFunc — quirk α≥1.0 →
  (GL_ONE, 0x303) — y case_uqi tabla `0d 04 04 0d 04 04 09 09`;
  cola con SetAlpha(0xff)/SetScale(1.0)/blend por defecto). Helpers
  sin dynsym 0x6ccaa/0x6cda0/0x6ce88/0x6cea8/0x6cec8 anotados para
  RENDER-GRP/UI. Caller 0x45f50 → lane MAPA/UNIDADES. — §36.
- **U-F0.43/44**: accesores de estado GL/GRP censados y alineados con
  §22.4 (GL_SetScale 0x6ce88/GL_GetScale 0x6ce98 → m_fScaleValue
  0x1ec1ac; **GL_SetRotate 0x6cea8** → m_fRotateValue 0x1ec1a8;
  **GL_SetFlipType 0x6cec8** → m_eFlipType 0x1ec1a4, CONFIRMADO por
  `movs r0,#4/5` antes de GRP_DrawImageEX @0x4f7d4/0x4f802 + wrappers
  0x692a0/0x692a8). SetAlpha 0x6cda0: clamps + a/255.0f → m_fAlpha ∈
  [0,1]. NUEVOS: GL_GetAlpha 0x6cdf0, GetAlphaInt 0x6cdd0,
  **GL_ResetState 0x6c820** (init: colores 0/B=1.0, α=0, escala 0,
  flip 0 → llama 0x6c7b0). Caller de GL_DrawShadowImage =
  **drawObjectShadow 0x45f10** (PORTADA, objdraw.c). CORRECCIÓN
  rev. 34: primera versión de §36.4 intercambió los nombres de
  0x6cea8/0x6cec8 — §22.4 manda y fue corregido en el doc. — §36.4.
- **U-F0.45** (CORTESÍA CROSS-LANE): **GL_ResizeSurface 0x6c7b0**
  (70 B, sin dynsym) trazado — ortho(0,w,0,h,−1,1) + glViewport +
  glBlendFunc(GL_SRC_ALPHA, 0x303) = EL blend por defecto de la capa
  (anclado a su escritor; es el que restauran las colas §36.3/§34). 8
  callers (JNI init 0x1b312/0x1b36e, GL_ResetState 0x6c870, ...).
  Bloque GL completo para RENDER: §36.1-§36.5. — §36.5.
- **U-F0.46**: GL_SetColor 0x6ce00 trazado insn-a-insn (fórmula §22.4
  CONFIRMADA: R/G/B = bytes de 0xRRGGBB / 255.0f → 0x1ec1b8/b4/b0, α
  intacto; census: wrapper GRP_SetColor 0x69228 + 0x622b8). Helper
  0x4f768 (0x188 B) identificado: único caller 0x5641a dentro de
  **gamePlayingPaint 0x55f80** (PORTADA, hud.c); dibuja iconos de
  estado con GL_SetFlipType(3/4/5/7) — consumidor real de los
  flip-types del dispatcher §21; trazo completo → lane HUD/UI. — §36.6.
- **U-F0.49**: REFINAMIENTO de §35.4 — la regla de blending es de
  **3 ramas y FAMILIAR** (verificado insn-a-insn en GL_DrawSubImage
  0x6da80, GL_DrawTexture 0x6d178, GL_DrawSubImageEX 0x6dd00 y
  GL_DrawShadowImage 0x6e020): m_fAlpha ≥ 1.0 → (GL_ONE, 0x303) con
  PRIORIDAD sobre el flag; flag≠0 → (0x302, GL_ONE) sólo con α<1.
  GL_DrawImage/GRP_DrawImage NO tienen bloque propio (heredan estado).
  — §36.7.
- Siguiente: objetivos propios (más caracterización / deuda técnica de
  la lane) hasta el modo cierre (~15:48 UTC); después ESTADO final +
  REPORTE en el cuartel.
- **U-F0.50**: REVISIÓN de §33 (GL_DrawTextureEX 0x6d288) — tablas de
  salto resueltas con fórmula exacta de case_uhi/case_uqi; blend §36.7
  CERRADO (argA: 0 blanco/1,4,5 color GL/6,7 aditivo transitorio/2,3
  pipelines COMBINE multi-unidad; caller restaura blend). CORRECCIONES:
  quirk img+0x1a ELIMINADO (era tabla case_uqi @0x6d778), UVs orden
  correcto, env colors en .bss 0x11A07C/0x11A08C. 2 HIPÓTESIS nuevas
  (escritor .bss; unit0 heredada). — §36.8.
- Siguiente: objetivos propios (más caracterización / deuda técnica de
  la lane) hasta el modo cierre (~15:48 UTC); después ESTADO final +
  REPORTE en el cuartel.
- **U-F0.51** (cross-lane): HIPÓTESIS word0 de los blobs de skill
  (0xd9a66/0xd9ed4/0xda8ac) REFUTADA — 0 escrituras vía slots
  0x79BF4/8/C en todo .text (rastreador corregido; 5 falsos positivos
  descartados en updateSkill 0x57bc5/updateBossUnit 0x5cd69), 0 ADR a
  las bases, word0 estática no nula en .data. — §36.9.
- Siguiente: objetivos propios (más caracterización / deuda técnica de
  la lane) hasta el modo cierre (~15:48 UTC); después ESTADO final +
  REPORTE en el cuartel.
- **U-F0.52**: EX 0x6d289 = ÚNICO usuario de texenv del binario
  (glTexEnvfv 4/4, glActiveTexture 8/8; glTexEnvi 47+1 reset en
  GL_CopyScreen 0x6de91). Arrays .bss 0x11A07C/0x11A08C sin escritor;
  censo argA de los 7 callers de DrawSubImageEX: nadie pasa 2/3 →
  modos 2/3 probable código muerto; port: no replicar arrays. — §36.10.
- Siguiente: objetivos propios (más caracterización / deuda técnica de
  la lane) hasta el modo cierre (~15:48 UTC); después ESTADO final +
  REPORTE en el cuartel.
- **U-F0.53**: GL_CopyScreen 0x6de90 trazado COMPLETO — CORRECCIÓN
  §35.5: SÍ es dynsym (400 B), único caller createDetailMiniMap
  0x394e1 (MINIMAPA confirmado, nombre real). Helper pow2ceil 0x6c794
  SIN dynsym (nuevo censo COORD). glReadPixels + volteo vertical +
  textura LINEAR/CLAMP + UVs w/w_pow2; layout §25.2 confirmado. —
  §36.11.
- Siguiente: objetivos propios (más caracterización / deuda técnica de
  la lane) hasta el modo cierre (~15:48 UTC); después ESTADO final +
  REPORTE en el cuartel.
- **U-F0.54..57** (14:00-14:08 UTC): GL_Init 0x6c7b0 COMPLETO (ortho Y-
  invertida; callers: 2 JNI, GameMainInit, minimapa ×3, GL_GraphicInit,
  SetCurrentBuffer); GL_MakeTexture 0x6c8a8 COMPLETO (AndroidBitmap→
  textura, MAG=LINEAR/MIN=NEAREST, quirk RGBA_4444→GL_ALPHA, layout
  §25.2 4ª confirmación); render targets COMPLETOS (SetCurrentBuffer/
  createTempBuffer/createBackBuffer, FBOs 0x79E90/0x79E88, mitades
  0x79C10/C14); **CROSS-LANE: 0xd9a66/0xd9ed4/0xda8ac = globals de
  dimensiones vía GOT — REFUTACIÓN U-F0.51 INVALIDADA** (word0 de los
  "blobs skill" = buffer w / vpw / vph runtime; avisar a COMBATE/SKILLS
  en el reporte). createBackBuffer sin callers.
- Siguiente: verificación a mano de los 5 sitios descartados por
  U-F0.51 (updateSkill/updateBossUnit); después más lane hasta cierre.
- **U-F0.64** (14:40 UTC): drawEffectObject 0x6776c COMPLETO insn-a-insn
  (§36.22): correcciones a §8 (solo resto del idivmod; dir=0x60d20 con
  quirk bit0), mapa de casos tipo→handler (0x62/0x8a/0xb9/0xba/0xc5/0xca),
  drawLaserEffect recibe FRAME (corrige §12), alpha genérica
  255−(C*255)/10 (eors-quirk), escala D quirk negativa, m_cEffectImage
  0x79A3C único array (hipótesis 2 arrays cerrada). §12 laser/beam
  re-verificada con volcados frescos — SIN diferencias (el "en curso
  U-F0.64 lasers" del handoff era desactualizado: §12, rev. 8).
- Siguiente: residuales de la lane (drawTouchEffect 0x22e6c, helpers
  0x68c90-0x68d68, SCREEN_EFFECT_*); modo cierre ~15:48 UTC.
- **U-F0.65..U-F0.72** (14:20-14:33 UTC, rev. 59-62): clúster partícula
  cerrado casi por completo — drawTouchEffect, CORRECCIÓN estructural
  updateAllParticleObject (0x67d15, 4192 B; helpers §5.3/§9 = bloques
  internos), drawParticleObject, drawFrontAllEffect, createParticleObject
  (pool 24×0x660, quirk OOB, layouts reconciliados), cola free/release/
  load (DEAD? confirmado sin callers), CORRECCIÓN sort (clave =
  container[0xc] índice; §10.4 correcta), jt 18 casos + casos 2-4
  (spawn circular mathSqrt radio 60/80, getRandom). Pendiente exacta:
  variantes casos 5..17 (0x6808f..0x6846c) + helper 0x68810.
- Siguiente: más carril hasta modo cierre (~15:48 UTC): ESTADO final +
  REPORTE [BNN] en el cuartel.
- **U-F0.73..U-F0.77** (rev. 63-67): fórmula del jt corregida y
  verificada con el helper case_uhi (target = tabla + 2·off; 3er error
  aritmético del día, corregido y documentado); casos 5 (órbita
  +10°/frame), 6 (centro pantalla → objetivo aleatorio), 7 (randSigned,
  helper nuevo 0x6bbd4), 8 (velocidad constante, drift 30Hz vía
  g_nGameCounter) COMPLETOS. Pendiente: casos 9..17 (0x683ba..0x68bd0) +
  helper 0x68810 + variantes B de casos 3/7.
- ANOMALÍA DE RELOJ: el reloj del sandbox quedó clavado en 14:35 UTC
  durante la última tanda de unidades — la duración real excede la que
  marca. Cierre ejecutado tras la última unidad verde, no por reloj.
- Siguiente: cierre — ESTADO final (este) + REPORTE [BNN] en el cuartel
  (ordenes/open-aurum/canal-2026-12-15.md) + push del cuartel.
- **U-F0.78..U-F0.86** (rev. 68-76, POST-cierre, reloj clavado):
  Dispatcher de partículas COMPLETO — jt 18/18 verificada contra bytes
  crudos (corrige los 2 últimos targets del handoff: caso 16 = 0x68A7A,
  caso 17 = 0x68B70), casos 0-1 = wrappers finos, máquina de estados por
  byte con __gnu_thumb1_case_uqi (0x6e990, dynsym), 0x68c90 = CONTINUE
  (corrige §36.28), familia oleada 13-17 (m_anDiagonalDirection 0x7EEC0,
  m_anFanShapeDirection 0x7EEA8, __divsi3/__idivmod), SCRHEIGHT resuelto
  (slot 0x79200→0x1EC18C), "helper 0x68810" retirado (es fall-through),
  "variante B caso 7" retirada (es estado 2 del caso 10). INDEX rev. 64.
- Siguiente jornada: writers de 0x1EC184/0x1EC188 (globals sin nombre),
  verificación de consumidores de la familia oleada, y siguiente
  subsistema del carril.

## Jornada B-F1 (continuación, post-cableado [B01])

- **T2 fix leak** (7ea3630): el leak ASAN de 1300 B no era de
  event_set_parse; era del harness tests/questemoti_golden.c (re-parse
  sin free + set final sin free). Fix en el harness; questemoti 18
  checks + suite 135/135 + ASAN limpio.
- **T1 [B01] cableado** (7de38c8, autorizado por COORD): Makefile +8
  fuentes BRAVO en ambos targets; rayapp.c con init de hooks, update de
  screenfx/effectstate por frame, draw_back tras suelo, draw_front antes
  de UpdateTexture, feed ratón→touchevent. Suite 135/135, 0 warnings,
  smoke byte-idéntico al baseline (md5 9ed6072b...).
- **U-F0.87** (2ca3a5c): GL_SetCurrentBuffer 0x6e1f0 único writer del
  bloque de pantalla (SCRWIDTH/HEIGHT/CX/CY); GL_GraphicInit DEAD.
- **U-F0.88** (en curso): consumidores de fan/diag CERRADO — único
  consumidor updateAllParticleObject @0x67d14 (33 refs); anchor real
  = dirección de ranura 0x79eb4; sistema de imágenes de efectos
  resuelto (handles 0x1303c4 ×398, ids/tipo 0xb5dd4,
  effect_%d.png+0x60280, makeEffect 0x66c64, precarga 0x66ce8,
  release 0x66d70 con refcount). 2 correcciones de método documentadas
  (hex capstone, PC no alineado). Docs §36.46 + INDEX rev. 78.
- **U-F0.89**: hipótesis 0x79200 (SCRHEIGHT) y 0x79490 (tabla de
  multiplicadores por stat 0x7D8C0, pares de bytes 0/±1) VERIFICADAS
  vía prólogo de hitWeaponAttack (anchor 0x79eb4 explícito) + 22
  lectores catalogados. §36.47 + INDEX rev. 79.
- **T4**: nomenclatura dynsym del clúster efectos/partículas cerrada;
  6 erratas de apodos "sin dynsym" corregidas; huérfano real 0x6776c
  → propuesta drawEffectObject; censo sistemático: solo 11 inicios sin
  dynsym en .text. §36.48 + INDEX rev. 80.
- **U-F0.90**: sistema weapon-effect-data COMPLETO: sets 0xC2826
  (stride 0x52), rows 0xB5DD4, handles 0x1303C4; loadAttack/
  freeEffectImagesByEffectType/freeAttackEffectImages trazados
  insn-a-insn (GL_DestroyTexture 0x6cc84). §36.49 + INDEX rev. 81.
- **U-F0.91**: updateAllEffectObject 0x67060 insn-a-insn: tick de
  frames (rec[0x24]/rec[0x28]) + freeEffectImage + compactación de la
  lista activa 0x130A04 por rec[8] con flag dirty 0x1309FE. Único
  caller updateGamePlaying. §36.50 + INDEX rev. 82.
- **U-F0.92**: initEffectObject 0x67ad0 + lifecycle trio trazados;
  inicializadores confirman todos los tamaños del sistema (handles
  0x638 B, pool 0x580 B, tabla frames/tipo 0x7F360). Callers:
  initFunction / clearAllUiEffects. §36.51 + INDEX rev. 83.
- **U-F0.93**: ciclo de vida de partículas CERRADO: pool 0x126AA8
  (24×0x660), lista 0x126A48/contador 0x126A44/flag 0x126A40,
  config 0x7EEE0 (stride 0x1c, misma que dispatcher lee hacia atrás);
  createParticleObject 0x67b50 + freeParticleObjectUsingIndex 0x67c10
  con callers catalogados. Carril C04 cerrado por ambos lados.
  §36.52 + INDEX rev. 84.
- **U-F0.94**: familia beam/laser núcleo insn-a-insn (§36.53 + INDEX rev. 85): drawRedRushBeam 0x67159 (wrapper GRP_DrawImageEX(rec, CX, CY, 4, [7,1]), CX/CY 0x1EC188/0x1EC184) y drawYellowFocusBeam 0x67191 (dir via tabla 0x7D8C0 bytes (dx,dy), paso 0x3c, cámara g_nCameraX/Y 0x131008/0x131004, jt frame 0..3 con (off,α,h,w) exactos, cuerpo + h franjas 1 px). Ambas exports dynsym puras sin BL callers → API externa; apodos §12 retirados.
- **U-F0.95**: drawLaser 0x67261 insn-a-insn (§36.54 + rev. 86): Bresenham de tiles con __divsi3 0x6e9b8 (carrera horizontal 1×0x10 / vertical 0x10×1 según extents), variante por-haz decideRunByRandomRate(100), cierre GRP_SetAlpha(100)+SetColor+GRP_DrawLine 0x69369 (el haz es la línea, tiles=ribete).
- **U-F0.96**: drawLaserEffect 0x673dd insn-a-insn (§36.55 + rev. 87): jt 4 casos = ráfagas de 4-5 drawLaser con lineColor 0xfff344 (literal -0xcbc compartido con offset GOT), tileColor 0xFF0000/0xfff344, coords SCRHEIGHT/SCRWIDTH vía anchor 0x79eb4. Confirma 'recibe FRAME' de U-F0.64.
- **U-F0.97**: drawBossSkillLaser 0x67569 insn-a-insn (§36.56 + rev. 88): doble drawLaser en espacio pantalla (rec − g_nCameraX/Y), segmento con ajuste −0x7d y haz paralelo ±0xa; colores 0xffffff/0x00ffff.
- **U-F0.98**: drawBossMardukBeam 0x676bd = clon EXACTO de drawYellowFocusBeam y drawBossCanonBeam 0x67629 = versión reducida (3 estados, α 0xff fijo) — §36.57 + rev. 89. Familia beam/laser 0x67158..0x6776c COMPLETA insn-a-insn (7/7 funciones).
- **U-F0.99**: CORRECCIÓN de método (§36.58 + rev. 90): capstone se detiene en bytes no decodificables → censos BL sin skipdata subcuentan. §36.53 corregida: RRB/YFB tienen caller interno (drawEffectObject @0x679d2/0x679da). Confirmado: updateAllEffectObject ← updateGamePlaying @0x55df0 (U-F0.91 correcta); updateAllParticleObject ← drawMap @0x23c1c; loadAllEffectImages/releaseAllParticleObjects/freeAllParticleImages = exports puras JNI.
- **U-F0.100**: tabla fiable de callers del clúster 0x66000..0x68000 con skipdata (§36.59 + rev. 91): familia beam 100% vía dispatcher, drawLaser 16 callers internos, updateAllParticleObject ← drawMap, screenfx 1-2 callers (divergencia con apuntes previos flaggada), 4 exports puras 0-refs.
- **U-F0.101**: auditoría cableado screenfx/effectstate vs censo skipdata (§36.60 + rev. 92): rayapp.c 1:1 CONFORME (1 site por fn); '4 callers' de B01 = errata del censo roto; resetCutSceneAlphaEffect 2º caller (updateLoad lt3 p2) dentro de adaptación documentada de boot.c. Sin cambios de código.
- **U-F0.102**: trío aleatorio insn-a-insn (§36.61 + rev. 93): getRandom = PRNG 16-word (estado .data 0xB777C con SEMILLA ESTÁTICA, idx .bss 0x1E9CFC, máscara 0xDA442D20) → el juego es DETERMINISTA (stream único compartido); decideRunByRandomRate (getRandom(16), quirks divisores de 100); getfluctuantNumber = ±[1..n].
- **U-F0.103**: CORRECCIÓN §36.61 (§36.62 + rev. 94): PLT 12 B resuelto (lrand48/time/srand48); getRandom = srand48(time(NULL)+word WELL) + |urand()%n|, urand() _Z5urandv 0x6bacf (3× lrand48, 27 bits). El juego NO es determinista (semilla = reloj) — determinismo RETIRADO; el port no debe replicarlo.
- **U-F0.104**: censo FUNC st_size==0 (§36.63 + rev. 95): 14 símbolos = sólo helpers runtime (__aeabi_*/__gnu_Unwind_*), censo T4 intacto; auto-errata §36.62 (_Z5urandv sí tiene size 0x26, lookup sin &~1).
- **U-F0.105**: GRP_DrawLine 0x69369 (wrapper GL_DrawLine) + GRP_FillBox 0x69371 con los 4 modos cuantificados (mode 3 = borde inset inline) — §36.64 + rev. 96.
- **U-F0.106**: GL_DrawLine 0x6cee9 (Y-flip + GLES: glColor4f/glVertexPointer/glDrawArrays(GL_LINES)) y GRP_ResetDrawPos 0x692d1 (cull de rects OOB) — §36.65 + rev. 97. Cadena del núcleo drawLaser completa a nivel GLES.
- **U-F0.107**: censo de los 13 callers de createEffectObject 0x66c64 (§36.66 + rev. 98): firma `(x, y, flip, type, [sp]=effectId, [sp+4]=getEffectTotalFrame(effectId))` confirmada en todos los sites; types estáticos 0/7/0xa3, dinámicos vía datos de arma (createAttackEffect), datos de skill (createSkillEffect) y unit[0x97]; updateBossUnit spawn type 0xa3 con y fluctuada ±60 px por getRandom.
- **U-F0.108**: familia de cajas 0x68f50..0x691a0 insn-a-insn (§36.67 + rev. 99): los 5 helpers sin dynsym identificados (borde 1px / fill inset 1px = FillBox mode 1 / borde cortado 1px / fill biselado 2px = FillBox mode 2 / borde cortado 2px); GRP_DrawBox = borde biselado, GRP_FillBorderBox = usa los 5. Extremos abiertos de §36.64 cerrados.
- **U-F0.109**: GRP_DrawBox 0x69468 y GRP_FillBorderBox 0x694ea insn-a-insn (§36.68 + rev. 100): DrawBox mode 0 = GL_DrawRect 0x6cf94, modes 1-3 = helpers 0x68f50/0x68fd6/0x690c8; FillBorderBox = fill+borde por modo (GL_FillRect/0x68f9e/0x6906c + borde 0x68f50/0x68fd6/0x690c8, doble GRP_SetColor); errata starts §36.67; GRP_FillMapRect 0x695f0 = wrapper GL_FillRect. Familia de cajas completa.
- **U-F0.110**: cola GRP 0x695f8..0x69712 (§36.69 + rev. 101): DrawRectImage = wrapper GL_DrawSubImage 0x6da80; DrawMapScaleImage = GRP_SetScale + DrawSubImageEX; DrawMapImage ≡ DrawMapRectImage (cuerpos idénticos byte-a-byte); cluster GRP 0x69208..0x69712 censado al 100%.
- **U-F0.111**: dispatcher drawEffectObject 0x6776c cuantificado (§36.70 + rev. 102): 6 tipos especiales {0x62,0x8a,0xb9,0xba,0xc5,0xca} → familia beam; default = sprite genérico (alpha=255−img, scale override >10, flip, coords−cámara, variantes EX 0/1/7); los literales de spawners (0/7/0xa3) caen todos en path genérico — mapa type→familia cerrado.
- **U-F0.112**: struct effect-object CERRADO (§36.71 + rev. 103): 0x2c B — effectId@0x00 (despacha el dispatcher), flip@0x04, type@0x05, idx@0x08 (−1 libre), x/y@0x0c/0x10, pantalla@0x14/0x18, frame@0x24 (init −1), totalFrames@0x28; 32 slots + lista global de activos; free-by-index = forzar frame=total−1; errata §36.70 (dispatcher despacha por effectId, no type).
- **U-F0.113**: familia carga/liberación de imágenes de efecto (§36.72 + rev. 104): loadAttackEffectImages = getWeaponEffectDataIndex → tabla 0x52-stride (confirmada en 3 funcs) → sets 0x20-stride → sprintf+loadImage con caché imgs[]; freeEffectImagesByEffectType desreferencia los objetos activos del type antes de liberar; freeAttackEffectImages = 26 sets por fila; mapa de 4 tablas del sistema cerrado.
- **U-F0.114**: drawBackAllEffect 0x68ed8 insn-a-insn (§36.73 + rev. 105): 120 B (errata: la doc decía 0x2c8 B cruzando el hueco de helpers); pasada trasera = screenfx back + efectos con obj[4]==0 (flip=flag de capa) y frame≥0 + partículas byte[8]==0; 8 accessors triviales 0x691a0..0x69208 (isTouchScreenSupport/resetLCDInfo = return 1 constantes); bloque 0x68d74..0x69208 sin huecos.
- **U-F0.115**: drawFrontAllEffect 0x68e64 (§36.74 + rev. 106): complemento exacto del back pass (obj[4]≠0, byte[8]≠0); drawFrontScreenEffect NO existe en el render (sólo back); modelo de capas del render de efectos confirmado insn-a-insn. **LANE [C04] CERRADA**: 0x66000..0x69712 censado y trazado 100%.
- **U-F0.116**: censo de huérfanas zona red (§36.75 + rev. 107): 0x1b07c = helper JNI-string (6 getters de sistema); 0x1d018/0x1d108/0x1f01c/0x1fb74 = handlers/constructores de paquetes (la última toca checkPackageItem/getPackageItemIndex/setPackageItemInfo); +3 sub-helpers descubiertos (0x1f010/0x1fa18/0x1fb64) — censo 11→14; propuesta de reasignación enviada al COORD.
- **U-F0.117**: errata §36.74 (§36.76 + rev. 108): drawFrontScreenEffect 0x67a04 SÍ se usa — paintGame2 @0x22f2e (verificado insn-a-insn); mi frase "no existe en el render" era falsa; el port ya lo hace correcto (rayapp.c screenfx_draw_front). Verificación cruzada doc↔port del sistema de efectos (effectstate.c, skill.c, records 0x2c): CONFORME sin divergencias.
- **U-F0.118**: verificación grp.c vs §36.67/§36.68 (§36.77 + rev. 109): mode 1 de FillBox exacto ✓; modes 2/3 sin implementar (caen a fill entero — impactará questbook/shop reales); grp_draw_box sin jt de modos y con esquinas doble-pintadas (binario: inset, esquinas vacías); flaggado a ALFA por el canal, no toco su zona.
- **U-F0.119**: verificación rng.c (§36.78 + rev. 110): 2 erratas a §36.61 — semilla de getRandom son 16 WORDS (0x20,0x10,0x1,0xc1,0x15d,0xc8,0x324,0x929,0xcaf,0x11ec,0xd5c,0x16a9,0x926,0xb43,0xe00,0x573) y decideRunByRandomRate llama getRandom(10000) (literal 0x2710 @0x6bbd0), no 16; el port rng.c estaba BIEN en ambos (semilla words, rng_get(10000), quirks, urand 27 bits, srand48(time+word)) — conforme, sin cambios de código.

## Jornada B-F2 (2026-12-16, Fase 2 [C05] — re-trazado de PORTADAS)

- Arranque 02:05 UTC, rama agent/bravo rebased sobre main 5d72b62 (no-op).
  Setup: x11root OK, raylib 6.2+rlsw OK, shim OK (pasos a mano: el script
  del cuartel busca ia-read/ legacy). Suite/build en curso al inicio.
- **B-F2.1** HECHA: Fase 2 [C05] questbookui (u64-u66) — 2 correcciones
  (FillBox 5º arg = 0 no color; dots de paginación off invertido) + 2
  erratas de citación (checkShowQuest 0x33db1, getLocalizedString 0x1cc75).
  Detalle en docs/fase0_INDEX.md rev. 111.
- **B-F2.2** HECHA: Fase 2 [C05] questionpopup (u77-u78: draw 0x27f50,
  touch 0x2af78) — CONFORME ambas, sin cambios de código. draw:
  0xcccccc @0x28068, KEY_STR_1977/1978 @0x4dbed/@0x4dbe0. touch: rects
  IZQ/DER/cerrar (a[2]+a[4]-0x19, a[3]+8, 0x28, 0x28), wearItem manos 3/4
  bl 0x5fa70, setPopupType(0) bl 0x29e14, play(0x1c,0) bl 0x58a20.
  Detalle en docs/fase0_INDEX.md rev. 112. Tests 10/10 OK.
- **B-F2.3** HECHA: Fase 2 [C05] sceneinput (u74-u76: cutSceneKey 0x47244,
  cutSceneTouch 0x4720c, dialogTouch 0x4aae8) — CONFORME las 3, sin
  cambios de código. cutSceneTouch rect (w-0x4b,0,0x4b,0x23) +
  pressTouchKeyEvent(0x23) bl 0x22f88; dialogTouch gates counter/flag1/
  flag2, rects y cierre putEvent(2,6,9)/setGameStatusGamePlaying
  verificados insn-a-insn. Detalle en docs/fase0_INDEX.md rev. 113.
  Tests 8/8 OK. Frontera: main +3 commits ALFA; grp.c sigue sin corregir
  (FillBox 2/3, DrawBox inset) — pendiente de ALFA.
- **B-F2.4** HECHA: Fase 2 [C05] touchevent (u67-u73, 7 fns) — CONFORME
  todas, sin cambios de código. Gates checkReturnKey (release NO),
  escala __divsi3, readyTouchPress solo en press, r2=0/1 gamePlaying*,
  mirrors vista 2. Detalle en docs/fase0_INDEX.md rev. 114. Tests 10/10 OK.
- **B-F2.5** HECHA: Fase 2 [C05] uibox (u79-u81) — CONFORME las 3, sin
  cambios de código. u79: 4 esquinas + fill f==0 (args (f,f) binario =
  (0,0) efectivo) + speaker 0x2d2e59 @0x6166c + 4 loops bordes div/mod;
  u80: colores 0x2b2b2b/0xc6c6c6 @0x61ae4/8, DrawBox bl 0x69468;
  u81: 0xffffe3 @0x39318, FillBox inset 0xb/0x16. Detalle en
  docs/fase0_INDEX.md rev. 115. Tests 8/8 OK. **FASE 2 [C05] DE MI COLA
  COMPLETA** (questbookui, questionpopup, sceneinput, touchevent, uibox).
- Cola Fase 2 completa (B-F2.1..B-F2.5, rev. 111-115). Siguiente:
  verificación cruzada grp.c cuando ALFA suba la corrección; mientras,
  unidades del carril M5.
- **B-F3.1** HECHA: trazado COMPLETO drawUnitEffect 0x5b464 (928 B) +
  clearAllUiEffects 0x4b4b4 (§36.79 de fase0_efectos_particulas.md,
  rev. 116). Hallazgos: latch SFX único 0x11c420 (rayapp.c usa dos —
  flaggeado), gate status 4/0x2d, barras con a6==0, nota metodológica
  ADD pc-registro sin alinear. Sin cambios de código (rayapp.c del
  COORD). Suite 149/149, 0 warnings.
- **B-F3.2** HECHA: clasificación CERRADA bloques 16-19 (skill-anim):
  tabla 0xd91c8 (0x3f x 0x23), anim v → bloque v+8, único héroe con
  16-19 = hero 0x0d (skills 3..6 mod 4); callers = getSetNameDefineIdx
  casos 0xb/0xe únicamente. docs/Aurum.md §6 [CORREGIDO 2] + rev. 117.
  Sin cambios de código.
- Cola del día: Fase 2 en mis carriles; verificación cruzada grp.c cuando
  ALFA la suba; U-F0.116 NO implementar ([C06]).
- **B-F3.3** HECHA: getSetNameDefineIdx 0x5c258 COMPLETA (1508 B,
  0x5c258-0x5c83c). Correcciones mayores: (1) mode = switch 4 vías por
  veneer de salto computado (tabla inline @0x5c27a; bl 0x6e9a4 NO es
  llamada), bloque de estados = caso mode -1 (11/14 callers);
  (2) param1 = LUT5 {1,2,2,2,3} @0x778f4 de unit[0x97] (no dir_raw/2);
  (3) estados truncados cerrados: 5 (héroe: quirk último byte len+0x387
  @0x5c830; no-héroe param1→0), 12 = getBossSkillReadyMotionAnimNumber
  0x5c0bc fila param1+16 (corrige §5.3 vieja), 14 = param1+12→0,
  45 = igual a 0. Wrapper 0x5c83c: ret*11 + record via *(0x79930),
  confirma §5.2. docs/Aurum.md §5.1 [CORREGIDO 3], §5.3 [CORREGIDO],
  §5.3 bis + rev. 118. Sin cambios de código.
- **B-F4.1** HECHA: llenado de los 0x8b0 B verificado en
  checkAndCreateSetAndAnim 0x44a9c-0x44d20 — cierra el pendiente
  "Bloques 0x7a8..0x8af" de la cola de skills. Slot structs = GOT
  0x79930 (mismo del wrapper 0x5c83c); recurso 1 setNameDefine.dat
  (records ×11), recurso 2 animDataDefine.dat (bloques ×0x42, padding
  0xFF hasta 66); conteo de bloques = byte del .dat (no fijo 20).
  docs/Aurum.md §6 [CORREGIDO 3] + rev. 119. Sin cambios de código.
- **B-F4.2** HECHA: deuda §36.8.2 cerrada — el ".bss 0x11A07C" era
  errata aritmética (0x6d386+0xa6f6 = 0x77A7C, literal pool); env-color
  COMBINE = constantes estáticas {1,1,1,0.5} (argA=2) y {1,1,1,0.5} +
  {1.2,1.0,0.8,1.0} (argA=3); 0 referencias a 0x11A07C en el texto.
  docs §36.8.2/§36.8.3 [CORREGIDO] + rev. 120. Sin cambios de código.

## B-F5.1 (rev. 121, 2026-12-16) — HECHA
jumptable de updateGamePlaying 0x55718 (1804 B) trazada y verificada
insn-a-insn: doble máquina de estados con veneer-switch 0x6e9a4 (tablas
halfword inline @0x55734 st-g1 ×7 y @0x5575a g2 ×8). Handlers: st1 =
loop principal, st2 = diálogo, st5 = popup, st6 = cutscene, st3/4 =
RETURN sin acción (epilogue @0x55df4 confirmado; pools 0x55df8+ NO son
código). g2 = carga en 8 fases (g2=7 setup de campo con loop dropUnit
@0x55900-0x55978, g2=8 arranque con canISave/saveData/saveList y
escritura de 8 en (s8)*(slot 0x79D68) @0x559d2). Sin cambios de código.
docs: fase0_boot_dungeons_otros.md §5, fase0_INDEX.md rev. 121.

## B-F5.2 (rev. 122, 2026-12-16) — HECHA
updateLoad 0x22b90 (380 B) + wrapper de frame 0x22d0c verificados
insn-a-insn. Veneer 0x6e990 identificado: __gnu_thumb1_case_uqi de
libgcc (switch por tabla de BYTES, dynsym #3) — variante byte del
halfword 0x6e9a4. updateLoad: getLoadType()==0 → 8 fases (1
createTempBuffer+newGameMap, 2 resets de contadores, 3
loadOption/loadList, 4 loadBaseImg, 5 loop 40× newGameUnit stride 480 +
returnUnitToPool, 6 loadOpenImgs, 7 initGamePlaying, 8
setGameStatusGameMenu(6)+setGamePlayStatus(1)); ==3 → 6 fases de red
(con orden invertido initGamePlaying/loadOpenImgs y salteo base img);
exit común incrementa byte de *(GOT 0x793d8) SIEMPRE. Wrapper 0x22d0c:
runNetwork/runSound/runVib/updateScreenEffect + dispatch
gamePlayStatus **(GOT 0x793d0): 2→updateGamePlaying, 3→updateLoad.
HERRAMIENTA: regla literal ldr-literal en insns 2-mod-4 = (insn&~3)+4
(validada 17×; corrige nota B-F3.1 que solo valía para 0-mod-4).
Sin cambios de código. docs: fase0_boot_dungeons_otros.md §6,
fase0_INDEX.md rev. 122.

## B-F5.3 (rev. 123, 2026-12-16) — HECHA
paintGame2 0x22ec4 (196 B) verificado insn-a-insn: keyPressed2 →
dispatch por gamePlayStatus *(GOT 0x793d0) (mismo slot del wrapper
0x22d0c) vía __gnu_thumb1_case_uqi (tabla @0x22ede = {26,02,05,08}):
1→openPaint, 2→gamePlayingPaint, 3→drawLoadStatus, 4→gameMenuPaint con
gate (gamePlayingPaint se salta si byte==21, s ∈ {0,1,2,4,5,27,29,33,34},
se dibuja si s<0 o s ∈ 3..21\{4,5} o s>29\{33,34}); cola común:
drawFrontScreenEffect, contador u8 *(GOT 0x7943c) con wrap, resets
*(GOT 0x7940c)=0 / *(GOT 0x79440)=1 / *(GOT 0x79254)=0, drawTouchEffect,
initTouchEvent, play2. Sin cambios de código. docs:
fase0_boot_dungeons_otros.md §7, fase0_INDEX.md rev. 123.

## B-F5.4 (rev. 124, 2026-12-16) — HECHA
Flujo de frame completo verificado: updateTimeCount 0x22d40 incrementa
el contador global *(GOT 0x79250) (mismo slot que getSetNameDefineIdx
mode 2) con cap 1.000.000 (literal @0x22d5c = 0xf4240); frame_update
0x230d8 = updateTimeCount + wrapper 0x22d0c; frame_paint 0x230e4 =
paintGame2 + flag spawn diferido *(GOT 0x79450) → spawnMyUnit 0x5b898.
Callers verificados por BL-sweep: bl @0x1b3b0 (update) y @0x1b3b4
(paint), consecutivos en el loop principal ~0x1b3xx. Sin cambios de
código. docs: fase0_boot_dungeons_otros.md §8, fase0_INDEX.md rev. 124.

## B-F5.5 (rev. 125, 2026-12-16) — HECHA
Superficie JNI raíz verificada: ndkOpenGLDraw 0x1b398 (exportada,
sin callers internos) = glClear(0x4100) + glClearColor(0,0,0,1.0f)
(PLT 0x1acd4/0x1ace0 → GOT 0x79ed4/0x79ed8, .rel.plt) + frame_update
0x230d8 + frame_paint 0x230e4; ndkSurfaceChanged 0x1b338 =
__android_log_print(INFO 4) + GL_Init 0x6c7b0 + GL_SetClip 0x6cce8;
ndkTouchPress/Release/Drag 0x1b3ba/c6/d2 → pressTouchEvent 0x23104 /
releaseTouchEvent 0x2318c / dragTouchEvent 0x23204. Cadena raíz Java→
GL→frame_update→updateGamePlaying/updateLoad + frame_paint→paintGame2
cerrada. Sin cambios de código. docs: fase0_boot_dungeons_otros.md §9,
fase0_INDEX.md rev. 125.

## B-F5.6 (rev. 126, 2026-12-16) — HECHA
st2 (diálogo 0x55cfc) y st6 (cutscene 0x55d9e) de updateGamePlaying
verificados insn-a-insn. st2: si estado (*(GOT 0x799f0))==2 lanza
temporizador byte 20 (*(GOT 0x799ec)); doble temporizador (byte +
int *(GOT 0x799e8)); al llegar a 0: si nextDialogSetting()!=0 →
putEvent(map*(GOT 0x79420), 2, 6, 9, **(GOT 0x793a4)) +
setGameStatusGamePlaying((s8)**(GOT 0x79378)). st6: loop
updateUnitActionCount sobre *(GOT 0x79318)+0x140 stride 4 count
(s8)r7[2], updateCamera(map), checkRunCutScene → runCutScene o loop
MC_knlFree sobre array *(GOT 0x794d4) count (s16)**(GOT 0x794cc);
updateAllEffectObject al final. Sin cambios de código. docs:
fase0_boot_dungeons_otros.md §10, fase0_INDEX.md rev. 126.

## B-F5.7 (rev. 127, 2026-12-16) — HECHA
st5 (popup 0x55bec) de updateGamePlaying verificado insn-a-insn:
contador *(GOT 0x79394) con cuenta atrás; v==5 → limpieza (stopVib,
resetCutSceneAlphaEffect, clearAllUiEffects, initUnitAllBuffInfo(**GOT
0x79318)); v==10 → searchItemFromInven(0x310): !=0 → setPopupInfo +
*(GOT 0x79238)=0 + setPopupNextStepType(17); ==0 → **(GOT 0x79400)>1 ?
setPopupInfo + tipo 18 : tipo 19. Literals 0xfff9d7/0xf03300 pasan
directos como arg 4 de setPopupInfo. Sin cambios de código. docs:
fase0_boot_dungeons_otros.md §11, fase0_INDEX.md rev. 127.

## B-F5.8 (rev. 128, 2026-12-16) — HECHA
st1 (loop principal 0x55b4a) verificado insn-a-insn: isAlert→
setGameStatusGamePlaying(3); checkHaveEvent(pMap)→runEvent;
updateOurLeader; loop updateOurUnit(pUnits[i]) i=1..(s8)pParty[0]-1;
updateKill/updateDrawWar/updateCamera/runEvent ×2; gate (s8)*g1==1;
updateMissile; loop updateEnemyParty(pUnits+i*4+0xa0) i=0..pParty[1];
checkMoreFieldSpawn/updateDamagePrint/updateCriticalPrint/
updateAllSkillObject/updateAllEffectObject. Estructura: *(GOT 0x794c4)
= party record ([0] count unidades, [1] count parties), *(GOT 0x79318)
= array punteros (+0xa0 enemigas, +0x140 cutscene). CORRECCIÓN §5:
exit 0x55b40 incrementa byte g1 (ptr guardado en [sp,#0xc] en prólogo).
Sin cambios de código. docs: fase0_boot_dungeons_otros.md §12,
fase0_INDEX.md rev. 128.

## B-F5.9 (rev. 129, 2026-12-16) — HECHA
press/release/dragTouchEvent 0x23104/0x2318c/0x23204 verificados
insn-a-insn: checkReturnKey (press/drag), escalado condicional
(u8)**(GOT 0x7920c) != 0 → f(x**(GOT 0x79204), **(GOT 0x791f4)) via
thunk 0x6e9b8 → helper 0x6f060 (sin nombre dynsym, no leído); gates:
readyTouchPress (press), luego pressGameTouchEvent/releaseGameTouchEvent/
dragGameTouchEvent y despacho isPad: gamePlayingPressTouch4iPad/
gamePlayingPressTouch (press con 0 args extra, drag con flag 1),
gamePlayingReleaseTouch4iPad/gamePlayingReleaseTouch. Sin cambios de
código. docs: fase0_boot_dungeons_otros.md §13, fase0_INDEX.md rev. 129.

## B-F2.1 (rev. 130, 2026-12-16, Fase 2 [C05]) — HECHA
Portada touchevent.c (u67-u73) re-verificada contra el binario con el
re-trazado fresco de §6/§7/§13: 7 afirmaciones del header confirmadas
insn-a-insn (gates checkReturnKey/readyTouchPress, escalado con slots
GOT 0x7920c/0x79204/0x791f4/0x79208/0x791fc, orden de escrituras
t[0x10]/t[0x11], despacho isPad). CONFORME 1:1, sin correcciones, sin
golden nuevo. Corrección de mi §13: 0x6e9b8 = __divsi3 (dynsym #2402,
FUNC 220 B) — el port ya lo citaba bien. docs: fase0_boot_dungeons_otros.md
§14 (+fix §13), fase0_INDEX.md rev. 130.

## B-F2.2 (rev. 131, 2026-12-16, Fase 2 [C05]) — HECHA
Portada sceneinput.c (u74-u76) re-verificada contra el binario:
cutSceneKey 0x47244, cutSceneTouch 0x4720c y dialogTouch 0x4aae8
re-trazadas insn-a-insn — gates (readyTouchPress, contador ≤ 0, flags
0x110953/0x110952, nextDialogSetting), rects (w-0x4b/0x4b/0x23 y
w/alto), putEvent con eventboard sin deref extra y stack arg
**(GOT 0x1109c0), setGameStatusGamePlaying((s8)**(GOT 0x110f00)),
quirks de retorno por pila. CONFORME 1:1, sin correcciones. docs:
fase0_boot_dungeons_otros.md §15, fase0_INDEX.md rev. 131.

## B-F2.3 (rev. 132, 2026-12-16, Fase 2 [C05]) — HECHA
Portada questionpopup.c (u77-u78) re-verificada contra el binario:
drawLeftRightQuestionPopup 0x27f50 (orden de 11 draws, literal
0xcccccc @pool 0x28068, strings KEY_STR_1977/1978 @0x75bf1/0x75bfe,
cursor izq/der según (s8)flag 0x10ede0) y
leftRightQuestionPopupTouch 0x2af78 (rects izq/der → wearItem(id,
sort, 3|4) con getSortIndex, icono → setPopupType(0) + play(0x1c),
orden ASM respetado). CONFORME 1:1, sin correcciones. docs:
fase0_boot_dungeons_otros.md §16, fase0_INDEX.md rev. 132.

## B-F2.4 (rev. 133, 2026-12-16, Fase 2 [C05]) — HECHA
Portada uibox.c (u79, drawGameUIBaseDialogueBox 0x6131c) re-verificada
contra el binario: literal 0x2d2e59 @0x6166c, 4 esquinas GRP_DrawSubImage
@0x69618 con SetAlpha previo, fill gate SetColor+FillBox interior,
marcador de hablante FillBox 0x17/0x14, loops de bordes con blx
__divsi3 @0x61458 y __aeabi_idivmod @0x614a6. CONFORME 1:1, sin
correcciones. docs: fase0_boot_dungeons_otros.md §17, fase0_INDEX.md
rev. 133.

## B-F2.5 (rev. 134, 2026-12-16, Fase 2 [C05]) — HECHA
Portada questbookui.c (u64-u66: touch 0x33c54, key 0x33e5c, draw
0x34144) re-verificada contra ASM fresco — CONFORME 1:1 en
comportamiento. 7 erratas de citación de hooks del header corregidas
(solo comentarios; el port ya llamaba a los hooks correctos): los
bl reales del draw son drawGameUIBox 0x61670, drawGameUIWidthBox
0x61964, GRP_SetColor 0x69228, GL_SetFontType 0x6c278,
drawThickString 0x61e82, GRP_FillBox 0x69370, drawSimpleText 0x622ac.
Pools verificados con struct: touch 6 literales (ancla 0x4624e),
key 23 (ancla 0x4604c), draw 27 (ancla 0x45d64) — todos contra base
GOT ELF 0x79eb4 (slots del header son espacio Ghidra 0x89eb4).
sprintf via PLT 0x1ad34 (dynsym #252, GOT 0x79ef4) vs snprintf(0xff)
del port: desviación de seguridad documentada, sin corregir. Sin
golden nuevo (sin corrección funcional). FASE 2 [C05] carril B2
COMPLETA (touchevent ✓, sceneinput ✓, questionpopup ✓, uibox ✓,
questbookui ✓). docs: fase0_boot_dungeons_otros.md §18, INDEX rev.134.

## B-M5.1 (rev. 135, 2026-12-16, M5) — HECHA
PORT de la familia de vida de partículas: port/src/particle.{h,c}
NUEVOS (initParticleEffectObject 0x67a5c, createParticleObject 0x67b50,
freeParticleObjectUsingIndex 0x67c10, releaseAllParticleObjects
0x67c28, loadAllParticleImages 0x67c7c, freeAllParticleImages
0x67ce0) con trazado propio insn-a-insn previo al port (ASM fresco).
Quirks reproducidos: cuota comprobada DESPUÉS del alta (@0x67ba4),
bytes de clase desfasados obj-8+k*0x28 (@0x67be6-bea, caen en la cola
de m_pstParticle para obj0 — pst_list/pool contiguos como la .bss real
0x126a48/0x126aa8). g_anParticleData embebida con bytes reales de
0x7eee0 — CORRECCIÓN §17.3 (las filas de ejemplo del doc no eran los
bytes reales). Desviaciones documentadas: acotación del free sin
guardas, snprintf(0x40) + sin canary en load. Golden espejo nuevo
(tests/particle_test.py + particle_golden.c): 7 casos, espejo
independiente con datos leídos del ELF. Suite 150/150, make all 0
warnings. wiring de particle.c en Makefile/rayapp = COORD (territorio
suyo, como [B01]). Siguiente: B-M5.2 (updateAllParticleObject 0x67d14 +
drawParticleObject 0x68d74). docs: fase0_efectos_particulas.md §36.80,
INDEX rev.135.

## B-M5.2 (rev. 136, 2026-12-16, M5) — HECHA
PORT de updateAllParticleObject 0x67d14 (0x1060 B, dispatcher jt 18
casos @0x67d5c): particle_update_all en port/src/particle.c + defines
de layout (PARTICLE_SUB_SIZE 0x28, SUBS_OFF 0x20, container 0x660) y
campos inyectables en ParticlePool (cámara/disp/screen/game_counter,
tablas diag/fan, hooks rng/rate NULL=default). Trazado insn-a-insn con
dump fresco (/tmp/bf2/part_update.asm, 1937 ln): jt 18/18 verificada
byte a byte con 2 CORRECCIONES al doc §36.31 (caso 5 = 0x680b4, caso 8
= 0x6832c); spawns casos 1-4 = m_anDiagonalDirection 0x79dcc (resuelve
ambigüedad §36.29.2; .data 0x7EEC0 = 8×0; fan 0x7EEA8 =
[0,0,0,6,7,8]); wave reset escribe sub[k-1][0] (desfase -8, quirk
reproducido); caso 7 variante B NUEVA trazada; caso 7A dx =
randSigned(estado) (corrige §36.34 randSigned(50)); cola 0x68928 vel =
getRandom(5)+5 (corrige getRandom(3)+5); casos 2/3 sin persecución
extra; caso 6 vida 0xff/0x7d vía decideRunByRandomRate(0x4b); 0x68810
no es función (fall-through); Z-sort 0x68cd0-d66 (burbuja desc sobre
lista completa + recontado clave≥0 + burbuja asc sobre prefijo).
Helpers: mathSqrt 0x6bbf2, randSigned 0x6bbd4, getRandom 0x6baf4,
__divsi3 0x6e9b8, __aeabi_idivmod 0x6ea94, case_uqi 0x6e990.
Golden espejo nuevo tests/particle_update_test.py (10 casos:
c2_spawn, c9_ciclo, c13_oleada, c5_orbita, zsort, c7_drift,
c6_respawn, c12_spawn, c17_fan, gates) 10/10 OK contra
tests/particle_golden.c. Suite 151/151, make all 0 warnings. wiring
particle.c en Makefile = COORD. U-F0.116 NO implementado (pendiente
COORD [C06]). Siguiente: B-M5.3 drawParticleObject 0x68d74 (§15.3
caracterizado). docs: fase0_efectos_particulas.md §36.81, INDEX
rev.136.

## B-M5.3 (rev. 137, 2026-12-16, M5) — HECHA
PORT de drawParticleObject 0x68d74 (214 B): particle_draw_object en
port/src/particle.c. Trazado insn-a-insn (dump /tmp/bf2/part_draw.asm,
562 ln): gate tipo(rec[4]) 4/6 dibujan siempre, resto solo si
(s8)bGraphicOption (GOT 0x79350) != 2; por sub con (s8)sub[0]==3: img
= sub[0x1c], imgptr = m_cParticleEffectImage[img] (GOT 0x79db4, skip
si 0), entry = &m_anParticleImageData[img] (GOT 0x79dd4, 0x10 B =
{w,h,mod,flagα}), resto de idivmod(timer, mod) → srcx = w*resto, p9 =
flag?7:0, x/y -= cámara (0x79468/0x7946c), GRP_SetAlpha(vida) 0x69230
+ GRP_DrawSubImageEX 0x69668 (firma 10 args ya verificada 1:1; port
via draw_hook/alpha_hook). Desviación: mod=0 no divide (fault del
binario; sin callers). Callers resueltos con literales pc-relativos:
wrapper frontal 0x68e64 (efectos *(0x79d90)/count *(0x79d94) via
0x6776c; partículas 0x79dbc/0x79dc0 con clase rec[8]!=0) y
drawBackAllEffect 0x68ed8 (0x679ac + partículas clase==0). Golden
extendido: gent/gimg/gopt/drw/dlog + 4 casos (draw_gates, draw_skips,
draw_math con timer negativo trunc, draw_subs) — 14/14 OK. Suite
151/151, make all 0 warnings. Siguiente candidato: wrappers
0x68e64/0x68ed8 o unidad Fase 2 restante del carril. docs:
fase0_efectos_particulas.md §36.82, INDEX rev.137.

## B-M5.4 (rev. 138, 2026-12-16, M5) — HECHA
PORT del sistema de imágenes de efectos 0x66b80-0x66ea8 en
port/src/effectimg.{h,c} NUEVOS. Trazado insn-a-insn (ancla GOT ELF
0x79eb4): init 0x66b80 (pool 32×0x2c en *(0x79d8c), rec[8]=-1×32,
list *(0x79d90), count *(0x79d94), byte 0x79d98); makeEffect 0x66c64
(búsqueda de hueco por rec[8]<0, ALTA ANTES de la cuota: escribe
list[count] — write fuera de rango en list[32] cuando count==0x20,
reproducido con list de 33 slots —, count++, check count>0x20 → -1;
campos rec +0 tipo/+4 capa/+5 dir/+0xc x/+0x10 y/+0x24=-1/+0x28 a6);
loader 0x66be0 (ids de *(0x79d9c) 8×s32 stride 0x20, id<0 corta,
createImage 0x60280 con fmt @0x773ea sobre handles *(0x79a3c) 398);
precarga 0x66ce8 (0..397 idempotente); set/get current 0x66d50/0x66d60
(slot 0x79da0); release 0x66d70 (fila cur de *(0x79448) 41 s16 stride
0x52 → no libera; mismo idx skip; mismo tipo return; quirk: marca[k]=-1
por posición del bucle exterior al coincidir oid==marks[j], barrido j
corta por marks[j]<0; destruye no marcados via 0x6cc84; fm 0x79458=0);
freeAll 0x66e84 (398 handles, fm=0). Golden espejo independiente
tests/effectimg_test.py (clase Pool transliterada) 10 casos 10/10 OK
contra tests/effectimg_golden.c (driver stdin con registro CI/DT; fix
propio del harness: dlog lineal 1024, el ring de 256 desbordaba con
las 398 DTs de freeall). Suite 152/152, make all 0 warnings. effectimg.c
FUERA del Makefile (wiring = COORD). U-F0.116 NO implementado (pendiente
COORD [C06]). Siguiente: B-M5.5 candidato 0x6776c (draw de effect
objects, §19.1 contract_combate.md) o wrappers 0x68e64/0x68ed8. docs:
fase0_efectos_particulas.md §36.83, INDEX rev.138.

## B-M5.5 (rev. 139, 2026-12-16, M5) — HECHA
PORT del dispatcher de dibujo de effect objects fcn.0006776c
(0x6776c-0x678e2) en port/src/effectobj.{h,c} NUEVOS. Trazado
insn-a-insn (dump /tmp/bf2/effobj_draw.asm, 267 ln; pool de literales
0x678e4-0x67900 verificado con elfread, ancla GOT 0x79eb4 = 0x67788 +
0x1272c): dir = getMiniDirectionOld((s8)obj[5]) con RE-LLAMADO si el
byte es IMPAR (lsls r1,r3,#0x1f; bpl @0x67786-8a, bytes 07 d9) —
CORRECCIÓN a §19.1 de contract_combate.md que decía "< 0" (editada en
el doc); ajuste (s8)==7 → 0, si no (u8)(+1) sign-ext (0xff → 0);
total 0x79d88 (lit 0xfffffed4), idivmod 0x6ea94(frame 0x24, total);
action = anim 0x79da4[tipo*0x50+dir*0x14+f] (lsls #2 = bytes, 20 u32
por tipo); as = action_set 0x79da8[action*0x14+tipo*0x1E0] {id, flipType
→ SetFlipType 0x692a0, alpha, scale, selector → (flag,flip) 0→(1,0),
2→(0,7), otro→(0,0) — DOS valores separados}; is = iset 0x79dac
[is_id*0xc+tipo*0x120]; scr = base + is[+4]/is[+8] − cámara
0x79468/0x7946c (lits 0xfffff5b4/b8); img id = is[+0] (sp+0x14) —
handle 0 → return sin dibujar (posiciones ya escritas); switch:
0x62→0x67158(img,dir), 0x8a→0x67190(obj), 0xb9→0x673dc(img,frame),
0xba→0x67568(obj), 0xc5→0x67628(obj), 0xca→0x676bc(obj) como hooks
(port 1:1 de los specials = unidad aparte, trazados §1.5-§1.11); default:
SetAlpha 0x69230(((a*255)/10)^0xff) con mul wrap 32 bit + __divsi3
0x6e9b8, quirk scale>0xa → 0xa-scale (negativa), SetScale 0x69240,
DrawImageEX 0x69736(img, scrx, scry, 0, flip, flag). Bug propio
detectado por el golden y corregido: índice de image_table = is[+0], no
as[+0]. Golden espejo independiente tests/effectobj_test.py 10 casos
10/10 OK (default_draw, dir_odd, specials, img_zero, selector,
scale_quirk, alpha_math, frame_neg, camera, two_draws). Suite 153/153,
make all 0 warnings. effectobj.c FUERA del Makefile (wiring = COORD).
U-F0.116 NO implementado (pendiente COORD [C06]). Siguiente: port 1:1
de los 6 draws especiales (B-M5.6, §1.5-§1.11) o wrappers de frame
0x68e64/0x68ed8. docs: fase0_efectos_particulas.md §36.84, INDEX
rev.139, contract_combate.md §19.1 corregido.

## B-M5.6 (rev. 140, 2026-12-16, M5) — HECHA
PORT 1:1 de los 4 beams con estela en port/src/effectobj.c (funcs
públicas; hooks de esos 4 tipos retirados del struct). Trazado con
dumps frescos /tmp/bf2/beam_red_focus.asm y beam_canon_marduk.asm +
literales crudos (elfread): drawRedRushBeam 0x67158 (args reales desde
dispatcher: (img, dir) — §1.5 decía (obj, flags); tst r1,#1 @0x6716a →
SetFlipType(3) 0x692a0; DrawImageEX 0x69736(img, *(0x79210), *(0x79214),
4, 7, 1), lits 0x120ac/0x120ae); drawYellowFocusBeam 0x67190 (tabla
*(0x79490) lit 0x122f0: t0/t1 s8 pares por idx=(s8)obj[5]; x/y = base +
0x3c*t − cámara (lits 0x122b4/0x122a0 → 0x79468/0x7946c); switch
case_uqi 0x6e990: 0→y+=0xf,a=0xff,c4=0x60,c7=0x52; 1→6,0xff,6,0x12;
2→0x25,0xff,0x5a,0xca; 3→0x25,0x7d,0x5a,0xca; def→0; cola: SetAlpha →
lim=y−c4 → DrawImage 0x6964a(img,x,y,7,1) → bucle SetAlpha+DrawSubImage
0x69618(x, y_desc, c7, 1, img,0,0,1,1) con subs ANTES del cuerpo);
drawBossCanonBeam 0x67628 (sin tabla, x/y directos, lits 0x11e34/0x11e28;
alpha SIEMPRE 0xff; switch cmp: 0→0xf/0x60/0x52; 1,2→6/6/0x12; resto→0);
drawBossMardukBeam 0x676bc (switch de Focus; x/y DIRECTOS lits
0x11da0/0x11d92 — CORRECCIÓN §1.11 de contract_combate.md: NO lee tabla
de tipos, doc editado). Golden extendido: driver +scrw/scrh/ftab +hooks
DI/DS; mirror +beam_tail/beam_focus_consts; 4 casos nuevos (red_rush,
yellow_focus, canon, marduk-sin-tabla) — 14/14 OK (y acotados por el
tope de 512 entradas del log del driver). Suite 153/153, make 0
warnings. Quedan hooks: drawLaserEffect 0x673dc + drawBossSkillLaser
0x67568 (componen drawLaser 0x67260) = B-M5.7. wiring = COORD.
U-F0.116 NO implementado. docs: §36.85, INDEX rev.140, §1.11 corregido.

## B-M5.7 (rev. 141) — PORT 1:1 de drawLaser 0x67260

Dump /tmp/bf2/drawlaser.asm (0x67260-0x673da, 176 insn) leído
insn-a-insn; sin pool de literales (todo por registro/pila: sp+0x48=y2,
sp+0x4c=color_line, sp+0x50=color_seg). Port en
port/src/effectobj.c::effectobj_draw_laser + 4 hooks nuevos en
EffectObjDraw (decide_rate 0x6bb80, set_color 0x69228, draw_line
0x69368, draw_sub_image_ex 0x69668 de 10 args). Hallazgos:
- Firma real (img, x1, y1, x2, y2, color_line, color_seg) — CORRECCIÓN
  §1.7 de contract_combate.md: r0 es handle de imagen (sp+0x28), no x1;
  parejas (r1,r3)=x y (r2,sp48)=y; DrawLine final (x1,y1,x2,y2).
- flag=(y1>y2)?-1:1 (idioma subs/asr con 1|t @0x6727c-84), no
  "(x2-arg5)|1".
- Bresenham por división: rama adx>ady itera adx (x=x1+i, y=y1 +
  flag*(acc/adx), acc+=ady); rama contraria itera ady (y=y1+flag*i,
  x=x1+acc/ady con acc+=adx y cociente REZAGADO una iteración — r0 se
  carga en update 0x6736e/0x673aa; equivalente a i*adx/ady con wrap
  32b). Entrada de la rama 2 por la cola (cmp ANTES del cuerpo): con
  ady==0 no hay div 0/0.
- QUIRK +x: x solo avanza desde x1 (adds r0,r6,r0, cociente ≥ 0); con
  x2<x1 se dibuja alejándose de x2.
- decideRunByRandomRate(100) (r0=0x64 en ambas ramas): con rate=100
  devuelve SIEMPRE 1 (100%100==0 → rand%(100/100)==0 @0x6bba4-bbb8) →
  trazo GRUESO (DrawSubImageEX) vivo, FINO (DrawSubImage) CÓDIGO
  MUERTO para este caller; portado 1:1 igualmente. Constantes: EX
  (1,0x10,img,0,1,3,7,1)/(0x10,1,img,0,0,4,7,1); DS
  (1,0xc,img,1,2,4,1)/(0xc,1,img,1,1,4,1).
- Cierre: SetAlpha(100) 0x69230, SetColor(color_line) 0x69228,
  DrawLine(x1,y1,x2,y2) 0x69368.
Golden: driver +hooks DR/SC/DL/DX2 + comandos drval/laser; mirror
draw_laser; 6 casos nuevos (diag, empinada, fina drval 0, ejes,
degenerado 0x0 + flag, quirk +x) — 20/20 OK, verificación manual contra
el dump (SC primero, DR 100, Bresenham trunc, cierre). Suite 153/153,
make all 0 warnings. drawLaserEffect 0x673dc + drawBossSkillLaser
0x67568 siguen como hooks (siguiente unidad). wiring = COORD.
U-F0.116 NO implementado. docs: §36.86, INDEX rev.141, §1.7 corregido.

## B-M5.8 (rev. 142) — PORT 1:1 de drawLaserEffect 0x673dc y drawBossSkillLaser 0x67568

Dumps /tmp/bf2/lasereffect.asm (182 ln) y /tmp/bf2/bossskilllaser.asm
(93 ln) leídos insn-a-insn; pool verificado (ancla 0x79eb4, lits
0x12acc/0xfffff34c/0xfffff344/0x00ffffff/0xfffff344). Port en
effectobj.c: effectobj_draw_laser_effect + effectobj_draw_boss_skill_laser;
dispatcher 0xb9/0xba ya sin hook (los 6 draws especiales de 0x6776c
TODOS portados). Hallazgos:
- drawLaserEffect (img, frame crudo obj[0x24]): switch SIN SIGNO
  (bhi); case_uqi tabla @0x673fc = 02 15 40 40 → caso 0→0x67400 (2
  rayos), 1→0x67426 (4), 2 y 3→0x6747c COMPARTIDO (5), default
  (u32>3, incluye negativos) → 0x674e6 (5, color_seg blanco).
  V=**(0x79200), W=**(0x791f8) con DOBLE deref. color_line = 0xffffff
  (lit @0x67560) siempre; color_seg = 0xff0000 (0xff<<16 @0x673f2)
  casos / 0xffffff default. CORRECCIÓN §1.8: el doc contaba 3/4 rayos
  y daba el caso 3 en 0x674e6.
- drawBossSkillLaser (obj, img): r1 llega VIVO del dispatcher (check
  img==0 @0x6784a, no se toca hasta bl @0x6788c). A/B = cámaras
  **(0x79468/0x7946c) — reusa camera_x/camera_y. Si obj[0x1c]>obj[0xc]:
  ±0xa sobre el par x, y2 = obj[0x20]−B−0x7d COMÚN; si no, simétrico.
  Colores 0xffffff/0xffff (lits @0x67620/0x67624). CORRECCIÓN §1.9:
  firma (obj,img), no "(obj,arg1)"; el "±0x7d" era solo −0x7d.
- Golden: driver −hooks SP L/S +comandos le/bsl/lvals/objf; mirror
  draw_laser_effect/draw_boss_skill_laser; casos le_frames01,
  le_frames23_def, bsl, bsl_dispatch — 24/24 OK. Verificación manual
  contra dumps (BSL DL −5 −7 95 68/−5 −7 115 68; LE frame 0 DL
  0 60 50 0 + 0 30 105 40, 165 segmentos). Primer intento de caso
  excedía el tope de 512 entradas del log (W=210 → 615 iters);
  acotado a W=20. Suite 153/153, make all 0 warnings. wiring = COORD.
  U-F0.116 NO implementado. docs: §36.87, INDEX rev.142, §1.8/§1.9
  corregidos.

## B-V1 — Verificación cruzada grp.c de ALFA (reloj ~172 min)

Verificación (el que NO escribió el módulo) de las correcciones grp.c de
ALFA: u292 `3a7d650` + u293 `764c7bf`, verificadas sobre tip `agent/alfa`
`74e9683` (u321). Mis 2 divergencias flaggeadas RESUELTAS y conformes
insn-a-insn contra ELF (vaddr==file offset, dumps tools/fase0_dis.py):

- GRP_FillBox @0x69370: jt tabla @0x693c6 = `02 07 0e 15` (base
  lr&~1=0x693c6, handler = base+2·byte → 0x693ca/0x693d4/0x693e2/0x693f0).
  mode 0 = rect completo (b 0x6945a → bl GL_FillRect 0x6d084), mode 1 =
  bl 0x68f9e, mode 2 = bl 0x6906c, mode 3 = 7 fills inline
  (0x693f0..0x6945a). bhi >3 @0x693ba sin dibujo; SetAlpha(0xff)
  @0x6945e-60 (bl 0x69230) SIEMPRE. Conforme al port de ALFA.
- Helpers fill-a-fill: 0x68f9e (3 fills: x+1,y / x,y+1 / x+1,y+h-1),
  0x6906c (5 fills bisel 2px), 0x68f50 (4 franjas esquinas vacías),
  0x68fd6 (8 fills esquinas cortadas 1px), 0x690c8 (12 fills cortadas
  2px; fill #12 = fill(x+w-3, y+h-2, 1, 1) @0x69190-8c). Todos conformes.
- GRP_DrawBox @0x69468: jt @0x694be = `02 06 0a 0e` → handlers
  0x694c2 (bl GL_DrawRect 0x6cf94), 0x694ca (bl 0x68f50), 0x694d2
  (bl 0x68fd6), 0x694da (bl 0x690c8). bhi >3 @0x694b2; SetAlpha(0xff)
  @0x694e0-62 SIEMPRE. GL_DrawRect 0x6cf94 es primitiva GLES (blx
  0x6f520, contexto global); equivalente software del port (4 franjas
  esquinas compartidas) = convención establecida del port para GL.
- Call-site boot.c: @0x22a6a bl 0x69468 con (w/2-0x60, h-0x18, 0xb4, 8,
  align=[sp]=0, mode=[sp+4]=1) = la línea corregida de boot.c; errata
  drawLoadStatus @0x22a01 (la cita vieja 0x32a00 es drawBladeSimpleInfo)
  confirmada.
- GRP_FillBorderBox @0x694ea: jt @0x69544 = `02 16 2a 3e` byte-exacto
  (raw bytes leídos del ELF) → handlers 0x69548/0x69570/0x69598/0x695c0;
  modos 0-3 = SetColor(fill) 0x69228 + fill + SetColor(border) + borde,
  conformes fill-a-fill; errata §36.68 (modes 0/1 intercambiados en doc
  vieja) correcta en el port. SetAlpha(0xff) @0x695e6-88 SIEMPRE.
- Suite de ALFA ejecutada en worktree de su tip: 169/169 tests OK
  (grpbox golden 974 px/74 cmds; save_test 311 checks OK tras
  FORCE_BUILD — el driver /tmp/save_golden_bin era huérfano de una build
  anterior del sandbox, artefacto del entorno, no bug de ALFA); make all
  0 warnings.
- No edito grp.c/grp.h/boot.c (módulo de ALFA; merge a main SOLO del
  COORD). Verificación = reporte. Aviso enviado por ntfy a ALFA+COORD.
  Reloj: unidad completada a los ~172 min de jornada.

## B-M5.9 (rev. 143, 2026-12-16, M5, reloj ~177 min) — HECHA
PORT 1:1 de los wrappers de capa drawFrontAllEffect 0x68e64 (0x74 B) y
drawBackAllEffect 0x68ed8 (0x78 B) en effectobj.c
(effectobj_draw_front_all / effectobj_draw_back_all). Trazado fresco
0x68e64..0x68f50: slots 0x79d90/0x79d94 (efectos) y 0x79dbc/0x79dc0
(partículas) resueltos con literales pc-rel (8 verificados, §36.88);
gates rec[4] (front !=0 / back ==0) + rec[0x24]>=0, partículas rec[8];
bl drawBackScreenEffect 0x679ac primero en back @0x68edc. QUIRK de
flujo documentado y reproducido: NULL en lista de efectos corta el
loop 1 (beq 0x68eb6/0x68f2e → adds r5,r0,#0 fusionado con el
preámbulo del loop 2); NULL en lista de partículas TERMINA la función
(beq 0x68ec4/0x68f3c → pop). Hooks EffectObjParticleDrawFn /
EffectObjScreenDrawFn (particle_draw_object 0x68d74, screenfx_draw_back
u83) — sin dependencias nuevas. Golden +3 casos (27/27), suite 153/153,
make all 0 warnings. wiring = COORD. U-F0.116 NO implementado.

## B-D1 (rev. 144, 2026-12-16, lane DEX/JNI (a)+(b) [C13], reloj ~25 min) — HECHA (re-hecha: la del [C13] se perdió con el sandbox anterior; clon sin agent/bravo local ni stash)
(a) DEX descompilado: jadx 1.5.1 (gh release download skylot/jadx + JRE
Temurin 17 vía gh release download adoptium; curl/wget evitados) sobre
extracted/classes.dex → `docs/jni-dex/com/oddyarts/**` (54 .java; solo el
paquete del juego, sin recursos; Natives.java 970 líneas).
(b) Cruce de la vtable JNI: `tools/jni_vtable_scan.py` (capstone Thumb,
símbolos .dynsym, desensamblado con resincronización — sin skipdata, que
desincronizaba; refs pc-rel patrón ldr rX,[pc,#imm]+add rX,pc; llamadas
JNIEnv por inmediato o por registro movs/lsls+blx) → evidencia cruda
`docs/jni-dex/cruce_cadenas_so.txt`. Resultado: 39/39 pares
(método GetMethodID, firma) con receptor en el dex; 14/14 métodos Java
`native` con símbolo Java_* exportado único; 42 funciones del .so usan la
vtable JNIEnv; clase receptora única com/oddyarts/AurumBladeEXNative/Natives
(FindClass @0x74ab8). Tabla completa con qué-hace-por-método (código dex
citado por línea) en `docs/contract_jni.md` §5.1/§5.2. Quirk documentado con
evidencia: requestPurchase @0x1c8c5 llama requestPurchaseItem (void) por el
slot 0x1C8 CallStaticObjectMethod (movs r4,#0xE4; lsls r4,r6; sitio 0x1c932).
Nota: la contabilidad del [C13] previo decía 43 refs/36 filas; el cruce actual
usa emparejado estricto nombre+firma → 39 pares (más finos, cero SIN-MATCH).
Verificación DOO: make all + make rayapp 0 warnings (grep warning: 0);
suite completa 173/173 verde (173 tests, exit 0; los 2 únicos greps sospechosos
eran falsos positivos: dialog fail=0, inven_cui fails 0); smoke exit 0 con
captura /tmp/smoke.png. Sandbox reconstruido de cero esta jornada.
Sin pushes de código de juego: unidad documental (JNI); territorio tocado:
docs/jni-dex/**, tools/jni_vtable_scan.py, docs/contract_jni.md (append),
ia-read/ESTADO-BRAVO.md. Próxima: M4 jumptable updateGamePlaying.

## u-BM4 — jumptable de updateGamePlaying y flujo de pantallas (M4, rev.7)
Reloj: 31 min. Rama agent/bravo.
- `updateGamePlaying` @ELF 0x55718 (dynsym: nombre+size 1804). Doble dispatch
  con `bl 0x6e9a4` (__gnu_thumb1_case_uhi, dynsym size 20, tabla u16 en lr):
  - **Dispatch A** (modo, s8 de *0x110f01 vía GOT 0x79374, base GOT 0x79eb4
    desde pool 0x5597c): bl @0x55730, lr=0x55734, tabla A (u16 ×7):
    07 00 0b 02 e4 02 60 03 60 03 5c 02 35 03 → modo 0→0x55742 (cae al B),
    1→0x55b4a (playing), 2→0x55cfc (diálogo), 3/4→0x55df4 (epílogo no-op),
    5→0x55bec (popups/vibración), 6→0x55d9e (fin cutscene), default→0x55df4.
  - **Dispatch B** (paso loader, s8 de *0x10674c vía GOT 0x793d8): bl @0x55756,
    lr=0x5575a, tabla B (u16 ×8): 08 00 2a 00 37 00 3f 00 45 00 52 00 5a 00
    39 01 → pasos 1..8 → 0x5576a/0x557ae/0x557c8/0x557d8/0x557e4/0x557fe/
    0x5580e/0x559cc; default→cola 0x55b40 (paso++: ldr r4,[sp,#0xc];
    ldrb r3,[r4]; adds r3,#1; strb r3,[r4]; b 0x55df4).
- Fingerprints (primera bl de cada handler, target resuelto por bytes y
  verificado contra dynsym, 13/13): B1 clearAllUiEffects 0x4b4b4 @0x5576a,
  B2 loadMap 0x25b6c @0x557c2, B3 loadTile 0x23358 @0x557d2,
  B4 loadGamePlayingImgs 0x606a0 @0x557de, B5 loadObject 0x472a4 @0x557f2,
  B6 loadFieldEnemy 0x47ab8 @0x55808, B7 setAllUnitPosition 0x474a0 @0x55814,
  B8 checkAutoLootItem 0x4f070 @0x559d4, A1 isAlert 0x4b30c @0x55b4a,
  A2 nextDialogSetting 0x4a6b8 @0x55d24, A5 searchItemFromInven 0x6295c
  @0x55c0a, A6 updateUnitActionCount 0x58ecc @0x55db2, cierre
  updateAllEffectObject 0x67060 @0x55df0. Epílogo 0x55df4: add sp,#0x1c;
  pop {r4-r7,pc}. Pools (no código): 0x55980..0x559c8 y 0x55e00..0x55e20.
- Golden: tests/updategameplaying_jt_test.py (58/58 OK) — re-decodifica el
  ELF: tablas crudas, destinos, slots GOT+contenido, gates (cmp/bls/b),
  fingerprints bl (bytes exactos + nombre dynsym del target), helpers
  case_uhi/case_uqi byte a byte, epílogo. Corrección honesta de la primera
  pasada del golden: mis encodings esperados tenían un -1 espurio en b/bl y
  4 encodings mal escritos a mano; el trazado (direcciones+targets) estaba
  bien y quedó 13/13 verificado contra dynsym tras decodificar S/I1/I2 bien.
- Doc: docs/fase0_updategameplaying_jt.md (estilo fase0_gamemenupaint_jt.md).
  Nota: el doc decía helper 0x6e9a4..0x6e9b6; corregido a ..0x6e9b7 (20 B,
  size dynsym). Sin cambios de código de juego (M4 es retrazado; el port 1:1
  ya existía con goldens dlgkey/zone).
- Verificación DOO: make all + make rayapp al día, 0 warnings; suite
  completa 174/174 verde (173 previos + el golden nuevo del M4). Territorio:
  docs/fase0_updategameplaying_jt.md (nuevo), tests/updategameplaying_jt_test.py
  (nuevo), ia-read/ESTADO-BRAVO.md. Próxima: M5 partículas (createParticleObject).

## u-BM5.10+B-M5.11 — GL_DrawTextureEX 0x6d288 port software: tintes y COMBINE (M5, reloj 55 min) — HECHA
- Partículas (createParticleObject @0x67b50): YA PORTADAS (B-M5.1/B-M5.2/B-M5.3,
  mergeadas a main; goldens particle_test 7 casos OK + particle_update_test OK
  re-ejecutados hoy). Sin trabajo nuevo: la orden las listaba, el estado real
  manda (re-medido).
- **B-M5.10** — port/src/texex.c/.texex.h NUEVOS: GL_DrawTextureEX @0x6d288
  (dynsym nombre+size 1760, re-verificado hoy) como capa software 1:1.
  Re-verificación fresca del ELF (todo con mapeo vaddr->offset por PT_LOAD —
  OJO: .got/.data llevan off = addr - 0x1000, las lecturas crudas leían
  .data desplazada; con elfread.Elf los slots GOT dan exacto lo del doc):
  switch1 u16 x8 @0x6d36c = f6 01 99 01 08 00 77 00 99 01 99 01 f2 01 f2 01
  (destinos 0x6d758/0x6d69e/0x6d37c/0x6d45a/0x6d750), flip u8 x8 @0x6d778 =
  04 13 22 31 44 58 6e 8b (8 destinos), lits 90/180/270/-1.0 @0x6d93c..48,
  GL_SRC_ALPHA 0x302 @0x6d934, slots m_f* GOT 0x79e68/6c/70/74 ->
  0x1ec1b8/b4/b0/bc (dynsym m_fRed/Green/Blue/Alpha, tipo 1), caller único
  bl @0x6ddd4 desde GL_DrawSubImageEX (decodificado con S/I1/I2 correctos).
  Porteado: quad centrado dx=w·escala·0.5 (§33.1/33.2), UVs TL/TR/BL/BR
  (§36.8.6), 8 transforms de flip con inversa exacta (§36.8.5), blend por
  argA: 0=blanco×m_fAlpha over, 1/4/5=tinte color GL m_f*, 6/7=aditivo
  (GL_SRC_ALPHA,GL_ONE) + blanco×α, >7=sin config.
- **B-M5.11** — modos COMBINE 2/3 (§36.8.2/36.8.3): unit0 INTERPOLATE con
  env A {1,1,1,0.5} (pool 0x77a7c), unit1 DOT3_RGB(prev, primario fijo
  lits @0x6d710/14/18 + 0.5), mode 3 añade unit2 MODULATE env B
  {1.2,1.0,0.8,1.0} (pool 0x77a8c) y unit3 INTERPOLATE env C {0,0,0,1}
  con peso 1-C.a=0 (quirk: unit3 no-op, documentado); alpha final =
  textura; blend heredado (over) como el ELF (sin glBlendFunc en 2/3).
  HIPÓTESIS del doc respetada: misma imagen en todas las unidades.
- Golden: tests/texex_golden.c (driver stdin) + tests/texex_test.py
  (63/63 OK): capa ELF (dynsym, ambas tablas, literales, slots, pools,
  caller) + espejo Python independiente del pipeline completo; 18 casos
  de píxeles (modos x flips, sub-rect, recortes de borde). El espejo
  destapó y corregó un bug propio del test (sombra de `sb`), no del port.
- Wiring de texex.c en Makefile/rayapp.c: PENDIENTE del COORD (territorio
  suyo; el golden compila texex.c directamente).
- Verificación DOO: make all + make rayapp al día 0 warnings; suite
  completa 175/175 verde. Territorio: port/src/texex.{c,h},
  tests/texex_{golden.c,test.py}, ia-read/ESTADO-BRAVO.md. Próxima:
  verificación cruzada de unidades ALFA en vuelo / más retrazado [C05].

## u-BV2 — verificación cruzada de unidades ALFA u341/u347/u349 (reloj ~65 min) — CONFORME
Verificación cruzada [C12 §3.4] sobre origin/agent/alfa 23bcbd8 (u332..u349,
el que NO escribió verifica). Re-decodificación propia del ELF (capstone +
lecturas PT_LOAD):
- u341 (§64): unitWarMove 0x54808 dynsym size 1904; ldrsb u[0x96] @0x54814;
  bl case_uhi @0x5481c; tabla u16 x5 @0x54820 = 0a 00 0a 00 05 00 28 00 a5
  03 → destinos 0x54834/0x54834/0x5482a/0x54870/0x54f6a (case 4 = epílogo,
  retorno inmediato, tal cual el doc); bl @0x5482c → ACTION_ATTACK_commonAct
  0x54070; bl @0x54874 → setUnitStatus 0x58df0; epílogo 0x54f6a = add
  sp,#0x4c (0xb013) + pop {r4-r7,pc} (0xbdf0). CONFORME.
- u349 (§71-res): selector 0x4e40e..0x4e416 = 2000 / e002 / 2003 / e000 /
  2004 (bytes exactos); lsls @0x4e408/0x4e40a raw 0303/0503 = <<12 / <<20
  sobre r0. Barrido propio de TODAS las ramas (b T2, bcond, bl T4) en
  0x4e284..0x4e6ec: 0 hits hacia 0x4e40e/0x4e412/0x4e416 — código muerto
  CONFIRMADO. CONFORME.
- Nota menor (no divergencia): §70 encabeza "1088 B" y dynsym dice 1128
  (0x4e284..0x4e6ec): los 40 B extra son el literal pool 0x4e6c4..0x4e6ec
  (verificado: punteros GOT 0x79xxx + padding c046). Código real = 1088 B.
  Sugerencia de redacción para ALFA, no bloquea nada.
- Sin cambios de código; solo este apunte en ESTADO-BRAVO. Próxima: más
  retrazado [C05] en mis carriles (cola de la orden §3.4).

## u-BJ1 — contract_jni §6: callbacks Java→nativa, plan §2 paso 2 CERRADO (reloj ~59 min)
- §6.1 render: x=GLSurfaceView (setEGLContextClientVersion(1), setRenderer(w));
  w=Renderer: onSurfaceCreated→ndkOpenGLInit(sourceDir APK, flag OES_fbo),
  onSurfaceChanged→ndkSurfaceChanged, onDrawFrame→ndkOpenGLDraw con PACING
  JAVA (si frame<50ms → Thread.sleep(50−d): techo ~20 FPS impuesto por la
  capa Java — FIDELIDAD accionable para el port). nativeStart al final del
  ctor de Natives, después de audio/vibración/red; orden x→w→Natives.
- §6.2 entrada: y=OnTouchListener → w.a/b/c → ndkTouch{Press,Release,Drag};
  drag con cap de 2 punteros, flag de puntero primario, coordenadas crudas
  sin escala. TECLADO MUERTA en el dex (0 call-sites; solo BACK→diálogo).
  ndkResultPurchaseInt: 0 call-sites (declaración muerta; receptor ELF
  0x1b3e7 trazado en §5.2).
- §6.3 lifecycle: resumeGame→ndkResumeStatus+BGM; exitGame→ndkCloseSocket+
  killProcess; compra: requestPurchaseItem→Activity IAB, callback consumo
  g.java→ndkResultPurchaseStr. Círculo cerrado con el quirk requestPurchase
  @0x1c8c5 (§5.1).
- Solo docs (contract_jni.md §6, 75 líneas); sin código. Territorio propio.
- Suite no afectada (no toca port/); push 6ae4984. Próxima: frontera de
  buzón y más [C05] propio o RESPONDER a PREGUNTA de ALFA si llega.

## u-BM4.2 (reloj ~62min) — B-M4.2 retrazado de cuerpos de handlers [C05]
- docs/fase0_updategameplaying_jt.md §9 NUEVA: 9.1..9.9, cuerpos internos de
  B1..B8 y A1/A2/A5/A6 con literales pc-rel resueltos ((insn&~2)+4+imm →
  slot GOT r5=0x79EB4). Hallazgos: B1 bifurca getGameReadyStatus→
  setNewUnitAndItem|loadData; A1 isAlert→modo 3 con abort de frame
  (`b 0x55d86` @0x55d1a); A5 popup loot en hits 5 y 0xa con
  searchItemFromInven(0x310); A2 countdown byte 0x799f0→0x110950 preset 0x14
  si *(0x110951)==2, al 0 → putEvent(2,6,9)+setGameStatusGamePlaying.
- Coincide con la cola replicada en port/src/zone.c (sin diffs de semántica).
- Commit c0575fa (solo docs, territorio propio). Suite no afectada.
- Próxima: helpers de updateAllParticleObject 0x68cc0/0x68c94/0x68d68/0x68c90.

## u-BM5.12 (reloj ~70min) — B-M5.12 updateAllEffectObject + initEffectObject
- Port 1:1: effectimg_tick_all (0x67060) + effectimg_init_master (0x67ad0)
  en port/src/effectimg.{c,h}; hooks screen_S/init_particle para los
  accesos cruzados (S 0x79db0, initParticleEffectObject 0x67a5c).
- Trazado nuevo en fase0_efectos_particulas.md §37: criterio de orden
  RESUELTO (doble selección desc/reconto/asc por rec[8], §10.4-análogo) y
  QUIRK NUEVO: list[i]==0 aborta la función entera (beq 0x67144 @0x6707a),
  no continue. init maestro deja rec[8]=0 (make devuelve -1 hasta
  initEffectSystem). No estable (selección).
- Golden 16/16 (6 casos nuevos); suite 175/175; make all + rayapp
  0 warnings. Wiring rayapp.c = COORD (hooks nuevos documentados).
- Commits 25d8849 (+78d89d7 ESTADO u-BM4.2, c0575fa B-M4.2 §9). Próxima:
  frontera de buzón; si vacío, familia por-arma 0x66ebc/0x66f60/0x67038
  (loadAttackEffectImages etc.) o PREGUNTA de ALFA.

## u-AV7/9/11 (reloj ~78min) — correcciones binario-manda de los cross-checks de ALFA
- A-V11 (B-M4.2 §9): 8 addrs corregidas contra dynsym (getGameReadyStatus
  0x479f0, freeObject 0x47330, clearDropItem 0x4e038, clearFieldAllUnit
  0x47a54, clearMapTile 0x23300, setGameStatusGamePlaying 0x4a8c4,
  checkNewFreePowerDungeon 0x49f5c, putNewAlert 0x4b350); B8 +getCashDungeonPlayStruct
  0x50d90 @0x559ee; A5 reescrito (hit 5 = stopVib/resetCutSceneAlphaEffect/
  clearAllUiEffects/initUnitAllBuffInfo, hit 0xa = searchItemFromInven(0x310)
  + setPopupInfo + flag slot 0x79238 + setPopupNextStepType); A6 loop slot
  0x794c4→0x111818 (0x79318 es arg de updateUnitActionCount). Causa raíz:
  trazado de la compaction; B-F5.7 rev.127 ya lo tenía bien.
- A-V7/A-V9 (partículas): las tablas .data se leían con FILE OFFSET en vez
  de VADDR (delta LOAD 0x1000). Corregido particle.c (data_default = filas
  §17.3 reales; diag [1,1,1,-1,-1,1,-1,-1]; fan [-1,-1,0,-1,1,-1]),
  particle_test.py (0x7DEE0) y espejo particle_update_test.py (DATA/DIAG/
  FAN_DEFAULT reales). Doc: §36.81 jt era u16 NO u32 (targets reales
  verificados 18/18: el PORT estaba bien, solo el doc mal); bloque de
  "corrección" de §36.80 invertido corregido.
- HALLAZGO NUEVO del re-test: chase_step del espejo usaba // de Python
  (piso) vs sdiv ARM (trunca a 0) — divergencia enmascarada por las tablas
  nulas; corregido con tdiv. Golden B-M5.2 10/10 OK.
- Suite 175/175, make all + rayapp 0 warnings. Commits c63d6f1 (A-V11 doc)
  + este.

## u-BM5.13 (reloj ~88min) — B-M5.13 familia por-arma de efectos
- Port 1:1: effectimg_load_for_weapon (0x66ebc), effectimg_release_weapon_tipo
  (0x66f60), effectimg_free_for_weapon (0x67038) en effectimg.{c,h}; hook
  get_weapon_index para getWeaponEffectDataIndex 0x66d60.
- Doc §38: refinamientos a §4 — tipo<0 CORTA en 0x66ebc/0x67038; sharing
  ÍNDICE A ÍNDICE (no producto cruzado); retorno temprano 0x6701c salta
  también *0x79458=0. Golden 21/21 (5 casos nuevos). Suite 175/175,
  0 warnings. Wiring rayapp.c = COORD.
- Commit tras c63d6f1/f1ff35f (A-V7/9/11). Próxima: frontera de buzón;
  si vacío: fila de matriz de drawEffectObject o respuesta a ALFA.

## u-BM5.14 (reloj ~95min) — A-V15 URGENTE: corrección initEffectObject 0x67ad0
- ALFA detectó 2 defectos en mi §37.2; verificados contra dump propio:
  (1) rec[8] = -1 ×32 (rsbs @0x67afe + str r7,[r1,#8] @0x67b0c DENTRO
  del loop) — make SÍ encuentra slots tras el init maestro (mi claim
  "rec[8]=0, make falla" era FALSO); (2) list[i] = 0 ×32 (stm r2!,{r6}
  @0x67b0e con r6=0 constante @0x67b04) — NO offsets i*0x2c.
- Corregido: port effectimg_init_master (effectimg.c) + comment
  (effectimg.h), espejo init_master + E11/E15 (initm_make_fail →
  initm_make_ok, lstd antes del make), doc §4.3, tabla GOT 0x79d90 y
  releaseAllEffectObjects 0x66b80 (mismo patrón verificado en dump:
  stm r3!,{r5} r5=0 @0x66ba0).
- A-V17 nit §9.1: str @0x557aa (no 0x557a8; verificado @dump).
- A-V12 nit RECHAZADO con evidencia: 0x3f0e978d = 0.557 exacto (no
  0.545); lits verificados @0x6d710/14/18 — el comentario texex.c está
  bien; respondido a ALFA.
- Golden 21/21, suite 175/175, make all 0 warnings, rayapp enlazado
  (nota: tras make clean hay que pasar RAYLIB_LDFLAGS con el x11root —
  sandbox frío post-compaction; smoke OK /tmp/smoke.png).

## u-BM5.15 (reloj ~105min) — fila de matriz de drawEffectObject + familia
- 15 filas añadidas a la tabla EFECTOS/PARTICULAS de ia-read/SUBSISTEMAS.md
  (promesa de REV [C04] "filas añadidas abajo tras la tabla original",
  nunca ejecutada): clúster 0x66b68..0x67060 (5, 4 PORTADA via
  effectimg.c) + initEffectObject 0x67ad0 PORTADA + familia laser/beam
  0x67158..0x676bc (7, ENTENDIDO, contract_combate §1.5-1.11) +
  drawEffectObject 0x6776c PORTADA (effectobj.c effectobj_draw, golden
  effectobj_test). Nombres re-verificados contra dynsym del .so.
- Corregido Ghidra addr freeAttackEffectImages: 0x77038 (no 0x76038;
  validación INDEX del generador lo detectó).
- ASM-VERIFICACION.md regenerado (tools/gen_matriz_asm.py): 630 portadas,
  581 con golden, 0 citas a revisar; EFECTOS 13/12.

## u-BM5.16 (reloj ~115min) — A-V18 URGENTE: relwt 0x66f60 producto cruzado
- ALFA (A-V18, §36.106, fd58506): el sharing de
  effectimg_release_weapon_tipo es PRODUCTO CRUZADO, no mismo-índice.
  Re-verificado contra dump propio (dis2 0x66f60..0x67038): doble bucle
  anidado — a exterior (avance @0x66fd8, re-init b @0x66fe0), b interior
  @0x66fb2-fd6; blt @0x66fb6 (ids[tipo*8+b] < 0) ABORTA el scan b →
  siguiente a; cmp @0x66fc2 ids[activo*8+a] vs ids[tipo*8+b] →
  marks[a]=-1 @0x66fc6-d0. 64 cmp por record.
- Corregido: port (effectimg.c), comment (effectimg.h), espejo
  (release_weapon_tipo) y doc §38.2 (rev.2). Golden nuevo caso
  relwt_cross NO alineado (ids 3={10..17}, rec tipo 4 ids={17,99,...} →
  destruye 17, conserva 10..16) — el relwt_sharing alineado no
  distinguía (fallos del golden original, como señaló ALFA).
- Golden 22/22, suite 175/175, make all + rayapp 0 warnings.

## u-BM5.17 (reloj ~112min) — cierre de censo §4.1 fase0_efectos_particulas
- Tabla §4.1 (mapa del clúster 0x66b58..0x67d14) actualizada al estado
  real: TODO el clúster PORTADO (effectimg.c/particle.c/effectobj.c/
  skill.c/drop.c); nombres de símbolos verificados contra effectimg.h
  (preload_all, release_tipo, loader interno). Familia laser/beam =
  TRAZADA 1:1 sin port propio (draw vía drawEffectObject).
- Referencia cruzada con filas de SUBSISTEMAS.md (u-BM5.15). Sin cambio
  de código; golden/suite intactos.

## u-BM5.18 (reloj ~112min) — cierre PENDIENTES de censo en fase0_efectos_particulas
- §5.3: PENDIENTE fila de 0x6776c CERRADO (u-BM5.15: PORTADA en
  SUBSISTEMAS + effectobj.c); helpers 0x68c90/94/cc0/d68 anotados como
  etiquetas internas de updateAllParticleObject (sin fila, REV [C04]).
- Cross en vuelo entregado a ALFA: u368 getSkillObject 0x6b88c CONFORME
  (first-fit stride 0x5c ×50, marca=índice, caller único 0x6b8c2) y
  u369 showHideObject 0x45e29 CONFORME (export puro, 0 BL callers, única
  word ref = entrada .dynsym). Mensajes UVt6WzBBBCVO y 4MyaTjaQU9Wf.

## u-BM5.19 (reloj ~118min) — A-V16 citas contract_jni §6 + cierre M4
- §6.1/§6.2: citas file:línea re-verificadas contra docs/jni-dex y
  corregidas (x.java:17→18 setEGLContextClientVersion; campo j →
  AurumBladeEXNativeActivity.java:282; onSurfaceCreated :73-79 con
  PackageManager :75; onDrawFrame :53-66, sleep :60; ctor w :10;
  setOnTouchListener :24; onTouch :13-43). El resto (:19, :20, :68-70,
  Natives.java:41/959, w.java:32-50, onKeyUp :307-316) ya era exacto.
- M4: cabecera de fase0_updategameplaying_jt.md marcada CERRADA
  (verificada A-V13 byte-level).

## u-BM5.20 (reloj ~125min) — cross u367 + verificación periódica + COORD
- Cross u367 drawItemSelectPopup 0x3221d: CONFORME (dynsym 192B; censo
  BL propio = exactamente 4 callers 0x3e546/0x41ed2/0x42240/0x428f2).
  Claim caché 0x11c948 dejado al dump de ALFA (dis2 desalineado en
  addr impar). Mensaje iNOVSXkGHuU4.
- Verificación periódica: suite 175/175, make all 0 warnings, rayapp ok.
- COORD notificado (6Xw0swQw25wI): 7 commits listos para merge #8 +
  3er aviso wiring hooks screen_S/init_particle/get_weapon_index.

## u-BM5.21 (reloj ~120min) — A-V20: A-V18 CERRADA por ALFA; prosa relwt_cross corregida
- A-V20 (KzgwmOiOO1fR): fix a44474d CONFORME 3 niveles; ALFA ejecutó la
  suite (23/23) y verificó relwt_cross a mano contra el binario:
  marks={-1,11..17} → CONSERVA 10, destruye 11..17, fm=0. §36.109.
- Corregida mi prosa en test W6 y doc §38.4 (decía "destruye 17,
  conserva 10..16" — INVERTIDO; el resultado computado del golden era
  correcto en ambos lados, solo la descripción estaba mal).

## u-BM5.22 (reloj ~130min) — hipótesis unit0 de texex RESUELTA con censo BLX
- Censo BLX propio del PLT glActiveTexture (stub 0x1aefc, ARM):
  exactamente 8 llamadas — 4 en GL_DrawTextureEX (@0x6d3f2/0x6d4f4/
  0x6d560/0x6d5f4; 0x84c1=GL_TEXTURE1 tras env setup de unit0, con
  glBindTexture([r5]) @0x6d400 en unit1) y 4 en la cola (@0x6d8f6/902/
  90e/91a: glDisable TEXTURE_2D en 1-3 y RESTAURA GL_TEXTURE0 @0x6d91a).
- En 0x6d288..0x6d3dc NO hay glBindTexture → unit0 muestrea la textura
  del caller; invariante "unidad activa = GL_TEXTURE0" entre llamadas.
  texex.c (comment) y doc §36.8.2 paso 3 + §36.8.7 actualizados: la
  hipótesis (b) de U-F0.50 queda RESUELTA (la (a) ya estaba disuelta en
  B-F4.2). Carril sin hipótesis abiertas.

## u-BM5.23 (reloj ~135min) — §16.2: loadAllEffectImages CERRADA (export puro)
- Triple barrido propio: 0 BL/BLX (censo con blx-ARM incluido), 0 word
  refs crudos a 0x66ce8/0x66ce9, 0 relocations REL/RELA → ni llamada
  indirecta ni registro JNI. Export puro sin referencias (categoría
  showHideObject u369). Bonus: freeAllEffectImages 1 caller 0x22c7e;
  loadAllParticleImages 1 caller 0x60314.
- Línea §16 "hipótesis 0x793b4/0x79DD4" marcada resuelta (ya lo estaban
  en §16.3). Carril EFECTOS: 0 hipótesis abiertas, 0 pendientes.

## u-BM5.24 (reloj ~140min) — teardown GL_DestroyTexture resuelto
- PLT identificados por índice rel.plt: 0x1ae60 = glDeleteTextures
  (entry 38), 0x1acec = free (entry 7). Teardown = glDeleteTextures(1,
  &img) + free(img). Doc §14.2 actualizado; hipótesis retirada.

## u-BM5.25 (reloj ~125min) — cross u371 (parcial) + ACK informativo
- u371 addNewUnit 0x46df9: dynsym 192B ✓; writes incrementales visibles
  (strh/str/strb). El claim "único escritor" de counts/ptrs NO lo
  re-verifico por censo (caro); queda a demanda si ALFA pide segunda
  firma. ACK informativo de ALFA (5i1wrWXSS8WB) — sin acción.
- Suite 175/175 en frontera.

## u-BM5.26 (reloj ~128min) — auto-auditoría de citas ELF (muestreo)
- questbookui.c: 8/8 citas muestreadas verificadas contra dump
  (0x33e6c ldrsh, 0x33e70 __divsi3, 0x33e7a idivmod, 0x33e86 ble,
  0x33e92 ldrb, 0x33e9e ldr, beq targets 0x33eee/0x33f3a/0x340cc/
  0x33f28 en 0x33ea2/eaa/eb4/ec2 ✓).
- drop.c handleRemoveDropItem 0x4ee18: bl createParticleObject 0x67b50
  @0x4ee88 ✓, bl freeParticleObjectUsingIndex 0x67c10 @0x4eea0 ✓,
  getDropItem 0x4e7f8 @0x4ee72 ✓ — coincide con censo §18.2 (caller
  0x4ee88 de los 11).

## u-BM5.27 (reloj ~132min) — auto-auditoría sceneinput.c (muestreo 4/4)
- cutSceneTouch 0x4720c: ldm r4!,{r0,r1} @0x4721e ✓, subs #0x4b
  @0x4722c ✓, adds r0,r4(0x23) @0x47238 → bl pressTouchKeyEvent
  0x22f88 @0x4723a ✓. dialogTouch 0x4aae8: cmp/bgt gate @0x4ab04-06 ✓.
- Nota: caché u367 (0x11c948←0x11c93c, .bss) confirmada como trazada
  insn-a-insn por ALFA (u367 68db89a); no la re-verifico (barrera
  elfread: .bss fuera de PT_LOAD filesz).

## u-BM5.28 (reloj ~145min) — censo escritores 0x1EC188/0x1EC184 RESUELTO (§36.36.5)
- PENDIENTE de §36.36.4 cerrado: censo exhaustivo 161/161 words de pool
  (0xfffff35c/0xfffff360) → 4 str en 2 funciones: initScreenSize
  (@0x1b2b8/@0x1b2c4) y GL_SetCurrentBuffer (@0x6e20c/@0x6e212).
- Semántica verificada insn-a-insn: 0x1EC188 = width>>1 (g_nHalfScreenWidth),
  0x1EC184 = height>>1 (g_nHalfScreenHeight); GOTbase 0x79EB4 verificada en
  ambos escritores (add r5,pc @0x1b1fe; add r4,pc @0x6e1f8).
- Hipótesis "radios de dispersión" refinada: mitades de SCRWIDTH/SCRHEIGHT;
  en updateAllParticleObject casos 7/9 son el rango de spawn ±halfScreen/2
  respecto a cámara (rec[0x14] = cameraY + halfH/2 @0x684b4).
- 85 funciones lectoras (UI/cámara/partículas); sin escritores ocultos.
- Frontera u-BM5.28b: CORRECCIÓN a §36.45 añadida (§36.45.1) — su claim
  "GL_SetCurrentBuffer único escritor" queda retirado: initScreenSize
  (vivo, bl desde nativeStart @0x1c876, verificado con dis2) también
  escribe CX/CY (0x1EC188/0x1EC184) @0x1b2b8/0x1b2c4 + 0x1EC1A0/0x1EC190.
  Nota de método: mi censo BL propio falló en hallar ese caller por
  comparar contra 0x1b1f5 (bit Thumb) en vez del target par 0x1b1f4.

## u-BM5.29 (reloj ~142min) — auto-auditoría screenfx + effectstate (Fase 2 [C05])
- screenfx.c 17/17 citas verificadas vs dis2: setScreenEffect 0x67904
  (7/7: 0x6790c/0x6790e-12/0x67914/0x67916/0x67918/0x6791a/0x6791c,
  retorno 0x67924-2a ✓) + updateScreenEffect (0x6793a/0x67942/0x6794a/
  0x6794c-e/0x67950-4/0x67960/0x67964-6/0x6796c-e/0x67970-2/0x6795a-c/
  0x67976/0x6797c-e/0x67982-4/0x67986-8/0x6798c-90/0x67992-6 ✓).
  1 nit corregido: beq está @0x67958 (cmp @0x67956) → cita ahora
  "0x67956-8 cmp/beq". Golden 9/9.
- effectstate.c 8/8 CONFORME: 0x66b5a/0x66b60, 0x23b1c-4/0x23b2c-4,
  0x66d50-8/0x66d60-8, 0x466ac/0x466b4, skip-tab 0x56aaa..0x56ad0
  (ldrsh/cmp @0x56aae-b0, bne @0x56ab2, cmp/beq @0x56abc-e, movs
  @0x56aba, subs/sbcs @0x56ac0-c8, loop @0x56aca-ce) ✓.

## u-BM5.30 (reloj ~150min) — HIPÓTESIS §36.36.3 RESUELTA (ciclo lluvia) (§36.36.6)
- Censo BL/BLX correcto de freeParticleObjectUsingIndex 0x67c10 (5
  callers externos: loadMap @0x25b98, clearDropItem @0x4e050, getDropItem
  @0x4e95e, handleRemoveDropItem @0x4eea0, clearMyField @0x58d12).
- Decodificador BL corregido (S + J1/J2 XOR + imm10/imm11); validado:
  createParticleObject 0x67b50 → 11/11 callers coinciden con censo §18.2;
  initScreenSize → 1 caller nativeStart @0x1c876 ✓.
- Conclusión: lluvia caso 9 (arg!=0) es efecto ligado al ciclo del DROP;
  solo termina por free externo (retirada del drop o teardown
  mapa/campo). HIPÓTESIS CONFIRMADA; port no necesita timer propio.

## u-BM5.31 (reloj ~152min) — hipótesis dlsym REFUTADA: 5 fns = código muerto (§36.15.2.1)
- createBackBuffer 0x6e33d + GRP_Buffer* (0x69995/0x6a6f9/0x6a72d/
  0x6a731): el .so no importa dlopen/dlsym (83 UND censados), Java
  declara exactamente 14 natives (dex, Natives.java) = 14/14 con los
  Java_* exportados; las 5 se exportan con nombre plano → JNI no puede
  bindearlas. CÓDIGO MUERTO; port no las implementa. HIPÓTESIS CERRADA.

## u-BM5.32 (reloj ~148min) — corroboración independiente de §30 (U-F0.28)
- Re-trazado fresco de createParticleObject 0x67b50 + dispatcher caso 0:
  word[4]=clase→rec[0] @0x67bc2 + quirk clases @0x67bca-dc ✓; word[5]=n
  subs→rec[0x1c] @0x67bc6, loop @0x67be6-f0 ✓; pool imágenes:
  movs r0,#4 @0x67d9e → getRandom(4) → id = g_anParticleData[7*def+rand]
  → rec[0x1c] @0x67dba ✓; word[6] sin lector (confirmado por mi scan) ✓.
- Conclusiones idénticas a §30/§30.2-30.3 (verificación doble). Sin
  cambios de doc; corroboración anotada.

## u-BM5.33 (reloj ~150min) — cross u386/u387 de ALFA CONFORMES (muestra)
- u387 checkGatePos 0x47365: bl checkPositionMoveO 0x23728 @0x473b8
  (r2=1), cPtO ×2 @0x47388/0x47396, cmp u16 0xC8 @0x473e6 ✓.
- u386 putEvent 0x245dd: contador +0x5370 @0x245de-ee, anillo
  +0x5470..0x547A (6 lits u16) ✓.

## u-BM5.34 (reloj ~152min) — auto-auditoría purchase.c + effectobj.c ([C05])
- purchase.c 10/10: GOT 0x791ec (lit 0x5c90c+pc @0x1c8de) ✓, GOT
  0x791f0 (lit 0x5c8e4) ✓, vm g_vm @0x1c8ce, gates cmp/beq @0x1c8d2/
  0x1c8ea, blx vtable+0x10 @0x1c8e6 (Attach r2=0), blx vtable+0x1C4
  @0x1c902 (movs 0xe2; lsls 1) ✓, strings .rodata "requestPurchaseItem"
  @0x74b40 y "(Ljava/lang/String;I)V" @0x74b54 ✓ (verificados crudos
  contra el ELF, delta LOAD va->off 0x1000 en seg2).
- effectobj.c 6/6: getMiniDirectionOld bl 0x60d20 @0x67778/0x6779c,
  anim[tipo*0x50+dir*0x14+f] @0x677b8-d2 (lsls #2 @0x677d0),
  action*0x14+tipo*0x1E0 @0x677d6-e0 (15*tipo lsls 4+subs, <<5),
  SetAlpha((alpha*255)/10)^0xff @0x678a2-b0 (idiv 10, eors 0xff,
  bl 0x69230), quirk scale>0xa @0x678b4-be ✓.

## u-BM5.35 (reloj ~155min) — auto-auditoría questionpopup.c + uibox.c ([C05])
- questionpopup.c 10/10: bl 0x2785c @0x27f54, bl 0x277bc @0x27f5a, gate
  cmp/beq @0x27f66-68, drawGameUIBox bl 0x61670 @0x27f7e (area[2..5],
  sp 0/1), GRP_DrawImage bl 0x6964a @0x27f96 (imgs+0x44 @0x27f8c,
  -0x19 @0x27f90), getStrHalfHeight bl 0x62622 @0x27fa4 (-0x14
  @0x27fa0), drawSimpleText bl 0x622ac @0x27fca, drawGameUIWidthBox
  bl 0x61964 ×2 @0x27fd8/fe6, GRP_SetColor bl 0x69228 @0x27fec
  (0xcccccc=13421772 ✓), GL_DrawString bl 0x6c414 ×2 @0x28006/20 ✓.
- uibox.c drawMapBox 0x392ec..0x39316: GRP_SetColor 0x69228 con
  0xffffe3 (pool @0x39318 = UIBOX_MAPBOX_FILL ✓), GRP_FillBox 0x69370
  @0x39312 con x+0xb/y+0xb/w-0x16/h-0x16, sp 0/0 ✓.
- Serie [C05] completa: los 11 módulos con golden de mi carril tienen
  citas muestreadas CONFORME (questbookui, drop, sceneinput, screenfx,
  effectstate, effectimg[A-V15], texex[A-V12], purchase, effectobj,
  questionpopup, uibox).

## u-BM5.36 (reloj ~158min) — cruce u384/u385 CONFORME + ítems obsoletos en PENDIENTES-BRAVO
- u385 setUnitMapObjPosition 0x235d1: flag==0 exige celda 0xFF (truco
  ldrb+adds #1+bne @0x235f8-00), flag!=0 forzada strb @0x23610 ✓.
- u384 setAllUnitPosition 0x474a1: bl setUnitMapObjPosition ×2
  @0x474ee/0x4753e, dropUnit 0x238cd @0x4759e, putEvent @0x475c6 ✓.
- PENDIENTES-BRAVO rev.6/7 obsoleto: "Bloques 16-19", "Bloques
  0x7a8..0x8af" y "getSetNameDefineIdx" están CERRADOS (B-F3.2 rev.117 +
  paperdoll.c: dispatch 0xb → bloque 16+dir data-driven sobre
  animDataDefine.dat; gsdi_test 264 checks OK). M6 audio: audio.c ya
  tiene BGM 12 pistas + SFX 32 + BGM_GetSoundNumber @0x7c168 — pendiente
  de validar 1:1 contra binario antes de darlo por cerrado (NO lo
  declaro: falta mi verificación).

## u-BM5.37 (reloj ~162min) — audio verificado 1:1 (cadena nativo→Java) + cita corregida
- Familia BGM_*/SND_* ELF trazada: BGM_SetSoundNumber 0x6c115 escribe
  m_nBGMSoundNumber @0x1ea138 via GOT; BGM_StopMusic 0x6c125 = -1 +
  bl JNI_StopBGMSound 0x1c555 @0x6c12e; BGM_LoadResource 0x6c135 →
  bl JNI_LoadBGMResource 0x1c399 @0x6c13e; SFX: loop 0x6c144..0x6c162
  con cmp #0x20 (32 SFX ✓ = N_SFX del port) + bl JNI_loadEffectSound
  0x1c5bd @0x6c15c; BGM_GetSoundNumber 0x6c169 (ldr r0 @0x6c16e).
- Direccion real: el .so llama HACIA ARRIBA a Java (JNI_* usan
  GetStaticMethodID/CallStatic* — evidencia jni-dex/cruce_cadenas_so.txt
  0x1c399..0x1c69d); el motor de audio vive en Java (m_cEffectPlayer).
  El port raylib (audio.c) implementa el contrato audible — metodologia
  caja negra ✓.
- CORREGIDA cita de audio.c: @0x7c168 era Ghidra → ELF 0x6c169 (+ lits
  de la familia anotados). M6 audio: funcionalmente CUBIERTO por el
  port; verificación 1:1 de la cadena ELF hecha en esta unidad.

## u-BM5.38 (reloj ~156min) — censo escritores counts/ptrs (0x794c4/0x79318): cierra mi cross u-BM5.25/u371 CON CORRECCIÓN
- Claim u371 (ALFA): "addNewUnit 0x46df9 único escritor INCREMENTAL de
  counts(0x111818)/ptrs(0x11181c)". Veredicto: CORRECCIÓN — hay un 2º
  escritor incremental: removeUnitFromGroup.
- addNewUnit 0x46df8 (dis2): counts[clase]++ strb @0x46e2a (r3=
  *(GOT 0x794c4) via lit 0x326ae+add pc @0x46e12); ptr insert str @0x46e28
  (r2=*(GOT 0x79318) via lit 0x324fa+add pc @0x46e1a; idx
  (0x28*clase+count)<<2). ✓ incremental.
- removeUnitFromGroup (dis2 0x47d80..0x47dd0): compacta la ptr table
  (loop 0x47db2..0x47dc8: str r2,[r1] con subs r1,#4 — desplaza entries
  −4) y DECREMENTA: subs r2,#1; strb r2,[r0,r5] @0x47dce (r0=counts via
  lit 0xfffff610 → GOT 0x794c4, r5=clase). ✓ INCREMENTAL (decremento).
- Reset/carga (no incrementales, verificados dis2): initGamePlaying
  zero counts[0..2] @0x53744-48 + strh @0x5374e; loadData counts[0]=1
  strb @0x4da1c + ptrs[0]=unit str @0x4da26 (restauración del héroe al
  cargar partida); checkAndRemoveWarUnitToTarget counts[1]=0 strb
  @0x470b2 tras liberar la tabla (loop 0x47094..0x470a4, bl 0x46d64).
- Falsos positivos excluidos con evidencia: spawnMyUnit @0x5ba0c escribe
  r4+0x83 (struct de unidad, campos 0x1c/0x38/0x70 — r4 NO es counts);
  shootGrenade/setHeroStartPos/updateOurUnit/checkReturnKey/etc escriben
  [ptr+imm] a través del puntero (campos del struct), no elementos.
- Método: censo GOT 2 patrones — (a) ldr rX,[pc,#imm] directo al slot +
  acceso [base]; (b) lit+add rX,pc (lit = slot−(addr+4), ÚNICO por
  función: el censo por valor de literal solo encuentra una función —
  corregido con dataflow lineal por función desde dynsym, start par
  (st_value&~1: el bit Thumb desalinea el decode — causa del censo vacío
  1ª pasada)). Tracker de registros lineal tiene falsos positivos por
  entradas stale: TODO escritor candidato se verificó sitio a sitio con
  dis2 antes de declararse.
- Conclusión para u371: CONFORME con corrección — escritores
  incrementales = {addNewUnit 0x46e2a/0x46e28 (+),
  removeUnitFromGroup 0x47dce (−)}; reset/carga = {initGamePlaying,
  loadData, checkAndRemoveWarUnitToTarget}. Avisado a ALFA.

## u-BM5.39 (reloj ~168min) — unidad completa: cadena deleteGroupUnit→removeUnitFromGroup→returnUnitToPool→clearMyField vs port unitpool
- Motivo: u-BM5.38 descubrió que removeUnitFromGroup es escritor
  incremental — verifico que el port replique TODA la cadena de borrado.
- Callers de removeUnitFromGroup 0x47d78: censo BL exacto (decodificador
  con J1/J2) = UN SOLO caller: deleteGroupUnit bl @0x490ea (contrato
  contract_unidades.md confirmado; deleteUnit NO la llama).
- deleteGroupUnit 0x49088 (dis2): cota del loop (s8)counts[grupo] via
  GOT 0x794c4 @0x490f8-0x49104 (lit 0x303c2+pc @0x490fe → 0x49102);
  filtro halfword unidad[2]==id @0x490ac-b2; removeUnitPosition ×2
  (bl 0x60d10 @0x490ba/0x490ca, u+0x92/u+0x94); removeUnitFromGroup
  (grupo, j, 1) @0x490ea con j retenido (la tabla se compacta dentro).
  Port unitpool_delete_group_unit: misma forma (j retenido, count--,
  shift) ✓.
- returnUnitToPool 0x46d64: 12 frees verificados (0x58f80, 0x58fd8,
  0x58f28, 0x59030, 0x59084, 0x59140, 0x59194, 0x591e8, 0x5923c, 0x59780,
  0x590d8, 0x58cd8) + g_nFreeMemory(0x10670c)=0 via slot 0x79458
  @0x46dae-b6. La devolución FÍSICA del slot al pool es u[0xd8]=0,
  escrita por clearMyField 0x58cd8 @0x58d08 (r2=0 cargado @0x58cfa;
  los otros 11 frees NO tocan 0xd8 — verificado grep dis2). Port:
  u[0xd8]=0 en delete paths = mismo contrato ✓.
- getUnitFromPool 0x46dc0: escanea 0x28 slots (stride 0x1e0, r3*15*32
  @0x46dd2-d6), u[0xd8]==0 → strb 1 @0x46de0. Port
  unitpool_get_unit_from_pool idéntico ✓.
- Campos de clearMyField (u[0x96]=4 @0x58ce0, u[0x98]=0xff @0x58ce8,
  u[0xa0]=0/u[0xa2]=-1 @0x58cf0-f2, u[0xc0]/u[0xc4]=0 @0x58cf6-f8,
  u[0xc8]=-1 @0x58d02, u[2]=-1 @0x58d06): el port NO los limpia al
  borrar, pero setMyStat 0x5975c (port mystat.c:85: 0x96/97=0, 0x98=0xff,
  0xa0=0, 0xa2=-1, 0xa4=-1, 0xc0/0xc4=0, 0xc8=0xff) + setters de tipo los
  igualan en la reutilización → sin divergencia observable final ✓.
- ÚNICO hueco real: u[0x1dc] (índice de objeto de partícula): ELF hace
  bl 0x67c10 (freeParticleObjectUsingIndex) @0x58d12 si [0x1dc]<0 y
  str -1 @0x58d16; el port no lo toca → ya declarado como deuda del
  render en rayapp.c:1577-79 (territorio COORD, wiring createParticle).
  Anotado; no es bug nuevo de unitpool.
- Golden unitpool_test.py: 4016 checks, 0 fallos. make all 0 warnings.
  Suite completa en fondo (/tmp/suite_u39.log) al cierre.

## u-BM5.40 (reloj ~172min) — spawnMonster 0x4926c y deleteUnit 0x4911c verificados 1:1 vs port unitpool
- spawnMonster 0x4926c (dis2): monster_count = #{u[0xd9]!=0} sobre la
  lista INICIAL de grupo 1 (loop 0x49292-0x492ae, cota (s8)counts[1] via
  GOT 0x794c4 lit 0x3024c+pc @0x49274→0x49278, elist = ptrs(0x79318)+0xa0
  @0x49282-8c); el claim del port ("cap contra conteo INICIAL, no
  re-cuenta") es EXACTO: r3 se guarda en [sp,#0x14] @0x492b6 y el cap
  (s8)*(GOT 0x799C8) <= monster_count se compara con ese valor en CADA
  iteración @0x492c2-d2 sin recalcular. Slot cap 0x799C8
  @0x492c2-c8 (lit 0x306fe+pc @0x492c6→0x492ca). addNewUnit(id,1)
  @0x492d8; c_pto(u+0x92/u+0x94) bl 0x60d10 @0x492e6/0x492f4; dropUnit
  via slot 0x79420 @0x49300-0x4930e (lit 0x3011c+pc @0x49300→0x49304,
  r3=u[0] ldrsb, [sp]=1); setUnitStatus(u,0xa) bl 0x58df0 @0x49318;
  u[0xd9]=1 strb @0x4931e. Port unitpool_spawn_monster: todo ✓.
- deleteUnit 0x4911c (dis2): counts base via GOT 0x794c4 (lit
  0x3039c+pc @0x49124→0x49128), count=(s8)counts[grupo] @0x4912c-34;
  búsqueda por u[0]==idx sobre ptrTable[grupo] (GOT 0x79318 lit
  0x301d4+pc @0x49140→0x49144; ldrsb u[0] @0x4914c; índice found
  guardado [sp,#0x10] ANTES del incremento @0x4913e, y found+1 en
  [sp,#8] @0x491ce); removeUnitPosition ×2 (bl 0x60d10 @0x49158/0x49174,
  bl 0x23598 @0x4918a con board via slot 0x79420 lit 0x3029a+pc
  @0x49182→0x49186); returnUnitToPool bl 0x46d64 @0x49190; compactación
  elist[k]=elist[k+1] desde found (r0=(0x28*grupo+found+1)*4
  @0x4919e-a0; loop 0x491a4-0x491bc: str [r1-4] con r3 += 4; cota
  r7<count); counts[grupo]-- @0x491c0-c2. Port unitpool_delete_unit:
  forma idéntica (for i=found; i<count-1; list[i]=list[i+1]) ✓.
- Golden unitpool_test.py 4016/4016; suite completa 175/175
  (/tmp/suite_u39.log, releída este turno); make all 0 warnings.

## u-BM5.41 (reloj ~175min) — HUECO detectado: spawnMyUnit 0x5b898 NO porteado (flujo vivo de paintGame)
- dynsym: spawnMyUnit 0x5b898 (508 B, 0x5b898..0x5ba94). NO está en
  ASM-VERIFICACION ni en port/. Único caller: paintGame bl @0x230fa
  (censo BL exacto) → se ejecuta CADA frame del campo/pueblo.
- Trazado insn-a-insn (dis2 0x5b898..0x5ba94):
  * Gates: (s8)*g(0x7958c→0x7d808) >= 0 @0x5b8a8-b4; (s16)*g(0x7989c→
    0x11bbf4) <= 0 @0x5b8b6-c4; líder = ptrs[0] (r5 = *(GOT 0x79318)
    ldr @0x5b8aa — grupo 0 índice 0).
  * Valores de spawn desde getBladeDataValue 0x5809c (porteada ✓):
    id 8 → [sp,0x14] @0x5b8d6-da; id 9 → [sp,0x20] @0x5b8f2-fa;
    id 1 → [sp,0x10] @0x5b8dc-ea (count); id 5/3/7/4/6/0 para stats del
    unit nuevo (u[0x20]/u[0x1c], u[0x40]/u[0x38], u[0x83], u[0x70],
    u[0x18]+u[0x14]=v², u[0x1d8]/u[0x1da]).
  * Presupuesto: líder[0x24] vs [sp,0x14] @0x5b8f6-fe; líder[0x24] -=
    valor @0x5b968-6a.
  * Barrido (NO poda por distancia — corrección de mi 1ª lectura):
    loop BACKWARDS sobre la tabla grupo 0 (counts[0] via GOT 0x794c4 lit
    0xfffff610 @0x5b902-08; índice desde count-1, [sp,0x18]=ptrs_base+
    4*(count-1), [sp,0xc] byte-offset que baja de 4 en 4 @0x5b94e-52):
    por CADA unidad excepto la 0: setDamagePrint(8, x, y+0x28)
    bl 0x466c0 @0x5b93a (ELF 0x466c0 = setDamagePrint dynsym, porteada ✓)
    y deleteUnit(0, u[0]) bl 0x4911c @0x5b94a; cota r4=counts[0]-- con
    while r4>0 @0x5b954-5e → elimina índices count-1..1, conserva el
    líder (0). Mecánica: re-spawn del séquito.
  * Spawn: addNewUnit(0, id9) bl 0x46df8 @0x5b982; resetOurUnitStat
    bl 0x5ad1a @0x5b992 (NO porteada, 402 B dynsym); dropUnit via slot
    0x79420→0x116508 @0x5b9b0-c0 (lit 0xfffff56c+GOT base 0x79eb4);
    setUnitStatus(u,0) bl 0x58df0 @0x5b9c8; createParticleObject(x, y,
    1, 0, 0) bl 0x67b50 @0x5b9de (retorno no almacenado — efecto puro).
  * Salida: strh 0x12c a *(GOT 0x79898→0x7d806) y a *(0x7989c→0x11bbf4)
    @0x5ba62-6e. (CORRECCIÓN u-BM5.44: esta línea decía antes
    "0x798d0→0x110a1a y *(0x7958c→0x7d808)" — slots mal resueltos en el
    trazado u-BM5.41; los literales reales son 0xfffff9e4 @0x5ba62 →
    0x79898 y [sp,#0x28] = *(0x7989c) leído @0x5b8b6-8c. Verificado con
    lectura de valores de fichero: 0x79898→0x7d806, 0x7989c→0x11bbf4.)
- Dependencias porteadas: getBladeDataValue ✓, setDamagePrint ✓,
  addNewUnit/deleteUnit/dropUnit/setUnitStatus/createParticleObject ✓.
  FALTAN: spawnMyUnit (508 B) y resetOurUnitStat 0x5ad1a (402 B,
  resetea stats del unit nuestro desde CHAR_DATA — no verificada aún).
- Declarado PENDIENTE para cola del COORD. No lo porteo esta jornada
  (reloj ~175/300; golden 1:1 exige resetOurUnitStat + verificación de
  sus 4 globals — unidad siguiente si el admin lo asigna).

## u-BM5.42 (reloj ~178min) — resetOurUnitStat 0x5ad1a trazado parcial: determinista, switch 4 casos, PENDIENTE de port
- Propósito: dependencia de spawnMyUnit (u-BM5.41). dynsym 0x5ad1b
  (402 B → 0x5ad1a..0x5aeac).
- Gate: (s16)u[0xa6] != 0 → salida inmediata @0x5ad2a-2e (solo unidades
  nuestras, tipo 0).
- Resets verificados: u[0xda]=u[0xdb]=0 @0x5ad34-6; u[0x20]=u[0x28]=10
  @0x5ad3a-3c; u[0x34..0x40]=1 (words) @0x5ad50-6; u[0x44..0x60]=0
  (8 words) @0x5ad58-66; u16[0x64/0x66/0x68/0x6a]=0 @0x5ad6a-70;
  u16[0x70]=u16[0x78]=1 @0x5ad76-7c; u16[0x7a]=u16[0x7c]=1 @0x5ad82-8;
  u16[0x7e]=u16[0x80]=0 @0x5ad8e-90; strh r5 → u+0x90 @0x5ad92 (r5=arg1).
- Switch: (s8)u[0x82]-1 <= 3 @0x5ad96-a0 via trampolín
  __gnu_thumb1_case_uqi 0x6e990 @0x5ada6 (NO es call — dispatch de
  tabla); 4 casos reasignan punteros r5/r6/r7 (@0x5adb6-dd8) para los
  strh siguientes. bl 0x6e990 con r2/r3 = args del trampolín, no args
  de llamada.
- Fórmulas: idiv __aeabi_idiv 0x6e9b8 (blx @0x5ae22/0x5ae2e/0x5ae36/
  0x5ae48/0x5ae50/0x5ae78 — divisiones por 0xa/0x28/0x64 sobre productos
  0x19*arg, 0x12*arg etc.) → u[0x24]=u[0x28]=arg1 @0x5ae1c-e; HP/MP:
  r3=(3*r5) [sp,0x10]... (3*r5+0x14+idiv) - (s16)idiv - 10 → u[0x20]=
  u[0x1c] @0x5ade2-0e; u[0x40]=u[0x38]= suma idiv @0x5ae5a-e;
  u[0x3c]=u[0x34]= u[0x38]-arg1-3 @0x5ae60-8; u16[0x70]=0 @0x5ae6a;
  u16[0x78]=0x50 @0x5ae6e; u16[0x7c]=5 @0x5ae74; u16[0x7e]=0x64 @0x5ae76;
  u[0x44]=[sp,8]*v², u[0x48]=v1*v2, u[0x4c]=v1*v3, u[0x50]=v1*r6
  @0x5ae86-92 (r5 = valor tras el switch — ver abajo, pendiente de
  precisar el flujo de registros por caso).
- Clamps finales: u[0x1c] = min(u[0x1c], u[0x20]) @0x5ae94-9c; u[0x24] =
  min(u[0x24], u[0x28]) @0x5ae9e-a6. Cola 0x5aea8-0x5aeac = epílogo
  (add sp,#0x1c; pop {r4,r5,r6,r7,pc}) — función cerrada.
- Tabla del switch LEÍDA (raw @0x5adaa, offset=va en seg1): bytes
  02 06 0d 13 → casos 0/1/2/3 → 0x5adae / 0x5adb6 / 0x5adc4 / 0x5add0
  (todos dentro del bloque ya desensamblado; caso 0: strh r3,[r1] +
  r7=r5, r6=0; caso 1: r7=0, r6=r5, strh r3,[sp4-ptr]; caso 2: r6=0,
  strh r3,[r7], r7=0, sp4=r5; caso 3: strh r3,[r6], r6=0, sp8=r5,
  r7=0). strh r3 (0x12c) = escritura del valor 300 en el halfword
  apuntado. Flujo fino de r1/r5 (proviene de r1=u+0x68 antes del
  switch; asrs r5,r1,#0xc @0x5adac común) requiere simulación de
  registros caso a caso en la unidad de port — anotado, sin inferir.
- Veredicto: determinista (sin RNG — idiv, no getRandom); portable 1:1
  con golden espejo. NO porteado este turno: el switch de 4 casos exige
  leer su tabla y trazar los strh de cada caso antes de escribir el C
  (regla: nada inventado). Queda PENDIENTE junto a spawnMyUnit (u-BM5.41)
  — unidad estimada 60-90 min en próxima jornada.

## u-BM5.42b (reloj ~176min) — switch de resetOurUnitStat RESUELTO: 0x5adaa/0x5adac son TABLA, no código
- Las "instrucciones" lsls r2,r0,#0x18 @0x5adaa y asrs r5,r1,#0xc
  @0x5adac que me trababan el flujo SON la tabla del switch (bytes
  02 06 0d 13 = halfwords 0x0602/0x130d decodificados como código por
  desalineación) — NUNCA se ejecutan. El trampolín case_uqi 0x6e990
  salta DIRECTO a 0x5adae/b6/c4/d0.
- Semántica del switch (r5 = arg1 INTACTO en todos los casos; r3 =
  0x12c): caso u[0x82]-1 = 0 → u16[0x68]=300, sp4=0, sp8=0, r7=arg1,
  r6=0; 1 → u16[0x6a]=300, sp4=sp8=0, r7=0, r6=arg1; 2 → u16[0x66]=300,
  sp4=arg1, sp8=0, r7=0; 3 → u16[0x64]=300, sp4=0, sp8=arg1, r7=0.
  (r6/r7/[sp4]/[sp8] alimentan los productos u[0x44]/u[0x48]/u[0x4c]/
  u[0x50] @0x5ae7c-92.) Caso u[0x82]-1 > 3 (bhi @0x5ada0) → salta a
  0x5adda: r6=r7=0, sp4=sp8=0 SIN escribir 300.
- La fórmula r5=(u+0x68)>>12 que sospeché es FALSA — artefacto de
  decodificar la tabla como instrucción. La función es 100%
  determinista y portable sin ambigüedad. Port completo estimado
  45-60 min (formulas idiv + golden espejo): siguiente unidad tras el
  reporte de cierre.
- Lección de método nueva: un `bl` a __gnu_thumb1_case_* NO es llamada
  — el trampolín reescribe lr con la tabla que está JUSTO DESPUÉS del
  bl; los halfwords entre bl y el primer caso son datos. dis2 los
  desensambla como código si se arranca ahí.

## u-BM5.43 (reloj ~188min) — resetOurUnitStat @0x5ad1a PORTEADO 1:1 + golden espejo
- Port completo en port/src/unitpool.c (unitpool_reset_our_unit_stat) +
  declaración en unitpool.h + CLI `rourstat <arg1> <u82> <a6> <seed>` en
  main.c (patrón LCG de unitpool2, dump hex completo de los 0x1e0 bytes).
- Golden espejo tests/rourstat_test.py: referencia Python independiente del
  asm (insn a insn, con cdiv/mul32 32-bit) contra el C — ROURSTAT PASS=87
  FAIL=0. Suite completa SUITE PASS=176 FAIL=0. make all 0 warnings.
- Fórmulas verificadas en el golden (todas con __aeabi_idiv 0x6e9b8,
  truncado hacia cero): v1 = 3*arg1+0x14+idiv(0x1b*arg1,10) −
  (s16)idiv(arg1,10) − 10 → u32[0x20]=u32[0x1c]; h1 = idiv(3*arg1,0x28)
  (r0=[sp,#0x10]=3*arg1, NO v1); t = idiv((0x19*arg1+0x32)*(arg1+2),10)+0x64;
  h2 = idiv(t, h1+5) — divisor r1=h1+5 @0x5ae32, NO 40; v2 =
  idiv(idiv((0x12*arg1+0x24)*(arg1+2),10)+0x64,0x28); u32[0x38]=u32[0x40]=
  h2+v2; u32[0x34]=u32[0x3c]=h2+v2−arg1−3; k = idiv(u32[0x38]−arg1−3, 0x64);
  u32[0x44]=sp8*k, [0x48]=sp4*k, [0x4c]=r7*k, [0x50]=r6*k.
- Semántica fina confirmada por el golden: (1) [sp,#0xc] se REUTILIZA
  (b @0x5adfc, luego arg1+2 @0x5ae20) — usar b después de 0x5ae20 es error;
  (2) los clamps 0x5ae94-0x5aea6 corren SIEMPRE, incluso con gate
  (s16)u[0xa6]!=0 fallido (b @0x5ad2e salta directo a ellos); (3) default
  del switch (u[0x82]-1 >3): r6=r7=0 con r3=0 del gate, sin escribir 300;
  (4) los resets u32[0x54..0x60]=0 quedan sin tocar por las fórmulas.
- u[0x82] y arg1 son del trazado u-BM5.42/42b (sin cambios). Hueco restante
  del carril: spawnMyUnit 0x5b898 (u-BM5.41) — su dependencia crítica ya
  está cerrada.

## u-BM5.44 (reloj ~205min) — spawnMyUnit @0x5b898 PORTEADO 1:1 + golden espejo — hueco u-BM5.41 CERRADO
- Port completo: unitpool_spawn_my_unit en port/src/unitpool.c + SpawnMyUnitEnv
  en unitpool.h + CLI `spawnmyunit <seed> <sb> <cool> <n_pre> [lv= sl= bn=
  rt= c4= c6= bt=]` en main.c. Golden espejo tests/spawnmyunit_test.py:
  SPAWNMYUNIT PASS=12 FAIL=0 (reutiliza Sim de unitpool_test, BladeEnv de
  blade_test y ref_rourstat de rourstat_test). Suite SUITE PASS=177 FAIL=0;
  make all 0 warnings.
- Re-trazado insn a insn (0x5b898-0x5ba72) con 2 CORRECCIONES al trazado
  u-BM5.41: (1) la Salida escribe *(0x79898→0x7d806) y *(0x7989c→0x11bbf4),
  NO 0x798d0→0x110a1a (lit 0xfffff9e4 @0x5ba62 + [sp,#0x28]; valores de
  fichero verificados); (2) el u16 @BLADE_SUMMON_DATA[sb*0xa+2] es el TIPO
  de addNewUnit (r0 @0x5b982), no el nº de unidades — contract_unidades §4
  corregido. Nº de unidades = (s8)(u8)bdv(sb,1); coste = bdv(sb,8).
- Semántica fina confirmada: (1) el barrido fase 1 usa counts[0] leído UNA
  vez (r4 @0x5b908; registro, no relectura tras cada deleteUnit) — slots
  accedidos n0-1..1 backwards, exacto; (2) gate de presupuesto ANTES del
  barrido (0x5b8f6-900) pero el descuento DESPUÉS (0x5b960-6a); (3)
  addNewUnit NULL → solo i++ (0x5b986-8); (4) resetOurUnitStat recibe
  (s16)bdv(sb,9) @0x5b98c-92; (5) createParticleObject con coords de la
  unidad NUEVA (u[0x92]/u[0x94], r3=u+0x92 @0x5b9cc), retorno ignorado.
- Hooks en el golden: setMyStat noop (unitpool2-pattern; mystat_test
  cubre la función), setUnitStatus = unit_set_status REAL (status 0 ==
  modelo Sim), createParticleObject logueado (particle tests cubren la
  función), setDamagePrint logueado. blade_get_blade_data_value llega por
  puntero en SpawnMyUnitEnv (unitpool.c sigue sin enlazar blade.c —
  bossevt/bosstgt tests re-verificados verdes).
- Carril M5 (unidades pendientes rev.7): spawnMyUnit + resetOurUnitStat
  CERRADOS. Quedan en mi cola: partículas restantes (createParticleObject
  ya 1:1 en particle.c), tintes modos 4/5/6, texenv EX 2/3.

## u-BM5.45 (reloj ~215min) — drawUnitImg @0x60730 TRAZADO COMPLETO insn a insn; callees identificados por símbolo; port del tinte PENDIENTE (trazado de 0x6dd00 requerido)
- Identidades dynsym verificadas (st_value&~1): 0x69228=GRP_SetColor
  (size 8), 0x69230=GRP_SetAlpha (size 8), 0x69240=GRP_SetScale (size 44),
  0x6bff2=MC_grpGetImageProperty (size 28). Los 4 draw (0x69618, 0x6964a,
  0x69668, 0x69736) NO están en dynsym ni .symtab (stripped) = funciones
  locales sin nombre.
- Firma real: drawUnitImg(img r5, x r6, y r7, mode r4, COLOR/ESCALA en
  [sp,#0x38] = 5º arg por STACK). Prologo: 2x MC_grpGetImageProperty(img,
  r1=0→w en [sp,#0x18]; r1=1→h en [sp,#0x1c]) via bl 0x6bff2 (x2).
- Switch mode-1 (bhi>9 → default 0x6082e); case_uqi bl @0x6075e, tabla
  @0x60762 bytes `05 07 21 2c 35 4c 3e 44 17 55` → targets 0x60762+2*byte:
  mode1→0x6076C, mode2→0x60770, mode3→0x607A4, mode4→0x607BA, mode5→
  0x607CC, mode6→0x607FA, mode7→0x607DE, mode8→0x607EA, mode9→0x60790,
  mode10→0x6080C.
- Semántica por modo (verificada insn a insn):
  - default (mode 0 y >10) @0x6082e: bl 0x69618(x, y, w, h, stack: img,
    0,0,0,0) — draw normal sin estado.
  - mode1 @0x6076c: GRP_SetScale(0xa) → bl 0x69736(img, x, y, 0, stack:
    mode, mode).
  - mode2 @0x60770: GRP_SetColor(0xffffff) + GRP_SetScale(0xa) → 0x69736
    (img, x, y, 0, stack: 1, 0).
  - mode3 @0x607a4: GRP_SetAlpha([sp,#0x38]) → bl 0x6964a(img, x, y, 0,
    stack: mode).
  - mode4 @0x607ba: GRP_SetColor([sp,#0x38]) → bl 0x69668(x, y, w, h,
    stack: img, mode, mode, mode, 1, mode).
  - mode5 @0x607cc: GRP_SetColor([sp,#0x38]) → 0x69668(x, y, w, h, stack:
    img, mode, mode, mode, 4, mode).
  - mode6 @0x607fa: GRP_SetColor([sp,#0x38]) → 0x69668(x, y, w, h, stack:
    img, mode, mode, mode, 5, mode).
  - mode7 @0x607de: SIN SetColor → 0x69668(x, y, w, h, stack: img, 0, 0,
    0, 2, 0).
  - mode8 @0x607ea: SIN SetColor → 0x69668(x, y, w, h, stack: img, 0, 0,
    0, 3, 0).
  - mode9 @0x60790: GRP_SetScale([sp,#0x38]) → 0x69736(img, x, y, 0,
    stack: mode, mode) — confirma paperdoll.c:387-401 ya portado (5º arg
    = escala del unit; modos 1/2 usan escala fija 10).
  - mode10 @0x6080c: GRP_SetAlpha([sp,#0x38]) → 0x69668(x, y, w, h,
    stack: img, mode, mode, mode, 7, mode).
- 0x69668 trazada (0x69668-0x696b8): wrapper de draw EX — si flag==0:
  SetScale(0)+SetAlpha(0xff)+bl 0x692a0(0) y return; si no: propaga 6 args
  de stack a 0x6dd00 (draw real), SetScale(0)+SetAlpha(0xff) de reset, y
  bl 0x692a0(0). El 5º arg style (1/4/5/2/3/7) y el efecto de píxel del
  tinte (¿modulate RGB? ¿blend?) viven en 0x6dd00.
- HIÓTESIS (no verificada, pendiente trazado de 0x6dd00): GRP_SetColor fija
  un color de modulación global que 0x6dd00 aplica al blit; style = variante
  de aplicación (1/4/5/7 modulate con distinto canal, 2/3 sin color). El
  A/B visual (contract_jni §4) debe confirmarlo antes de portear.
- PENDIENTE (cola M5): trazado de 0x6dd00 (y 0x69736/0x6964a) para portear
  canvas_blit_tinted 1:1 en paperdoll.c/raster.c + golden espejo. NO se
  porta sin esa evidencia (regla §5).

## u-BM5.28c (reloj ~222min) — RE-CENSO escritores 0x1EC184/0x1EC188 (respuesta A-V27): mis citas de u-BM5.28 VERIFICADAS CORRECTAS; la corrección A-V27 de ALFA usa base GOT errónea
- Base GOT real: r5 = 0x79EB4. Prólogo initScreenSize (función en 0x1b1f4,
  push @0x1b1f4): `ldr r5,[pc,#0xd0]` lit 0x5ecb2 @0x1b1f6 + `add r5,pc`
  @0x1b1fe. En ADD high-register Thumb la lectura de PC = insn+4 SIN
  alinear → r5 = 0x1b202 + 0x5ecb2 = 0x79EB4 (alineada). Confirmación
  cruzada: GL_SetCurrentBuffer (0x6e1f0) usa `add r4,pc` @0x6e1f8 con lit
  0xbcb8 → 0x6e1fc + 0xbcb8 = 0x79EB4, misma base. (La base 0x79EA0
  implícita en A-V27 haría los slots 0x791FC/0x79210 — NO separados 4
  bytes como exigen los literales −0xCA4/−0xCA0 compartidos.)
- GOT slots verificados byte-level (seg2, offset = vaddr−0x1000):
  0x791F4→0x1EC1A0, 0x791F8→0x1EC190, 0x791FC→0x1EC19C, 0x79200→0x1EC18C,
  0x79204→0x1EC198, 0x79208→0x1EC194, 0x7920C→0x1EC180, 0x79210→0x1EC188,
  0x79214→0x1EC184.
- initScreenSize(arg0=W, arg1=H, arg2): *(0x1EC1A0)=arg0 @0x1b206;
  *(0x1EC190)=arg0 @0x1b20e; *(0x1EC19C)=arg1 @0x1b214; *(0x1EC18C)=arg1
  @0x1b21c; si arg2≠0: *(0x1EC198)=arg0, *(0x1EC194)=arg1, *(0x1EC180)=0.
  Tail: str@0x1b2b8 → slot 0x79210 → *(0x1EC188) = (*(0x1EC190))>>1;
  str@0x1b2c4 → slot 0x79214 → *(0x1EC184) = (*(0x1EC18C))>>1.
- GL_SetCurrentBuffer(arg1, arg2): *(0x1EC190)=arg1 @0x6e1fe;
  *(0x1EC18C)=arg2 @0x6e206; str@0x6e20c → slot 0x79210 → *(0x1EC188) =
  arg1>>1; str@0x6e212 → slot 0x79214 → *(0x1EC184) = arg2>>1. (El target
  de 0x6e20c que A-V27 dejó "no resuelto" queda resuelto: 0x1EC188.)
- CONCLUSIÓN: 0x1EC188 = W>>1 (half width), 0x1EC184 = H>>1 (half
  height) — ambas escritas por initScreenSize y GL_SetCurrentBuffer con
  cadena única; 0x1EC19C = H raw (no X>>1: en 0x1b2bc se lee *(0x1EC18C)
  vía [sp,#0xc] = slot 0x79200, no 0x1EC19C). Mis citas u-BM5.28 (0x1b2b8→
  0x1EC188, 0x1b2c4→0x1EC184, 0x6e212→0x1EC184) confirmadas; A-V27
  desplazada un slot por base 0x79EA0 vs 0x79EB4.
- A-V30 (método de censo BL): uso tools/fase0_dis2.py (decodificador
  propio validado), no censo manual de bits. BL backwards validado contra
  targets conocidos: bl case_uqi @0x6075e → 0x6e990 (−0x18d2) y bl
  __aeabi_idiv @0x5b898-area resueltos exactos por dis2 → sign-ext 25-bit
  correcto (S:I1:I2:imm10:imm11 con I1=NOT(S XOR I2), offset = imm25<<1).

## MODO CIERRE (reloj 240min) — jornada 2026-12-16
- Unidades completadas hoy: u-BM5.43 (resetOurUnitStat 0x5ad1a 1:1+golden
  87), u-BM5.44 (spawnMyUnit 0x5b898 1:1+golden 12), u-BM5.45 (drawUnitImg
  0x60730 trazado completo + callee dynsym), u-BM5.28c (re-censo 0x1EC184/
  0x1EC188, respuesta A-V27+A-V30, base GOT 0x79EB4 demostrada doble).
- Estado: tip 8192e01 en agent/bravo, todo pusheado. SUITE PASS=177 FAIL=0;
  make all 0 warnings.
- Arranque próxima jornada: trazado de 0x6dd00 (0x6dd00-0x6de4e, ~0x14E
  bytes, dimensionado hoy: prólogo con malloc 0x6f520 x2 + blx 0x6f5cc/
  0x6f9c0) → port canvas_blit_tinted (modos 4/5/6/7/8/10) + golden espejo.
  Después: texenv EX 2/3 (M5). Pendiente del COORD: wiring rayapp.c (hooks
  screen_S 0x79db0, init_particle 0x67a5c, get_weapon_index 0x66d60).
- FRICCIÓN MEDIDA de la jornada:
  1. Mapeo de segmentos ELF (2 zonas con deltas de offset distintos) —
     costó ~1 unidad de confusión en lecturas raw; solución documentada.
  2. Bit Thumb en st_value de dynsym (impar) — patrón resuelto, script
     reutilizable en sesión.
  3. Tablas case_uqi decodificadas como código por dis2 (2 veces: 0x5adaa,
     0x60762) — hay que saltarlas a mano tras el bl.
  4. Dependencia blade.c desde unitpool.c rompía tests bossevt/bosstgt —
     resuelto con hook puntero en SpawnMyUnitEnv (u-BM5.44).
  5. Hex corto en CLI de golden (sl=/lv= son hex por byte) — debugging
     largo evitable; documentado en tests.
  6. Amend + force-with-lease tras push temprano (u-BM5.42b).
  7. Desalineación de dis2 en zonas de datos/pools (0x1a800-0x1b1f0) —
     localizar prólogo por bytes 0xB5F0 en vez de confiar en el barrido.
  8. Cross de ALFA (A-V27) desplazó los targets por base GOT 0x79EA0 vs
     0x79EB4 (PC sin alinear en add rX,pc) — resuelto con doble cadena;
     costo ~1 unidad de re-censo.

## u-BM5.47 (reloj ~225min) — 0x6dd00 (draw real del tinte) TRAZADO COMPLETO 0x6dd00-0x6de26: path GL confirmado; tinte = color de estado GRP aplicado al quad
- Firma: 0x6dd00(r0=[sp,#0x2c] ptr coords x?, r1→[sp,#0x28], r2→r4, r3→
  [sp,#0x18], stack: [sp,#0x48]=ptr tex id, [sp,#0x4c/0x50]=coords,
  [sp,#0x54]=flag blend, [sp,#0x58]=style, [sp,#0x5c]=flag 0x69668 u8).
- r5 = GOT base 0x79EB4 TERCERA confirmación (add r5,pc @0x6dd56, lit
  0xc15a: 0x6dd5a + 0xc15a = 0x79EB4).
- Flujo exacto: sub_6ccaa (matrices, wrappers float 0x6f520/0x6f5cc/
  0x6f9c0) → glPushMatrix @0x6dd64 → glEnable(GL_TEXTURE_2D 0xde1) +
  glEnable(GL_BLEND 0xbe2) → glBindTexture(GL_TEXTURE_2D, *(r6)) @0x6dd78
  (r6 = [sp,#0x48], puntero a tex id) → sub_6f998(1.0f) check: si 0,
  glBlendFunc(GL_SRC_ALPHA 0x302, *(flag u8)==0 ? GL_ONE_MINUS_SRC_ALPHA
  0x303 : 1) @0x6dda0 (flag de [sp,#0x5c], el u8 del wrapper 0x69668) →
  bl 0x6d288 @0x6ddd4 (QUAD RENDERER: r0..r3 + stack [sp]=r6 tex ptr,
  [sp,#4..0x10] coords; el censo BLX de ALFA A-V22 lo cubre: 8 EX + cola)
  → glDisable(GL_BLEND) + glDisable(GL_TEXTURE_2D) @0x6ddda-dde0 →
  glPopMatrix @0x6dde4 → glColor4f(*(r5-0xB4), *(r5-0xB8), *(r5-0xBC),
  *(r4)) @0x6ddfe (restore desde globals de GRP_SetColor/SetAlpha via
  slots GOT r5-0xB4/-0xB8/-0xBC) → sub_6cda0(0xff) @0x6de04 (reset alpha
  = GRP_SetAlpha(0xff) cuerpo), sub_6cea8(0) @0x6de0a, sub_6ce88(1.0f)
  @0x6de12, sub_6cec8(0) @0x6de18 (resets escala/estado), glBlendFunc
  (0x302, 0x303) @0x6de20 restore.
- CONCLUSIÓN PARA EL TINTE (evidencia doble extremo a extremo): el color
  de GRP_SetColor vive en globals apuntadas por slots GOT (r5-0xB4/-0xB8/
  -0xBC leídas al restore); el quad renderer 0x6d288 lo consume al dibujar
  (color de vértice GL). HIÓTESIS anotada 1:1-style: canvas_blit_tinted =
  multiplicación RGB del tinte por pixel; los styles 1/4/5/2/3/7 pasan por
  [sp,#0x58]→[sp,#0x10] a 0x6d288 — variante de blending/modulación
  interna del quad, PENDIENTE trazar 0x6d288 (cuerpo compartido con censo
  A-V22 de ALFA) para confirmar.
- Próxima unidad: trazado de 0x6d288 (0x6d288-0x6d3dc aprox, censo BLX
  ya validado por ALFA) → resolución completa de styles → port
  canvas_blit_tinted + golden.

## u-BM5.48 (reloj ~226min) — TINTES MODOS 4/5/6 PORTEADOS: canvas_blit_tinted 1:1 + CLI blittint + golden espejo 7/7; cadena completa verificada extremo a extremo
- Cadena binaria completa (evidencia en los dos extremos): drawUnitImg
  @0x60730 modos 4/5/6 → GRP_SetColor([sp,#0x38]) @0x69228 → bl 0x69668
  (style 1/4/5 + flag u8 = mode ≠ 0) → 0x6dd00: glBlendFunc(GL_SRC_ALPHA
  0x302, GL_ONE) [flag≠0 @0x6dda0] → bl 0x6d288 → switch case_uhi
  (__gnu_thumb1_case_uhi @0x6e9a4, tabla @0x6d36c u16, lr=0x6d36c):
  style 0→0x6d758, 1/4/5→0x6d69e (MISMO CASO), 2→0x6d37c, 3→0x6d45a,
  6/7→0x6d750, >7→0x6d76a → caso común @0x6d69e: glColor4f(*(r4-0xB4),
  *(r4-0xB8), *(r4-0xBC), *(r4-0xC0)) = color GRP_SetColor como color de
  vértice → glDrawArrays.
- SEMÁNTICA VERIFICADA: modos 4/5/6 = GL_MODULATE + blend (GL_SRC_ALPHA,
  GL_ONE) = aditivo modulado: fa = tex.a*tinte.a; out.rgb = dst.rgb +
  tex.rgb*tinte.rgb*fa/255²; out.a = dst.a + fa²/255 (clamp 255). Modos
  7/8 (styles 2/3, flag=0): blend (SRC_ALPHA, ONE_MINUS_SRC_ALPHA) normal
  + configs texenv COMBINE de dos texturas (0x6d37c tiene glActiveTexture
  GL_TEXTURE1 0x84C1 + 2ª config @0x6d404-0x6d44a — son los texenv EX del
  pendiente M5). Modo 3 (style 0): glColor4f(1,1,1, alpha global).
- Port: canvas_blit_tinted en port/src/raster.c + decl en raster.h (mul8
  redondeado +127/255 fija convención entera replicada en Python, misma
  aproximación que canvas_blit vs PIL). CLI `blittint <out.ppm> <cw> <ch>
  <tr> <tg> <tb> <ta> [dx dy] [sw sh]` en main.c (sprite sintético
  determinista 32x32 con zona alpha=0). Golden tests/blittint_test.py:
  BLITTINT PASS=7 FAIL=0 (7 tintes: blanco, rojo, azul, gris, alpha 128,
  negro no-op, mixto).
- Verificación: SUITE PASS=178 FAIL=0 (177 + blittint); make all 0
  warnings. make rayapp NO construible en sandbox (falta
  raylib-src/src/libraylib.a, no descargable sin red — preexistente, no
  causado por este cambio; raster.c/main.c no entran en rayapp).
- PENDIENTE: wiring de canvas_blit_tinted en los callers de drawUnitImg
  con modos 4/5/6 (requiere trazado de dichos callers, M4 jumptable
  updateGamePlaying); texenv EX styles 2/3 (0x6d37c/0x6d45a) ahora
  localizados y semi-trazados.

## u-BM5.49 (reloj ~234min) — censo callers de drawUnitImg: 14 BL, todos en drawNormalSizeUnit @0x44d50-0x45d4a; patrón wiring tinte confirmado; cross-validación texex B-M5.10/11
- Censo BL a 0x60730 con decodificador propio VALIDADO contra 4 bls
  conocidos (0x6ddd4→0x6d288, 0x6d368→0x6e9a4, 0x6075e→0x6e990,
  0x6dd14→0x6ce98; S:I1:I2:imm10:imm11, I1=NOT(S^J1), off = imm25<<1,
  base = addr+4): 14 callers, todos en 0x450ec..0x45d1c, dentro de UNA
  función con prólogo push @0x44d50 = drawNormalSizeUnit (ya portada
  1:1+golden en paperdoll.c). Rango real 0x44d50-0x45d4a EXTENDERÁ el
  documentado (Aurum.md dice 0x44d50-0x454b8; los callers llegan hasta
  0x45d1c) — próximo toque de Aurum.md.
- Patrón de wiring verificado en 2 call sites: mode = (s8)(u8)u[0xC9]
  (ldrsb @0x450da, ldrb+sxt @0x45c7e) y COLOR = u[0xCC] como 5º arg por
  stack (ldr r0,[r4+0xcc] → [sp] @0x450de-0x450e6). Coincide con la
  semántica portada en canvas_blit_tinted (u-BM5.48).
- CROSS-VALIDACIÓN texex B-M5.10/11: mi switch-1 independiente del quad
  0x6d288 (tabla case_uhi @0x6d36c, lr=0x6d36c) coincide EXACTO con
  texex.h: 0→0x6d758, 1/4/5→0x6d69e, 2→0x6d37c, 3→0x6d45a, 6/7→0x6d750,
  >7→0x6d76a; el aditivo transitorio 6/7 (glBlendFunc 0x302/1 + cae al
  caso 0) también coincide. Los slots del color son 0x79E68/6C/70/74 →
  m_fRed/Green/Blue/Alpha (0x1EC1B8/B4/B0/BC) — mi cadena drawUnitImg →
  GRP_SetColor(0x69228)/SetAlpha(0x69230) escribe esas mismas globals que
  consume el caso 0x6d69e y restaura el wrapper 0x6dd00 (glColor4f @
  0x6ddfe, lits -0x4C/-0x48/-0x44 + ptr -0x40). Cadena y port texex son
  consistentes por dos vías independientes.
- Estado de cola: M4 CERRADO (jt §9), M5 AGOTADO (tintes porteados hoy
  u-BM5.48; texenv EX ya B-M5.10/11 re-verificado; partículas 1:1).
  Siguiente: wiring de canvas_blit_tinted dentro de drawNormalSizeUnit del
  port (paperdoll.c es mío) cuando el retrazado de sus 14 call sites lo
  justifique unidad a unidad, o bloques [C05] / cross en vuelo.

## u-BM5.50 (reloj ~240min) — WIRING del tinte en drawNormalSizeUnit: paperdoll_draw_frame_tinted + CLI frametint + test 5/5; SUITE PASS=179
- paperdoll.c: draw_frame_core recibe tint (int[4] RGBA, NULL = camino
  normal); modos 4/5/6 + tint → canvas_blit_tinted en cada slot (los 14
  call sites del binario pasan mode=(s8)u[0xc9] y color=u[0xcc] —
  u-BM5.49); paperdoll_draw_frame/scaling sin cambios de firma (goldens
  frame/scaled intactos). API nueva paperdoll_draw_frame_tinted(p, st,
  dir, frame, cv, ox, oy, mode 4|5|6, tint[4]) — otros modos → -1.
- CLI `frametint <estado> <out.ppm> <mode> <tr> <tg> <tb> <ta> [dir]
  [charIdx]` en main.c. tests/frametint_test.py FRAMETINT PASS=5 FAIL=0:
  mode 4 rojo dibuja slots (pixeles no-fondo), mode 5 distinto de mode 4,
  mode 6 OK, mode 7 rechazado (contract -1), determinista.
- Verificación: SUITE PASS=179 FAIL=0; make all 0 warnings. El golden
  PIXEL del blit sigue en blittint_test (nivel raster, determinista); el
  paperdoll-level es smoke+wiring (el golden pixel completo requeriría
  replicar el zorder en Python, ya cubierto por frame/scaled_test para
  el camino normal).

## u-BM5.51 (reloj ~244min) — censo escritores de u[0xC9] (modo de tinte): 42 sitios; los modos 3/5/10 los fija drawUnit para efectos de estado
- Método: patrón bytes `adds rX,#0xC9` (C9 3Rd, validado contra 0x58e68/
  0x58eba de setUnitStatus) — los stores usan base+offset en registro bajo,
  NO strb imm12 (0 hits con F8 8x .. C9, verificado). 42 sitios.
- Escritores con literal directo (dynsym cuando aplica):
  - addNewUnit @0x46e70: u[0xc9]=9 (enemigos, coincide con doc jt).
  - resetCardEffect @0x476f4: u[0xc9]=0.
  - setEnemyUnitType @0x59712: u[0xc9]=0xff (-1).
  - drawUnit @0x5c83c (dynsym vía contract_unidades §PDC): DOS ramas de
    efecto de estado: (a) @0x5c8e2-0x5c8ee: si sub_5b804(u)!=0 →
    u[0xc9]=10 Y u[0xcc]=0x000000ff (tinte azul, str 32-bit); (b)
    @0x5c9f0-0x5c9fc: si (cond == 0xe) → u[0xc9]=5 Y u[0xcc]=0x87d2ee
    (tinte celeste, lit @0x5ca50). Read-back @0x5c8f4: cmp #9/bhi.
  - helper @0x5ca54 (función aparte, push en 0x5ca54): u[0xc9]=3 (alpha
    flash) — pequeño setter.
  - updateOurLeader @0x551a2: strb r3 (valor de registro).
  - setUnitStatus @0x58e68/0x58eba: modo vía TABLA (ldrb r1,[r3]
    indexado por status; el flash a modo 2/escala 10 ya documentado) y
    reset a 0.
  - 0x5bb4a/0x5bca6 (zona spawnmyunit): strb registro.
- LECTURA DEL TINTE (cerrar el círculo u-BM5.49): drawUnit configura
  u[0xc9]/u[0xcc] como parámetros de EFECTO DE ESTADO antes de llamar a
  drawNormalSizeUnit (que los pasa a drawUnitImg → canvas_blit_tinted en
  el port). Los efectos congelado/celeste (0x87d2ee) y azul (0xff) son
  los tintes del juego; modo 10 = tinte + color forzado 0xff.
- PENDIENTE nuevo (cola): identificar sub_5b804 (condición del modo 10) y
  la condición 0xe de la rama modo 5 — mapear cada efecto de estado a su
  tinte exacto.

## u-BM5.52 (reloj ~248min) — sub_5b804 identificado: predicado de TIPO de unidad (u[2] s16) del tinte azul modo 10; cadena drawUnit→drawNormalSizeUnit confirmada con bl
- sub_5b804 (0x5b804-0x5b844, 17 insn, leaf): t = (s16)u[2] (ldrsh
  [r0,#2] = tipo de unidad); retorna 1 si t ∈ {0x53-0x56, 0x58-0x68,
  0x104-0x10C, 0x10E-0x10F, 0x113-0x119}, 0 en otro caso. Es la condición
  del modo 10 en drawUnit: esos tipos de monstruo se dibujan con tinte
  azul (u[0xc9]=10, u[0xcc]=0x000000ff). Nombrado como
  unit_type_has_blue_tint (semántica de juego = hipótesis; los rangos son
  evidencia directa).
- Cadena de llamada verificada: drawUnit @0x5c83c → bl 0x44d50
  (drawNormalSizeUnit) @0x5c9d6 (dentro del loop de slots, 10 stack args)
  → drawUnitImg (14 call sites) → GRP_SetColor/draw EX → 0x6dd00 →
  0x6d288. Círculo completo cerrado a nivel binario.
- Condición del modo 5 (tinte celeste 0x87d2ee): comparación con 0xe
  @0x5c9ec sobre un byte de estado leído de tabla (@0x5c992 ldrb
  [r3,#1] + sxt + indexación ×5) — id de estado/efecto 14 → modo 5.
  Nombre semántico PENDIENTE (requiere trazado de la tabla).
- Nota de método: los stores a u[0xc9] usan `adds rX,#0xc9` + strb
  registro (patrón C9 3Rd); el scan de strb imm12 (80 F8 .. C9) da 0
  hits — doble verificación del patrón.

## u-BM5.53 (reloj ~252min) — helper modo 3 trazado completo (0x5ca54-0x5ca92): overlay alfa con color 0x64; 1 único caller en la fn 0x23b3c; censo drawUnit (14 callers)
- Helper 0x5ca54 (23 insn, leaf salvo drawUnit): u[0xc9]=3; u[0xcc]=0x64
  (str 32-bit, color GRP 0x000064); coords: x = (s16)u[0x92] -
  (s16)*[GOT slot 0x1c9ac→r3] con índices de slot 0x519e/0x51a0 (se leen
  dos s16 de la global), y = (s16)u[0x94] - (s16)*[mismo slot 0x51a0];
  bl drawUnit @0x5c83c(u, x, y, r3=-1); al volver u[0xc9]=0 (restore
  inline). Overlay tipo fantasma/alfa (modo 3 = SetAlpha + draw normal).
- Callers: 1 único bl @0x23d80, dentro de la función con prólogo @0x23b3c
  (misma fn que llama a drawUnit @0x23cc8 — dibuja la escena de juego).
- Censo BL a drawUnit 0x5c83c: 14 callers — 0x23cc8+0x5ca8a (escena),
  0x2fdde, 0x30f68, 0x40b96 (preview selectHero, coincide con
  contract_unidades PDC @+0x310), y 0x48254..0x487da (10 call sites
  agrupados = despachador de dibujado de unidades en HUD/UI).
- Encadenado completo de tinte hoy (evidencia extremo a extremo):
  estados → drawUnit (fija u[0xc9]/u[0xcc]) → drawNormalSizeUnit →
  drawUnitImg → GRP_SetColor → 0x6dd00 → 0x6d288 → glColor4f(m_f*) →
  glDrawArrays; port: canvas_blit_tinted + paperdoll_draw_frame_tinted.
- CORRECCIÓN DOC por u-BM5.53: contract_combate.md §13.3 (drawAlphaUnit
  0x5ca54) — la llamada confirmada es drawUnit(unit, x, y, -1), 4 args por
  registro (r3=-1 @0x5ca86-0x5ca88), no "2, -1" del pdc; resuelto el
  "confirmar al portear" de la doc. Mi trazado coincide con lo ya
  documentado en el resto (0xc9=3, 0xcc=0x64, scrollX/scrollY 0x519e/
  0x51a0, caller drawMap @0x23d80, restore 0) — cross-validación.

## u-BM5.54 (reloj ~240min) — censo u[0xCC] (color de tinte): 26 sitios; leído en 11 call sites de drawNormalSizeUnit, contrato de tinte cerrado por ambos lados
- Patrón `adds rX,#0xcc` (CC 3Rd, mismo método validado): 26 sitios.
- LECTURAS (ldr [rX]) en drawNormalSizeUnit: 11 sites (0x451a6 vía
  str? no — lecturas 0x457d4/0x45882/0x458e4/0x45a0c/0x45a9e/0x45b12/
  0x45bac/0x45c2c/0x45cc2: ldr r6/rX,[r3] = pasan u[0xcc] como 5º arg a
  drawUnitImg; más 0x45174? área). Coincide con los 14 call sites
  (algunos leen por otro camino/passthrough).
- LECTURAS en setUnitStatus @0x58e7e/0x58eb0 (ldr r5,[r4]/r2,[r3]) y en
  paths de mapa/UI (0x33578/0x38bcc/0x3cee8/0x409a2).
- ESCRITURAS (str [rX]): drawUnit ramas de efecto (modo 10 → 0x000000ff,
  modo 5 → 0x87d2ee — u-BM5.51), drawAlphaUnit @0x5ca62 (0x64), 
  updateOurLeader @0x55eee (str r2), 0x5cf6c (str r3, por identificar).
- CONTRATO DEL TINTE CERRADO: u[0xc9] (modo) + u[0xcc] (color RGB GRP)
  son el par efecto-de-estado → drawUnitImg; port 1:1 completo hoy
  (canvas_blit_tinted + paperdoll_draw_frame_tinted + frametint CLI).
- PENDIENTE menor: identificar la función de 0x5cf6c (escritor de color)
  y el nombre semántico de la tabla de estado 0xe (modo 5).

## u-BM5.55 (reloj ~248min) — escritor 0x5cf6c identificado: updateBossUnit @0x5cd68 (dynsym, 856 B) fija el tinte celeste directamente
- updateBossUnit (0x5cd68, 856 B): bl setUnitStatus @0x5cf50, bl
  sub_5becc(u,4) @0x5cf58, guarda r0 en *[GOT-0x214] @0x5cf62, luego
  u[0xc9]=5 (movs r2,#5 @0x5cf5e/strb @0x5cf68) y u[0xcc]=0x87d2ee
  (lit @0x5d078/str @0x5cf6e) — MISMO tinte celeste que la rama 0xe de
  drawUnit (u-BM5.51). El tinte celeste = efecto de boss/estado 14; dos
  escritores independientes convergen en el mismo color (evidencia
  doble). PENDIENTE menor cerrado.
- Sigue PENDIENTE solo el nombre semántico de la entrada 0xe de la tabla
  de estados (modo 5 en drawUnit) — probablemente el id del efecto de
  boss que updateBossUnit propaga; confirmable con el trazado de la
  tabla (no bloquea el port).

## u-BM5.49b (reloj ~252min) — CORRECCIÓN a u-BM5.49: los 14 callers se reparten 7+7 entre DOS funciones; rangos documentados eran correctos
- Error mío en u-BM5.49: asumí una sola función por el scan de prólogos
  (busqué solo hasta 0x44000 hacia atrás y 0x47000 adelante, sin barrer
  el hueco 0x450ec-0x45d1c). push {r4-r7,lr} en 0x454b8 = drawScalingUnit
  (ELF 0x454b8 ↔ G 0x554b8, delta 0x10000). Reparto real: 7 callers en
  drawNormalSizeUnit 0x44d50-0x454b6 (0x450ec, 0x451d2, 0x4523a, 0x452ae,
  0x4536a, 0x45430, 0x4549e — camino normal, el que porta el tinte) y 7
  en drawScalingUnit 0x454b8-0x45d4a (0x4582e, 0x45948, 0x459ce, 0x45a68,
  0x45b6c, 0x45c86, 0x45d1c — modos 1/2/9). Los rangos de Aurum.md §10.1
  eran correctos; NO se extienden.
- El wiring u-BM5.50 sigue correcto: el tinte vive en el camino normal
  (drawNormalSizeUnit → paperdoll_draw_frame_tinted); drawScalingUnit
  cubre 1/2/9 (paperdoll_draw_frame_scaling ya 1:1).
- Aurum.md §4.9 ACTUALIZADO (u-BM5.56): firma real con 5º arg por stack,
  corrección del flip (u[0xc9] es modo, el flip es GL_SetFlipType),
  tabla de modos 0-10 verificada, cadena de tinte completa.

## u-BM5.57 (reloj ~250min) — flujo de modos en drawUnit verificado: máscara 0x206, tipo 0x74, loop de items con stride ×5 (tinte celeste por ítem 0xe)
- @0x5c8f4-0x5c93a: ldrb u[0xc9]; cmp #9/bhi; test `(1 << (s8)mode) &
  0x206` (lit @0x5ca48) → bl 0x454b8 (drawScalingUnit) SOLO con modos
  1/2/9 — confirma el reparto 7+7 (u-BM5.49b) desde el lado del caller.
- Camino no-escalado (0x5c940): si (s16)u[2] == 0x74 y (s8)u[0x96] ∈
  {1,3} → sub_60dfe((s8)u[0x97], 4) y u[0xc9]=3 + u[0xcc]=0x000000ff
  (variante azul por tipo especial 0x74), luego loop r7 ∈ 0..4 (×5
  iteraciones, bl 0x44d50 dentro con 10 args de stack — los 5 slots del
  unit dibujados con tinte).
- Condición del modo 5: dentro del loop sobre una tabla de entradas de 5
  bytes (base = ptr de slot 0x1cb06 vía GOT; índice = tabla[2*(s8)]?
  ldrsb por r7), se compara entry+1 == 0xe → u[0xc9]=5 + u[0xcc]=0x87d2ee
  (0x5c9f0-0x5c9fc). Estructura verificada; nombre semántico del ítem/
  habilidad 0xe = hipótesis (tabla de equipo/abilities).
- updateBossUnit (u-BM5.55) fija el mismo par (5, 0x87d2ee) sin pasar por
  esta rama — dos fuentes, un efecto.

## u-BM5.58 (reloj ~242min) — CORRECCIÓN de alcance u-BM5.57: la fuente del 0xe NO queda resuelta; tabla de slot 0x79490 (→0x7d8c0) no casa con mi lectura de índice
- Volcado de la tabla apuntada por el slot 0x79490 → 0x7d8c0: entradas de
  2 bytes con valores 0x00/0x01/0xff (flags), SIN entradas 0xe en índices
  bajos — mi interpretación del índice (2*resultado_de_sub_60dfe + 1) no
  casa, o el byte comparado con 0xe @0x5c9ec viene de otro camino (la
  entrada a 0x5c9ec no es la caída del loop que tracé). La condición del
  modo 5 desde drawUnit queda FUENTE NO RESUELTA (queda solo como
  hipótesis de tabla de items); la vía updateBossUnit (u-BM5.55) sí es
  evidencia directa del tinte celeste.
- Lección (repite): al trazar DTU, confirmar el predecesor exacto de cada
  cmp antes de nombrar la fuente del registro.

## u-BM5.59 (reloj ~244min) — [C05] verificación de los 7 call sites de drawNormalSizeUnit: 6/6 leen modo+color en ventana, 0x4523a lo trae por puntero hoisted
- Ventana de 80 bytes antes de cada bl a 0x60730, patrones movs/adds
  #0xc9 y #0xcc: 6 de 7 sites leen AMBOS campos directamente (0x450ec,
  0x451d2, 0x452ae, 0x4536a, 0x45430, 0x4549e). 0x4523a no tiene el
  patrón inline: su 5º arg viene de ldr r0,[r0] con r0=[sp,#0x68]
  (0x45232-0x45236) — puntero a u[0xcc] computado antes del loop de
  slots (hoisted); la premisa de wiring (modo y color desde estado del
  unit) se mantiene en los 7 sites.
- El wiring del port (paperdoll_draw_frame_tinted) queda respaldado
  sitio a sitio. Cola [C05] de mi carril: agotada.

## u-BM5.60 (reloj ~246min) — sub_5becc identificada: lookup de parámetro por TIPO DE BOSS (hipótesis getBossParam); cierre del censo u[0xc9]/u[0xcc] (sitios de escena clasificados)
- sub_5becc trazada (0x5becc-0x5bf3a aprox): firma (unit r0, campo r1) →
  int. Gate: (s16)u[2] (tipo) - 0x6F ≤ 5 → tipos de boss 0x6F..0x74
  (0x74 = el tipo especial con rama propia en drawUnit, u-BM5.57). Fuera
  del rango → return -1. Dentro: switch case_uqi (r0 = tipo-0x6F) que
  selecciona UNA de 6 tablas vía literals GOT (slots -0x230..-0x21C
  relativos, 6 punteros distintos), y lee de la tabla elegida indexado por
  r1: resultado = (s8)tab[algo] + r1, luego (s8)[...]. updateBossUnit
  (0x5cf56) la llama con r1=4 → 4 = selector de campo/sub-índice del
  parámetro del boss. Nombre semántico getBossParam = HIPÓTESIS (la
  estructura y el gate están verificados insn a insn; el significado del
  valor devuelto queda PENDIENTE de contexto de uso en updateBossUnit).
- Confirmación estructural: tipos de boss = rango contiguo 0x6F-0x74,
  consistente con el caso 0x74 de drawUnit (modo 3 + color 0xff,
  u-BM5.57) y con setEnemyUnitType fijando 0xff (u-BM5.52).
- CIERRE DEL CENSO u[0xc9]/u[0xcc] — sitios de escena sin clasificar
  (ventanas dis2 ±14B): EXCLUIDOS por desalineación (artefactos, no
  accesos): 0x3184, 0x330dc. LECTURAS de u[0xcc] (color): 0x33578,
  0x38bcc, 0x3cee8, y 0x409a2 (con `subs r1,#0x73` inmediatamente antes —
  check de tipo 0x73 en zona selectHero 0x4xxxx: lectura de color
  condicionada a tipo). LECTURA de u[0xc9] (modo, ldrsb con signo):
  0x54778 (zona helper de drawUnit 0x54xxx). ESCRITURAS de u[0xcc] en
  escena: 0x21e58, 0x22580, y 0x26092 con `movs r2,#0xA; str r2,[r3]`
  → u[0xcc]=10 (color 10 en escena 0x26xxx; semántica de color pequeño =
  PENDIENTE, posible índice de paleta). Con esto los 42 sitios de u[0xc9]
  y 26 de u[0xcc] quedan todos clasificados: escritores confirmados
  (addNewUnit ×9, drawUnit ramas, updateBossUnit, sub_5b804, setEnemyUnitType,
  escenas 0x21e58/0x22580/0x26092), lectores (drawNormalSizeUnit ×11,
  drawScalingUnit, 0x54778, 0x33578/0x38bcc/0x3cee8/0x409a2), excluidos
  (2 artefactos).
- MODO CIERRE: reloj 246/300. Carril agotado (M4 ✓, M5 ✓, tinte portado y
  wired ✓, censos completos ✓, [C05] agotado ✓). Pendiente de jornada:
  cross de unidades de ALFA si aparecen en buzón; PARADA a los 300.

## u-BM5.61 (reloj ~248min) — DISPUTA A-V27 RESUELTA por relocations: stores de 0x1b2b8/0x1b2c4 y 0x6e20c/0x6e212 van a 0x1EC188/0x1EC184 (W>>1, H>>1); base GOT 0x79EB4 demostrada 4ª vez por rejilla de slots
- Método: tabla .rel.dyn (addr 0x18ffc, size 0x1a08, R_ARM_RELATIVE type 23,
  addend implícito = palabra en el slot, seg2 offset = vaddr-0x1000).
  Rejilla de slots 0x791ec..0x79240 TODOS 4-alineados: 0x791f4→0x1ec1a0,
  0x791f8→0x1ec190, 0x791fc→0x1ec19c, 0x79200→0x1ec18c, 0x79204→0x1ec198,
  0x79208→0x1ec194, 0x7920c→0x1ec180, 0x79210→0x1ec188, 0x79214→0x1ec184.
- r5 en initScreenSize: ldr r5,[pc,#0xd0] @0x1b1f6 (lit 0x1b2c8 = 0x5ecb2);
  add r5,pc @0x1b1fe → PC = insn+4 = 0x1b202 (SIN alinear; verificado
  halfword a halfword: 0x4d34/0x4b34/0xb087/0x9101/0x447d/0x58eb) →
  r5 = 0x79EB4. Solo con 0x79EB4 el primer acceso ldr r3,[r5,-0xCC0]
  @0x1b200 cae en slot 0x791f4 (alineado, con relocation); con PC alineado
  a 4 daría 0x79EB2 y slots desalineados 0x791f2/0x7920e — imposibles.
- Stores disputados: @0x1b2b8 lit 0xfffff35c (−0xCA4) → slot 0x79210 →
  0x1EC188; @0x1b2c4 lit 0xfffff360 (−0xCA0) → slot 0x79214 → 0x1EC184.
  GL_SetCurrentBuffer: @0x6e20c lit 0xfffff35c → 0x1EC188, @0x6e212 lit
  0xfffff360 → 0x1EC184 (mismos literales, mismos slots). Las cadenas
  asrs #1 @0x1b2b6/0x1b2c2 y @0x6e204/0x6e20a confirman >>1.
- Pareja citada por ALFA en A-V27 (slots 0x791FC y 0x79210 para los dos
  stores de 0x1b2xx) es geométricamente imposible: los literales difieren
  en 4 → los slots difieren en 4 exacto (con cualquier base). 0x791FC
  (→0x1EC19C) es un slot REAL pero se accede en 0x1b20c con lit
  0xfffff348, no por el store @0x1b2b8. Base 0x79EA0 refutada: ningún
  offset de los literales de estos stores la hace caer en la rejilla.
- Conclusión: 0x1EC188 = g_nHalfScreenWidth (W>>1), 0x1EC184 =
  g_nHalfScreenHeight (H>>1) queda DEMOSTRADO por relocations + insn;
  nombres semánticos siguen siendo hipótesis razonables pero la pareja
  de slots es cerrada. Los 4 escritores de la pareja: str@0x1b2b8
  (initScreenSize), str@0x1b2c4 (initScreenSize), str@0x6e20c y
  str@0x6e212 (GL_SetCurrentBuffer). NO hay más escritores de 0x1EC184
  detectados en esta ventana; re-censo completo de escritores queda como
  barrido pendiente si ALFA lo necesita.

## u-BM5.62 (reloj ~251min) — RE-CENSO COMPLETO de accesos a 0x1EC188/0x1EC184 (lo pedido en A-V27): 83 sitios de lit 0xfffff35c y 78 de lit 0xfffff360 en .text
- Barrido de palabras del LOAD ejecutable (off=0x0, vaddr=0x0, filesz
  0x77a9c, flags R+X) alineado a 4: lit 0xfffff35c (→ slot 0x79210 →
  0x1EC188, W>>1) aparece 83 veces (pools 0x1b2e8, 0x1d290, 0x22afc,
  0x24358, 0x25e7c, ..., 0x684e4, 0x6881c, 0x6e264); lit 0xfffff360
  (→ slot 0x79214 → 0x1EC184, H>>1) 78 veces (0x1b2ec, 0x1d294, ...,
  0x6e268). Lista completa de direcciones de literal en el commit
  anterior y en el output de la unidad.
- Lectura: cada literal sirve a 1+ ldr/str de su función contenedora —
  el par de globales half-screen se usa de forma transversal (escenas
  0x2xxxx-0x3xxxx, HUD 0x4xxxx, GL 0x6xxxx). Los ÚNICOS ESCRITORES en
  .text siguen siendo los 4 ya identificados (str@0x1b2b8, str@0x1b2c4
  en initScreenSize; str@0x6e20c, str@0x6e212 en GL_SetCurrentBuffer):
  el resto de sitios son lecturas (patrón ldr rX,[r5,lit] sin str
  posterior al slot) — verificado por muestreo en 0x32214/0x322c0
  (drawItemSelectPopup) y 0x40a9c (selectHero).
- Nota metodológica: barrer por palabra del literal es exacto para
  encontrar SITIOS de acceso, no distingue lectura/escritura sin mirar
  la insn que usa el registro cargado — eso se hace por sitio. Coherente
  con el pitfall A-V30 (mi barrido usa palabras crudas alineadas, no
  decodificador BL).

## u-BM5.63 (reloj ~14min, 16-dic sesión vespertina) — B2 VEREDICTO: (a) fuente del 0xe = unit[0x96] (estado), no tabla; (b) sub_5becc = getBossDataValue, contrato CONFIRMADO insn-a-insn
- MUESTREO B1 (previo a B2): B-F2.1..B-F2.5 (rev.111-115 + re-verificación
  rev.130-134, commits 47c3f04..b5a1d70) ya cerraban los 5 módulos del carril
  [C05] (questbookui/questionpopup/sceneinput/touchevent/uibox). Confirmación
  por muestreo contra ELF: lit 0x00ffffe3 @0x39318 (u81), colores
  0x002b2b2b/0x00c6c6c6 @0x61ae4/8 y bl 0x69468 @0x61ade (u80), halves
  @0x34214/50/76 = 0x9000/0x9600/0x9600 (str de 5º arg FillBox=0) y
  @0x34526/4c = 0x9301 (str dots) en questbookui — TODO conforme. B1 queda
  CERRADA (sin tercera pasada; el COORD la pidió por estado de partida que
  antedataba el cierre de 03:41 UTC).
- (a) FUENTE DEL 0xE — RESUELTA. Re-trazado propio del bloque 0x5c940-0x5ca50
  de drawUnit: el cmp r3,#0xe @0x5c9ec compara r3 = (s8)u[0x96] (leído
  @0x5c94c, sign-ext 0x5c94e-50) — es la CONTINUACIÓN de la cadena de
  estados de la rama tipo 0x74 (cmp (s16)u[2],0x74 @0x5c944; estados
  1/3 → beq/bne 0x5c94a-58 al sub-camino del loop; el resto cae a 0x5c9ec).
  La hipótesis de u-BM5.57 ("entry+1 == 0xe en loop de tabla") era una mala
  atribución del predecesor: el loop de la tabla vive en 0x5c978-0x5c9e2
  (otro camino) y su tabla (slot GOT 0x79490 → 0x7d8c0, pool @0x5D06c,
  verificado) es de offsets de slots del sub-camino 1/3, no de la rama 0xe.
- Cadena completa del tinte celeste modo 5 (dos escritores convergentes):
  updateBossUnit caso 0xd → setUnitStatus(u,0xe) @0x5cf4c-50 (bl 0x58df0,
  r1=0xe @0x5cf4e) → getBossDataValue(u,4) @0x5cf58 → str r0,[*(GOT 0x79CA0)]
  = timer universal 0x11c470 @0x5cf62 (pool @0x5D068 → slot 0x79CA0 →
  0x11C470, verificado) → u[0xc9]=5 @0x5cf68 + u[0xcc]=0x87d2ee @0x5cf6e
  (lit @0x5ca50 = 0x0087d2ee). drawUnit re-aplica el MISMO par cada frame
  SOLO para unidades de tipo 0x74 con u[0x96]==0xe (0x5c9ec-0x5c9fc). El
  estado 0xe = estado post-skill del boss (entra desde 0xd, contract_boss §7);
  la semántica de Aurum.md §4.9 ("modo 5 = estado 0xe") queda CONFIRMADA.
- (b) sub_5becc — CONTRATO CONFIRMADO (coincide byte a byte con contract_boss
  §3, que ya lo nombra getBossDataValue; mi trazado independiente lo cierra):
  sub_5becc(u, idx) = (s8)bossDataTable[u[2]-0x6f][fase*19 + idx], con
  -1 si idx<0 (@0x5bed2-4) o (u[2]-0x6f) unsigned >5 (@0x5beda-de);
  fase = (s8)*(0x1109CC) (r4 = *(GOT 0x79C80), slot imagen 0x1109cc verificado).
  Despacho por tipo: veneer __gnu_thumb1_case_uqi @0x6e990 (bl @0x5bee6, lee
  byte de tabla inline @0x5beea = [3,5,7,9,13,11] y suma 2*byte a lr) →
  0x5bef0/4/8/fc/00/04 → pool 0x5BF24..0x5BF38 (0xfffffdd0..0xfffffde4) →
  slots GOT 0x79C84..0x79C98 (todos R_ARM_RELATIVE, imagen = vaddr) →
  tablas: 0x6f→0xD9075, 0x70→0xD90E7, 0x71→0xD9120, 0x72→0xD90AE,
  0x73→0xD903C, 0x74→0xD9003. Contenido volcado y conforme con §3 (fila
  ejemplo boss 0x74 fase0 [10,0,1,30,50,0,0,43,2,2,41,0,0,41,0,0,43,2,2]
  en 0xD9003 exacta; skill 0x78=120 @campo 16 de 0xD903C fases 1-2, el que
  §7 excluye de repetición).
- CORRECCIÓN de convención propia en vuelo: la palabra de imagen de un slot
  R_ARM_RELATIVE ES la vaddr (rejilla u-BM5.61: slot 0x791f4 imagen
  0x1ec1a0 = destino). En esta unidad di por buena primero la variante
  "+0x1000" (que hubiese hecho el global de fase 0x1119CC y tablas 0xDA0xx);
  descartada contra la rejilla verificada y contra contract_boss (0x1109CC
  y 0x11C470 correctos).
- Sin cambios de código (unidad de veredicto; el port ya hace 1:1 ambos
  caminos, u-BM5.55). HIPÓTESIS ABIERTAS DEL PROMPT: CERRADAS LAS DOS.

## u-BM5.64 (reloj ~58min) — B3: golden espejo de runEventOneLine @0x375b8 (EVENTOS 35->36 con golden; quedan 3)
- Unidad B3 (banda 2 boss/eventos): BOSS ya 11/11 en la matriz; el hueco del
  carril eran las 4 portadas "1:1 sin golden" de EVENTOS (drawDialog,
  drawGameUIDialogueBox, loadCutSceneImage, runEventOneLine). Cerrada la
  cuarta (lógica pura, la más barata de verificar); las otras tres son
  render/carga con dependencia visual — siguientes de la cola.
- Re-trazado insn a insn de runEventOneLine (0x275b8..0x276b0, 248 B):
  reset match_count @ev+0x5374 (pool 0x5374 @0x276B4); loop i<count
  @ev+0x5368; por record: rec.trig[k] = (s16)*(records+256*i+2k) (k=0..5,
  records = *(GOT 0x79494)) contra ring[slot][k] = (s16)*(ev+0x5476+
  12*slot+2k) (pools 0x5470+2k con lectura +6; ring base ev+0x5476 stride
  0xC conforme contract_events §1); 6/6 iguales -> bl checkEvent(ev,i,1)
  @0x2765e; match -> matches[match_count++] = (u16)i (strh @0x27672, base
  ev+0x5378 = pool 0x29BC*2); runResult(ev, matches[j], 0) @0x27698 por j
  (header del loop suma r5+=2 ANTES del cuerpo — resuelve el off-by-2
  aparente del pool 0x5376); retorno 0/1 (count>0) por asrs/subs/lsrs
  @0x276aa-ae. CONFORME 1:1 con event_run_one_line (port/src/event.c:91).
- Golden nuevo: tests/runeol_golden.c (driver stdin, dobles: unitpool_c_pto)
  + tests/runeol_test.py (espejo Python del asm + 11 escenarios, 37 checks):
  match/no-match, orden de records, trig s16 negativos, reset de
  match_count entre runs, on_flag set/add/sub y d fuera 0..2 no-op,
  limit=0, determinismo, y la divergencia documentada del retorno con 2
  matches (port ret=count=2 vs asm ret=1; runEvent @0x376e0 solo compara
  != 0 — comportamiento observable idéntico).
- Suite completa 180/180 (179 + runeol), make all 0 warnings. Matriz
  actualizada: EVENTOS 39|36|3 (row runEventOneLine -> 1:1+golden).

## u-BM5.65 (reloj ~68min) — Golden PNG_Write_CRC @0x6bf3c; setEmoticionType degradado a DOCUMENTADO
- setEmoticionType @0x5aeac: trazado — setter trivial de 3 insn (strb r1,
  [r0,#0xc8]); ya cubierto por questemoti_golden. No aporta golden propio;
  fila 0x6aeac queda 1:1 (DOCUMENTADO en esta entrada).
- PNG_Write_CRC @0x6bf3c (0x7bf3c) RE-TRAZADA y CONVERTIDA A GOLDEN:
  - 0x6bf3c wrapper: clen = BE32(png+pos) (helper 0x6bea8) ->
    crc = crc32(png+pos+4, clen+4) (helper 0x6bf0c) ->
    BE32(crc) escrito en png+pos+8+clen (helper 0x6be94, ret pos+8+clen+4).
  - 0x6bf0c crc32: bucle zlib canonico (init r4=-1; r6=(byte^r4)&0xff;
    r4=(r4>>8)^tabla[r6]; ret ~r4). Tabla 256 u32 en .bss: literal pool
    0x6bf38 = 0xdf2e + pc(0x6bf22) = slot GOT 0x79e50 -> contenido 0x1e9d00
    (.bss, ceros en imagen).
  - Tabla construida en runtime: make_crc_table @0x6be3c (poly 0xedb88320,
    semilla r6=1, 8 shifts/entrada, stm r3!) con memset 0x400 previo
    (wrapper @0x6be7a: blx memset 0x1ad10 + bl 0x6be3c). Literal 0xedb88320
    verificado en .text @0x6be74. = CRC32 zlib estandar (check "123456789"
    -> 0xCBF43926).
- CONFORME 1:1 con port/src/atlas.c (png_crc32 + sello BE32 en
  load_png_with_variant, lineas 17-24 y 63-67).
- Golden nuevo: tests/pngcrc_golden.c (driver stdin; reusa png_crc32/be32
  del port via include de atlas.c; comandos crc/wrap) + tests/pngcrc_test.py
  (espejo insn a insn: make_crc_table + bucle 0x6bf0c; 76 checks OK):
  check canonico, buffer vacio, chunk IHDR real, fuzz 30 buffers vs
  zlib.crc32, sello de IHDR+PLTE en mini-PNG, chunk de longitud 0, y
  no-escritura fuera del CRC.
- Suite completa 181/181 (180 + pngcrc), make -C port all 0 warnings.
  Matriz actualizada: CARGA/GESTION IMAGENES 4|4|0 (fila 0x7bf3c ->
  1:1+golden, pngcrc_golden.c/pngcrc_test.py).
- B6 (post u-BM5.65): auditoria de coherencia matriz vs resumen (script
  ad-hoc). Corregido: resumen FORMATOS/MIDDLEWARE 7|4|3 -> 7|5|2 (PNG_Write_CRC
  ahora con golden; quedan sin golden FILE_GetResourceData y
  MC_grpGetImageProperty). CARGA/GESTION IMAGENES se mantuvo 4|3|1 (la fila
  0x7bf3c pertenece a FORMATOS, no a CARGA — correccion de mi primera edicion).
  Resto de secciones verificadas coherentes (COMBATE/SKILLS 70|70|0 confirmado
  con conteo directo).
- Barrido adicional '1:1 sin golden' de mi carril: sin candidatos goldenable
  (setDropItemForEquip=hook sin implementacion en port; caseD_4=epilogo
  compartido 14B; checkDefenseMode 0x53bb4=veneer bx lr; checkNewFreePowerDungeon
  sin port; drawImageNumber PENDIENTE real en port; resto = rayapp.c del COORD).
  PREGUNTA al COORD enviada (ref: rayapp.c) para drawDialog/drawGameUIDialogueBox/
  loadCutSceneImage. Oraculo ASAN+UBSan adicional sobre pngcrc_golden: limpio.
- B5 (post u-BM5.65): cross de u298/u423 de ALFA (save_save_option @0x49914).
  Trazado independiente: orden intercalado y 18 B CONFIRMADOS campo a campo
  (int 0x11c408 @slot 0x799d0; bool 0x11c418 @0x799d4; bytes ldrsb
  0x106749/0x106746/0x10e99a @0x79330/8/40; bools 0x10673e/d/c @0x79344/8/4c;
  byte 0x106730 @0x79350; bool 0x10673b @0x799d8; bool 0x10673a @0x79354;
  bool del getter bl 0x1d33c @0x499a6-aa; bool 0x11bbac @0x793c8; bool
  0x106739 @0x79358; byte 0x106731 @0x799dc; FILE_SaveNSData r2=pos=18).
  NIT detectado: el getter @0x1d33c lee *(u8*)*(slot 0x7923c) (literal
  0x5befa + pc 0x1d342), NO slot 0x7923a como citan contract_save.md:753/763
  y save.h:87/353: slot 0x7923c es R_ARM_RELATIVE -> global 0x1066ae
  (setter gemelo @0x1d350: slot 0x79240 -> 0x1066ac; 0x7923a no es slot
  valido). Reportado a ALFA por buzón (no toco sus archivos).
- B6 bis: justificacion de las 2 filas '1:1 sin golden' de FORMATOS:
  FILE_GetResourceData @0x6c20c = veneer push/bl 0x1bf04(PLT)/pop (puente
  JNI/Android); MC_grpGetImageProperty @0x6bff2 = dispatcher 6 insn
  (r1==0 -> bl 0x6cc9a width, r1==1 -> bl 0x6cc9e height, si no r0=0,
  middleware GRP). Ambos no goldenable sin dobles del middleware JNI;
  filas 1:1 correctas. Barrido ASAN masivo de drivers descartado (cada
  driver tiene deps propias de su *_test.py; ya cubiertos pngcrc y runeol).

## u-BM5.66 (reloj ~59min) — PORT + golden de drawImageNumber @0x6084c (kill.c)
- Trazado completo (0x6084c..0x6098b, 320 B) + helpers:
  - contador de digitos 0x6bc90: r5 = (num|(num-1))>>31 = 1 si num<=0;
    do-while r3 = r4+r5; r4++; si num>0 num/=10 (__divsi3 0x6e9b8); ret r3.
  - estilos jt uqi @0x60888 (helper 0x6e990: salto = tabla + 2*byte; bytes
    05 29 29 0b 29 11 17 1d 23): estilo 0 -> tabla *(GOT 0x792bc)=0x11c7b4
    campo 0x3c, w 8 h 9; 3 -> *(GOT 0x792d4)=0x11c670 campo 4, w14 h17;
    5 -> campo 0x30 w4 h7; 6 -> campo 8 w21 h20; 7 -> 0x2c w5 h7;
    8 -> 0x28 w6 h7; 1/2/4 y >8 -> default 0x608da (w=h=0, handle 0).
  - matematica: spc = spacing + spacing*scale/10; dwe = w + w*scale/10
    (__divsi3, truncado C); total = count*(dwe+spc) - spc; GRP_SetAlign
    @0x6ccaa (modo a3) y x += total (0x6091a).
  - loop por digito (unidades primero, idivmod con signo 0x6ea94):
    GRP_SetAlpha(alpha) @0x69230->0x6cda0, GRP_SetScale(scale) @0x69240,
    acc += dwe + (i==0?0:spc), GRP_DrawSubImageEX @0x69668 con
    (x-acc, y, w, h, handle, digit*w, 0, 0, a4, a5). Wrapper 0x69668 con
    handle 0: GRP_SetScale(0) + GRP_SetAlpha(0xff) y no dibuja
    (0x69672..84). GL_DrawSubImageEX @0x6dd00: dw=(int)(w*factor),
    factor = n*0.1f+1.0f; a4=iw / a5=ih (ih leida con ldrb -> &0xff).
- PORT: kill_draw_image_number (kill.c) + kill.h (include raster.h + doc).
  Adaptaciones documentadas: (1) handles -> imagenes resueltas (tbl_a/tbl_b
  como arrays de const unsigned char*); (2) scale/alpha como parametros
  (en el asm se leen de los globals GRP_GetScale 0x6926c / GRP_GetAlpha
  0x69238; grp.c no expone getters y es compartido — sin tocarlo).
  Dependencia nueva kill.c -> grp.c/raster.c: compile lines de
  kill_test.py y reward_test.py actualizadas (grp.c + raster.c).
- Golden: tests/killnum_golden.c (driver stdin, canvas 220x90, 6 atlas
  sinteticos de paso 210) + tests/killnum_test.py (espejo insn a insn,
  16 escenarios OK, pixel a pixel): estilos 0/3/5/6/7/8 y default sin
  dibujo, num 0/7/12/123/456/999/1234/1000000, num negativo (digit = -4,
  sx = -32, idivmod con signo), spacing 2/3/5, scale 0/1/2/3, alpha
  128/200/255, aligns 0/1/2/8, clips de origen y bordes, determinismo.
  ASAN+UBSan limpio. 790 pixeles en el dump de control (no vacio).
- Suite completa 182/182 (181 + killnum), make -C port all 0 warnings.
  Matriz: HUD/UI COMUN 38|38|0 (fila 0x7084c -> 1:1+golden, port files
  kill.c+kill.h). kill.h: drawKill ya no lista drawImageNumber como
  PENDIENTE real (queda el hook draw_img para GRP_DrawImage).

## B5 cross loadOption @0x4f0d4 (save.c de ALFA, u423) — READ-ONLY, 18/18 CONFIRMADOS
- Trazado ASM completo 0x4f0d4..0x4f1ba (GOT base r4 = 0x79eb4; slots
  resueltos con imagen .got y convencion R_ARM_RELATIVE):
  - 0x4f0e2 FILE_CheckFile 0x6c00e(nombre *(GOT 0x799e0)=0x7cd69, r1=1):
    r6 = ret; si != 0 -> b 0x4f1b6 -> bl saveOption 0x49914 y return
    (CheckFile retorna 0 <=> existe; port: hook file_exist invierte).
  - 0x4f0ea-0x4f108: malloc(0x64) 0x1acb0 + memset 0; buf -> slot 0x7945c
    (img 0x1109c4); r6 = 0 -> slot 0x79460 (img 0x1109c8, pos = 0).
  - 0x4f10a FILE_ReadNSData 0x6c220(nombre, buf).
  - Campos (15 lecturas = 1 int + 5 byte + 9 boolean = 18 B, espejo del
    write de saveOption): int 0x49a94 -> 0x799d0 = 0x11c408;
    bool 0x49c38 -> 0x799d4 = 0x11c418; bl 0x58948 sound_setting (sin
    lectura); byte 0x49a2c -> 0x79330 = 0x106749; byte -> 0x79338 =
    0x106746 y si v > 0 (cmp r0,#0; ble 0x4f142) bl helper 0x4f0a0
    (switch jt 0x6e990, indice v-1 en [0,4], strh {10,25,40,55,70} a
    *(GOT) — análogo set_game_speed); byte -> 0x79340 = 0x10e99a;
    bool -> 0x79344 = 0x10673e; bool -> 0x79348 = 0x10673d; bool ->
    0x7934c = 0x10673c; byte -> 0x79350 = 0x106730; bool -> 0x799d8 =
    0x10673b; bool -> 0x79354 = 0x10673a; bool -> setter 0x1d32c
    (regist experience, strb a *(GOT), llamada INCONDICIONAL en ASM);
    bool -> 0x793c8 = 0x11bbac; bool -> 0x79358 = 0x106739; byte ->
    0x799dc = 0x106731. free(buf) 0x6bfc4 @0x4f1b0.
- Veredicto campo a campo contra save_load_option (origin/agent/alfa
  port/src/save.c:113-148): 18/18 B, orden, tipos y slots IDENTICOS.
  0 divergencias. Lectores del port espejan 1:1:
  - save_read_data_byte = ldrb + sxtb (lsls/asrs #0x18 @0x49a42-44) ✓.
  - save_read_data_boolean = (v == 1): el truco del ASM ldrsb + subs #1 +
    rsbs/adcs @0x49c4c-52 se reduce a C = (v == 1) — exactamente el port ✓.
- Nota (convencion, no defecto): ASM llama 0x58948 y 0x1d32c
  incondicionalmente; el port los cubre con if(hook) — null-safe,
  identico con hooks cableados, mismo patron ya validado en saveOption.
- Correccion de nota interna mia: 0x49a2c = readDataBYTE y 0x49c38 =
  readDataBOOLEAN (tenia las etiquetas intercambiadas en mi trazado
  parcial; las anotaciones de ALFA en save.c eran correctas).

## u-BM5.67 (reloj ~137min) — PORT + golden de checkNewFreePowerDungeon @0x49f5c
- Trazado completo 0x49f5c..0x49fb0 (capstone + pdc sym.checkNewFreePowerDungeon;
  caller updateGamePlaying +0x2c6): bl getCurrentTime 0x47d28 @0x49f5e;
  ldm {r4,r5,r6} de *(GOT) = obj.currentTime 0x10fff0 @0x49f68; bl
  loadJoypadFromFile 0x49e30 @0x49f6a (u117 de ALFA; r4/r5/r6
  callee-saved sobreviven); r3 = *(GOT) = obj.m_stFreeTicket 0x11bbb0.
  Si flag (+0xc) > 0 -> return 0. Comparacion lexicografica firma campo
  a campo (bgt/ble): ft[0] != t0 -> t0 > ft[0] ? update : ret 0;
  ft[1] != t1 -> t1 > ft[1] ? update : ret 0; ft[2] != t2 -> t2 > ft[2]
  ? update : ret 0; los 3 iguales -> ret 0 sin update. Update @0x49fa0:
  ft[0..2] = t0..t2, ft[3] = 1, bl saveJoypad2File 0x49d3c, ret 1.
- PORT: zone_check_new_free_power_dungeon(ZoneFreeTicketEnv*) en zone.c
  + zone.h (env con current_time/free_ticket como punteros driver-owned
  y hooks get_current_time/load_joypad_from_file/save_joypad_2_file,
  patron zone.h: NULL = no-op; log 't'/'l'/'s' en orden de llamada).
  Los hooks u117 quedan listos para cablearse a save_load_joypad_from_file /
  save_save_joypad_2_file de ALFA cuando COORD lo ordene (hoy quedan
  como hooks NULL-safe, como el resto de zone.h).
- Golden: tests/zonefree_golden.c (argv t0..t2 ft0..ft3 mode nullhooks)
  + tests/zonefree_test.py (28 checks): flag > 0 (1/2/INT_MAX), las 7
  ramas lexicograficas, los 3 iguales sin update, comparacion firmada
  con negativos en los 4 campos, load que trae otro ticket (la
  comparacion usa el CARGADO, verifico ft final en ambos sentidos),
  load con flag = 1, hooks NULL (sin log, sin save, update interno
  igual), determinismo 2 corridas, ASAN+UBSan limpio en 6 barajas.
  Compila con zone.c + unitstatus.c + rng.c. 0 warnings (assert en el
  propio test).
- Suite completa 183/183 (182 + zonefree), make -C port all 0 warnings.
  Matriz: DUNGEONS ESPECIALES fila 0x49f5c -> 1:1+golden
  (zonefree_golden.c, zonefree_test.py), port files zone.c+zone.h.

## u-BM5.68 (reloj ~147min) — PORT + golden drawGameUIDialogueBox @0x618ac (B3 via alternativa)
- B3 se desbloquea por la via alternativa propuesta a COORD (driver con
  dobles, SIN tocar rayapp.c): la implementacion 1:1 vive en port/src/
  raydlg.c + raydlg.h (nuevo), pendiente de moverse a rayapp.c cuando
  COORD autorice.
- Trazado completo 0x618ac..0x61956 (capstone; ojo convencion matriz:
  ELF 0x618ac = Ghidra 0x718ac): args (r0=x, r1=y, r2=w, r3=h, a5,
  a6, a7). bl GRP_SetAlign 0x6ccaa @0x618c8 con (&x,&y,w,h,a5) — el
  5o arg sale por [sp] (escrito @0x618ba); REAL via grp_set_align.
  struct st_box = *(GOT 0x79d30) = 0x11c8b4: byte +0x20 = 0, +0x24 =
  0xff; si a6 == 0xe: +8=0x14, +0xc=0x30, +0=0, +4=0, +0x10=7,
  +0x14=0x18, +0x18=6, +0x28=0x2d2e59 (fn ptr Thumb crudo), +0x1c=
  0x10, +0x24=0xcc (pisa 0xff). Offset por a7: 1 -> (0x1e*w)/0x64+
  0x2a; 2 -> (0x46*w)/0x64-0x2a (__divsi3 0x6e9b8 firmado); otro ->
  0; mode = 0x17 si a7 in {1,2} si no 0. bl inner 0x6131c @0x61950
  con (x, y, w, h, *(0x11c7bc) = st_aux[2], st_box, x+off-(mode>>1),
  mode).
- NOTA tecnica: el idiom 'add rX, pc' 16-bit del binario usa PC crudo
  (insn+4 SIN alinear): slot 0x79d30 (no 0x79d2e) verificado con
  imagen R_ARM_RELATIVE = 0x11c8b4; idem 0x792bc para st_aux.
- Golden: tests/raydlgbox_golden.c + raydlgbox_test.py (79 checks):
  a7 in {0,1,2,3,INT_MAX,-1} x a6 in {0xe,0,0xd,0xf,INT_MAX}, los 12
  aligns (0..9, -1, INT_MAX), w negativos/multiplos de 100 (division
  firmada), x/y negativos, aux8 viaja al 5o arg del inner (st_aux[2]),
  hooks NULL, canario box[13] intacto, determinismo, ASAN+UBSan
  limpio. El inner 0x6131c va como doble que graba los 8 args.
- Suite completa 184/184 (183 + raydlgbox), make 0 warnings. Matriz:
  fila 0x618ac -> raydlg.c/h (pendiente rayapp.c, COORD) 1:1+golden.

## u-BM5.69 (reloj ~153min) — PORT + golden loadCutSceneImage @0x470c0 (B3 2/3)
- Segunda fila B3 por la via alternativa (raydlg.c/h, sin tocar
  rayapp.c). Trazado completo 0x470c0..0x4719c: mode = (s16)*(GOT
  0x794fc) via ldrsh @0x470cc; 0 -> rama A, 1 -> rama B, otro ->
  return. imgs = *(GOT 0x79994) = 0x110008 (6 handles u32).
  - Rama A: i 0..5, si imgs[i] == 0 -> createImage 0x60280(&imgs[i],
    path_A[i]); paths @0x76d5f/7d/9b/b9/d6/f4 = effect_244/278/279/33/
    208/209.png.
  - Rama B: i 0..3 con effect_191/290/291/292.png; 5o call QUIRK del
    original (fiel, no corregir): chequea imgs[4] (+0x10) @0x4718a-8e
    pero r0 = r4+0xc (adds #0xc @0x47194) -> createImage(&imgs[3],
    effect_294.png @0x76e8a).
- PORT: raydlg_load_cutscene_image(RayDlgCutsceneEnv*) con hook
  create_image (firma establecida effectimg.h/particle.h), NULL =
  no-op; log '0'..'5'/'0'..'4' solo en llamadas reales (patron zone).
- Golden: raydlgcsi_golden.c + raydlgcsi_test.py (22 checks): ramas
  A/B llenas/vacias/mezclas, quirk (imgs[4]==0 con imgs[3] libre y
  bloqueado), modos invalidos (2, 0xffff, 0x8000 -> s16 -32768,
  0x7fff), hooks NULL, determinismo, ASAN+UBSan limpio. Compila con
  raydlg.c + grp.c + raster.c (dependencia del box de u-BM5.68).
- Suite completa 185/185 (184 + raydlgcsi), make 0 warnings. Matriz:
  fila 0x470c0 -> raydlg.c/h (pendiente rayapp.c/cutscene.c, COORD)
  1:1+golden. B3: quedan drawDialog 0x4ac54 (330 insns, GRP/veneers).

## B7 prep (reloj ~157min) — drawDialog @0x4ac54: trazado de preparación, sin port
- Trazado completo de estructura (0x4ac54..0x4af18, 330 insns) en
  ia-read/B3-drawDialog-prep.md: guard de entrada (contador > 0 ->
  return), 3 ramas por bytes de estado (gA *(0x79844), gB *(0x79840)),
  switch del dialog buffer (0x6a/0x6b/0x6e, ldrh/ldrsh/strh
  self-writes), 4 dobles necesarios (0x624c4 compleja, 0x622cc
  drawTextImage fila rayapp, 0x6bff2 dispatcher, 0x692b0 setter de 1
  palabra gemelo 0x692c0) y 7 callees REALES ya disponibles (incluido
  drawGameUIDialogueBox 0x618ac = raydlg de u-BM5.68). 22 slots GOT
  listados para resolver con relocs. NO portado a conciencia: unidad
  grande y el MODO CIERRE exige push + reporte; queda lista para
  cerrarse en 1 unidad la proxima ventana. B3: 2/3 portadas con golden
  (u-BM5.68, u-BM5.69), drawDialog preparado.

## u-BM5.70 (reloj ~160min) — PORT + golden GL_SetScale/GL_GetScale + justificacion de veneers
- PORT: par setter/getter de 1 palabra GL_SetScale 0x6ce88 / GL_GetScale
  0x6ce98 (gemelo, mismo slot) en grp.c/h: str/ldr r0 sobre *(GOT
  0x79e78) = 0x1ec1ac (.bss, inicia 0; PC crudo insn+4 en el idiom,
  igual que 0x79d30). Independiente del g_scale de GRP_SetScale 0x69240.
  gl_set_scale/gl_get_scale.
- Golden: glscale_golden.c + glscale_test.py (6 checks): init 0,
  valores basicos, extremos INT_MIN/INT_MAX, negativos, determinismo,
  ASAN+UBSan limpio. Suite 186/186, make 0 warnings. Matriz: fila
  0x6ce88 -> 1:1+golden.
- Justificaciones de filas "1:1 sin golden" (patron B6 bis, verificado
  con capstone ahora):
  - BGM_PauseMusic 0x6c106 = stub `bx lr` (2 insns, no-op puro).
  - BGM_PlayMusic 0x6c0fe = veneer JNI pura (bl 0x1c470).
  - BGM_StopMusic 0x6c124 = setter id = -1 (rsbs) sobre *(GOT 0x79e58)
    = 0x1ea138 + veneer JNI 0x1c554; el comportamiento ya vive en
    audio_stop_bgm (audio.h:30).
  - GRP_SetFlipType 0x692a0 = veneer a 0x6cec8; la ruta de unidades
    jamas la llama (paperdoll.c:178).
- checkDefenseMode real @0x53bb8 (la veneer 0x53bb4 es `bx lr`):
  funcion grande (~0x330 B) con setGameStatus 0x4a8c4, play 0x58a20,
  particle 0x67b50 y recursión via la propia veneer; NO portada en
  esta jornada (no cabe antes del MODO CIERRE). La "deuda
  presentacion" de combat.c:536 queda como esta.

## MODO CIERRE (reloj 240min) — jornada 16-dic
- Estado: suite 186/186 (verde 2 corridas: vol.1 y vol.2 del protocolo
  determinismo), make -C port all 0 warnings, arbol limpio, todo
  pusheado a origin/agent/bravo (HEAD 58e9cf7).
- Unidades de la tarde: B5 cross loadOption (18/18, 0 divergencias),
  u-BM5.67 checkNewFreePowerDungeon, u-BM5.68 drawGameUIDialogueBox
  (B3 1/3 via raydlg), u-BM5.69 loadCutSceneImage (B3 2/3), B7 prep
  drawDialog (B3 3/3 listo para portar), u-BM5.70 GL_SetScale/
  GL_GetScale + justificaciones de veneers (BGM x3, GRP_SetFlipType).
- Pendiente para la proxima jornada: (1) drawDialog 0x4ac54 —
  preparado en ia-read/B3-drawDialog-prep.md, 1 unidad; (2)
  checkDefenseMode real 0x53bb8 (~0x330 B); (3) GRP_Init 0x697b4
  (177 insns, genera la tabla CRC 0x6be78, 6+ globals) — candidata
  pequena descartada hoy por falta de tiempo; (4) respuesta de COORD
  a la PREGUNTA rayapp.c para trasladar raydlg.c a rayapp.c y cerrar
  B3 en destino.

## u-BM5.71 (reloj ~16min, 2026-12-17) — PORT + golden drawDialog @0x4ac54 (B3 3/3 CERRADO)
- Trazado insn-a-insn fresco (/tmp/bf3/drawdialog.asm, 329 insn; slots GOT
  resueltos con relocs R_ARM_RELATIVE uno a uno; verificación cruzada con
  c05_fase2_retrazado.md §41 u317, que ya había trazado la fila). 2 ERRATAS
  de §41 corregidas: (1) 1er arg de drawCharString 0x624c4 =
  dialogBlockDPTR[idx], NO 0xffffff (el cuerpo @0x624ce hace adds
  r7,r0,#0 + ldrb r2,[r7,r3]: es el puntero a cadena); (2) la tabla §3 de
  ia-read/B3-drawDialog-prep.md tenía aritmética de slots equivocada — la
  buena (script) concuerda con §41: dialogueCounter 0x110938 (GOT 0x799e8),
  &SCRWIDTH 0x1ec190 (0x791f8), dialogBlackFlag 0x110953 (0x79524),
  &currentDialogNum 0x110870 (0x793ac), dialogHeadNumber 0x110954 (0x79a00),
  baseImg 0x11c7b4 (0x792bc, == st_aux del box u-BM5.68), dialogSpotFlag
  0x110952 (0x79528), dialogBlockDPTR 0x110874 (0x79a04), tempDialogLine
  0x1109b8 (0x79a08), dialogMonologueEnd 0x110950 (0x799f0),
  dialogueBlackCounter 0x110951 (0x799ec), dialogWidth 0x11093c (0x79438),
  CX/CY 0x1ec188/0x1ec184 (0x79210/0x79214), g_cBackBuffer 0x1d64a8
  (0x7947c), heroID 0x11c5a1 (0x794a4), dialogHeadImg 0x11085c (0x798bc),
  dialogImgNumber 0x7d110 (0x796b0), cutSceneEffectGray 0x106994 (0x794f0),
  dialogStartX/Y 0x110944/0x110940 (0x79430/0x79434), CHAR_NAME 0x102210
  (0x797e0), &SCRHEIGHT 0x1ec18c (0x79200). Bloque de pantalla confirmado
  con GL_SetCurrentBuffer 0x6e1f0 (ÚNICO writer: W→0x1ec190, H→0x1ec18c,
  W>>1→0x1ec188, H>>1→0x1ec184).
- PORT: raydlg_draw_dialog en port/src/raydlg.c/h (RayDlgDialogEnv: 23
  campos de estado + 11 hooks + RayDlgBoxEnv embebido). La caja
  drawGameUIDialogueBox 0x618ac va REAL via raydlg_draw_game_ui_dialogue_box
  (u-BM5.68) con args (CX, SCRHEIGHT, SCRWIDTH, 0x64, 7, 0xe, 1) — orden
  r1=SCRHEIGHT/r2=SCRWIDTH verificado insn (§41 CONFIRMADO en ese punto).
  Quirks reproducidos: remap hero_id con cmp RAW para ==1 y (s8) para
  ==2/==0 @0x4ad8e-98; a=(s8)dialogueBlackCounter con rama 5..0x23 sin
  efecto y quirk 0x80→133 @0x4ad2c-3c; gate x!=0 del retrato y del +0x64
  @0x4adf6/0x4ae60; head u16 >0x121 → cola; auto-escritura strh del buffer
  @0x4ada4; cola común @0x4ad5a/0x4af12 idéntica. Hooks NULL = no-op
  (patrón zone/raydlg); GRP_SetBufOPLevel 0x692b0 (dynsym real, gemelo
  GRP_GetBufOPLevel 0x692c0) y GRP_BufferEffect 0x69968 (dynsym: escribe
  struct *(GOT)+4/+8, SetScale(0), SetAlpha(0xff), SetFlipType(0))
  documentados en el header — hook por ausencia de estado GRP en el port.
- Golden: tests/raydlgdlg_golden.c + raydlgdlg_test.py (123 checks):
  guard x4, rama A/B/C, monólogo con 3 anchos (div firmada), 0x6b/0x6e ×
  8 valores de black-counter (incluye quirk 0x80→133 y sin-efecto 5..0x23),
  remap 12 heads × 6 hero_id, modo gray 0/3/0xFF/2 (DrawImageEX vs
  DrawImage), hnum 0x7f/0x80, img 0/5, quirk x==0, hooks NULL x4,
  inner NULL (st_box se escribe igual), determinismo, ASAN+UBSan x5
  barajas, 2 sanidades de secuencia exacta.
- Suite completa 187/187, make all 0 warnings. Matriz: fila 0x4ac54 →
  1:1+golden (raydlg.c/h, pendiente rayapp.c, COORD). **B3 CERRADO 3/3**.

## u-BM5.72 (reloj ~17min, 2026-12-17) — checkDefenseMode: trazado de cierre, pendiente RESUELTO (no-op confirmado)
- Verificación insn-a-insn propia (no heredada): 0x53bb4 = `bx lr` puro
  (bytes 70 47 @0x53bb4; 0x53bb0-0x53bb3 = cola del literal pool de
  initDefenseMode 0x53b04). BL-sweep completo del .text con capstone:
  EXACTAMENTE 4 callers — updateMissile @0x53d34 (tras play(0xc,0)),
  hitSwordAttack @0x53fea (tras play(0xc,0) de muerte por espada),
  checkMoreFieldSpawn @0x556d0 (epílogo, antes de pop), goBackTownHero
  @0x55ec0 (epílogo). Los 4 son funciones ya porteadas; un no-op no exige
  nada en el port (fila ASM-VERIFICACION 623 "1:1 | -" CONFIRMADA).
- CORRECCIÓN del cierre 16-dic (ESTADO-BRAVO, u-BM5.70): el supuesto
  "checkDefenseMode real @0x53bb8 (~0x330 B, con setGameStatus/play/
  particle)" era una IDENTIFICACIÓN ERRÓNEA — 0x53bb8 (dynsym, 0x34c B,
  Ghidra 0x63bb8) es updateMissile, YA PORTADA 1:1+golden por ALFA
  (docs/ASM-VERIFICACION.md fila 0x53bb8, tests/skill_test.py; caller
  único @0x55bb2 en st1). No existe cuerpo real de checkDefenseMode: la
  función entera es la veneer de 2 insns.
- Consecuencia: la "deuda presentación" anotada en port/src/combat.c:536
  se reduce a setPopupInfo (checkDefenseMode no aporta comportamiento).
  combat.c es carril de ALFA/COORD: no se toca; anotado aquí.
- Pendiente #2 de la cola rev.8: CERRADO (verificación, sin cambios de
  código). Suite 187/187 sin cambios.

## u-BM5.73 (reloj ~26min, 2026-12-17) — GRP_Init 0x697b4: PORT 1:1 + golden (5 tablas + CRC + estado)
- Pendiente #3 de la cola rev.8. Trazado propio completo (203 insns,
  capstone) + resolución independiente de los 10 slots GOT con anchor
  r4 = 0x79eb4 (idiom add r4,pc @0x697ca, PC crudo 0x697ce). Coincide con
  el retrazado §63 u340 de ALFA salvo 1 precisión: setTouchPhone recibe
  r0 = RETORNO de isTouchScreenSupport (= 1, movs r0,#1 @0x691a0; no hay
  movs entre 0x697b8 y 0x697bc), no 0.
- Validación estructural: las 5 tablas + estado forman un bloque .bss
  CONTIGUO coherente con los propios sizes de los bucles — t5 0x13100c
  (256w, +0x400) → t4 0x13140c (4096w, +0x4000) → t3 0x13540c (1024w,
  +0x1000) → t2 0x13640c (131072w, +0x80000) → t1 0x1b640c (32768w,
  +0x20000) → 0x1d640c touchPhone (byte) / 0x1d6424 word a cero /
  0x1d6430 viewType (word) / 0x1d6434 bloque SetBufferEffect (0x24) /
  0x1d6458 buf (0x44); tabla CRC @0x1e9d00 (256w).
- Port (port/src/grpinit.{h,c}): grp_is_touch_screen_support 0x691a0
  (movs r0,#1; bx lr), set/getTouchPhone 0x691a4/0x691b2 (strb/ldrb
  *(GOT 0x79dd8)=0x1d640c), setViewType 0x691c8 (str *(GOT
  0x79ddc)=0x1d6430), grp_init_util_lib 0x6be78 (memset 0x400 +
  generador 0x6be3c: CRC-32 reflejado poly word @0x6be74 = 0xedb88320,
  8 pasadas bit LSB, 256 words), grp_set_buffer_effect 0x69788 insn a
  insn (9 args → +0/+4/+8/+0xc/+0x10 = a5(byte)..a9, +0x14..+0x20 =
  r0..r3), y grp_init 0x697b4: orden exacto 0x697b8..0x69920
  (touch=1, view=2, *(0x1d6424)=0, memset be 0x24,
  SetBufferEffect(0,0,0,0, 0,0,-1,-1,-1), memset buf 0x44, initUtil_LIB,
  t1→t5). Bucles espejo: t1 (r5=pasada*0x20, r0=-pasada, v=fil +
  (acc>>5) clamp 0x1f, 32x32x32), t2 (r3=pasada*0x20, r5=-pasada-1,
  clamp 0x3f, 64x64x32), t3 (filas r2-=0x1f hasta -0x3e0, r1=-0x1f+
  nº_fila, v=0x1f-((r2+0x3c1+r5)>>5) sin clamp, 32x32), t4 (r2-=0x3f
  hasta -0xfc0, r1=-0x3f+nº_fila, v=0x3f-((r2+0xf81+r5)>>6), 64x64),
  t5 (t5[i]=(i*0x20)/0xff vía __divsi3 0x6e9b8).
- Golden: tests/grpinit_golden.c + grpinit_test.py (157 checks): hashes
  FNV-1a32 COMPLETOS de las 6 tablas × 3 inits contra espejo Python
  escrito desde los bucles ASM (independiente del C), 25 muestras × 3,
  estado exacto (touch=1, view=2, be=(0,0,-1,-1,-1,0,0,0,0)), setters
  con truncado strb (0x1ff→0xff, -1→0xff), bloque SetBufferEffect con
  9 args arbitrarios, idempotencia init1==init2==init3, valores CRC-32
  estándar (crc[1]=0x77073096, crc[128]=0xEDB88320, crc[255]=0x2D02EF8D),
  invariante t5 rampa (t5[255]=32), ASAN+UBSan idéntico a -O2.
- make all sin cambios (grpinit.c no está en el Makefile: patrón
  raydlg.c — se compila vía su test; integración Makefile = COORD).
- Suite completa 188/188. Matriz: fila 0x697b4 → 1:1+golden
  (grpinit.c/h, pendiente rayapp.c, COORD). initUtil_LIB 0x6be78 deja de
  ser "no aplica" (SUBSISTEMAS): portada aquí como callee de GRP_Init.

## u-BM5.74 (reloj ~45min, 2026-12-17) — classes.dex: volcado deterministico como insumo de contract_jni
- Pendiente #5 de la cola rev.8. jadx NO disponible en el sandbox (sin
  JVM; no existe paquete pip "jadx"). Equivalente usado: androguard 4.1.4
  (pip), parser DEX + bytecode fiel. El decompiler DAD de androguard
  descarta cuerpos Java (bug conocido: "Error decompiling method %s"), así
  que el volcado es BYTECODE (smali), 100% determinístico y verificable.
- Herramienta: tools/dex_dump.py (regenerable: pip install androguard &&
  python3 tools/dex_dump.py). Salidas en docs/dex_dump/ (1.1 MB):
  classes.txt (373 clases), methods.txt (2895), fields.txt (3676),
  native_methods.txt, smali/ (54 clases propias de la app).
- CONTRATO JNI (insumo directo para contract_jni): 14 métodos native,
  TODOS en Lcom/oddyarts/AurumBladeEXNative/Natives; — ndkResumeStatus()V,
  nativeStart(I I)V, ndkCloseSocket()V, ndkKeyPress/Release/Repeat(I)V,
  ndkOpenGLDraw()V, ndkOpenGLInit(Ljava/lang/String; Z)V,
  ndkResultPurchaseInt(I)V, ndkResultPurchaseStr([B)V,
  ndkSurfaceChanged(I I)V, ndkTouchPress/Drag/Release(I I I)V.
- Call sites Java (invoke* con xref manual por opcode): ciclo de vida en
  AurumBladeEXNativeActivity (onPause→pauseGame, onResume/onWindowFocus→
  resumeGame, onDestroy→exitGame), nativeStart se invoca desde
  Natives.<init>(Context,I,I), y Natives expone wrappers Java no-nativos
  (createANSI/ASCII/UTFMultiTextImage, getMultiLineCount, makeBitmapImage,
  getDeviceID, getPhoneNumber, getLocalizedStr, pauseGame/resumeGame).
- Solo lectura/documentación: NADA se porta al C. DEX sha256
  3ed9008a...63ea2b (418012 B). Suite sin cambios (188/188, no se toca
  código).

## u-BM5.75 (reloj ~50min, 2026-12-17) — Fase 2 [C05] carriles M5: pendiente A-V7 cerrado (verificación)
- Pendiente #4 de la cola rev.8. La cola [C05] de ALFA está AGOTADA
  (c05_fase2_retrazado.md §44: "COLA [C05] AGOTADA") y los carriles
  efectos/compra/screenfx/effectstate fueron re-verificados por [C02].
- Único pendiente vivo en mis carriles: Defecto 1 de §36.95 A-V7
  (fase0_efectos_particulas.md) — tablas .data de particle.c. RESUELTO:
  verificación propia word a word contra ELF (vaddr 0x7eec0/0x7eea8) —
  particle.c:208/213 ya tienen los valores exactos {1,1,1,-1,-1,1,-1,-1}
  y {-1,-1,0,-1,1,-1} desde la rev. de B-M5.2 (CORRECCION A-V7); la nota
  de pendiente estaba obsoleta. Golden particle_test 7 casos OK.
- Defecto 2 (jt u16 vs u32 en §36.81) es defecto de DOCUMENTACIÓN de
  ALFA, no de código: sin acción. Cierre anotado en
  docs/fase0_efectos_particulas.md §36.95.1.
- Sin cambios de código (solo docs). Suite 188/188 intacta.

## u-BM5.76 (reloj ~180min, 2026-12-17) — drawGemShop 0x3fc30 + drawGameUIGemItemBoxIphone 0x3fb10 + drawCrystalEqupInvenQuestionPopup 0x28078: los 2 últimos FALTANTES del censo, PORTADOS
- Cierre del censo SUBSISTEMAS (TIENDA/ALQUIMIA/CRAFT 36): las 2 únicas
  entradas que quedaban ENTENDIDO/RENDER-ONLY (regla 4 [G] de §30/§31)
  pasan a PORTADAS en port/src/shop.{h,c}.
- drawGameUIGemItemBoxIphone @0x3fb10 (shop_draw_gem_item_box_iphone):
  gating (u32)idx>5 return @0x3fb1e; U(x,y,w,h,0,0xb); c 0xd3f39;
  f(x+3,y+3,0x12,0x12,0,2); I(atlas=word@(*0x792d4+0x114), x+2,y+2,0,0);
  sprintf "%d Gems" T_GEMS[idx] (0xba994 {10,22,35,62,125,260}); d(x+0x28,
  y+0xc,3); f(x+3,y+h-0x13,w-6,0x10,0,2); "Price" + "$ %s" T_PRICES[idx]
  (0xba970 stride 6) ambos a y+h-0x1e.
- drawGemShop @0x3fc30 (shop_draw_gem_shop): B=getBoxUIInfo/P=
  getButtonUIInfo/sel=getSelectIndex (0x10ea98); U 0x9 + U(bx+5,by+0x2d,
  bw-0xa,bh-0x49) 0xa; font 2; W(bx+4,by+8,0xb4,0,0x11); scale 3;
  X(atlas,bx+0x12,by+0x11,4,0,0); c 0xadc6bd; thick(key,bx+0x69,by+0x12,4);
  bucle 6 celdas (col x0=P[0xc], gap P[0x1c]>>1, filas P[0x10]/P[0x20])
  con el helper + ActiveBox6(sel: cell-2, cell-2, P0+4, P4+4, 0, 0xc);
  cancel; a 0x96; c 0x709f70; GRP_DrawBox(cx+0x50,by+0xc,0xc8,0x1a,1,2);
  sprintf "%s: %d" loc("Gem"):*(0x110ae8); c 0xffbe31; dos layouts según
  bOnlyGemShop *(u8*)0x10e988 (flag=0: d(cx-0xa,...,0) + icono +0x80 en
  cx+0xaa,by+0xf; flag!=0: d(cx,...,1) sin icono).
- drawCrystalEqupInvenQuestionPopup @0x28078
  (shop_draw_crystal_equip_inven_question_popup): Q=getPopupInfo,
  A=getPopupArea; Q NULL -> return (sustitución documentada, el asm
  crashería); U(A[8],A[0xc],A[0x10],A[0x14],0,1); icono *(0x792bc)+0x44
  en (A[8]+A[0x10]-0x19, A[0xc]+8); getStrHalfHeight(pregunta,
  A[0x10]-0x14); drawSimpleText(pregunta, A[4]-(A[0x14]>>3)-h,
  A[0x10]-0x28, A[0x10]-0x28, 3, 1, word@(Q+0x84)); 2 widthbox
  (A[0x20]/A[0x28], A[0x24]/A[0x2c], A[0x30], 0, 0x10); c 0xcccccc;
  KEY_STR_8/KEY_STR_9 (0x75c0b/0x75c15) centrados; cursor *(0x792bc)+0x18
  según (s8)0x10ede0 en (A20|A28)+A30-0x14, (A24|A2c)+A34-0xa.
- ERRATAS del doc corregidas con el binario (trazado capstone fresco,
  documentadas en shop.h): (a) y de "Price"/precio = y+h-0x1e (subs
  encadenados 0x3fba6+0x3fbbe), no y+h-0xb; (b) drawSimpleText: y = w
  = A[0x10]-0x28, 5º=3, 6º=1, 7º=word@(Q+0x84) — el A[0xc]+8 de §31 era
  el y del icono; (c) Q[0x88] se usa COMO char* directamente (r3=Q+0x88
  @0x2808a), no como contenido.
- Hooks nuevos en Shop: get_popup_info 0x2785c, get_str_half_height
  0x62622 (+gshh_*), grp_draw_box 0x69468 (+gdb_*),
  draw_game_ui_active_box_ex 0x617a4 variante 6 args (+gabx_*).
- Golden: tests/shop_gemdraw_golden.c (driver standalone con hooks que
  graban, patrón raydlg/grpinit — main.c intocable) +
  tests/shop_gemdraw_test.py (espejo Python insn a insn: 8 casos —
  helper idx 0..5 y fuera de rango, drawGemShop flag 0/1 × sel dentro/
  fuera de rango, popup cursor 0/1 y Q NULL). 16 checks OK en 2 configs
  (cc base + ASAN+UBSan). Suite completa 189/189; make 0 warnings.

## u-BM5.77 (reloj ~235min, 2026-12-17) — draws del MENU IN-GAME: Help 0x3eb28 + drawGameInfo 0x3ea84 + LostMemory 0x3cd6c + Select 0x40534 + SetSystem 0x41f80: MENU IN-GAME 16/16, CERRADO
- Cierre del bloque MENU IN-GAME: las 5 funciones draw que quedaban
  ENTENDIDO-sin-port (los handlers key/touch ya estaban en
  port/src/ingamemenu.c desde u125-u127) pasan a PORTADAS. Censo del
  bloque: 16/16 PORTADAS, 0 faltantes, 0 entendidas sin port.
- drawInGameMenuHelp @0x3eb28 (ingamemenu_draw_help): U(CX-0x8c,
  CY-0x5d, 0x118, 0xd8, 0, 1); título KEY_STR_3 @0x765ec (CX-0x82,
  CY-0x48, 0) font2 0xffba00; nombre de página KEY_STR_211+0x27*idx2
  @0xca718 (CX+0x82, CY-0x48, 2) font1 0xff5000; idx2==0x24 ('$') →
  drawGameInfo(CX, CY-0x2f); si no drawSimpleText(HELP_EXP_0+385*idx2
  @0xc6f73, (idx2==0x23)?CX:CX-0x78, CY-0x2f, 0xf0, 3, (idx2==0x23),
  0xf4bd85); sprintf "%d / %d" (idx2+1, flag==1?0x25:0x24) + d(CX+2,
  CY+0x61, 1) c 0x7ba8d0; flechas *(0x79ebc)[0x20]/[0x24] en (CX-0x2b/
  CX+0x1d, CY+0x61); cancel.
- drawGameInfo @0x3ea84 (ingamemenu_draw_game_info): c 0x249200 +
  f(CX-0x82, y, 0x104, 0x73, 0, 0) + 6 filas de 2 GRP_DrawBox (0x87 /
  0x7d × 0x13) blancas con GAME_INFO_L *(0x798a0)=0xb9420 / R
  *(0x798a4)=0xb9360 (stride 32) a y+2, paso 0x13. Slots GOT
  verificados con pyelftools.
- drawInGameMenuLostMemory @0x3cd6c (ingamemenu_draw_lostmemory):
  pantalla completa U(CX-W/2, CY-H/2, W, H, 0, 2) + W(bx+4,by+4,0x8c,
  0,0x11) + thick KEY_STR_239 @0x76561 font2; 6 filas y=0x3a paso 0x25
  (f 0x233145 + cursor 0x4263a6; flag = 0x110c50[6*(idx2/6)+i]; nombre
  0xe7050+0x29*idx vía strcpy a tmp 0x10675c o KEY_STR_191 @0x763b7 +
  img *(gp+0xcc)); panel 0x313958; detalle si idx2<=0x1d (flag==1 → dst
  nombre 0xffc000 + dst 0xe3d92+433*idx2 0xfff9d7; si no KEY_STR_191
  centrado); 5 pips de rareza + F[0x98]/F[0x9c]; cancel.
- drawInGameMenuSelect @0x40534 (ingamemenu_draw_select):
  drawDarkBackground (ya portada u21, hook); caja 0x140×0xf0 0xc9ab76
  font1; 9 celdas 3×3 con SubImage 0x24×0x24 de *(gp+0xb0); nombres con
  ramas i==7 (cash dungeon 0x50d90 / (s16)0x110a16==2) e i==6
  (can_i_save 0x34614) y CHAR_NAME para el resto; bandera coins
  *(u8*)0x10efe8 (1→*(gp+0xb4), 2→*(gp+0xb8)) + 2 pips de coins si
  counts +0xc0/+0xc4 > 0 y *(0x10ead8)%6<=2; pie: a 0x96 + f/B 0x709f70
  (5, SH-0x1e, 0x96, 0x1a) + sprintf "%s: %d" (Gem, oro 0x110ae8) +
  icono *(gp+0x114) + d 0xadc6bd; cancel.
- drawInGameMenuSetSystem @0x41f80 (ingamemenu_draw_setsystem): 4 rows
  de 32B en stack ("KEY_STR_187"/"KEY_STR_2"/"KEY_STR_3"/"KEY_STR_188",
  pools 0x4209c..0x420b4) + memset 0x14; drawDarkBackground (hook, r0 =
  rows[3]+12); U doble (0,2 / bx+0x27,by+0x29,bw-0x4e,bh-0x42, 0,3) +
  W(0x55) + thick "KEY_STR_2" @0x75dd1 c 0x94a6c4 font2; bucle 4 con
  W(btn[3], y, btn[0], 0, 0x10) + d(rows[i], btn[5],
  btn[2]+btn[4]+8+i*btn[8], 4) c 0xded7de; font1 final.
- ERRATAS del contrato corregidas con trazado capstone fresco (6 en
  total, documentadas en ingamemenu.h y SUBSISTEMAS): (1) §13.2: 6º arg
  de drawSimpleText del Help = (idx2==0x23) (rsbs/adcs @0x3ebd8-e0), no
  (idx2==0); (2) §13.1: flag de páginas = *(u8*)(*(0x793e8)=0x106978)
  @0x3ec08-c, no 0x13540c; (3) §13.1: buffer sprintf/strcpy =
  *(0x7922c)=0x10675c, no 0x1e89a8; (4) §13.5: panel LostMemory =
  f(CX+0xa, 0x28, W/2-0x14, H-0x41, 0, 2) @0x3cf28; (5) §13.5: los pips
  de rareza usan *(0x79ebc)[0x10] como sprite en AMBOS casos (solo
  difiere row: j==q?0:6) @0x3cfca-e4; (6) §14: CHAR_NAME stride 0x10
  (lsls #4 @0x4077e), no 0x39*id, y pie SIN drawThickString (sprintf
  "%s: %d" oro @0x40726-40).
- Campos nuevos en InGameMenu (bloque u-BM5.77 de ingamemenu.h):
  key_str_211, help_exp_0, game_info_left/right, help_flag_106978,
  tmp_10675c, lm_names, lm_descs, gp_792d4, char_name_798b8,
  coins_10efe8, g_10ead8, gold_79400, ui_79ebc + 15 hooks de render
  (draw_game_ui_box, draw_game_ui_width_box, grp_set_color,
  grp_set_alpha, grp_fill_box, grp_draw_box, grp_draw_image,
  grp_draw_sub_image, gl_set_font_type, gl_draw_string,
  draw_simple_text, draw_thick_string, draw_cancel_button,
  draw_dark_background, get_localized_string). Wiring pendiente (los
  draws son RENDER-ONLY; main.c intocable).
- Golden: tests/ingamemenu_draw_golden.c (driver standalone con hooks
  que graban tokens, patrón shop_gemdraw) + tests/ingamemenu_draw_test.py
  (espejo Python insn a insn: 16 casos — Help idx2 0/0x23/0x24 con flag
  0/1, LostMemory 5 configs de flags de tabla, Select 5 configs con
  ramas i==6/i==7 y coins, SetSystem). 32 checks OK en 2 configs (cc
  base + ASAN+UBSan). Suite completa 190/190; make 0 warnings.

## u-BM5.78 (reloj ~270min, 2026-12-17) — DUNGEONS ESPECIALES: drawPowerDungeonMenu 0x403c4 + drawSetDungeonMenu 0x40254 + powerDungeonMenuTouch 0x4000c + setDungeonMenuTouch 0x400e0 + saveUseFreePowerDungeon 0x49fd8 + freePigDungeonInfo 0x261dc: bloque 8/8, CERRADO
- Cierre del bloque DUNGEONS ESPECIALES: las 6 funciones que quedaban
  ENTENDIDO-sin-port pasan a PORTADAS en port/src/zone.{h,c} (nuevo
  tipo ZoneDungeonMenu, patrón u-BM5.67). Censo del bloque: 8/8
  PORTADAS (con checkFreePowerDungeon y checkNewFreePowerDungeon
  u-BM5.67), 0 faltantes, 0 entendidas sin port.
- drawPowerDungeonMenu @0x403c4 / drawSetDungeonMenu @0x40254
  (zone_dungeon_menu_draw_power/set): esqueleto común insn a insn —
  dark 0x401b4; U(CX-0x8c, CY-0x78, 0x118, 0xf0, 0, 0); título (CX,
  CY-0x6e, 1) font3 0xded7de; cuerpo drawSimpleText(CX-0x6e, CY-0x50,
  0xdc, 2, 0, 0xc9ab76); GRP_DrawBox(CX-0x6e, CY+0xf, 0xdc, 0x32, 0, 2)
  0xaaaaaa font2; línea 1 sprintf(tmp 0x10675c,
  getLocalizedString("KEY_STR_60"@0x766da) COMO FMT, (s8)*0x10ea3d) +
  d(CX, CY+0x14, 1) 0xc9ab76; línea 2 sprintf "%s: %d"@0x75e46
  (loc("KEY_STR_1540"@0xff404), (s8)*0x10ea3c) + d(CX, CY+0x28, 1);
  widthbox(CX, CY+0x4b, w_pie, 1, 0xf); pie (CX, CY+0x50, 1) font3
  0xded7de; font2 + cancel. Solo difieren literales (242/58/59 vs
  2046/2047/2048) y w_pie (0xc8 power / 0xf0 set).
- powerDungeonMenuTouch @0x4000c / setDungeonMenuTouch @0x400e0
  (zone_dungeon_menu_touch_power/set): gemelas byte a byte (mismos
  strings KEY_STR_61/62/63 @0x7669f/0x766aa/0x766b5 en AMBAS, lo que
  refina el "solo literales distintos" del contrato: los literales de
  strings son iguales); getTouchEvent 0x22e24 + readyTouchPress
  0x22d60; OK rect (CX-0x64, CY+0x4b, 0xc8, 0x23) → setPopupInfo(0, -1,
  str, 0xfff9d7, -1, 4) según (s8)*0x10ea3d / (s8)*0x10ea3c; cierre →
  setGamePlayStatus(2) + setGameStatusGamePlaying(1) + play(0x1b, 0x23).
- saveUseFreePowerDungeon @0x49fd8
  (zone_dungeon_menu_save_use_free): getCurrentTime 0x47d28 resultado
  no usado (quirk u117); copia 12 B current_time → free_ticket +
  flag [3] = 0; saveJoypad2File 0x49d3c.
- freePigDungeonInfo @0x261dc (zone_dungeon_menu_free_pig): restaura
  mapId 0x110efc ← 0x10fdb8, pos héroe +0x92/+0x94 ← 0x10fdb6/0x10fdb4
  (u16), setUnitStatus(hero, 0), pigMapStatus 0x110a16 = 0,
  questData[byte 0x14a] = 0, lastAskedQuest 0x110af4 = 0xa5,
  removeQuestReceiveData(0xa5), endEvenPlayTime (OMITIDA red),
  setGameStatusGameMenu(0), setGamePlayStatus(2),
  setGameStatusGamePlaying(0).
- ERRATAS de contract_map §7.16 corregidas con trazado capstone fresco
  (3, documentadas en zone.h y SUBSISTEMAS): (1) §7.16.1/§7.16.2: rect
  de cierre de las touch = (SCRW-0x1f, 0x23, 0x1f, 0x1f) — y = 0x23
  heredado de r7 @0x40096 (callee-saved desde @0x40038), no y=0 — y
  play(0x1b, 0x23) @0x400ae (r1 = r7), no flag 0; (2) §7.16.5: la
  fuente de la copia es *(0x794a0) = 0x10fff0 (obj.currentTime), NO
  questData 0x110dae vía 0x7949c; (3) §7.16: removeQuestReceiveData se
  llama con r0 = 0xa5 @0x2622c, no con 0. Detalle nuevo: la línea 1 de
  los draws usa getLocalizedString("KEY_STR_60") COMO fmt (r1 =
  resultado @0x40476/0x40306), y drawSetDungeonMenu usa widthbox 0xf0.
- Verificación de slots GOT por reubicaciones R_ARM_RELATIVE (script
  pyelftools sobre .rel.dyn): 0x79210→0x1ec188, 0x79214→0x1ec184,
  0x791f8→0x1ec190, 0x796fc→0x10ea3d, 0x79738→0x10ea3c, 0x7922c→
  0x10675c, 0x792fc→0xf69ad (+0x8a57 = 0xff404), 0x794a0→0x10fff0,
  0x799e4→0x11bbb0, 0x79530→0x10fdb8, 0x79328→0x110efc, 0x79318→
  0x11181c, 0x79534→0x10fdb6, 0x79538→0x10fdb4, 0x7953c→0x110a16,
  0x7949c→0x110dae, 0x7937c→0x110af4.
- Golden: tests/zone_dmenu_golden.c (driver standalone; los hooks solo
  producen efectos, el log de tokens vive en el campo log de la
  struct) + tests/zone_dmenu_test.py (espejo Python insn a insn: 9
  casos — 2 draws, 5 touch con rtp/t0/t4/(s8)a3d/(s8)a3c/rects,
  saveuse con ft=, freepig con st=). 18 checks OK en 2 configs (cc
  base + ASAN+UBSan; el ASAN cazó un desbordamiento real del log y un
  índice de touch mal modelado, ambos corregidos). Suite completa
  191/191; make 0 warnings.

## u-BM5.79 (reloj ~230min, 2026-12-17) — BUFFS: clúster de buffs de skill (contract_combate §7.3-7.5, §8.7, §10.2, §10.5-10.6, §11) + buffers de render GLES (contract_render §1): bloque 27/27, CERRADO
- Cierre del bloque BUFFS: las 15 funciones que quedaban ENTENDIDO-sin-
  port pasan a PORTADAS (13 portadas nuevas en esta unidad + 2 erratas
  de fila: readDataBuff/writeDataBuff YA estaban portadas en save.c
  como save_read_data_buff/save_write_data_buff; filas de
  SUBSISTEMAS desactualizadas, corregidas). Censo del bloque: 27/27
  PORTADAS, 0 faltantes, 0 entendidas sin port.
- Buffs de skill en port/src/combat.{h,c} (u-BM5.79): initUnitUseBuff
  0x56948 / initUnitUseSummon 0x56964 / initUnitAffectedBuff 0x56982
  (regiones del unit stride 0xc: +0xdc x11, +0x160 x6, +0x1a8 x4;
  initBuffStruct 0x6ba6c ya portada en mystat.c);
  setSkillAffectedBuff 0x57838; setSkillAllAffectedBuff 0x57958;
  setSkillBuff 0x57b18 (dispatch tipos 1/2/3 sobre las regiones +0x160/
  +0xdc o area); getPlusAbilityByBuf 0x58018; drawHeroBuffIcon 0x57e50;
  drawMonsterBuffIcon 0x57f20; setSummonAffectedBuff 0x5867c;
  setSummonBuff 0x586b8. El nivel del caster sale de mySkillLevel
  *(0x895ec) / addSkillLevel *(0x897ec) (campos enemy_skill_detail_add/
  _base del CombatEnv; el asm no revisa NULL); el total de
  getActiveSkillDetailDataTotalCounter 0x6772c (blade.c, ya portada)
  y el valor de getSkillDetailDataValue 0x6757c (blade.c, ya portada).
- Buffers de render GLES en port/src/boot.{h,c} (u-BM5.79): tipo
  BootRenderBuffers + createBackBuffer 0x6e33c (boot_create_back_buffer),
  deleteBackBuffer 0x6e180 y deleteTempBuffer 0x6e1b8
  (boot_delete_back_buffer/boot_delete_temp_buffer sobre
  boot_delete_buffer_pair). Hooks GLES/JNI inyectables (jni_create_
  bitmap_image, gl_make_texture, gen/bind/delete framebuffers y
  renderbuffers, framebuffer_texture2d, check_framebuffer_status,
  gl_clear, log_print, set_current_buffer); NULL = paso omitido. El
  handle de textura viaja por la cadena doble **(int**)img_obj igual
  que el asm (gl_make_texture escribe *(*(obj))).
- ERRATAS contract_combate.md (verificadas con capstone fresco):
  (1) §7.3 setSkillAffectedBuff: el caster (arg1) SOLO alimenta
  isHeroUnit; los writes del struct y las coords de los efectos van
  sobre arg2 (target). (2) §7.5 setSkillBuff: gate INVERTIDO —
  rec[0]==1 SALE (beq al epilogo @0x57b2c); el contrato decia "si != 1
  no entra". (3) §7.4/§11 setSkillAllAffectedBuff tipo 1: modo >= 2
  sale ANTES del loop (@0x57a56-5e), no es paridad de search.
  (4) §10.5 drawHeroBuffIcon: dibujo en COLUMNA vertical (x=2,
  y=0x41+0x14*drawn), no en fila. (5) §11.1: el bl de getBladeSkill es
  @0x586fc -> 0x58608 (no 0x586cc) y su resultado en
  setSummonAffectedBuff se descarta (confirmado @0x5868e).
  (6) NUEVA §11.2: el record fijo de setSummonBuff esta en el offset
  0x3f6 de skill_tbl0x12 (literales 0x58874/0x5887c/0x58880; alcance
  u16 @0x3f6, modo @0x3f8, w s16 @0x3fa, h @0x3fc, tipo @0x3fe), NO en
  85*0x12 = 0x5fa como decia el contrato (0x3f6 no es multiplo de
  0x12; fila "85" era una deduccion errónea).
- ERRATAS contract_render.md §1 (verificadas con capstone fresco):
  (1) createBackBuffer: gate INVERTIDO y SIN exit — status==0x8cd5 ->
  glClear(0x4100) + GL_SetCurrentBuffer(2,a2,a3); status!=0x8cd5 ->
  __android_log_print(4, "KEY_STR_1940"@0x72320, "버퍼 생성 실패!!!\n"
  @0x77568) y RETURN; el contrato decia exit(0x41000) en el fallo y
  "si != 1 no entra". (2) deleteBack/TempBuffer: GL_DestroyTexture
  recibe el ARG de la función (r1->r0 @0x6e18c), no *(0x79e84).
  (3) Anchors delete: los literales 0xbcf4/0xbce4 (back) y 0xbcc4/
  0xbcb4 (temp) resuelven a .data 0x7eb84-0x7eb92 SIN reubicacion
  (fichero 0xd342d341...), modelados como las celdas gemelas del
  create (hipótesis ya marcada en el contrato).
- Golden: tests/buffs_golden.c (hooks que emiten tokens: E/F efectos,
  D draw, J/M/T/GF/BF/GR/BR/FT/CS/DR/DF/CL/L/SC render) + tests/
  buffs_test.py (espejo Python INDEPENDIENTE insn a insn): 31 casos —
  init, sab x4 (QUIRK 0x37/0x38 con efectos, no-heroe, 0x39/0x3a),
  saa x4 (search tipo 0, loop modo 1, modo 2 sin loop [errata §7.4],
  lista enemiga), sb x4 (dispatch 3 con efectos, gate invertido
  [errata §7.5], tipos 2 y 1), gpab x8 (gates 0x51-0x53 con hp,
  0x2c/0x35 activados, heroe lvl<=0), heroicon (rama de nivel, 7
  iconos en columna), monicon (4 iconos con sx=0x12*i), summon x3
  (search tipo 0 con alcance 2/25 y loop tipo 1 modo 1), render x6
  (create ok/fallo con log, deletes back/temp/ambos, arg 0). 62
  checks OK en 2 configs (cc base + ASAN+UBSan). Suite completa
  192/192; make 0 warnings. Layout del pool sintético: el id u[0] ES
  el indice del pool (units + id*0x1e0), slots 5/6/7/0x85.

## u-BM5.80 (2026-12-17) — drawTouchEffect 0x22e6c + RECONCILIACION del bloque EFECTOS/PARTICULAS (45/45 CERRADO)

- PIVOTE de la unidad: el sub-bloque "efectos de pantalla" planificado
  (skipMakeEffect, getEffectTotalFrame, set/get/updateScreenEffect,
  drawBack/FrontScreenEffect, drawBack/FrontAllEffect — 9 fns de
  contract_combate §8/§18) ya estaba PORTEADO por unidades anteriores:
  screenfx.c (u83: 0x67904/0x67924/0x67930/0x679ac/0x67a04/0x48fa8,
  auditoria u-BM5.29 CONFORME), effectstate.c (u84: 0x56a9c/0x66b58/
  0x23b2c/0x23b1c/0x466a4) y effectobj.c (B-M5.9: 0x68e64/0x68ed8). La
  matriz de SUBSISTEMAS.md estaba obsoleta (32 filas "ENTENDIDO sin
  port" con port existente y auditado). Leccion: verificar contra
  port/src ANTES de elegir sub-bloque.
- Auditoria de reconciliacion: las 45 funciones del bloque EFECTOS/
  PARTICULAS verificadas direccion por direccion contra port/src —
  44 ya porteadas (u83/u84, B-M5.3..B-M5.9), 1 genuinamente pendiente:
  drawTouchEffect 0x22e6c. BLOQUE CERRADO 45/45. SUBSISTEMAS.md
  actualizado: filas -> PORTADA con referencia, cabecera de seccion,
  fila del resumen (45|45|0|0|0) y TOTAL recomputado (1507|675|0|327|
  167; el total sube de 1492 a 1507 por las 15 fns del cluster
  0x66b58..0x67ad0 de la REV 2026-12-15, con dynsym verificado).
- drawTouchEffect 0x22e6c (dynsym #522, 88 B) port 1:1 en port/src/
  hud.{h,c} como hud_draw_touch_effect + HudTouchEnv (hooks
  grp_set_alpha 0x69230 y grp_draw_image_ex 0x69736). Semantica del
  trazado capstone fresco (fase0_dis 0x22e6c..0x22eb6):
  (1) game status **(GOT 0x793d0) = 0x106758 == 4 -> return (beq
  @0x22e78); (2) contador de frames desde el press *(GOT 0x7932c ->
  struct touch 0x1066d0) campo +0x14: subs #1 / cmp #3 / bhi
  (@0x22e82-86) -> dibuja solo con contador en [1,4] (gate unsigned:
  subs con wrap mod 2^32, verificado con ASAN+UBSan que el port usa
  aritmetica unsigned); (3) switch (contador-1) via trampolin
  __gnu_thumb1_case_uqi 0x6e990 con tabla uqi @0x22e92 = 02 04 09 06
  (r0 ya trae contador-1 del gate): caso 0 -> draw[0x30], 1 ->
  draw[0x34], 2 -> draw[0x38] SIN alpha, 3 -> GRP_SetAlpha(0x7d) +
  draw[0x38]; (4) cierre @0x22ea6: GRP_DrawImageEX bl 0x69736
  (img, x = touch[0], y = touch[4] del ldm r5! {r1,r2} @0x22ea8,
  r3=4, [sp]=7, [sp+4]=1). draw = *(GOT 0x792bc). Caller ÚNICO:
  paintGame2 0x22ec4 bl @0x22f5e.
- ERRATAS contract_hud.md §14 (5, verificadas con capstone fresco y
  literales GOT resueltos pc-rel + addends R_ARM_GLOB_DAT):
  (1) el gate 1 NO es nextFieldMap (*(0x79328)=0x110efc) == 4; el
  literal resuelve a GOT 0x793d0 -> game status 0x106758.
  (2) el gate 2 NO es load_type *(0x106750) en [1,4]; el literal
  resuelve a GOT 0x7932c -> struct touch 0x1066d0 y el campo leido es
  +0x14 (contador de press de u229/globals.md), ldr (u32) no ldrb.
  (3) el switch NO es sobre *(u8*)obj: es sobre contador-1 (r0 del
  gate); la tabla @0x22e92 = 02 04 09 06 da 4 casos.
  (4) el SetAlpha(0x7d) va en el CASO 3 (contador 4), no en el caso 2
  (el caso 2 usa draw[0x38] sin alpha).
  (5) el struct de imgs NO es *(0x792b8)=0x10ee04 (quest book); es
  *(GOT 0x792bc). Y los args del DrawImageEX son r3=4, [sp]=7,
  [sp+4]=1 (el contrato citaba "r3=1, [sp]=7, [sp+4]=4" — r3 y [sp+4]
  invertidos).
- Golden: tests/hudtouch_golden.c (driver stdin: gs/cnt/txy/img/call,
  hooks que emiten A y DX) + tests/hudtouch_test.py (espejo Python
  INDEPENDIENTE del asm): 5 casos — gate status, gate contador (0/5/-1
  fuera, 1..4 dentro), borde unsigned (0x80000000 -> return), 4 casos
  del selector con y sin SetAlpha, coords del touch (positivas y
  negativas) con literales (4,7,1). OK en 2 configs (cc -O2 base +
  ASAN+UBSan sin diagnosticos). Suite completa 193/193; make -C port
  all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO — combat.c ya tiene el
  hook effect_total_frame con fallback 0 y main.c (COORD) lo cablea a
  skhit_frame; effectstate_total_frame 0x66b58 queda disponible para
  cuando COORD decida cablearla (la tabla 0x7f360 slot 0x79d88 es el
  mismo modelo de datos).

## u-BM5.81 (2026-12-17) — cluster HUD de combate (contract_combate §5 + §6.4, 5 fns)

- Port 1:1 (trazado capstone fresco insn a insn, fase0_dis) de las 5
  funciones FALTANTES del sub-bloque "draws de gamePlayingPaint":
  drawDamagePrint 0x467c8, drawCriticalPrint 0x48c50, drawGrenade
  0x4b5a8 y drawMissile 0x4b620 en port/src/hud.{h,c} (hud_draw_
  damage_print / hud_draw_critical_print / hud_draw_grenade /
  hud_draw_missile + HudCombatDrawEnv con hooks GRP_SetScale 0x69240,
  GRP_SetAlpha 0x69230, GRP_SetColor 0x69228, setShake 0x48124,
  createParticleObject 0x67b50, drawImageNumber 0x6084c,
  GRP_DrawSubImage 0x69618, GRP_DrawSubImageEX 0x69668, GRP_DrawImage
  0x6964a, GRP_DrawImageEX 0x69736) y getElementDamageType 0x47698 en
  port/src/combat.{h,c} (combat_get_element_damage_type). Bloque
  COMBATE/SKILLS: 76/100 portadas (SUBSISTEMAS.md actualizado, TOTAL
  680).
- ERRATAS contract_combate.md (9 + 1, verificadas con capstone fresco
  y literales GOT resueltos con pyelftools crudo + globals.md):
  §5.0 (1) pool de damagePrint = *(0x7996c) = 0x11009c (no 0x79eb0);
  (2) grenadeSlot = *(0x799ac) = 0x10feec (no 0x79eac; globals.md 1722
  confirma); (3) pool de missile = *(0x79a38) (no 0x79a34, que es el
  toast timer quest 0x110afe); (4) directPoint = *(0x7935c) = 0x1119fc
  (no 0x79358, que es un gate u8 0x106739; globals.md 1751 confirma);
  (5) 0x69240 es GRP_SetScale, no "SetAlphaTable". §5.1 (6) los casos
  12/13 del switch uhi @0x46812 son SetColor(0xe8bb00/0x12c709) +
  bloque comun (tabla -> 0x468e6/0x468ea), NO el bloque numero +
  recorte; ese bloque son los casos 14/15; (7) los casos 2 y 4 son
  IDENTICOS (mismos args, no "args sp distintos"); (8) caso 0: la
  mutacion rec[4] -= 6 es PERSISTENTE (strh) pero el draw usa la y
  ORIGINAL leida antes (verificado con doble call en el golden); (9)
  caso 9: la cruz es DIAGONAL (4 sub-imagenes en (x±ox, y±ox) con
  srcx 0/0xc/0x18/0x25), no ortogonal. §5.2 (10) drawCriticalPrint:
  el -0x2d y el -6*scale van sobre la Y (no la X), el icono es
  *(combat_imgs) SIN indice (no *(img+scale*2)) y SOLO dibuja records
  con tipo == 0 (bne @0x48c7e). §6.4 (11) getElementDamageType: el
  signo esta INVERTIDO respecto al contrato — el asm prueba dX > 0
  estricto (d1>0->3, d3>0->1, d2>0->4, d4>0->2; d==0->0), no dX < 0.
- Nota de modelado: las tablas de handles de imagen del ARM son slots
  de 4 B (ldr [base, off]); en el port HudCombatDrawEnv las modela
  como arrays de punteros con stride natural (const void *const *,
  slot = off/4), convencion ya usada en popupdraw.h. Evita loads
  misaligned que UBSan rechaza y solapa de slots de 4 B con punteros
  de 8 B.
- Golden: tests/hudcombat_golden.c (driver stdin: dm/cm/gr/ms/cell/
  scroll/gcnt/pi/ci/ei/ed/call d|c|g|m; hooks emiten SC/A/C/SH/P/N/SI/
  SX/I/X/ED; stubs de enlazado openimgs/audio) + tests/hudcombat_
  test.py (espejo Python INDEPENDIENTE insn a insn): 10 casos —
  colores (tipos 1/5/6/10-13 + skip 3/fuera de rango), caso 0 (escala
  por rec[6], alpha, mutacion persistente con doble call), casos
  2/4/7, caso 8 (idx 7->1..4->4, >3 y <=3), caso 9 (cruz diagonal con
  skip impar, ox negativo), casos 14/15 (numero x-0xf + recorte SX),
  critical (sub 9 shake+particula con coords crudas, scale>6 alpha
  0x96 repetida tras SetScale(5), tipo!=0 skip), grenade (gates,
  frame = gcnt%3 con contador negativo modulo C, scroll ldrsh), missile
  (skip id==-0x64, celda via tile, srcx por ctype, y-0x12) y elemento
  (signo > 0 estricto con d==0, mapeo cruzado, gates elem 0/5/-128/
  0x101). OK en 2 configs (cc -O2 base + ASAN+UBSan sin diagnosticos;
  los pokes del driver usan stores alineados). Suite completa 194/194;
  make -C port all 0 warnings. pycodestyle OK.
- Leccion de la iteracion del golden: atoi() en el driver trunca
  literales "0xff"/"0x38" (parse base 10) y hacia que el espejo y el
  binario divergieran solo en casos con literales hex; TODOS los
  campos numericos del driver se parsean con strtol(tok(), 0, 0) en
  locales (ademas el orden de evaluacion de argumentos de C no es
  especificado: tok() inline en la llamada consume tokens en orden
  indefinido).
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-BM5.82 (2026-12-17) — clúster granada + arma actual (contract_combate §14, 2 fns)

- Port 1:1 (trazado capstone fresco insn a insn, fase0_dis) de las 2
  funciones del sub-bloque §14: updateGrenade 0x525ec en
  port/src/combat.{h,c} (combat_update_grenade + CombatGrenadeEnv con
  hooks setShake 0x48124, getEffectTotalFrame 0x60ee4,
  createEffectObject 0x67a44, hitTargetByLauncher 0x47b56, getRandom
  0x60990) y getCurrentWeaponType 0x5b338 (combat_get_current_weapon_
  type + CombatWTypeEnv con hooks weaponStyle 0x638c0, freeAttack,
  setWeaponIndex, loadAttack 0x66ebc). Bloque COMBATE/SKILLS: 78/100
  portadas (SUBSISTEMAS.md actualizado, TOTAL 682).
- ERRATAS contract_combate.md §14 (6, verificadas con capstone fresco
  y literales GOT resueltos con pyelftools crudo + anchor 0x79eb4 +
  globals.md): §14.0 (1) equipItemInven = *(0x795c0) = 0x11e872 (no
  0x79ea8); (2) currentWeaponType = *(0x799a4) = 0x7d040 (no 0x79ec4);
  heroID = *(0x794a4) = 0x11c5a1. §14.1 (3) el primer argumento de
  closeUnitBetweenPoint en el fallback es la x de la granada (sub[2]
  es el 5º arg, no el 1º); (4) los deltas del avance se multiplican
  con signo (s8)rec[4]/(s8)rec[5] (no u8); (5) el re-target sin
  target usa getTargetDirection(x+0xf, y+0xf, sub[2], sub[4]) — el
  contrato omitia el fallback cuando target == 0. §14.2 (6) la rama
  s1 == 2 devuelve 2 SIN mirar style2 (el contrato inventaba
  "style2 in {2,3} -> 4") y style2 == 3 devuelve 0 (no estaba en el
  contrato); la combinacion real: tX<0 -> 0xff; s1==-1 -> 0xff;
  s1==2 -> 2; style2==3 -> 0; s1 in {0,1} -> a2==0xff ? s1 :
  (s1==1 ? 4 : (style2==1 ? 4 : 3)); resto -> 0xff.
- Nota de modelado: los slots de 4 B del record de granada (0x24 B)
  que en ARM guardan punteros a unidad (+0x18 target historico,
  +0x1c target fijo) se modelan en el port como u32 1-based (0 =
  null) resueltos con env->units[slot-1]; punteros de 8 B solaparian
  campos del record. Convencion ya usada en u-BM5.81 para imagenes.
- BUG REAL corregido en helper ya portado: skill_get_target_direction
  0x60da2 (skill.c) usaba desplazamiento ARITMETICO para la rama
  x2 == x1, pero el asm usa lsrs (LOGICO): con dy < 0 y x2 == x1 el
  binario devuelve 4 y el port devolvia -4 ((dy>>31)<<2). Corregido
  (return (dy < 0) ? 4 : 0) y espejo actualizado en tests/skill_test.
  Detectado por el trazado insn a insn de la unidad, no por la suite
  (el caso no estaba cubierto).
- Golden: tests/grenadewtype_golden.c (driver stdin: gr/unit/ut2/
  count2/tgt18/tgt1c/dy/eq/it/cur/hero/st/call g|w/dump/tmp/lbc; los
  tgt18/tgt1c escriben u32 slot+1; hooks emiten SH/ETF/CEO/HTL/R y
  F/S/L/TX/TY/REC/TGT/WT/LBC; stubs openimgs/audio) + tests/
  grenadewtype_test.py (espejo Python INDEPENDIENTE insn a insn):
  7 casos — granada-hit (explota por tabla 2 con skip de status 4,
  orden exacto de hooks, record liberado, lbc = 1), granada-timer
  (0x1e vs 0x1f, unidad muerta saltada), granada-target (+0x1c con
  target muerto limpiado a 0 y fallback al barrido de caja),
  granada-avance (historial +0x12/+0x14, desplazamiento con signo y
  directions, re-target con y sin target + rand), granada-inactiva,
  arma-estilos (8 combinaciones del mapeo incluidas las erratas) y
  arma-update (free old + set + load con old >= 0; old < 0 sin
  free; igual sin recarga). OK en 2 configs (cc -O2 base +
  ASAN+UBSan sin diagnosticos). Suite completa 195/195; make -C port
  all 0 warnings. pycodestyle OK.
- Leccion de la iteracion del golden (refuerzo de la de u-BM5.81):
  el orden de evaluacion no especificado de C tambien aplica a la
  ASIGNACION compuesta dirs[atoi(tok())] = atoi(tok()) (el binario
  consumia los tokens en orden inverso al esperado) y atoi() volvio
  a truncar "0xff" en cur; REGLA: en drivers C, SIEMPRE strtol(tok(),
  0, 0) en locales con nombre, nunca tok() inline en expresiones con
  mas de una lectura.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-BM5.89 (2026-12-17) — updateAllSkillObject (contract_combate §8.1, 1 fn)

- updateAllSkillObject @0x6b990 (0xca B, 0x6b990..0x6ba5a) portado en
  skill.c/skill.h como `skill_update_all_objects(const SkillObjEnv
  *env, const SkillFxEnv *fx)` (env SkillObjEnv + SkillFxEnv porque
  updateSkill @0x57bc4 = port real skill_update_skill). Slots GOT
  verificados con words crudos (anchor r5 = 0x6b99c + 0xe518 =
  0x79eb4): contador *(0x79e40) -> 0x1e8a38 (active_count),
  m_pstSkill *(0x79e3c) -> 0x1e8a3c (counts), flag *(0x79e44) ->
  0x1e8a37 (flag_byte) — los tres ya eran campos de SkillObjEnv.
- Errata §8.1 (1): el compact NO pone NULL — @0x6ba46-4c almacena el
  INDICE i (str r1,[r3] con r1 = i) en m_pstSkill[i] y hace
  contador--. El slot queda con el entero i como valor crudo.
- Estructura 1:1: (1) tick con bound = contador VIVO re-leido en
  CADA chequeo (@0x6b9d4-6 a [sp]); slot NULL -> RETURN de la funcion
  entera (beq @0x6b9ae, ni sort ni compact); rec[0x28]++ y
  updateSkill(rec) (bl 0x57bc4); si rec[0x28] >= rec[0x2c] ->
  rec[0] = -1 (rsbs @0x6b9c8) y flag = 1. (2) flag == 0 -> return; si
  no flag = 0. (3) sort: burbujeo estable ascendente por rec[0] con
  bound = el ULTIMO contador vivo del tick ([sp], NO el snapshot);
  swap si rec_i[0] < rec_j[0] re-leyendo el slot i en cada paso
  (@0x6ba12-20). (4) compact con bound = SNAPSHOT del contador al
  inicio ([sp+4] @0x6ba52), con contador-- vivo (@0x6ba46-4c).
- Hallazgo de anchura de host: SkillObjEnv.counts es u32 (ABI
  congelado por main.c:3800, cast (unsigned int *)) y trunca
  punteros de 64 bits — el slot deref de updateAllSkillObject exige
  vista puntero. Solucion SIN tocar main.c (COORD): nuevo campo
  opcional SkillObjEnv.pst (unsigned char **, vista puntero de
  m_pstSkill); skill_create_object lo mantiene si no es NULL y
  skill_update_all_objects lo exige (guard neutral). counts u32
  conserva el comportamiento previo en drivers skobj/skilleffect.
- Golden: tests/updateallskill_golden.c (driver stdin: mk/cnt/flag/
  slot/rec/upd/dump; hook CSE = createSkillEffect via updateSkill con
  SkillFxEnv minimo — pool/moving_tbl/tbl0x12/skill_data NULL ->
  solo el hook es observable; slots con "p<i>" = puntero al record i,
  0 = NULL, entero = valor crudo) + tests/updateallskill_test.py
  (espejo Python INDEPENDIENTE con la semantica exacta: bound vivo
  por chequeo, retorno total con slot NULL, sort estable con bound
  del ultimo tick, compact con snapshot e indice): 6 casos —
  tick_normal, frame_fin (muerte por cnt >= dur), slot_null_corta
  (return total con flag pre-puesto), flag_en_0_no_sort, sort_estable
  (2 muertos preservan orden relativo) y compact_snapshot (2 muertos,
  contador-- doble con bound snapshot). OK en 2 configs (cc -O2 base
  + ASAN+UBSan sin diagnosticos). Suite completa 201/201; make -C
  port all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-BM5.88 (2026-12-17) — callBossReadyAttackEffect (contract_combate §10.1, 1 fn)

- Port 1:1 (trazado capstone fresco insn a insn, 0x5caa0..0x5cb2e,
  0x8e B) en port/src/boss.{h,c}: boss_call_ready_attack_effect con
  env nuevo BossReadyFxEnv (boss_skill_num **(0x79c7c)→0x11c444, fase
  *(0x79c80) como puntero vivo, hooks createEffectObject 0x66c64 /
  effectTotalFrame 0x66b58). getBossDataValue vía port real
  boss_data_value (bossanim.c, u177/B-F) con boss_id = (s16)boss[2].
  Bloque COMBATE/SKILLS: 93/100 portadas (las 7 filas de beams/lasers
  §1.5-1.9 corregidas como duplicadas stale de EFECTOS — effectobj.c
  B-M5.6/B-M5.7/B-M5.8); TOTAL 706 (SUBSISTEMAS.md actualizado).
- Anchor verificado con word crudo: 0x5caac + 0x1d1d0 = 0x79c7c
  (bossSkillNum, doble deref). Orden asm confirmado: getBossDataValue
  PRIMERO (bl 0x5becc @0x5cab4), después el check (s16)boss[2] ==
  0x72 (bne @0x5cabe); en la rama 0x23 el total se pide ANTES de
  y += 0x3c (@0x5cae0/0x5cae4) y en la 0x24 antes de x -= 0x3c /
  y -= 0x73 (@0x5cb12/0x5cb16-1a). Conforme al contrato §10.1 (el
  QUIRK de offsets ya estaba bien documentado).
- Golden: tests/bossready_golden.c (driver stdin: skn/ph/ub/uw/call b/
  hnd/etf/dump; hooks ETF/CEO) + tests/bossready_test.py (espejo
  Python INDEPENDIENTE que parsea boss_data de bossanim_tables.h y
  replica boss_data_value 1:1, incluido el clamp de fase > 2 a 0 del
  port): 4 casos — ready-0x23 (fase 0, skn 12, arg2 1 vs 2 vs skn
  distinto), ready-0x24 (skn 13, arg2 5/2/1), ready-no (boss 0x71/
  0x60/0x6f sin efecto) y ready-fases (fase 1 y fase 5 → clamp a 0).
  OK en 2 configs (cc -O2 base + ASAN+UBSan sin diagnósticos). Suite
  completa 200/200; make -C port all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO (hook en BossReadyFxEnv).

## u-BM5.87 (2026-12-17) — skill effects de combate (contract_combate §7.1/§7.2, 2 fns)

- Alcance: del clúster §7 (5 fns ENTENDIDO), setSkillAffectedBuff
  0x57838 / setSkillAllAffectedBuff 0x57958 / setSkillBuff 0x57b18 ya
  estaban portadas (combat_set_skill_*_buff, u-BM5.79 — filas stale);
  se portan las 2 creadoras en port/src/combat.{h,c}:
  createSkillScreenEffect 0x56ad8 (combat_create_skill_screen_effect)
  y createSkillEffect 0x56b5c (combat_create_skill_effect), con env
  nuevo CombatSkillFxEnv (10 tablas: fx_* 0x79bd4..0x79be8 y
  frame/type/moving/hit/view 0x79bec..0x79bfc; skipMakeEffect vía port
  real effectstate_skip_make_effect con EffectState*; hooks
  setScreenEffect 0x67904 / createEffectObject 0x66c64 /
  effectTotalFrame 0x66b58 — deuda A5). Bloque COMBATE/SKILLS: 85/100
  portadas; TOTAL 698 (SUBSISTEMAS.md actualizado).
- Anchors verificados con words crudos: §7.1 r4 = 0x56ae4 + 0x233d0 =
  0x79eb4, slots 0x79bd4/0x79bd8/0x79bdc/0x79be0/0x79be4/0x79be8 (lits
  0xfffffd20..0xfffffd34, pool 0x56b40); §7.2 r6 = 0x56b82 + 0x23332 =
  0x79eb4, slots 0x79bec..0x79bfc (lits 0xfffffd38..0xfffffd48, pool
  0x56c7c). Tamaños reales: createSkillScreenEffect 0xc4 B
  (0x56ad8..0x56b3c) y createSkillEffect 0x11e B (0x56b5c..0x56c78,
  mucho menor que sugería el contrato).
- Erratas/notas de trazado sobre §7: (1) setScreenEffect se llama con
  r0 = 0 y r1 = 0 (2 primeros args a 0, el contrato no los menciona;
  firma real screenfx.h: tipo, modo, color, nivel, duración);
  (2) color = fx_color_set[(s8)fx_color_tbl[fila*5+f]] — el índice
  sale del byte de COLOR_DATA y entra al colorSet (el contrato lo
  describía al revés); (3) un byte de start < 0 hace RETURN de TODA
  createSkillScreenEffect (bmi @0x56af8 → pop), no solo de la fila;
  (4) gates §7.2 verificados: tipo 0x7b exige bit0 de unit[0xc] EN 0
  (bmi @0x56bda salta) y tipo 0x7c lo exige EN 1 (bpl @0x56be8 salta)
  — condiciones OPUESTAS; (5) dur = (s16)hit_data[skill*9] -
  (s8)frame_data[...] para moving <= 1, effectTotalFrame(tipo) para
  moving > 1; (6) handle < 0 corta el bucle (blt @0x56c38), bit0 de
  moving_data impide el store, contador cnt = (cnt == 9) ? 1 :
  (u8)(cnt+1) con store en unit + (cnt+0xc)*4 + 4 y unit[0x30] = cnt;
  (7) skills 3/0x14 resetean el contador ANTES del bucle.
- Golden: tests/skillfx_golden.c (driver stdin: fxb/tyb/mvb/vwb/hit/
  srow/sst/cidx/cset/alpha/ftot/skip/hnd/etf/ub/uw/call se|ce/dump;
  hooks SE/CEO/ETF; skipMakeEffect = port real) + tests/skillfx_test.py
  (espejo Python INDEPENDIENTE con la semántica EXACTA de
  skipMakeEffect @0x56a9c: última entrada con id que gane, frame ==
  entry[3] -> 0, si no (frame != entry[2]) != 0, sin match -> 0): 6
  casos — screen-hit (acierto/fallo de skill y frame/abort por
  terminador), ce-basico (dur = hit - f, store unit+0x34), ce-wrap9
  (wrap 9->1, f < 0 corta), ce-skip (unit[0xd] gate),
  ce-gates (0x7b/0x7c + ETF + bit0 de moving) y ce-neg-reset (handle
  < 0 corta, reset 3/0x14). OK en 2 configs (cc -O2 base + ASAN+UBSan
  sin diagnósticos). Los SRCS de 6 goldens previos que compilan
  combat.c añaden effectstate.c (nueva dependencia de enlace).
  Suite completa 199/199; make -C port all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO (sigue como hook).

## u-BM5.86 (2026-12-17) — clúster shake/halo/alpha de unidad (contract_combate §13, 2 fns)

- Hallazgo de alcance: de las 4 funciones del §13, updateShake 0x48fa8
  y resetCutSceneAlphaEffect 0x466a4 YA estaban portadas (screenfx.c
  u83 CONFORME tras auditoría u-BM5.29; effectstate.c u84 con slots
  0x794f0/0x79480 — la duda "0x795F0??" del contrato §13.4 queda
  resuelta: 0x466ac + 0x32e44 = 0x794f0 y 0x466b4 + 0x32dcc = 0x79480,
  sin tocar el port). La unidad porta las 2 restantes en
  port/src/combat.{h,c}: drawUnitHalo 0x46eb8
  (combat_draw_unit_halo) y drawAlphaUnit 0x5ca54
  (combat_draw_alpha_unit), con env nuevo CombatUnitDrawEnv
  (game_counter doble deref **(0x79250)→0x1ea100, combat_imgs
  *(0x79968)→0x11c62c, scroll board+0x519e/0x51a0, hooks SetAlpha
  0x69230 / DrawImageEX 0x69736 / drawUnit 0x5c83c — portado en
  main.c, llega como hook). Bloque UNIDADES/PROGRESION: 75/117
  portadas; TOTAL 696 (SUBSISTEMAS.md actualizado).
- Anchors verificados con words crudos (la pool de updateShake está en
  0x48fec, tras el bx lr): 0x48fae + 0x30a12 = 0x799c0 (shakeDelay),
  0x48fbc + 0x303e0 = 0x7939c (shakeFlag), 0x48fd4 + 0x309e8 = 0x799bc
  (shakeTime); drawUnitHalo: 0x46ed4 + 0x3096c = 0x77840 (tabla de
  halos), 0x46ee2 + 0x3236e = 0x79250, 0x46f1a + 0x32a4e = 0x79968;
  drawAlphaUnit: 0x5ca74 + 0x1c9ac = 0x79420 (fieldMap), offsets
  0x519e/0x51a0 (scrollX/scrollY). QUIRK §13.1 RESUELTO: la condición
  de fin de updateShake es (s8)(shakeTime - 1) < 0 (lsls 0x18 + bpl
  sobre el valor YA decrementado, @0x48fde-0x48fe0).
- Erratas de trazado sobre §13.2 (5): (1) img =
  combat_imgs[tipo + 6], NO "(idx+6)" — el +6 suma sobre el VALOR de
  la tabla (adds r4,#6 @0x46ee8), no sobre el índice del tipo;
  (2) GRP_SetAlpha es de 1 arg (el contrato decía "(alpha, 200)": r1
  en el bl es el 10*t residual, el prototipo real grp.h es
  grp_set_alpha(int)); (3) DrawImageEX es (img, x, y, 4, 7, 1), no
  "(x, y, img, ...)"; (4) el tipo 0x68 (idx 0x15) SÍ dibuja —
  tabla[0x15] = 0x00, img = combat_imgs[6]; el contrato decía "no
  dibuja" (el -1 real de la tabla está en idx 4 = tipo 0x57);
  (5) el pulso usa comparación CON signo (bgt): t < 0 cae en la rama
  alpha = 10*t + 0x64 (puede dar alpha negativo, fiel al binario).
  Tabla de halos ELF 0x77840 (22 bytes): {0,4,2,3,-1,2,0,2,0,2,0,2,
  0,2,0,2,0,2,0,2,4,0}. drawAlphaUnit §13.3 conforme al contrato ya
  corregido en u-BM5.53b (drawUnit de 4 args, r3 = -1).
- Golden: tests/unitdraw_golden.c (driver stdin: gc/img/sx/sy/ub/uw/
  call halo|alpha/dump; hooks SA/DIEX/DU — DU emite u[0xc9] para
  verificar el orden 3-dentro/0-fuera) + tests/unitdraw_test.py
  (espejo Python INDEPENDIENTE con % estilo C trunc): 6 casos —
  halo-pulso-bajo (t<=9, dos tipos), halo-pulso-alto (t>9 y t
  negativo -128%20=-8), halo-sin (tipo 0x57 y fuera de rango
  0x52/0x69), halo-tipo-0x68 (SÍ dibuja), alpha-unit (scroll s16) y
  alpha-unit-neg (scroll negativo). OK en 2 configs (cc -O2 base +
  ASAN+UBSan sin diagnósticos). Suite completa 198/198; make -C port
  all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-BM5.85 (2026-12-17) — clúster unidades en campo (contract_combate §12, 5 fns)

- Port 1:1 (trazado capstone fresco insn a insn) de las 5 funciones
  del sub-bloque §12 en port/src/unitpool.{h,c}:
  checkAndRemoveWarUnitToTarget 0x47088
  (unitpool_check_and_remove_war_unit_to_target), clearUnitPosition
  0x23624 (unitpool_clear_unit_position), closeUnitBetweenO 0x47b22 y
  closeUnitBetweenUP 0x47cd0 (unitpool_close_unit_between_o/_up: una
  sola implementación, dos símbolos) y destroyMonster 0x49338
  (unitpool_destroy_monster). Hook nuevo en UnitPoolEnv:
  return_unit_to_pool @0x46d64 (fn de 92 B sin port); setUnitStatus
  usa el port real (unit_set_status). Bloque UNIDADES/PROGRESION:
  73/117 portadas; TOTAL 694 (SUBSISTEMAS.md actualizado).
- Anchors verificados con words crudos: 0x47092 + 0x32432 = 0x794c4
  (unitIndexCount) y 0x4709e + 0x3227a = 0x79318 (unitIndex);
  0x49344 + 0x2ffd4 = 0x79318 y 0x49348 + 0x3017c = 0x794c4;
  clearUnitPosition sin GOT (0x5155 filas / 0x5156 cols / 0x472c
  buffer, avance 0x33/fila). Cuerpos de closeUnitBetweenO/UP
  idénticos byte a byte (verificado con raw bytes) — alias histórico.
- Confirmaciones/erratas de trazado: (1) QUIRK §12.2 CONFIRMADO — el
  bucle exterior corre DOS veces (r2 = 2, segunda pasada idéntica
  sobre el mismo buffer, las filas se leen UNA vez en ip y las
  columnas por fila); (2) §12.5 arg1 sin uso CONFIRMADO (r0 no se
  toca en el binario); (3) destroyMonster recorre las entradas
  1..count-1 de la lista tipo 1 con lectura post-incremento desde
  unitIndex+0xa4 (la entrada 0 no se toca); (4) slots de unit_index
  como ÍNDICES en el host (convención addNewUnit ya documentada).
- Golden: tests/fieldunits_golden.c (driver stdin: cnt/ent/uw/ub/
  rows/cols/cell/call c|p|o|u|m/dump; RET emite returnUnitToPool;
  setUnitStatus observable vía dump +0x96/+0xac) +
  tests/fieldunits_test.py (espejo Python INDEPENDIENTE): 4 casos —
  check-remove (RET en orden + contador a 0 + idempotente),
  clear-position (dos pasadas idempotentes), close-between (dentro/
  fuera/borde exacto/radio 0) y destroy-monster (entrada 0 intacta,
  contadores 0/1 sin efecto, arg ignorado). OK en 2 configs (cc -O2
  base + ASAN+UBSan sin diagnósticos). Suite completa 197/197;
  make -C port all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-BM5.84 (2026-12-17) — drawSkillSimpleInfo (contract_combate §3, 1 fn)

- Port 1:1 (trazado capstone fresco insn a insn, 0x32da4..0x333f8
  completo) de drawSkillSimpleInfo en port/src/blade.{h,c}:
  blade_info_draw_skill_simple_info(env, x, y, skill_idx), reusando
  BladeInfoEnv (campos nuevos: add_skill_lvl 0x797ec, my_skill_lvl
  0x795ec, active_detail 0x797f0, passive_detail 0x797f8,
  skill_korean_name 0x79790, skill_front_exp 0x797f4, unit_index0
  0x79318 (doble deref: heroVal = *(s16*)(*cell + 0x90)) y locale2
  0x79de8; hooks nuevos: draw_button_info_window2 0x29cf0,
  gl_draw_string 0x6c414, get_active_skill_detail_index 0x569b8,
  get_passive_skill_detail_index 0x569e0). Bloque COMBATE/SKILLS:
  83/100 portadas; BOSS 13/13 (filas stale corregidas);
  TOTAL 689 (SUBSISTEMAS.md actualizado).
- Anchor GOT: r6 = lit 0x470fc + 0x32db8 = 0x79eb4 ✓; pool activo
  0x33090..0x330e4 + pool final 0x333c0..0x333f7 (el tramo
  0x330e8..0x33300 es CODIGO). Los 10 fmt de rodata nuevos
  (0x75bbd/0x75e46/0x75e4d/0x76017/0x76027/0x76032/0x7603c/0x76049/
  0x7604e/0x76056/0x7605c) verificados byte a byte contra el ELF.
- ERRATAS contract_combate.md §3 (7, por trazado fresco): (1) paso 6:
  el titulo usa el nivel CRUDO (ldrsb mySkillLevel[skillIdx]); lvlEff
  (lvl?lvl:1) se computa en 0x32eb4 DESPUES del titulo y su primer uso
  es la fila MP; (2) paso 6: drawSimpleText del titulo recibe [sp+8] =
  0xffffff (lit @0x330a0), no 0; (3) paso 7: la fila de nivel tambien
  usa el nivel CRUDO (s8), no lvlEff; (4) pasos 9 y 12: el selector de
  formula ACTIVA de AMBAS explicaciones es (s16)rec[+4] (SKILL_DATA,
  ldrsh @0x32fca y @0x332da), NO det[+4] de ACTIVE detail; (5) pasos 7
  y 12: los checks de locale leen el byte bajo de *(0x79de8) (var
  @0x1d6414, ldr @0x32ed4 y @0x33228), NO game_locale 0x793e8; (6)
  paso 12: lvl+1 se trunca a u8 (0x3321c) y a s8 (0x3327e) antes de
  usarse (el titulo del siguiente nivel usa lvl+1 crudo); (7) pasos 9
  y 12: el sprintf de la explicacion recibe DOS args en las ramas
  activa sel!=0 (r2 = idiv, r3 = lvl*det[6]+det[8]) y pasiva en rango
  0x58..0x60 (r2 = lvl*b[1]+b[2], r3 = lvl*b[3]+b[4]); un solo arg en
  las otras (r3 = sobrante). QUIRK §3.1-4 confirmado: la id del icono
  es (s16)rec[0] (campo tipo; activas -> icono 0); paso 11 confirmado:
  rec[0x14] = skill requerido y rec[0x16] = su nivel (fila
  KEY_STR_110 roja si mySkillLevel[req] < req); paso 10 confirmado:
  KEY_STR_109 solo con lvl==0, roja si rec[0x12] > heroVal.
- Golden: tests/bladeinfo_golden.c extendido (driver stdin: + asl/
  msl/skr/ad/pd/ui/lb/gad/gpd y call s <x> <y> <skill_idx>; hooks
  emiten BIW/GLS/GAD/GPD; textos de tabla KN<i>/FEX<i>) +
  tests/bladeinfo_test.py (espejo Python INDEPENDIENTE): 6 casos
  nuevos — skillinfo-activa-add (formula B, KEY_STR_110, MP +
  MP-next), skillinfo-activa-max (nivel maximo, formula A, req_skill
  -1), skillinfo-nivel0 (KEY_STR_109 roja/blanca, lvlEff=1),
  skillinfo-pasiva-rango (0x58..0x60 con b[4] negativo), 
  skillinfo-pasiva-fuera (formula corta) y skillinfo-lb2 (fmts
  locale 2 + nivel negativo s8). OK en 2 configs (cc -O2 base +
  ASAN+UBSan sin diagnosticos). Suite completa 196/196; make -C port
  all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-BM5.83 (2026-12-17) — clúster menú blade / skill-info (contract_combate §2, 4 fns)

- Port 1:1 (trazado capstone fresco insn a insn re-hecho sobre el
  contrato u153) de las 4 funciones del sub-bloque §2 en
  port/src/blade.{h,c}: checkRegistQuickSlotSkill 0x29974
  (blade_info_check_regist_quickslot_skill), drawBladeSimpleInfo
  0x32810 (blade_info_draw_blade_simple_info + BladeInfoEnv),
  bladeSimpleInfoKey 0x32c9c y bladeSimpleInfoTouch 0x32d48. Bloque
  COMBATE/SKILLS: 82/100 portadas (SUBSISTEMAS.md actualizado, TOTAL
  686).
- Verificación de GOT: la tabla de punteros del draw vive en el pool
  0x32b84 (r6 = lit 0x47698 + 0x3281c = 0x79eb4, la base habitual);
  todos los slots del contrato §2.0 confirmados con words crudos
  (0x796f0/0x79210/0x795bc/0x792d4/0x795cc/0x797dc/0x793e8/0x79568/
  0x7922c/0x79550/0x7958c/0x797e0/0x797e4/0x797e8/0x79200/0x79254/
  0x79258/0x79590/0x796fc/0x795c4). El literal 0x276 del icono NO es
  un slot: es el offset de sub-imagen (patron identico al blade
  gauge de drawQuickSlot: srcoff = idx*0x12 + 0x276). Los 19 fmt de
  rodata (0x75d7e..0x7600b) verificados byte a byte contra el ELF.
- ERRATAS contract_combate.md §2 (4, por trazado fresco): §2.2 (1)
  paso 8: solo v0 (KEY_STR_160 / getBladeDataValue(idx,0)) se divide
  por 0xa (UNA unica blx __aeabi_idiv); v1 (KEY_STR_161) va RAW — el
  contrato decia "ambos divididos por 10"; (2) paso 9: el color
  0xfee86d ([sp+8]) se pasa en AMBAS ramas de la fila y=0x9a (locale
  2 y resto; r3 = 0xf0 en ambas) — el contrato asignaba 0xf0 a la
  rama resto; (3) paso 10: skillId2 > 5 (unsigned) NO deja la fila
  y=0xae vacia: cae al drawSimpleText comun con el tmpBuffer SIN
  limpiar (redibuja el texto previo de la fila y=0x9a o y=0x86); (4)
  paso 11: la fila peso tiene [sp]=3 y [sp+4]=2 (el contrato decia
  "sp[0]=2") y el 7º arg es el word literal 0x4348b (igual en ambas
  apariciones). Quirks §2.3 confirmados: bladePoints con stride 4
  (pts[idx*4] += 1 con idx extendido con signo) y gate lvl > 1 (con
  lvl <= 1 NO hay play); quirk §2.2 confirmado: la id del icono se
  lee de SKILL_DATA+0x1a FIJA (no depende de idx).
- Nota de orden: los hooks dentro de sprintf se secuencian en locals
  con el orden EXACTO del asm (getLocalizedString antes que
  getBladeDataValue, etc.); el orden de evaluacion de argumentos de
  C no es especificado y el golden compara la secuencia de hooks.
- Golden: tests/bladeinfo_golden.c (driver stdin: si/si2/bkey/kc/lv/
  pt/qs/sum/sd/loc/cx/sh/icon/gp/bd/bs/cpr/rtp/tev/call r|d|k|t/
  dump; hooks emiten FT/DI/SI/SC/TX/TH/LOC/BDV/BSV/PT/PLAY/RTP/CPR;
  stubs openimgs/audio) + tests/bladeinfo_test.py (espejo Python
  INDEPENDIENTE): 6 casos — quickslot-regist (match tipo 3, sin
  match, tipo distinto), draw-base (locale!=2 con bits 0x1b/0x24 y
  doble call para el tmp persistente), draw-locale2 (fmts
  alternativos + skill directo + skillId2 = 6 con tmp previo),
  draw-lvl-alto (KEY_STR_170 color 0x878181), key (cerrar 0x30/
  -0x10, seleccionar idx2==3, subir nivel con stride 4, gates) y
  touch (press gate, rect dentro/fuera). OK en 2 configs (cc -O2
  base + ASAN+UBSan sin diagnosticos). Suite completa 196/196;
  make -C port all 0 warnings. pycodestyle OK.
- Deuda A5 (getEffectTotalFrame): SIN CAMBIO.

## u-D1 (DELTA) — drawPublishLogo @0x2a4e8 portado 1:1 + golden + fix getProcessTime (jornada continua, rev. 8)

- **Port**: `draw_publish_logo` en port/src/boot.c (drawPublishLogo
  @0x2a4e8..0x2a7c8, Ghidra 0x3a4e8; pool 0x2a7c8..0x2a7ec). Trazado
  insn a insn re-verificado contra el ELF (0x2a4e8/0x2a524/0x2a660/
  0x2a77a-0x2a7c8) y portado 1:1: fill blanco incondicional
  (SetColor 0xffffff lit @0x2a7c8 + GL_FillRect(0,0,W,H) @0x69370);
  g <= 4 → return; 4 < g <= 0x22 dibuja records T0[g] con
  GRP_DrawSubImage @0x69618 (x = W/2+dx, y = H/2+dy, w/h/srcx/srcy =
  metricas 4*c) y al salir con g == 0x22: setProcessTime @0x61d9c +
  *(u16*)0x11c5ca = 0xff; g > 0x22: mismo loop con SetAlpha((s16)
  alpha) re-armado por iteracion (back-edge 0x2a78e b 0x2a660 — NO
  inocuo: el draw resetea alpha 0xff @0x7dd00), decay elapsed > 0x3e8
  (getProcessTime @0x61db4) con alpha -= 0xf (u16) y salida al valor
  NUEVO <= 0 (cmp/bgt @0x2a7b4-6) con freeTmpImgs @0x6066c +
  setGameStatusGameMenu(4) @0x29eac. Tablas volcadas del binario
  (PT_LOAD va 0x790c4): T0 @0x7ce1c (42 u8, indice {start,count}),
  T1 @0x7ce46 (85 records x3 s8 {c,dx,dy}, termina exacto en
  0x7cf45), T2 @0x7cf45 (25 entries x4 u8 {w,h,srcx,srcy},
  0x7cf45..0x7cfa9; chars 20-24 = wordmark 151x22). Cableado:
  open_paint case 3 → draw_publish_logo (antes caia a
  draw_oddy_arts_logo).
- **CORRECCIONES de documentacion**: §65 de docs/c05_fase2_retrazado.md
  tenia los roles de las 3 tablas ROTADOS (stringData/quads/layout):
  corregido con bloque de errata anexo (T0 = indice u8 ldrb; T1 =
  records {c,dx,dy} s8 ldrsb; T2 = metricas u8 con lsls #2; dx/dy del
  record, NO de quads).
- **BUG REAL corregido (getProcessTime @0x61db4)**: el port devolvia
  "-1 si now >= rec, 0 si no" (booleano); el asm devuelve el ELAPSED
  64-bit (r0 = lo, r1 = hi) saturando la resta negativa a (0,0)
  (asrs r3,r5,#31 + mvns + asrs + ands @0x61dc8-0x61dd0, verificado
  por bytes). Fix: boot_get_process_time devuelve lo del elapsed (0 si
  negativa) + variante boot_get_process_time_ex (par r0:r1 completo,
  consumidor: fase 2 de publish). Sin otros callers (grep port/).
  Espejo combo_test.py ppt actualizado (8 casos se recalculan con la
  formula correcta; comentario §78 corregido). handle_logo (boot.c)
  no usaba la funcion: sin cambio de comportamiento.
- **Golden**: tests/bootpub_test.py (op CLI nueva "bootpub <frames>"
  en main.c, dispatch aditivo junto a bootlogo; boot_golden_run_publish
  en boot.c/boot.h: estado 3 forzado, counter = 0 documentado
  [setGameStatusGameMenu(3) NO resetea counter ni logoStatus], canvas
  480x320, PUB f counter alpha menu chk por frame). Espejo Python
  INDEPENDIENTE con modelo de pixeles propio (fill GL_FillRect y blit
  GL_DrawSubImage src-over sobre logo1.png/logo2.png via PIL, tablas
  volcadas por separado): 76 frames píxel a píxel (f0..f72 fase
  publish completa con reveal progresivo + fade; f73+ estado 4).
  Quirk del desarrollo: T2 tenia 20 entries volcadas en el primer
  intento y el char 20 desbordaba (25 entries reales) — detectado por
  el espejo antes de comparar.
- **Suite**: 231 tests / 0 fallos (corrida completa en /tmp/
  suite_res.log; drivers *_golden.c recompilados a /tmp/ tras el
  reset del sandbox: 140 bins, sa_key_name stub + audio stub +
  --allow-multiple-definition para los drivers con stubs legacy de
  precedencia hook). make -C port all 0 warnings. Matriz
  regenerada: 767 portadas / 724 con golden / 8 REVISAR-CITA (beams,
  falsos positivos conocidos).
- **Estado del push**: commit local en agent/bravo; el push falla
  porque la conexion GitHub del sandbox expiro (403, integration not
  authenticated; request_sign_in sin respuesta 2x). Pendiente de
  reconexion: pushear commit(s) y actualizar AVISOS del cuartel.
- Siguiente unidad en cola: _INIT_0 @0x22fd4 (Fase 2 [C05]).

## u-D2 (DELTA) — _INIT_0 @0x22fd4 portado 1:1 + golden bootinit0 + correcciones doc (jornada continua, rev. 8)

- **Port**: `boot_init_tip_index()` + `boot_get_tip_index()` en port/src/boot.c
  (seccion "_INIT_0 @0x22fd4"): global static `g_tip_index` = byte @0x1066e8
  (GOT slot 0x79404; lit 0x56422 + pc crudo insn+4 0x22fe2, SIN alinear —
  leccion confirmada; la doc contract_combate §1692 lo lista como "myGEM" por
  via distinta: ahi 0x79400 es myGEM, 0x79404 es este byte). Semantica asm
  (0x22fd4..0x22fe4): push {r3,lr}; movs r0,#0x42; bl 0x6baf4 (getRandom);
  strb r0 -> *(u8*)0x1066e8; pop. En el original corre al cargar la .so
  (.init_array[0] = 0x22fd5); el port lo llama al inicio de boot_init
  (adaptacion documentada) y el op CLI `bootinit0` lo invoca directo.
  Consumidor: drawLoadStatus @0x32a00 usa el byte como INDICE de strtable
  para el tip de la pantalla de carga.
- **Correcciones doc**: la nota previa "el indice 0x1066e8: siempre 0" era
  FALSA — getRandom(0x42) devuelve un indice aleatorio en [0, 0x42) que
  varia por reloj (verificado: 40 y 58 en segundos distintos, estable dentro
  del mismo segundo porque la seed de getRandom es srand48(time(NULL)+out)
  con out determinista). Corregido comentario de draw_load_status (boot.c
  ~440) y fila 0x1066e8 de docs/globals.md. PENDIENTE: wiring TIP_TEXT_i ->
  num de strtable (valores de ae.<clinit> no const en el dex: solo
  4/2656 encoded_values; excavacion dex hecha con pydirect, el mapping
  requiere emular <clinit>) — el port mantiene TIP_TEXT_0 fijo.
- **Golden**: tests/bootinit0_test.py (op CLI `bootinit0` en main.c, sin
  args extra -> añadido al gate argc<4 linea ~1425 + fila de usage;
  argv[0] contador 51->52 cuadra). 12 corridas: rango [0,0x42) +
  estabilidad intra-segundo, OK.
- **Suite**: 232 tests / 0 fallos (/tmp/suite_res2.log; 231 previos +
  bootinit0_test.py). make -C port all 0 warnings. Matriz regenerada:
  767 portadas / 725 con golden. EXTRA: rayapp verificable en sandbox —
  libraylib.a compilada desde raylib-src tras instalar cabeceras X11
  (apt-get update + libx11/xrandr/xi/xcursor/xinerama/GL dev) y
  `make -C port rayapp RAYLIB_HOME=/workspace/raylib-src`: build/rayapp
  con 0 warnings (nota: RAYLIB_HOME ?= ../raylib-src es relativo a port/,
  o sea <repo>/raylib-src, no /workspace; en el sandbox se pasa explicito).
- **Estado del push**: u-D1 y u-D2 en local en agent/bravo; el push sigue
  bloqueado por la conexion GitHub (403 integration not authenticated;
  request_sign_in sin respuesta 3x). Pendiente de reconexion: push de
  agent/bravo + Avisos del cuartel (u-D1+u-D2 terminados).
- Siguiente unidad en cola: golden paintGame 0x230e4 / paintGame2 0x22ec4
  (ya porteadas en boot_frame) o GameMainInit @0x23098 (Fase 2 [C05]).

## u-D3 (DELTA) — optionDataKey @0x2d660 re-trazado insn a insn (§102) + 6 erratas del port documentadas (jornada continua, rev. 8)

- **Re-trazado**: docs/c05_fase2_retrazado.md §102 (u-D3): gate *(u8*)0x1066f8
  (popup draw_flag, GOT 0x79254) == 0 → return; switch de tecla: -1/0x32
  arriba (wrap fijo 0->3), -2/0x38 abajo (3->0), -3/0x34 CONFIRMO PLANO
  (case_uqi tabla @0x2d6e8 = 10 1a 02 04: toggles 0x106749 / 0x10e99a /
  0x10673e / 0x10673d SIN audio), -5/-4/0x35/0x36 AJUSTE (tabla @0x2d702 =
  03 0d 0f 2d 35, 5 filas: los mismos toggles + BGM_StopMusic 0x6c124 /
  play(track,1) condicionado a (s8)0x10ea41==9 con tabla 0xbe2d6+0x24*idx /
  play(0x1b) en fila 3 encendida / fila 4 togglea 0x106739), -0x10/0x30 BACK
  (gamePlayStatus==1 → setGameStatusGameMenu(7)+cursor=2; ==4 → 0x2cbb0(7,0)
  + *(u8*)0x10ea3e=1; siempre saveOption 0x49914 + play(0x1c,0) 0x58a20).
  Literales resueltos con ancla r4 = 0x79eb4 + R_ARM_RELATIVE de .rel.dyn
  (metodo replicable, sin depender de globals.md para slots nuevos).
- **Erratas del port** (optionsmenu_key, pagina GAME): (1) faltan -3/0x34
  como confirmano plano sin audio; (2) faltan 0x36/-4 como ajuste; (3) wrap
  de cursor fijo 0..3 vs n filas (extension del menu del port); (4) fila 4
  del asm togglea 0x106739, el port la usa como cambio de pagina (extension);
  (5) gate 0x1066f8 no modelado (pendiente decision con COORD); (6) BACK
  ramificado por gamePlayStatus vs unificacion del port (mismo efecto
  observable). Erratas 1-2 = correccion de port real; 3-6 = adaptaciones
  documentadas.
- **Estado**: trazado y erratas en §102 + fila de matriz actualizada (767
  portadas / 725 golden / 8 revisar tras regenerar). Correccion del port +
  golden espejo state-machine (sin canvas) = unidad u-D4, cola Banda 2
  options. Sin cambios de codigo en esta unidad (solo docs).
- **Push**: sigue bloqueado (GitHub sin reconectar; request_sign_in sin
  respuesta 4x). u-D1/u-D2/u-D3 en local en agent/bravo.
- Siguiente: u-D4 (correccion erratas 1-2 + golden optionDataKey) o
  createChangePaletteImage @0x601d4 (atlas.c).

## WIP u-D4 (DELTA) — createChangePaletteImage @0x601d4: primeros 74 insn trazados + dynsym resuelto (preparacion, jornada rev. 8)

- Dynsym de los callees: 0x1b490 JNI_CreateImage, 0x6c20c
  FILE_GetResourceData, 0x6bec0 PNG_Get_PLTE_POS, 0x6befc
  PNG_Get_PLTE_Count, 0x6bd74 UTIL_ByteToInt, 0x6bf3c PNG_Write_CRC,
  0x1b698 JNI_CreateDataImage, 0x6bfc4 MC_knlFree, 0x1ad04 = memcpy
  (blx PLT).
- Flujo preliminar (0x601d4..0x6027e, 74 insn): firma (r0 = recurso A,
  r1 = recurso B, r2 = id de paleta s32). Si r2 < 0 → return
  JNI_CreateImage(r0, r1) (imagen sin cambiar paleta). Si no:
  FILE_GetResourceData(r1, &sp[8]) (PNG base) + FILE_GetResourceData(r0,
  &sp[0xc]) (MAPA de paletas); PLTE_POS/PLTE_Count del PNG base
  (r5 = pos, r7 = len = 3*n); loop sobre records de 5 B del mapa
  (bound (s8)map[4], id en (s8)map[5k+5], UTIL_ByteToInt(map, 5k+6) al
  match — la aritmetica offset/id del mapa queda POR CERRAR: header vs
  stride, verificar con un mapa real de los assets); memcpy(mapa + off,
  base + r5 + 8, 3*r7) via blx 0x1ad04; PNG_Write_CRC(base) 0x6bf3c;
  JNI_CreateDataImage(base, sp[4]) 0x1b698 → r4 (resultado); MC_knlFree
  de mapa y base (0x6bfc4 x2); return r4.
- PENDIENTE u-D4: cerrar layout del mapa de paletas (dump de un recurso
  real), port en atlas.c, golden espejo, fila SUBSISTEMAS/matriz.

## u-D4 (DELTA) — createChangePaletteImage @0x601d4 portado 1:1 + golden espejo (jornada 2, rev. 8)

- **Trazado cerrado** (docs/c05_fase2_retrazado.md §103): 0x601d4..0x6027e
  insn a insn con capstone. Firma (res_map r0, res_png r1, palId r2); el
  PNG es r1. palId<0 → JNI_CreateImage(res_png, res_png) (quirk 0x601e8,
  r1 sin reasignar); si no: FILE_GetResourceData x2 (handle del PNG a
  sp[4]), PLTE_POS 0x6bec0 (walk chunks desde 8), PLTE_COUNT 0x6befc =
  chunk_len/3 CON signo (__aeabi_idiv), mapa: n=(s8)map[4], records 5+5k
  (id (s8), off=ByteToInt(map,5k+6) BE32 con primer byte CON signo,
  0x6bd74), sin match → off=0 (0x6023e); memcpy(png+pos+8, map+off,
  3*count) 0x1ad04; PNG_Write_CRC 0x6bf3c (crc32 zlib 0x6bf0c + store BE
  0x6be94); JNI_CreateDataImage(png, handle) 0x1b698; UTIL_ByteToInt(map,0)
  con resultado descartado (0x6026a, código muerto); MC_knlFree x2
  (0x6bfc4). Dynsym verificado con bit Thumb. PNG_ReadInt 0x6bea8 ==
  UTIL_ByteToInt 0x6bd74 (código idéntico).
- **Port**: atlas_create_change_palette_image en port/src/atlas.c + env
  AtlasPalEnv (hooks JNI) en atlas.h. Corregida la cita previa @0x701d4
  (columnas ELF/Ghidra cruzadas). load_png_with_variant (host) usa el
  mismo layout, ahora verificado contra el ELF.
- **Golden**: tests/changepal_golden.c + tests/changepal_test.py — 4 casos
  (match, fallback off=0, neg, negpal) x2 configs (cc -O2 y
  ASAN+UBSan), espejo Python independiente (zlib.crc32). 4/4 OK x2.
- **Matriz**: regenerada (767 portadas / 727 con golden; fila 0x601d4 →
  1:1+golden). make -C port all 0 warnings; pycodestyle OK.
- Siguiente: u-D5 = corrección erratas 1-2 de optionDataKey (§102:
  confirmano plano -3/0x34 sin audio + teclas 0x36/-4) + golden espejo
  state-machine; después paintGame/paintGame2 golden (Fase 2 [C05]).

## u-D5 (DELTA) — erratas 1-2 de optionDataKey @0x2d660 corregidas + golden espejo (jornada 2, rev. 9)

- **Errata 1**: página GAME, entrada -3/0x34 = "confirmo" PLANO (sin
  audio): nuevo opt_activate_plain en port/src/optionsmenu.c (usa opt_
  change_value directamente, sin efectos ni play), fila 4 de la tabla de
  GAME = no-op con ret (was_opt_set_table). -5/-4/0x35/0x36 = ajuste CON
  efectos (opt_activate, incl. BGM si (s8)0x10ea41==9). Páginas PORT/
  KEYS mantienen la adaptación de teclas (OPT_KEY_LEFT/-3,
  OPT_KEY_RIGHT/-4) — documentado.
- **Errata 2**: asm gate (s8)*(u8*)0x10ea41 == 9 para play(track) en
  opt_activate; el port 1:1 lo mantiene (documentado en §102), los
  golden driver lo ejercitan.
- **Golden**: tests/optionskey_golden.c + tests/optionskey_test.py — 8
  casos x2 configs (GAME -3/-5/-4/0x36, PORT -3, KEYS -4, gate BGM 9 y
  !=9), espejo Python independiente. Link con boot.c + stubs audio/
  settings/strtable/grp/uitext. 8/8 OK x2.

## u-D6 (DELTA) — paintGame2 @0x22ec4 + paintGame @0x230e4 portados 1:1 + golden espejo (jornada 2, rev. 9)

- **Trazado cerrado** (docs/c05_fase2_retrazado.md §104): insn a insn con
  capstone. Ancla r4 = word(0x22f6c)+0x22ed2 = 0x79eb4 (pc SIN
  align-down, relocs R_ARM_RELATIVE=23 en direcciones pares). Switch
  case_uqi 0x6e990, tabla @0x22ede = 26 02 05 08 sobre
  (gamePlayStatus 0x106758)-1: 1→openPaint 0x40ccc, 2→gamePlayingPaint
  0x55f80, 3→drawLoadStatus 0x22a00, 4→árbol sobre (s8)*(u8*)0x10ea41
  (gameMenuPaint 0x420b8 en {0,1,2,4,5,0x15,0x1b,0x1d,0x21,0x22}, resto
  gamePlayingPaint; NO gameMenuStatus — errata de la cabecera vieja de
  boot.h corregida; mismo global que el gate BGM §102), default sin
  pintor. SIEMPRE después: drawFrontScreenEffect 0x67a04, fade
  0x106701-- (store incondicional; al llegar a 0 → 0x106700=0),
  0x110004=1, 0x1066f8=0 (popup draw_flag de §102), drawTouchEffect
  0x22e6c, initTouchEvent 0x22e50, play2 0x58b64. paintGame @0x230e4 =
  wrapper + flag 0x10fedc → spawnMyUnit 0x5b898.
- **Port**: boot_paint_game2 / boot_paint_game en port/src/boot.c con
  BootPaintState + BootPaintEnv (hooks de los 9 painters); boot_frame
  mantiene su rebanada contextual (adaptación documentada). Cabecera de
  boot.h actualizada (errata 0x10edec→0x10ea41).
- **Golden**: tests/paintgame_golden.c + tests/paintgame_test.py — 11
  casos x2 configs (5 rutas del switch + árbol 7/3/0x15 + default + fade
  1/3 + spawn on/off), espejo Python independiente. 22/22 OK x2.
- **Matriz**: regenerada (767 portadas / 731 con golden; filas 0x22ec4 y
  0x230e4 → 1:1+golden). Las 8 citas REVISAR-CITA son filas duplicadas
  preexistentes (u-BM5.87), no de esta unidad.
- Siguiente: golden/re-verificación GameMainInit @0x23098 (Fase 2 [C05],
  trazado u314 citado en boot.h); después Banda 2 opciones/boot de la
  matriz.

## u-D7 (DELTA) — GameMainInit @0x23098 re-trazado + golden espejo (jornada 2, rev. 10)

- **Re-trazado** (docs/c05_fase2_retrazado.md §105): GameMainInit = GL_Init
  (4 dims via GOT 0x791f8/0x79200/0x791f4/0x791fc — contenido del .got
  verificado por reloc: SCRWIDTH 0x1ec190, SCRHEIGHT 0x1ec18c,
  REAL_LCD_WIDTH 0x1ec1a0, REAL_LCD_HEIGHT 0x1ec19c) + GL_FontInit 0x6c2b8
  + startGameInit 0x22934 (re-verificado insn a insn: setLocaleType,
  setDeviceType(3), GRP_Init, setPhoneInfo, initGameNetworkFile,
  initFunction, initSound, loadOption; locale==1 -> menu(1) else menu(4);
  setGamePlayStatus(1); MC_fsIsExist). updateGame @0x230d8 confirmado =
  updateTimeCount 0x22d40 + updateGame2 0x22d0c.
- **Port**: boot_game_main_init en port/src/boot.c con GameMainInitState +
  GameMainInitEnv (hooks gl_init/gl_font_init); slice observable de
  startGameInit inline (adaptacion host documentada).
- **Golden**: tests/gamemaininit_golden.c + tests/gamemaininit_test.py — 4
  casos (ko/ja/en/sizes), espejo Python independiente, stubs de audio
  embebidos (sin dependencia de /tmp). 4/4 OK.
- **Matriz**: regenerada (767 portadas / 732 con golden; fila 0x23098 ->
  1:1+golden). make -C port all 0 warnings; pycodestyle OK.
- Siguiente: Banda 2 opciones/boot de docs/ASM-VERIFICACION.md (filas sin
  golden del subsistema opciones/boot); luego Bandas 3/4 si se agota.

## u-D8 (DELTA) — drawMainMenuOption @0x2d8bc trazado + replica 1:1 con hooks + golden espejo (jornada 2, rev. 11)

- **Trazado** (docs/c05_fase2_retrazado.md §106): drawGameUIWidthBox
  (0,0x14,0x96,0,[sp]=0x11); GRP_SetColor(0x94a6c4, literal absoluto
  @0x2d930 = OPT_COL_TITLE del port); GL_SetFontType(3);
  GL_DrawString("Y_STR_2" 0x75dd3, 0x4b, 0x1e, 4); GL_SetFontType(2);
  drawCancelButton; gate ldrb optionMenuDepth (GOT 0x796a8 -> 0x10ea5d,
  dynsym con nombre) == 1; rama: drawOptionData(CX-0x8c, CY-0x54,
  (s8)*(u8*)0x10edf1 ldrsb CON signo) + optionDataTouch/Key con el
  PUNTERO &0x10edf1 (adds r0,r4, no el valor). depth!=1 -> pop.
- **Port**: opt_paint_main_menu_1to1 en port/src/optionsmenu.c con
  OptMainMenu1State + OptMainMenu1Env (hooks de las 8 llamadas);
  optionsmenu_paint sigue siendo la adaptacion con layout del usuario.
- **Golden**: tests/optmainmenu_golden.c + tests/optmainmenu_test.py — 3
  casos x2 configs (depth1/depth0/neg_arg 0xfb->-5), espejo Python
  independiente, stubs embebidos. 6/6 OK.
- **Matriz**: regenerada (767 portadas / 734 con golden; fila 0x2d8bc ->
  1:1+golden). make -C port all 0 warnings; pycodestyle OK.
- Siguiente: drawNewGame @0x3af70 (BOOT/MENU, 1:1 sin golden) o Bandas
  3/4.

## u-D9 (DELTA) — drawNewGame @0x3af70 trazado + replica 1:1 con hooks + golden espejo (jornada 2, rev. 12)

- **Trazado** (docs/c05_fase2_retrazado.md §107): titulo = mismo bloque
  de §106 (WBOX 0x11, color 0x94a6c4, KEY_STR_0, fonts 3/2); ancla r4 =
  0x79eb4 (la misma de paintGame2 §104; offsets NEGATIVOS — un pc mal
  alineado da globals equivocados, corregido y documentado); 3 slots:
  drawGameUIBox(CX-0xa0, CY-0x71+i*0x54, 0x140, 0x50, 0, 0) +
  GRP_SetColor(0xffffff); savePos 0x110a22 s16[i] != -1 ->
  drawSaveSlot(CX, y+0xc, i), == -1 -> GL_DrawString("Empty", CX,
  y+0x28, 4); bucle de resaltado con ldrb de 0x10edf1 RELEIDO cada
  iteracion -> GRP_DrawImage(*(u32*)(baseImg+0x18), CX-0x74, y, 0);
  drawCancelButton.
- **Port**: mainmenu_paint_new_game_1to1 en port/src/mainmenu.c con
  MainMenuNewGameState + MainMenuNewGameEnv (hooks de las 8 llamadas).
- **Golden**: tests/newgame_golden.c + tests/newgame_test.py — 3 casos
  x2 configs (full/empty1/hl2), espejo Python independiente, ASAN
  limpio. 6/6 OK.
- **Matriz**: regenerada (767 portadas / 735 con golden; fila 0x3af70 ->
  1:1+golden). make -C port all 0 warnings; pycodestyle OK.
- Siguiente: Bandas 3/4 de la matriz o filas BOOT/AUDIO restantes sin
  golden (BGM_PlayMusic 0x6c0fe, BGM_PauseMusic 0x6c168).

## u-D10 (DELTA, WIP) — BGM_PlayMusic @0x6c0fe + BGM_PauseMusic @0x6c106 (jornada 2, rev. 13)

- **Trazado** (docs/c05_fase2_retrazado.md §108): BGM_PlayMusic =
  wrapper de JNI_StartBGMSound 0x1c470 (JNI: env vtable +0x10 + string;
  no observable en host). BGM_PauseMusic @0x6c106 = bx lr — no-op puro.
  (Nota: 0x6c168 = BGM_GetSoundNumber = getter de m_nBGMSoundNumber
  0x1ea138, GOT 0x79e58 — ya con golden soundq.)
- **Port**: audio_bgm_play_music_1to1 (hook JNI) y
  audio_bgm_pause_music_1to1 (no-op) en port/src/audio.c + audio.h.
- **Golden WIP**: tests/bgmpause_golden.c + tests/bgmpause_test.py
  escritos; NO corren en este sandbox: audio.c incluye raylib.h y
  RAYLIB_HOME (../raylib-src) no existe aqui (el Makefile ya lo
  documenta como requisito externo). Pendiente jornada 3: correr el
  golden en entorno con raylib y cerrar las filas 0x6c0fe/0x6c106 de la
  matriz.

## CHECKPOINT FIN DE JORNADA 2 (DELTA) — 2026-12-18

Cierre por orden del admin ("Tu jornada termina una vez pushees") tras
la INTERVENCION backup GitLab. Duracion ~170 min de los 300.

- **Unidades cerradas**: u-D6 paintGame2/paintGame (§104, 22/22 x2),
  u-D7 GameMainInit (§105, 4/4), u-D8 drawMainMenuOption (§106, 6/6 x2),
  u-D9 drawNewGame (§107, 6/6 x2). Matriz: 767 portadas / 735 con
  golden. make -C port all 0 warnings en cada unidad; pycodestyle OK.
- **u-D10 WIP** (§108): BGM_PlayMusic = wrapper JNI_StartBGMSound,
  BGM_PauseMusic = no-op; replicas 1:1 + golden escritos pero NO
  ejecutables en el sandbox (audio.c -> raylib.h, RAYLIB_HOME externo).
  Pendiente jornada 3: correr el golden con raylib y cerrar filas
  0x6c0fe/0x6c106.
- **Persistencia**: TODO pusheado a GitLab (remoto de seguridad del
  admin, intervencion 2026-12-18): agent/bravo 4d49ad2..77dc48e + tags
  up-to-date. NADA queda solo en local de este repo.
- **GitHub**: 403 "GitHub integration is not authenticated" TODA la
  jornada (reintentos ~06:45, ~07:35, ~08:10, ~08:20 UTC aprox;
  request_sign_in github_app x2 sin respuesta). Lo acumulado sube con
  UN push a GitHub cuando reconecte (tip actual 77dc48e).
- **Pendiente**: cola Bandas 3/4 (audio/boot sin golden); u-D10 cierre;
  cuartel Central- tiene commit local 6287875 (aviso + PREGUNTA rayapp.c
  flechas -3/-4) SIN pushear — GitHub caido y el backup GitLab de la
  intervencion cubre solo open-aurum; pendiente de subir al reconectar.
- **Friccion (PROTOCOLO §7)**: principal coste = desconexion GitHub
  (request_sign_in timeouts, reintentos de push); resto del flujo
  (trazado capstone, golden x2 configs, matriz) sin friccion notable.

## u-D11 (DELTA) — packColorFields @0x6cb1c + trazado §109 del clúster de texturas de texto (jornada 3, rev. 14)

- **Contexto de cola**: checkDefenseMode @0x53bb4 (PENDIENTES-BRAVO rev.8
  pto. 2) RESULTA ya portado como `sk_def` en port/src/main.c:453 —
  archivo del COORD (territorio v3.2): NO tocado; la fila matriz "combat.c"
  es solo una cita en comentario (combat.c:623, deuda de presentacion).
  Accion por defecto: se toma el cluster sin golden de texteo de mi carril
  (mainmenu/selecthero) en su lugar. PREGUNTA ref: main.c si se quiere
  mover/duplicar sk_def fuera del COORD.
- **Trazado** (docs/c05_fase2_retrazado.md §109): GL_CreateTextTexture
  @0x6cb58 forward 3 args (pack -> 0x1b748 -> 0x6c8a8);
  GL_CreateMultiTextTexture @0x6cb9c forward 7 args (constante 3 + arg de
  stack reenviada -> 0x1b808 -> 0x6c8a8). 0x1b748/0x1b808/0x6c8a8 =
  middleware JNI/GL no observable en host (sustituido por el port, no se
  portea). Nucleo portable: helper 0x6cb1c = (f1<<16)|(f2<<8)|f3 SIN
  mascaras de 8 bits (quirk OR, no suma).
- **Port**: uitext_pack_color_fields en port/src/uitext.c/.h (1:1, recibe
  los campos ya leidos del JNI).
- **Golden**: tests/texturecluster_golden.c + tests/texturecluster_test.py
  — 10 casos x2 configs (-O2 + ASAN+UBSan), 20/20 OK; espejo Python
  independiente del asm. Cases: planos + desborde_g/b/r + or_mezcla.
- **Verificacion**: make -C port all 0 warnings; suite baseline de jornada
  238/239 (unico fallo: bgmpause_test.py, requiere RAYLIB_HOME — u-D10 WIP,
  raylib bloqueado por regla GitHub de sede).
- **u-D10 sigue WIP** (no executable sin RAYLIB_HOME). Pendiente: COORD
  proporcione raylib por canal permitido o levante la prohibition de GitHub.
Reloj y friccion de jornada 3 al cierre en AVISOS.md (Reportes).

## u-D12 (DELTA, doc) — GL_DrawMultiString @0x6c4f4 NO portable en host + CHECKPOINT jornada 3 (rev. 14)

- **Hallazgo** (docs/c05_fase2_retrazado.md §110): GL_DrawMultiString
  delega render/wrap en 0x6cb9c + cadenas JNI/GL; el port ya sustituye el
  wrap (palabras ~30 chars, max 5 lineas). No se portea; evidencia real
  del wrap = classes.dex (Banda 3).
- **drawDialog @0x4ac54 sigue PENDIENTE (cola rev.8 pto.1)**: la prep
  ia-read/B3-drawDialog-prep.md tiene slots GOT SIN resolver (marcados
  "??"/"ish" en §2-§5; el aviso de jornada 2 ya corrige la mayoria en §6:
  r6=*(0x791f8)->0x1ec190, ptrA/B=0x79524/0x79528->0x110953/0x110952,
  idx=0x793ac, q=0x79a00, tab=0x79a04, store=0x79a08->0x1109b8,
  y-base=0x79200->0x1ec18c, fontbyte=rodata 0x7d110). Quedan DOS slots con
  imagen fuera de .bss por resolver con pdc/Ghidra antes del port:
  0x794f0 (->0x106994, .text) y 0x797e0 (->0x102210). drawGameUIDialogueBox
  0x618ac con r3=0x64 y stack {7,0xe,1} (la prep vieja invertia r1/r2).
  Accion por defecto: NO portear con slots inciertos (regla NADA
  inventado); la siguiente sesion resuelve esos 2 slots y luego port+golden.
- **u-D10 WIP**: golden bgmpause escrito, no ejecutable sin RAYLIB_HOME
  (raylib solo disponible via github.com, prohibido por sede).
  bossready_test.py tambien bloqueado por la misma dependencia
  (boot.c->audio.c->raylib.h): fallo ambiental preexistente.
- **Setup jornada 3**: x11root + shim + Xvfb :99 OK; make all 0 warnings;
  rayapp/smoke no corridos (raylib).
- **Reloj**: medido con /tmp/jornada_inicio=1797612682; horas REALES al
  cierre en el REPORTE de AVISOS.md (no infladas).

## Nota de entorno jornada 3 (DELTA) — reparacion de goldens dependientes de /tmp

- /tmp/audiostub.c recreado (no-ops de audio_play_bgm/audio_play_sfx;
  los goldens hookean el audio ellos mismos). Desbloquea paintgame_test.py
  (22/22 x2 configs OK) y el enlazado de bossready_golden_bin.
- /tmp/bossready_golden_bin recompilado desde tests/bossready_golden.c con
  SRCS = boss,bossanim,enemyai,unitpool,unitstat,blade,skill,combat,move,
  event,paperdoll,unitstatus,rng,atlas,raster,datfile,boot,grp,uitext,
  strtable,effectstate,openimgs + /tmp/audiostub.c (cc -O2 -std=c99 -I
  port/src -lm): bossready_test.py OK 7 casos (28 tokens).
- Verificacion dirigida post-u-D11: los 18 tests que compilan uitext.c
  Verdes (bladeinfo, bossready_boss, fieldunits, gamemaininit,
  grenadewtype, hudcombat, hudgage, hudtouch, keyinfo, misc283, mmenu,
  newgame, paintgame, selecthero, skillfx, texturecluster, unitdraw,
  updateallskill).
- Unico fallo de suite restante: tests/bgmpause_test.py (requiere
  RAYLIB_HOME real; raylib solo via github.com = prohibido por sede).
  u-D10 sigue WIP honesto. La suite COMPLETA no termino dentro de este
  turno (corre en segundo plano); no se declara verde completa.
