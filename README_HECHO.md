# HECHO — Registro de trabajo completado

Log de avances del port de AurumBladeEX. Cada entrada lleva evidencia verificable
(dirección del binario, script, o imagen).

---

## 2026-11-28 — Sesión 1: toolchain + verificación del paperdoll

### Toolchain de decompilación instalado y validado

| Herramienta | Ubicación | Notas |
|---|---|---|
| Ghidra 12.2 (headless) | `~/opt/ghidra_12.2_PUBLIC` | Requiere JDK 25 |
| JDK Temurin 25.0.5 | `~/opt/jdk-25.0.5+8` | jdk4py solo trae JRE; se necesitó JDK completo |
| PyGhidra | pip | scripting Python headless |
| capstone 5.0.7, pyelftools, Pillow | pip | desensamblado / ELF / render |

- Proyecto Ghidra persistente: `~/ghidra_proj/AurumProj` con `libGameNDKLIB.so`
  analizado (ARM:LE:32:v8, Thumb). Entorno: `source ~/opt/env.sh`.
- Análisis: **1716 funciones, 1473 con nombre** (la `.dynsym` sobrevivió al strip:
  2505 símbolos dinámicos).
- **Ojo:** Ghidra carga el ELF con base +0x10000 respecto a las direcciones de
  objdump que usa `docs/Aurum.md`. Ej.: `drawNormalSizeUnit` = `0x44fe6` en el doc
  = `0x54d50` en Ghidra.

### Paperdoll: verificado END-TO-END (no ya "sustancial")

Cadena decompilada y contrastada con assets reales:

1. **`createNewUnitImage` @0x534e4 (Ghidra)** —
   **CORRECCIÓN al doc:** el grid del atlas es de **5 columnas** (`i%5`, `i/5`
   en el decompilado), no 7 como decía `Aurum.md` §3.1.
   **CORRECCIÓN 2:** el recorte es la **celda completa** `(col*fw, row*fh, fw, fh)`;
   validado 8/8 atlas: el PNG mide exactamente `5*fw` de ancho (body_0: 180=5×36,
   head_0: 95=5×19, boots_13: 105=5×21, sword_0: 140=5×28…).
   El par `(sx,sy)` del header queda identificado como **ancla** (no tamaño, no
   esquina); su uso en el draw sigue [PEND].
2. **`drawUnit` @0x6c83c** — record SetName de 11 bytes; slots en
   `[helmet, head, body, sword, shield, armor, righthand, lefthand, boots,
   etclayer]` y **zorder en el byte 10**. Confirmado por render (ver abajo).
3. **`drawNormalSizeUnit` @0x54d50** —
   - record body de 19 B: offsets literales `+0x14c/+0x14d` (pos body),
     `+0x14e..+0x15d` (8 pares dx/dy: head, sword, shield, armor, righthand,
     lefthand, boots, etclayer), `+0x15e` (sprite_src). Coincide 1:1 con §4.5.
   - posición: `X = x + body_rec[dx] + slot_rec[0]`, `Y = y + body_rec[dy] + slot_rec[1]` (§4.6 ✓).
   - visibilidad: `pose >= defineRealCount[b0]` → **el slot no se dibuja** (no es error) (§4.8 ✓).
   - cases de zorder 0-3 y orden interno idénticos a §4.7.
   - offsets **i8 con signo** (252→-4, 239→-17, 255→-1, 232→-24 = los valores de §4.6 ✓).
4. **`*DefineData.dat`** — formato exacto: `[flag][mult:u16 LE si flag==1][count:u8]`
   y luego `count × ([n_frames:u8] + n_frames × mult)`; `bpf = mult` (19 body,
   5 head, 3 resto). Consumo exacto hasta EOF en **10/10 archivos**.
5. **`getSetNameDefineIdx` @0x6c258** — `animDataDefine[(state,dir)][counter]`
   → índice de record; bloques de 66 B en block+0x388 (idle), +0x490 (walk),
   +0x598 (attack), +0x6a0 (state4).
6. **Block por slot** — `malloc(0x764)` (body): `[0]`=n_frames, `+4`=array de
   texturas (4 B por sprite_src), `+0x14c`=frames.

### Prueba visual (la que faltaba)

`tools/verify_paperdoll.py` replica la cadena completa (animDataDefine →
record → DefineData → atlas → zorder) y renderiza a Allen (charIdx=0) idle
dir 0, frames 0-7:

- Resultado: **caballero coherente con casco, espada y escudo en los 8 frames**
  (revisado visualmente).
- Imagen: `docs/evidencia/allen_idle_dir0_f0-7.png`
- Records usados: `[20, 8, 0, 0, 1, 1, 2, 2]` (animDataDefine entry0, block0).

### PNGs usados por el personaje principal (Allen, charIdx=0)

8 archivos PNG de atlas:

| Slot | PNG | Atlas | Sprites |
|---|---|---|---|
| body | `bodyImage_0.png` | `bodyData_0.dat` | 9 (celda 36×32) |
| head | `headImage_0.png` | `headData_0.dat` | 12 (19×19) |
| helmet | `helmetImage_2.png` | `helmetData_2.dat` | 4 (25×24) |
| armor | `armorImage_13.png` | `armorData_13.dat` | 14 (19×14) |
| boots | `bootsImage_13.png` | `bootsData_13.dat` | 33 (21×14) |
| sword | `swordImage_0.png` | `swordData_0.dat` | 12 (28×26) |
| shield | `shieldImage_34.png` | `shieldData_34.dat` | 6 (21×23) |
| righthand | `righthandImage_13.png` | `righthandData_13.dat` | 34 (16×17) |

`lefthand` **reutiliza el atlas de righthand** (`checkAndCreateLefthand`
template A, b0≤13). `etclayer=13` no existe en el APK → el motor lo omite.
Los IDs salen de las tablas `charImageDefine`/`setPartyDefine` del binario
indexadas por `charIdx` (unit[2..3]).

### Añadido al repo

- `tools/verify_paperdoll.py` — renderer de prueba del paperdoll (uso:
  `python3 tools/verify_paperdoll.py out.png [n_frames]`).
- `docs/evidencia/allen_idle_dir0_f0-7.png` — evidencia visual.

### Correcciones pendientes de aplicar a `docs/Aurum.md`

- §3.1: grid 7 → **5 columnas**; aclarar que el recorte es celda completa
  `(col*fw, row*fh, fw, fh)` y el par es ancla.
- §6: block por slot = `malloc(0x764)`; `[0]`=n_frames, `+4`=texturas,
  `+0x14c`=frames (el doc mezclaba esto con el layout del bloque de unidad 0x8b0).

### Estado honesto del modelo paperdoll

| Elemento | Estado |
|---|---|
| Atlas: grid 5 col, celda completa | CONFIRMADO (datos + binario) |
| DefineData: formato, offsets i8, sprite_src | CONFIRMADO (binario + EOF 10/10) |
| Record SetName 11 B + orden de slots | CONFIRMADO (binario + render coherente) |
| body frame = esqueleto de 8 pares dx/dy | CONFIRMADO (binario, offsets literales) |
| Cadena animDataDefine → record → poses | CONFIRMADO (idle dir 0; resto de bloques [PEND]) |
| Uso real del ancla (sx,sy) en el draw | [PEND] |
| `defineRealCount` ≠ n_frames? origen exacto | [PEND] |
| Flip de lefthand (¿global o por slot?) | [PEND] |
| `drawScalingUnit` y modos `unit[0xc9]` 0-10 | mapeados en `drawUnitImg` @0x70730, semántica exacta [PEND] |
