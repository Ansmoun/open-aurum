/* effectobj.c: PORT 1:1 de fcn.0006776c (ELF 0x6776c..0x678e2),
 * dispatcher de dibujo de effect objects. Ver effectobj.h. Cada bloque
 * cita la insn ELF de origen. */

#include "effectobj.h"

#include <string.h>

void effectobj_draw(const EffectObjDraw *d, void *obj)
{
    uint8_t *o = (uint8_t *)obj;
    int32_t tipo;
    int8_t dir5;
    int dir;
    int32_t total;
    int32_t frame;
    int32_t f;
    uint32_t action;
    const uint32_t *as;
    const uint32_t *is;
    int32_t is_id;
    int32_t img_id;
    uint32_t img;
    int32_t flip_type;
    int flip_arg;
    int flag;
    int32_t scale;
    int32_t alpha;

    /* 0x6776e-0x6779c: dir = getMiniDirectionOld((s8)obj[5]); si el
     * byte es impar (bit0, lsls #0x1f; bpl) se re-llama con la dir
     * ajustada: (s8)obj[5]==7 -> 0; si no (u8)(obj[5]+1) sign-ext. */
    memcpy(&tipo, o + 0, 4);
    dir5 = (int8_t)o[5];
    dir = d->mini_dir(dir5);
    if (o[5] & 1) {
        int arg = (dir5 == 7) ? 0 : (int8_t)(uint8_t)(dir5 + 1);

        dir = d->mini_dir(arg);
    }

    /* 0x677a0-0x677b4: total = total_table[tipo];
     * (q, f) = idivmod(frame, total) — frame = obj[0x24]. */
    memcpy(&frame, o + 0x24, 4);
    memcpy(&total, d->total_table + tipo, 4);
    if (total != 0) {                       /* desviación (1): div/0 */
        f = frame % total;                  /* __aeabi_idivmod trunc */
    } else {
        f = 0;
    }

    /* 0x677b8-0x677d2: action = anim[tipo*0x50 + dir*0x14 + f]. */
    memcpy(&action, d->anim_table + tipo * 0x50 + dir * 0x14 + f, 4);

    /* 0x677d4-0x677f2: as = &action[action*0x14 + tipo*0x1E0] (bytes);
     * +0 id ImageSet, +4 flipType (-> sp+0x1c), +8 alpha, +0xc scale,
     * +0x10 selector. */
    as = (const uint32_t *)((const uint8_t *)d->action_table
                            + (int32_t)action * 0x14 + tipo * 0x1e0);
    memcpy(&flip_type, as + 1, 4);
    memcpy(&alpha, as + 2, 4);
    memcpy(&scale, as + 3, 4);
    memcpy(&is_id, as + 0, 4);

    /* 0x677f2-0x6780a: selector -> (flag sp+8, flip sp+0x18):
     * 0 -> (1, 0); 2 -> (0, 7); otro -> (0, 0). Son valores SEPARADOS
     * de flip_type (sp+0x1c): flip va al DrawImageEX, flip_type a
     * SetFlipType. */
    {
        int32_t sel;

        memcpy(&sel, as + 4, 4);
        flag = 1;
        if (sel == 0) {
            flip_arg = 0;
        } else if (sel == 2) {
            flag = 0;
            flip_arg = 7;
        } else {
            flag = 0;
            flip_arg = 0;
        }
    }

    /* 0x6780c-0x67840: is = &iset[is_id*0xc + tipo*0x120] (bytes);
     * obj[0x14] = obj[0xc] + is[+4] - *camx;
     * obj[0x18] = obj[0x10] + is[+8] - *camy. */
    is = (const uint32_t *)((const uint8_t *)d->iset_table
                            + is_id * 0xc + tipo * 0x120);
    {
        int32_t ox, oy, x, y, cx, cy;

        memcpy(&ox, (const uint8_t *)is + 4, 4);
        memcpy(&oy, (const uint8_t *)is + 8, 4);
        memcpy(&x, o + 0xc, 4);
        memcpy(&y, o + 0x10, 4);
        memcpy(&cx, d->camera_x, 4);
        memcpy(&cy, d->camera_y, 4);
        x += ox;
        x -= cx;
        memcpy(o + 0x14, &x, 4);
        y += oy;
        y -= cy;
        memcpy(o + 0x18, &y, 4);
    }

    /* 0x6781c-0x6784e: img id = is[+0] (sp+0x14);
     * img = image_table[is[+0]]; si 0 -> return (0x678e0) SIN dibujar
     * (las posiciones ya quedaron escritas). */
    memcpy(&img_id, is, 4);
    memcpy(&img, d->image_table + img_id, 4);
    if (img == 0)
        return;

    /* 0x67850-0x678a0: switch por tipo -> draws especiales. */
    switch (tipo) {
    case 0x62:
        effectobj_draw_red_rush_beam(d, (int)img, dir);
        return;
    case 0x8a:
        effectobj_draw_yellow_focus_beam(d, obj, (int)img);
        return;
    case 0xb9:
        effectobj_draw_laser_effect(d, (int)img, frame);
        return;
    case 0xba:
        effectobj_draw_boss_skill_laser(d, obj, (int)img);
        return;
    case 0xc5:
        effectobj_draw_boss_canon_beam(d, obj, (int)img);
        return;
    case 0xca:
        effectobj_draw_boss_marduk_beam(d, obj, (int)img);
        return;
    default:
        break;
    }

    /* 0x678a2-0x678b0: SetAlpha(((alpha*255)/10) ^ 0xff) — mul 32 bit
     * con wrap (lsls #8 + subs), div firmada por __divsi3. */
    alpha = (int32_t)((uint32_t)alpha * 255u);
    alpha = alpha / 10;
    d->set_alpha(alpha ^ 0xff);

    /* 0x678b4-0x678be: scale > 0xa -> scale = 0xa - scale (QUIRK:
     * negativa); SetScale. */
    if (scale > 0xa)
        scale = 0xa - scale;
    d->set_scale(scale);

    /* 0x678c2-0x678c4: SetFlipType(as[+4]) (sp+0x1c). */
    d->set_flip_type(flip_type);

    /* 0x678c8-0x678dc: DrawImageEX(img, obj[0x14], obj[0x18], 0,
     * flip (sp+0x18), flag (sp+8)). */
    {
        int x, y;

        memcpy(&x, o + 0x14, 4);
        memcpy(&y, o + 0x18, 4);
        d->draw_image_ex((int)img, x, y, 0, flip_arg, flag);
    }
}

/* ---- B-M5.6: beams con estela (port 1:1) ---- */

/* Cola comun de 0x67190 (0x67206-0x67252): SetAlpha(a); limite =
 * y - c4; GRP_DrawImage 0x6964a(img, x, y, 7, sp0=1); bucle i<limite
 * con SetAlpha y GRP_DrawSubImage 0x69618(x, y_desc, c7, 1, sp0=img,
 * sp4=0, sp8=0, spC=1, sp10=1), y de limite-1 a 0 (0x67248-4e: el
 * subs r5,#1 ocurre ANTES del cuerpo). */
static void beam_tail(const EffectObjDraw *d, int img, int x, int y,
                      int a, int c4, int c7)
{
    int lim;
    int i;

    d->set_alpha(a);                            /* 0x67206-08 */
    lim = y - c4;                               /* 0x6720e */
    d->draw_image(img, x, y, 7, 1);             /* 0x6964a @0x6721a */
    for (i = 0; i < lim; i++) {
        d->set_alpha(a);                        /* 0x67226-28 */
        d->draw_sub_image(x, lim - 1 - i, c7, 1, img, 0, 0, 1, 1);
    }                                           /* 0x69618 @0x67242 */
}

/* drawRedRushBeam 0x67158-0x67186: (img, dir) desde el dispatcher.
 * dir bit0 -> GRP_SetFlipType(3) 0x692a0; DrawImageEX 0x69736(img,
 * *(0x79210), *(0x79214), 4, sp0=7, sp4=1) (lits 0x120ac/0x120ae
 * verificados). */
void effectobj_draw_red_rush_beam(const EffectObjDraw *d, int img,
                                  int dir)
{
    if (dir & 1)                                /* tst r1, #1 @0x6716a */
        d->set_flip_type(3);
    d->draw_image_ex(img, *d->screen_w, *d->screen_h, 4, 7, 1);
}

/* drawYellowFocusBeam 0x67190-0x67252: (obj, img). Tabla de tipos
 * *(0x79490) (lit 0x122f0 verificado): t0/t1 = s8 en [obj5*2],
 * [obj5*2+1]; x/y = base + 0x3c*t − camara (slots 0x79468/0x7946c,
 * lits 0x122b4/0x122a0). Switch obj[0x24] via case_uqi 0x6e990:
 * 0 → y+=0xf, a=0xff, c4=0x60, c7=0x52; 1 → y+=6, 0xff, 6, 0x12;
 * 2 → y+=0x25, 0xff, 0x5a, 0xca; 3 → y+=0x25, 0x7d, 0x5a, 0xca;
 * default → 0,0,0. */
void effectobj_draw_yellow_focus_beam(const EffectObjDraw *d,
                                      void *obj, int img)
{
    uint8_t *o = (uint8_t *)obj;
    int idx = (int8_t)o[5];
    int t0 = d->focus_type_table[idx * 2];
    int t1 = d->focus_type_table[idx * 2 + 1];
    int32_t xo, yo, x, y, fr;
    int a, c4, c7;

    memcpy(&xo, o + 0xc, 4);
    memcpy(&yo, o + 0x10, 4);
    memcpy(&fr, o + 0x24, 4);
    x = xo + 0x3c * t0 - *d->camera_x;
    y = yo + 0x3c * t1 - *d->camera_y;
    switch (fr) {
    case 0:
        y += 0xf; a = 0xff; c4 = 0x60; c7 = 0x52;
        break;
    case 1:
        y += 6; a = 0xff; c4 = 6; c7 = 0x12;
        break;
    case 2:
        y += 0x25; a = 0xff; c4 = 0x5a; c7 = 0xca;
        break;
    case 3:
        y += 0x25; a = 0x7d; c4 = 0x5a; c7 = 0xca;
        break;
    default:
        a = 0; c4 = 0; c7 = 0;
        break;
    }
    beam_tail(d, img, x, y, a, c4, c7);
}

/* drawBossCanonBeam 0x67628-0x676b2: (obj, img). SIN tabla de tipos:
 * x/y = base − camara (lits 0x11e34/0x11e28 verificados). Switch
 * cadena cmp explicita: 0 → y+=0xf, c4=0x60, c7=0x52; 1,2 → y+=6,
 * 6, 0x12; resto → 0,0. SetAlpha SIEMPRE 0xff (0x6766a/0x67688). */
void effectobj_draw_boss_canon_beam(const EffectObjDraw *d,
                                    void *obj, int img)
{
    uint8_t *o = (uint8_t *)obj;
    int32_t xo, yo, x, y, fr;
    int c4, c7;

    memcpy(&xo, o + 0xc, 4);
    memcpy(&yo, o + 0x10, 4);
    memcpy(&fr, o + 0x24, 4);
    x = xo - *d->camera_x;
    y = yo - *d->camera_y;
    if (fr == 0) {
        y += 0xf; c4 = 0x60; c7 = 0x52;
    } else if (fr == 1 || fr == 2) {
        y += 6; c4 = 6; c7 = 0x12;
    } else {
        c4 = 0; c7 = 0;
    }
    beam_tail(d, img, x, y, 0xff, c4, c7);
}

/* drawBossMardukBeam 0x676bc-0x67760: (obj, img). CORRECCIÓN a §1.11
 * de contract_combate.md: NO lee tabla de tipos ninguna — x/y
 * relativos DIRECTOS (base − camara, lits 0x11da0/0x11d92
 * verificados), igual que Canon; el switch/constantes SÍ son los de
 * YellowFocus (mismo case_uqi 0x6e990 con 0x0f/0x60/0xff/0x52,
 * 0x06/6/0xff/0x12, 0x25/0x5a/0xff|0x7d/0xca, default 0). */
void effectobj_draw_boss_marduk_beam(const EffectObjDraw *d,
                                     void *obj, int img)
{
    uint8_t *o = (uint8_t *)obj;
    int32_t xo, yo, x, y, fr;
    int a, c4, c7;

    memcpy(&xo, o + 0xc, 4);
    memcpy(&yo, o + 0x10, 4);
    memcpy(&fr, o + 0x24, 4);
    x = xo - *d->camera_x;
    y = yo - *d->camera_y;
    switch (fr) {
    case 0:
        y += 0xf; a = 0xff; c4 = 0x60; c7 = 0x52;
        break;
    case 1:
        y += 6; a = 0xff; c4 = 6; c7 = 0x12;
        break;
    case 2:
        y += 0x25; a = 0xff; c4 = 0x5a; c7 = 0xca;
        break;
    case 3:
        y += 0x25; a = 0x7d; c4 = 0x5a; c7 = 0xca;
        break;
    default:
        a = 0; c4 = 0; c7 = 0;
        break;
    }
    beam_tail(d, img, x, y, a, c4, c7);
}

/* ---- B-M5.7: drawLaser (port 1:1) ---- */

/* drawLaser 0x67260-0x673da: (img r0, x1 r1, y1 r2, x2 r3, y2 sp+0x48,
 * color_line sp+0x4c, color_seg sp+0x50). Rayo de (x1,y1) a (x2,y2):
 * adx=|x1-x2| (r5 @0x67262-6c), ady=|y1-y2| (r4 @0x67274-7a),
 * flag=(y1>y2)?-1:1 (0x6727c-84: sign(y1-y2) con el idioma
 * subs/asr; 1|-1=-1, 1|0=1). SetColor(color_seg) @0x6728c.
 *
 * Eje mayor en pasos de 1, el otro por __divsi3 acumulado (Bresenham
 * por division): si adx>ady (0x67294) itera adx veces con
 * x=x1+i, y=y1+flag*(i*ady/adx); si no (0x67330) itera ady veces con
 * y=y1+flag*i, x=x1+(i*adx)/ady — QUIRK: x SOLO crece desde x1
 * (adds r0,r6,r0 con cociente >=0), el binario no dibuja hacia -x.
 * decideRunByRandomRate(100) (r0=0x64 @0x67290/0x67330) elige el
 * trazo: con rate=100 devuelve SIEMPRE 1 (100%100==0 -> rand%(100/100)
 * ==0), asi que el trazo fino (GRP_DrawSubImage) es codigo muerto
 * para este caller; queda portado 1:1 para otros rates.
 * Cierre @0x673c0: SetAlpha(100), SetColor(color_line),
 * DrawLine(x1,y1,x2,y2). El bucle de la rama ady>=adx entra por la
 * cola (cmp i,ady ANTES del cuerpo, b 0x673b6/0x6737a), asi que con
 * ady==0 no itera ni divide (sin div-by-zero). */
void effectobj_draw_laser(const EffectObjDraw *d, int img, int x1, int y1,
                          int x2, int y2, int color_line, int color_seg)
{
    int dxs = x1 - x2;                       /* 0x67262 */
    int dys = y1 - y2;                       /* 0x67274 */
    int adx, ady, flag, thick, i, acc;

    adx = (dxs + (dxs >> 31)) ^ (dxs >> 31); /* 0x67266-6c */
    ady = (dys + (dys >> 31)) ^ (dys >> 31); /* 0x67276-7a */
    flag = (y1 > y2) ? -1 : 1;               /* 0x6727c-84 */
    d->set_color((uint32_t)color_seg);       /* 0x69228 @0x6728c */

    if (adx > ady) {                         /* ble 0x67330 @0x67292-94 */
        thick = d->decide_rate(0x64) != 0;   /* 0x6bb80 @0x67296 */
        acc = 0;                             /* 0x672a0/0x672ea */
        for (i = 0; i < adx; i++) {          /* cmp i,adx @0x672e4 */
            int x = x1 + i;                  /* 0x672ac/0x672f4 */
            int y = y1 + flag * (acc / adx); /* __divsi3 0x6e9b8 */

            if (thick)                       /* 0x69668 @0x672d4 */
                d->draw_sub_image_ex(x, y, 1, 0x10, img, 0, 1, 3, 7, 1);
            else                             /* 0x69618 @0x6731a */
                d->draw_sub_image(x, y, 1, 0xc, img, 1, 2, 4, 1);
            acc = (int)((uint32_t)acc + (uint32_t)ady);  /* 0x672e2 */
        }
    } else {
        thick = d->decide_rate(0x64) != 0;   /* 0x6bb80 @0x67330 */
        /* Entrada por la cola (b 0x673b6/0x6737a) con r0=0: el
         * cociente del cuerpo i es el acumulador REZAGADO una
         * iteracion (r0 se carga en la fase de update), i.e. i*adx
         * con wrap 32 bit (adds sucesivos). */
        acc = 0;
        for (i = 0; i < ady; i++) {          /* cmp i,ady @0x673bc */
            int x = x1 + acc / ady;          /* QUIRK: x SOLO crece */
            int y = y1 + flag * i;           /* 0x67376/0x673b2 */

            if (thick)                       /* 0x69668 @0x67366 */
                d->draw_sub_image_ex(x, y, 0x10, 1, img, 0, 0, 4, 7, 1);
            else                             /* 0x69618 @0x673a2 */
                d->draw_sub_image(x, y, 0xc, 1, img, 1, 1, 4, 1);
            acc = (int)((uint32_t)acc + (uint32_t)adx);  /* 0x67378 */
        }
    }

    d->set_alpha(100);                       /* 0x69230 @0x673c2, r0=0x64 */
    d->set_color((uint32_t)color_line);      /* 0x69228 @0x673c8 */
    d->draw_line(x1, y1, x2, y2);            /* 0x69368 @0x673d4 */
}

/* ---- B-M5.8: drawLaserEffect y drawBossSkillLaser (port 1:1) ---- */

/* drawLaserEffect 0x673dc-0x67554: (img r0 -> r6, frame r1). Pool:
 * ancla 0x79eb4 (lit 0x12acc @0x67558 + pc 0x673e8), slot Y
 * *(0x79200) (off -0xcb4, lit @0x6755c), slot X *(0x791f8)
 * (off -0xcbc, lit @0x67564). r5 = lit 0xffffff @0x67560 =
 * color_line de TODAS las llamadas; r7 = 0xff<<16 = 0xff0000
 * (@0x673f2-96) = color_seg de los casos 0-3.
 * Switch por frame: cmp #3 + bhi 0x674e6 (default); 0..3 via
 * case_uqi 0x6e990 (r0=frame), tabla s8 @0x673fc = 02 15 40 40 ->
 * case 0 -> 0x67400, 1 -> 0x67426, 2 y 3 -> 0x6747c (COMPARTIDO).
 * Llamadas a drawLaser 0x67260 (x1, y1, x2, y2; sp[0]=y2):
 *   caso 0 (2 rayos):  (0,0x3c,0x32,0) (0x67410);
 *                      (0,0x1e,0x69,V) (b 0x6754e @0x67424)
 *   caso 1 (4):        + (0,0x10e,W,0xdc) (0x67466, W=**(0x791f8));
 *                      (0x5a,V,0xa0,0) (b 0x6754e @0x6747a; r2=[r4]=V)
 *   casos 2/3 (5):     + (0,0x6e,W,0x122) (b 0x67548 @0x674e4:
 *                      r1=0/r2=0x6e en 0x67548-4c, sp[0]=0x122)
 *   default (5, BLANCO): idéntico al 2/3 pero sp[8]=r5=0xffffff
 *                      (0x674f2/0x67506/0x67522/0x67536/0x67546).
 * V = *( *(0x79200) ) (r4=[ancla-0xcb4] @0x673ec, [r4] @0x67414/0x6743a/
 * 0x6746c...), W = *( *(0x791f8) ) (@0x67456-5a caso 1; @0x674ac-b2 y
 * re-lectura @0x674d6-d8 caso 2/3; @0x67514-18 default). El dispatcher
 * (0x67880-84) llama con r0=img y r1=[sp+0x10]=frame crudo obj[0x24]. */
void effectobj_draw_laser_effect(const EffectObjDraw *d, int img,
                                 int frame)
{
    const int color_line = 0xffffff;         /* r5, lit @0x67560 */
    const int color_seg = 0xff0000;          /* r7 @0x673f2-96 */
    const int V = **d->laser_y_slot;         /* *(0x79200) */
    const int W = **d->laser_x_slot;         /* *(0x791f8) */

    if ((unsigned)frame > 3) {               /* bhi (sin signo) 0x674e6 */
        const int white = 0xffffff;          /* sp[8] = r5 */

        effectobj_draw_laser(d, img, 0, 0x3c, 0x32, 0, color_line,
                             white);         /* 0x67260 @0x674f4 */
        effectobj_draw_laser(d, img, 0, 0x1e, 0x69, V, color_line,
                             white);         /* @0x67508 */
        effectobj_draw_laser(d, img, 0, 0x10e, W, 0xdc, color_line,
                             white);         /* @0x67524 */
        effectobj_draw_laser(d, img, 0x5a, V, 0xa0, 0, color_line,
                             white);         /* @0x67538 */
        effectobj_draw_laser(d, img, 0, 0x6e, W, 0x122, color_line,
                             white);         /* b 0x67548 @0x67546 */
        return;
    }
    switch (frame) {                         /* case_uqi @0x673f8 */
    case 0:                                  /* 0x67400 */
        effectobj_draw_laser(d, img, 0, 0x3c, 0x32, 0, color_line,
                             color_seg);     /* @0x67410 */
        effectobj_draw_laser(d, img, 0, 0x1e, 0x69, V, color_line,
                             color_seg);     /* b 0x6754e @0x67424 */
        break;
    case 1:                                  /* 0x67426 */
        effectobj_draw_laser(d, img, 0, 0x3c, 0x32, 0, color_line,
                             color_seg);     /* @0x67436 */
        effectobj_draw_laser(d, img, 0, 0x1e, 0x69, V, color_line,
                             color_seg);     /* @0x6744a */
        effectobj_draw_laser(d, img, 0, 0x10e, W, 0xdc, color_line,
                             color_seg);     /* @0x67466 */
        effectobj_draw_laser(d, img, 0x5a, V, 0xa0, 0, color_line,
                             color_seg);     /* b 0x6754e @0x6747a */
        break;
    case 2:                                  /* 0x6747c (también case 3) */
    case 3:
        effectobj_draw_laser(d, img, 0, 0x3c, 0x32, 0, color_line,
                             color_seg);     /* @0x6748c */
        effectobj_draw_laser(d, img, 0, 0x1e, 0x69, V, color_line,
                             color_seg);     /* @0x674a0 */
        effectobj_draw_laser(d, img, 0, 0x10e, W, 0xdc, color_line,
                             color_seg);     /* @0x674be */
        effectobj_draw_laser(d, img, 0x5a, V, 0xa0, 0, color_line,
                             color_seg);     /* @0x674d2 */
        effectobj_draw_laser(d, img, 0, 0x6e, W, 0x122, color_line,
                             color_seg);     /* b 0x67548 @0x674e4 */
        break;
    }
}

/* drawBossSkillLaser 0x67568-0x67616: (obj r0, img r1 -> r6; el
 * dispatcher @0x6788a-8c pasa r1 vivo con el handle del pool, verificado
 * en 0x6784a). Lee obj[+0x1c] (r3), obj[+0xc] (r1), obj[+0x10] (r7),
 * obj[+0x20] (sp+0x1c). A = **(0x79468) (lits 0x11ef2 @0x67618 + pc
 * 0x67576), B = **(0x7946c) (lit 0x11ede @0x6761c + pc 0x6758e) — las
 * cámaras; el struct ya guarda el puntero del slot, *camera_x/y = A/B.
 * color_line = lit 0xffffff @0x67620, color_seg = lit 0xffff @0x67624
 * (sp+4/sp+8 en ambas llamadas).
 * Si obj[0x1c] > obj[0xc] (ble 0x675d6 @0x67594-96):
 *   (obj0c-A, obj10-B, obj1c-A-0xa, obj20-B-0x7d)   (bl @0x675be)
 *   (obj0c-A, obj10-B, obj1c-A+0xa, obj20-B-0x7d)   (b 0x67610 @0x675d4)
 * si no:
 *   (obj1c-A-0xa, obj20-B-0x7d, obj0c-A, obj10-B)   (bl @0x675fc)
 *   (obj1c-A+0xa, obj20-B-0x7d, obj0c-A, obj10-B)   (bl @0x67610) */
void effectobj_draw_boss_skill_laser(const EffectObjDraw *d, void *obj,
                                     int img)
{
    uint8_t *o = (uint8_t *)obj;
    int32_t f1c, f0c, f10, f20;
    const int A = *d->camera_x;              /* **(0x79468) */
    const int B = *d->camera_y;              /* **(0x7946c) */
    const int color_line = 0xffffff;         /* lit @0x67620 */
    const int color_seg = 0xffff;            /* lit @0x67624 */

    memcpy(&f1c, o + 0x1c, 4);               /* 0x6756e */
    memcpy(&f0c, o + 0xc, 4);                /* 0x67578 */
    memcpy(&f10, o + 0x10, 4);               /* 0x6757a */
    memcpy(&f20, o + 0x20, 4);               /* 0x6757c */

    if (f1c > f0c) {                         /* cmp/ble @0x67594-96 */
        effectobj_draw_laser(d, img, f0c - A, f10 - B, f1c - A - 0xa,
                             f20 - B - 0x7d, color_line,
                             color_seg);     /* @0x675be */
        effectobj_draw_laser(d, img, f0c - A, f10 - B, f1c - A + 0xa,
                             f20 - B - 0x7d, color_line,
                             color_seg);     /* b 0x67610 @0x675d4 */
    } else {
        effectobj_draw_laser(d, img, f1c - A - 0xa, f20 - B - 0x7d,
                             f0c - A, f10 - B, color_line,
                             color_seg);     /* @0x675fc */
        effectobj_draw_laser(d, img, f1c - A + 0xa, f20 - B - 0x7d,
                             f0c - A, f10 - B, color_line,
                             color_seg);     /* @0x67610 */
    }
}

/* Wrappers de capa (B-M5.9): drawFrontAllEffect 0x68e64 y
 * drawBackAllEffect 0x68ed8. Ver effectobj.h (slots, gates y quirks
 * de flujo con sus insns). */

static int32_t layer_frame(const uint8_t *e)
{
    int32_t frame;

    memcpy(&frame, e + 0x24, 4);
    return frame;
}

void effectobj_draw_front_all(const EffectObjDraw *d, void *const *fx_list,
                              const int32_t *fx_count, void *const *pt_list,
                              const int32_t *pt_count, void *particle_pool,
                              EffectObjParticleDrawFn particle_draw)
{
    int32_t i;
    int32_t n = *fx_count;               /* ldr r3,[r4] @0x68e90 (0x79d94) */

    /* Loop 1 (efectos) 0x68e70-0x68e94: gate rec[4]!=0 (beq @0x68e82)
     * y rec[0x24]>=0 (blt @0x68e88); draw 0x6776c @0x68e8a. */
    for (i = 0; i < n; i++) {
        uint8_t *e = (uint8_t *)fx_list[i];

        if (e == NULL)
            break;                       /* beq 0x68eb6 -> loop 2 (r5=0) */
        if (e[4] == 0)
            continue;                    /* beq 0x68e8e */
        if (layer_frame(e) < 0)
            continue;                    /* blt 0x68e8e */
        effectobj_draw(d, e);            /* bl 0x6776c @0x68e8a */
    }

    /* Loop 2 (partículas) 0x68e9a-0x68ec2: gate rec[8]!=0 (beq
     * @0x68eac); draw 0x68d74 @0x68eae. */
    n = *pt_count;                       /* ldr r4,[pc] @0x68eb8 (0x79dc0) */
    for (i = 0; i < n; i++) {
        uint8_t *p = (uint8_t *)pt_list[i];

        if (p == NULL)
            return;                      /* beq 0x68ec4: pop */
        if (p[8] != 0)
            particle_draw(particle_pool, p);   /* bl 0x68d74 @0x68eae */
    }
}

void effectobj_draw_back_all(const EffectObjDraw *d, void *const *fx_list,
                             const int32_t *fx_count, void *const *pt_list,
                             const int32_t *pt_count, void *particle_pool,
                             EffectObjParticleDrawFn particle_draw,
                             void *screenfx, EffectObjScreenDrawFn screen_draw)
{
    int32_t i;
    int32_t n;

    screen_draw(screenfx);               /* bl 0x679ac @0x68edc */

    /* Loop 1 (efectos) 0x68ee8-0x68f0c: gate rec[4]==0 (bne @0x68efa)
     * y rec[0x24]>=0 (blt @0x68f00); draw 0x6776c @0x68f02. */
    n = *fx_count;                       /* ldr r4,[r4] @0x68f08 (0x79d94) */
    for (i = 0; i < n; i++) {
        uint8_t *e = (uint8_t *)fx_list[i];

        if (e == NULL)
            break;                       /* beq 0x68f2e -> loop 2 (r5=0) */
        if (e[4] != 0)
            continue;                    /* bne 0x68f06 */
        if (layer_frame(e) < 0)
            continue;                    /* blt 0x68f06 */
        effectobj_draw(d, e);            /* bl 0x6776c @0x68f02 */
    }

    /* Loop 2 (partículas) 0x68f12-0x68f3a: gate rec[8]==0 (bne
     * @0x68f24); draw 0x68d74 @0x68f26. */
    n = *pt_count;                       /* ldr r4,[pc] @0x68f30 (0x79dc0) */
    for (i = 0; i < n; i++) {
        uint8_t *p = (uint8_t *)pt_list[i];

        if (p == NULL)
            return;                      /* beq 0x68f3c: pop */
        if (p[8] == 0)
            particle_draw(particle_pool, p);   /* bl 0x68d74 @0x68f26 */
    }
}
