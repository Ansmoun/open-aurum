/* drawMapObject @ELF 0x46094 — ver objdraw.h. */
#include "objdraw.h"
#include <stdio.h>
#include <stdlib.h>

static void emitf(obj_emit_fn emit, const char *fmt, int a, int b, int c, int d,
                  int e, int f)
{
    char line[128];
    snprintf(line, sizeof line, fmt, a, b, c, d, e, f);
    emit(line);
}

/* GRP_DrawSubImageEX(x, y, w, h, img, srcx, srcy, p8, p9, p10) */
static void op_subimgex(obj_emit_fn emit, int x, int y, int w, int h, int img,
                        int srcx, int srcy, int p8, int p9, int p10)
{
    char line[128];
    snprintf(line, sizeof line, "SUBIMGEX %d %d %d %d %d %d %d %d %d %d",
             x, y, w, h, img, srcx, srcy, p8, p9, p10);
    emit(line);
}

/* Handles de overlay (convencion CLI 1..7, ver objdraw.h) -> PNG real.
 * Resuelto: loadPlayingImgs @0x603cc carga res/img/playing/playing_%d.png
 * en la tabla *(0x11c670); los campos 0xD4/0xD8/0xDC/0xE0/0xEC y el humo
 * 0xD0 son indices 53/54/55/56/59/52 de esa tabla. El overlay 0x84 viene
 * de loadCombatEffectImgs @0x6048c (res/img/effects/effects_%d.png en
 * *(0x11c62c)), indice 6. Evidencia: 75=25x3, 78=26x3, 186=62x3 px. */
static const char *obj_handle_name(int img)
{
    switch (img) {
    case 1: return "playing_53.png";
    case 2: return "playing_54.png";
    case 3: return "playing_55.png";
    case 4: return "playing_56.png";
    case 5: return "playing_59.png";
    case 6: return "effects_6.png";
    case 7: return "playing_52.png";
    default: return 0;
    }
}

static void op_file(obj_emit_fn emit, int img)
{
    const char *n = obj_handle_name(img);
    if (n) {
        char line[128];
        snprintf(line, sizeof line, "FILE %s", n);
        emit(line);
    }
}

/* GRP_DrawImageEX(img, x, y, p4, p5, p6) */
static void op_imgex(obj_emit_fn emit, int img, int x, int y, int p4, int p5,
                     int p6)
{
    char line[128];
    snprintf(line, sizeof line, "IMGEX %d %d %d %d %d %d", img, x, y, p4, p5,
             p6);
    emit(line);
}

static int sdiv(int a, int b)
{
    /* division con signo estilo C (trunca hacia 0) */
    return a / b;
}

static int smod(int a, int b)
{
    return a % b;
}

void obj_draw_shadow(ObjEnv *env, int img, int x, int y, obj_emit_fn emit)
{
    if (img == 0)
        return;
    /* GRP_SetColor(0); GRP_SetAlpha(0x7d);
     * GL_DrawShadowImage(x, y, w, h, img, 0, 1, 0) */
    char line[128];
    snprintf(line, sizeof line, "SHADOWIMG %d %d %d %d %d", x, y, env->img_w,
             env->img_h, img);
    emit(line);
}

void obj_draw_animation(ObjEnv *env, int img, int x, int y, int w, int h,
                        int period, int p7, int p8, obj_emit_fn emit)
{
    int idx = (period > 0) ? smod(env->aux_a + env->aux_b, period) : 0;
    op_subimgex(emit, x, y, w, h, img, w * idx, 0, 0, p7, p8);
}

void obj_draw_smoke(ObjEnv *env, int x, int y, obj_emit_fn emit)
{
    int v = smod(env->aux_a + env->aux_b, 0x18);
    int idx = (v + ((v >> 31) >> 30)) >> 2; /* div 4 con signo */
    if (idx > 4)
        return;
    int img = env->img_smoke;
    int srcx = 0;
    switch (idx) {
    case 1:
        y -= 0xf;
        srcx = 0x3e;
        break;
    case 2:
        y -= 0x1e;
        srcx = 0x7c;
        break;
    case 3:
        /* GRP_SetAlpha(0x96) */
        emitf(emit, "ALPHA %d", 0x96, 0, 0, 0, 0, 0);
        x -= 5;
        y -= 0x28;
        srcx = 0x7c;
        break;
    case 4:
        emitf(emit, "ALPHA %d", 100, 0, 0, 0, 0, 0);
        x -= 0xa;
        y -= 0x32;
        srcx = 0x7c;
        break;
    default:
        break;
    }
    op_file(emit, img);
    op_subimgex(emit, x, y, 0x3e, 0x34, img, srcx, 0, 4, 7, 1);
}

static int alpha_pulse_12(ObjEnv *env)
{
    int v = sdiv(smod(env->counter_a + env->counter_b, 0xc), 3);
    if (v == 3)
        v = 1;
    return 255 - v * 0x32;
}

static void overlay_draw(ObjEnv *env, int img, int x, int y, obj_emit_fn emit)
{
    (void)env;
    op_file(emit, img);
    op_imgex(emit, img, x, y, 4, 7, 1);
}

void obj_draw_object(ObjEnv *env, int id, int img, int xoff, int yoff,
                     int x, int y, obj_emit_fn emit)
{
    if (img == 0) {
        emit("NOIMG");
        return;
    }
    y += yoff;
    x += xoff;

    /* sombra (drawObjectShadow; GL_DrawShadowImage con alpha 0x7d) */
    int draw_shadow;
    if (id < 0x31) {
        if (id < 0x2e && id != 0x15)
            draw_shadow = (id > 0x14) ? ((unsigned)(id - 0x18) > 1u) : 1;
        else
            draw_shadow = 0;
    } else {
        draw_shadow = (unsigned)(id - 0x84) > 1u;
    }
    if (draw_shadow && env->shadow_type < 2)
        obj_draw_shadow(env, img, x, y - 6, emit);

    if (id == 0x2e) {
        int v = sdiv(smod(env->counter_a + env->counter_b, 0x18), 3);
        if (v > 5)
            v = 8 - v;
        emitf(emit, "ALPHA %d", 255 - v * 0x1a, 0, 0, 0, 0, 0);
        op_imgex(emit, img, x, y + v + 1, 0, 7, 1);
        goto tick;
    }
    if (id > 0x2e) {
        if (id == 0x30) {
            if (env->gate_30 == 0)
                return;
            obj_draw_animation(env, img, x, y, 0x35, 0x4d, 3, 0, 1, emit);
            goto tick;
        }
        if (id > 0x30) {
            if ((unsigned)(id - 0x84) <= 1u) {
                /* variante 0x84/0x85 */
                int off = env->anim_tab_85[smod(env->counter_a, 0xc) >> 1];
                emitf(emit, "IMG %d %d %d", img, x, y + off, 0, 0, 0);
                int v = smod(env->counter_a + env->counter_b, 0x28);
                if (v > 0x13)
                    v = 0x28 - v;
                emitf(emit, "ALPHA %d", 200 - v * 5, 0, 0, 0, 0, 0);
                emitf(emit, "SCALE %d", -3, 0, 0, 0, 0, 0);
                overlay_draw(env, env->img_a18, x + 9, y + 0xe, emit);
                goto tick;
            }
            goto default_path;
        }
        /* id == 0x2f */
        obj_draw_animation(env, img, x, y, 0xb, 0x2c, 3, 7, 1, emit);
        goto tick;
    }
    if (id == 0x18) {
        obj_draw_animation(env, img, x, y, 0xd, 0x17, 3, 0, 1, emit);
        int v = smod(env->counter_a + env->counter_b, 4);
        if (v == 3)
            v = 1;
        emitf(emit, "ALPHA %d", 255 - v * 0x32, 0, 0, 0, 0, 0);
        overlay_draw(env, env->img_dc, x + 6, y + 0xd, emit);
        goto tick;
    }
    if (id == 0x19) {
        obj_draw_animation(env, img, x, y, 0x2e, 0x33, 3, 7, 1, emit);
        goto tick;
    }
    if (id == 0x15) {
        obj_draw_animation(env, img, x, y, 9, 0x3e, 3, 0, 1, emit);
        goto tick;
    }

default_path:
    emitf(emit, "IMG %d %d %d", img, x, y, 0, 0, 0);
    if (env->shadow_type == 2) {
        if (id == 0x35)
            return;
        if (id < 0x36) {
            if (id == 5)
                return;
            if (id == 10)
                return;
        } else if ((unsigned)(id - 0x4e) < 2u) {
            return;
        }
    }
    if (id == 0x4f) {
        op_file(emit, env->img_d4);
        obj_draw_animation(env, env->img_d4, x + 5, y - 0x20, 0x19, 0x29, 3, 0,
                           1, emit);
        emitf(emit, "ALPHA %d", alpha_pulse_12(env), 0, 0, 0, 0, 0);
        overlay_draw(env, env->img_dc, x + 0x12, y - 2, emit);
        goto tick;
    }
    if (id < 0x50) {
        if (id == 10) {
            op_file(emit, env->img_d4);
            obj_draw_animation(env, env->img_d4, x + 4, y - 0x20, 0x19, 0x29, 3,
                               0, 1, emit);
            emitf(emit, "ALPHA %d", alpha_pulse_12(env), 0, 0, 0, 0, 0);
            overlay_draw(env, env->img_dc, x + 0x11, y - 0xc, emit);
            goto tick;
        } else if (id < 0xb) {
            if (id != 5)
                goto tick;
            op_file(emit, env->img_d8);
            obj_draw_animation(env, env->img_d8, x + 3, y - 0x1f, 0x1a, 0x29, 3,
                               0, 1, emit);
            emitf(emit, "ALPHA %d", alpha_pulse_12(env), 0, 0, 0, 0, 0);
            overlay_draw(env, env->img_dc, x + 0x10, y - 0xb, emit);
            goto tick;
        } else if (id == 0x35) {
            op_file(emit, env->img_d8);
            obj_draw_animation(env, env->img_d8, x + 4, y - 0x23, 0x1a, 0x29, 3,
                               0, 1, emit);
            emitf(emit, "ALPHA %d", alpha_pulse_12(env), 0, 0, 0, 0, 0);
            overlay_draw(env, env->img_dc, x + 0x11, y - 0xf, emit);
            goto tick;
        } else if (id == 0x4e) {
            op_file(emit, env->img_d4);
            obj_draw_animation(env, env->img_d4, x + 5, y - 0x1d, 0x19, 0x29, 3,
                               0, 1, emit);
            emitf(emit, "ALPHA %d", alpha_pulse_12(env), 0, 0, 0, 0, 0);
            overlay_draw(env, env->img_dc, x + 0x12, y - 9, emit);
            goto tick;
        }
        goto tick;
    }
    if (id < 99) {
        /* 0x50..0x62: humo */
        if (id < 0x61) {
            if (id == 0x58) {
                int a = alpha_pulse_12(env);
                emitf(emit, "ALPHA %d", a, 0, 0, 0, 0, 0);
                op_file(emit, env->img_e0);
                op_imgex(emit, env->img_e0, x + 4, y + 0x25, 4, 7, 1);
                emitf(emit, "ALPHA %d", a, 0, 0, 0, 0, 0);
                overlay_draw(env, env->img_e0, x + 0x24, y + 0x16, emit);
                goto tick;
            }
            if (id != 0x5a)
                goto tick;
            x += 0x56;
        } else {
            x += 0x26;
        }
        obj_draw_smoke(env, x, y, emit);
        goto tick;
    }
    if (id != 99)
        goto tick;
    /* id 99: animacion de 6 fases (counter_a % 6) */
    if (smod(env->counter_a, 0x2a) > 5)
        return;
    int phase = smod(env->counter_a, 6);
    (void)phase;
    {
        int w = 0, h = 0, srcx = 0, dx = 0, dy = 0;
        switch (phase) {
        case 0:
            w = 6; h = 11; srcx = 0x2b; dx = 8; dy = 0x46;
            break;
        case 1:
            w = 9; h = 8; srcx = 0x31; dx = 8; dy = 0x48;
            break;
        case 2:
            w = 10; h = 6; srcx = 0x3a; dx = 8; dy = 0x4a;
            break;
        case 3:
            w = 14; h = 10; srcx = 0; dx = 0x3e; dy = 0x3d;
            break;
        case 4:
            w = 17; h = 14; srcx = 0xe; dx = 0x3e; dy = 0x3e;
            break;
        default:
            w = 12; h = 11; srcx = 0x1f; dx = 0x45; dy = 0x44;
            break;
        }
        op_file(emit, env->img_ec);
        char l2[128];
        snprintf(l2, sizeof l2, "SUBIMG9 %d %d %d %d %d %d %d %d %d",
                 x + dx, y + dy, w, h, env->img_ec, srcx, 0, 0, 1);
        emit(l2);
    }
tick:
    env->counter_b += 1;
}
