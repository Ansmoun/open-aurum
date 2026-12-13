# Fase 0 — Matriz PAPERDOLL/OBJETOS ESCENA — efectos/particulas/objetos (14 funciones)

Fase 0 (metodologia del admin 2026-12-12), subsistema **PAPERDOLL**
(87 funciones, 22 PORTADAS / 65 FALTANTE) — unidad 2 de 2: familia de
efectos, particulas y game objects. Unidad 1 (capas, 51 funciones) en
`docs/fase0_paperdoll_capas.md`. Con esta, PAPERDOLL queda 65/65.
Carril B2 (BRAVO).

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py` (14/14 OK), contraste
  1:1 con `extracted/pdc/*.c`.

## 1. Resumen (14/14 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| newGameObject | 0x45d46 | 0x6 | 3 | pura |
| freeImageGameObject | 0x45e14 | 0x14 | 9 | logica |
| drawObjectEffect | 0x466a0 | 0x4 | 2 | stub |
| drawShadow | 0x46f3c | 0x14c | 148 | draw |
| updateAllEffectObject | 0x67060 | 0xf8 | 120 | logica |
| createEffectObject | 0x66c64 | 0x84 | 65 | logica |
| getEffectObjectUsingIndex | 0x66bcc | 0x14 | 10 | pura |
| freeEffectObjectUsingIndex | 0x66b68 | 0x18 | 12 | logica |
| initParticleEffectObject | 0x67a5c | 0x74 | 45 | logica |
| initEffectObject | 0x67ad0 | 0x80 | 49 | logica |
| freeParticleObjectUsingIndex | 0x67c10 | 0x18 | 12 | logica |
| updateAllParticleObject | 0x67d14 | 0x1060 | 417 | logica **JT** |
| drawParticleObject | 0x68d74 | 0xf0 | 108 | draw |
| deleteMovingEffectObject | 0x57074 | 0x3c | 28 | logica |

## 2. ASM + logica por funcion

#### newGameObject @ELF 0x45d46 (0x6 B, 3 insns)
- Logica (pdc 0x55d46): `*obj = v` (inicializa el primer campo del game
  object). Pura.

#### freeImageGameObject @ELF 0x45e14 (0x14 B, 9 insns)
- bl: GL_DestroyTexture · libera la textura del game object.

#### drawObjectEffect @ELF 0x466a0 (0x4 B, 2 insns)
- `bx lr`: STUB en el binario (el efecto de objeto no se dibuja aqui).

#### getEffectObjectUsingIndex @ELF 0x66bcc (0x14 B, 10 insns)
- Logica (pdc 0x76bcc): `return base + idx * 0x2c` (stride 44 del pool
  de efectos). Pura (golden).

#### freeEffectObjectUsingIndex @ELF 0x66b68 (0x18 B, 12 insns)
- Logica (pdc 0x76b68): `e->0x24 = e->0x28 - 1` (decrementa el ref/contador
  del slot 0x2c). Pura salvo base global.

#### freeParticleObjectUsingIndex @ELF 0x67c10 (0x18 B, 12 insns)
- Logica (pdc 0x77c10): `p->0x18 = 1` (stride 0x660 del pool de
  particulas). Pura salvo base global.

#### deleteMovingEffectObject @ELF 0x57074 (0x3c B, 28 insns)
- bl: getEffectObjectUsingIndex, freeEffectObjectUsingIndex
- Logica: resuelve el effect object por indice y libera su contador.

#### initParticleEffectObject @ELF 0x67a5c (0x74 B, 45 insns)
- bl: ninguno · inicializa un slot de particula (offsets del struct
  0x660) — portar contra ASM (pdc con offsets exactos).

#### initEffectObject @ELF 0x67ad0 (0x80 B, 49 insns)
- bl: initParticleEffectObject · wrapper que ademas inicializa el
  efecto contenedor.

#### createEffectObject @ELF 0x66c64 (0x84 B, 65 insns)
- bl: loadEffectImage · crea el efecto: carga imagen y llena el slot
  (stride 0x2c).

#### updateAllEffectObject @ELF 0x67060 (0xf8 B, 120 insns)
- bl: freeEffectImage
- Logica (pdc 0x77060): recorre el pool activo; al terminar el frame,
  si flag global: INSERTION SORT de los punteros activos por profundidad
  (`z` en offset 8) y desactiva los con `z < 0` liberando su imagen.
  Orden de dibujo por profundidad, en el propio pool.

#### drawShadow @ELF 0x46f3c (0x14c B, 148 insns)
- bl: isThisPortalUnit, getEnemyType, GRP_SetAlpha, GRP_SetColor,
  GRP_SetScale, GRP_DrawImageEX
- Logica (pdc 0x56f3c): sombra por unidad: excluye portales y tipos de
  enemigo especiales; escala/alpha segun tipo y tamano; dibuja con
  DrawImageEX. Draw puro con ramas de tipo.

#### drawParticleObject @ELF 0x68d74 (0xf0 B, 108 insns)
- bl: GRP_SetAlpha, GRP_DrawSubImageEX
- Logica (pdc 0x78d74): dibuja la particula activa (frame por contador,
  alpha decreciente) con SubImageEX. Nota: usa la variante EX
  (escalado), a diferencia del resto de UI.

#### updateAllParticleObject @ELF 0x67d14 (0x1060 B, 417 insns) — la mayor
- bl: `__gnu_thumb1_case_uhi` (SUB-SWITCH del compilador, casos
  resueltos por helper, no "unrecovered" de Ghidra), getRandom, mathSqrt
- Logica (pdc 0x77d14): simulador de particulas: por tipo de particula
  (switch), actualiza posicion/velocidad/gravedad con `getRandom` y
  `mathSqrt` (distancias), recicla slots (stride 0x660) al morir.
  El case_uhi es igual de decodificable que los de u42/u43 si el port
  lo necesita (patron identico: tabla tras el bl al helper).

## 3. Quirks y decisiones para el port

1. Pools con strides fijos: efectos 0x2c, particulas 0x660 — constantes
   1:1 en port; los accesores por indice son puras (golden).
2. updateAllEffectObject hace SORT por profundidad en el propio pool —
   replicar el algoritmo (insertion sort estable) para respetar el
   orden de dibujo.
3. updateAllParticleObject: case_uhi decodificable con la tecnica de
   `docs/fase0_handlepressbutton_jt.md` al portar (tipo por particula).
4. drawObjectEffect = stub del binario (no "portar" un efecto que no
   existe); drawParticleObject usa la familia EX de draws (escalado).
5. Con esta matriz, PAPERDOLL 65/65 FALTANTE verificadas — mi lane
   deja de tener subsistemas FALTANTE enteros sin cubrir.
