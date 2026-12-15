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

## 2. PENDIENTES

1. Escritores de 0x11c5c0/0x11c5c8 (startVib real — la fila startVib
   0x58a94 de SUBSISTEMAS sigue FALTANTE y es candidata a contenerlos).
2. Lector/consumidor del nivel 0x106749 (¿setting de volumen de
   vibración? soundSetting 0x58948 FALTANTE es candidato).
3. JNI_StopVibrator: no localizado; verificar si JNI_StartVibrator
   0x1c968 con duración 0 hace de paro (contract_jni.md).
