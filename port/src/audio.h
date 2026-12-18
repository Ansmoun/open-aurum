/* audio.h — sonido: BGM (sound/{0..11}.mp3, loop) + SFX (12..31, play()).
 *
 * Motor original: BGM_LoadResource @0x7beca (JNI MediaPlayer), BGM_SetSound-
 * Number @0x7c114 + BGM_PlayMusic; SFX encolados por play(id, flag) @0x68a20
 * (pool con id pendiente y contador max 10, consumidos por runSound en el
 * tick). El front-end raylib usa LoadMusicStream/LoadSound sobre los mismos
 * mp3 de sound/.
 *
 * BGM por area: play2 @0x68b64 (via paintGame2 @0x32ec4) cuenta ticks
 * desde setGameStatusGamePlaying caso 1 @0x5a8c4 y, tras 0x14 ticks con
 * status 2 y sin dialogo, si BGM_GetSoundNumber @0x7c168 < 0 llama a
 * play(MAP_DATA[mapa * 0x24 + 0x12], 1).
 */
#ifndef AUDIO_H
#define AUDIO_H

typedef struct Audio Audio;

/* InitAudioDevice + precarga perezosa (un stream a la vez para BGM). */
Audio *audio_init(const char *res_root);
void audio_free(Audio *a);

/* BGM_SetSoundNumber + BGM_PlayMusic (id 0..11); cambia solo si difiere. */
void audio_play_bgm(Audio *a, int id);

/* BGM_GetSoundNumber @0x7c168: id del BGM activo o -1. */
int audio_get_bgm(Audio *a);

/* BGM_StopMusic (opciones: toggle musica off @OptionDataKey case 2). */
void audio_stop_bgm(Audio *a);

/* Ultima pista pedida con exito (para re-arrancar la musica desde las
 * opciones; el original repite play(track,1) con el track del mapa). */
int audio_get_last_bgm(Audio *a);

/* Volumenes del port (settings: 0..10 -> gain 0..1). */
void audio_apply_volumes(Audio *a);

/* play(id, flag) @0x68a20: SFX 12..31 (play(0x1b)=27 UI select,
 * play(0x1c)=28 confirm); ids < 12 se ignoran (son BGM). */
void audio_play_sfx(Audio *a, int id);

/* Pausa/reanudar por estado (BGM_PauseMusic/ResumeMusic). */
void audio_set_paused(Audio *a, int paused);

/* UpdateMusicStream del BGM activo: llamar 1 vez por frame (raylib
 * alimenta el stream en streaming). */
void audio_update(Audio *a);

/* ===== u-D10: replicas 1:1 de las filas AUDIO sin golden (§108) =====
 * BGM_PlayMusic @0x6c0fe: wrapper de JNI_StartBGMSound @0x1c470 (JNI:
 * env vtable +0x10 y string; no observable en host — aqui el hook).
 * BGM_PauseMusic @0x6c106: bx lr — no-op puro (el asm no toca nada).
 */
void audio_bgm_play_music_1to1(void *jni_start_bgm_sound(void *ud),
                               void *ud);
void audio_bgm_pause_music_1to1(void);

#endif
