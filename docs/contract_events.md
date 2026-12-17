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
| 11 | 0x3639a | teleport (COMPLETO en zone.c, `zone_teleport`; ver contract_map §7.4): C≠0→continue (bl 0x37582 = cola del loop); nextFieldMap = (s16)op @0x363b6; removeUnitPosition(board, cPtO(px), cPtO(py), lider) @0x363ea; lider.px/py = cOtP(D)/cOtP(A) @0x363f8/0x3640c; mismo mapa -> dropUnit(board, cPtO(px_NUEVOS), cPtO(py_NUEVOS), uid, 0) + setGameStatusGamePlaying(1) @0x36454..5a (quirk: lee los px/py YA actualizados); otro mapa -> setGameStatusGamePlaying(0) = maquina de recarga | hook `on_teleport(op, D, A)` = (map_id, tx, ty) |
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
| 0 | [2,4,0,0,0,0] | tipo 3: globals[0]==0 (comparando A@7=0 via ev_op ==; E@6=13 NO lo lee el tipo 3, checkEvent @0x34890) | B=10 C=11 A=0x13 F=3 | **setCutScene(3)** (inicio de partida) |
| 4 | [2,7,0,19,3,0] (fin cutscene 3) | - | B=11 C=212 (x3, grupos 212 entradas 0/1/2) + B=10 C=11 F=4 | addNewUnit x3 + **setCutScene(4)** |
| 1 | [2,7,0,19,4,0] (fin cutscene 4) | - | B=3 (quest C=0 F=2) + B=28 | quest + putNewAlert(3, 0xe) |
| 2 | [2,15,0,3,0,0] (drawWarStat) | - | B=3 (quest C=0 F=3) + B=10 C=11 F=5 | quest[0]=3 + **setCutScene(5)** |
| 3 | [2,7,0,19,5,0] (fin cutscene 5) | - | B=14 C=0 D=13 A=11 | teleport del lider a (13,11) |
| 5 | [2,4,0,0,0,0] | sin cond | B=10 C=10 A=12 F=4 | globals[143]=(s16)4 @0x36a68 (corre en la ENTRADA al mapa junto al rec 0) |

Cutscene **3 = la inicial de partida nueva** (disparo: trigger B=4 +
globals[0]==0; getStatusValue(0)=0 con initGamePlaying @0x636c8 poniendo
globals a 0). Cross-check narrativo: cutsceneData_3 encadena los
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
(array de punteros instalado por setCutScene, malloc(0xc)/step; r6 =
steps[r7] @0x352d8 con r7 = count @0x352ce) y switch sobre `(s16)step[1]`
(op; si op > 0xb -> tail @0x352e6; si no case_uhi 0x7e9a4 con tabla u16
inline @0x352ec, handler = 0x352ec + entry*2): op0=0x35304, op1=0x354c2,
op2=0x35574, op3=0x355f8, op4=0x3564a, op5=0x3567a, op6=0x356cc,
op7=0x357a2, op8=0x3580e, op9=0x3583c, op10=0x358e8, op11=0x3591c.

### Interprete runCutScene @0x352c8: modelo de ejecucion (RE completo)

```
r7 = count (0x352ce)            ; el dispatcher 0x352d2 reindexa con r7
loop:
  step = steps[r7]              ; 0x352d8
  handler por op (0..0xb)
  completo?: checkFinishScene[r7]=1 (0x359e6/0x35a72) + count byte++ (0x359ee)
  tail 0x359f8: si (s16)step[0] != 0 -> return (0x35a80)
                si gate byte @0x894E8 != 0 -> return (siempre 0: unico
                  writer setCutScene 0x3522e; sin writers en .text)
                pass @0x894F4 = -1 (0x35a16), img_a @0x894F8 = -1 (0x35a20),
                img_b @0x894FC = -1 (0x35a26), r7 = (s8)(r7+1) (0x35a14)
                bl 0x352d2 -> siguiente step EN EL MISMO frame
```

- El `bl 0x352d2` re-entra SIN push lr: la "recursion" es un bucle plano;
  solo se sale por el pop final 0x35a80. Los r7 del tail se descartan al
  salir; el avance persistente es solo el count byte.
- Los steps que esperan sin completar (fade a medio ir, imagen con pass
  < umbral, unidad en camino) NO avanzan count -> re-corren el frame
  siguiente. El flag step[0] de un step previo con stop evita que un step
  posterior complete y se los salte (los datos de las cutscenes 3/4/5
  cumplen esto: todo step de espera lleva step[0]=1).
- El walk del op0 sub2 (0x35a2c: setUnitStatus(unit,1) + moveMapP 3px con
  la tabla de direccion @0x89490 + updateCamera 0x34098) acaba en
  `b 0x359f8`: TAMBIEN pasa por el tail.
- Escaneo de llegada del op0 sub2 (0x35454..0x3546a): completo si
  checkFinishScene[0..r7-1] son todos != 0 (compara contra r7 CORRIENTE,
  0x35466 `cmp r2,r7`, no contra el count original).
- `passCutScene` @0x894F4 NO la toca setCutScene (0x3519c..0x35230): se
  hereda entre cutscenes encadenadas. La avanza `drawCutScene @0x58154`
  (render, un caller 0x666c0 en el paint del juego): img_a @0x894F8++ por
  frame (0x5817a); si img_a > 0x1e (0x5818c): pass = (u8)pass+1 (0x58196)
  y img_a = (s16)img_b (0x58192; img_b solo elige variante de dibujado:
  0 -> nada, 1 -> bl 0x58a88, otro -> bl 0x58c2e). Incondicional: pass
  sube ~1 cada 31 frames haya o no imagen activa.

### Handlers (todos con direccion; "completa" = checkFinish + count++)

| op | dir | sub | semantica |
|---|---|---|---|
| 0 | 0x35304 | - | seleccion de unidad: s3==0 -> primer isHeroUnit @0x68d48 en 0x28 unidades (stride 0x1e0); s3>0 -> (short)unit+0x2 == s3; no encontrada y sub!=4 -> lider *(u32*)0x89318 (0x35376) |
| 0 | - | 0 (0x35382) | setUnitStatus(unit,0) @0x68df0; completa |
| 0 | - | 1 (0x35388) | setUnitDirection(unit,(s8)s4) @0x68de8; completa |
| 0 | - | 2 (0x35396) | mover a tile (s4,s5): gate!=0 -> removeUnitPosition/cOtP/setUnitMapObjPosition (0x353b4) y completa; si no cPtO @0x70d10 de +0x92/+0x94: si distinto -> walk 0x35a2c (sin completar); si no setUnitStatus(unit,0) + scan checkFinishScene[0..r7-1] (0x35454): todos 1 -> completa, si no espera |
| 0 | - | 3 (0x3546c) | setUnitStatus(unit,4); completa |
| 0 | - | 4 (0x35476) | addNewUnit((s16)s3,2) @0x56df8 + dropUnit(map,s4,s5,*ret,1) @0x338cc; completa |
| 0 | - | 5 (0x354b4) | deleteGroupUnit(2,(s16)s3) @0x59088; completa |
| 1 | 0x354c2 | 0 | gate==0: setCamera(map,1,s4,s5) @0x33fe4 + updateCamera @0x34098: != 0 -> completa, 0 -> espera; gate!=0: setCamera(map,0,s4,s5) instantaneo y completa |
| 1 | - | 1 (0x35544) | setCamera(map,2,-1,(s8)unit->byte0) con la misma seleccion (fallback lider 0x35a78); completa |
| 2 | 0x35574 | 0/1 | quest: estado u16 @0x8949C[s3] = 3 (sub0, + removeQuestReceiveData 0x56ca4 + putNewAlert(s3,1)) o 2 (sub1, + putQuestReceiveData 0x56c58 + putNewAlert(s3,0)); questEmoticonCheck(map); completa (nunca espera) |
| 3 | 0x355f8 | 0/1 | item: putItemToInven(s3,s4) (si 0 -> alerta 3) / removeItemFromInven(s3,s4); completa |
| 4 | 0x3564a | 0/1 | sonido: gate==0 -> play(s3) / BGM_StopMusic+stop; completa |
| 5 | 0x3567a | 0 | gate!=0 -> espera; latch @0x89480: vib(s3) + setShake((s8)s4,4) + updateShake; completa |
| 6 | 0x356cc | 0 OUT | nivel u16 @0x89488: gate!=0 -> 0 y completa; > 15 -> -15 y espera; si no 0, flag @0x89484 = 0 y completa |
| 6 | - | 1 IN | 1a ejecucion (latch @0x89480): flag=1 + u32 @0x89484 = 0; nivel < 0xf0 -> +15 y espera; si no 0xff y completa |
| 6 | - | 2/3 | escribe 1/2 en byte @0x894F0 (signo abierto) y completa |
| 7 | 0x357a2 | 0 | teleport: global u16 = s3; cOtP(s4),cOtP(s5) @0x70d04 -> unit lider +0x92/+0x94; si global coincide -> setAllUnitPosition + setGameStatusGamePlaying(1); completa |
| 8 | 0x3580e | 0 | dialogStore @0x893A4 = s3; completa + setGameStatusGamePlaying(2) @0x5a8c4 (el sistema de dialogo toma el control; al cerrar, el caso status 2 @0x65cfe restaura el status de retorno @0x89378 via nextDialogSetting @0x5a6b8 con timer de cierre 0x14 @0x89AEC) |
| 9 | 0x3583c | 0/1 | createEffectObject (sub0: unidad por id s4 con fallback lider, tile/dir de la unidad; sub1: cOtP(s4/s5)); completa |
| 10 | 0x358e8 | 0 | espera: latch @0x89480 -> contador u16 @0x894E4 = -1; contador++; != (s16)s3 -> espera; igual -> completa |
| 11 | 0x3591c | 0/1 | imagen: pass == -1 -> pass=0, img_a=0, img_b=sub, loadCutSceneImage (bl 0x570c0); espera mientras pass < 7 (sub0, 0x359d2) / < 3 (sub1, 0x359b6); al pasar pass=-1, img_b=-1, freeCutSceneImage @0x571d8, completa |

Port: `cutscene_run` en `port/src/cutscene.c` (hooks estilo EventEnv en
`port/src/cutscene.h`); ops 2,3,4,5,7,9,10 no los usa la apertura (3/4/5
solo usan 0,1,6,8,11): el port los reporta por el hook log y completa
(minima adaptacion, regla ENV 0.1). CLI: `paperdoll <root> cutscene run
<id> [frames]` con hooks de grabacion; golden `tests/cutscene_run_test.py`
(cs3 = 226 frames con pacing real de imagen, cs4 = 10, cs5 aislado = 115
y sin IMG: ver nota del test sobre passCutScene heredado).

### Cableado del nuevo juego (rayapp.c, RESUELTO)

- `world_setup`: carga **mapData_1.dat** (la cadena de intro vive ahi;
  initGamePlaying @0x636c8 pone globals a 0 y solo asi el rec 0 dispara),
  lider en (13,12) dir 4 (init de partida nueva @0x5253c: cOtP(0xd)/
  cOtP(0xc) @0x52680-0x5268c + setUnitDirection(leader,4) @0x52670;
  siguiente_map=3 @0x52674 con atribucion abierta, ver abajo) y sin
  dialogo demo.
- Primer frame de APP_PLAYING: `putEvent(2,4,0,0)` @0x65886
  (updateGamePlaying, estado 8, al completar la carga) + event_run.
- Handler 7 de runResult @0x36630, jumptable @0x36650: C==0 -> dialogo F;
  **C==10 (0x36a68)** -> globals[143]=(s16)F (ldrsh + bl 0x7baf4);
  **C==11 (0x36a80)** -> el MISMO prefijo globals[143]=(s16)F @0x36a6a +
  setUnitStatus(leader,0) @0x36a88 + setCutScene(F&0xff) @0x36a92. En el
  port: hook `on_cutscene` (event.h/c) + `on_flag(143, 0, F)` para el
  prefijo comun; C==10 y C==11 comparten el prefijo (rec 5 del mapa 1
  usa C==10 en la entrada al mapa).
- Rama status 6 del bucle (0x65d9e): pacing drawCutScene @0x58174-0x58196
  (img_a++ por frame; > 0x1e -> pass++ e img_a=(s16)img_b) + cutscene_run;
  sin input ni simulacion de unidades. Op 8 abre el dialogo (status 2
  @0x5a8c4): el interprete NO corre con dialogo abierto y el dialogo se
  avanza con E/tap; al cerrar, nextDialogSetting @0x5a6b8 restaura la
  cutscene SIN putEvent(2,6,9) (ese es el cierre de dialogKeyPressed
  @0x5abac en juego).
- on_end = checkRunCutScene @0x35274: putEvent(2,7,0x13,id) + event_run;
  los records [2,7,0,19,id] encadenan (3->4 via rec 4, 5 via rec 2).
- Overlay del fade: flag @0x89480 (IN lo activa @0x3574a junto a u32
  @0x89484=0; OUT lo quita al completar @0x356ec-0x35708) + nivel u16
  @0x89488, alpha = 255 - nivel (0=negro, 0xff=visible). En bss flag=0:
  sin overlay.
- Verificado headless (RAYAPP_AUTOPLAY=1, hook de verificacion estilo
  RAYAPP_MM_OVERLAY): cs3 START -> END -> rec4 (on_group x3 + cs4 START)
  -> walk op0 sub2 real (lider a (16,20)) -> cs4 END -> rec1. Evidencia:
  docs/evidencia/newgame_intro_mapa1.png. cs5 requiere el productor del
  trig (2,15,3,x): **drawWarStat @0x5bfd4** guia de quest @0x5cc16
  (byte==0x19; dispara con el estado de la tabla de quests), sin portear
  (lote f).

Preguntas abiertas (no bloquean): writer del gate byte @0x894E8 (unico
writer encontrado: setCutScene =0; candidato indirecto: setUnitStatus
@0x68df0 limpia *(u8*)(*(u32*)0x893A0) para heroes con status 4/6/0xb/0x2d);
significado exacto de 0x894F0 (op6 subs 2/3); 0x58c2e/0x58a88 (variantes
de drawCutScene, nombres no en INDEX); **atribucion del sitio A**
(@0x5253c: estado de menu 30/31 + popupType 4->0x14 -> init de partida
nueva + next_map=3; setPopupType(0x14) tambien aparece en forge*
(forgeEnchant/forgeMelting/forgeSoketting) y los writers de 0x893D4 (30/31)
no se localizaron por escaneo de inmediatos); **spawn real de los 3 heroes**
en el flujo de carga original (selectHeroTouch solo hace setLoadType(1);
BL a addNewUnit ELF 0x46df8 en 0x4547e/0x45fa8/0x4607e/0x47226/0x4734e/
0x4a0ce/0x5a86e/0x5a9ce sin patron claro de 3 spawns); **imagenes de
cutscene**: loadCutSceneImage @0x570c0 construye rutas en runtime y no hay
ficheros en res/cutsceneImage (hook image_load no-op documentado);
**tabla de quests bss** (puntero @0x8980c, la lee el op 2 y drawWarStat).

## 10. Familia touch-event (u211, 2026-12-15 sesión 2) — entrada táctil Java→nativo

Record de estado: **m_stTouchEvent 0x1066d0** (24 B, símbolo .dynsym;
slot 0x7932c): +0 = pos actual (x en view != 2, y en view 2); +4 = base
espejo − x; +8 = pos de press; +0xc = base espejo − x de press; +0x10 =
flag init; +0x11 = flag "pressed". La "base espejo" = *(u32*)(*(u32*)
0x79300) = *(u32*)0xf0974 (variable .data, valor estático "ITEM"/
0x4d455449 — la rellena el motor en runtime; HIPÓTESIS: ancho de
pantalla para espejar x; pendiente runtime). getViewType 0x691d8 == 2
selección del eje (view 2 = ¿iPad/landscape invertido?).

- **initTouchEvent 0x22e50..0x22e6a**: updateTouchPressCounter 0x22e30 +
  si m_stTouchEvent[+0x10] == 0 → = 1. Caller único: paintGame2 @0x22f62
  (por frame). Exportada en .dynsym (0x22e51).
- **pressGameTouchEvent 0x22d74..0x22db8** (r0=x, r1=y):
  getViewType(); m_stTouchEvent[+0x10] = 0; +0 = (view==2 ? x : y);
  si view != 2: +4 = *(0xf0974) − x; +0x11 = 1; +8 = y (o x si view 2);
  +0xc = *(0xf0974) − x (ídem); +0x14 = 0.
- **dragGameTouchEvent 0x22db8..0x22dea**: +0 = (view==2 ? x : y);
  si view != 2: +4 = *(0xf0974) − x.
- **releaseGameTouchEvent 0x22dec..0x22e24**: +0 = (view==2 ? x : y);
  si view != 2: +4 = *(0xf0974) − x; +0x11 = 0.
- **pressTouchEvent 0x23104..0x2318c** (EXPORTADA .dynsym 0x23105; Java
  Java_..._ndkTouchPress @0x1b3bb → tail-call): gate checkReturnKey
  0x60b88 != 0 → return; si *(u8*)0x1ec180 (slot 0x7920c) != 0 → escala
  x' = *(int*)0x1ec198 * x / *(int*)0x1ec1a0, y' = *(int*)0x1ec194 * y /
  *(int*)0x1ec19c (__divsi3; globals de métrica de pantalla 0x1ec19x);
  readyTouchPress 0x22d60 != 0 → pressGameTouchEvent(x', y') + isPad
  0x6c090() ? gamePlayingPressTouch4iPad 0x5092c(x, y, 0)
  : gamePlayingPressTouch 0x5053c(x, y, 0).
- **releaseTouchEvent 0x2318c..0x23204** (EXPORTADA 0x2318d; Java
  ndkTouchRelease @0x1b3c7): misma escala condicional;
  releaseGameTouchEvent(x', y') + isPad ? gamePlayingReleaseTouch4iPad
  0x50c84(x, y) : gamePlayingReleaseTouch 0x50854(x, y).
- **dragTouchEvent 0x23204..0x23288** (EXPORTADA 0x23205; Java
  ndkTouchDrag @0x1b3d3): misma escala condicional;
  dragGameTouchEvent(x', y') + isPad ? gamePlayingPressTouch4iPad(x, y,
  1) : gamePlayingPressTouch(x, y, 1) — el drag reusa el handler de
  press con flag r2 = 1.
Callers (blsweep + .dynsym): los Game* tienen UN caller cada uno (los
exportados @0x23154/0x2324c/0x231cc); initTouchEvent ← paintGame2
@0x22f62; los exportados los llama Java (wrappers JNI 0x1b3bb/0x1b3c7/
0x1b3d3, ver contract_jni.md).

### 10.1 updateTouchPressCounter 0x22e30..0x22e4a (u229, addendum) — contador de frames desde el press

11 halfwords, sin stack ni callee:
```
p = *(GOT 0x7932c)            ; pool @0x22e4c = 0x564f6, add pc → 0x7932c
                              ; (el valor estático del slot = 0x1066d0 m_stTouchEvent)
v = *(int*)(p + 0x14)         ; ldr r2,[r3,#0x14] @0x22e36
if (v < 0) return;            ; blt @0x22e3a
if (v <= 9) v = v + 1;        ; cmp/bgt; adds r2,#1 @0x22e40
else       v = -1;            ; movs r2,#1 + rsbs r2,r2,#0 @0x22e44-46
*(int*)(p + 0x14) = v;        ; str @0x22e48
```
Semántica: **contador de frames transcurridos desde el press** sobre
m_stTouchEvent[+0x14] (el campo que pressGameTouchEvent pone a 0 en cada
press, §10). Cada frame initTouchEvent (su ÚNICO caller BL, blsweep:
bl @0x22e52; initTouchEvent ← paintGame2 @0x22f62) lo incrementa.
QUIRK del rango: el rango de incremento es [0,9] — al llegar a 10 el
contador SALTA a -1 en un solo frame (no 10→11), y el guard `v < 0 →
return` congela -1 para siempre: -1 = "pulsación larga o touch ya
liberado sin press nuevo". Lectores verificados (==1 = "pulsado hace
exactamente 1 frame", edge-detector de press fresco):
- buttonInfoWindowTouch 0x2d978 (FALTANTE): getTouchEvent @0x2d9a0 →
  `ldr r3,[r0,#0x14]` @0x2d9a4 + `cmp r3,#1` @0x2d9a8; ==1 → snapshot
  del scroll (r7 = getItemInfoTotalLine) a bss 0x10e978 @0x2d9b0.
- buttonInfoWindowTouch2 0x35924 (PORTADA main.c/shop.c): mismo patrón
  @0x35950-56; ==1 → snapshot a bss 0x10e976 @0x3595c.
El resto de lectores potenciales (ventana 0x60 tras cada uno de los 42
bl 0x22e24 del barrido) usan [sp,#0x14] (slot de stack, no el campo).

## 11. Cluster quest book: UI del libro de quests (u212, 2026-12-15 sesión 2)

Los tres handlers del menú quest book (menú in-game 0x1c) los despacha
**gameMenuPaint 0x520b8** (ELF; Ghidra 0x620b8): BL draw @0x422ca, BL touch
@0x422da, BL key @0x422de (blsweep, un caller cada uno). La búsqueda de
quests, **checkShowQuest 0x33db0** (Ghidra 0x43db0), ya está PORTEADA y
documentada (port/src/questbook.c + questbook.h, jornada anterior; filas
PORTADA en SUBSISTEMAS.md) — aquí solo se citan sus puntos de uso. Sus
globals (0x110af8 show_flag / 0x110afc show_index / 0x110afa show_value,
tablas 0xcb904 y 0xcb820, valores 0x110c6e) ya están en globals.md y
questbook.h; este trazado las confirma 1:1 (slots 0x79808/0x79810/0x79814/
0x7980c/0x79818/0x79498, elfread).

Estado propio del libro (todo .bss, resuelto por pool GOT, ancla r4 =
0x79eb4):
- **0x110b00** (s16, GOT 0x79424): total de quests en la lista. Ya en
  globals.md (getQuestList 0x29910).
- **0x110b02** (u16[] plano, GOT 0x79670): lista de questIds. Ya en
  globals.md. 6 filas visibles por página; página = cursor/6.
- **0x10ea3d** (u8, GOT 0x796fc): CURSOR ABSOLUTO del quest book (índice
  seleccionado 0..count−1). Amplía la nota "init flag" de globals.md: en
  este menú funciona como cursor; changeInGameMenu lo reinicia al entrar.
- **0x10ea3e** (u8, GOT 0x796f0): fila/selector del menú in-game (ya en
  globals.md); el quest book lo escribe a 5 al salir con tecla y a 6 al
  salir con la X.
- **0x1066f4** (int, GOT 0x79258): código de tecla; **0x1066f8** (u8, GOT
  0x79254): gate de popup/menú activo (Key retorna si == 0, @0x33e8e..98).
- **0x10ee04** (struct draw, GOT 0x792b8): +0x10 = dato del icono de página
  (GRP_DrawSubImage), +0x98 y +0x9c = handles de imagen de los assets fijos
  inferiores (ldr [r5+0x98]/[r5+0x9c] @0x34570/0x34582).

Tablas .data del quest book (contenido verificado con elfread):
- **0xcb904** — main quests, 73 records × 8 B: {s16 id; s16 idxObjetivo;
  s16 idxProgreso; s16 meta}. rec0 = {0x3c, 0xb4, 0x24, 0x0f}.
- **0xcb820** — side quests, 38 records × 6 B: {s16 id; s16 itemId; s16
  meta}. rec0 = {0x09, 0x2d8, 0x01}. El progreso de una side = conteo del
  item en inventario: searchItemFromInven 0x6295c(itemId) → *(u16*)(it+2).
- **0xd8c90** — byte por questId: 0 → color ámbar 0xf5b802, ≠0 → azul
  0x68a5f1 (ldrsb @0x342a4 / @0x34076; contenido casi todo 0; bytes 0 y 7
  = 2). HIPÓTESIS: categoría/quest destacada.
- **0xd6227** — nombres: clave KEY_STR_n por entrada, stride 0x31 (49 B);
  entrada 0 = "KEY_STR_1621" (GL_DrawString la localiza, ver abajo).
- **0xcbbce** — texto de la quest: stride 0xFF (255 B); entrada id =
  "QUEST_EXP_<id>" (entrada 0 = "QUEST_EXP_0").
- **0x102210** — objetivos main: stride 0x39 (57 B), claves KEY_STR_n
  (entrada 0 = "KEY_STR_261"). globals.md ya lo conoce como CHAR_NAME con
  "clave en +8": aquí la clave de la entrada k está en 0x102210 + 0x39*k
  (+0) — reconcilar en el port.
- **0xf69ad** — objetivos side: stride 0x2d (45 B); entrada 0 =
  "KEY_STR_753".

### inGameMenuQuestBookTouch 0x33c54..0x33d96

getTouchEvent 0x22e24 → r4 = touch {x@0, y@4} (0x33c58); ptr cursor =
*(GOT 0x796fc) = 0x10ea3d, snapshot [sp,0x14] (0x33c5e..68); readyTouchPress
0x22d60 != 0 → return (0x33c6a..74). Firma observada de isTouchInBox
0x22fac: (tx, ty, x, y, w, h) — r2 = x, r3 = y, [sp] = w, [sp+4] = h.
- **Página arriba** (0x33c76..9e): isTouchInBox(tx, ty, 0xa, 0x10a, 0x28,
  0x28); si hit y (s8)cursor > 5 → cursor −= 6 (strb @0x33c9c). Si cursor
  <= 5 no hace nada.
- **Página abajo** (0x33ca0..fc): isTouchInBox(tx, ty, 0xd7, 0x10a, 0x28,
  0x28); hit → nPag = ceil((s16)*0x110b00 / 6) (__divsi3 0x6e9b8 +
  __aeabi_idivmod 0x6ea94, resto > 0 → +1, @0x33cbe..e0); si (s8)cursor + 6
  < nPag*6 → cursor += 6 (strb @0x33cfa).
- **Filas i = 0..5** (loop 0x33cfe..5a; y = 0x36 + 0x25*i, [sp,0xc] init
  0x36 @0x33d00, += 0x25 @0x33d54): isTouchInBox(tx, ty, 0x14, y, 0xdc,
  0x21) @0x33d14; hit → check (s16)*(0x110b02 + 2*i) >= 0 (@0x33d22..2c —
  QUIRK 2 abajo); *0x10ea3e = i (strb @0x33d34); cursor = 6*((s8)cursor /
  6) + i (@0x33d36..4c, div + muls + adds + strb).
- **X de salida** (0x33d5c..8e; solo se evalúa si ninguna fila fue tocada):
  isTouchInBox(tx, ty, *0x1ec190 − 0x28, [sp,8], 0x28, 0x28) — y = [sp,8] =
  flag residual de la última fila = 0 (QUIRK 5); hit → setGameStatusGameMenu(4)
  0x29eac @0x33d78; changeInGameMenu(0x1c, 0) 0x2cbb0 @0x33d80; *0x10ea3e =
  6 (r6 = contador del loop ya terminado) @0x33d8c; play(0x1c, 0) 0x58a20
  @0x33d8e.

### inGameMenuQuestBookKey 0x33e5c..0x34144

nPag = ceil((s16)*0x110b00 / 6) (0x33e5c..8e); gate *(u8*)0x1066f8 == 0 →
return (0x33e8e..98); k = *(int*)0x1066f4 (0x33e9a..9e). Switch:
- **k == 0x30 o −0x10** → 0x340cc: changeInGameMenu(0x1c, 0) @0x340d0;
  *0x10ea3e = 5 (pool f83c → slot 0x796f0, strb @0x340dc); play(0x1c, 0)
  @0x340e0.
- **k == −3 o 0x32** (izq/arriba) → 0x33eee: si (s8)cursor > 0 → cursor −= 1
  (subs #1 @0x33ef6, strb @0x33f56).
- **k == −2 o 0x38** (der/abajo) → 0x33efe: cursor = (u8)(cursor + 1)
  (0x33f02..0c); límite: si (s8)cursor >= nPag*5 → cursor = nPag*5 − 1
  (0x33f0e..24; QUIRK 3).
- **k == −4 o 0x34** → 0x33f28: si (s8)cursor > 4 → cursor −= 5 (subs #5
  @0x33f32, strb @0x33f56).
- **k == 0x36** → 0x33f3a: si (s8)cursor + 5 < nPag*5 → cursor += 5
  (0x33f3c..54; QUIRK 3).
- **k == −5 o 0x35** (selección) → 0x33f5a: gate (s8)cursor < count
  (0x33f5e..6a); id = (s16)*(0x110b02 + 2*cursor) @0x33f6c..72;
  checkShowQuest(id) @0x33f74; state = (u16)*0x110af8 (0x33f78..92); si 0 →
  0x34092 (popup sin progreso); target = state==1 ? recA[idx][3] (0xcb904 +
  8*idx, ldrh +6, @0x33fa4..b2) : recB[idx][2] (0xcb820 + 6*idx, ldrh +4,
  @0x33fb4..c2); progress = (s16)*0x110afa (@0x33fca..d0).
  - progress < target (0x34002): claveTexto = 0xcbbce + 255*id (255*id =
    (id<<8) − id, @0x34010..16; base 0xcbbce en [sp,8] pool f968);
    sprintf(0x10675c, "%s|`1%s|( %d/%d )$" @0x760C0, claveTexto,
    claveObjetivo, [sp]=progress, [sp+4]=target) @0x34060; claveObjetivo =
    state==1 ? 0x102210 + 0x39*recA[idx][1] (@0x34020..36) : 0xf69ad +
    0x2d*recB[idx][1] (@0x34038..4e).
  - progress >= target (0x33fdc, completada): sprintf(0x10675c,
    "%s|`3-…-$" @0x760B1, claveTexto) @0x33ff4 (markup de color del motor
    de texto; las claves KEY_STR viajan dentro del buffer — HIPÓTESIS: el
    popup las localiza al pintar; verificado que GL_DrawString sí llama
    getLocalizedString).
  - común (0x3406e..c4): typeByte = (s8)*(0xd8c90 + id) @0x3406e..76;
    r1 = type==0 ? 0xf5b802 : 0x68a5f1; setPopupInfo 0x2b334(r0 = 0xd6227 +
    0x31*id (clave nombre), r1 = color tipo, r2 = 0x10675c, r3 = 0xfff9d7
    (COLOR literal — confirma la nota de u208/u210), [sp] = −1 (rsbs
    @0x34084..86), [sp+4] = 0x17) @0x340c4; play(0x1b, 0) @0x340c8+de
    (compartido con el caso 0x30).
  - state == 0 (0x34092..c4): igual pero r2 = 0xcbbce + 255*id
    (@0x340b0..ba) y mismos [sp] = −1, [sp+4] = 0x17, r3 = 0xfff9d7.

### drawInGameMenuQuestBook 0x34144..0x34592

1. **Cálculos** (0x34144..a8): count = (s16)*0x110b00; nPag = ceil(count/6)
   (r5); page = (s8)*0x10ea3d / 6; base_idx = 6*page → [sp,0x20]
   (@0x34160..82); fila seleccionada = cursor % 6 → [sp,0x38] (resto del
   idivmod, @0x34188..92); ptrs de pantalla r6 = 0x1ec190, r7 = 0x1ec18c,
   [sp,0x34] = 0x1ec188 (0x341aa..fa).
2. **Panel** (0x341b0..1c / 0x34206..1c): drawGameUIBox 0x61670(*0x1ec188 +
   0xa, 0x28, *0x1ec190/2 − 0x14, *0x1ec18c − 0x41, [sp]=0, [sp+4]=2);
   drawGameUIWidthBox 0x61964(4, 4, 0x46, 0x11, [sp]=0x11, [sp+4]=0)
   @0x341d0; GRP_SetColor 0x69228(0x94a6c4) @0x341d6; GL_SetFontType
   0x6c278(2) @0x341dc; drawThickString 0x61e82("KEY_STR_94" @0x760D5, 0x27,
   0xe, 4) @0x341ea; GL_SetFontType(1) @0x341f0; GRP_SetColor(0x313958)
   @0x34202; GRP_FillBox 0x69370(*0x1ec188 + 0xa, 0x28, *0x1ec190/2 − 0x14,
   *0x1ec18c − 0x41, 0, 2) @0x3421c (interior del panel).
3. **Filas** (loop 0x3423c..dc, i = r7 = 0..5): GRP_SetColor(0x233145)
   @0x3423e; y = 0x37 + 0x25*i ([sp,0x20] init 0x37 @0x34230, += 0x25
   @0x342d2); rowPtr = 0x110b02 + 2*(6*page + i) (@0x3422e..34, += 2
   @0x342d4); visibilidad: si (s16)(i + 6*page) >= (s16)*(0x110b00 + 6*page)
   → skip (@0x3427c..88 — QUIRK 1); id = (s16)*rowPtr; si id < 0 → skip
   (@0x3428a..92); highlight: si i == cursor%6 ([sp,0x38], cmp @0x34260) →
   GRP_SetColor(0x4263a6) + GRP_FillBox(0x14, y, 0xdc, 0x15, 0, 2)
   @0x34264..78; color texto: typeByte = (s8)*(0xd8c90 + id) (@0x3429a..a6)
   → GRP_SetColor(type != 0 ? 0x68a5f1 : 0xf5b802) @0x34294..ac; GL_DrawString
   0x6c414(0xd6227 + 0x31*id, 0x82, y+3, 1) @0x342c8 — GL_DrawString llama
   getLocalizedString 0x1cc74 (@0x6c428, trazado) — por eso las claves
   KEY_STR se pasan directas.
4. **Popup de detalles** (gate (s8)*0x10ea3d < count @0x342de..f0): y =
   1.5 * *0x1ec188 ([sp,0x1c] = v + v/2 @0x342f2..fc); x = *0x1ec190/2 −
   0x50 (@0x342fe..06); id = (s16)*(0x110b02 + 2*cursor) @0x34308..0c;
   checkShowQuest(id) @0x3430c; color tipo → [sp,8] @0x34318..36;
   drawSimpleText 0x622ac(0xd6227 + 0x31*id, 1.5*CX, 0x3c, x, [sp]=5,
   [sp+4]=1, [sp+8]=color) @0x34346 (drawSimpleText hace GL_SetColor 0x6ce00
   con el 7º arg, @0x622b4..b8); state = (u16)*0x110af8 @0x3434a..56:
   - state == 0 → drawSimpleText(0xcbbce + 255*id, y, 0x64, x, 5, 1,
     id[cursor]) @0x34472 (QUIRK 4: el 7º arg es id, no color);
   - state 1/2 → target = recA[idx][3] | recB[idx][2] (@0x3435c..82);
     progress = (s16)*0x110afa (@0x34390);
     - progress >= target (0x3439c..ca): sprintf(0x10675c, "%s\n%s"
       @0x760EB, getLocalizedString(0xcbbce + 255*id) @0x343ae,
       getLocalizedString("KEY_STR_2025" @0x760DE) @0x343b6) @0x343c6;
     - progress < target (0x343cc..26): claveTexto =
       getLocalizedString(0xcbbce + 255*id) @0x343de; objetivo =
       getLocalizedString(state==1 ? 0x102210 + 0x39*recA[idx][1]
       (@0x343ee..26) : 0xf69ad + 0x2d*recB[idx][1] (@0x3440a..26))
       @0x34426; sprintf(0x10675c, "%s\n%s\n ( %d/%d )" @0x760F1,
       claveTexto, objetivo, [sp]=progress, [sp+4]=target) @0x3443e;
     - común: drawSimpleText(0x10675c, 1.5*CX, 0x64, x, 5, 1, 0xfff9d7)
       @0x34472 (0x34442..50).
5. **Tira de iconos de página** (0x34476..66): base y = 0x82 − 4*nPag
   ([sp,0x20] y [sp,0x1c] @0x3447a..8e); si nPag == 0 → 1 (@0x34482..86);
   loop i = 0..nPag−1 (gate @0x3455c..66): page_i = (s8)*0x10ea3d / 6
   (@0x34508..14); GRP_DrawSubImage 0x69618(y_base + 10*i, 0x11b, 6, 6,
   [sp]=*(0x10ee14), …, [sp+0x10]=1) @0x34550 — rama página actual:
   [sp+4..c] = 0; rama resto: [sp+4] = 6 (semántica de args según firma de
   GRP_DrawSubImage, pendiente); tras el loop (0x34568..8c):
   GRP_DrawImage 0x6964a(*(0x10ee04+0x98), 0x1e, 0x11e, 4, [sp]=1) @0x3457c
   y GRP_DrawImage(*(0x10ee04+0x9c), 0xeb, 0x11e, 4, [sp]=1) @0x3458c
   (assets fijos inferiores, y = 0x11e = 286).

### getLocalizedString 0x1cc74..0x1cd88 (hallazgo transversal)

Traductor de claves de localización ("KEY_STR_n") a texto. Firma observada:
getLocalizedString(ptrClave) → ptrTexto (puntero a CACHÉ, no al blob Java).
- env/bridge cache: *0xf62d8 (.data, pool pc-rel @0x1cd88); si 0 →
  __android_log_print(4, …) @0x1cc90 y return 0 (@0x1cc80..96).
- bridge = *(GOT 0x791EC) = 0x202620 (.bss): objeto nativo con vtable
  grande; probe vtable+0x10 (idx 4) @0x1cc9a..a8 — es el MISMO patrón
  anotado como pendiente en contract_map §8 (u203, "método vtable+0x10 JNI
  helper"): esta función es una instancia de ese helper, no setPopupInfo.
- llamada principal bridge->vtable+0x1c4 (bridge, clave, "getLocalizedStr"
  @0x74BDB, cadena @0x749BE) @0x1ccc2 — el 3er arg es el NOMBRE DEL MÉTODO
  Java (verificado con elfread); el 4º arg es una cadena junto a un blob
  RSA embebido (0x749BE "…IDAQAB") — HIPÓTESIS: parámetro de firma/
  verificación de la llamada.
- caché de resultado: base = *(GOT 0x7921C), contador = *(GOT 0x79220)
  (@0x1ccc4..d8); slot de 2048 B (contador << 11, @0x1cd3c); memset 0x800
  (0x1ad10) + strncpy (0x1acbc) + NUL (@0x1cd40..60); el contador avanza
  mientras *0x79220 <= 6 (@0x1cd32..38) — caché circular de ~7 slots de
  2048 B; retorna cacheBase + 2048*slot (@0x1cd7c..82). Refs JNI del bridge
  usadas: vtable +0x10, +0x1c4, +0x1c8, +0x5c (release), +0x2e0, +0x2ac,
  +0x300 — detalle profundo para contract_jni.md.
- Consecuencia para el port: TODAS las funciones de texto del juego aceptan
  claves KEY_STR y las resuelven (GL_DrawString verificado; drawSimpleText/
  drawThickString/setPopupInfo por el mismo camino, HIPÓTESIS razonable).

### Quirks anotados (verificados en ASM, no inferidos)

1. **Visibilidad de filas en Draw** (@0x34284): ldrsh r3, [r0, r3] con
   r0 = 0x110b00 y r3 = 6*page → lee (s16)*(0x110b00 + 6*page). Solo es el
   total para page 0; para page ≥ 1 apunta a id[3p−1] (dentro de la lista).
   Intención evidente: i + 6*page < count. Probable descuido del original
   con la paginación.
2. **Validez de fila en Touch** (@0x33d28): chequea (s16)*(0x110b02 + 2*i)
   — índice ABSOLUTO i, no 6*page + i. Inocuo (solo check >= 0) pero
   desalineado con la paginación.
3. **Límites de teclado** (@0x33f0e..24 y @0x33f3c..54): el clamp usa
   nPag*5 (no nPag*6): cursor+1 se clampa a nPag*5 − 1 y cursor+5 exige
   < nPag*5. Con count = 6*nPag, las últimas filas de cada página no son
   alcanzables por teclado (sí por touch). HIPÓTESIS: bug del original.
4. **7º arg de drawSimpleText** (@0x3446a): en la rama state==0 del popup
   se pasa id[cursor] donde el resto de llamadas pasa color (drawSimpleText
   lo usa como GRP_SetColor, @0x622b4). Quirk del original o parámetro dual.
5. **X de salida con y residual** (@0x33d6c): el 4º arg de isTouchInBox es
   [sp,8] = resultado de la última comprobación de fila (= 0 al llegar
   aquí). Valor 0 correcto por reutilización de slot.
6. **r3 de setPopupInfo 0x2b334 = color literal** confirmado de nuevo
   (0xfff9d7 @0x340c2), y [sp] = −1 vía rsbs (@0x34084..86), [sp+4] = 0x17
   — consistente con u208/u210.

## 12. Pareja cutscene: skip por touch y tecla (u212b, 2026-12-15 sesión 2)

cutSceneTouch 0x4720c..0x47244 y cutSceneKey 0x47244..0x47274, despachadas
por **gamePlayingPaint 0x65f80** (BL @0x666c4 / @0x666c8, blsweep; 1 caller
cada una). Verificado 1:1 contra pseudocode Ghidra (docs/pseudocode_pdc.txt
~línea 106570: mismos slots y constantes).

- **cutSceneTouch 0x4720c**: getTouchEvent 0x22e24 + readyTouchPress
  0x22d60 != 0 → return (@0x4720e..1a); botón skip: isTouchInBox 0x22fac
  (tx, ty, *0x1ec190 − 0x4b, 0, 0x4b, 0x23) @0x47230 — caja (W−75, 0, 75,
  35) esquina superior derecha (y = 0 por el r3 residual de
  readyTouchPress, mismo patrón de reutilización que el QUIRK 5 de §11);
  hit → pressTouchKeyEvent 0x22f88(0x23) @0x4723a.
- **cutSceneKey 0x47244**: gate *(u8*)0x1066f8 == 0 → return
  (@0x4724c..50, slot 0x79254); si *(int*)0x1066f4 == 0x23 (slot 0x79258,
  @0x47258..5a) → *(u8*)0x106988 = 1 (slot 0x794e8, @0x4725c..64) —
  **0x106988 = passCutScene** (nombre Ghidra), el flag de saltar cutscene.
- **Canal común**: pressTouchKeyEvent 0x22f88 (ya PORTADA, popup.h) pone
  *(u8*)0x1066f8 = 1 y *(int*)0x1066f4 = clave si bKey == 0 — el touch
  sintetiza la tecla 0x23 y cutSceneKey la consume el frame siguiente.
  eventPopupKey usa el mismo canal (globals.md 0x1066f4/0x1066f8).
- **0x106988 (passCutScene)**: la escribe cutSceneKey (skip) y la REINIA a
  0 **setCutScene** (nombre Ghidra; pseudocode ~línea 36046), que además
  inicializa el estado de cutscene: cutSceneInit 0x106996 = 1,
  currentCutSceneId 0x106a34, cutSceneDataCount 0x106a30 = 0,
  cutSceneEffectCounter 0x10698a = −1 (halfword), y llama
  setGameStatusGamePlaying(6). Caller de setCutScene: fcn.000267b4 (Ghidra)
  @+0x2de. Globals 0x106996/0x106a34/0x106a30/0x10698a añadidas a
  globals.md.

**CORRECCIÓN binario-manda (fila u128 de SUBSISTEMAS.md)**: la nota de
inGameMenuSetSystemTouch decía que pressTouchKeyEvent escribe "0x79248 →
0x1066b4 (m_nNoticeLineIndex)" y "0x7925c → 0x10edf1". FALSO: los pools
pc-rel de pressTouchKeyEvent 0x22f88 (@0x22fa4 = 0x562c6 y @0x22fa8 =
0x562ba con anclas 0x22f8e/0x22f9e) apuntan a los slots **0x79254 →
0x1066f8 (bKey)** y **0x79258 → 0x1066f4 (keyCode)**. Evidencia: (1)
elfread de los slots; (2) el flujo cutSceneTouch → pressTouchKeyEvent(0x23)
→ cutSceneKey solo funciona con 0x1066f8/0x1066f4; (3) eventPopupKey
(documentado) gatea sobre 0x1066f8; (4) pseudocode Ghidra de
pressTouchKeyEvent noma 0x1066f8/0x1066f4. 0x1066b4 es de
setNoticeIndex/getNoticeIndex (netNoticePopup) y 0x10edf1 (slot 0x7925c) es
otra global sin relación con este helper.

## 13. dialogTouch — u213 (CERRADO 1:1)

ELF 0x4aae8..0x4abac (196 B) / G 0x5aae8. Caller único (blsweep): 
`gamePlayingPaint` 0x55f80 (PORTADA, hud.c) BL @0x5635e; secuencia dentro
de gamePlayingPaint: bl `drawDialog` 0x4ac54 (PORTADA) @0x56356 → bl
`dialogKeyPressed` 0x4abac (PORTADA) @0x5635a → bl dialogTouch @0x5635e —
orden por frame: drawDialog → dialogKeyPressed → dialogTouch. Anchor GOT
r4 = 0x79eb4 (pool @0x4ab88 = 0x2f3b8, `add r4, pc` @0x4aaf8, pc = 0x4aafc).

**CORRECCIÓN binario-manda (convención de INDEX.txt)**: este borrador y el
commit u213 atribuían el caller a `drawMapObject 0x56094` y los co-callers
de los helpers a warpGateTouch/drawScalingUnit/loadImageGameObject, por
bisectar INDEX.txt con direcciones ELF. INDEX.txt está en direcciones
**GHIDRA (ELF + 0x10000)** — evidencia: __divsi3 INDEX 0x7e9b8 = ELF
0x6e9b8 (SUBSISTEMAS fila 0x6e9b8|0x7e9b8); normalHitUnit INDEX 0x61634 =
ELF 0x51634 (SUBSISTEMAS); checkDialogHeadAndEmoticon INDEX 0x5a100 = ELF
0x4a100 (paperdoll §9). Los contenedores correctos (bisect con ELF+0x10000,
cruzado con SUBSISTEMAS): bl @0x4ac04/@0x4abfa/@0x4ac08 caen dentro de
`dialogKeyPressed` 0x4abac; @0x4a86e/@0x4a79c dentro de `loadDialogBuffer`
0x4a77c (PORTADA); @0x55d24/@0x55d60 dentro de `updateGamePlaying` 0x55718
(PORTADA). Nada cambia en el trazado 1:1 de las funciones (direcciones BL y
slots, que vienen de trace.py/blsweep.py en ELF).

### 13.1 Flujo 1:1 (direcciones ELF citadas)

1. `r5 = getTouchEvent 0x22e24` (bl @0x4aaea) — struct touch {x@[r5],
   y@[r5+4]}. `readyTouchPress 0x22d60` (bl @0x4aaf0) != 0 → out @0x4ab84.
2. **Gate emoticón**: `r2 = *(GOT 0x799e8)` = ptr **0x110938
   (dialogueCounter, §9 paperdoll)**; `*(int*)0x110938 > 0` → return
   (ldr @0x4ab02, bgt @0x4ab06). checkDialogHeadAndEmoticon escribe 0xa
   aquí cuando matchea un emoticón: mientras el timer corre, el touch del
   diálogo no procesa (y drawDialog 0x4ac54 tiene el MISMO gate @0x4ac5e..66
   con el mismo slot 0x799e8 → no pinta).
3. **Botón skip** (esquina sup. dcha., MISMO rect que cutSceneTouch §12):
   `isTouchInBox 0x22fac` (bl @0x4ab1c) con (tx, ty,
   x = *SCRWIDTH(0x1ec190, GOT 0x791f8) − 0x4b, y = 0 (r3 residual — QUIRK
   recurrente), w = 0x4b en [sp] @0x4ab14, h = 0x23 en [sp+4] @0x4ab1a).
   Hit → `bl 0x4a68c dialogFastForward` @0x4ab24 y salta al canal común
   (@0x4ab28 b 0x4ab5e).
4. **Rect pantalla completa**: `isTouchInBox` (bl @0x4ab3a) con
   (tx, ty, x = 0 (r2 = r3 residual = 0 — QUIRK), y = 0 (r3), w = *SCRWIDTH
   en [sp] @0x4ab2e, h = *SCRHEIGHT (0x1ec18c, GOT 0x79200) en [sp+4]
   @0x4ab36). == 0 → out.
5. **Gates de estado**: `*(u8*)0x110953` (GOT 0x79524) != 0 → out
   (@0x4ab46..4a); `*(u8*)0x110952` (GOT 0x79528) != 0 → out (@0x4ab4e..54).
6. `bl 0x4a6b8 dialogScrollStep` @0x4ab56; == 0 → out (el toque sólo
   consume cuando la línea terminó de mostrarse).
7. **Canal común** (skip o diálogo terminado), @0x4ab5e:
   - `bl 0x4a71c closeDialog` @0x4ab5e.
   - `putEvent 0x245dc` (PORTADA, event.h) @0x4ab74 con r0 = *(GOT 0x79420)
     = EventEnv 0x116508, r1 = 2, r2 = 6, r3 = 9, [sp] = *(GOT 0x793a4) =
     *(int*)0x1109c0 → trigger [2, 6, 0, 9, d & 0xffff, d >> 16]
     (fields escritos por putEvent: a, b, b>>8, c, d, d>>8).
   - `setGameStatusGamePlaying 0x4a8c4` (contract_map §; PORTADA) @0x4ab80
     con r0 = (s8)*(GOT 0x79378) = (s8)*0x110f00 (status aux): restaura el
     modo de juego vigente, no una constante (QUIRK).

### 13.2 Callees nuevos del gap 0x4a68c..0x4a71c (trazados 1:1)

- **0x4a68c dialogFastForward** (44 B, ELF 0x4a68c..0x4a6b8): loop
  `i = *(GOT 0x793ac → 0x110870 idxLínea)` .. `< (s8)*(GOT 0x793a8 →
  0x1109bc count)` llamando `checkDialogHeadAndEmoticon 0x4a100(i)` (§9
  paperdoll) — quema todas las líneas pendientes (efecto de saltar el
  texto). Callers: dialogTouch @0x4ab24 y dialogKeyPressed 0x4abac @0x4ac04
  (blsweep; contenedor corregido, ver nota INDEX arriba).
- **0x4a6b8 dialogScrollStep** (74 B, ELF 0x4a6b8..0x4a702): 
  `A = *(GOT 0x793b0 → 0x11086c)`, `B = *(GOT 0x793b8 → 0x110864)`;
  si `A + B < *(GOT 0x793b4 → 0x110868)` → `*0x11086c = A + B`, return 0
  (scroll en curso). Si no: `idx = *0x110870 + 1`; `idx >= (s8)*0x1109bc` →
  return 1 (diálogo agotado); si no `checkDialogHeadAndEmoticon(idx)` y
  reintenta el scroll (b @0x4a6f4 → 0x4a6c6); aquél == 0 → return 0.
  Callers (blsweep, contenedores corregidos): dialogTouch @0x4ab56,
  dialogKeyPressed @0x4abfa, loadDialogBuffer 0x4a77c (PORTADA) @0x4a86e,
  updateGamePlaying 0x55718 (PORTADA) @0x55d24 y @0x55d60.
- **0x4a71c closeDialog** (148 B, ELF 0x4a71c..0x4a762): 
  `freeDialogHeadImg 0x4a09c` (PORTADA, bl @0x4a720); loop `i < (s8)
  *0x1109bc`: `MC_knlFree 0x6bfc4(dialogBlockDPTR[i])` (GOT 0x79a04 →
  0x110874, §9) y `tempDialogLine[i] = −1` (GOT 0x79a08 → 0x1109b8, s16,
  strh @0x4a746); luego `*0x1109bc = 0` @0x4a754, `*(u8*)0x7d110
  dialogImgNumber = 0xff` (GOT 0x796b0, §9) @0x4a75a, `*(GOT 0x79458 →
  0x10670c) = 0` @0x4a760 (tick; ver globals.md 0x10670c). Callers:
  dialogTouch @0x4ab5e, dialogKeyPressed @0x4ac08, loadDialogBuffer
  @0x4a79c.

Nota: dialogKeyPressed 0x4abac (PORTADA) gatea sobre bKey 0x1066f8 (slot
0x79254, pool @0x4ac34 = 0xfffff3a0 con ancla 0x4abb2+4=0x4abb6 → 0x79254)
— consistente con u212b.

### 13.3 Quirks ASM

1. y = 0 por r3 residual en ambas llamadas a isTouchInBox (recurrente:
   §11 QUIRK 5, §12).
2. El gate de emoticón lee **(int)**dialogueCounter: el mismo global que §9
   usa como timer de emoticón (0xa) silencia touch Y dibujo del diálogo.
3. El rect de diálogo es la PANTALLA COMPLETA (0, 0, SCRWIDTH, SCRHEIGHT):
   cualquier toque avanza; el filtrado real lo hacen los gates
   0x110952/0x110953 y el retorno de dialogScrollStep.
4. setGameStatusGamePlaying recibe (s8)*0x110f00 (status aux), no constante.

### 13.4 CORRECCIONES binario-manda

- **Borrador pre-compactación de u213**: el pool 0xfffff4f0 se había
  resuelto como slot 0x793c4 → 0x110854 (writeIdx de alertas). FALSO:
  0xfffff4f0 = −0xb10 → slot **0x793a4 → 0x1109c0** (0x793c4 corresponde al
  literal 0xfffff510). Aritmética del ancla 0x79eb4; elfread de ambos slots.
- **contract_combate §16.0 (u166)**: la fila `0x799e8 → 0x110aec myMoney`
  es errónea en el SLOT: word(0x799e8) = **0x110938 (dialogueCounter)**,
  corroborado por §9 paperdoll y por el gate de esta unidad. El objeto
  0x110aec (myMoney, resetMyMoney 0x60...) sigue válido; su slot GOT queda
  por re-verificar. Filas "por verificar" de la misma tabla resueltas:
  word(0x79a80) = **0x10fdc0** y word(0x79a84) = **0x10fdba** (≠
  0x1109c0/0x1109c4).

### 13.5 Globals nuevas (globals.md)

0x110952, 0x110953 (gates u8 de diálogo), 0x1109bc (count s8), 0x110870
(idx u32), 0x11086c/0x110868 (scroll A/clamp C; 0x110864 ya estaba), 
0x1109c0 (int, 5º arg de putEvent), 0x799e8 (corrección → 0x110938).

## 14. drawGameUIBaseDialogueBox — u214 (CERRADO 1:1)

ELF 0x6131c..0x6166a (828 B) / G 0x7131c. 9-slice genérico de caja de
diálogo sobre una skin (base_0). Caller único (blsweep):
`drawGameUIDialogueBox` 0x618ac (PORTADA, rayapp.c) BL @0x61950 — el port
actual usa un panel placeholder ("mientras no se porte el 9-slice real",
rayapp.c ~3560); esta sección ES la especificación del 9-slice real.

### 14.1 Firma y struct de configuración

`drawGameUIBaseDialogueBox(x, y, w, h, img, cfg, indX, indFlag)` — r0..r3 +
4 en stack; callee guarda: x→[sp+0x24], y→r6, w→[sp+0x28], h→[sp+0x20],
img→r5 ([sp+0x58]), cfg→r4 ([sp+0x5c]), indX→[sp+0x60], indFlag→[sp+0x64].

cfg = *(GOT 0x79d30) = **0x11c8b4** (globals.md 0x11c7b4 = base_imgs[0];
0x11c8b4 ya citada en grp.c). Campos (todos verificados en el trazado):

| off | tipo | papel (evidencia) |
|---|---|---|
| +0x00 | s32 | src X de la skin (sx esquina TL; bl @0x6135e) |
| +0x04 | s32 | src Y de la skin (sy) |
| +0x08 | s32 | ancho total de la región src (bordes: sx_right = +0 + +8 − +0x10 @0x613d0-d8) |
| +0x0c | s32 | alto total de la región src (sy_bottom = +4 + +0xc − +0x14 @0x613dc-e0) |
| +0x10 | s32 | tile W (w/h de cada GRP_DrawSubImage; también paso src horizontal) |
| +0x14 | s32 | tile H |
| +0x18 | s32 | paso de tiling horizontal (divisor de __divsi3 @0x61458) |
| +0x1c | s32 | paso de tiling vertical (divisor @0x6153e) |
| +0x20 | u8 | gate del relleno central: ==0 → FillBox (wrapper lo pone a 0) |
| +0x24 | s32 | alpha para GRP_SetAlpha (0xff; style 0xe → 0xcc) |
| +0x28 | u32 | color para GRP_SetColor (0 o 0x2d2e59 con style 0xe) |

img real = *( *(GOT 0x792bc) + 8 ) = *(0x11c7b4 + 8) (wrapper @0x6193c).

### 14.2 Flujo 1:1

Fase A — 4 esquinas (GRP_DrawSubImage 0x69618, firma asm (dstX, dstY, w,
h, img, sx, sy, sel, last); sel (8º) ∈ {0,2,6,8} y last (9º) =
*(u8*)(cfg+0x20): papeles NO resueltos — el stub PDC de GRP_DrawSubImage
@0x79618 sólo gatea sobre el 5º arg (img != 0 → GL_DrawSubImage) y resetea
alpha a 0xff; hipótesis para sel: flip/align de GL_DrawSubImage 0x7da80.
Nótese que last=0 en esta cadena (el wrapper escribe cfg+0x20=0) y los
draws SÍ pintan: last no es un alpha que oculte.

1. GRP_SetAlpha(cfg+0x24) @0x6133e; TL: DrawSubImage(x, y, tileW=cfg+0x10,
   tileH=cfg+0x14, img, sx=cfg+0, sy=cfg+4, sel=0, alpha) @0x6135e.
2. GRP_SetAlpha @0x61364; TR: DrawSubImage(x+w, y, tileW, tileH, img,
   sx=cfg0+cfg8−cfg10, sy=cfg4, sel=2, alpha) @0x61390.
3. BL: DrawSubImage(x, y+h, tileW, tileH, img, sx=cfg0,
   sy=cfg4+cfgC−cfg14, sel=6, last) @0x613c0.
4. GRP_SetAlpha(cfg+0x24) @0x613c6; BR: DrawSubImage(x+w, y+h, tileW,
   tileH, img, sx=cfg0+cfg8−cfg10, sy=cfg4+cfgC−cfg14, sel=8, last)
   @0x613f0.

Fase B — span y relleno (@0x613f4..0x61452):
- spanW = w − 2*tileW → [sp+0x1c] @0x613fe; spanH = h − 2*tileH →
  [sp+0x28] @0x61404.
- si *(u8*)(cfg+0x20) == 0 (@0x61408): GRP_SetColor(cfg+0x28) @0x6140e;
  GRP_SetAlpha(cfg+0x24) @0x61414; GRP_FillBox 0x69370(x+tileW, y+tileH,
  spanW, spanH, 0, 0) @0x6142a; y si indFlag > 0 (@0x61430):
  GRP_SetColor(**0x2d2e59**) @0x61436 (literal, pool @0x6166c);
  GRP_SetAlpha @0x6143c; GRP_FillBox(indX, y+h−tileH, 0x17, 0x14, 0, 0)
  @0x61450 — indicador de scroll 23×20 cerca del borde inferior.

Fase C — 4 bordes (todos con sel=0; el slicing lo hacen sx/sy):
- Top (@0x61466..0x614a0): n = __divsi3(spanW, cfg+0x18) @0x61458; para
  i<n: DrawSubImage(x+tileW+i*cfg18, y, w=cfg18, h=cfg14, img,
  sx=cfg0+cfg10, sy=cfg4, sel=0, alpha).
- Top remainder (@0x614b4..0x614f0): r = __aeabi_idivmod(spanW, cfg+0x18)
  @0x614a6 → resto; para i<r: DrawSubImage(x+tileW+n*cfg18+i, y, w=1,
  h=cfg14, img, sx=cfg0+cfg10, sy=cfg4, sel=0, last) — columnas de 1px.
- Bottom (@0x614fa..0x61538): para i<spanW: DrawSubImage(x+tileW+i,
  y+h−tileH, w=1, h=cfg14, img, sx=cfg0+cfg10, sy=cfg4+cfgC−cfg14, sel=0,
  last) — QUIRK: estira la MISMA columna src (sx fijo) a lo ancho, 1px
  por iteración.
- Left+Right (@0x6154c..0x615ca): m = __divsi3(spanH, cfg+0x1c) @0x6153e;
  para i<m: DrawSubImage(x, y+tileH+i*cfg1c, w=cfg10, h=cfg1c, img,
  sx=cfg0, sy=cfg4+cfg14, sel=0, last) @0x6157a Y DrawSubImage(x+w−tileW,
  y+tileH+i*cfg1c, w=cfg10, h=cfg1c, img, sx=cfg0+cfg8−cfg10,
  sy=cfg4+cfg14, sel=0, last) @0x615c2 — dos draws por iteración.

Fase D — bottom remainder (@0x615de..0x61666): r2 = __aeabi_idivmod(spanH,
cfg+0x1c) @0x615d0 → resto; para i<r: DrawSubImage(x, y+tileH+m*cfg1c+i,
w=cfg10, h=1, img, sx=cfg0, sy=cfg4+cfg14, sel=0, last) @0x6165e — filas
de 1px. Epílogo: add sp,#0x44; pop @0x61668-6a.

### 14.3 Caller: drawGameUIDialogueBox 0x618ac (PORTADA, corrobora)

ELF 0x618ac..0x61956. `GRP_SetAlign 0x6ccaa(&x, &y, w, h, align)` @0x618c8
(align = 5º arg del wrapper, en stack); cfg+0x20 = 0 @0x618d2, cfg+0x24 =
0xff @0x618d6; si styleType ([sp+0x34]) == 0xe: cfg = {+0:0, +4:0, +8:0x14,
+0xc:0x30, +0x10:7, +0x14:0x18, +0x18:6, +0x1c:0x10, +0x24:0xcc,
+0x28:0x2d2e59} (@0x618de..0x61900); mode ([sp+0x38]): 1 → indX = x +
(w*0x1e)/100 + 0x2a − 0xb (@0x6190c..0x61948, __divsi3); 2 → indX = x +
(w*0x46)/100 − 0x2a − 0xb (@0x6191c..); otro → indFlag = 0, sin indicador.
Llama drawGameUIBaseDialogueBox(x, y, w, h, *(0x11c7b4+8), cfg, indX,
indFlag) @0x61950.

### 14.4 Quirks

1. Bordes horizontales asimétricos: top tilea con w=cfg18 y remate 1px;
   bottom estira 1px por iteración con sx fijo (mismo muestreo src).
2. sel (8º arg de GRP_DrawSubImage) = 0 en TODOS los bordes y 0/2/6/8 en
   esquinas: el slicing de bordes va por sx/sy, no por subimg. Papel exacto
   de sel y del 9º arg (= byte cfg+0x20, 0 en esta cadena) pendiente de
   GL_DrawSubImage 0x7da80 (hipótesis: sel = flip/align).
3. El relleno central y el indicador solo ocurren con *(u8*)(cfg+0x20)==0
   (el wrapper siempre escribe 0); cfg+0x28=0 (style≠0xe) pinta el centro
   de negro con color 0.
4. Epílogo real en 0x61668-6a: no hay entrada de índice entre medias
   (INDEX 0x61634 = Ghidra = ELF 0x51634, normalHitUnit — sin colisión).

## 15. drawLeftRightQuestionPopup — u215 (CERRADO 1:1)

ELF 0x27f50..0x28062 (274 B) / G 0x37f50. Popup de pregunta con dos botones
(izq/der) y cursor. Caller: `handleItemInvenPopup` 0x3e4ac (FALTANTE) bl
@0x3e5d8, seguido INMEDIATAMENTE de bl `leftRightQuestionPopupTouch`
0x2af78 @0x3e5dc (pareja draw+touch, como u212b).

### 15.1 Flujo 1:1

1. `popup = getPopupInfo 0x2785c` (PORTADA) @0x27f54 → [sp+0x18];
   `area = getPopupArea 0x277bc` (PORTADA) @0x27f5a → r4. Gate:
   `popup + 0x88 == 0` → return (@0x27f62-68) — sin popup activo no se
   dibuja nada.
2. `drawGameUIBox 0x61670` (PORTADA) @0x27f7e con (x=area+8, y=area+0xc,
   w=area+0x10, h=area+0x14, [sp]=0, [sp+4]=1).
3. `GRP_DrawImage 0x6964a` (PORTADA) @0x27f96: img = *(base_imgs
   0x11c7b4 + 0x44) (slot GOT 0x792bc, pool @0x28064 = 0x5133c con ancla
   0x27f80), x = area+8 + area+0x10 − 0x19, y = area+0xc + 8, r3 = 0,
   [sp] = 1 — flecha/decoración superior derecha.
4. `halfW = getStrHalfHeight 0x62622` (PORTADA) @0x27fa4 con
   (popup, area+0x10 − 0x14) — medida del ancho disponible.
5. `drawSimpleText 0x622ac` (PORTADA) @0x27fca: (popup, x=area+0,
   y=area+4 − (area+0x14 >> 3) − halfW, w=area+0x10 − 0x28, h=area+0x10 −
   0x28, [sp]=3, [sp+4]=1, [sp+8]=*(popup+0x7c)) — el TEXTO de la pregunta
   vive en popup+0x7c.
6. Botones: `drawGameUIWidthBox 0x61964` (PORTADA) x2 @0x27fd8/@0x27fe6:
   izq (x=area+0x20, y=area+0x24, w=area+0x30, r3=0, [sp]=1); der
   (x=area+0x28, y=area+0x2c, ídem).
7. `GRP_SetColor 0x69228(0xcccccc)` @0x27fec (pool @0x28068); etiquetas
   `GL_DrawString 0x6c414` (PORTADA) @0x28006/@0x28020:
   - izq: str **"KEY_STR_1977"** (0x75bf1, pool @0x2806c = 0x4dbed + pc
     0x28004), x = area+0x20 + (area+0x30 >> 1), y = area+0x24 +
     (area+0x34 >> 1), r3 = 4, [sp] = 1 (residual).
   - der: str **"KEY_STR_1978"** (0x75bfe, pool @0x28070), x = area+0x28 +
     (area+0x30 >> 1), y = area+0x2c + (area+0x34 >> 1).
   (Claves vía bridge getLocalizedString u212 §11.)
8. Cursor: `sel = (s8)*( *(GOT 0x79238) )` = (s8)*0x10ede0 @0x2802c-34
   (pool @0x28074 = 0x5120a + pc 0x2802e). == 0 → IZQUIERDO: x = area+0x20
   + area+0x30 − 0x14, y = area+0x24 + area+0x34 − 0xa (@0x2803a-48);
   != 0 → DERECHO: x = area+0x28 + area+0x30 − 0x14, y = area+0x2c +
   area+0x34 − 0xa (@0x2804a-58). `GRP_DrawImage(r0 = *(base_imgs + 0x18),
   x, y, r3=0, [sp]=0)` @0x2805a — img cursor = elemento +0x18 de
   0x11c7b4.

### 15.2 Quirks

1. El gate de dibujo es popup+0x88 (objeto popup activo), no un global
   suelto; el texto de la pregunta viene de popup+0x7c.
2. Cursor: un solo byte con signo 0x10ede0 decide lado (0 = izq). Su
   ESCRITOR no es el touch (ver §16): es leftRightQuestionPopupKey 0x2b050
   (toggle de confirmación, ver port/src/question.h LeftRightEnv) y los
   setPopupInfo lo resetean a 0 (contract_map §warp).
3. La etiqueta se dibuja con GL_DrawString directo (claves KEY_STR) mientras
   la pregunta usa drawSimpleText con el string del popup — dos canales de
   texto distintos en la misma función.
4. [sp] de GRP_DrawImage: 1 en panel/flecha, 0 en cursor (posible flag de
   flush; papel no resuelto, hipótesis anotada).

Globals nuevas: 0x10ede0 (u8 selector de lado del popup izq/der, slot
0x79238), campos de popup (getPopupInfo) +0x7c (string pregunta) y +0x88
(objeto activo), campos de getPopupArea +0x20/+0x24 (botón izq), +0x28/
+0x2c (botón der), +0x30/+0x34 (tamaño de botón).

## 16. leftRightQuestionPopupTouch — u216 (CERRADO 1:1)

ELF 0x2af78..0x2b042 (202 B) / G 0x3af78. Pareja táctil del §15; gemela de
leftRightQuestionPopupKey 0x2b050 (PORTADA, question.h LeftRightEnv).
Caller: handleItemInvenPopup 0x3e4ac (FALTANTE) bl @0x3e5dc, justo tras el
draw @0x3e5d8.

### 16.1 Flujo 1:1

1. `getTouchEvent 0x22e24` @0x2af7c → r5; `getPopupArea 0x277bc` @0x2af82
   → r4; `readyTouchPress 0x22d60` @0x2af88 → r7; != 0 → out (@0x2b03e, con
   r0 = ese valor — residual, la función es void en uso).
2. **Botón IZQUIERDO**: `isTouchInBox 0x22fac` @0x2afaa con (tx=[r5],
   ty=[r5+4], x=area+0x20, y=area+0x24, w=area+0x30 [sp], h=area+0x34
   [sp+4]). Hit (@0x2afb4):
   - `obj = *(int*)*(GOT 0x79318)` = *(int*)0x11181c @0x2afba (mismo env
     que la KEY: wear_item_id);
   - `idx = (s8)*(GOT 0x796cc)` = (s8)*0x10ea51 @0x2afc0 (sort_byte);
   - `s = getSortIndex 0x630d4(obj, idx)` @0x2afc2 (PORTADA, question.c);
     (s8)s → r1 (lsls/asrs 0x18 @0x2afc6-c8);
   - `wearItem 0x5fa70(obj, (s8)s, 3)` @0x2afce — slot 3 = IZQUIERDO
     (PORTADA);
   - `setPopupType 0x29e14(0)` @0x2b00e (PORTADA) — cierra el popup.
3. **Botón DERECHO**: `isTouchInBox` @0x2afe6 con (tx, ty, x=area+0x28,
   y=area+0x2c, w=area+0x30, h=area+0x34). Hit (@0x2afee): mismo bloque
   (obj/idx/getSortIndex idénticos) pero `wearItem(obj, (s8)s, 4)` @0x2b008
   — slot 4 = DERECHO; `setPopupType(r0 = [sp+0xc] = 0)` @0x2b00e (el 0 es
   el residual del 1er isTouchInBox — QUIRK).
4. **Rect de la decoración** (la flecha del §15 paso 3): `isTouchInBox`
   @0x2b028 con (tx, ty, x = area+8 + area+0x10 − 0x19, y = area+0xc + 8,
   w = 0x28 [sp], h = 0x28 [sp+4]) — MISMO x/y que la GRP_DrawImage del
   draw, con caja 40×40. Hit: `setPopupType(r7 = 0)` @0x2b032 y
   `play 0x58a20(0x1c, 0)` @0x2b03a (PORTADA, audio; id 0x1c).

### 16.2 Quirks / semántica

1. El touch NO togglea el confirm byte 0x10ede0 (a diferencia de la KEY
   0x2b050): mapea botón izq → wearItem slot 3 y der → slot 4 DIRECTO.
   La KEY usa c = confirm (0 → 3, 1 → 4). Mismo env: *(int*)0x11181c y
   (s8)*0x10ea51.
2. El rect de la flecha (40×40) cierra sin acción + play(0x1c) — el draw
   pinta la flecha en (x+w−0x19, y+8) y el touch la captura exactamente ahí.
3. Los tres caminos de hit terminan en setPopupType(0) (el 0 por residual
   en dos de ellos).
4. r0 de salida nunca es un valor de retorno significativo (residual de
   readyTouchPress/isTouchInBox/setPopupType).

Globals: 0x11181c (obj para wearItem, via slot 0x79318; ya citada en
question.h), 0x10ea51 (índice de ítem, via slot 0x796cc; ya en globals.md
u145), 0x10ede0 (escritor corregido: KEY 0x2b050, ver §15).

## 17. requestPurchase — u217 (CERRADO 1:1)

ELF 0x1c8c4..0x1c948 (36 B code + pools hasta 0x1c958) / G 0x2c8c4. INDEX:
"requestPurchase 36". Función JNI de compra (familia JNI_*, preámbulo común
contract_map §7.7). Caller ÚNICO (barrido BL): `gemShopTouch` ELF 0x3fe44
(G 0x4fe44, FALTANTE) bl @0x3ff1e — tienda de gemas.

Firma observada: `requestPurchase(const char* itemId, int count) → int`.

### 17.1 Globals de la familia JNI (resuelve [u203] de contract_map §8)

- `vm = *(0x1062d8)` @0x1c8ce (r7 = 0xe9a08 + pc; slot .bss SIN reloc, lo
  escribe la inicialización JNI en runtime; 43 refs).
- `&env = slot 0x791ec` @0x1c8d6+de (R_ARM_RELATIVE → **&g202620**, cola de
  .bss; LOAD2 memsz llega a 0x202629). r5 = &g202620; `env = *r5 =
  g202620` @0x1c8ee. **CORRECCIÓN a §7.7/§getLocalizedString**: r1 del
  preámbulo NO es "env por valor" — es **&g202620**, la dirección del
  global donde se cachea el JNIEnv. Con r2 = 0 matchea EXACTAMENTE la
  firma `AttachCurrentThreadAsDaemon(vm, JNIEnv** p_env, void* args)`
  (JavaVM vtable idx 4, offset 0x10). El método vtable+0x10 del helper
  queda identificado: **AttachCurrentThreadAsDaemon** (o envolvedor 1:1);
  g202620 = caché del JNIEnv*.
- `&mid = slot 0x791f0` @0x1c904+0a (R_ARM_RELATIVE → **&g202624**):
  `str r0,[r4]` @0x1c90c cachea el jmethodID en **g202624**.

### 17.2 Flujo 1:1

1. `vm = g1062d8`; si 0 → return 0 (@0x1c942, r6 = 0).
2. `clazz = *(0x1062dc)` @0x1c8e8 ([r7,#4]); si 0 → return 0. Es el
   jclass global cacheado de la clase de compra.
3. PREAMBULO: `vm->vtable[0x10](vm, &g202620, 0)` blx @0x1c8e6 =
   AttachCurrentThreadAsDaemon (ver 17.1).
4. `mid = GetStaticMethodID(env, clazz, "requestPurchaseItem" @0x74b40,
   "(Ljava/lang/String;I)V" @0x74b54)` blx @0x1c902 — vtable offset
   0x1c4 (idx 113, tabla JNIEnv verificada contra NewStringUTF 0x29c =
   idx 167 y DeleteLocalRef 0x5c = idx 23). mid → g202624.
   Si mid == 0 → **return 1** (@0x1c910 beq; QUIRK: fallo de lookup no
   devuelve 0, devuelve 1).
5. `jstr = NewStringUTF(env, itemId)` blx @0x1c91e — vtable 0x29c (idx
   167); r2 = residual de la tabla (T), sin efecto. jstr → [sp+8]
   (sobrescribe arg0).
6. `CallStaticObjectMethod(env, clazz, mid, jstr, [sp]=count)` blx
   @0x1c936 — vtable **0x1c8 (idx 114)**; count (arg1 original) pasa por
   pila @0x1c92c. QUIRK: la firma del método es "(...I)V" (void) pero la
   llamada usa la variante Object; anotado tal cual el binario.
7. `DeleteLocalRef(env, jstr)` blx @0x1c940 — vtable 0x5c (idx 23),
   idéntico a §7.7 paso 3.
8. Return 1 (r6 = 1 desde @0x1c906).

### 17.3 Semántica

Dispara la compra Java estática `Clazz.requestPurchaseItem(String itemId,
int count)` del gemShopTouch. Retorno: 0 = JNI sin inicializar (vm o
clazz nulos, no se llama a Java); 1 = camino intentado (incluso si el
lookup del método falló). Los errores Java reales los reporta la vía de
vuelta JNI, no esta función.

Globals nuevas: 0x1062dc (jclass cache, escritor = inicialización JNI,
pendiente de localizar), 0x202620 (caché JNIEnv* de la familia, escritor =
AttachCurrentThreadAsDaemon del preámbulo), 0x202624 (caché jmethodID
"requestPurchaseItem", escritor = esta función @0x1c90c).

## 18. callSystemPopup — u230 (CERRADO 1:1)

ELF 0x1cf8c..0x1d002 (117 B code + pools hasta 0x1d018) / G 0x2cf8c. INDEX:
"callSystemPopup 0". Puente JNI estático (misma familia que §17, preámbulo
idéntico). Caller ÚNICO (barrido BL): `showGemDataChangeWarning` 0x6c0c4
(ENTENDIDO u171, contract_inventario §1.8) bl @0x6c0ce —
callSystemPopup(getLocalizedString("KEY_STR_2042" @0x7ccc2)).

Firma observada: `callSystemPopup(const char* msg) → jboolean (0/1)`.

### 18.1 Flujo 1:1 (con los globals de §17.1)

1. `vm = *(0x1062d8)` @0x1cf94 (pool 0xe9342 + pc → 0x1062d8); si 0 →
   return 0 (@0x1cf98 beq 0x1d002).
2. PREAMBULO (idéntico a §17.2 paso 3): `movs r2,#0` @0x1cf9e;
   `vm->vtable[0x10](vm, &g202620, 0)` blx @0x1cfa8 =
   AttachCurrentThreadAsDaemon (r5 = *(GOT 0x791ec) = &g202620
   @0x1cfa2).
3. `clazz = *(0x1062dc)` @0x1cfaa (ldr r1,[r6,#4]); si 0 → return 0
   (@0x1cfac beq 0x1d002, r0 = clazz = 0).
4. `mid = GetStaticMethodID(env = g202620 @0x1cfb0, clazz, "callPopup"
   @0x74c50, "(Ljava/lang/String;)Z" @0x74835)` blx @0x1cfc2 — vtable
   0x1c4 (idx 113). `str r0,[r4]` @0x1cfcc cachea mid en g202624 (r4 =
   *(GOT 0x791f0) = &g202624).
   **QUIRK COMPARTIDO (corrige/amplía §17.1)**: g202624 es UNA SOLA
   celda de caché usada por DOS funciones — requestPurchase escribe allí
   el mid de "requestPurchaseItem" @0x1c90c y callSystemPopup el de
   "callPopup" @0x1cfcc. La última llamada en ejecutarse pisa el mid de
   la otra (en la práctica cada función re-escribe el suyo antes de
   usarlo — el reload @0x1cfec lee la celda que acaba de escribir —, así
   que no hay uso de mid ajeno, pero la celda NO es por-método).
   Si mid == 0 → **return 0** (@0x1cfce beq 0x1d000). QUIRK: al revés
   que requestPurchase (§17.2 paso 4 devuelve 1 en lookup fallido).
5. `jstr = NewStringUTF(env, msg)` blx @0x1cfde — vtable 0x29c (idx
   167); jstr → [sp,#4] @0x1cfe0 (sobrescribe arg0, como §17.2 paso 5).
6. `ret = CallStaticBooleanMethod(env, clazz, mid, jstr)` blx @0x1cff2
   — vtable 0x1d4 (idx 117). Coincide con la firma "(...)Z" (sin el
   mismatch Object/void de §17.2 paso 6).
7. `DeleteLocalRef(env, jstr)` blx @0x1cffe — vtable 0x5c (idx 23).
8. Return ret @0x1d000.

### 18.2 Semántica

Muestra el popup de sistema Java `Clazz.callPopup(String msg)` con el
texto ya localizado por el caller (único uso: KEY_STR_2042, aviso de
cambio de datos de gemas). Retorno: 0 = JNI sin inicializar (vm/clazz/
mid nulos) o el propio false de Java; 1 = true de Java. Los strings
"callPopup"/"(Ljava/lang/String;)Z" verificados con elfread.

## 19. specialFont (0x61ea0..0x61eb8, 24 B) + drawChars (0x61eb8..0x622a6, 1012 B) — fuente bitmap con escapes — u235 (CERRADO trazado 1:1, sin port)

Símbolos .dynsym validados con readelf: specialFont #1998 (0x61ea1, 24 B),
drawChars #1999 (0x61eb9, 1012 B). drawChars es el render de la FUENTE
BITMAP (imágenes GL) que consumen drawCharString 0x624c4 y
calculTextImage 0x623c4 (portadas); es el "motor de texto" bajo
drawTextImage 0x622cc / drawSimpleText 0x622ac (PORTADAS).

### specialFont(int c /*r0*/) — ancho de glifo ASCII (24 B)

Tabla de anchos (sbyte) @0x7795C (pool 0x15acc + pc 0x61eb0, 94 entradas
0x21..0x7e): `if ((u32)(c - 0x21) <= 0x5d) return (s8)tabla[c - 0x21];
else return 0x20` (@0x61ea2..0x61eb0) — fuera de ASCII imprimible, ancho
32. Caller ÚNICO (blsweep): drawChars bl @0x61fc8.

### drawChars(int str /*r0*/, int off /*r1*/, int len /*r2*/, int img /*r3*/, int arg5 /*[sp+0x60]*/) — 1012 B

Pool 0x621cc..0x622aa. Bucle principal @0x61ed8..0x622a2: `i = off;
while (i < off + len && (c = str[i]) != 0) { ...; i++ }` (i en
[sp+0x18]; r5 = img; el bucle avanza i en cada rama).

**Escapes de color** (slots r6 = ancla GOT 0x79eb4):
- '`' 0x60 @0x61eea: salva el color actual *(0x1066b8) (u16, slot
  0x79d3c) en *(0x11c8f0) (u16, slot 0x79d40); luego el carácter
  SIGUIENTE debe ser dígito: idx = c - 0x30, `GRP_SetColor 0x69228
  (*(0x7ebc8) /*.data FONT_COLOR, slot 0x79d44*/ [idx])` @0x61f0a
  (tabla de 4 B/entrada). Consume 2 caracteres del bucle.
- '$' 0x24 @0x61f10: restaura `*(0x1066b8) = *(0x11c8f0)` (swap inverso;
  consume 1 carácter).

**'0'..'9' @0x61f22 — glifos de dígito**: `aux = *(arg5 + 2)`
(estructura de contexto pasada en el 5º arg); `off_img = 9*c - 0xb1`;
`GRP_DrawFontImage 0x69768(img, x?, y?, 5, 9, [sp]=aux[+0x18],
[sp+4]=0)` @0x61f6a; avance x += 6 (@0x6228e).

**'A'..'Z' @0x61f42**: mismo aux y callee; `off_img = 9*c - 0xf0 - 0xff
= 9*c - 0x1ef`; avance x += 6.

**'a'..'z' @0x61f70**: dos sub-ramas — si `(s8)(c - 0x67) <= 0x12` y el
bit de *(c-0x67) está en máscara 0x40601 → `y_arg += 2` y
`off_img = 9*c + 0xfffffddb (= 9*c - 0x25)`; si no `y_arg += 1` y
`off_img = 9*c - 0x25` (r1 = 2/1; QUIRK: la máscara 0x40601 solo activa
el +2 para letras concretas — descenso de cola de glifo). `aux = *(arg5
+ 2)`; `GRP_DrawFontImage(img, x, y?, 7, 9, [sp]=aux[+0x18],
[sp+4]=0)`; avance x += 6.

**Otros imprimibles @0x61fba** (no espacio): `w = specialFont(c)`;
`r4 = *(GOT 0xfffffe94 → 0x11c8f4)[+0x1c]`; `sx = 9*w`
(0x61fd2..0x61fd6); `GRP_DrawFontImage(img, x, y, 7, 9, [sp]=r4,
[sp+4]=0)`; avance x += 6. (0x11c8f4 = struct de contexto de fuente,
4 B, .bss, slot 0x79d48).

**Espacio ' ' 0x20** @0x61fba→0x61fbe: solo `x += 6`, sin dibujo.

**Korean / multi-byte @0x61fe2**: `(u16)k = KStoJohabBytes(&c)
(0x61de0, "no aplica", PDC @141021: convierte el par KS a código Johab;
caller ÚNICO drawChars bl @0x61fe2)`. Descompone k en 3 campos con
máscara 0x1f: `b0 = *(0x11c8f4 + 0)[(k >> 10) & 0x1f]`,
`b1 = *(...+4)[(k >> 5) & 0x1f]`, `b2 = *(...+8)[k & 0x1f]`
(GOT slots 0xfffffe98/fe9c/fea0 → 0x79d4c/0x79d50/0x79d54; en el FILE
0x79d4c = 0x7d954 y 0x79d50 = 0x7d936: tablas .data de índices Johab;
0x79d54 sin volcar). Elección de N ramas de dibujo (lotes
@0x6201c..0x6222e y @0x62232..0x62280) mediante máscaras de bits sobre
b0/b1/b2 (0x63100/0x1000ff/0x200ff00/0x50020/0x8003/0xf603/0x8462) que
deciden: qué registro del struct 0x11c8f4 alimenta el sub-image
([+0]/[+4]/[+8]/[+0xc]/[+0x10]/[+0x14]), el offset y del glifo
(y += 0..5 fórmulas tipo 6*b, 5*b, 4*(b-1)... ver trazado 0x61f42..0x6222e
en contract_events) y el avance x (0xa/6). TODAS las ramas terminan en
`GRP_DrawFontImage 0x69768` con h=9 (una 0xa en @0x6204e) y avanzan
x += 10 (@0x62286) — ancho de glifo coreano 10 vs 6 latino.
HIPÓTESIS (no verificado por A/B): las máscaras clasifican el jamo
inicial/medial/final para elegir la fila/columna del glifo compuesto en
el atlas; el struct 0x11c8f4 (4 B, .bss) y el arg5 (con [+0x18] = imagen
de la fuente y [+0x1c] = imagen alternativa) los rellena el portador
(drawCharString).

**Return**: nada (void); el color modificado por '`' persiste hasta '$'
o hasta que el caller lo restaure.

**Callers de drawChars (blsweep, 2)**: drawCharString 0x624c4 bl
@0x62556 (por línea; PDC 111648) y bl @0x625f2 (por segmento hasta '|',
PDC 111703). drawCharString a su vez: caller ÚNICO handleGameOverUseItem
0x4aa30 bl @0x4ace6 (contrato §8 de contract_save — allí se usa para el
texto del popup de revive).

Globals usadas (todas ya en globals.md salvo indicación): 0x1066b8
color de fuente u16 (slot 0x79d3c), 0x11c8f0 color temporal u16 (slot
0x79d40), 0x7ebc8 FONT_COLOR .data (slot 0x79d44, tabla 4 B/entrada),
0x11c8f4 contexto de fuente (slot 0x79d48; campos +0x18 y +0x1c = args
[sp] del GRP_DrawFontImage; +0/+4/+8/+0xc/+0x10/+0x14 = imágenes por
clase de jamo), 0x7d954/0x7d936 tablas .data de índices Johab (slots
0x79d4c/0x79d50). QUIRK de seguridad: si el carácter tras '`' no es
dígito, el índice queda fuera de FONT_COLOR sin comprobar (lectura
fuera de tabla potencial).

## 20. getDecimalNumber (0x6bcae..0x6bcd6, 40 B) — separa un entero en cociente/resto — u236 (CERRADO trazado 1:1, sin port)

Símbolo .dynsym #2211 validado con readelf (0x6bcaf, 40 B). Firma
(justificada abajo): `void getDecimalNumber(int a /*r0*/, int *out /*r1*/,
int b /*r2*/, int n /*r3*/)`.

Capstone completo (@0x6bcae..0x6bcd4):
```
r7 = n * 10
out[0] = b / a                  ; __aeabi_idiv (blx 0x6e9b8) @0x6bcbc
r0 = (n * 10) * a
out[1] = (r0 / b) % (n * 10)    ; idiv + idivmod @0x6bcc8..0x6bcce
```
En pseudo: `d = 10*n; out[0] = b/a; out[1] = ((d*a)/b) % d`.
HIPÓTESIS anotada (nombres de args no verificables por A/B estático): util
de descomposición decimal para el render de números de la fuente bitmap
(subsistema TEXTO — de ahí su clasificación), con out[0]/out[1] como
dígito(s) a dibujar; el orden exacto de los operandos (a vs b en cada
división) es el literal del binario.

**Sin caller estático** (blsweep 0; barrido manual de BL/BLX imm sobre
todo .text 0x10000..0x79000 → 0 hits; sin pools con 0x6bcae/0x6bcaf;
0 relocs ABS32/REL32 en el binario). Patrón idéntico al de drawChars
u235 (también sin callers fuera de drawCharString — aquí ni eso). No es
OMITIDA red (matemática pura, sin I/O). PDC solo la define (PDC @147928,
sin CALL XREFs). Estado final: ENTENDIDA y huérfana — la clase exacta de
código muerto la decide el COORD si algún día se quiere depurar del
inventario.

## 21. drawCharString (0x624c4..0x625e6, 324 B) — layout por líneas/segmentos sobre drawChars — u237 (CERRADO trazado 1:1, sin port)

Símbolo .dynsym #1493 validado con readelf (0x624c5, 324 B). Caller
ÚNICO (blsweep): handleGameOverUseItem 0x4aa30 bl @0x4ace6 (contract_save
§8). Globals (símbolos .dynsym #1471..#1474, todas .bss):
`charCount 0x11c8e0` (contados al vuelo, ver abajo), `tmpOffset
0x11c8e4` (r6), `charIdx 0x11c8e8` (r4), `charNum 0x11c8ec` (r5) —
PDC 111630 confirma los mismos objetos. `dialogMonologueEnd 0x110950`
(1 B, .dynsym #1471 — símbolo #1471 es 0x110950; charCount es #2015).

**Prologue** (@0x624c4..0x624ee): r7 = str; [sp+0x20] = r1 (y?),
[sp+0x10] = r2, [sp+0x24] = r3; `r0 = 0x1acf8 → PLT/GL_GetStringWidth?`
(devuelve len — r0 a [sp+0x18]); r6/r5/r4 = *(0x799fc)/ *(0x799f4)/
*(0x799f8) → 0x11c8e4/0x11c8ec/0x11c8e8. `r2 = *tmpOffset + *charNum;
if (r2 >= len) return-branch @0x62542` — CAPA DE PAGINACIÓN: el string
ya viene acotado por los contadores persistentes.

**Conteo y salto de línea (0x624f2..0x62540)**: `n = 0; if (len >
*charNum)` — recorre desde `*charNum` saltando bytes >= 0x18 (control:
`if ((u8)(c + 0x50) >= 0x18) skip 1; else skip 2` — los bytes
0xb0..0xc7 son el 2º byte de pares KS/coreanos, QUIRK de la codificación
Johab del original) hasta agotar; luego `c = str[*tmpOffset +
*charNum]`; si c != '|': `if (getSubImageStringLength 0x61e74(str,
*charNum + *tmpOffset, ...) > r3-arg) → *tmpOffset -= (charNum - n0);
*charNum = 0; *charIdx += 1` — WRAP de línea (r3-arg = ancho máx).
Al final (@0x62542) compone el arg de stack para drawChars:
`[sp] = r2_arg + lineHeight * *charIdx` (lineHeight = [sp+0x40], arg de
stack del caller) — el offset vertical por línea lo pone charIdx.

**Segmentos por '|' (0x62556..0x625f6, segunda pasada)**: reinicia
[sp+8]=0 (offset base) y [sp+0x14]=0 (índice de segmento); bucle por
segmento hasta `*charIdx`: dentro, avanza byte a byte con el mismo
skip KS (0x18/2) y corta en '|'; por cada segmento
`getSubImageStringLength(...) > r3` → llama `drawChars 0x61eb8(str,
[sp+8], len, img, [sp+0x10]...)` @0x625f2 (los 2 callers del u235);
tras cada drawChars `x += r3 (ancho)` y `y += lineHeight` acumulados;
cierra con `GRP_SetAlpha 0x69230(0xff)` @0x625be (restaura alpha tras
el render) y re-sincroniza tmpOffset/charNum.

**Cierre (0x625ca..0x625e4)**: `r3 = *(0x110950 dialogMonologueEnd)`
(ldrsb); `return (s8)dialogMonologueEnd - 2 > -2 ? 2 : ...` — literal:
`r0 = (s8)val; r3 = r0 - 2; r3 = r3 - 1 - 1; r0 = r0 - 2 - ...` (cadena
de subs/sbcs) → devuelve 2 si `(s8)dialogMonologueEnd - 1 >= 1` (es
decir, >= 2), si no un valor ≤ 1; HIPÓTESIS anotada: 0x110950 es el
flag de "monólogo terminado" del diálogo y el retorno indica si el
texto cabe en 1 o 2 líneas (el caller handleGameOverUseItem lo usa para
posicionar el popup de revive).

Contraste con u235: aquí la codificación KS (saltos de 2 bytes) sí está
implementada en el bucle; drawChars se apoya en este pre-procesado.

## 22. calculTextImage (0x623c4..0x624a2, 224 B) — cálculo de líneas de diálogo — u238 (CERRADO trazado 1:1, sin port)

Símbolo .dynsym #1481 validado con readelf (0x623c5, 256 B — el size
dinSym incluye el pool; el cuerpo acaba en 0x624a2). Caller ÚNICO
(blsweep): checkDialogHeadAndEmoticon 0x4a100 (PORTADA, u151, dynsym
#1475 — 0x4a64e cae en su rango 1420 B) bl @0x4a64e, justo después de
setEmoticionType(r7, *(sp+0x14)) @0x4a638.

**Stack frame**: `add sp, r4` con r4 = pool 0xfffffbe4 = -0x41c →
RESERVA 0x41c bytes (buffer de línea de 0x400 + locales); epílogo
`add sp, #0x41c` (pool 0x41c @0x624c0). Ancla GOT r5 = 0x79eb4 (la
misma de drawChars).

**Firma**: `void calculTextImage(char *str /*r0*/, int maxW /*r1*/,
int maxLines /*r2*/, int /*r3 sin usar*/)`. Globales del diálogo
(dynsym #433..#437, .bss): currentPrintEnableRemain 0x110860 (slot
0x793bc), currentPrintEnableHeight 0x110864 (0x793b8),
currentTotalLineNum 0x110868 (0x793b4), currentStartLineNum 0x11086c
(0x793b0), currentDialogNum 0x110870 (siguiente, no usada aquí).

**Prólogo** (@0x623d6..0x62416): `r6 = *(GOT 0xfffff440 → slot 0x792f4)
= 0x0 en FILE — puntero a buffer de trabajo (HIPÓTESIS anotada: un
workspace del diálogo, o NULL y se ignora: solo se lee *r6 una vez para
[sp+0x414]); salva *(0x11c8b4 m_stUIBox) en [sp+0x414] (guard/restore
de la cfg del 9-slice, cf. contract_hud §5)`. Luego:
`r0 = strlen(str) (0x1acf8 PLT) → [sp+8]`;
`*currentStartLineNum = 0` (@0x623f0);
`*currentPrintEnableHeight = maxW / 15` (blx 0x6e9b8 __aeabi_idiv)
@0x623fc;
`*currentPrintEnableRemain = (maxW / 15) / 2` (idivmod 0x6ea94, asrs
r1,#1) @0x6240c;
`*currentTotalLineNum = 0`; r6 = &currentTotalLineNum.

**Bucle principal** (@0x62418..0x62488): por línea —
`memcpy(sp+0x14, str + pos, len) (0x1acbc PLT); (sp+0x14)[len] = 0`;
`w = GL_GetStringWidth? (0x6c364)(sp+0x14, 2, 1)` — medición del ancho
de la línea candidata; `if (w > maxW)` → línea completa; si no, si
`pos < strlen` y `str[pos] == '\n'` → r3 = 3 (línea forzada). En ambos
casos `*currentTotalLineNum += 1` (@0x62450). Si r3 == 1 (línea corta
sin '\n') → fin del texto, break a epílogo; si no, avanza saltando
'\n' y ' ' (@0x6245a..0x6246e) y sigue. En cada iteración salta bytes
KS con el patrón u237: `(u8)(c + 0x50) >= 0x18 ? +1 : +2`
(adcs @0x62482, QUIRK Johab idéntico a drawCharString u237/drawChars
u235 — el +1/+2 invertido respecto al drawChars es apariencia: aquí
r1 = adcs del complemento).

**Epílogo** (@0x6248a..0x6249e): `if (*(sp+0x414) != *(0x11c8b4))
free(0x1ad40 PLT)` — QUIRK: compara el POINTER guardado contra el
global, no el contenido; si alguien re-asignó m_stUIBox en medio,
libera el viejo (defensivo; en la práctica nunca dispara). No restaura
el contenido.

ROL: este cálculo alimenta el SCROLL del diálogo (currentStartLineNum /
currentTotalLineNum / currentPrintEnable* los consume
dialogScrollStep 0x4a6b8 nextDialogSetting y dialogTouch u213 —
contract_events §13 @0x4a6ca..f8) y lo llama el pre-render del diálogo
(checkDialogHeadAndEmoticon u151, PORTADA).

## 23. setQuickSlotSameGroupTypeCooltime (0x4f318..0x4f36c, 84 B) + setRegistQuickSlotCooltime (0x4f36c..0x4f3d6, 106 B) — cooldowns de quickslots — u240 (CERRADOS trazado 1:1, sin port)

Símbolos .dynsym validados con readelf: setQuickSlotSameGroupTypeCooltime
#1614 (0x4f319, 84 B), setRegistQuickSlotCooltime #916 (0x4f36d, 116 B).
Trazado completo:

### setQuickSlotSameGroupTypeCooltime(int type /*r0*/)

`QS = *(GOT 0x795c4) = 0x10ff9e` (struct de quickslots, records de
0xa — cf. readDataQuickSlot u-prior: byte->[0], short->[2],
*(u16*)(qs+6) = 0; stride 0xa; slot 0x795c4).
`q = &QS[type]`; `qtype = *(s16*)(q + 2)`.
`for (i = 0; i < 5; i++) { s = &QS[i]` (r2 += 0xa, cmp 0x50):
- `if (*(s8*)(s) == 3) continue` — slot tipo 3 (vacío/desactivado);
- `itype = *(s16*)(s + 2)`;
- `ga = *(s8*)(ITEM_DATA + qtype*9 + *(s8*)s)` — grupo del item del
  slot del ARGUMENTO (ITEM_DATA = *(GOT 0x792e0) = 0xeeaf0, records de
  9 B — tabla compartida con el drawImagePopup, globals.md 302/1735);
- `gb = *(s8*)(ITEM_DATA + itype*9 + *(s8*)s)` — mismo byte de grupo
  con el tipo del slot i;
- `if (ga == gb) { *(u16*)(s+6) = 0x3c; *(u16*)(s+8) = 0x3c; }` —
  cooldown 60 (frames/pases) en ambos campos del record.
QUIRK: la comparación usa `*(s8*)s` (el campo 0 del slot i, NO el del
argumento) como byte de grupo en ambas lecturas — así está en el
binario; no "corregir".

Caller ÚNICO (blsweep): useSlot 0x4f450 bl @0x4f538 (tras el gate de
@0x4f534).

### setRegistQuickSlotCooltime(int type /*r0*/)

`EQ = *(GOT 0x795c0) = 0x11e872 equipItemInven` (.dynsym #762, 848 B,
records de 0x6a — global del inventario de equip, globals.md 1720).
`q = &EQ[type]` (stride 0xa — OJO: mezcla strides: la base es el
inventario de equip pero indexa con stride 0xa de quickslot);
`qtype = *(s16*)(q + 2)`.
`for (i = 0; i < 8; i++) { s = &EQ[i*0xa]` (r3 += 0xa, cmp r1,#8):
- `if (*(s8*)s == 3) continue`;
- `if (i == type) continue` (ip = r0 argumento);
- `ga = *(s8*)(0x11c5ec itemIconImg?? NO — *(GOT 0x792dc) = 0x11c5ec
  itemIconImg es el slot; +qtype*9 + *(s8*)s` — MISMA fórmula que la
  anterior pero con el array de ICONOS de item como "ITEM_DATA" (pool
  0x29f3e + pc 0x4f3a2 = slot 0x792dc → 0x11c5ec, 28 B = 7 punteros).
  QUIRK/POSIBLE BUG DEL ORIGINAL: usar itemIconImg (array de imágenes)
  donde la función hermana usa ITEM_DATA 0xeeaf0 hace que los bytes
  comparados sean bytes de punteros, no grupos. HIPÓTESIS anotada:
  bug del original (copy-paste) o reutilización intencional de la
  dirección; NO corregir sin A/B;
- `gb = *(s8*)(0x11c5ec + itype*9 + *(s8*)s)` (itype = *(s16*)(s+2));
- `if (ga == gb && *(s16*)(s+6) > 0) { q[+8] = s[+8] (u16); q[+6] =
  s[+6] (u16); }` — copia el cooldown del slot encontrado AL slot del
  argumento (@0x4f3b6..0x4f3ca, lee de r1/i y escribe en ip/type).

Caller ÚNICO (blsweep): quickSlotPopupKey 0x2a874 bl @0x2a966 (FALTANTE,
tras bl 0x284cc @0x2a960).

## 24. quickSlotPopupKey 0x2a874 + quickSlotPopupTouch 0x2aa58 + useSlot 0x4f450 — asignación y uso de quickslots — u257 (CERRADOS trazado 1:1, sin port)

Records quickSlot (0x10ff9e, 8×0xa): [0] tipo (0/1 item, 3 skill), [2] (s16)
id, [4] (s16) count, [6] (u16) cooltime restante, [8] (u16) cooltime total.
Slot visible = qsPos*4 + idx (quickSlotPos 0x10ea60 = página, popupSelectIdx2
0x10ea56 = cursor 0..3).

### 24.1 quickSlotPopupKey() 0x2a874..0x2aa28 (434 B)

Gate bKey 0x1066f8; k = *keyCode 0x1066f4:
- k == 0x30 o -0x10 -> cerrar: `setPopupType(0)` (0x29e14); `play(0x1c, 0)`.
- k == -4 o 0x34 -> prev: `popupSelectIdx2 = (popupSelectIdx2 > 0) ?
  popupSelectIdx2 - 1 : 3`.
- k == -3 o 0x36 -> next: `popupSelectIdx2 = (popupSelectIdx2 > 2) ? 0 :
  popupSelectIdx2 + 1`.
- k == 0x31 -> `*quickSlotPos ^= 1` (página); `play(0x1c, 0)`.
- k == -5 o 0x35 -> ASIGNAR: `slot = (u16)((s8)*quickSlotPos*4 +
  (s8)*popupSelectIdx2)`; `rec = quickSlot + slot*0xa`; `rec[0] = (u8)
  *tmpQuickSlotType (0x10ea61)`:
  - tipo 0 (item): `rec[2] = *(u16*)(mainItemInven (0x123b4a) + (s8)
    *selectItemIdx (0x10ea51)*0x6a)`; `resetSlotSum()` (0x284cc);
    `setRegistQuickSlotCooltime(slot)` (0x4f36c); si `(s8)ITEM_DATA
    [9*rec[2]] == 0x1a` -> `setInvenCooltimeCounter((s8)type)` (0x4f204).
  - tipo 3 (skill): `rec[2] = (s8)*tmpSkillId (0x10ea39)`; `rec[6] = rec[8]
    = (u16)(SKILL_DATA[0x1a*skillId+6] * 0xa)`.
  - tipo 1: sólo rec[0] (el id se asigna por otro flujo).
  - Desduplicación: para j = 0..7, j != slot, si `rec_j[0] == rec[0] &&
    rec_j[2] == rec[2]` -> `rec_j[2] = -1`.
  - `setPopupType(0)`; `play(0x1b, 0)`.

### 24.2 quickSlotPopupTouch() 0x2aa58..0x2ad2 (634 B)

- Página: rect isPad ? ((joypadTouchData (0x10fddc)[+0x10]+0xa,
  [+0x14]+0xa, joypadData (0x10fe1c)[+0x18]-5, [+0x1c]-5) : (0x110, 0xfe,
  0x2a, 0x32) — closePointToRect(touch, ...); hit -> `*quickSlotPos ^= 1`;
  `play(0x1c, 0)`.
- 4 slots q = 0..3: misma tabla de posiciones que drawQuickSlot (17.1:
  quickSlotPos 1->(SCRWIDTH-0x93, SCRHEIGHT-0x69), 2->(SCRWIDTH-0x69,
  SCRHEIGHT-0x93), 3->(SCRWIDTH-0x32, SCRHEIGHT-0xa8), default->
  (SCRWIDTH-0xa8, SCRHEIGHT-0x32)); isPad: de joypadData (+0x24/0x28,
  +0x30/0x34, +0x3c/0x40, +0x48/0x4c) y joypadTouchData (+0x18/0x1c,
  +0x20/0x24, +0x28/0x2c, +0x30/0x34) con -3/+0xa. Rect (x-2, y-2, w, h):
  hit -> misma asignación que 24.1 (popupSelectIdx2 = q) pero la
  desduplicación también pone `rec_j[4] = 0`; `setPopupType(0)`;
  `play(0x1b, 0)`.
- Back tras los 4 slots: rect (SCRWIDTH-0x24, 0x1f, 0x1f, 0x1f) — QUIRK:
  el binario deja r3 (rect y) SIN inicializar en ese punto (arrastra el y
  del último slot del bucle); el hit-test real depende de ese valor
  heredado. Binario manda: reproducir la dependencia.
  `setPopupType(0)`; `play(0x1c, 0)`.

### 24.3 useSlot(ctx, slot) 0x4f450..0x4f582 (306 B)

- `if ((s8)*((u8*)ctx + 0x96) == 4) return;` (estado del caller).
- `slot == 9`: si `*(u8*)g_bSpawnUnit (0x10fedc, slot 0x79450) == 0` -> =1;
  return (toggle spawn de unidad, sin usar record).
- `rec = quickSlot + slot*0xa`; `t = (s16)rec[2]`; `t < 0` o
  `(s16)rec[6] > 0` (cooltime) -> return. `type = (s8)rec[0]`.
- **Skill (type 3)**: `checkCanUseSkillMap() (0x4f440) == 0` -> fin;
  `useSkill(ctx, t)` (0x57674); si ok -> `rec[6] = rec[8] = (u16)
  (SKILL_DATA[0x1a*t+6] * 0xa)`.
- **Item**: `count = (s16)rec[4] <= 0` -> fin; `kind = (s8)ITEM_DATA[9*t]`:
  - kind == 0x18 (scroll retorno): `canISave()` (0x34614); si `t == 0x309 &&
    (s16)*currentFieldMap (0x110efe) == 0` -> `setSimpleInfo (0x4bf24)
    ("KEY_STR_1996" @0x76143)`; elif `canISave() != 0` ->
    `idx = itemUseFirstIdx (0x65344)(t, (s8)*mainInvenMaxSize (0x123b48))`;
    `useItem (0x63150)(t, *unitIndex (0x11181c), -1)`; ok ->
    `setQuickSlotSameGroupTypeCooltime(slot)` (0x4f318); fallo ->
    `setSimpleInfo("KEY_STR_1994" @0x76183)`; canISave()==0 -> "KEY_STR_1996".
  - otro kind: `idx = itemUseFirstIdx(t, (s8)*mainInvenMaxSize)`;
    `useItem(t, *unitIndex, idx)`; ok -> setQuickSlotSameGroupTypeCooltime;
    fallo -> `setSimpleInfo("- 사용 실패 -" coreano inline @0x7717c,
    literal propio @0x4f5b0)`.
- Siempre al final: `resetSlotSum(slot)` (0x284cc).

CORRECCIÓN u253 (contract_hud §16, casos 0/3/11): el orden real de
useItem es `useItem(t = itemId, *unitIndex, n/idx)` (r0 = id, r1 = unit,
r2 = n) — confirmado aquí insn-a-insn; §16 decía el orden invertido.

**CORRECCIONES u520 (2026-12-17, re-trazado capstone insn-a-insn para el
port; el binario manda):** (1) `itemUseFirstIdx` @0x65344 recibe TRES
args: (base de mainItemInven = *(GOT 0x792e8) = 0x123b4a, (s8)*
*(GOT 0x792f8) = 0x123b48, id=t) — esta §24.3 omitía la base (r0 se
carga @0x4f4ea con `ldr r0,[r4,r3]`); escanea de atrás hacia adelante y
devuelve (u8) índice o 0xff. (2) La rama NO-scroll llama
`useItem(t, ctx, idx)` @0x4f528-2e (r1 = r7 = el ctx de entrada, que es
la unit), NO *unitIndex — solo la rama scroll (kind 0x18) pasa
**(GOT 0x79318) = *unitIndex @0x4f500 con n=-1. (3) La vía de item solo
se alcanza con type==(s8)rec[0]==0 exacto (@0x4f4b2-4: beq 0x4f4bc);
tipos != 0/3 caen a resetSlotSum sin consumir; el test `cmp r3,#3`
@0x4f4b6/b 0x4f548 es inalcanzable (type 3 ya saltó @0x4f4a8). (4) El
gate de scroll compara t con el LITERAL 0x309 @0x4f4d0 (no GOT). Port:
inventory.c `inven_use_slot` (u520), golden tests/useslot_test.py 515
checks.

## 25. Virtual pad: drawVirtualPad / drawVirtualPad4iPad / virtualPadTouch / virtualPad4iPadTouch — u258 (CERRADOS trazado 1:1, sin port)

Imágenes vía gamePlayingImg (0x11c670, GOT 0x792d4), offsets byte sobre la
base: +0xfc+0x20 UP normal, +0xfc+0x24 UP alternativo (por flip), +0x78
ataque normal, +0x7c ataque con combo, +0x48 overlay save 1, +0xfc+0x14
overlay save 2. Firmas usadas: GRP_DrawImage(img, x, y, a4, sp0) y
GRP_DrawImageEX(img, x, y, a4, sp0, sp4); GL_SetFlipType(n); GRP_SetScale(f);
GRP_SetAlpha(a).

### 25.1 drawVirtualPad() 0x4f768..0x4f8d2 (0x16a B, pool hasta 0x4f8f0)

1. UP: `GRP_DrawImage(img[+0xfc+0x20], 0x50, SCRHEIGHT-0x50, 4, 1)`.
2. Si `*(u8*)pressedTouch (0x1066e9, GOT 0x79b04) != 0`, según `(s8)
   nextFieldMove (0x110f05, GOT 0x79368)` (casos excluyentes en cascada,
   cada bloque re-testea pressedTouch):
   - == 4 -> `GRP_DrawImage(img[+0xfc+0x24], 0x50, SCRHEIGHT-0x50, 7, 1)`.
   - == 0 -> `GL_SetFlipType(4)` + `GRP_DrawImageEX(img[+0x24], 0x50,
     SCRHEIGHT-0x50, 1, 0, 1)`.
   - == 2 -> `GL_SetFlipType(5)` + `GRP_DrawImageEX(img[+0x24], x=0x69,
     y=SCRHEIGHT-0x5a, 5, 0, 1)`.
   - == 6 -> `GL_SetFlipType(3)` + `GRP_DrawImageEX(img[+0x24], 0x50,
     y=SCRHEIGHT-0x5c, 3, 0, 1)`.
3. Ataque: `GRP_DrawImage(img[+0x78], SCRWIDTH-0x29, SCRHEIGHT-0x29, 4, 1)`.
   CORRECCIÓN de la nota previa de sesión: y = SCRHEIGHT-0x29 (sp[0x14]
   guarda el puntero a SCRHEIGHT, no a SCRWIDTH).
4. Si `(s8)*(u8*)initComboCounter (0x106701, GOT 0x7943c) > 0` ->
   `GRP_DrawImage(img[+0x7c], mismas coords, 4, 1)`. CORRECCIÓN: el gate es
   initComboCounter, no la itemdb.
5. Si `canISave() (0x34614) != 0`: `GRP_SetAlpha(0xaa)`; `GRP_DrawImage(
   img[+0x48], SCRWIDTH-0x7e, 0, 0, 0)`; `GRP_SetAlpha(0xff)`;
   `GRP_DrawImage(img[+0xfc+0x14], SCRWIDTH-0xc8, 0, 0, 0)`.

### 25.2 drawVirtualPad4iPad() 0x4fc64..0x4fdec (0x288 B, pool hasta 0x4fe0c)

jd = joypadData (0x10fe1c, GOT 0x796d4): jd[0]=x UP, jd[4]=y UP, jd[8]=
scale UP (float), jd[0xc]=x ataque, jd[0x10]=y ataque, jd[0x14]=scale
ataque (float).

- Entrada: `GRP_SetScale(jd[8])`; UP idle `GRP_DrawImageEX(img[+0xfc+0x20],
  jd[0], jd[4], 4, 0, 1)`.
- Mismos 4 casos nextFieldMove (4/0/2/6) que 25.1 con GRP_DrawImageEX,
  re-aplicando `GRP_SetScale(jd[8])` antes de cada dibujado; mismos flips
  (4/5/3; ==4 usa modo 7 sin flip). Offsets iPad: caso 2 -> x+0x19, y-0xa;
  caso 6 -> y-0xc; caso 0 sin offset.
- Ataque: `GRP_SetScale(jd[0x14])`; img = `*(u8*)fireKeyPressedDraw
  (0x10fdcc, GOT 0x79b0c) != 0 ? img[+0x7c] : img[+0x78]`;
  `GRP_DrawImageEX(img, jd[0xc], jd[0x10], 4, 0, 1)`; después
  `*(u8*)fireKeyPressedDraw = 0` (este dibujo es el consumidor que resetea
  el flag).
- canISave: idéntico a 25.1 paso 5 (sin cambios de coordenadas).

### 25.3 virtualPadTouch() 0x4f8f0..0x4fa32 (0x142 B, pool hasta 0x4fa5a)

`if (readyTouchPress() (0x22d60) != 0) return;` — sólo procesa cuando
devuelve 0. t = getTouchEvent() (0x22e24); tx=[t], ty=[t+4]. Cuatro rects
fijos probados con `closePointToRect(tx, ty, x, y, w, h)` (0x22fac); c =
valor devuelto (cercanía):

- btn1 (0, 0, 0xa0, 0x28), si c1 != 0:
  - Gate: si `(s16)*currentFieldMap (0x110efe, GOT 0x79324) == 1` -> return
    sin acción.
  - `stop()` 0x58b48; `stopVib()` 0x60ca0; `play(0x1c, 0)` 0x58a20;
    `*(u8*)lastHitTargetNumber (0x110a39, GOT 0x7938c) = 0xff`;
    `setUnitStatus(*(u32*)unitIndex (0x11181c, GOT 0x79318))` 0x58df0;
    `*(u8*)firePressed (0x110f02, GOT 0x79364) = 0`;
    `setGamePlayStatus(4)` 0x22850; y cola compartida: `changeInGameMenu(
    0x1c, 1)` 0x2cbb0. CORRECCIÓN de la nota previa de sesión: btn1 TAMBIÉN
    llama changeInGameMenu(0x1c, 1) — las tres ramas btn1/btn2/btn4 saltan a
    una cola común `movs r1,#1; bl changeInGameMenu` en 0x4ff48 (en
    virtualPadTouch 0x4fa2c).
- btn2 (SCRWIDTH-0x32, 0, 0x32, 0x32), si c2 != 0 (sin gate canISave):
  `stop`; `stopVib`; `play(0x1b, c1)`; `setGamePlayStatus(4)`;
  `changeInGameMenu(0x17, 1)`.
- btn3 (SCRWIDTH-0x88, 0, 0x3c, 0x28), si c3 != 0, con gate
  `canISave() (0x34614) != 0`: `stop`; `stopVib`; `play(0x1c, c2)`;
  `setGamePlayStatus(4)`; `changeInGameMenu(0x14, 1)`;
  `setPopupInfo(0, -1, "KEY_STR_1898" @0x76102, 0xfff9d7, -1, 4)` 0x2b334
  (r0=0, r1=-1, r3=color 0xfff9d7, sp0=-1, sp4=4);
  `*(u8*)selectKeyType (0x10ede0, GOT 0x79238) = 0`; return (sin cola
  común).
- btn4 (SCRWIDTH-0xd2, 0, 0x32, 0x28), si c4 != 0, con gate canISave():
  `play(0x1c, c3)`; `setGamePlayStatus(4)`; `changeInGameMenu(0x21, 1)`.

QUIRK: el 2º argumento de play() es un valor de cercanía residual de un
closePointToRect anterior (c1/c2/c3 reutilizados por registro), no un
parámetro con semántica propia.

### 25.4 virtualPad4iPadTouch() 0x4fe0c..0x4ff50 (0x144 B, pool hasta 0x4ff78)

IDÉNTICA insn-a-insn a virtualPadTouch (diff normalizado vacío: mismas
llamadas, mismos rects fijos, misma cola compartida; sólo cambian
direcciones de salto y pool). QUIRK documental: pese a su nombre NO lee
joypadData/joypadTouchData — usa los mismos rects fijos que la variante
normal; el modo iPad sólo existe en el dibujado (25.2). Clon literal
(copy-paste del original).

### 25.5 Observación: trío con dynsym entre virtualPadTouch y drawVirtualPad4iPad

CORRECCIÓN u259: la nota previa de sesión los trató como una función sin
nombre; los tres tienen dynsym:

- `calcScaledSize` 0x4fa5c..0x4fa88 (48 B): devuelve
  `(int)((float)a * ((float)b * 0.1f + 1.0f))` vía __aeabi_i2f/fmul/fadd/
  f2iz (tamaño escalado por el factor de registro).
- `resetJoyPad4iPad` 0x4fa8c..0x4fb5a (208 B): si `isPad() (0x6c090) != 0`
  inicializa campo a campo joypadData (0x10fe1c) y JOYPAD_DATA (0x10fe7c)
  (posiciones por defecto: x=0x50, y derivado de SCRHEIGHT/SCRWIDTH).
- `resetJoyPadTouchdata4iPad` 0x4fb5c..0x4fc64 (264 B): recalcula
  joypadTouchData (0x10fddc) = 8 entradas × {w, h} (8 B c/u): w/h =
  calcScaledSize(GL_GetImageWidth/Height(img), escala del record i de
  joypadData). Imagen por entrada: e0 = img[+0xfc+0x20] (escala jd[8]),
  e1 = img[+0x78] (jd[0x14]), e2 = img[+0x50] (jd[0x20]), e3..e7 =
  img[+0x7c] (jd[0x2c/0x38/0x44/0x50/0x5c]).

LAYOUT confirmado por estas funciones: joypadData = 8 records × 0xc =
{x (i*12), y (+4), scale float (+8)}; joypadTouchData = 8 × {w, h}.
Estas 3 funciones NO tienen fila FALTANTE en SUBSISTEMAS (census futuro).

## 26. Customización de controles: controlCustomTouch 0x50248 + drawControlCustom 0x4ff78 — u259 (CERRADOS trazado 1:1, sin port)

Estado: controlDragDetect (0x10fdd8, GOT 0x79b10) u8; controlDragGapX
(0x10fdd4, GOT 0x79b14) s32; controlDragGapY (0x10fdd0, GOT 0x79b18) s32;
controlChanged (0x10fdd9, GOT 0x7973c) u8; inGameMenuSelectIdx (0x10ea3e)
u8; inGameMenuSelectIdx2 (0x10ea3d) u8 = record de joypadData seleccionado
(0..7); inGameMenuSelectIdx3 (0x10ea3c) s8 = slot asignado.
joypadData = 8×{x, y, scale} (contract_events §25.5); joypadTouchData =
8×{w, h}.

### 26.1 controlCustomTouch() 0x50248..0x504fe (0x2b6 B, pool hasta 0x5053c)

t = getTouchEvent (0x22e24); tx=[t], ty=[t+4], t11 = *(u8*)(t+0x11);
p = readyTouchPress (0x22d60).

Rama DRAG (p != 0):
- Si *(u8*)controlDragDetect == 0 -> return; si t11 == 0 -> return.
- rec = joypadData + (s8)*inGameMenuSelectIdx2*0xc;
  rec.x (jd[i*12+0]) = tx - controlDragGapX;
  rec.y (+4) = ty - controlDragGapY;
  *(u8*)inGameMenuSelectIdx = 1; return.

Rama TAP (p == 0): primero `*(u8*)controlDragDetect = 0`, luego rects con
closePointToRect (0x22fac):
- Back (SCRWIDTH-0x1f, 0, 0x1f, 0x1f): si controlChanged != 0 ->
  `setPopupInfo(0, -1, "Save Changes?" @0x7719e, 0xfff9d7, -1, 4)`
  (0x2b334) y return; si no -> `changeInGameMenu(7)` (0x2cbb0) +
  `*(u8*)inGameMenuSelectIdx = 1`; return.
- Reset (0x14, 0x14, 0x82, 0x28): copia JOYPAD_DATA (0x10fe7c) ->
  joypadData (0x60 B, 24 words); `resetJoyPadTouchdata4iPad()` (0x4fb5c);
  *(u8*)inGameMenuSelectIdx = 1; return (controlChanged NO se toca).
- Save (0x96, 0x14, 0x82, 0x28): si controlChanged == 0 -> return;
  `saveJoypad2File()` (0x49d3c); `*(u8*)controlChanged = *(u8*)(sp+0x10)`.
  QUIRK: el byte escrito es el byte bajo de la cercanía devuelta por el
  closePointToRect del botón Reset (sp+0x10 en ese punto), no un booleano
  calculado.
- 6 rects de slot (0x20+i*0x28, 0x4d, 0x24, 0x24), i=0..5; primer hit ->
  slot = i (init -1). Tras el loop, si slot != -1:
  *(u8*)inGameMenuSelectIdx3 = (u8)slot;
  rec = jd + (s8)*inGameMenuSelectIdx2*0xc; rec[8] (campo scale) =
  (s8)slot - 2; *(u8*)controlChanged = 1; resetJoyPadTouchdata4iPad();
  return.
- Si ningún rect de slot: scan de las 8 entradas de joypadTouchData
  (jt = jtd + i*8 = {w, h}; rec = jd + i*0xc):
  - i <= 1: rect = (rec.x - jt.w/2, rec.y - jt.h/2, jt.w, jt.h)
    (divisiones con redondeo hacia -inf vía ajuste de signo).
  - i >= 2: rect = (rec.x, rec.y, jt.w, jt.h).
  - Hit -> *(u8*)inGameMenuSelectIdx2 = (u8)i;
    *(u8*)inGameMenuSelectIdx3 = (u8)(jd[i*0xc+8] + 2);
    *(u8*)controlChanged = 1; controlDragGapX = tx - rec.x;
    controlDragGapY = ty - rec.y; return.

### 26.2 drawControlCustom() 0x4ff78..0x501fe (0x286 B, pool hasta 0x50248)

- `GRP_SetScale(3)` (r0=3 literal); fondo
  `GRP_DrawImageEX(baseImg (0x11c7b4, GOT 0x792bc)[+0xc4], CX, CY, 4, 0, 1)`.
- sel = (s8)*inGameMenuSelectIdx2; color de selección = 0xff9c00, normal =
  0xa0a0a0; GRP_DrawBox(x, y, w, h, 4, 0).
- UP: `GRP_SetScale(jd[8])`; `GRP_DrawImageEX(gamePlayingImg[+0xfc+0x20],
  jd[0], jd[4], 4, 0, 1)`; color sel==0; box (jd[0], jd[4], jt[0], jt[4]).
- Ataque: `GRP_SetScale(jd[0x14])`;
  `GRP_DrawImageEX(gamePlayingImg[+0x78], jd[0xc], jd[0x10], 4, 0, 1)`;
  color sel==1; box (jd[0xc], jd[0x10], jt[8], jt[0xc]).
- Records 2..7 (sólo box, sin imagen): color sel==k; box
  (jd[k*0xc], jd[k*0xc+4], jt[k*8], jt[k*8+4]) para k=2..7.
- `drawQuickSlot(0, 0)` (0x3ddf8) encima.
- Panel Reset: `drawGameUIBox(0x14, 0x14, 0x82, 0x64, 0, 0)` (0x61670);
  `drawGameUIWidthBox(0x55, 0x28, 0x6e, 4, 0x10)` (0x61964);
  `GRP_SetColor(0xded7de)`; `GL_DrawString("Reset" @0x7718e, 0x55, 0x28, 4)`
  (0x6c414).
- Botón Save: `drawGameUIWidthBox(0xd7, 0x28, 0x6e, 4, 0)`; color =
  controlChanged != 0 ? 0xded7de : 0xa0a0a0;
  `GL_DrawString("Save" @0x77194, 0xd7, 0x28, 4)`.
- Título: `GRP_SetColor(0xa8bbf8)`;
  `GL_DrawString("Size" @0x77199, 0x3c, 0x46, 4)`.
- Loop i=0..5 (x = 0x32 + i*0x28): `GRP_SetScale(i-7)`;
  `GRP_DrawImageEX(gamePlayingImg[+0x80], x, 0x5f, 4, 0, 1)`; si
  `(s8)inGameMenuSelectIdx3 == i` ->
  `drawGameUIActiveBox(x, 0x5f, 0x24, 0xc, 4, 0xc)` (0x617a4).
- `drawCancelButton()` (0x60bdc).

## 27. gamePlayingPressTouch / gamePlayingReleaseTouch (+4iPad) — u260 (CERRADOS trazado 1:1, sin port)

Gates comunes: getViewType() (0x691d8); *(s32*)gamePlayMenuStatus
(0x106758, GOT 0x793d0) == 2; (s8)*gameStatus (0x110f01, GOT 0x79374) == 1;
(s8)unit[*unitIndex (0x11181c, GOT 0x79318)+0x96] != 0xb; después
*(u8*)pressedTouch (0x1066e9, GOT 0x79b04) = (u8)gameStatus (=1). En Press
también *(u8*)forceTurnPressed (0x10ff38, GOT 0x79a6c) = 0.

### 27.1 gamePlayingPressTouch(x, y, a3) 0x5053c..0x507fa (0x2be B, pool hasta 0x50854)

- *(u8*)pressedTouch = (u8)gameStatus (byte leído de la copia local en
  sp+0x14, valor 1); *(u8*)forceTurnPressed = 0.
- Si a3 == 0 — cluster de quickslots (closePointToRect 0x22fac; qs =
  *(u8*)quickSlotPos (0x10ea60, GOT 0x796c4); TODOS con y desde
  SCRHEIGHT (GOT 0x79200)):
  1. (SCRWIDTH-0xea, SCRHEIGHT-0x34, 0x2a, 0x32): quickSlotPos ^=
     (u8)gameStatus (=1); play(0x1e, a3); return.
  2. (SCRWIDTH-0xaa, SCRHEIGHT-0x34, 0x34, 0x39): slot = qs*4.
  3. (SCRWIDTH-0x95, SCRHEIGHT-0x6b, 0x2f, 0x2a): slot = qs*4 + 0x10.
  4. (SCRWIDTH-0x6b, SCRHEIGHT-0x95, 0x2f, 0x2a): slot = qs*4 + 0x20.
  5. (SCRWIDTH-0xaa, SCRHEIGHT-0x34, 0x34, 0x2f): slot = qs*4 + 0x30.
     (slots 2-5: useSlot(*unitIndex, slot, <r2 residual>) 0x4f450; los
     desplazamientos salen de lsls #26 / asrs #24 sobre qs y constantes
     0x80/0xc0 desplazadas #17/#18. NOTA: con qs en {0,1} los slots
     {16..19, 32..35, 48..51} caen fuera de los 8 records de quickSlot
     (8×0xa) documentados — comportamiento original, se deja anotado.)
  6. (SCRWIDTH-0xde, SCRHEIGHT-0x34, 0x34, 0x2a): useSlot(*unitIndex, 9,
     unitIndex) = toggle g_bSpawnUnit.
- (con o sin hit de quickslot) bloque joystick/ataque, sólo si
  getViewType() == 2 (si != 2: re-entra con punto transpuesto
  (y, SCRHEIGHT-x) — 0x507d0):
  - withinRange (0x47ad8) desde el ancla (0x47, SCRHEIGHT-0x47): si
    dist² > 0x2710 (radio 100) -> bloque ataque; si no, dirección:
    dx = x-0x47 / 0x47-x, dy = y-ancla / ancla-y; eje dominante:
    0=abajo, 2=izquierda, 4=arriba, 6=derecha (mismos códigos que
    nextFieldMove).
  - Con la dirección dir:
    - a3 == 0: setUnitStatus(*unitIndex, 0) (0x58df0) y escribe dir (ver
      epílogo).
    - a3 != 0 y (s8)unit[0x96] == 2: si (s8)*0x110f03 (GOT 0x79b1c, mirror
      de dirección) != dir -> setUnitStatus(*unitIndex, 0) y escribe dir;
      si == dir -> bloque ataque sin reescribir.
    - a3 != 0 y unit[0x96] != 2 -> escribe dir sin setUnitStatus.
  - Epílogo de dir (0x507dc): *(u8*)nextFieldMove (0x110f05, GOT 0x79368) =
    dir; *(u8*)0x110f04 (GOT 0x7936c, mirror) = dir; *(u8*)0x10fedd
    (GOT 0x79a68, junto a g_bSpawnUnit) = dir; *(u8*)forceTurnPressed = 1;
    *(u8*)0x110f03 = dir.
  - Bloque ataque (0x5074e): withinRange desde (SCRWIDTH-0x29,
    SCRHEIGHT-0x29) (centro del botón de ataque); dist² > 0x640 (radio 40)
    -> return.
    - a3 == 0 -> SINTETIZA TECLA: *(u8*)0x106700 (contador de tecla
      presionada, GOT 0x7940c) += 1; *(u8*)0x1066eb (flag de tecla
      soltada, GOT 0x79414) = (u8)a3 (=0); *(s32*)0x1066fc (pressed_arg,
      GOT 0x79410) = -5; *(u8*)0x1066ea (GOT 0x79b00) = 1
      (keyPressed2 llamara gamePlayingKeyPressed(-5)).
    - Si (s8)*currentWeaponType (0x7d040, GOT 0x799a4) != 2 -> return; si
      (s8)*nextFieldMove == 8 -> return; si no: nextFieldMove = 8 y
      *(u8*)0x110f04 = 8 (mismo par que escribe useSkill).

### 27.2 gamePlayingReleaseTouch(x, y) 0x50854..0x508f8 (0xa4 B, pool hasta 0x5092c)

Gates comunes; pressedTouch = 1. getViewType() == 2 (si no: punto
transpuesto (y, SCRHEIGHT-x), 0x508f0):
- withinRange desde el centro del botón de ataque (SCRWIDTH-0x29,
  SCRHEIGHT-0x29); dist² <= 0x510 (radio 36) ->
  *(u8*)0x1066eb (keyReleaseFlag, GOT 0x79414) = 1; *(s32*)0x1066f0
  (keyReleaseCode, GOT 0x79418) = -5 (keyReleased2 sintetiza release de
  -5); return.
- Si no: si (s8)*nextFieldMove != 8 -> nextFieldMove = 8;
  *(u8*)0x110f04 (justOneMove) = 8; si *(u8*)shotReleased (0x110004,
  GOT 0x79440) == 0 -> shotReleased = 1.

### 27.3 gamePlayingPressTouch4iPad(x, y, a3) 0x5092c..0x50c2a (0x2fe B, pool hasta 0x50c58)

Misma estructura que 27.1 pero rects/anclas desde joypadData (jd,
0x10fe1c) y joypadTouchData (jt, 0x10fddc) — record i = jd[i*0xc]{x,y},
entrada i = jt[i*8]{w,h}; rects inflados ±5:
- a3 == 0 — cluster (records 2..7):
  1. rec2 (jd[0x18]-5, jd[0x1c]-5, jt[0x10]+0xa, jt[0x14]+0xa):
     quickSlotPos ^= (u8)gameStatus; play(0x1e, a3); return.
  2. rec3 (jt[0x18]+0xa / jt[0x1c]+0xa, jd[0x24]-5, jd[0x28]-5): slot =
     qs*4.
  3. rec4 (jd[0x30/0x34]-5, jt[0x20/0x24]+0xa): slot = qs*4 + 0x10.
  4. rec5 (jd[0x3c/0x40]-5, jt[0x28/0x2c]+0xa): slot = qs*4 + 0x20.
  5. rec6 (jd[0x48/0x4c]-5, jt[0x30/0x34]+0xa): slot = qs*4 + 0x30.
  6. rec7 (jd[0x54/0x58]-5, jt[0x38/0x3c]+0xa): useSlot(*unitIndex, 9, ...).
- a3 != 0 o sin hit: getViewType() == 2 (si no: transposición como 27.1,
  0x50bfa); ancla joystick = (jd[0], jd[4]) con radio jt[0]/2 + 0x28
  (comparación con radio²); dirección idéntica a 27.1; mismos epílogos
  (setUnitStatus/dir-writes).
- Bloque ataque: centro (jd[0xc], jd[0x10]), radio jt[8]/2 + 5; después
  misma síntesis de tecla -5 (a3==0) y mismo gate currentWeaponType==2 ->
  nextFieldMove=8.

### 27.4 gamePlayingReleaseTouch4iPad(x, y) 0x50c84..0x50d32 (0xae B, pool hasta 0x50d5a)

Clon de 27.2 con centro de ataque (jd[0xc], jd[0x10]) y radio jt[8]/2 + 5
(en vez de 36 fijo); resto idéntico (release -5 sintetizado, o
nextFieldMove=8 + justOneMove=8 + shotReleased=1).

## 28. Familia buttonInfoWindow + getActionPopupType — u261 (CERRADOS trazado 1:1, sin port)

Datos: popupData (0x7cdcc, GOT 0x7968c, en .rodata): por tipo t de
getActionPopupType, popupData[t*4] = nº de botones (0..4) seguido de
popData[t*4+1..] = índices de string en popupMenuTxt (0xb847c, GOT 0x79690,
strings de 0x20 B). m_nButtonInfoIndex (0x10eb04, GOT 0x79684);
m_nPressButtonType (0x10eb00, GOT 0x79688); m_nScrollStartY (0x10eaf8,
GOT 0x79694); scroll backup 0x10e978 (sin nombre en globals.md).

### 28.1 getActionPopupType() 0x299e8..0x29b00 (0x118 B)

t = getPopupType() (0x277c8); switch sobre (s8)*inGameStatus (0x10ea41,
GOT 0x793d4):
- 0xc o 0x16 -> 0x12.
- 1: t == 0xb -> 0x12; si no k = ITEM_DATA[9**(s16*)selectItem (0x10ea58,
  GOT 0x79624) + 7] (s8): k != 0 -> 0x12; k == 0 -> 0x13.
- 2: t != 0 -> 0xff; *(s32*)selectItem == 0 -> 0xff; k = (s8)
  ITEM_DATA[9*id+7]: >5 -> 0xff; k==0 -> 0; k==1 -> 1; k==2 ->
  checkQuickSlotItem(id) (0x299a4) != 0 ? 8 : 2; k==3/4/5 -> 3/4/5.
  (tabla __gnu_thumb1_case_uqi de 6 entradas 03/15/05/0d/0f/11 @0x29acc,
  base 0x29acc, destino 0x29acc+2*e.)
- 4: s = (s8)*select_active_skill_select (0x10e9d3, GOT 0x79674): s==1 ->
  checkRegistQuickSlotSkill((s8)*tmpSkillId (0x10ea39)) (0x29974) != 0 ?
  0xb : 0xa; s==2 -> 9; s==0 -> 0x12; otro -> 0xff.
- 0x15 -> 0xe + (buyItemStatus (0x10e9d2, GOT 0x7967c) != 0 ? 1 : 0).
- 0x1b -> 0x10 + (putMyInvenToStashStatus (0x10e989, GOT 0x79680) != 0 ?
  1 : 0).
- otro -> 0xff.

### 28.2 drawBaseResultPopup(x, y, w, h) 0x29b20 y drawInvenPopup(x, y, w, h) 0x29b30 (16 B cada una)

Gemelas: `drawGameUIBox(x, y, w, h, 0, 5)` (0x61670) — r2/r3 pasan sin
tocar, sp0=0, sp4=5.

### 28.3 Accesores diminutos (con dynsym, sin fila)

- getItemStrColor 0x29b40 (28 B): idx (u8) <= 4 -> *(u32*)(tabla@0x77770 +
  idx*4); si no 0 (tabla de 5 colores de string de popup).
- setButtonInfoIndex 0x29b5c / getButtonInfoIndex 0x29b6c:
  *(s32*)m_nButtonInfoIndex (0x10eb04) = v / return.
- setSelectedButtonType 0x29b7c / getSelectedButtonType 0x29b8c:
  *(s32*)m_nPressButtonType (0x10eb00) = v / return.
- setDrawItemInfoStartY 0x29e04: *(s32*)m_nScrollStartY (0x10eaf8) = v.

### 28.4 drawButtonInfoWindow(x, y, mode) 0x29b9c..0x29cee (0x152 B, pool hasta 0x29cf0)

- h = mode != 0 ? 0xe0 : 0xac; `drawGameUIBox(x, y, 0x118, h, 0, 0)`.
- t = getActionPopupType(); t < 0 -> fin. n = (s8)popupData[t*4]; n <= 0 ->
  fin.
- Layout de botones (bx[i] en sp+0x28, by[i] en sp+0x38, relativos a
  (x, y+h)):
  - n==1: bx = [x+0x64]; by = [h-0x22].
  - n==2: bx = [x+0x32, x+0x96]; by = [h-0x22, h-0x22].
  - n==3: bx = [x+0x11, x+0x64, x+0xb7]; by = [h-0x22]×3.
  - n==4: bx = [x+0x32, x+0x96, x+0x32, x+0x96]; by = [h-0x3f, h-0x3f,
    h-0x22, h-0x22] (2×2).
- Por botón i: `GRP_DrawImage(gamePlayingImg[+0xc0], bx[i], by[i], 0, 0)`;
  `GRP_SetColor(0x443419)`; `GL_DrawString(popupMenuTxt +
  popupData[t*4+1+i]*0x20, bx[i]+0x28, by[i]+0xc, 4)`.
- mode != 0 -> `GRP_DrawImage(baseImg[+0x44], x+0xff, y+8, 1, 0)`.

### 28.5 drawButtonInfoWindow2(x, y, mode) 0x29cf0..0x2e02 (0x114 B, pool hasta 0x2e04)

Igual que 28.4 pero SIN drawGameUIBox y h = mode != 0 ? 0x108 : 0xac;
layouts: n==1: bx=[x+0x50]; n==2: bx=[x+0x1e, x+0x82]; n==3: bx=[x+0x1e,
x+0x82, x+0x1e] con by=[h-0x3f, h-0x3f, h-0x22]; n==4: bx=[x+0x1e, x+0x82,
x+0x1e, x+0x82] con by=[h-0x3f, h-0x3f, h-0x22, h-0x22]. Misma imagen
[+0xc0], mismo color 0x443419, mismos strings; sin el draw de baseImg.

### 28.6 buttonInfoWindowTouch(x, y) 0x2d978..0x2db30 (0x1b8 B, pool hasta 0x2db2e)

- totalLine = getItemInfoTotalLine (0x2d968); startY =
  getDrawItemInfoStartY (0x2cb90); t = getTouchEvent.
- Si *(s32*)(t+0x14) == 1 (press fresco, contract_events §10.1):
  *(s32*)0x10e978 = startY (snapshot para drag de scroll).
- p = readyTouchPress; p != 0 -> return.
- Scroll (sólo si totalLine > 6):
  - rect (CX-0x64, y+0x3e, 0xc8, 0x3c): startY =
    min(startY+0x14, 0x3e) -> setDrawItemInfoStartY.
  - rect (CX-0x64, y+0x7a, 0xc8, 0x3c): startY =
    max(startY-0x14, 0xb6 - 0x14*totalLine) -> setDrawItemInfoStartY.
- Botones: t2 = getActionPopupType(); t2 < 0 o n = popupData[t2*4] <= 0 ->
  fin. Layouts (w×h por caso): n==1: 1 botón (x+0x5a, y+0xb4) 0x64×0x2c;
  n==2: (x+0x32, y+0xbe) y (x+0x96, y+0xbe) 0x50×0x18; n==3: (x+0x11,
  x+0x64, x+0xb7 en y+0xbe) 0x64×0x18; n==4: (x+0x32/x+0x96 en y+0xa1 y
  y+0xbe) 0x50×0x18. Hit con closePointToRect(tx,ty,bx,by,w,h) ->
  `setButtonInfoIndex(i)`; `pressTouchKeyEvent(-5)` (0x22f88) y fin.
- Ningún botón: rect (x+0xe6, y, 0x32, 0x32) -> `pressTouchKeyEvent(-0x10)`
  (cancelar).

## 29. getNumberWidthCount(int n /*r0*/) 0x6bc90..0x6bcac (30 B, dynsym 0x6bc91) — u265 (CERRADO trazado 1:1, sin port)

- Único bl: `__aeabi_idiv` (blx 0x6e9b8 @0x6bc9e); leaf en lo demás.
- Capstone completo:
```
06bc90 push {r3, r4, r5, lr}
06bc92 subs r5, r0, #1
06bc94 orrs r5, r0          ; r5 = (n-1) | n
06bc96 movs r4, #0
06bc98 lsrs r5, r5, #0x1f   ; sign = ((n-1)|n) >>> 31  (1 si n <= 0)
06bc9a b 0x6bca2
06bc9c movs r1, #0xa
06bc9e blx __aeabi_idiv     ; n /= 10
06bca2 adds r3, r4, r5      ; r3 = cnt + sign
06bca4 adds r4, #1
06bca6 cmp r0, #0
06bca8 bgt 0x6bc9c
06bcaa adds r0, r3, #0
06bcac pop {r3, r4, r5, pc}
```
- Semántica: `return digitos_decimales(n) + ((n <= 0) ? 1 : 0)` — el bucle
  divide entre 10 mientras n > 0; el `(n-1)|n` inicial es el cálculo del bit
  de signo (n<=0 → +1, ancho del '-'/dígito 0). n=0 → 1; n<0 → 1.
- Corrobora docs/fase0_boot_dungeons_otros.md §OTROS (pdc: "cuenta dígitos
  decimales; el n-1|n inicial es artifact del pdc" — el ASM muestra que es el
  bit de signo sumado, no artifact).
- Gemelo de getDecimalNumber (§20, u236, 0x6bcae — siguiente función).
