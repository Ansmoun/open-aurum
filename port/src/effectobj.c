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
        d->draw_laser_effect((int)img, frame);
        return;
    case 0xba:
        d->draw_boss_skill_laser(obj);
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
