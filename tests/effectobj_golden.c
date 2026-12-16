/* effectobj_golden.c: driver stdin para el golden espejo del
 * dispatcher de effect objects (B-M5.5, ELF 0x6776c).
 *
 * Estado: tablas (total/anim/action/iset/img) configurables por
 * comandos como dumps hex; hooks que registran cada llamada GRP/especial.
 *
 * Comandos:
 *   total <w0> <w1> ...        llena total_table (u32)
 *   anim <base_entry> <w0>...  llena buffer de anim; anim_table apunta
 *                              a buf + base_entry*4 (permite índices
 *                              negativos pequeños, caso frame<0)
 *   action <w0> ...            records de 0x14 (5 u32) en orden
 *   iset <w0> ...              records de 0xc (3 u32) en orden
 *   img <w0> ...               handles
 *   camx <n> camy <n>          cámara
 *   obj <tipo> <capa> <dir> <x> <y> <frame>
 *                              arma el record 0x2c en el slot 0
 *                              (x->+0xc, y->+0x10, frame->+0x24)
 *   objf <f1c> <f20>           campos +0x1c/+0x20 del slot 0 (bsl)
 *   draw                       llama effectobj_draw sobre el slot 0
 *   laser <img> <x1> <y1> <x2> <y2> <cline> <cseg>
 *                              drawLaser 0x67260 directo
 *   lvals <y> <x>              valores de los slots *(0x79200)/0x791f8
 *   le <img> <frame>           drawLaserEffect 0x673dc directo
 *   bsl <img>                  drawBossSkillLaser 0x67568 con el slot 0
 *   drval <n>                  retorno del hook decide_rate
 *   mdlog                      vuelca args de getMiniDirectionOld
 *   log                        vuelca registro de llamadas (SA/SS/SF/
 *                              DX/DX2/DI/DS/DL/SC/DR/POS)
 *   logclr                     limpia
 *   end                        cierra
 *
 * Registro (log): SA <a> | SS <s> | SF <f> | DX <img> <x> <y> <p3>
 * <flip> <flag> | SP <R|Y|L|S|C|M> <a> <b> | POS <x> <y>
 * POS se emite dentro del hook de draw (x/y de obj+0x14/0x18). */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "effectobj.h"

static EffectObjDraw env;
static EffectObjDraw *d = &env;

static uint32_t total_buf[256];
static uint32_t anim_buf[0x8000];
static int anim_base;                 /* entrada base de anim_table */
static uint32_t action_buf[0x8000];
static uint32_t iset_buf[0x4000];
static uint32_t img_buf[64];
static int32_t camx, camy;
static int32_t scrw, scrh;
static int8_t ftab[256];

static uint8_t obj0[EFFECTOBJ_REC_SIZE];

static char log_buf[512][128];
static int log_n;

static void lput(const char *s)
{
    if (log_n < 512)
        snprintf(log_buf[log_n++], sizeof log_buf[0], "%s", s);
}

/* Estado B-M5.9: wrappers de capa. Los records que PASAN el gate y se
 * dibujan deben ser obj0 (el hook DX loguea POS desde obj0); los
 * dummies solo prueban gates y nunca se dibujan. */
static uint8_t fx_dummy1[EFFECTOBJ_REC_SIZE];   /* capa 1, frame -1 */
static uint8_t fx_dummy2[EFFECTOBJ_REC_SIZE];   /* capa 0, frame -1 */
static uint8_t pt_dummy1[EFFECTOBJ_REC_SIZE];   /* clase 1 */
static uint8_t pt_dummy0[EFFECTOBJ_REC_SIZE];   /* clase 0 */
static void *fx_list[8];
static void *pt_list[8];
static int32_t fx_count, pt_count;

static void h_pt_draw(void *ud, uint8_t *rec)
{
    char b[32];

    (void)ud;
    snprintf(b, sizeof b, "PT %d", rec[8]);
    lput(b);
}

static void h_sb_draw(void *m)
{
    (void)m;
    lput("SB");
}

static void *layer_pick(int which)
{
    switch (which) {
    case 0: return obj0;
    case 1: return fx_dummy1;
    case 2: return fx_dummy2;
    default: return NULL;
    }
}


static int md(int dir)
{
    static char b[32];

    snprintf(b, sizeof b, "MD %d", dir);
    lput(b);
    if (dir < 0)
        dir += 8;
    return dir & 7;
}

static void h_set_alpha(int a)
{
    char b[32];

    snprintf(b, sizeof b, "SA %d", a);
    lput(b);
}

static void h_set_scale(int s)
{
    char b[32];

    snprintf(b, sizeof b, "SS %d", s);
    lput(b);
}

static void h_set_flip(int f)
{
    char b[32];

    snprintf(b, sizeof b, "SF %d", f);
    lput(b);
}

static void h_draw_ex(int img, int x, int y, int p3, int flip, int flag)
{
    char b[128];
    int32_t px, py;

    memcpy(&px, obj0 + 0x14, 4);
    memcpy(&py, obj0 + 0x18, 4);
    snprintf(b, sizeof b, "POS %d %d", px, py);
    lput(b);
    snprintf(b, sizeof b, "DX %d %d %d %d %d %d", img, x, y, p3, flip,
             flag);
    lput(b);
}

static void h_draw_image(int img, int x, int y, int p3, int a)
{
    char b[96];

    snprintf(b, sizeof b, "DI %d %d %d %d %d", img, x, y, p3, a);
    lput(b);
}

static int32_t laser_y, laser_x;
static const int32_t *laser_y_p = &laser_y;
static const int32_t *laser_x_p = &laser_x;

static void h_draw_sub(int x, int y, int w, int p3, int img, int s4,
                       int s8, int sc, int s10)
{
    char b[128];

    snprintf(b, sizeof b, "DS %d %d %d %d %d %d %d %d %d", x, y, w, p3,
             img, s4, s8, sc, s10);
    lput(b);
}

static int dr_ret = 1;

static int h_decide(int n)
{
    char b[32];

    snprintf(b, sizeof b, "DR %d", n);
    lput(b);
    return dr_ret;
}

static void h_set_color(uint32_t c)
{
    char b[32];

    snprintf(b, sizeof b, "SC %u", c);
    lput(b);
}

static void h_draw_line(int x1, int y1, int x2, int y2)
{
    char b[80];

    snprintf(b, sizeof b, "DL %d %d %d %d", x1, y1, x2, y2);
    lput(b);
}

static void h_draw_sub_ex(int x, int y, int w, int h, int img, int s4,
                          int s8, int sc, int s10, int s14)
{
    char b[128];

    snprintf(b, sizeof b, "DX2 %d %d %d %d %d %d %d %d %d %d", x, y, w,
             h, img, s4, s8, sc, s10, s14);
    lput(b);
}

static void reset_hooks(void)
{
    memset(d, 0, sizeof *d);
    d->total_table = total_buf;
    d->anim_table = anim_buf + anim_base;
    d->action_table = action_buf;
    d->iset_table = iset_buf;
    d->image_table = img_buf;
    d->camera_x = &camx;
    d->camera_y = &camy;
    d->screen_w = &scrw;
    d->screen_h = &scrh;
    d->focus_type_table = ftab;
    d->mini_dir = md;
    d->set_alpha = h_set_alpha;
    d->set_scale = h_set_scale;
    d->set_flip_type = h_set_flip;
    d->draw_image_ex = h_draw_ex;
    d->draw_image = h_draw_image;
    d->draw_sub_image = h_draw_sub;
    d->decide_rate = h_decide;
    d->set_color = h_set_color;
    d->draw_line = h_draw_line;
    d->draw_sub_image_ex = h_draw_sub_ex;
    d->laser_y_slot = &laser_y_p;
    d->laser_x_slot = &laser_x_p;
}

static uint32_t *tail_u32(uint32_t *buf, int *n, char **save)
{
    char *t = strtok(NULL, " ");
    uint32_t v;

    if (!t)
        return NULL;
    v = (uint32_t)strtoul(t, NULL, 0);
    buf[(*n)++] = v;
    (void)save;
    return buf;
}

int main(void)
{
    char line[4096];
    int anim_n = 0, action_n = 0, iset_n = 0, img_n = 0, total_n = 0;

    reset_hooks();
    while (fgets(line, sizeof line, stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (!strcmp(c, "total")) {
            while (tail_u32(total_buf, &total_n, NULL))
                ;
        } else if (!strcmp(c, "animbase")) {
            anim_base = (int)strtol(strtok(NULL, " "), NULL, 0);
            d->anim_table = anim_buf + anim_base;
        } else if (!strcmp(c, "anim")) {
            while (tail_u32(anim_buf, &anim_n, NULL))
                ;
        } else if (!strcmp(c, "action")) {
            while (tail_u32(action_buf, &action_n, NULL))
                ;
        } else if (!strcmp(c, "iset")) {
            while (tail_u32(iset_buf, &iset_n, NULL))
                ;
        } else if (!strcmp(c, "img")) {
            while (tail_u32(img_buf, &img_n, NULL))
                ;
        } else if (!strcmp(c, "camx")) {
            camx = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "scrw")) {
            scrw = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "scrh")) {
            scrh = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "ftab")) {
            char *t;
            int k = 0;

            while ((t = strtok(NULL, " ")) != NULL && k < 256)
                ftab[k++] = (int8_t)strtol(t, NULL, 0);
        } else if (!strcmp(c, "camy")) {
            camy = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "obj")) {
            uint32_t tipo = (uint32_t)strtoul(strtok(NULL, " "), NULL, 0);
            uint8_t capa = (uint8_t)strtoul(strtok(NULL, " "), NULL, 0);
            int dir = (int)strtol(strtok(NULL, " "), NULL, 0);
            int32_t x = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
            int32_t y = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
            int32_t fr = (int32_t)strtol(strtok(NULL, " "), NULL, 0);

            memset(obj0, 0, sizeof obj0);
            memcpy(obj0 + 0, &tipo, 4);
            obj0[4] = capa;
            obj0[5] = (uint8_t)dir;
            memcpy(obj0 + 0xc, &x, 4);
            memcpy(obj0 + 0x10, &y, 4);
            memcpy(obj0 + 0x24, &fr, 4);
        } else if (!strcmp(c, "draw")) {
            reset_hooks();
            effectobj_draw(d, obj0);
        } else if (!strcmp(c, "drval")) {
            dr_ret = (int)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "laser")) {
            int img = (int)strtol(strtok(NULL, " "), NULL, 0);
            int x1 = (int)strtol(strtok(NULL, " "), NULL, 0);
            int y1 = (int)strtol(strtok(NULL, " "), NULL, 0);
            int x2 = (int)strtol(strtok(NULL, " "), NULL, 0);
            int y2 = (int)strtol(strtok(NULL, " "), NULL, 0);
            int cl = (int)strtol(strtok(NULL, " "), NULL, 0);
            int cs = (int)strtol(strtok(NULL, " "), NULL, 0);

            reset_hooks();
            effectobj_draw_laser(d, img, x1, y1, x2, y2, cl, cs);
        } else if (!strcmp(c, "lvals")) {
            laser_y = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
            laser_x = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "le")) {
            int img = (int)strtol(strtok(NULL, " "), NULL, 0);
            int fr = (int)strtol(strtok(NULL, " "), NULL, 0);

            reset_hooks();
            effectobj_draw_laser_effect(d, img, fr);
        } else if (!strcmp(c, "objf")) {
            int32_t f1c = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
            int32_t f20 = (int32_t)strtol(strtok(NULL, " "), NULL, 0);

            memcpy(obj0 + 0x1c, &f1c, 4);
            memcpy(obj0 + 0x20, &f20, 4);
        } else if (!strcmp(c, "bsl")) {
            int img = (int)strtol(strtok(NULL, " "), NULL, 0);

            reset_hooks();
            effectobj_draw_boss_skill_laser(d, obj0, img);
        } else if (!strcmp(c, "wdummies")) {
            int32_t f = -1;

            memset(fx_dummy1, 0, sizeof fx_dummy1);
            memset(fx_dummy2, 0, sizeof fx_dummy2);
            memset(pt_dummy1, 0, sizeof pt_dummy1);
            memset(pt_dummy0, 0, sizeof pt_dummy0);
            fx_dummy1[4] = 1;
            fx_dummy2[4] = 0;
            memcpy(fx_dummy1 + 0x24, &f, 4);
            memcpy(fx_dummy2 + 0x24, &f, 4);
            pt_dummy1[8] = 1;
            pt_dummy0[8] = 0;
        } else if (!strcmp(c, "fxset")) {
            int slot = (int)strtol(strtok(NULL, " "), NULL, 0);
            int which = (int)strtol(strtok(NULL, " "), NULL, 0);

            fx_list[slot] = layer_pick(which);
        } else if (!strcmp(c, "ptset")) {
            int slot = (int)strtol(strtok(NULL, " "), NULL, 0);
            int which = (int)strtol(strtok(NULL, " "), NULL, 0);

            switch (which) {
            case 0: pt_list[slot] = obj0; break;
            case 1: pt_list[slot] = pt_dummy1; break;
            case 2: pt_list[slot] = pt_dummy0; break;
            default: pt_list[slot] = NULL; break;
            }
        } else if (!strcmp(c, "fxcnt")) {
            fx_count = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "ptcnt")) {
            pt_count = (int32_t)strtol(strtok(NULL, " "), NULL, 0);
        } else if (!strcmp(c, "frall")) {
            reset_hooks();
            effectobj_draw_front_all(d, fx_list, &fx_count, pt_list,
                                     &pt_count, NULL, h_pt_draw);
        } else if (!strcmp(c, "bkall")) {
            reset_hooks();
            effectobj_draw_back_all(d, fx_list, &fx_count, pt_list,
                                    &pt_count, NULL, h_pt_draw, NULL,
                                    h_sb_draw);
        } else if (!strcmp(c, "log")) {
            int k;

            for (k = 0; k < log_n; k++)
                printf("%s\n", log_buf[k]);
        } else if (!strcmp(c, "scr")) {
            char b[64];
            int32_t px, py;

            memcpy(&px, obj0 + 0x14, 4);
            memcpy(&py, obj0 + 0x18, 4);
            snprintf(b, sizeof b, "POS %d %d", px, py);
            printf("%s\n", b);
        } else if (!strcmp(c, "logclr")) {
            log_n = 0;
        } else if (!strcmp(c, "end")) {
            break;
        }
    }
    return 0;
}
