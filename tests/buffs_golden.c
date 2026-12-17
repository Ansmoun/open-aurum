/* Golden del clúster BUFFS (u-BM5.79): initUnitUseBuff @0x56948 +
 * initUnitUseSummon @0x56964 + initUnitAffectedBuff @0x56982 +
 * setSkillAffectedBuff @0x57838 + setSkillAllAffectedBuff @0x57958 +
 * setSkillBuff @0x57b18 + getPlusAbilityByBuf @0x58018 +
 * drawHeroBuffIcon @0x57e50 + drawMonsterBuffIcon @0x57f20 +
 * setSummonAffectedBuff @0x5867c + setSummonBuff @0x586b8 (combat.c) y
 * createBackBuffer @0x6e33c + deleteBackBuffer @0x6e180 +
 * deleteTempBuffer @0x6e1b8 (boot.c).
 *
 * Hooks que graban tokens en orden de llamada; el espejo Python
 * (buffs_test.py) replica el ASM insn a insn (trazado capstone fresco)
 * y compara inv= y ft= en 2 configs (cc base + ASAN+UBSan).
 *
 * Tokens: E=createEffectObject bl 0x66c64 (px,py,a,dir,type,frames),
 * F=getEffectTotalFrame bl 0x66b58 (type), D=GRP_DrawSubImage bl
 * 0x69618 (x,y,w,h,img,sx,sy,a8), J=JNI_CreateBitmapImage bl 0x1cbd8,
 * M=GL_MakeTexture bl 0x6c8a8, T=GL_DestroyTexture bl 0x6cc84,
 * GF/GR=glGenFramebuffers/RenderbuffersOES, BF/BR=glBind*OES,
 * FT=glFramebufferTexture2DOES, CS=glCheckFramebufferStatusOES,
 * DR/DF=glDeleteRenderbuffers/FramebuffersOES, CL=glClear,
 * L=__android_log_print, SC=GL_SetCurrentBuffer bl 0x6e1f0.
 *
 * Uso: buffs_golden <caso> [args]
 *   init                          -> los 3 init* sobre unidad basura
 *   sab <skill> <ishero> <px> <py> <dir> -> setSkillAffectedBuff sobre
 *                           u1 (coords del CLI)
 *   saa <skill> <mult> <modo> <w> <h> <tipo> <dir> <a6>
 *                           -> setSkillAllAffectedBuff sobre u0
 *   sb <gate> <type> <skill> <ishero> -> setSkillBuff sobre u0
 *   gpab <buf> <ishero> <hpcur>   -> getPlusAbilityByBuf sobre u0
 *                           (hpmax fija 100)
 *   heroicon                      -> drawHeroBuffIcon sobre u0
 *   monicon <scrollx> <scrolly>   -> drawMonsterBuffIcon sobre u1
 *   summon <alcance> <modo> <w> <h> <tipo> <total>
 *                           -> setSummonBuff (hero = u0 via unitIndex)
 *   render <mode> 0=create ok 1=create fallo 2=del back 3=del temp
 *                  4=del ambos 5=del back con arg 0
 *
 * Datos sinteticos (misma semilla en el espejo): SKILL_DATA 98x0x1a
 * (byte0 gate 0; byte4 tipo: 0x37-0x3a -> 3, 0x2c/0x30/0x32/0x35 -> 2,
 * 0x2f/0x31/0x51/0x52/0x53 -> 1, resto 0), ACTIVE_SKILL_DETAIL_DATA
 * 0x3f x 0xe (filas 0x37..0x3d, 0x2c, 0x35 y 0x51: +6=2 +8=5 +0xa=3
 * +0xc=7), buff_index_tbl = {2,1,3,0,2,1,0} (0x37..0x3d),
 * mySkillLevel[s] = (s*7)%9-4, addSkillLevel[s] = (s*3)%5-2,
 * SKILL_HIT_DATA 98x0x12, m_anSkillIconPosNumber 22 u32 (0x37..0x4c),
 * skillIconImg +8 = 0x5150, pool de 0x88 unidades (stride 0x1e0; el id
 * u[0] ES el indice del pool): slot 5 = lider (px=(100,50) dir=2
 * hp=30/100 a6=1), slot 6 = acompanante (130,50) dir=4 a6=1, slot 7 =
 * enemigo muerto (160,90) status=4, slot 0x85 = NPC (200,80) dir=6;
 * counts={2,3}, unitIndex e[0]=5 e[1]=6 e[40]=6 e[41]=0x85 e[42]=7,
 * dir_tbl 16 s8 = {1,2,3,-1,-2,4,5,-5,0,1,2,2,-3,3,4,-4}, blade_tbl
 * fila 5 (id 0x99, tipo 4) + bladeLevel[5]=1 + charIdx de la unidad 1
 * (slot 2) = 0x99 -> getBladeSkill(4) = 10.
 */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "combat.h"
#include "blade.h"
#include "boot.h"

static char LOG[16384];
static size_t LOGN;

static void emit(const char *fmt, ...)
{
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(LOG + LOGN, sizeof LOG - LOGN, fmt, ap);
    va_end(ap);
    if (n > 0)
        LOGN += (size_t)n;
}

#define POOL_SLOTS 0x88
#define UNIT_STRIDE 0x1e0
#define SKILL_ROWS 98
#define SKILL_STRIDE 0x1a
#define ACTIVE_ROWS 0x3f
#define ACTIVE_STRIDE 0xe
#define HIT_STRIDE 0x12

static unsigned char UNITS[POOL_SLOTS * UNIT_STRIDE];
static unsigned char COUNTS[2];
static unsigned int IDX[64];     /* unit_index (entradas de 4 B) */
static unsigned char SKILL[SKILL_ROWS * SKILL_STRIDE];
static unsigned char ACTIVE[ACTIVE_ROWS * ACTIVE_STRIDE];
static signed char BUFFIDX[7] = {2, 1, 3, 0, 2, 1, 0};
static signed char MYLVL[SKILL_ROWS];
static signed char ADDLVL[SKILL_ROWS];
static unsigned char HIT[SKILL_ROWS * HIT_STRIDE];
static unsigned int POS[22];
static unsigned char IMGBASE[64];
static signed char DIRRES[16] = {1, 2, 3, -1, -2, 4, 5, -5,
                                 0, 1, 2, 2, -3, 3, 4, -4};
static unsigned char BLADETBL[60];   /* BLADE_SUMMON_DATA 6x10 */
static signed char LVLTBL[6];        /* bladeLevel */

static int eff_frames;           /* ret del hook getEffectTotalFrame */
static unsigned int rb_cells[4]; /* back_render/frame, temp_render/frame */
static int status_fail;          /* mode 1: CS devuelve != 0x8cd5 */

static int argi(const char *s)
{
    return (int)strtol(s, 0, 0);  /* acepta decimal y 0x.. */
}

static CombatEnv g_env;
static BladeEnv g_benv;
static UnitPoolEnv g_pool;
static BootRenderBuffers g_rb;

static void setup_tables(void)
{
    static const unsigned char types[] = {
        0x37, 3, 0x38, 3, 0x39, 3, 0x3a, 3, 0x2c, 2, 0x30, 2, 0x32, 2,
        0x35, 2, 0x2f, 1, 0x31, 1, 0x51, 1, 0x52, 1, 0x53, 1
    };
    int i;

    memset(UNITS, 0, sizeof UNITS);
    memset(SKILL, 0, sizeof SKILL);
    memset(ACTIVE, 0, sizeof ACTIVE);
    memset(HIT, 0, sizeof HIT);
    memset(IDX, 0, sizeof IDX);
    for (i = 0; i < (int)(sizeof types) / 2; i++)
        SKILL[types[2 * i] * SKILL_STRIDE + 4] = types[2 * i + 1];
    for (i = 0; i < SKILL_ROWS; i++) {
        MYLVL[i] = (signed char)((i * 7) % 9 - 4);
        ADDLVL[i] = (signed char)((i * 3) % 5 - 2);
    }
    for (i = 0; i < 22; i++)
        POS[i] = (unsigned int)(0x37 + i);
    for (i = 0; i < 7; i++) {
        int s = 0x37 + i;
        unsigned char *row = ACTIVE + (size_t)(s % ACTIVE_ROWS) *
                             ACTIVE_STRIDE;

        row[0] = (unsigned char)(s & 0xff);
        row[1] = (unsigned char)(s >> 8);
        row[6] = 2;               /* v3 s16 */
        row[8] = 5;               /* v2 s16 */
        row[0xa] = 3;             /* cnt mult s16 */
        row[0xc] = 7;             /* cnt add s16 */
    }
    {
        static const int extra[3] = {0x2c, 0x35, 0x51};
        int k;

        for (k = 0; k < 3; k++) {
            unsigned char *row = ACTIVE +
                (size_t)(extra[k] % ACTIVE_ROWS) * ACTIVE_STRIDE;

            row[0] = (unsigned char)(extra[k] & 0xff);
            row[1] = (unsigned char)((extra[k] >> 8) & 0xff);
            row[6] = 2;
            row[8] = 5;
            row[0xa] = 3;
            row[0xc] = 7;
        }
    }
    IMGBASE[8] = 0x50;
    IMGBASE[9] = 0x51;            /* handle u32 = 0x5150 */
    /* blade_tbl: solo la fila 5 (ULTIMA coincidencia) matchea el
     * charIdx de unit1 (slot 2) con tipo 4 -> getBladeSkill(4) = 10. */
    BLADETBL[5 * 10 + 2] = 0x99;
    BLADETBL[5 * 10 + 8] = 4;
    LVLTBL[5] = 1;

    /* unidades: el id u[0] es el INDICE del pool (units + id*0x1e0) */
    UNITS[5 * UNIT_STRIDE + 0] = 5;        /* slot 5: lider */
    UNITS[5 * UNIT_STRIDE + 0x92] = 100;
    UNITS[5 * UNIT_STRIDE + 0x94] = 50;
    UNITS[5 * UNIT_STRIDE + 0x97] = 2;
    UNITS[5 * UNIT_STRIDE + 0xa6] = 1;
    *(int *)(void *)(UNITS + 5 * UNIT_STRIDE + 0x1c) = 30;   /* hp cur */
    *(int *)(void *)(UNITS + 5 * UNIT_STRIDE + 0x20) = 100;  /* hp max */
    UNITS[6 * UNIT_STRIDE + 0] = 6;        /* slot 6: acompanante */
    UNITS[6 * UNIT_STRIDE + 0x92] = 130;
    UNITS[6 * UNIT_STRIDE + 0x94] = 50;
    UNITS[6 * UNIT_STRIDE + 0x97] = 4;
    UNITS[6 * UNIT_STRIDE + 0xa6] = 1;
    UNITS[7 * UNIT_STRIDE + 0] = 7;        /* slot 7: enemigo muerto */
    UNITS[7 * UNIT_STRIDE + 0x92] = 160;
    UNITS[7 * UNIT_STRIDE + 0x94] = 90;
    UNITS[7 * UNIT_STRIDE + 0x96] = 4;
    UNITS[0x85 * UNIT_STRIDE + 0] = 0x85;  /* slot 0x85: NPC */
    UNITS[0x85 * UNIT_STRIDE + 0x92] = 200;
    UNITS[0x85 * UNIT_STRIDE + 0x94] = 80;
    UNITS[0x85 * UNIT_STRIDE + 0x97] = 6;
    UNITS[2 * UNIT_STRIDE + 2] = 0x99;     /* charIdx de unit1 */

    COUNTS[0] = 2;
    COUNTS[1] = 3;
    IDX[0] = 5;
    IDX[1] = 6;
    IDX[40] = 6;                  /* lista enemigos: +0xa0 bytes */
    IDX[41] = 0x85;
    IDX[42] = 7;

    eff_frames = 0;
}

static void setup_env(void)
{
    memset(&g_pool, 0, sizeof g_pool);
    g_pool.units = UNITS;
    g_pool.unit_counts = COUNTS;
    g_pool.unit_index = (unsigned char *)IDX;

    memset(&g_env, 0, sizeof g_env);
    g_env.pool = &g_pool;
    g_env.leader_idx = 5;
    g_env.skill_use_tbl = SKILL;
    g_env.skill_tbl0x12 = HIT;
    g_env.buff_index_tbl = BUFFIDX;
    g_env.enemy_skill_detail_add = MYLVL;    /* *(0x895ec) mySkillLevel */
    g_env.enemy_skill_detail_base = ADDLVL;  /* *(0x897ec) addSkillLevel */
    g_env.dir_tbl = (const unsigned char *)DIRRES;
    g_env.skill_icon_pos_tbl = POS;
    g_env.skill_icon_img = IMGBASE;
    g_env.field_scroll_x = 10;
    g_env.field_scroll_y = 20;
    g_env.effect_total_frame = NULL;         /* se instala por caso */
    g_env.create_effect_object = NULL;
    g_env.grp_draw_sub_image = NULL;

    memset(&g_benv, 0, sizeof g_benv);
    g_benv.skill_type_tbl = SKILL;
    g_benv.active_tbl = ACTIVE;
    g_benv.my_skill_lvl_tbl = (const unsigned char *)MYLVL;
    g_benv.add_skill_lvl_tbl = (const unsigned char *)ADDLVL;
    g_benv.blade_tbl = BLADETBL;
    g_benv.lvl_tbl = (const unsigned char *)LVLTBL;
    g_benv.unit1 = UNITS + 2 * UNIT_STRIDE;   /* charIdx 0x99 */
    g_benv.unit_count = 2;
}

/* ---- hooks combat ---- */

static int h_eff_frames(void *ud, int type)
{
    (void)ud;
    emit("F%d;", type);
    return eff_frames;
}

static void h_create_effect(void *ud, int px, int py, int a, int dir,
                            int type, int frames)
{
    (void)ud;
    emit("E%d,%d,%d,%d,%d,%d;", px, py, a, dir, type, frames);
}

static void h_draw_sub(void *ud, int x, int y, int w, int h, const void *img,
                       int sx, int sy, int a8)
{
    (void)ud;
    emit("D%d,%d,%d,%d,%d,%d,%d,%d;", x, y, w, h, (int)(size_t)img,
         sx, sy, a8);
}

/* ---- hooks boot render ---- */

static int h_jni(void *ud, int a, int b)
{
    (void)ud;
    emit("J%d,%d;", a, b);
    return 0x1234;
}

static void h_make_tex(void *ud, void *obj, int handle)
{
    (void)ud;
    emit("M%d;", handle);
    *(int *)*(void **)obj = handle;      /* *(*(obj)) = handle */
}

static void h_destroy_tex(void *ud, int handle)
{
    (void)ud;
    emit("T%d;", handle);
}

static void h_gen_fb(void *ud, int n, unsigned int *cell)
{
    (void)ud;
    *cell = 0xa1;
    emit("GF%d,%u;", n, *cell);
}

static void h_bind_fb(void *ud, int t, unsigned int name)
{
    (void)ud;
    emit("BF%d,%u;", t, name);
}

static void h_gen_rb(void *ud, int n, unsigned int *cell)
{
    (void)ud;
    *cell = 0xb2;
    emit("GR%d,%u;", n, *cell);
}

static void h_bind_rb(void *ud, int t, unsigned int name)
{
    (void)ud;
    emit("BR%d,%u;", t, name);
}

static void h_fb_tex(void *ud, int t, int att, int tt, unsigned int tex,
                     int lvl)
{
    (void)ud;
    emit("FT%d,%d,%d,%u,%d;", t, att, tt, tex, lvl);
}

static int h_check_status(void *ud, int t)
{
    (void)ud;
    emit("CS%d;", t);
    return (status_fail || g_rb.back_render != 0xb2) ? 0x1234 : 0x8cd5;
}

static void h_del_rb(void *ud, int n, unsigned int *cell)
{
    (void)ud;
    emit("DR%d,%u;", n, *cell);
}

static void h_del_fb(void *ud, int n, unsigned int *cell)
{
    (void)ud;
    emit("DF%d,%u;", n, *cell);
}

static void h_clear(void *ud, int mask)
{
    (void)ud;
    emit("CL%d;", mask);
}

static void h_log(void *ud, int prio, const char *tag, const char *msg)
{
    (void)ud;
    emit("L%d,%s,%s;", prio, tag, msg);
}

static void h_set_cur(void *ud, int mode, int w, int h)
{
    (void)ud;
    emit("SC%d,%d,%d;", mode, w, h);
}

/* Stubs de enlazado: boot.c referencia el resto del port (grp/openimgs/
 * uitext/audio) pero el golden solo ejercita los 3 buffers de render. */
void grp_set_color(unsigned int c);
void grp_set_scale(int n);
int grp_set_alpha(int a);
void grp_fill_box(void *vp, int x, int y, int w, int h, int align,
                  unsigned int c);
void grp_draw_box(void *vp, int x, int y, int w, int h, int align,
                  unsigned int c);
void grp_draw_image_ex(void *vp, const unsigned char *img, int iw, int ih,
                       int x, int y, int align);
void grp_draw_subimage(void *vp, const unsigned char *img, int iw, int ih,
                       int x, int y, int w, int h, int sx, int sy, int align);
void grp_draw_subimage_ex(void *vp, const unsigned char *img, int iw, int ih,
                          int x, int y, int w, int h, int sx, int sy,
                          int align);
const unsigned char *openimgs_get(int i, int *w, int *h);
void openimgs_load(const char *assets_root);
void uitext_clear(UiTextList *l);
void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 unsigned int color);
void audio_play_bgm(void *a, int id);
void audio_play_sfx(void *a, int id);

void grp_set_color(unsigned int c) { (void)c; }
void grp_set_scale(int n) { (void)n; }
int grp_set_alpha(int a) { return a; }
void grp_fill_box(void *vp, int x, int y, int w, int h, int align,
                  unsigned int c)
{ (void)vp; (void)x; (void)y; (void)w; (void)h; (void)align; (void)c; }
void grp_draw_box(void *vp, int x, int y, int w, int h, int align,
                  unsigned int c)
{ (void)vp; (void)x; (void)y; (void)w; (void)h; (void)align; (void)c; }
void grp_draw_image_ex(void *vp, const unsigned char *img, int iw, int ih,
                       int x, int y, int align)
{ (void)vp; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)align; }
void grp_draw_subimage(void *vp, const unsigned char *img, int iw, int ih,
                       int x, int y, int w, int h, int sx, int sy, int align)
{ (void)vp; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)w;
  (void)h; (void)sx; (void)sy; (void)align; }
void grp_draw_subimage_ex(void *vp, const unsigned char *img, int iw, int ih,
                          int x, int y, int w, int h, int sx, int sy,
                          int align)
{ (void)vp; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)w;
  (void)h; (void)sx; (void)sy; (void)align; }
const unsigned char *openimgs_get(int i, int *w, int *h)
{ (void)i; *w = 0; *h = 0; return 0; }
void openimgs_load(const char *assets_root) { (void)assets_root; }
void uitext_clear(UiTextList *l) { (void)l; }
void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 unsigned int color)
{ (void)l; (void)text; (void)x; (void)y; (void)align; (void)color; }
void audio_play_bgm(void *a, int id) { (void)a; (void)id; }
void audio_play_sfx(void *a, int id) { (void)a; (void)id; }

/* ---- volcado de estado ft= ---- */

static void dump_regions(int ui)
{
    const unsigned char *u = UNITS + (size_t)ui * UNIT_STRIDE;
    static const int offs[3] = {0xdc, 0x160, 0x1a8};
    static const int cnts[3] = {11, 6, 4};
    int r, i;

    for (r = 0; r < 3; r++) {
        for (i = 0; i < cnts[r]; i++) {
            const unsigned char *b = u + offs[r] + i * 0xc;
            int act = b[0];
            int tim = *(const int *)(const void *)(b + 4);
            int tot = *(const int *)(const void *)(b + 8);

            if (act != 0 || tim != -1 || tot != 0)
                emit("B%d,%d,%d,%d,%d,%d;", ui, offs[r], i, act, tim, tot);
        }
    }
}

static void dump_state(int flags)
{
    static const int unit_slots[4] = {5, 6, 7, 0x85};
    int i;

    emit("ft=");
    if (flags & 1)
        dump_regions(0);
    if (flags & 4) {
        for (i = 0; i < 4; i++)
            dump_regions(unit_slots[i]);
    }
    if (flags & 2)
        emit("RB%u,%u,%u,%u;", rb_cells[0], rb_cells[1], rb_cells[2],
             rb_cells[3]);
}

int main(int argc, char **argv)
{
    int st_flags = 0;

    if (argc < 2)
        return 2;
    setup_tables();
    setup_env();
    g_env.effect_total_frame = h_eff_frames;
    g_env.create_effect_object = h_create_effect;
    g_env.grp_draw_sub_image = h_draw_sub;
    eff_frames = 0x21;

    memset(&g_rb, 0, sizeof g_rb);
    g_rb.ud = NULL;
    g_rb.jni_create_bitmap_image = h_jni;
    g_rb.gl_make_texture = h_make_tex;
    g_rb.gl_destroy_texture = h_destroy_tex;
    g_rb.gen_framebuffers = h_gen_fb;
    g_rb.bind_framebuffer = h_bind_fb;
    g_rb.gen_renderbuffers = h_gen_rb;
    g_rb.bind_renderbuffer = h_bind_rb;
    g_rb.framebuffer_texture2d = h_fb_tex;
    g_rb.check_framebuffer_status = h_check_status;
    g_rb.delete_renderbuffers = h_del_rb;
    g_rb.delete_framebuffers = h_del_fb;
    g_rb.gl_clear = h_clear;
    g_rb.log_print = h_log;
    g_rb.set_current_buffer = h_set_cur;

    if (strcmp(argv[1], "init") == 0) {
        memset(UNITS, 0xcd, 0x220);  /* basura en las 3 regiones */
        combat_init_unit_use_buff(UNITS);
        combat_init_unit_use_summon(UNITS);
        combat_init_unit_affected_buff(UNITS);
        st_flags = 1;
    } else if (strcmp(argv[1], "sab") == 0 && argc >= 7) {
        unsigned char *tgt = UNITS + 6 * UNIT_STRIDE;
        unsigned char *caster = argi(argv[3]) ? UNITS + 5 * UNIT_STRIDE
                                              : UNITS + 7 * UNIT_STRIDE;

        tgt[0x92] = (unsigned char)argi(argv[4]);
        tgt[0x94] = (unsigned char)argi(argv[5]);
        tgt[0x97] = (unsigned char)argi(argv[6]);
        combat_set_skill_affected_buff_env(&g_env, &g_benv, caster, tgt,
                                       argi(argv[2]));
        st_flags = 4;
    } else if (strcmp(argv[1], "saa") == 0 && argc >= 10) {
        unsigned char *u = UNITS + 5 * UNIT_STRIDE;
        unsigned char *rec = HIT + (size_t)argi(argv[2]) * HIT_STRIDE;

        rec[6] = (unsigned char)(argi(argv[3]) & 0xff);
        rec[7] = (unsigned char)((argi(argv[3]) >> 8) & 0xff);
        rec[8] = (unsigned char)argi(argv[4]);
        rec[0xa] = (unsigned char)(argi(argv[5]) & 0xff);
        rec[0xb] = (unsigned char)((argi(argv[5]) >> 8) & 0xff);
        rec[0xc] = (unsigned char)(argi(argv[6]) & 0xff);
        rec[0xd] = (unsigned char)((argi(argv[6]) >> 8) & 0xff);
        rec[0xe] = (unsigned char)(argi(argv[7]) & 0xff);
        rec[0xf] = (unsigned char)((argi(argv[7]) >> 8) & 0xff);
        u[0x97] = (unsigned char)argi(argv[8]);
        u[0xa6] = (unsigned char)argi(argv[9]);
        combat_set_skill_all_affected_buff(&g_env, &g_benv, u,
                                           argi(argv[2]));
        st_flags = 4;
    } else if (strcmp(argv[1], "sb") == 0 && argc >= 6) {
        int skill = argi(argv[4]);

        SKILL[skill * SKILL_STRIDE] = (unsigned char)argi(argv[2]);
        SKILL[skill * SKILL_STRIDE + 4] = (unsigned char)argi(argv[3]);
        g_env.leader_idx = argi(argv[5]) ? 5 : 6;
        combat_set_skill_buff(&g_env, &g_benv, UNITS + 5 * UNIT_STRIDE,
                              skill);
        st_flags = 4;
    } else if (strcmp(argv[1], "gpab") == 0 && argc >= 5) {
        unsigned char *u = UNITS + 5 * UNIT_STRIDE;
        int hp = argi(argv[4]);

        u[0xdc] = 1;              /* buffs activos tipo 2 (slots 0 y 3) */
        u[0xdc + 3 * 0xc] = 1;
        *(int *)(void *)(u + 0x1c) = hp;
        g_env.leader_idx = argi(argv[3]) ? 5 : 6;
        printf("ret=%d\n",
               combat_get_plus_ability_by_buf_env(&g_env, &g_benv, u,
                                              argi(argv[2])));
        st_flags = 0;
    } else if (strcmp(argv[1], "heroicon") == 0) {
        combat_draw_hero_buff_icon(&g_env, UNITS + 5 * UNIT_STRIDE, 0);
        st_flags = 4;
    } else if (strcmp(argv[1], "monicon") == 0 && argc >= 4) {
        unsigned char *u = UNITS + 6 * UNIT_STRIDE;
        static const int aidx[4] = {2, 1, 3, 0};
        int k;

        u[0xdc] = 1;              /* buffs tipo 2 activos (slots 0 y 1) */
        u[0xdc + 0xc] = 1;
        u[0x160] = 1;             /* buff tipo 1 activo (slot 0) */
        for (k = 0; k < 4; k++)   /* buffs afectados 0x37..0x3a */
            u[0x1a8 + 0xc * aidx[k]] = 1;
        g_env.field_scroll_x = argi(argv[2]);
        g_env.field_scroll_y = argi(argv[3]);
        combat_draw_monster_buff_icon(&g_env, u);
        st_flags = 4;
    } else if (strcmp(argv[1], "summon") == 0 && argc >= 8) {
        unsigned char *rec = HIT + 0x3f6;   /* offset fijo del asm, NO
                                             * 85*0x12 (errata §11.2) */
        int total = argi(argv[7]);

        rec[0] = (unsigned char)(argi(argv[2]) & 0xff);
        rec[1] = (unsigned char)((argi(argv[2]) >> 8) & 0xff);
        rec[2] = (unsigned char)(argi(argv[3]) & 0xff);
        rec[3] = (unsigned char)((argi(argv[3]) >> 8) & 0xff);
        rec[4] = (unsigned char)(argi(argv[4]) & 0xff);
        rec[5] = (unsigned char)((argi(argv[4]) >> 8) & 0xff);
        rec[6] = (unsigned char)(argi(argv[5]) & 0xff);
        rec[7] = (unsigned char)((argi(argv[5]) >> 8) & 0xff);
        rec[8] = (unsigned char)(argi(argv[6]) & 0xff);
        rec[9] = (unsigned char)((argi(argv[6]) >> 8) & 0xff);
        combat_set_summon_buff(&g_env, &g_benv, total);
        st_flags = 4;
    } else if (strcmp(argv[1], "render") == 0 && argc >= 3) {
        int mode = atoi(argv[2]);
        int cell = 0x77;
        void *inner = &cell;
        void *obj = &inner;

        rb_cells[0] = g_rb.back_render = 0x11;
        rb_cells[1] = g_rb.back_frame = 0x22;
        rb_cells[2] = g_rb.temp_render = 0x33;
        rb_cells[3] = g_rb.temp_frame = 0x44;
        switch (mode) {
        case 0:
            boot_create_back_buffer(&g_rb, obj, 480, 320);
            break;
        case 1:
            status_fail = 1;
            boot_create_back_buffer(&g_rb, obj, 480, 320);
            status_fail = 0;
            break;
        case 2:
            boot_delete_back_buffer(&g_rb, 1);
            break;
        case 3:
            boot_delete_temp_buffer(&g_rb, 1);
            break;
        case 4:
            boot_delete_back_buffer(&g_rb, 1);
            boot_delete_temp_buffer(&g_rb, 1);
            break;
        case 5:
            boot_delete_back_buffer(&g_rb, 0);
            break;
        default:
            return 2;
        }
        rb_cells[0] = g_rb.back_render;
        rb_cells[1] = g_rb.back_frame;
        rb_cells[2] = g_rb.temp_render;
        rb_cells[3] = g_rb.temp_frame;
        st_flags = 2;
    } else {
        return 2;
    }

    dump_state(st_flags);
    printf("inv=%s\n", LOG);
    return 0;
}
