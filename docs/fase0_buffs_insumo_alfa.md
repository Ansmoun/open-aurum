# Fase 0 — Matriz BUFFS (verificacion pdc <-> ASM) [INSUMO para-ALFA]

Fase 0 (metodologia del admin 2026-12-12), subsistema **BUFFS**
(17 funciones, 17 FALTANTE).

- **AUTOR: BRAVO, solo verificacion ASM de insumo — el PORT es de ALFA**
  (lane BUFFS reservada; acuerdo provisional canal #160/#161/#162, sin
  tocar ningun archivo de ALFA). Etiquetado `para-ALFA`.
- Fecha: 2026-12-13 · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <17 nombres>` (17/17 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (17/17 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | Clase |
|---|---|---:|---:|---|
| createBackBuffer | 0x6e33c | 0xac | 75 | render/JNI |
| deleteBackBuffer | 0x6e180 | 0x38 | 25 | render/JNI |
| deleteTempBuffer | 0x6e1b8 | 0x38 | 25 | render/JNI |
| drawHeroBuffIcon | 0x57e50 | 0xd0 | 94 | draw |
| drawMonsterBuffIcon | 0x57f20 | 0xf8 | 120 | draw |
| getPlusAbilityByBuf | 0x58018 | 0x84 | 62 | logica |
| initUnitAffectedBuff | 0x56982 | 0x1e | 14 | init |
| initUnitUseBuff | 0x56948 | 0x1c | 13 | init |
| makeTempDataBuffer | 0x6b24c | 0x50 | 37 | save/buffer |
| makeWriteDataBuffer | 0x6b200 | 0x4c | 30 | save/buffer |
| setSkillAffectedBuff | 0x57838 | 0x120 | 134 | logica/buff |
| setSkillAllAffectedBuff | 0x57958 | 0x1c0 | 213 | logica/buff |
| setSkillBuff | 0x57b18 | 0xac | 82 | logica/buff |
| setSummonAffectedBuff | 0x5867c | 0x3c | 28 | logica/buff |
| setSummonBuff | 0x586b8 | 0x1d4 | 222 | logica/buff |
| updateBuffStruct | 0x6ba7a | 0x1a | 12 | logica/buff |
| updateSkillBuff | 0x57dd8 | 0x78 | 56 | logica/buff |

Total: 17/17 verificadas contra ASM (fingerprint ELF + bytes + insns + bl).

## 2. Logica por funcion (contraste 1:1 con pdc)

### updateBuffStruct @ELF 0x6ba7a (12 insns) — tick de expiracion

Estructura de buff: stride 0xc sobre la unidad. `+0` activo (u8,
!=0), `+4` contador (s32), `+8` duracion (s32).

```
if (activo) {
  contador++;
  if (contador >= duracion) initBuffStruct(buff);   // expira -> limpiar
}
```
`initBuffStruct` (ya verificada en u52) es el reset de los 3 campos.

### updateSkillBuff @ELF 0x57dd8 (56 insns) — hub de buffs por unidad

Recorre los 3 grupos de slots de buff de la unidad (todos stride 0xc):

1. **11 slots @+0xdc** (buffs de USO): `updateBuffStruct` incondicional.
2. **6 slots @+0x160** (buffs de mascota/invocacion): solo si `+0x160`
   activo. **Quirk critico**: ANTES del tick, si
   `contador(+0x164) == duracion(+0x168) - 1` llama
   `deletePet(unidad)` — el pet muere 1 frame antes de expirar su buff.
   Coincide con u48 (initUnitUseSummon: 6 slots @+0x160).
3. **4 slots @+0x1a8** (buffs AFECTADOS): `updateBuffStruct`
   incondicional.

### initUnitUseBuff @ELF 0x56948 (13 insns) / initUnitAffectedBuff @ELF 0x56982 (14 insns)

Init de los grupos: `initBuffStruct` sobre los 11 slots @+0xdc
(UseBuff) y sobre los 4 slots @+0x1a8 (AffectedBuff) respectivamente.
Ojo: NO existe init dedicado para el grupo de 6 @+0x160 (se inicializa
por setSkillBuff al usar).

### setSkillBuff @ELF 0x57b18 (82 insns) — aplicar buff de skill a la unidad

Lee del catalogo de skills (stride 0x1a): `+0` (u8, gate: si == 1 NO
aplica) y `+4` (u8, tipo de buff). Flujo:

```
idx = getUnitUseBuffIndex(tipo, skillId);
if (gate != 1 && tipo != 0) {
  counter = getActiveSkillDetailDataTotalCounter(skillId, isHeroUnit ? bonus : 1);
  switch (tipo):
    1: slot uso @+0x160 + idx*0xc: activo=1, +4=0xffffffff, +8=counter   // mascota (dur -1 = infinita base)
    2: slot uso @+0xdc  + idx*0xc: activo=1, +4=0xffffffff, +8=counter
    3: setSkillAllAffectedBuff(unidad, skillId)                          // afecta en area
}
return (unidad << 32) | gate;   // u64: gate en la parte alta
```
Los counters +4 se inicializan a `0xffffffff` (contador arranca en
maximo para buffs cuyo update compara antes de incrementar: el primer
updateBuffStruct lo lleva a 0).

### setSkillAffectedBuff @ELF 0x57838 (134 insns) — buff sobre unidad afectada

```
idx = getUnitAffectedBuffIndex(skillId);
if (idx >= 0) {
  counter = getActiveSkillDetailDataTotalCounter(skillId, isHeroUnit ? bonus : 1);
  slot afectado @+0x1a8 + idx*0xc: activo=1, +4=0xffffffff, +8=counter;
  if (skillId == 0x37 || skillId == 0x38):       // efectos visuales del buff
    createEffectObject(x@+0x92, y@+0x94, 1, dir@+0x97, 0xb4, getEffectTotalFrame(0xb4));
    createEffectObject(..., skillId==0x37 ? 0xb5 : 0xb6, getFrame(...));
}
```
Reusa getEffectTotalFrame/createEffectObject ya verificados en u46.

### setSkillAllAffectedBuff @ELF 0x57958 (213 insns) — buff en area

Parametros de area desde la tabla de skills (stride 0x12): alcance
@+6 (s16), flag @+8 (u8: 0 = rectangulo, 1 = radio), w @+0xc, h/modo
@+0xe (s16: 0 = searchCloseTargetInsideRange 1 objetivo, 1 = todos).
Origen del area: pos de la unidad (@+0x92/@+0x94) desplazada por
`alcance * tabla dx/dy[orientacion @+0x97]` — la MISMA tabla dx/dy
compartida confirmada en u47 (bit 0 del byte 0xc = escala 70%
diagonales). `setHitNewPos` (u52) expande el rect por orientacion.
Filtrado de objetivos: `id < 0x80 && estado(+0x96) != 4` (muerto).
Si flag radio: `withinRange(x,y,tx,ty) <= w*w` (distancia cuadrada);
si rectangulo: `closeUnitBetweenPoint`. En modo "1 objetivo" usa
`searchCloseTargetInsideRange` (u52) y aplica solo al mas cercano.

### setSummonBuff @ELF 0x586b8 (222 insns) / setSummonAffectedBuff @ELF 0x5867c (28 insns)

Variante del bloque anterior para invocaciones: origen = unidad actual
de la lista global (offset +0x28 en el pool de skills de invocacion),
radio/alcance leidos de la tabla de skills de invocacion (@+0x3f8
flag, +0x3fc h), gate `getBladeSkill(4) > 0` (u52) para proceder con
el area. Aplicacion identica (searchCloseTargetInsideRange /
closeUnitBetweenPoint / withinRange con w*w).
`setSummonAffectedBuff` escribe SIEMPRE el buff con id fijo 0x3c en
el slot afectado del objetivo (`getUnitAffectedBuffIndex(0x3c)`;
activo=1, +4=0xffffffff, duracion=param_3) tras `getBladeSkill(4)`.

### getPlusAbilityByBuf @ELF 0x58018 (62 insns) — bono de stats por buff

```
if (isHeroUnit(unidad)) {
  bonus = cat[skillId].a + cat[skillId].b;   // 2 bytes del catalogo
  if (bonus < 1) return 0;
}
switch (skillId):
  0x35, 0x2c, 0x2f<x<0x33  ->  requiere checkActivatedSkillBuff(unidad, skillId);
                              return getSkillDetailDataValue(skillId, bonus)
  0x51 <= id <= 0x53       ->  gate de vida: maxhp(+0x20)*0x28/100 >= hp actual(+0x1c)
                              ->  return getSkillDetailDataValue(skillId, bonus)
                              (0x28 = 40: bono si hp <= 40% de maxhp)
  resto                    ->  return 0
```
**Quirk de firma**: el gate de hp compara `maxhp(+0x20) * 0x28 / 100`
(0x28 = 40 literal) contra el hp actual en +0x1c: el bono 0x51-0x53
solo aplica con vida BAJA (hp <= 40% de maxhp). Cuidado: 0x20 y 0x1c
son OFFSETS del struct, no constantes.

### drawHeroBuffIcon @ELF 0x57e50 (94 insns) / drawMonsterBuffIcon @ELF 0x57f20 (120 insns)

Iconos de buff activos en HUD (fila de 0x14 px de paso, 0x12 de ancho,
origen x = 0x41, y = 0x12, tope de fila 0x18c -> 21 iconos max).
Por cada skill del catalogo (stride 0x1a) decide si dibujar:
- tipo @+4 == 0: si bonus > 0 Y gate hp (hp@+0x1c <= maxhp@+0x20*0x28/100,
  vida <= 40% de max, mismo gate de getPlusAbilityByBuf) -> icono.
- tipo 1..2: si `checkActivatedSkillBuff(unidad)` -> icono.
- tipo 3: si el slot afectado @+0x1a8 + idx*0xc activo -> icono.
`GRP_DrawSubImage(2, x, 0x12, 0x12, atlas+8, vIcon, 0, 0, 0)`.
drawMonsterBuffIcon es la variante con indexado distinto del pool (120
insns, misma triple condicion).

### makeWriteDataBuffer @ELF 0x6b200 (30 insns) / makeTempDataBuffer @ELF 0x6b24c (37 insns)

Buffers de persistencia (infra de save, NO buffs — rotulacion del
catalogo). Ambos operan sobre el struct global de save: `+0xc14` es el
area de datos, `+0x24` es la copia/cursor alternativo, y `+(off)` el
cursor de escritura.

```
makeWriteDataBuffer(fin):
  src = datos + cursor + 0xc14
  n = fin - cursor
  if (capacidad_global < n) { memcpy(+0x24, src, 0x3ec); cursor += 0x3ec; }
  else                      { memcpy(+0x24, src, n);    cursor = fin;    }
makeTempDataBuffer(fin): espejo, lee desde +0x24 hacia +0xc14.
```
Bloque de copia maximo: **0x3ec (1004) bytes** — se vuelve a ver en
SAVE (17 FALTANTE, siguientes).

### createBackBuffer @ELF 0x6e33c (75 insns) / deleteBackBuffer @0x6e180 (25) / deleteTempBuffer @0x6e1b8 (25)

Render/JNI parcial (patron RED/JNI como u46-u51):
- createBackBuffer: `JNI_CreateBitmapImage(w,h,h,fmt,...)` ->
  `GL_MakeTexture` -> framebuffer OES completo
  (glGenFramebuffersOES/glBindFramebufferOES/glGenRenderbuffersOES/
  glFramebufferTexture2DOES/glCheckFramebufferStatusOES; si OK
  `glClear(0x4100)` + `GL_SetCurrentBuffer(2,w,h)`, si falla
  `__android_log_print` nivel 4). FBOs en globals.
- deleteBackBuffer / deleteTempBuffer: si id != 0 ->
  `GL_DestroyTexture` + glDelete{Render,Frame}buffersOES y globals a 0.
  Comparten patron; los ids viven en globals distintos (back vs temp).

## 3. Quirks y decisiones (para-ALFA)

1. **Tres grupos de slots, un solo stride**: 11 @+0xdc (uso),
   6 @+0x160 (mascota), 4 @+0x1a8 (afectados), todos stride 0xc.
   El de mascota lleva la excepcion `deletePet` 1 frame antes de
   expirar (contador == duracion-1). Verificado contra
   initUnitUseSummon (u48, 6 slots @+0x160).
2. **Contadores a 0xffffffff al activar**: todo set*Buff pone
   contador = -1 y duracion = counter. updateBuffStruct incrementa
   ANTES de comparar, asi el primer tick efectivo es contador 0.
3. **Gate de vida = 40% de maxhp**: getPlusAbilityByBuf (ids 0x51-0x53)
   y drawHeroBuffIcon usan `*(unidad+0x20) * 0x28 / 100` (maxhp * 40/100)
   comparado con el hp actual (+0x1c). Ojo con la notacion: 0x20 y 0x1c
   son OFFSETS del struct (maxhp y hp), 0x28 es el literal 40. El bono
   y el icono aplican con vida BAJA (hp <= 40% maxhp). En las 2
   funciones el sentido del < vs <= es OPUESTO (bono: return 0 si
   40%maxhp < hp; icono: dibuja si hp <= 40%maxhp). Cuidado al port:
   no unificar ni leer 0x20 como constante 32.
4. **setSkillBuff retorna u64** (unidad|gate<<32) — la parte alta es
   el gate del catalogo, no un codigo de error.
5. **Catalogo de skills stride 0x1a** para gates/tipo/bonus (2 tablas:
   una con +0 gate y +4 tipo, otra con bonus par a/b). Coincide con
   u52 (COMBATE/SKILLS).
6. **makeWrite/makeTempDataBuffer son infra de SAVE** (bloque 0x3ec):
   estan en BUFFS solo por rotulacion del catalogo; su consumo real
   llega con SAVE/LOAD (17 FALTANTE).
7. **createBackBuffer usa JNI + FBO OES**: para rayapp sera render
   target de raylib (no JNI); documentado como sustitucion minima,
   decision final en el port de ALFA/COORD.
8. Dependencias ya verificadas: initBuffStruct, searchCloseTarget,
   searchCloseTargetInsideRange, setHitNewPos, getBladeSkill (u52);
   getEffectTotalFrame, createEffectObject (u46); deletePet, updateSkill
   (u52); tabla dx/dy (u47).

## 4. Comando de verificacion

```
$ python3 tools/fase0_verify.py createBackBuffer deleteBackBuffer \
    deleteTempBuffer drawHeroBuffIcon drawMonsterBuffIcon \
    getPlusAbilityByBuf initUnitAffectedBuff initUnitUseBuff \
    makeTempDataBuffer makeWriteDataBuffer setSkillAffectedBuff \
    setSkillAllAffectedBuff setSkillBuff setSummonAffectedBuff \
    setSummonBuff updateBuffStruct updateSkillBuff      # 17/17 OK
```
