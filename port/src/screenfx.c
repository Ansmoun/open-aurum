/* screenfx.c — fundidos de pantalla + shake (ver screenfx.h). */
#include "screenfx.h"

void screenfx_set(ScreenFx *m, int tipo, int modo, int color, int nivel,
                  int duracion)
{
    m->st[3] = nivel;                    /* 0x6790c str r3,[r4,#0xc] */
    m->st[4] = -1;                       /* 0x6790e-12 rsbs/str */
    m->st[5] = duracion;                 /* 0x67914 ldr [sp,#8]; 0x6791c */
    m->st[0] = tipo;                     /* 0x67916 */
    m->st[1] = modo & 0xff;              /* 0x67918 strb */
    m->st[2] = color;                    /* 0x6791a */
}

int *screenfx_state(ScreenFx *m)
{
    return m->st;                        /* 0x67924-2a: devuelve S */
}

void screenfx_update(ScreenFx *m)
{
    int cont;                            /* r4 */
    int tipo;                            /* r1 */

    m->reset_a = 0;                      /* 0x6793a str r2,[r3] */
    m->reset_b = 0;                      /* 0x67942 */

    tipo = m->st[0];                     /* 0x6794a ldr r1,[r3] */
    if (tipo < 0)
        return;                          /* 0x6794c-e cmp/blt */

    cont = m->st[4] + 1;                 /* 0x67950-4 ldr/adds/str */
    m->st[4] = cont;

    if (tipo == 1) {                     /* 0x67956-8 cmp/beq */
        int n = m->st[3];                /* 0x67960 ldr r0,[r3,#0xc] */

        if (n > 0xcd)
            m->st[3] = 0xff;             /* 0x67964-6 bgt; r1=0xff */
        else if (n + 0x32 < 0)
            m->st[3] = 0;                /* 0x6796c-e blt; r1=0 */
        else
            m->st[3] = n + 0x32;         /* 0x67970-2 */
    } else if (tipo == 2) {              /* 0x6795a-c bne/b */
        int n = m->st[3];                /* 0x67976 */

        if (n > 0x131)                   /* 0x6797c-e; literal @0x679a8 */
            m->st[3] = 0xff;
        else if (n <= 0x31)              /* 0x67982-4 ble; r1=0 */
            m->st[3] = 0;
        else
            m->st[3] = n - 0x32;         /* 0x67986-8 */
    }

    if (cont < m->st[5])                 /* 0x6798c-90 cmp/blt */
        return;
    m->st[0] = -1;                       /* 0x67992-6 mvn/str */
}

void screenfx_draw_back(ScreenFx *m)
{
    int c16;                             /* r6 */
    int modo;                            /* r5 = byte S[1] */

    c16 = m->grp_get16bitcolor();        /* 0x679ae bl 0x69218 */
    ++m->get16_count;

    if (m->st[0] < 0)                    /* 0x679ba-c cmp/blt */
        return;
    modo = m->st[1] & 0xff;              /* 0x679c0 ldrb */
    if (modo != 0)                       /* 0x679c2-4 cmp/bne */
        return;

    m->grp_set_color((unsigned)m->st[2]); /* 0x679c8 bl 0x69228 */
    ++m->color_count;
    m->grp_set_alpha(m->st[3]);          /* 0x679ce bl 0x69230 */
    ++m->alpha_count;
    m->grp_fill_box(modo, modo, *m->g_screen_w, *m->g_screen_h,
                    modo, modo);         /* 0x679ea bl 0x69370; r5=0 */
    ++m->fill_count;
    m->grp_set16bitcolor(c16);           /* 0x679f0 bl 0x69208 */
    ++m->set16_count;
}

void screenfx_draw_front(ScreenFx *m)
{
    int c16;                             /* r5 */
    int modo;                            /* r3 = byte S[1] */
    int zero = 0;                        /* r1 = 0 @0x67a2c */

    c16 = m->grp_get16bitcolor();        /* 0x67a06 bl 0x69218 */
    ++m->get16_count;

    if (m->st[0] < 0)                    /* 0x67a12-4 cmp/blt */
        return;
    modo = m->st[1] & 0xff;              /* 0x67a18 ldrb */
    if (modo == 0)                       /* 0x67a1a-c cmp/beq */
        return;

    m->grp_set_color((unsigned)m->st[2]); /* 0x67a20 bl 0x69228 */
    ++m->color_count;
    m->grp_set_alpha(m->st[3]);          /* 0x67a26 bl 0x69230 */
    ++m->alpha_count;
    m->grp_fill_box(zero, zero, *m->g_screen_w, *m->g_screen_h,
                    zero, zero);         /* 0x67a42 bl 0x69370 */
    ++m->fill_count;
    m->grp_set16bitcolor(c16);           /* 0x67a48 bl 0x69208 */
    ++m->set16_count;
}

void screenfx_update_shake(ScreenFx *m)
{
    short cnt = (short)m->shake_cnt;     /* 0x48fae ldrh + 0x48fb4-6 sxth */

    if (cnt > 0) {                       /* 0x48fbc-e cmp/ble */
        m->shake_cnt = (unsigned short)(m->shake_cnt - 1); /* 0x48fc0-4 */
        m->shake_flag = 0;               /* 0x48fc6 strb */
    }

    if (m->shake_flag == 0)              /* 0x48fc8-c ldrb/cmp/beq */
        return;

    m->shake_trig = (unsigned char)(m->shake_trig - 1); /* 0x48fd4-dc */
    if ((signed char)m->shake_trig >= 0) /* 0x48fde-e0 lsls/bpl */
        return;

    m->shake_flag = 0;                   /* 0x48fe2-4 */
    m->shake_cnt = 0x1e;                 /* 0x48fe6-8 strh 30 */
}
