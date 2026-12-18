#include "audio.h"

#include "raylib.h"
#include "settings.h"

#include <stdio.h>
#include <stdlib.h>

#define N_BGM 12        /* sound/0..11.mp3: pistas largas */
#define N_SFX 32        /* sound/12..31.mp3: efectos (pool del motor) */

struct Audio {
    char root[512];
    Music bgm[N_BGM];
    int bgm_loaded[N_BGM];
    int bgm_current;
    int bgm_last;      /* ultima pista pedida (re-arranque desde opciones) */
    Sound sfx[N_SFX];
    int sfx_loaded[N_SFX];
    int paused;
};

static float vol01(int v)
{
    if (v < 0) v = 0;
    if (v > 10) v = 10;
    return (float)v / 10.0f;
}

Audio *audio_init(const char *res_root)
{
    InitAudioDevice();
    if (!IsAudioDeviceReady())
        return NULL;
    Audio *a = calloc(1, sizeof *a);
    snprintf(a->root, sizeof a->root, "%s", res_root);
    a->bgm_current = -1;
    a->bgm_last = -1;
    audio_apply_volumes(a);
    return a;
}

void audio_free(Audio *a)
{
    if (!a)
        return;
    for (int i = 0; i < N_BGM; i++)
        if (a->bgm_loaded[i]) {
            StopMusicStream(a->bgm[i]);
            UnloadMusicStream(a->bgm[i]);
        }
    for (int i = 0; i < N_SFX; i++)
        if (a->sfx_loaded[i])
            UnloadSound(a->sfx[i]);
    free(a);
    CloseAudioDevice();
}

void audio_stop_bgm(Audio *a)
{
    if (!a)
        return;
    if (a->bgm_current >= 0 && a->bgm_loaded[a->bgm_current])
        StopMusicStream(a->bgm[a->bgm_current]);
    a->bgm_current = -1;
}

int audio_get_last_bgm(Audio *a)
{
    return a ? a->bgm_last : -1;
}

void audio_apply_volumes(Audio *a)
{
    if (!a)
        return;
    const Settings *s = settings_get();
    if (a->bgm_current >= 0 && a->bgm_loaded[a->bgm_current])
        SetMusicVolume(a->bgm[a->bgm_current], vol01(s->bgm_vol));
    for (int i = 0; i < N_SFX; i++)
        if (a->sfx_loaded[i])
            SetSoundVolume(a->sfx[i], vol01(s->sfx_vol));
}

void audio_play_bgm(Audio *a, int id)
{
    if (!a || id < 0 || id >= N_BGM || a->paused)
        return;
    if (!settings_get()->music)   /* opciones: musica off (BGM_StopMusic) */
        return;
    if (a->bgm_current == id)
        return;
    if (a->bgm_current >= 0 && a->bgm_loaded[a->bgm_current])
        StopMusicStream(a->bgm[a->bgm_current]);
    if (!a->bgm_loaded[id]) {
        char path[600];
        snprintf(path, sizeof path, "%s/sound/%d.mp3", a->root, id);
        a->bgm[id] = LoadMusicStream(path);
        if (a->bgm[id].frameCount == 0) {
            fprintf(stderr, "audio: BGM %d no cargo\n", id);
            return;
        }
        a->bgm_loaded[id] = 1;
    }
    SetMusicVolume(a->bgm[id], vol01(settings_get()->bgm_vol));
    PlayMusicStream(a->bgm[id]);
    a->bgm_current = id;
    a->bgm_last = id;
}

int audio_get_bgm(Audio *a)
{
    /* BGM_GetSoundNumber @0x6c169 ELF (Ghidra 0x7c169): lee
     * m_nBGMSoundNumber @0x1ea138 via GOT; numero de pista activo o -1.
     * SFX: loop de 32 en 0x6c144..0x6c162 (cmp #0x20 @0x6c162) llama
     * JNI_loadEffectSound 0x1c5bd; BGM_LoadResource 0x6c135 ->
     * JNI_LoadBGMResource 0x1c399. */
    return a ? a->bgm_current : -1;
}

void audio_play_sfx(Audio *a, int id)
{
    if (!a || id < 12 || id >= N_SFX)
        return;
    if (!settings_get()->sfx)   /* opciones: efectos off */
        return;
    if (!a->sfx_loaded[id]) {
        char path[600];
        snprintf(path, sizeof path, "%s/sound/%d.mp3", a->root, id);
        a->sfx[id] = LoadSound(path);
        if (a->sfx[id].frameCount == 0)
            return;
        a->sfx_loaded[id] = 1;
        SetSoundVolume(a->sfx[id], vol01(settings_get()->sfx_vol));
    }
    PlaySound(a->sfx[id]);
}

void audio_set_paused(Audio *a, int paused)
{
    if (!a)
        return;
    if (paused == a->paused)
        return;
    a->paused = paused;
    if (a->bgm_current >= 0 && a->bgm_loaded[a->bgm_current]) {
        if (paused)
            PauseMusicStream(a->bgm[a->bgm_current]);
        else
            ResumeMusicStream(a->bgm[a->bgm_current]);
    }
}

void audio_update(Audio *a)
{
    if (!a || a->paused)
        return;
    if (a->bgm_current >= 0 && a->bgm_loaded[a->bgm_current])
        UpdateMusicStream(a->bgm[a->bgm_current]);
}

/* ===== u-D10: BGM_PlayMusic @0x6c0fe + BGM_PauseMusic @0x6c106 (§108) ===== */

void audio_bgm_play_music_1to1(void *jni_start_bgm_sound(void *ud), void *ud)
{
    jni_start_bgm_sound(ud);   /* 0x6c100 bl JNI_StartBGMSound @0x1c470 */
}

void audio_bgm_pause_music_1to1(void)
{
    /* 0x6c106 bx lr: no-op puro. */
}
