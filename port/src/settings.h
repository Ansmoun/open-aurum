/* settings.h: opciones del port (estado 10 del motor = SETTINGS del menu
 * principal, drawMainMenuOption @0x3d8bc).
 *
 * Parte 1:1 con el original (vibration/minimap/music/sfx, booleans
 * persistidos por saveOption @0x59914 / loadOption @0x5f0d4; el original
 * serializa con writeDataInt/Byte/Boolean a un buffer de 100 bytes y lo
 * escribe con FILE_SaveNSData via JNI a storage privado de Android).
 * Parte moderna del port (fullscreen/vsync/resolucion/filtro/volumenes/
 * teclas/debug), autorizada por el usuario para esta pantalla: el binario
 * no tiene equivalentes (es una app Android fija 480x320).
 *
 * Persistencia del port: fichero propio (RAYAPP_OPTIONS env, o
 * $HOME/.openaurum_options.bin) con magic "AUOPT" + campos int32 LE en
 * orden fijo. En Android lo sustituira el storage JNI del original. */
#ifndef SETTINGS_H
#define SETTINGS_H

/* Acciones remapeables (el motor usa codigos -1/-2/-5/-0x10 para
 * up/down/confirm/back en mainMenuKey @0x3a324 y OptionDataKey). */
enum {
    SA_UP = 0,
    SA_DOWN,
    SA_LEFT,
    SA_RIGHT,
    SA_CONFIRM,
    SA_CANCEL,
    SA_ATTACK,
    SA_MAP,
    SA_DIALOG,
    SA_COUNT
};

/* Version del LAYOUT del struct persistido: si un fichero guardado tiene
 * otra version, se descarta y se usan defaults (evita que campos reordenados
 * dejen keys[]/lang desalineados, como paso con el fichero del usuario:
 * Enter muerto, SPACE = back, UP muerto). */
#define SETTINGS_VERSION 2

typedef struct Settings {
    int version;        /* SETTINGS_VERSION; primero para validarlo antes */
    int vibration;      /* original: vib(500) al togglear (solo Android) */
    int minimap;        /* original: gate del minimapa HUD */
    int music;          /* original: off -> BGM_StopMusic; on -> play(track) */
    int sfx;            /* original: off silencia efectos; on -> play(0x1b) */
    int fullscreen;     /* port */
    int vsync;          /* port */
    int win_scale;      /* port: ventana VIEW*(1..4); default 2 (960x640) */
    int filter;         /* port: 0 = point (1:1 con GLSurface), 1 = bilinear */
    int bgm_vol;        /* port: 0..10 */
    int sfx_vol;        /* port: 0..10 */
    int debug_overlay;  /* port: telemetria (F1) visible */
    int lang;           /* 0=EN 1=ES 2=JP 3=KO: MISMO codigo que
                         * loadDialogBuffer @0x5a77c (dialog.c). EN/JA/KO son
                         * los 3 locales del arsc; ES = traduccion del port
                         * (SDIADATA + strtable_es_data.h). Default 1 (ES). */
    int keys[SA_COUNT]; /* raylib KeyboardKey por accion */
} Settings;

const Settings *settings_get(void);
Settings *settings_mut(void);

void settings_load(void);
void settings_save(void);

/* Capa de input (mapeo de teclas): consulta la tabla del usuario. */
int sa_pressed(int act, int frame);   /* edge */
int sa_down(int act, int frame);      /* level */
const char *sa_key_name(int key);     /* nombre corto para la UI */

#endif
