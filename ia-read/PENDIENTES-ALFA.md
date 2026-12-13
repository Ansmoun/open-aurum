# PENDIENTES — open-aurum — lista ALFA

> Actualizada: 2026-12-13 (rev. 3, jornada 5h) · Origen: cuartel
> (`Ansmoun/Central-`) · La mantiene el COORD
> Fuentes: `README_TAREAS.md` (M0–M9), `Agentics-Guide.md` §5/§8 (histórico
> como protocolo, vigente como catálogo), orden del administrador de 2026-12-12

**Cómo usar esta lista**: mapa de pendientes del port dividido por rol.
Asignación TENTATIVA — la fija el COORD en cada `ORDEN-ALFA-<fecha>.md`.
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

## Pendientes ALFA

### Fase 0 — Descompilación completa (prioridad, nueva metodología)

- [ ] Descompilar todas las funciones excepto las omitidas; inventario completo
      en `docs/` con dirección ELF por función
- [ ] Verificación ASM por función contra la contraparte portada (matriz
      función → ASM → C → estado)
- [ ] Las funciones omitidas: lista cerrada y justificada en el mismo inventario

### Fase 1 — Comportamiento visual (caja negra JNI)

- [ ] Imitar el comportamiento visual de cada subsistema portado: matriz
      pantalla/estado → observación del original → resultado del port
- [ ] Golden espejo Python actualizado por subsistema (tests/)

### Fase 2 — Tienda 1:1 (contract listo, aplicar metodología)

- [ ] shopKey @ELF 0x36f00..0x374bc (`docs/contract_shop.md`)
- [ ] shopTouch @0x47510
- [ ] handleShopPopup @0x47b5c
- [ ] drawShopInventory @0x46304
- [ ] drawShop @0x46928

### Alquimia y combate restante

- [ ] Sistema de alquimia end-to-end (con verificación ASM)
- [ ] M2b: combo/arma/varianza (rama líder de commonAct)
- [ ] Skills de combate (putMissile/blade)
- [ ] M2d: drops/rewards (EQUIP_ITEM_DROPRATE_*, spawnBossMonster)
- [ ] M8: specialSave/load completos

## Estado de avance (2026-12-13, rama `agent/alfa`)

- Última unidad: **u102** (`f3b69c6`) — port drawOkPopupBox @0x28580 con
  verificación ASM; matriz 550 fns, 455 portadas con golden; suite 97 tests
  0 FALLA; make all + rayapp 0 warnings.
- Tienda: popups multi-item PORTADOS con funciones reales y hooks eliminados:
  sellMulti (u98), buyMulti (u99), deleteMulti key/touch (u100),
  drawDeleteMultiItemPopup (u101), drawOkPopupBox (u102), totalPopupTouch
  (u97); espejos Python + op CLI `shop` por unidad.
- Fase 0 (descompilación completa) sigue mandando: inventario 1492 funciones
  en `ia-read/SUBSISTEMAS.md`; nueva partida de tienda = continuar con los
  FALTANTE del carril ALFA verificado contra ASM.

## Regla de reloj

Sesión de 5h; a las 4h de reloj, modo cierre (unidad, commit, ESTADO, REPORTE).
Push mínimo cada 20 min. Suite/golden verde antes de pushear. El detalle vive en
`Central-/PROTOCOLO.md`.
