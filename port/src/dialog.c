/* dialog.c — replica de loadDialogBuffer @0x5a77c (parse) y de la seleccion
 * de ruta por idioma (sprintf @0x5a7b0-0x5a7c6).
 *
 * El motor lee con un cursor compartido (readDataByte/readDataShort/
 * readDataString @0x59a2c/0x59a50/0x59c60): u16 little-endian, payload crudo
 * + NUL. El buffer global del dialogo (malloc len+1 por entry) se libera con
 * clearDialogBuffer al recargar.
 */
#include "dialog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *read_file(const char *path, long *size)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = malloc(n ? (size_t)n : 1);
    if (!buf) { fclose(f); return NULL; }
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); fclose(f); return NULL; }
    fclose(f);
    *size = n;
    return buf;
}

Dialog *dialog_load(const char *path)
{
    long size;
    uint8_t *d = read_file(path, &size);
    if (!d) return NULL;

    long i = 0;
    int count = d[i]; i += 1;

    Dialog *dg = calloc(1, sizeof(Dialog));
    dg->count = count;
    dg->entries = calloc((size_t)(count ? count : 1), sizeof(DialogEntry));

    for (int e = 0; e < count; e++) {
        if (i + 4 > size) { dialog_free(dg); free(d); return NULL; }
        int speaker = d[i] | (d[i + 1] << 8); i += 2;
        int len = d[i] | (d[i + 1] << 8); i += 2;
        if (i + len > size) { dialog_free(dg); free(d); return NULL; }
        dg->entries[e].speaker = speaker;
        dg->entries[e].len = len;
        dg->entries[e].text = malloc((size_t)len + 1);
        memcpy(dg->entries[e].text, d + i, (size_t)len);
        dg->entries[e].text[len] = 0;
        i += len;
    }
    if (i != size) { dialog_free(dg); free(d); return NULL; }
    free(d);
    return dg;
}

void dialog_free(Dialog *d)
{
    if (!d) return;
    for (int e = 0; e < d->count; e++) free(d->entries[e].text);
    free(d->entries);
    free(d);
}

/* readDataString @0x59c60 (0x59c60..0x59c9c): copia count bytes del
 * buffer global del dialogo (buf + cursor *pos) a dst avanzando el
 * cursor, y escribe el NUL en dst[count]. Con count < 0 el bucle no
 * corre y el indice del NUL es 0 (count & ((int)~count >> 31) del asm,
 * cast con precedence sobre el shift aritmetico). Sin comprobacion de
 * bordes (1:1 del original; los callers pasan len del entry). */
void dialog_read_data_string(uint8_t *dst, int count,
                             const uint8_t *buf, int *pos)
{
    for (int i = 0; i < count; i++) {
        dst[i] = buf[*pos];
        *pos = *pos + 1;
    }
    dst[(count < 0) ? 0 : count] = 0;
}

void dialog_scene_path(char *buf, int bufsize, const char *assets_root,
                       int lang, int scene)
{
    /* sprintf @0x5a7b0: lang 0 -> EDIADATA (EN), lang 2 -> JDIADATA (JP),
     * resto -> diaData (KO). El port anade lang 1 -> SDIADATA (ES, UTF-8,
     * generado por tools/pack_sdiadata.py). */
    if (lang == 0)
        snprintf(buf, (size_t)bufsize, "%s/EDIADATA%d.dat", assets_root, scene);
    else if (lang == 1)
        snprintf(buf, (size_t)bufsize, "%s/SDIADATA%d.dat", assets_root, scene);
    else if (lang == 2)
        snprintf(buf, (size_t)bufsize, "%s/JDIADATA%d.dat", assets_root, scene);
    else
        snprintf(buf, (size_t)bufsize, "%s/diaData/diaData_%d.dat", assets_root, scene);
}

/* ------------------------------------------------------------------ */
/* Maquina de dialogo (status 2). Ver dialog.h para el mapa de         */
/* globalos y las direcciones de cada funcion original.                */

void dialog_env_init(DialogEnv *env)
{
    memset(env, 0, sizeof *env);
}

/* clearDialogVariable @0x5a008 (orden literal del desensamblado
 * 0x5a008..0x5a060). */
void dialog_clear_variable(DialogEnv *env)
{
    env->entry_idx = -1;        /* 0x110870 = -1 */
    env->line_idx = 0;          /* 0x11086C */
    env->count = 0;             /* 0x110868 */
    env->stride = 0;            /* 0x110864 */
    env->unk_110860 = 0;        /* 0x110860 */
    env->close_timer2 = 0;      /* 0x106978 */
    env->close_timer = 0;       /* 0x10695C */
    env->mode3 = 0;             /* 0x10EAE4 */
    env->mode2 = 0;             /* 0x10EAE8 */
    env->dlg_type = 0;          /* 0x106960 */
    env->emo_11c8e0 = 0;        /* 0x11C8E0 */
    env->emo_11c8dc = 0;        /* 0x11C8DC */
    env->emo_11c8e4 = 0;        /* 0x11C8E4 */
}

/* clearDialogBuffer @0x5a71c (0x5a71c..0x5a762). En el original libera
 * texts[i] (MC_knlFree @0x7bfc4) y pone speakers[i] = 0xffff por entry
 * (i < (s8)entries_total @0x1109BC); en el port los texts/speakers
 * pertenecen al Dialog cargado y se liberan con dialog_free en el close
 * del caller (comportamiento observable identico). */
void dialog_clear_buffer(DialogEnv *env)
{
    if (env->free_head_img)             /* freeDialogHeadImg @0x5a09c */
        env->free_head_img(env->ud);
    env->entries_total = 0;             /* *(s8*)0x1109BC = 0 */
    env->head_flag = 0xff;              /* *(u8*)0x7D110 = 0xff */
    env->unk_10670c = 0;                /* *(int*)0x10670C = 0 */
}

/* nextDialogSetting @0x5a6b8 (0x5a6b8..0x5a702): paginacion 1:1.
 * Devuelve 1 cuando se agotan las entries (el caller cierra el dialogo). */
int dialog_next_setting(DialogEnv *env)
{
    for (;;) {
        int v = env->line_idx + env->stride;
        if (v < env->count) {           /* 0x11086C + 0x110864 < 0x110868 */
            env->line_idx = v;
            return 0;
        }
        env->entry_idx += 1;            /* 0x110870 */
        if (env->entry_idx >= (int)(signed char)env->entries_total)
            return 1;
        if (!env->check_head_emoticon)  /* checkDialogHeadAndEmoticon */
            return 0;
        if (env->check_head_emoticon(env->ud, env->entry_idx) == 0)
            return 0;
    }
}

static void dlg_close(DialogEnv *env)
{
    /* putEvent(board @0x116508, 2, 6, 9, dialog_store @0x1109C0) +
     * setGameStatusGamePlaying((s8)saved_status @0x110F00). */
    if (env->on_close)
        env->on_close(env->ud, env->dialog_store);
    if (env->set_status)
        env->set_status(env->ud, (int)(signed char)env->saved_status);
}

/* dialogKeyPressed @0x5abac (0x5abac..0x5ac2e). */
void dialog_key_pressed(DialogEnv *env, int key)
{
    if (!env->visible)                          /* gate *(u8*)0x1066F8 */
        return;
    if (env->close_timer2 > 0)                  /* *(int*)0x106978 */
        return;
    if ((env->mode3 || env->mode2) && key != 0x23)
        return;
    if (key == 0x23) {
        if (env->clear_all_emoticon)            /* clearAllDialogEmoticon */
            env->clear_all_emoticon(env->ud);
    } else {
        if (key != -5 && key != 0x35 && key != 0x84)
            return;
        if (!dialog_next_setting(env))
            return;
    }
    dialog_clear_buffer(env);
    dlg_close(env);
}

/* Rama status 2 de updateGamePlaying @0x65cfc (0x65cfc..0x65d9c): los dos
 * temporizadores de autocierre corren EN SECUENCIA (el cierre no corta la
 * ejecucion de la rama, igual que el original). */
void dialog_status2_tick(DialogEnv *env)
{
    unsigned char t;

    if (env->dlg_type == 2)                     /* *(u8*)0x106960 */
        env->close_timer = 0x14;                /* *(u8*)0x10695C = 20 */
    t = env->close_timer;
    if (t > 0) {
        t = (unsigned char)(t - 1);
        env->close_timer = t;
        if (t == 0 && dialog_next_setting(env))
            dlg_close(env);
    }
    if (env->close_timer2 > 0) {                /* *(int*)0x106978 */
        env->close_timer2 -= 1;
        if (env->close_timer2 == 0 && dialog_next_setting(env))
            dlg_close(env);
    }
}
