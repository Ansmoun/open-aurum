# PENDIENTES — open-aurum — lista BRAVO

> Actualizada: 2026-12-12 · Origen: cuartel (`Ansmoun/Central-`) · La mantiene el COORD
> Fuentes: `README_TAREAS.md` (milestones M0–M9 + cola), `ia-read/ORDENES.md`,
> `ia-read/CHECKLIST.md`, `Agentics-Guide.md` v3 (histórico: el protocolo vigente
> vive en `Central-/PROTOCOLO.md`)

**Cómo usar esta lista**: mapa de pendientes del port dividido por rol.
Asignación TENTATIVA — la fija el COORD en cada `ORDEN-BRAVO-<fecha>.md`.
Si algo ya está hecho y verificado (ver "Estado" en `README_TAREAS.md`),
PROHIBIDO re-implementarlo. Antes de empezar:
1. Órdenes universales: <https://github.com/Ansmoun/Central-/blob/main/ordenes/universales/ORDEN-UNIVERSAL.md>
2. Normas de este repo: <https://github.com/Ansmoun/Central-/blob/main/ordenes/open-aurum/NORMAS.md>
3. `README_HECHO.md` (lo que YA existe) y tu orden vigente

## Territorio (por defecto)

`rayapp.c`, `main.c`, `Makefile` son SOLO del COORD. Los carriles concretos de
archivos los declara la ORDEN vigente. Golden tests espejo Python en `tests/`.

## Pendientes BRAVO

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

## Regla de reloj

Sesión de 7h30; a las 5h de reloj, modo cierre (unidad, commit, ESTADO, REPORTE).
Push mínimo cada 20 min. Suite/golden verde antes de pushear. El detalle vive en
`Central-/PROTOCOLO.md`.
