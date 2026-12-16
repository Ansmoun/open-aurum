/* raydlg.c — port del cajon de dialogos de rayapp (ver raydlg.h). */
#include "raydlg.h"
#include "grp.h"

void raydlg_draw_game_ui_dialogue_box(RayDlgBoxEnv *e, int x, int y,
                                      int w, int h, int a5, int a6,
                                      int a7)
{
    int off, mode;
    int *st = e->st_box;

    grp_set_align(&x, &y, w, h, a5);        /* bl 0x6ccaa @0x618c8 */
    ((unsigned char *)st)[0x20] = 0;        /* strb @0x618d2 */
    st[9] = 0xff;                           /* +0x24 @0x618d6 */
    if (a6 == 0xe) {                        /* cmp #0xe @0x618da */
        st[2] = 0x14;                       /* +8   @0x618e0 */
        st[3] = 0x30;                       /* +0xc @0x618e4 */
        st[0] = 0;                          /* +0   @0x618e6 */
        st[1] = 0;                          /* +4   @0x618ea */
        st[4] = 7;                          /* +0x10 @0x618ee */
        st[5] = 0x18;                       /* +0x14 @0x618f2 */
        st[6] = 6;                          /* +0x18 @0x618f6 */
        st[10] = 0x2d2e59;                  /* +0x28 @0x618f8 (fn ptr) */
        st[7] = 0x10;                       /* +0x1c @0x618fe */
        st[9] = 0xcc;                       /* +0x24 @0x61900 */
    }
    if (a7 == 1) {                          /* @0x61902-0c */
        off = (0x1e * w) / 0x64 + 0x2a;     /* __divsi3 @0x61912 */
        mode = 0x17;
    } else if (a7 == 2) {                   /* @0x61906-1c */
        off = (0x46 * w) / 0x64 - 0x2a;     /* __divsi3 @0x61922 */
        mode = 0x17;
    } else {
        mode = 0;                           /* @0x6192e */
        off = 0;
    }
    if (e->draw_inner) {
        e->inner_args[0] = x;               /* r0 @0x61934 */
        e->inner_args[1] = y;               /* r1 @0x6194c */
        e->inner_args[2] = w;               /* r2 @0x6194a */
        e->inner_args[3] = h;               /* r3 @0x6194e */
        e->inner_args[4] = e->st_aux[2];    /* [sp] @0x6193c */
        e->inner_args[5] = 0;               /* st_box via ptr */
        e->inner_args[6] = x + off - (mode >> 1); /* [sp+8] @0x61946 */
        e->inner_args[7] = mode;            /* [sp+0xc] @0x6193e */
        e->inner_n = 8;
        e->draw_inner(e->inner_args[0], e->inner_args[1],
                      e->inner_args[2], e->inner_args[3],
                      e->inner_args[4], st, e->inner_args[6],
                      e->inner_args[7]);    /* bl 0x6131c @0x61950 */
    } else {
        e->inner_n = 0;
    }
}

/* ---- u-BM5.69: loadCutSceneImage @0x470c0 ----------------------------- */

static const char *const cs_paths_a[6] = {
    "res/img/effect/effect_244.png",    /* @0x76d5f */
    "res/img/effect/effect_278.png",    /* @0x76d7d */
    "res/img/effect/effect_279.png",    /* @0x76d9b */
    "res/img/effect/effect_33.png",     /* @0x76db9 */
    "res/img/effect/effect_208.png",    /* @0x76dd6 */
    "res/img/effect/effect_209.png"     /* @0x76df4 */
};

static const char *const cs_paths_b[5] = {
    "res/img/effect/effect_191.png",    /* @0x76e12 */
    "res/img/effect/effect_290.png",    /* @0x76e30 */
    "res/img/effect/effect_291.png",    /* @0x76e4e */
    "res/img/effect/effect_292.png",    /* @0x76e6c */
    "res/img/effect/effect_294.png"     /* @0x76e8a */
};

static void csl_log(RayDlgCutsceneEnv *env, char c)
{
    if (env->log_n < (int)sizeof(env->log))
        env->log[env->log_n++] = (unsigned char)c;
}

void raydlg_load_cutscene_image(RayDlgCutsceneEnv *env)
{
    int mode = (short)*env->mode;       /* ldrsh @0x470cc */
    unsigned int *imgs = env->imgs;
    int i;

    if (mode != 0 && mode != 1)         /* @0x470ce-d4 */
        return;
    if (mode == 0) {
        for (i = 0; i < 6; i++) {       /* slots +0x00..+0x14 */
            if (imgs[i] != 0)           /* cmp @0x470de etc. */
                continue;
            if (env->create_image) {
                env->create_image(&imgs[i], cs_paths_a[i]);
                csl_log(env, (char)('0' + i));
            }
        }
    } else {
        for (i = 0; i < 4; i++) {       /* slots +0x00..+0x0c */
            if (imgs[i] != 0)
                continue;
            if (env->create_image) {
                env->create_image(&imgs[i], cs_paths_b[i]);
                csl_log(env, (char)('0' + i));
            }
        }
        if (imgs[4] != 0)               /* chequeo +0x10 @0x4718a */
            return;
        if (env->create_image) {
            env->create_image(&imgs[3], cs_paths_b[4]); /* quirk +0xc */
            csl_log(env, '4');
        }
    }
}
