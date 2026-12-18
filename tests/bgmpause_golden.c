/* Golden de BGM_PlayMusic @0x6c0fe + BGM_PauseMusic @0x6c106 (u-D10;
 * docs/c05_fase2_retrazado.md §108).
 *
 * CLI: bgmpause <caso>
 * Casos: play, pause.
 * Espejo independiente: tests/bgmpause_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "audio.h"

static void hk_jni_start(void *ud)
{
    (void)ud;
    puts("JNI_START_BGM_SOUND");
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "play";

    if (!strcmp(cs, "play"))
        audio_bgm_play_music_1to1(hk_jni_start, NULL);
    else if (!strcmp(cs, "pause"))
        audio_bgm_pause_music_1to1();
    else {
        fprintf(stderr, "caso desconocido: %s\n", cs);
        return 2;
    }
    puts("DONE");
    return 0;
}
