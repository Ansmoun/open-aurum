/* questmenu.c — unidad 3 M3 BRAVO: scroller del libro de quests.
 * questmenu_scroll_update @0x34098, questmenu_delta_calc @0x33e78,
 * questmenu_set_page @0x33fe4 (gemelo de camera_set @0x2b1f4). Detalle de
 * campos en questmenu.h. Tabla: entry = tbl + page*0x1e0 + 0x90, x/y s16
 * en +2/+4. cOtP @0x70d04 reusada de camera.c. */
#include "questmenu.h"

#include "camera.h"

static short rd16(const unsigned char *p)
{
    return (short)(p[0] | (p[1] << 8));
}

static const unsigned char *page_entry(const unsigned char *tbl, int page)
{
    return tbl + page * 0x1e0 + 0x90;
}

/* questmenu_set_page @0x33fe4: gemelo de camera_set. mode 0 -> targets
 * cOtP(a)/cOtP(b) y px/py = targets; mode 1 -> si el mode previo era 2,
 * px/py desde la tabla de la pagina actual; targets cOtP(a)/cOtP(b);
 * mode 2 -> targets = (a,b) y px/py desde la tabla de la pagina b. */
void questmenu_set_page(QuestMenu *m, int mode, int a, int b)
{
    if (mode == 1) {
        if (m->mode == 2) {
            const unsigned char *e = page_entry(m->page_tbl_mode1, m->page);
            m->px = rd16(e + 2);
            m->py = rd16(e + 4);
        }
        m->px_target = (short)camera_ctop(a);
        m->page = (short)camera_ctop(b);
    } else if (mode == 2) {
        const unsigned char *e;

        m->px_target = (short)a;
        m->page = (short)b;
        e = page_entry(m->page_tbl_mode2, b);
        m->px = rd16(e + 2);
        m->py = rd16(e + 4);
    } else if (mode == 0) {
        m->px_target = (short)camera_ctop(a);
        m->page = (short)camera_ctop(b);
        m->px = m->px_target;
        m->py = m->page;
    }
    m->mode = (int8_t)mode;
}

/* questmenu_delta_calc @0x33e78: dadas las deltas dx/dy y los targets
 * tx/ty (s16 @0x519e/0x51a0/0x51a2/0x51a4) calcula paginas y scroll en
 * palabras de 32 bits. Div/mod por 0x12 (18); limites s8 @0x5155/0x5156. */
void questmenu_delta_calc(QuestMenu *m)
{
    int d;

    d = m->dx;
    if (d < 0) {
        m->dx_abs = -d;
        m->x_pages = 0;
    } else {
        m->dx_abs = -(d % 18);
        m->x_pages = d / 18;
    }
    m->tx_pages = m->tx / 18;
    if (m->tx_pages >= m->lim_px)
        m->tx_pages = m->lim_px - 1;

    d = m->dy;
    if (d < 0) {
        m->dy_abs = -d;
        m->y_pages = 0;
    } else {
        m->dy_abs = -(d % 18);
        m->y_pages = d / 18;
    }
    m->ty_pages = m->ty / 18;
    if (m->ty_pages >= m->lim_py)
        m->ty_pages = m->lim_py - 1;

    if (m->x_pages > 4) {
        m->page_x = m->x_pages - 5;
        m->scroll_x = m->dx_abs - 0x5a;
    } else {
        m->page_x = 0;
        m->scroll_x = m->dx_abs - 18 * m->x_pages;
    }
    if (m->y_pages > 0) {
        m->page_y = m->y_pages - 1;
        m->scroll_y = m->dy_abs - 0x12;
    } else {
        m->page_y = 0;
        m->scroll_y = m->dy_abs - 18 * m->y_pages;
    }

    m->bound_x = m->tx_pages + 0x12;
    if (m->bound_x >= m->lim_px)
        m->bound_x = m->lim_px - 1;
    m->bound_y = m->ty_pages + 0x12;
    if (m->bound_y >= m->lim_py)
        m->bound_y = m->lim_py - 1;
}

/* Aproximacion con paso 0x12 y snap si la distancia queda en 0x11: usado
 * por scroll_update (case 1 @0x34188/0x341aa y target -1 @0x34100/0x3413e). */
static short approach(short cur, short target)
{
    short diff;

    if (cur < target) {
        diff = (short)(target - cur);
        if (diff > 0x11)
            return (short)(cur + 0x12);
        return target;
    }
    diff = (short)(cur - target);
    if (diff > 0x11)
        return (short)(cur - 0x12);
    return target;
}

/* questmenu_scroll_update @0x34098: retorna 1 si el scroller quedo
 * asentado (mode != 1, o mode 1 con px/py en destino), 0 si sigue
 * moviendose. Al asentarse con target != -1 resetea mode a 0. */
int questmenu_scroll_update(QuestMenu *m)
{
    const unsigned char *e;
    int target1;
    int target2;
    int val1;
    int val2;
    short a16 = m->lim_x;
    short b16 = m->lim_y;
    int flag;
    int res;

    m->active = 0;
    if (m->mode == 0) {
        m->px = m->px_target;
        m->py = m->page;
    } else if (m->mode == 1) {
        if (m->px_target != -1) {
            m->px = approach(m->px, m->px_target);
            m->py = approach(m->py, m->page);
        } else {
            e = page_entry(m->page_tbl, m->page);
            m->px = approach(m->px, rd16(e + 2));
            m->py = approach(m->py, rd16(e + 4));
            if (m->px == rd16(e + 2) && m->py == rd16(e + 4))
                m->mode = 2;
        }
    } else if (m->mode == 2) {
        e = page_entry(m->page_tbl, m->page);
        m->px = rd16(e + 2);
        m->py = rd16(e + 4);
    }

    target1 = *m->target1;
    target2 = *m->target2;
    m->dx = (short)(unsigned short)(m->px - target1);
    m->dy = (short)(unsigned short)(m->py - target2);

    val1 = *m->add1;
    val2 = *m->add2;
    m->tx = (short)(unsigned short)(m->px + (unsigned short)val1);
    m->ty = (short)(unsigned short)(m->dy + (unsigned short)val2);

    if (m->px < 0)
        m->dx = 0;
    if (m->dy < 0)
        m->dy = 0;

    if ((short)val1 >= a16)
        m->dx = (short)(unsigned short)(a16 - (unsigned short)val1);
    if ((short)val2 >= b16)
        m->dy = (short)(unsigned short)(b16 - (unsigned short)val2);
    if (a16 < val1)
        m->dx = (short)((a16 - val1) >> 1);
    if (b16 < val2)
        m->dy = (short)((b16 - val2) >> 1);

    if (*m->gate != 0) {
        short dxg = m->dx;
        short dyg = m->dy;

        if (!(target1 <= dxg && dxg <= (short)val1 - (short)target1 &&
              target2 <= dyg && dyg <= (short)val2 - (short)target2)) {
            if (*m->ui_flag > 2)
                *m->ui_flag = 2;
        }
        flag = (unsigned short)(int)*m->ui_flag;
        if (*m->sign & 1) {
            m->dx = (short)(unsigned short)(dxg - flag);
            m->dy = (short)(unsigned short)(dyg - flag);
        } else {
            m->dx = (short)(unsigned short)(dxg + flag);
            m->dy = (short)(unsigned short)(dyg + flag);
        }
    }

    m->tx = (short)(unsigned short)(val1 + (unsigned short)m->dx);
    m->ty = (short)(unsigned short)(val2 + (unsigned short)m->dy);
    if (a16 <= m->tx || b16 <= m->ty || m->dx < 0 || m->dy < 0)
        m->active = 1;

    questmenu_delta_calc(m);

    if (m->mode != 1)
        return 1;
    if (m->px_target != -1) {
        if (m->px != m->px_target)
            return 0;
        if (m->py != m->page)
            return 0;
        m->mode = 0;
        return 1;
    }
    e = page_entry(m->page_tbl, m->page);
    if (m->px != rd16(e + 2))
        return 0;
    res = m->py - rd16(e + 4);
    return res == 0;
}

static int div18(int v)
{
    return (short)(v / 18);
}

/* questmenu_tile_check @0x3447c: dada la unidad (tile s16 en +0x92/+0x94)
 * y un indice a la tabla de pares s8, retorna 1 si la celda de quest NO
 * es seleccionable: fuera de rango (res<0 o >= limites s8 @0x5155/0x5156),
 * grid vacio (0xff @arena+0x4728+51*res1+res2+4), marcador 0x7f, o el
 * estado de la quest (u16 @state_tbl+0x1e0*grid+0xa6) != 1. */
int questmenu_tile_check(const unsigned char *arena,
                         const unsigned char *unit, int idx,
                         const unsigned char *pair_tbl,
                         const unsigned char *state_tbl)
{
    short ux = (short)(unit[0x92] | (unit[0x93] << 8));
    short uy = (short)(unit[0x94] | (unit[0x95] << 8));
    int res1;
    int res2;
    int grid;
    int state;

    res1 = div18(ux + 18 * (signed char)pair_tbl[idx * 2]);
    res2 = div18(uy + 18 * (signed char)pair_tbl[idx * 2 + 1]);
    if (res2 < 0)
        return 1;
    if (res1 < 0)
        return 1;
    if (res1 >= (signed char)arena[0x5155])
        return 1;
    if (res2 >= (signed char)arena[0x5156])
        return 1;
    grid = arena[0x4728 + 51 * res1 + res2 + 4];
    if (grid == 0xff)
        return 1;
    if ((signed char)grid == 0x7f)
        return 1;
    state = (short)(state_tbl[0x1e0 * (signed char)grid + 0xa4 + 2] |
                    (state_tbl[0x1e0 * (signed char)grid + 0xa4 + 3] << 8));
    if (state == 2)
        return 1;
    return state == 1;
}

/* questmenu_log_push @0x345dc: escribe un registro de 12 bytes del log de
 * quest (base arena+0x5470, stride 12) en el slot del contador circular
 * u32 @arena+0x5370 (wrap a 0 si pasa de 0x27). Campos u16: +0x5476 = a;
 * +0x5478 = b; +0x547a = b>>8; +0x547c = c; +0x547e = d; +0x5480 = d>>8. */
void questmenu_log_push(unsigned char *arena, int a, int b, int c, int d)
{
    unsigned char *base;
    int idx = *(int *)(arena + 0x5370) + 1;

    *(int *)(arena + 0x5370) = idx;
    if (idx > 0x27) {
        idx = 0;
        *(int *)(arena + 0x5370) = 0;
    }
    base = arena + 12 * idx;
    *(short *)(base + 0x5476) = (short)a;
    *(short *)(base + 0x5478) = (short)b;
    *(short *)(base + 0x547a) = (short)(b >> 8);
    *(short *)(base + 0x547c) = (short)c;
    *(short *)(base + 0x547e) = (short)d;
    *(short *)(base + 0x5480) = (short)(d >> 8);
}

/* questmenu_log_pending @0x34640: 1 si (u32 @0x536c - u32 @0x5370) >= 1
 * (trick subs/sbcs: resta unsigned). */
int questmenu_log_pending(const unsigned char *arena)
{
    unsigned int rd = *(const unsigned int *)(arena + 0x536c);
    unsigned int wr = *(const unsigned int *)(arena + 0x5370);

    return (rd - wr) >= 1u;
}
