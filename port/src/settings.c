#include "settings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Defaults = teclas raylib (KeyboardKey; valores estables del enum:
 * ESC=256 ENTER=257 RIGHT=262 LEFT=263 DOWN=264 UP=265 SPACE=32 M=77 E=69). */
enum { RL_KEY_ESC = 256, RL_KEY_ENTER = 257, RL_KEY_RIGHT = 262,
       RL_KEY_LEFT = 263, RL_KEY_DOWN = 264, RL_KEY_UP = 265 };

static Settings s_settings = {
    1, 1, 1, 1,       /* vibration, minimap, music, sfx (original) */
    0, 0, 2, 0,       /* fullscreen, vsync, win_scale, filter */
    10, 10,           /* bgm_vol, sfx_vol */
    0,                /* debug_overlay */
    { RL_KEY_UP, RL_KEY_DOWN, RL_KEY_LEFT, RL_KEY_RIGHT,
      RL_KEY_ENTER, RL_KEY_ESC, 32 /* SPACE */, 77 /* M */, 69 /* E */ }
};

const Settings *settings_get(void) { return &s_settings; }
Settings *settings_mut(void) { return &s_settings; }

static const char *options_path(void)
{
    const char *env = getenv("RAYAPP_OPTIONS");
    if (env && *env)
        return env;
    const char *home = getenv("HOME");
    static char buf[512];
    if (home && *home) {
        snprintf(buf, sizeof buf, "%s/.openaurum_options.bin", home);
        return buf;
    }
    return "options.bin";
}

void settings_load(void)
{
    FILE *f = fopen(options_path(), "rb");
    if (!f)
        return;   /* defaults (loadOption @0x5f0d4: si no existe, saveOption) */
    char magic[5] = {0};
    if (fread(magic, 1, 5, f) != 5 || memcmp(magic, "AUOPT", 5) != 0) {
        fclose(f);
        return;
    }
    Settings st = s_settings;
    int *fields = (int *)&st;
    size_t n = sizeof(Settings) / sizeof(int);
    if (fread(fields, sizeof(int), n, f) == n)
        s_settings = st;
    fclose(f);
}

void settings_save(void)
{
    FILE *f = fopen(options_path(), "wb");
    if (!f)
        return;
    fwrite("AUOPT", 1, 5, f);
    fwrite(&s_settings, sizeof s_settings, 1, f);
    fclose(f);
}

/* sa_pressed/sa_down (capa de input con raylib) viven en rayapp.c: este
 * modulo tambien compila en el binario headless paperdoll (sin raylib). */
