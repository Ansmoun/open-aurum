# PENDIENTES — open-aurum — lista ALFA

> Actualizada: 2026-12-12 · Origen: cuartel (`Ansmoun/Central-`) · La mantiene el COORD
> Fuentes: `README_TAREAS.md` (milestones M0–M9 + cola), `ia-read/ORDENES.md`,
> `ia-read/CHECKLIST.md`, `Agentics-Guide.md` v3 (histórico: el protocolo vigente
> vive en `Central-/PROTOCOLO.md`)

**Cómo usar esta lista**: mapa de pendientes del port dividido por rol.
Asignación TENTATIVA — la fija el COORD en cada `ORDEN-ALFA-<fecha>.md`.
Si algo ya está hecho y verificado (ver "Estado" en `README_TAREAS.md`),
PROHIBIDO re-implementarlo. Antes de empezar:
1. Órdenes universales: <https://github.com/Ansmoun/Central-/blob/main/ordenes/universales/ORDEN-UNIVERSAL.md>
2. Normas de este repo: <https://github.com/Ansmoun/Central-/blob/main/ordenes/open-aurum/NORMAS.md>
3. `README_HECHO.md` (lo que YA existe) y tu orden vigente

## Territorio (por defecto)

`rayapp.c`, `main.c`, `Makefile` son SOLO del COORD. Los carriles concretos de
archivos los declara la ORDEN vigente. Golden tests espejo Python en `tests/`.

## Pendientes ALFA

### Tienda 1:1 (prioridad, contract listo)

- [ ] shopKey @ELF 0x36f00..0x374bc (`docs/contract_shop.md` listo)
- [ ] shopTouch @0x47510
- [ ] handleShopPopup @0x47b5c
- [ ] drawShopInventory @0x46304
- [ ] drawShop @0x46928

### Alquimia

- [ ] Portar el sistema de alquimia end-to-end con golden espejo Python

### M2 — Combate (restante)

- [ ] M2b: combo/arma/varianza (rama líder de commonAct)
- [ ] Skills de combate (putMissile/blade)
- [ ] M2d: drops/rewards (EQUIP_ITEM_DROPRATE_*, spawnBossMonster)

### M8 — Persistencia

- [ ] specialSave/load completos

## Regla de reloj

Sesión de 7h30; a las 5h de reloj, modo cierre (unidad, commit, ESTADO, REPORTE).
Push mínimo cada 20 min. Suite/golden verde antes de pushear. El detalle vive en
`Central-/PROTOCOLO.md`.
