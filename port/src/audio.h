/* audio.h — sonido: BGM (sound/{0..11}.mp3, loop) + SFX (12..31, play()).
 *
 * Motor original: BGM_LoadResource @0x7beca (JNI MediaPlayer), BGM_SetSound-
 * Number @0x7c114 + BGM_PlayMusic; SFX encolados por play(id, flag) @0x68a20
 * (pool con id pendiente y contador max 10, consumidos por runSound en el
 * tick). El front-end raylib usa LoadMusicStream/LoadSound sobre los mismos
 * mp3 de sound/.
 *
 * MAPEO PROVISIONAL BGM por mapa: el productor real (que llama
 * BGM_SetSoundNumber segun el mapa) vive en la jumptable NO recuperada de
 * updateGamePlaying @0x65718 / updateGame2; no hay evidencia en el pdc. El
 * port usa bgm_for_map(): track 0 para el grupo 1000 exterior (mapData_0),
 * heuristica documentada hasta recuperar la jumptable.
 */
#ifndef AUDIO_H
#define AUDIO_H

typedef struct Audio Audio;

/* InitAudioDevice + precarga perezosa (un stream a la vez para BGM). */
Audio *audio_init(const char *res_root);
void audio_free(Audio *a);

/* BGM_SetSoundNumber + BGM_PlayMusic (id 0..11); cambia solo si difiere. */
void audio_play_bgm(Audio *a, int id);

/* play(id, flag) @0x68a20: SFX 12..31 (play(0x1b)=27 UI select,
 * play(0x1c)=28 confirm); ids < 12 se ignoran (son BGM). */
void audio_play_sfx(Audio *a, int id);

/* Pausa/reanudar por estado (BGM_PauseMusic/ResumeMusic). */
void audio_set_paused(Audio *a, int paused);

/* UpdateMusicStream del BGM activo: llamar 1 vez por frame (raylib
 * alimenta el stream en streaming). */
void audio_update(Audio *a);

#endif
