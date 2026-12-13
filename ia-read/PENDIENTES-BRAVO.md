# PENDIENTES — open-aurum — lista BRAVO

> Actualizada: 2026-12-13 (rev. 3, jornada 5h) · Origen: cuartel
> (`Ansmoun/Central-`) · La mantiene el COORD
> Fuentes: `README_TAREAS.md` (M0–M9), `Agentics-Guide.md` §5/§8 (histórico
> como protocolo, vigente como catálogo), orden del administrador de 2026-12-12

**Cómo usar esta lista**: mapa de pendientes del port dividido por rol.
Asignación TENTATIVA — la fija el COORD en cada `ORDEN-BRAVO-<fecha>.md`.
Antes de empezar:
1. Órdenes universales: <https://github.com/Ansmoun/Central-/blob/main/ordenes/universales/ORDEN-UNIVERSAL.md>
2. Normas de este repo: <https://github.com/Ansmoun/Central-/blob/main/ordenes/open-aurum/NORMAS.md>
3. Comunicación ALFA↔BRAVO: `Central-/PROTOCOLO.md` §9 (issues `para-ALFA:` /
   `para-BRAVO:`, canal del día, sincronización solo en fronteras de unidad)

## METODOLOGÍA OBLIGATORIA (orden del admin, 2026-12-12 — manda sobre lo anterior)

1. **Descompilar TODAS las funciones excepto las omitidas ANTES de portar.**
   Se debe tener la lógica de TODO de ante mano, no portar descubriendo.
2. **Comprobar que cada lógica corresponde a su contraparte en ASM** antes de
   dar la unidad por hecha (verificación 1:1 contra el binario, dirección citada).
3. **Imitar el comportamiento visual del juego** (caja negra por efectos de JNI):
   el resultado en pantalla manda sobre cualquier suposición del código.
4. SOLO ENTONCES **pulir interfaz y demás**.

## Territorio (por defecto)

`rayapp.c`, `main.c`, `Makefile` son SOLO del COORD. Los carriles concretos de
archivos los declara la ORDEN vigente. Golden tests espejo Python en `tests/`.

## Pendientes BRAVO

### Fase 0 — Descompilación completa (participación, nueva metodología)

- [ ] Descompilar y verificar contra ASM los subsistemas de tu carril según el
      inventario que coordine ALFA/COORD (misma matriz función → ASM → C)

### Fase 1 — Comportamiento visual (caja negra JNI)

- [ ] Imitación visual de UI del juego (caja negra por JNI): observación del
      original por pantalla/estado y A/B del port

### Quest y diálogo

- [ ] Quest + diálogo: estado 2 (continuación de lo portado)

### M3 — UI in-game

- [ ] drawGameUIMapBox (barras hp/mp), inventario y pantallas de menú

### M4 — Pantalla principal y flujo

- [ ] jumptable de updateGamePlaying y flujo de pantallas completo

### M5 — Efectos

- [ ] Partículas (createParticleObject), img/effects, tintes (modos 4/5/6),
      texenv EX (2/3)

### Bloques de skills (cola)

- [ ] Bloques 16–19: animaciones de skills
- [ ] getSetNameDefineIdx
- [ ] Bloques 0x7a8..0x8af

### M6 — Audio

- [ ] BGM_LoadResource sobre sound/*.mp3 + SFX

### M7 — Zonas (278 mapas)

- [ ] Replay masivo con eventsim/move como validación

### M9 — Validación Frida end-to-end

- [ ] Comparativa runtime real vs port (requiere entorno del admin)

## Estado de avance (2026-12-13, rama `agent/bravo`)

- Fase 0 del carril BRAVO COMPLETA: 49/49 fns del delta cubiertas por
  matrices (`c83e176` #174); auditoría total 441/441 FALTANTE cubiertas
  (`23d52b8` u56).
- Últimas unidades: B-F0 u61–u63 (corroboración citas ALFA, literales
  paperdoll/diálogo, tablas de datos inventario via GOT) + REVISION lote
  u61-u63 (`8bbc063` #178); suite 68/68 verde, 0 warnings.
- Insumos para-ALFA entregados: matriz SAVE/LOAD/DATOS 17/17 (`9e15cfd`
  u55), matriz BOSS 3/3 (`7bfe48e` u54).
- Sigue: Fase 1 (imitación visual caja negra JNI) y los M3–M7 del carril
  según nueva ORDEN del COORD.

## Regla de reloj

Sesión de 5h; a las 4h de reloj, modo cierre (unidad, commit, ESTADO, REPORTE).
Push mínimo cada 20 min. Suite/golden verde antes de pushear. El detalle vive en
`Central-/PROTOCOLO.md`.
