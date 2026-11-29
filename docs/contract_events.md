# Contrato del subsistema de EVENTOS

Fuente: desensamblado verificado de `libGameNDKLIB.so` (Ghidra 12.2) + los 278
`mapData_*.dat`. **Convención de direcciones: Ghidra; ELF = Ghidra − 0x10000.**
Estado: parseo validado contra los 2374 records de los 278 mapas (consumo
exacto a EOF); semántica verificada por desensamblado dirigido
(`/tmp` + capstone). Port C: `port/src/event.{h,c}`, CLI `events` /
`eventsim`, golden `tests/event_test.py` (556/556 volcados + tabla SV).

## 1. Funciones

| Función | Ghidra | Papel |
|---|---|---|
| `loadEvent` | 0x34584 | parsea el bloque de eventos del mapData |
| `putEvent` | 0x345dc | encola un disparo en el ring de triggers |
| `checkHaveEvent` | 0x34640 | `head != tail` |
| `eventGateCheck` | 0x34658 | marca tiles puerta (200) y celdas bloqueadas (0x7f) |
| `checkNpcBox` | 0x3447c | estado de la celda frontal de una unidad |
| `getStatusValue` | 0x3471c | tabla pura índice → umbral |
| `checkEvent` | 0x34890 | evalúa las condiciones de un record |
| `searchDialogCheck` | 0x34d40 | busca record por instrucción (dead code, §7) |
| `runEventOneLine` | 0x375b8 | matchea el slot del ring y ejecuta matches |
| `runResult` | 0x362ec | dispatcher de instrucciones (jumptable @0x3635c) |
| `runEvent` | 0x376e0 | drena el ring |
| `questEmoticonCheck` | 0x34e74 | emoticons de quest según records pendientes |

Estado (en el motor viven en el **struct del mapa**, `param_1`):
ring 40 slots × 6 shorts @+0x5476 (stride 0xC), `head` @+0x536C,
`tail` @+0x5370, `match_count` @+0x5374, `matches` @+0x5378,
count de records @+0x5368, records base ptr global *(0x89494),
unidades *(0x8935C) stride 0x1E0, dir table *(0x89490).
En el port todo eso vive en `EventEnv` (mismo orden/semántica).

## 2. Formato del record (loadEvent @0x34584)

Bloque de eventos del mapData en offset `17 + 4*w*h` (§2 de contract_map):

```
[count u8]  ->  count x  [n u8][n u16 LE]        (n <= 128; buffer 0x100 B)
```

Record (`s` = los n shorts LE):

```
s[0..5]                 trigger (6 shorts; putEvent encola exactamente 6)
s[6]                    ncond
s[7 + ncond*10]         limit  (= campo G de la ÚLTIMA condición)
s[8 .. 8+ncond*10)      condiciones, 10 shorts c/u
s[8+ncond*10 .. +limit*10)  instrucciones, 10 shorts c/u (type=9 siempre)
```

Cada condición/instrucción son 10 shorts: `type@0, B@1, C u32@2..3
(lo|hi<<16), op@4, D@5, E@6, A@7, F@8, G@9`.

Verificación empírica: los 2374 records de los 278 mapas cumplen
`8 + (ncond+limit)*10 == n` y el bloque termina exactamente a EOF.
En los datos reales `ncond <= 2` y `limit <= 4`; los topes del port
(`EVENT_MAX_COND 12`, `EVENT_MAX_INSTR 16`) salen del tamaño del buffer.

Triggers observados (inventario de callers de putEvent, grep en pdc):

| Llamada | Trigger | Origen |
|---|---|---|
| `putEvent(2, 0, x, y)` | [2,0,0,x,y,0] | ACTION_ATTACK_commonAct, setAllUnitPosition, unitWarMove (paso a celda) |
| `putEvent(2, 1, x, y)` | [2,1,0,x,y,0] | checkAndDo (celda bloqueada/NPC) |
| `putEvent(2, 2, x, y)` | [2,2,0,x,y,0] | checkAndDo (celda con objeto) |
| `putEvent(2, 6, 9, X)` | [2,6,0,9,X,0] | dialogKeyPressed/dialogTouch (X = global: 12, 257, 406, 407) |
| `putEvent(2, 7, 0x13, id)` | [2,7,0,19,id,0] | checkRunCutScene (**subtype 7 = cutscene**) |
| `putEvent(2, 0xb, 7, unit)` | [2,11,0,7,unit,0] | normalHitUnit/skillHitUnit/updateBossUnit/updateEnemyUnitCommon |
| `putEvent(2, 0xc, 0, 0)` | [2,12,0,0,0,0] | getRewardFromTarget |
| `putEvent(2, 0xd, 0, 0)` | [2,13,0,0,0,0] | updateDrawWar |
| `putEvent(2, 0xf, 3, v)` | [2,15,0,3,v,0] | drawWarStat |
| `putEvent(2, 0x10, 0x12, v)` | [2,16,0,18,v,0] | updateEventPlayTime/updateOurLeader |
| `putEvent(2, 10, 0, 0)` | [2,10,0,0,0,0] | checkMoreFieldSpawn |
| `putEvent(2, 0x18, 0x1c, p)` | [2,24,0,28,p,0] | setEventPopup |

(El slot guarda `[p1, (s16)p2, (s16)(p2>>8), p3, (s16)p4, (s16)(p4>>8)]`;
desensamblado 0x245fc..0x2461e.)

## 3. getStatusValue @0x3471c

Switch puro índice→umbral (los DAT del literal pool 0x3485c..0x3488c son
constantes; `param_1` no se usa). Identidad para 0..0x14 y para cualquier
índice fuera de la tabla (no hay default: devuelve el parámetro).

| idx | valor | idx | valor |
|---|---|---|---|
| 0..0x14 | identidad | 0x28 | 800 |
| 0x15..0x1a | 25,30,35,40,45,50 | 0x29 | 900 |
| 0x1b..0x1f | 60,70,75,80,90 | 0x2a | 1000 |
| 0x20 | 100 | 0x2b..0x31 | 1500..7000 (paso 1000, 0x2c=2000) |
| 0x21 | 200 | 0x32..0x34 | 8000,9000,10000 |
| 0x22 | 250 | 0x35..0x37 | 15000,20000,30000 |
| 0x23..0x25 | 300,400,500 | 0x38 | 100000 |
| 0x26..0x27 | 600,700 | 0x39..0x3a | 150000,300000 |

## 4. checkEvent @0x34890 (condiciones)

Recorre las `ncond` condiciones; devuelve 1 solo si TODAS pasan. La
comparación usa la jumptable de BYTES @0x34c4a (`target = 0x34c4a +
byte[op]*2`), compartida por los tipos 3/4/6/8/0x12:

```
op: 0:==  1:!=  2:>=  3:>  4:<=  5:<     (left OP right; op>=6: pasa)
```

| type | left | right | notas |
|---|---|---|---|
| 3 | `globals s16[B]` | `A` | |
| 4 | `tabla2 s16[B]` | `getStatusValue(A)` | |
| 6 | `qty(item B)` (u16 @found+2, 0 si no lo tiene) | `getStatusValue(A)` | |
| 8, B==0 | contador global s32 | `getStatusValue(A)` | solo ops 2..5 |
| 8, B==4 | s16 héroe +0x90 | `getStatusValue(A)` | solo ops 2 y 5 |
| 8, B==10 | `isRecipeAll()` | — | op0: pasa si !=0; op1: pasa si ==0 |
| 8, B==11 | `isCardAll()` | — | ídem |
| 8, otros B | — | — | pasan |
| 0x11 | playtime s32 (global +0xc) | `getStatusValue(A)` | solo ops 2/4/5 |
| 0x12 | `intvar u32[B]` | `getStatusValue(A)` | |
| 0x16 | `flagbyte(tabla0, B)` | — | op0: pasa si `flag == (getStatusValue(A)==0)` |
| 0x19 | `flagbyte(tabla1, B)` | — | ídem |
| 0x1a | byte global | `B` | solo op0: pasa si `byte == B` |
| 0x1b | `have(B) - used(B)` (slots 0/1/2) | `getStatusValue(A)` | **solo con param_3=1**; op2 falla → `putNewAlert(need, {0:6, 1:0xd, 2:0xc}[B])`; op5: pasa si `need > free` |
| 0x22 | byte global | — | op0: B==0 → pasa si byte==0; B==1 → pasa si byte!=0 |

Tipos ausentes del switch (0,1,2,5,7,9,10,0x13..0x15,0x17,0x18,0x1c..0x21):
pasan. `param_3` = 1 en runEventOneLine, 0 en searchDialogCheck.

## 5. runEvent / runEventOneLine / runResult

- `putEvent` @0x345dc: `tail = (tail+1 > 39) ? 0 : tail+1`; escribe el slot
  `[p1, (s16)p2, (s16)(p2>>8), p3, (s16)p4, (s16)(p4>>8)]`.
- `runEvent` @0x376e0: `while (head != tail) { head = (head+1 > 39) ? 0 :
  head+1; runEventOneLine(head) }`.
- `runEventOneLine` @0x375b8: matchea los 6 shorts del slot contra `trig[k]`
  de cada record; los que pasan `checkEvent(...,1)` van a `matches`; luego
  `runResult(idx)` por cada match.
- `runResult` @0x362ec: `id = instr[i].B − 3`; jumptable u16 @0x3635c
  (`target = 0x3635c + entry*2`); cada handler avanza a la siguiente
  instrucción (bloque compartido 0x37582/0x37596: `r6 += 0x14`, counter++,
  `if (counter >= limit) return`). Equivalente C: `for (counter = 0;
  counter < limit; counter++) switch(id) {...}`.

### Handlers (ids del jumptable)

| id | addr | semántica | port |
|---|---|---|---|
| 0 | 0x36462 | quest: D≠0→skip; `questState[C]=(s8)F`; F==0 currentQuest=C+removeQuestReceiveData; F==2 putQuestReceiveData (+si state[C]==2: quest2=C, byte=0x14; si no `putNewAlert(C,0)`); F==3 exp/gold de questDB[C*16 (+flag?8/0xc:0/4)], currentQuest=C, removeQuestReceiveData, `putNewAlert(C,1)` si state!=2, `getExp(exp)`+alerta 4, oro capped 2000000000+alerta 2; questEmoticonCheck | hook `on_quest(c, (s8)F)` |
| 1 | 0x3656a | flag: `globals s16[(s16)C]` op 0 set / 1 add / 2 sub con F u16; quirk 0x9a..0x9f no portado (§7) | hook `on_flag(idx, op, val)` |
| 3 | 0x3704c | items: D==1 dar (putItemToInven + `putNewAlert(amount,3)`/lleno `putNewAlert(C,5)`), D==2 removeItemFromInven, D==3 setDropItem frontal + play(0x1f,0); cantidad = getStatusValue(F) | hook `on_item(d, C, amount)` |
| 5 | 0x36f18 | recompensas: D==1 (C≤8: oro capped + alerta 2; otras ramas exp/var/flags), D==2 quitar oro (C==0), D==3 tirar frontal | hook `on_reward(d, C, amount)` |
| 7 | 0x36630 | diálogo/UI: D≠0→skip; switch(C) con tabla u16 INLINE @0x36650 (33 entradas, `target = base + entry*2`): C==0 → **diálogo escena F** (setGameStatusGamePlaying), C==2 tienda F (getItemListFromData+menú 0x15), C==11 setCutScene(F), C==1/4/5/6/7/9/12/15/16/18 menús/portal/vibración/cámara | hook `on_dialog(F)` (C==0) / `on_ui(C, F)` |
| 8 | 0x3714a | grupos: D==1 addNewUnit(tabla6B[C][2], tabla6B[C][4]) + dropUnit + partículas; D==2 deleteGroupUnit; tabla en pool del motor | hook `on_group(add, C)` |
| 11 | 0x3639a | teleport: C≠0→skip; removeUnitPosition; px=cOtP(D), py=cOtP(A); dropUnit si global==type; setGameStatusGamePlaying(1) | hook `on_teleport(D, A)` |
| 15 | 0x372b4 | `var u32[(s16)C] = getStatusValue(F)`; extras de globals si C==0/C>0 | hook `on_var_set(idx, value)` |
| 19 | 0x372e8 | D==1 → `flagbyte[(s16)C] = 1` + `putNewAlert(C, 0xf)` | `on_flag(C,3,1)` + `on_alert(C,0xf)` |
| 22 | 0x37306 | D==1 → ídem con `putNewAlert(C, 0x10)` | ídem |
| 25 | 0x3743c | D==0 → `putNewAlert((s16)C, 0xe)` | `on_alert(C,0xe)` |
| 26/27/30 | 0x373ba/0x37454/0x37328 | equipo/tiradas de dados | hook `log` + advance |
| resto (2,4,6,9,10,12..14,16..18,20,21,23,24,28,29) | 0x37582 | avance puro | no-op |

Cola común 0x37322 = `bl putNewAlert` (@0x5b350) + advance.

## 6. eventGateCheck @0x34658 y checkNpcBox @0x3447c

`eventGateCheck(map)` al cargar el mapa (paso 4 de la secuencia de carga,
contract_map §7), para cada record con `trig[0]==2`:

- `trig[1]==0`: si alguna `instr[j].B == 0xe` (id 11 = teleport) →
  `board u16[trig3*0x33 + trig4] = 200`, escrito en
  `map + 2 + (idx + 0x196c)*2` (pool 0x24714=0x196c; strh @0x246c8).
- `trig[1]==2` y `trig3,trig4 >= 0` → grid u8 `map + 0x4728 + 4 + idx = 0x7f`.

Ambos índices usan la convención del motor `idx = trig3*0x33 + trig4`
(trig3 = eje X del grid column-major). El port añade una guarda de rango
(`event_gate_check(ev, map_raw, max_idx)`: idx ∈ [0, max_idx)) que el
motor no tiene; los 278 mapas reales quedan dentro (idx máx =
50*51+50 = 2600; el grid u8 del board llega hasta idx 2771).

`checkNpcBox(map, unit, dir)` (desensamblado 0x2447c..0x24516):

```
tx = cPtO(px + dir_table[dir*2] * 0x12);  ty = cPtO(py + dir_table[dir*2+1] * 0x12)
si ty<0 o tx<0                     -> 1
w = (s8)map[+0x5155]; h = (s8)map[+0x5156]
si tx >= w o ty >= h               -> 1
occ = (s8)map[+0x4728+4 + tx*0x33 + ty]
occ == 0xff -> 0 ; occ == 0x7f -> 1
status = (s16)units[occ*0x1e0 + 0xa6]
status == 2 -> 1 ; devuelve (status == 1)
```

Devuelve 1 para "ocupado/sólido/fuera de mapa", 0 para celda vacía, y
`(status==1)` para NPC interactuable.

## 7. Quirks y decisiones del port

- **searchDialogCheck** @0x34d40: el binario escanea las instrucciones desde
  el short `ncond*10+15` (`adds r3, #0xf` @0x34da0) en vez de
  `8+ncond*10`. Empíricamente: base 15 → 0 matches en los 278 mapas;
  base `8+ncond*10` → 33 matches (records trig[1]∈{1,2}). Es dead code del
  motor original: se porta **tal cual** (con base 15) y por eso nunca
  matchea. `questEmoticonCheck` SÍ confirma el layout contiguo
  (lee instr_i.B @ s[10n+9]).
- **Quirk 0x9a..0x9f del handler 1**: con C en 0x9a..0x9f el motor además
  pone a 0 la tabla de flags `byte[(s8)(C+0x66)]` si valía 0xFF y avisa con
  `putNewAlert((s8)(C+0x66), 0x11)`. No portado (la tabla vive en el juego);
  documentado en event.c.
- **getStatusValue fuera de rango** devuelve el índice sin cambios (no 0).
- **Jumptables**: Ghidra las pierde (`__gnu_thumb1_case_uhi/uqi`); todas se
  resolvieron leyendo las tablas del ELF con capstone (bytes @0x34c4a para
  las ops; u16 @0x3635c para runResult; u16 inline @0x36650 en handler 7).
- **Handlers 26/27/30** (equipo/tiradas): solo log + avance fiel; pendiente
  portarlos si algún mapa los usa en la práctica.
- El estado del juego (globals, oro, items, quest DB, tabla de grupos) vive
  fuera del módulo, en `EventHooks` (estilo `boss.h`); hook NULL = el motor
  con ese global a cero / acción descartada.

## 8. Verificación

- `tests/event_test.py`: parser y simulador de referencia independientes en
  Python vs modos C `events` / `eventsim` para los 278 mapData
  (556/556 volcados idénticos) + tabla `getStatusValue` 0..0x40.
- `eventsim` ejercita: parseo, putEvent (reconstrucción del slot de 6 shorts
  desde 4 args), matching de trigger, checkEvent (estado a cero), dispatcher
  runResult con hooks de log y eventGateCheck sobre un struct crudo sintético.

## 9. Apertura de la historia: cadena de cutscenes del mapa 1 (RE 2025, sesion cutscene-run)

`setCutScene @0x3516c` tiene UN solo caller en .text: `runResult @0x362ec`,
caso instr `B==10` (id 7), sub-caso `C==11` (jumptable interna u16 inline
@0x36650, 33 entradas; la entrada 11 apunta a 0x36a80). Semantica del
sub-caso (0x36a6a..0x36a94):

```
ldrsh r0,[r6]          ; F (s16) de la instruccion actual
bl 0x7baf4             ; guarda F en global+0x11e ([r5-0xa1c]+0xfe+0x20)
bl 0x37582             ; avanza a la siguiente instruccion (r6 += 0x14)
setUnitStatus(leader,0)  ; 0x68df0 con [r5-0xb9c]
ldrb r0,[r6]           ; F & 0xff
bl 0x3516c             ; setCutScene(F)
```

R6 = &F de la instruccion en curso: runResult @0x362ec deriva
`r6 = tabla + (idx*0x80 + ncond*10 + 0x10)*2` (0x3631e..0x3633a), es decir
&instr[0].F (la tabla de records del mapa, 256 B/record, ncond en +0xc);
`r6-0xe` = &instr[0].B y el switch externo es `(B - 3)` sobre la tabla
@0x3635c. En la instruccion B==10/C==11, `F & 0xff` = **id de cutscene**.

Cadena real de la apertura (mapData_1, 6 records; verificacion con
`paperdoll <root> events 1`):

| rec | trigger | cond | instrucciones | efecto |
|---|---|---|---|---|
| 0 | [2,4,0,0,0,0] | tipo 3: globals[0]==13 | B=10 C=11 A=0x13 F=3 | **setCutScene(3)** (inicio de partida) |
| 4 | [2,7,0,19,3,0] (fin cutscene 3) | - | B=11 C=212 (x3, grupos 212 entradas 0/1/2) + B=10 C=11 F=4 | addNewUnit x3 + **setCutScene(4)** |
| 1 | [2,7,0,19,4,0] (fin cutscene 4) | - | B=3 (quest C=0 F=2) + B=28 | quest + no-op |
| 2 | [2,15,0,3,0,0] (drawWarStat) | - | B=3 (quest C=0 F=3) + B=10 C=11 F=5 | quest[0]=3 + **setCutScene(5)** |
| 3 | [2,7,0,19,5,0] (fin cutscene 5) | - | B=14 | no-op/portal |
| 5 | [2,4,0,0,0,0] | sin cond | B=10 C=10 A=12 F=4 | sub-caso C=10 (0x3670c) |

Cutscene **3 = la inicial de partida nueva** (disparo: trigger B=4 +
globals[0]==13). Cross-check narrativo: cutsceneData_3 encadena los
dialogos 0 y 1 (los dos primeros del corpus ES: la tortura de Marduk
"¿Dónde está la chica?" / "¡Duque Marduk!"), la 4 los 3,4,5 (batalla del
pueblo, "¡¡Celty!!", "Hoy es el fin, duque Marduk") y la 5 los 6,7,8,9
(resurreccion en el circulo magico, "Conviértete en mi «Hoya»"). El orden
de dialogos del corpus sigue exactamente la cadena 3 → 4 → 5.

Mecanismo por frame (caller unico de runCutScene: 0x65dce, dentro del
update de gameplay @0x65xxx):

```
bl 0x34098              ; gate: ¿cutscene activa? (r0 != 0 -> si)
bl 0x35274              ; checkRunCutScene: count >= total ->
                        ;   putEvent(2,7,0x13,id) + setGameStatusGamePlaying(...)
subs r4, r0, #0
beq -> liberar los 12 steps (free(cutSceneData[i]), 0x7bfc4 = free) y fin
runCutScene(cutSceneDataCount)   ; ldrsb [global 0xfffff62c]
bl 0x77060              ; update por frame comun
```

`runCutScene @0x352c8` = dispatcher por-step: `step = cutSceneData[count]`
(array de punteros instalado por setCutScene, malloc(0xc)/step) y switch
sobre `step[1]` (op, 0..0xb, case_uhi con tabla @0x352ec): handlers
op0=0x53344, op1=0x543b8, op2=0x38b4e, op3=0x3990a, op4=0x4232c,
op5=0x3b582, op6=0x398cc, op7=0x478ec, op8=0x398ee, op9=0x5332e,
op10=0x548f6, op11=0x3e306 (fuera del cuerpo, regresan por cola comun).
