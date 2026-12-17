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

/* ---- u-BM5.71: drawDialog @0x4ac54 ------------------------------------- */

void raydlg_draw_dialog(RayDlgDialogEnv *e)
{
    int idx, head, a, x, y, tw, th;
    int sv, hh, mode, handle;
    unsigned int v, remap;
    short *q = e->dialog_head_number;

    if (*e->dialogue_counter > 0)               /* @0x4ac62-66 */
        return;

    if (*e->dialog_black_flag != 0) {           /* rama A @0x4ac76-96 */
        if (e->set_color)
            e->set_color(0);                    /* bl 0x69228 @0x4ac92 */
        if (e->fill_box)
            e->fill_box(0, 0, *e->scrwidth, *e->scrheight, 0, 0);
                                                /* bl 0x69370 @0x4aca6 */
        if (e->set_color)
            e->set_color(0xffffffu);            /* bl @0x4acac (compartido) */
    } else if (*e->dialog_spot_flag != 0) {     /* rama B @0x4ac84-aa */
        if (e->set_color)
            e->set_color(0xffffffu);            /* bl 0x69228 @0x4acac */
    } else {
        goto branch_c;                          /* @0x4ac8e -> 0x4ad6c */
    }

    /* Bloque compartido A/B @0x4acb0-4ad66 */
    idx = *e->current_dialog_num;               /* ldr r3,[r4] @0x4acb2 */
    if (e->temp_dialog_line)
        *e->temp_dialog_line = e->dialog_block_dptr[idx];
                                                /* str @0x4acc2 */
    head = (short)e->dialog_head_number[idx];   /* ldrsh @0x4acc4 */
    if (head == 0x6a) {                         /* @0x4acc6-f0 monologo */
        if (e->draw_char_string && e->dialog_monologue_end)
            *e->dialog_monologue_end =
                e->draw_char_string(
                    e->dialog_block_dptr[idx],
                    *e->cx - (*e->dialog_width >> 1),
                    *e->cy - 0x32,
                    *e->dialog_width, 0x14);    /* bl 0x624c4 @0x4ace6 */
        goto tail_ab;
    }
    if (head != 0x6e && head != 0x6b)           /* @0x4acf2-f8 */
        goto tail_ab;
    if (e->set_font_type)
        e->set_font_type(3);                    /* bl 0x6c278 @0x4acfc */
    if (e->draw_text_image)
        e->draw_text_image(
            e->dialog_block_dptr[idx],
            *e->cx - 0x6e, *e->cy - 0x19, 0xdc, 0x1e);
                                                /* bl 0x622cc @0x4ad18 */
    if (e->set_font_type)
        e->set_font_type(1);                    /* bl @0x4ad1e */
    a = (int)*e->dialogue_black_counter;        /* ldrb + sxt @0x4ad26-2a */
    if (a > 0x23)                               /* @0x4ad2c-30 */
        a -= 0x23;
    else if (a <= 4)                            /* @0x4ad34-3a */
        a = 5 - a;
    else
        goto tail_ab;                           /* b @0x4ad36 */
    if (e->set_bufop_level)
        e->set_bufop_level(a);                  /* bl 0x692b0 @0x4ad3c */
    if (e->buffer_effect)
        e->buffer_effect(0, *e->cy - 0xa, *e->scrwidth, 0x28, 5,
                         *e->cback_buffer);     /* bl 0x69968 @0x4ad56 */

tail_ab:
    if (e->draw_image)
        e->draw_image(e->base_img[0x78 / 4], *e->scrwidth - 0x3c, 2,
                      0, 0);                    /* bl 0x6964a @0x4ad66 */
    return;

branch_c:
    idx = *e->current_dialog_num;               /* ldr r1,[r4] @0x4ad6c */
    v = (unsigned int)(unsigned short)q[idx];   /* ldrh @0x4ad72 */
    if (v > 0x121)                              /* bls @0x4ad76-8 */
        goto tail_c;
    sv = (short)v;                              /* lsls/asrs @0x4ad7c-7e */
    if (sv <= 0xe) {                            /* bgt @0x4ad80-82 */
        unsigned char b = *e->hero_id;          /* ldrb @0x4ad88 */
        int sb = (int)(signed char)b;           /* @0x4ad8a-8c */

        if (b == 1)                             /* cmp raw @0x4ad8e */
            remap = 5;
        else if (sb == 2)                       /* @0x4ad92-94 */
            remap = 0xa;
        else if (sb == 0)                       /* @0x4ad96-a2 */
            remap = 0;
        else
            goto no_remap;                      /* bne @0x4ad98 */
        q[idx] = (short)remap;                  /* strh @0x4ada4 */
    }
no_remap:
    head = (short)q[idx];                       /* ldrsh re-lectura @0x4adac */
    x = 0;                                      /* @0x4adae */
    if (head > 0xb) {                           /* ble @0x4adb0-2 */
        x = *e->scrwidth;                       /* @0x4adb4-b8 */
        handle = (int)*e->dialog_head_img;      /* @0x4adba-c0 */
        if (handle != 0 && e->get_image_prop)
            x -= e->get_image_prop((unsigned int)handle, 0);
                                                /* bl 0x6bff2 @0x4adc4 */
    }
    if (*e->dialog_img_number <= 0x7f) {        /* ldrb/bhi @0x4add6-dc */
        handle = (int)*e->dialog_head_img;      /* @0x4ade0-e2 */
        if (handle != 0) {                      /* beq @0x4ade6-8 */
            hh = e->get_image_prop
                     ? e->get_image_prop((unsigned int)handle, 1)
                     : 0;                     /* bl 0x6bff2 @0x4adec */
            if (x != 0)                         /* @0x4adf6-fa */
                hh += 0x64;
            y = *e->scrheight - hh;             /* @0x4adf0-fe */
            mode = (int)(signed char)*e->cut_scene_effect_gray;
                                                /* @0x4ae02-08 */
            if (mode == 3) {                    /* @0x4ae10-22 */
                if (e->draw_image_ex)
                    e->draw_image_ex((unsigned int)handle, x, y, 0, 3,
                                     0);        /* bl 0x69736 @0x4ae1e */
            } else if (e->draw_image) {
                e->draw_image((unsigned int)handle, x, y, 0, 0);
                                                /* bl 0x6964a @0x4ae2a */
            }
        }
    }
    e->box.st_aux = (const int *)e->base_img;   /* st_aux == *(0x792bc) */
    raydlg_draw_game_ui_dialogue_box(&e->box, *e->cx, *e->scrheight,
                                     *e->scrwidth, 0x64, 7, 0xe, 1);
                                                /* bl 0x618ac @0x4ae48 */
    tw = e->get_image_prop ? e->get_image_prop(e->base_img[0x68 / 4], 0)
                           : 0;                 /* bl 0x6bff2 @0x4ae50 */
    th = e->get_image_prop ? e->get_image_prop(e->base_img[0x68 / 4], 1)
                           : 0;                 /* bl @0x4ae5a */
    if (x != 0)                                 /* @0x4ae60-6c */
        x = *e->scrwidth - tw;
    y = *e->scrheight - 0x64 - th;              /* @0x4ae6e-7e */
    if (e->draw_image)
        e->draw_image(e->base_img[0x68 / 4], x, y, 0, 1);
                                                /* bl 0x6964a @0x4ae86 */
    if (e->set_color)
        e->set_color(0xf9c408u);                /* bl 0x69228 @0x4ae8c */
    x = x + (tw >> 1);                          /* @0x4ae90-9c */
    y = y + (th >> 1);                          /* @0x4ae98-a4 */
    if (e->set_font_type)
        e->set_font_type(2);                    /* bl 0x6c278 @0x4aea6 */
    if (e->draw_string)
        e->draw_string(e->char_name + 0x39 * head, x, y, 4);
                                                /* bl 0x6c414 @0x4aec2 */
    if (e->temp_dialog_line)
        *e->temp_dialog_line = e->dialog_block_dptr[idx];
                                                /* str @0x4aedc */
    if (e->set_color)
        e->set_color(0xefdcb0u);                /* bl 0x69228 @0x4aede */
    if (e->draw_text_image)
        e->draw_text_image(
            e->dialog_block_dptr[idx],
            *e->dialog_start_x, *e->dialog_start_y - 6,
            *e->dialog_width, 0x2d);            /* bl 0x622cc @0x4aefc */
    if (e->set_font_type)
        e->set_font_type(1);                    /* bl @0x4af02 */

tail_c:
    if (e->draw_image)
        e->draw_image(e->base_img[0x78 / 4], *e->scrwidth - 0x3c, 2,
                      0, 0);                    /* bl 0x6964a @0x4af12 */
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
