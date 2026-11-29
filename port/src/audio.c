#include "audio.h"

#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>

#define N_BGM 12        /* sound/0..11.mp3: pistas largas */
#define N_SFX 32        /* sound/12..31.mp3: efectos (pool del motor) */

struct Audio {
    char root[512];
    Music bgm[N_BGM];
    int bgm_loaded[N_BGM];
    int bgm_current;
    Sound sfx[N_SFX];
    int sfx_loaded[N_SFX];
    int paused;
};

Audio *audio_init(const char *res_root)
{
    InitAudioDevice();
    if (!IsAudioDeviceReady())
        return NULL;
    Audio *a = calloc(1, sizeof *a);
    snprintf(a->root, sizeof a->root, "%s", res_root);
    a->bgm_current = -1;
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

void audio_play_bgm(Audio *a, int id)
{
    if (!a || id < 0 || id >= N_BGM || a->paused)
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
    PlayMusicStream(a->bgm[id]);
    a->bgm_current = id;
}

int audio_get_bgm(Audio *a)
{
    /* BGM_GetSoundNumber @0x7c168: numero de pista activo o -1. */
    return a ? a->bgm_current : -1;
}

void audio_play_sfx(Audio *a, int id)
{
    if (!a || id < 12 || id >= N_SFX)
        return;
    if (!a->sfx_loaded[id]) {
        char path[600];
        snprintf(path, sizeof path, "%s/sound/%d.mp3", a->root, id);
        a->sfx[id] = LoadSound(path);
        if (a->sfx[id].frameCount == 0)
            return;
        a->sfx_loaded[id] = 1;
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
