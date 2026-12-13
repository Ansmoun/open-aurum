# Fase 0 — Matriz AUDIO/VIBRACION (verificacion pdc <-> ASM)

Fase 0 (metodologia del admin 2026-12-12), subsistema **AUDIO/VIBRACION**
(SUBSISTEMAS.md detalle: 25 funciones, 11 PORTADAS / 14 FALTANTE), carril
B2 (BRAVO). Mismo metodo y convencion que `docs/fase0_menu_ingame.md`.

- Fecha: 2026-12-13 · Autor: BRAVO · Rama `agent/bravo`
- Verificacion: `python3 tools/fase0_verify.py <14 nombres>` (14/14 OK),
  contraste 1:1 con `extracted/pdc/*.c`.

## 1. Resumen (14/14 FALTANTE verificadas)

| Funcion | ELF | Bytes | Insns | pdc (lineas) | Clase |
|---|---|---:|---:|---:|---|
| BGM_GetVolume | 0x6c10c | 0x4 | 2 | 8 | stub |
| BGM_ReleaseResource | 0x6c0f6 | 0x8 | 3 | 9 | JNI hook |
| BGM_ResumeMusic | 0x6c108 | 0x2 | 1 | 8 | stub |
| BGM_SetSoundSpeed | 0x6c110 | 0x4 | 2 | 8 | stub |
| BGM_SetVolume | 0x6c10a | 0x2 | 1 | 8 | stub |
| getAudioChanelType | 0x6c0da | 0xc | 6 | 8 | pura |
| getVibLevel | 0x58c7c | 0x4 | 2 | 8 | pura |
| initSound | 0x5888c | 0xbc | 68 | 53 | logica |
| runVib | 0x60cbc | 0x48 | 34 | 20 | logica/JNI |
| soundSetting | 0x58948 | 0x80 | 47 | 39 | logica |
| startSound | 0x58a94 | 0x3c | 24 | 22 | logica/JNI |
| stopVib | 0x60ca0 | 0x1c | 14 | 10 | logica |
| volumeDown | 0x589c8 | 0x2c | 21 | 18 | logica |
| volumeUp | 0x589f4 | 0x2c | 21 | 20 | logica |

Subsistema de bajo riesgo: 5 stubs/JNI de 1-3 insns, audio real via JNI
(AV_Init, SND_PlaySound, JNI_*). Las 11 PORTADAS del subsistema
(play/play2/runSound/stop/vib/BGM_LoadResource/BGM_PlayMusic/
BGM_PauseMusic/BGM_StopMusic/BGM_SetSoundNumber/BGM_GetSoundNumber) ya
viven en `port/src/audio.c`.

## 2. ASM + logica por funcion

### Stubs BGM (el binario los deja vacios)

#### BGM_ResumeMusic @ELF 0x6c108 (0x2 B, 1 insn) / BGM_SetVolume @0x6c10a (0x2 B)
- `bx lr` puro: NO-OP. El resume/volumen de musica no hace nada en el
  binario (el volumen real se aplica en el mixer JNI al cargar).

#### BGM_GetVolume @ELF 0x6c10c (0x4 B, 2 insns)
- `movs r0, #0; bx lr`: retorna 0 constante.

#### BGM_SetSoundSpeed @ELF 0x6c110 (0x4 B, 2 insns)
- `bx lr` (param ignorado): NO-OP.

#### BGM_ReleaseResource @ELF 0x6c0f6 (0x8 B, 3 insns)
- bl: JNI_ReleaseBGMResource · tail-call `b` al hook JNI. Unica de la
  familia BGM con efecto real, y es 100% JNI.

### Clasificacion de canal

#### getAudioChanelType @ELF 0x6c0da (0xc B, 6 insns)
- Logica (pdc 0x7c0da): retorna `param_1 > 0xc` (bool). Convencion de
  canales: id <= 12 -> canal 0 (BGM/musica), id >= 13 -> canal 1 (SND/
  efecto). Consistente con startSound.
- Puras: golden directo.

#### startSound @ELF 0x58a94 (0x3c B, 24 insns)
- bl: getAudioChanelType, JNI_IsPlayingBGMSound, BGM_ReleaseResource,
  BGM_LoadResource, BGM_PlayMusic, SND_PlaySound
- Logica (pdc 0x68a94): `type = getAudioChanelType(id)`; si `type == 0`
  (id <= 12, BGM): solo si `JNI_IsPlayingBGMSound() == 0` ->
  `BGM_ReleaseResource(); BGM_LoadResource(id); BGM_PlayMusic(loop != 0)`
  (no interrumpe musica ya sonando); si no (id > 12):
  `SND_PlaySound(id, loop != 0)` (efecto, disparo directo).

### Volumen

#### initSound @ELF 0x5888c (0xbc B, 68 insns)
- bl: AV_Init
- Logica (pdc 0x6888c): reset de globals de audio: contadores 0, flag
  ready 1, flag loaded 0, canal BGM = -1, canal SND = -1, flags 0;
  volumen maestro = 100; volumen guardado: si `< 0x65` -> 5, si no
  -> 100 con flag 1 (QUIRK: el binario descarta el valor guardado
  debajo de 101 y fija 5/100; documentar, binario manda);
  `step = vol/2 + 1`; calculo de volumen efectivo:
  `calc = 100 / vol * step` con clamp `< = 100` (division entera
  `__divsi3`); cierra con `AV_Init()`.

#### soundSetting @ELF 0x58948 (0x80 B, 47 insns)
- bl: ninguno (todo via globals; el ASM usa pool, sin llamadas)
- Logica (pdc 0x68948): recalcular volumen efectivo: si contador de
  canal `< 1` -> flag 0, canal -1, calc 0; si no -> flag 1 y
  `calc = 100 / (flag ? volA : volB) * contador` con clamp 100. Es la
  version incremental de la cola de initSound (mismas fórmula y clamp).

#### volumeDown @ELF 0x589c8 (0x2c B, 21 insns)
- bl: soundSetting
- Logica (pdc 0x689c8): `vol--`; si `< 0` -> `vol = vol_max` (global de
  config); `soundSetting()`.

#### volumeUp @ELF 0x589f4 (0x2c B, 21 insns)
- bl: soundSetting
- Logica (pdc 0x689f4): `vol++`; si `> vol_max` -> `vol = 0` (wrap
  circular); `soundSetting()`. Gemelo de volumeDown con wrap a 0 en
  lugar de salto al maximo.

### Vibracion

#### getVibLevel @ELF 0x58c7c (0x4 B, 2 insns)
- `movs r0, #0x64; bx lr`: retorna 100 constante. Pura (golden).

#### stopVib @ELF 0x60ca0 (0x1c B, 14 insns)
- bl: ninguno (2 globals via pool, leaf)
- Logica (pdc 0x70ca0): `*g_vib_flag = 0; *g_vib_int = 0`. Sin llamada
  JNI (el corte real lo hace runVib al detectar flag 0).

#### runVib @ELF 0x60cbc (0x48 B, 34 insns)
- bl: stopVib, JNI_StartVibrator
- Logica (pdc 0x70cbc): si `*g_vib_flag != 0 && *g_vib_level > 0`:
  `*g_vib_int == 0 ? stopVib() : JNI_StartVibrator()`;
  `*g_vib_flag = 0` (consumo unico: un tick = una vibracion).
  Patrón productor/consumidor: `vib()` (PORTADA) escribe flag, runVib
  consume en el loop.

## 3. Quirks y decisiones para el port

1. BGM_SetVolume/GetVolume/ResumeMusic/SetSoundSpeed = stubs del
   binario: el port NO debe "mejorarlos" (1:1), el volumen real viaja
   en el calculo de initSound/soundSetting al mixer.
2. Canal: id <= 12 -> BGM, id >= 13 -> SND; BGM no reinicia si
   JNI_IsPlayingBGMSound.
3. initSound QUIRK: volumen guardado < 0x65 -> 5; >= 0x65 -> 100 y
   flag 1. Formula `100 / vol * step` clamp 100 compartida con
   soundSetting — extraer a helper en port si se replica.
4. volumeDown/volumeUp: wrap circular (down -> max, up -> 0).
5. Vibracion: 3 globals (flag, level, int) + JNI_StartVibrator; en port
   desktop -> hook / no-op (sin hardware), mantener estado 1:1.
6. Audio real = JNI (AV_Init, SND_PlaySound, JNI_*): mismo criterio que
   callSystemPopup/requestPurchase — hooks documentados, logica de
   decision (canal, flags, volumen) SI se porta.
