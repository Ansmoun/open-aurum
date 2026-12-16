# contract_audio — AUDIO/VIBRACION

Contrato del subsistema AUDIO/VIBRACION (25 funciones: 11 portadas,
pendientes según SUBSISTEMAS.md). Evidencia de trazado 1:1 por unidad.

## 1. Stubs y wrappers BGM + cluster vibración — u232 (CERRADOS trazado 1:1, sin port)

### Stubs BGM (sin callers BL — barrido vacío, código muerto en este build)

| ELF | Cuerpo |
|---|---|
| BGM_ResumeMusic 0x6c108 | `bx lr` (no-op) |
| BGM_SetVolume 0x6c10a | `bx lr` (no-op) |
| BGM_GetVolume 0x6c10c | `movs r0,#0; bx lr` (return 0) |
| BGM_SetSoundSpeed 0x6c110 | `bx lr` (no-op) |

### Wrappers BGM (tail-call a JNI de la familia 0x1c4xx, "no aplica" en SUBSISTEMAS)

- **BGM_ReleaseResource 0x6c0f6..0x6c0fc**: `push {r3,lr}; bl 0x1c408
  (JNI_ReleaseBGMResource); pop` — wrapper puro. Caller ÚNICO:
  startSound 0x58a94 bl @0x58aaa.
- **BGM_PlayMusic 0x6c0fe..0x6c104** (PORTADA audio.h): `push; bl
  0x1c470 (JNI_StartBGMSound); pop`. Caller ÚNICO: startSound 0x58a94
  bl @0x58aba — startSound encadena release del BGM anterior + play del
  nuevo.

### Cluster vibración (globals nuevas)

- **0x11c5c8** (u8, .bss, slot GOT 0x79d2c): flag "vibración activa".
- **0x11c5c0** (int, .bss, slot GOT 0x79d28): contador/duración de
  vibración.
- **0x106749** (u8 (s8), .bss, slot GOT 0x79330): nivel de vibración
  (nivel <= 0 desactiva el camino activo).

**stopVib 0x60ca0..0x60cb2 (11 hw)**:
```
*(u8*)*(GOT 0x79d2c) = 0     ; 0x11c5c8 flag = 0  (pool 0x19084, pc 0x60ca8)
*(int*)*(GOT 0x79d28) = 0    ; 0x11c5c0 counter = 0 (pool 0x19078, pc 0x60cb0)
```
QUIRK: NO llama a ningún JNI de paro — solo limpia los dos globals; el
corte físico de la vibración queda en el lado Java (o pendiente de
localizar un JNI_StopVibrator).

**runVib 0x60cbc..0x60cf4 (29 hw)** — caller ÚNICO (blsweep): updateGame2
0x22d0c bl @0x22d16 (por frame; PORTADA kill.c/boot.c):
```
r4 = *(GOT 0x79d2c); if (*(u8*)0x11c5c8 == 0) return;         @0x60cc4-c8
n = (s8)*(u8*)*(GOT 0x79330) = (s8)*0x106749;                 @0x60cca-d6
if (n <= 0) return;                                           @0x60cd8 (SIN limpiar flag)
c = *(int*)*(GOT 0x79d28) = *(int*)0x11c5c0;                  @0x60cde-e0
if (c == 0) stopVib();                     @0x60ce6
else        bl 0x1c968 JNI_StartVibrator;  @0x60cec
*(u8*)0x11c5c8 = 0;                                            @0x60cf0-f2
```
Semántica: barrido por frame del flag de vibración: si hay flag y nivel
> 0, rearranca el vibrador JNI mientras el contador dure y al llegar a 0
limpia estado vía stopVib. QUIRK: la rama nivel <= 0 sale SIN limpiar el
flag ni parar el JNI (el flag queda armado para cuando el nivel suba).

Callers de stopVib (blsweep, 11): 9 en los handlers de campo/pad
0x4f602/0x4f672/0x4f6b4/0x4f936/0x4f986/0x4f9c4/0x4fe52/0x4fea2/0x4fee0
(FALTANTES de INPUT), 0x55c6a (gamePlayingPaint zona) y runVib @0x60ce6.

## 3. Bloque de volumen: initSound + soundSetting + volumeDown/Up + startSound — u251 (CERRADO trazado 1:1, sin port)

Las 5 FALTANTES restantes de AUDIO trazadas (2026-12-15 sesión 2).
Anchor GOT 0x79eb4. Bloque de globals de audio (bss, adyacentes):

| Global | Tipo | Papel (denominación HIPÓTESIS salvo indicación) |
|---|---|---|
| 0x11c3f8 | u8 | flag (slot 0x79c18) — cero en init |
| 0x11c3f9 | u8 | flag (slot 0x79c14) — cero en init |
| 0x11c3fa | u8 | flag "otro canal off" (slot 0x79698) — cero en init; soundSetting lo usa en rama mute |
| 0x11c3fc | int | (slot 0x79a14) = -1 en initSound |
| 0x11c400 | int | destino del -1 en initSound y del mute en soundSetting (slot 0x79c10) |
| 0x11c404 | u8 | selector de divisor (slot 0x79c0c): !=0 → usa 0x11c410 |
| 0x11c408 | int | VOLUMEN bruto actual (slot 0x799d0) |
| 0x11c40c | int | VOLUMEN máximo/por defecto (slot 0x79c20) |
| 0x11c410 | int | divisor alternativo (slot 0x79c1c) = 100 en init |
| 0x11c414 | int | VOLUMEN efectivo 0..100 (slot 0x79c08) |
| 0x11c418 | u8 | flag "sonido ON" (slot 0x799d4) |
| 0x11c41c | int | (slot 0x79a10) = 0 en initSound |
| 0x11c40c-lectura en volumeUp/Down vía *0x11c40c | | máximo para el wrap |

### 3.1 initSound() — ELF 0x5888c (G 0x6888c), 188 B

Caller ÚNICO: initFunction 0x225b0 bl @0x22988 (blsweep).
```
*0x11c41c = 0; *0x11c418(b) = 1; *0x11c400 = -1; *0x11c3fc = -1;
*0x11c3fa(b) = 0; *0x11c3f9(b) = 0; *0x11c3f8(b) = 0;   @0x5889a-c8
*0x11c410 = 100;                                        @0x588d4
if (*0x11c40c > 100) { *0x11c40c = 100; *0x11c404(b) = 1; }
else                 *0x11c40c = 5;                     @0x588da-e6
*0x11c408 = (*0x11c40c >> 1) + 1;   — volumen inicial = max/2 + 1 @0x588e8-f2
r5 = *0x11c408; div = (*0x11c404(b) != 0) ? *0x11c410 : (QUIRK: el
    divisor leído es SIEMPRE *0x11c410 — el else no recarga, r1
    conserva 0x11c40c del paso anterior SOLO si el byte es 0... ver
    nota); v = __aeabi_idiv blx 0x6e9b8(100, div) * r5;
*0x11c414 = min(v, 100)                                 @0x588f4-90c
bl AV_Init 0x6c144                                      @0x590e
```
NOTA (quirk del divisor, trazado ASM @0x588f4-900): r1 se carga con
*0x11c410 SOLO si *(u8)0x11c404 != 0 (ldr r1,[r3] con r3=0x11c410);
si el byte es 0, r1 conserva el valor del ldr anterior — que en este
punto es *0x11c40c (post-ajuste). idiv(100, divisor) con divisor 5/100.

### 3.2 soundSetting() — ELF 0x58948 (G 0x68948), 128 B

Callers (blsweep, 3): bl @0x4f122 (INPUT, función de key), bl @0x589e4
(volumeDown), bl @0x58a12 (volumeUp).
```
vol = *0x11c408;
if (vol > 0) {
    *0x11c418(b) = 1;
    div = (*(u8)*0x11c404 != 0) ? *0x11c410 : *0x11c40c;   @0x58964-74
    v = __aeabi_idiv blx 0x6e9b8(100, div) * vol;           @0x5897a
    *0x11c414 = v; if (v > 100) *0x11c414 = 100;            @0x58980-88
} else {
    *0x11c418(b) = 0;
    *0x11c3fa(b) = 0;                                       @0x58992
    *0x11c400 = -1;                                         @0x5899e
    *0x11c414 = 0;                                          @0x589a0
}
```
Aquí el divisor SÍ se recarga en ambas ramas (al contrario que en
initSound — quirk de register-reuse solo allí).

### 3.3 volumeDown() — ELF 0x589c8 (G 0x689c8), 44 B — SIN callers BL (callback vía puntero)

```
*0x11c408 -= 1;                          @0x589d0-d4
if (*0x11c408 < 0) *0x11c408 = *0x11c40c;   — wrap al máximo @0x589d6-e2
bl soundSetting 0x58948                  @0x589e4
```

### 3.4 volumeUp() — ELF 0x589f4 (G 0x689f4), 44 B — SIN callers BL (callback vía puntero)

```
*0x11c408 += 1;                          @0x58a02-08
if (*0x11c408 > *0x11c40c) *0x11c408 = 0;   — wrap a 0 (cíclico) @0x58a0a-10
bl soundSetting 0x58948                  @0x58a12
```
QUIRK conjunto: el volumen es CÍCLICO — Up sobre el máximo vuelve a 0
(mute) y Down bajo 0 salta al máximo. El 0 cuenta como "sonido OFF"
(rama else de soundSetting).

### 3.5 startSound(id /*r0*/, loop /*r1*/) — ELF 0x58a94 (G 0x68a94), 58 B

Caller ÚNICO: play 0x58a20 bl @0x58af0 (blsweep).
```
t = getAudioChanelType 0x6c0da();        @0x58a9a
if (t == 0) {                            — canal BGM
    if (JNI_IsPlayingBGMSound 0x1c4e0() != 0) return;   @0x58aa2-a8
    BGM_LoadResource 0x6c134(id);                        @0x58ab0
    BGM_PlayMusic 0x6c0fe(id, (loop != 0));              @0x58aba
        (r1 = resultado sbcs subs/1 @0x58ab6-b8: 1 si loop >= 1,
        0 si loop == 0 — verificado con los 3 casos)
} else {                                 — canal efecto
    SND_PlaySound 0x6c0e6(id, (loop != 0));              @0x58ac8
}
```
QUIRK: en la rama BGM, el argumento "loop" hace doble uso (mismo valor
pasado a LoadResource NO — solo a PlayMusic); el check
JNI_IsPlayingBGMSound evita reiniciar un BGM ya en marcha.

## 2. PENDIENTES — RESUELTOS en u424 (ver §4)

1. ~~Escritores de 0x11c5c0/0x11c5c8~~: el barrido exhaustivo de xrefs
   PC-relativas (19 sites, oráculo audio_u424_audit.py) demuestra que
   los ÚNICOS accesos nativos son stopVib/runVib. No existe escritor
   nativo del counter/flag: la vibración no se arma nunca desde este
   build nativo (HIPÓTESIS: el lado Java escribe los globals vía JNI,
   o el ciclo completo es código muerto).
2. ~~Lector/consumidor del nivel 0x106749~~: único acceso nativo =
   runVib 0x60cca (lectura s8 como gate). Sin escritor nativo (mismo
   barrido). El getter con 67 callers (0x22d60) NO lee este global:
   lee la struct vecina 0x1066d0 (§4.2) — la agrupación previa era una
   coincidencia de adyacencia en el .bss.
3. ~~JNI_StopVibrator~~: existe (dynsym 0x1c9d9, 104 B; nombres Java
   startVibrator/stopVibrator en .rodata 0x742c0) pero tiene 0 callers
   BL en el .text — código muerto en este build, igual que los stubs
   BGM de §1. runVib nunca lo invoca (su "paro" es el QUIRK del flag).

## 3. PORT de la cola de sonido — u297 (soundq.c/soundq.h, verde)

Port 1:1 de la capa logica ELF (direcciones ELF = Ghidra - 0x10000).
Backend JNI como hooks; globals del motor inyectados en SoundQEnv.

### 3.6 Funciones portadas (ELF)

| funcion port | ELF | notas |
|---|---|---|
| soundq_is_valid_channel | 0x6c0da | ch > 12 -> 1 (getAudioChanelType §3.5) |
| soundq_bgm_set | 0x6c114 | *0x1ea138 = id (BGM_SetSoundNumber) |
| soundq_bgm_get | 0x6c168 | BGM_GetSoundNumber @G 0x7c168 |
| soundq_play | 0x58a94 | startSound §3.5 (arg r1 = flag vol/loop) |
| soundq_request | 0x58a20 | play @G 0x68a20; gates 0x10673e/0x10673d + tipo (s8)0xd8d37[id]; req_id 0x11c400 < 0 -> id+flag; si no, overwrite salvo vol_pending == 0xa; siempre *0x11c3f9 = 0xa al final |
| soundq_run | 0x58ad0 | runSound: gate 0x11c3e8 + req_id >= 0; play; copias 0x11c3fc/0x11c3f9<-0x11c3f8; counter 0x11c41c = (vol!=0)?-1:1 (sbcs @0x58b0a); req_id=-1; flag=0 |
| soundq_stop_tick | 0x58b48 | JNI_StopAllEffectSound (0x6c0ee -> 0x1c69d) + limpia 0x11c3e8 |
| soundq_play2 | 0x58b64 | play2 @G 0x68b64; ver abajo |

### 3.7 play2 @ELF 0x58b64 (detalle insn verificado u297)

- Gate *0x10673e == 0 -> return (@0x58b6e); contador *0x11c41c: si > 0
  y *0x11c3fa == 0, ++ (@0x58b7c..8a); <= 0x14 -> return (@0x58b8e).
- *0x106758 != 2 -> return; st = *0x110f01; (unsigned)(st-1) > 1 ->
  return (@0x58ba4).
- st == 2: v = *(u16*)(0x110954 + 2**(int*)0x110870) (@0x58bb4);
  (unsigned)(v-0x6a) <= 1 o v == 0x6e -> return. st != 2: *0x110952 o
  *0x110953 != 0 -> return.
- Scan @0x58be0: rec = *(ptr 0xbe2d6) + 0x24 * (s16)*(0x110efe)[0]
  (muls 0x24 @0x58bee); (s16)rec[+0x12] == -1 (@0x58bf8 beq) o
  getBGM() >= 0 (@0x58bfe bge) saltan al TAIL (0x58c1c), NO a la
  salida; si no: request((s16)rec[+0x12], 1) + *0x11c3e8 = 1.
- TAIL @0x58c1c: *0x11c400 == -1 -> return; *0x11c408 == 0 -> return;
  stopTick (0x58c30) + *0x11c3e8 = 1.
- El front-end raylib ya replica play2 inline en main.c (ca608f1);
  soundq.c es el cuerpo ELF de referencia (main.c intacto).

### 3.8 Golden

tests/soundq_test.py + soundq_golden.c (40 escenarios; hooks JIP/JRL/
JLD/JST/JEF/JSP logueados y comparados contra el espejo ASM). Suite
154/154; make all + rayapp 0 warnings.

## 4. Cluster vibración + subsistemas vecinos — u424 (trazado, sin port)

Oráculo: tools/audio_u424_audit.py TODO CONFORME (74 checks). Método:
barrido exhaustivo de xrefs PC-relativas en .text — los pools guardan
OFFSETS (el word "0x19084" de §1 era el valor del pool, no su dirección):
ldr literal T1 (0x48xx-0x4Fxx) emparejado con add Rd,pc del MISMO
registro (T2 [15:9]=0100010, Rm=15) dentro de k=1..8 halfwords;
resolución w + add_addr + 4. 19 sites exactos en todo .text; además
blsweep de callers y dynsym/rodata de los JNI.

### 4.1 Globals de vibración (§1): sin escritor nativo

Los 5 sites de 0x11c5c0/0x11c5c8/0x106749 (slots 0x79d28/0x79d2c/0x79330)
pertenecen todos a stopVib 0x60ca0 y runVib 0x60cbc. Consecuencia: en el
build nativo el flag nunca se arma, el counter nunca se fija y el nivel
nunca se escribe (todo .bss a 0) — runVib sale siempre por el primer
ldrb==0. El único bl JNI es 0x60cec -> JNI_StartVibrator; JNI_StopVibrator
0x1c9d9 (dynsym, 104 B; startVibrator/stopVibrator en .rodata 0x742c0)
tiene 0 callers BL. HIPÓTESIS CERRADA en u426 (contract_jni.md §5): el
lado Java TAMPOCO escribe estos globals ni llama a startVibrator —
la vibración está MUERTA en este build, verificada en ambos extremos
del puente (nativo sin escritor + dex sin invokes).

### 4.2 Subsistema FEEDBACK — struct @0x1066d0 (slot GOT 0x7932c, tipo 23)

La API 0x22dxx-0x23xxx (antes sin atribuir) opera sobre la struct vecina
0x1066d0 — NO sobre el nivel de vibración:

| Función | ELF | Cuerpo (insn citadas en el oráculo) |
|---|---|---|
| getS1 | 0x22d60 (16 B) | r0 = *(u8*)(0x1066d0+0x10); return byte >= 1 (subs/sbcs @0x22d68-6a). 67 callers (0x1d620..0x50252) |
| setS1_a | 0x22d74 (58 B) | caller 0x23154; if getS1(): *(u8*)+0x10 = 0 (strb @0x22d88); *(u8*)+0x11 = 1 (@0x22da2); *(int*)+0x4/+0x8/+0xc = r1/r4; *(int*)+0x14 = 0 (@0x22dac) |
| setS1_b | 0x22db8 (44 B) | caller 0x2324c; *(int*)+0x0 = r2 (@0x22dd0); *(int*)+0x4 = r4 (@0x22de0) |
| setS1_c | 0x22dec (46 B) | caller 0x231cc; *(int*)+0x0 = r2 (@0x22e04); *(int*)+0x4 = r4; *(u8*)+0x11 = 0 (@0x22e18) |
| tickS1 | 0x22e30 (28 B) | v = *(int*)+0x14 (@0x22e36): <0 -> nada; 0..9 -> v++ (@0x22e40); >9 -> v = -1 (rsbs @0x22e46); store (@0x22e48) |
| wrapS1 | 0x22e50 (8 B) | tail-call tickS1 @0x22e52 |
| handlerS1 | 0x22e6c | if *(int*)+0x0 == 4 -> out; jumptable uqi @0x6e990 sobre *(int*)+0x14 en 1..4 (@0x22e80-86) -> 4 ramas (0x22e96..) |
| contenedor | 0x22ec4 | caller ÚNICO 0x230e6; jumptable uqi sobre global (1..4) -> bl 0x22b20/0x55f80/0x22a00; luego handlerS1 @0x22f5e + wrapS1 @0x22f62 + play2 0x58b64 @0x22f66 |

Los 3 handlers que llaman a los setters (0x23130/0x2318c/0x23204) tienen
la misma forma: escalan r6 = idiv(arg * tabla) @0x6e9b8, gatean con
getS1 (@0x23148), llaman a SU setter y a 0x6c090, y despachan a
0x5092c/0x5053c, 0x50c84/0x50854, 0x5092c(2)... (bloque 0x50xxx, sin
identificar). Semántica de campo exacta: HIPÓTESIS (no portado).

### 4.3 Subsistema MENSAJES — struct @0x11c8b4 (slot GOT 0x79d30, tipo 23)

| Función | ELF | Notas |
|---|---|---|
| init | 0x60e90 (20 B) | memset(ptr_0x11c8b4, 0, 0x2c) via blx 0x1ad10 (.plt) @0x60e9c; caller ÚNICO 0x22742 (init global, entre 0x6b838 y 0x4eddc) |
| ctorA | 0x61670 (252 B) | 79 callers; rect por 0x6ccaa; defaults 0xa en +0x10..+0x1c (@0x61694-9c); jumptable uqi @0x6e990 (12 casos, cmp 0xb @0x616bc) -> duraciones en +0x0: 0, 0x1e, 0x3c, 0x5a, 0x78, 0x96, 0xb4, 0xd2, 0xf0, 0x87<<1=0x10e, 0x96<<1=0x12c, 0xa5<<1=0x14a; color +0x24 = 0xcc/0x7d; luego bl render 0x60ea8 @0x61766 |
| ctorB | 0x617a4 (104 B) | 14 callers; +0x24 = -1 (movs 0xff); caso r3==0xc: dur 0x32 (@0x617e8); bl render @0x61802 |
| ctorC | 0x61814 (134 B) | SIN callers (muerto); caso 0xd: dur 0x1e, +0xc=0x23, +0x18/+0x1c=0x14; render @0x61874 + dibujo extra (0x69228/0x69370) |
| ctorD | 0x618ac (168 B) | 1 caller 0x4ae48; caso 0xe: dur 0x14, w 0x30, +0x10=7, +0x14=0x18, color 0xcc; posición por idiv (r5*0x1e/0x64+0x2a ó r5*0x46/0x64-0x2a) @0x6190c-28; bl 0x6131c @0x61950 |
| ctorE | 0x61964 | 82 callers; jumptable uqi sobre r5-0xf en 0..5 (@0x619aa); caso 0: dur 0x3c, +0xc=0x20, +0x10=0, +0x18=7 |
| render | 0x60ea8 (grande) | consume los campos: rect +0x8/+0xc/+0x10/+0x14, flag byte +0x20, color +0x24, ptr +0x28 (llamado por ctorA/B/C; 3 sites) |

Campos observados de la struct de 0x2c bytes: int +0x0 (duración en
frames), int +0x4, int +0x8 (w), int +0xc (h), 4x int +0x10..+0x1c
(margen/0xa), u8 +0x20 (flag), int +0x24 (color 0xcc/0xff/-1), ptr +0x28.
Semántica completa (HIPÓTESIS: toasts/notificaciones de juego): sin
port — unit futura si se necesita.
