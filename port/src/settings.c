#include "settings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Defaults = teclas raylib (KeyboardKey; valores estables del enum:
 * ESC=256 ENTER=257 RIGHT=262 LEFT=263 DOWN=264 UP=265 SPACE=32 M=77 E=69). */
enum { RL_KEY_ESC = 256, RL_KEY_ENTER = 257, RL_KEY_RIGHT = 262,
       RL_KEY_LEFT = 263, RL_KEY_DOWN = 264, RL_KEY_UP = 265 };

#define SETTINGS_DEFAULTS { SETTINGS_VERSION, \
    1, 1, 1, 1,       /* vibration, minimap, music, sfx (original) */ \
    0, 0, 2, 0,       /* fullscreen, vsync, win_scale, filter */ \
    10, 10,           /* bgm_vol, sfx_vol */ \
    0,                /* debug_overlay */ \
    1,                /* lang: ES (traduccion del port, peticion del usuario) */ \
    { RL_KEY_UP, RL_KEY_DOWN, RL_KEY_LEFT, RL_KEY_RIGHT, \
      RL_KEY_ENTER, RL_KEY_ESC, 32 /* SPACE */, 77 /* M */, 69 /* E */ } }

static const Settings S_DEFAULTS = SETTINGS_DEFAULTS;
static Settings s_settings = SETTINGS_DEFAULTS;

/* tecla por defecto de cada accion (para resetear slots corruptos). */
static int s_key_default(int act)
{
    static const int d[SA_COUNT] = {
        RL_KEY_UP, RL_KEY_DOWN, RL_KEY_LEFT, RL_KEY_RIGHT,
        RL_KEY_ENTER, RL_KEY_ESC, 32, 77, 69
    };
    return (act >= 0 && act < SA_COUNT) ? d[act] : 0;
}

static Settings s_defaults(void)
{
    return S_DEFAULTS;
}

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
    /* lectura tolerante: ficheros de versiones previas del port tienen menos
     * campos (lang se anadio al final); los que falten quedan a default en
     * vez de descartar el fichero entero. */
    if (fread(fields, sizeof(int), n, f) > 0)
        s_settings = st;
    fclose(f);
    /* layout distinto (fichero de un port anterior): los campos no significan
     * lo mismo -> defaults, no mezclar. */
    if (s_settings.version != SETTINGS_VERSION) {
        s_settings = s_defaults();
        return;
    }
    if (s_settings.lang < 0 || s_settings.lang > 3)
        s_settings.lang = 1;
    if (s_settings.win_scale < 1 || s_settings.win_scale > 4)
        s_settings.win_scale = 2;
    if (s_settings.filter != 0 && s_settings.filter != 1)
        s_settings.filter = 0;
    if (s_settings.bgm_vol < 0 || s_settings.bgm_vol > 10)
        s_settings.bgm_vol = 10;
    if (s_settings.sfx_vol < 0 || s_settings.sfx_vol > 10)
        s_settings.sfx_vol = 10;
    for (int i = 0; i < SA_COUNT; i++) {
        int k = s_settings.keys[i];
        int ok = (k >= 32 && k <= 126) || (k >= 256 && k <= 348);
        if (!ok)                    /* tecla corrupta/desalineada -> default */
            s_settings.keys[i] = s_key_default(i);
    }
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
