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
        d->draw_red_rush_beam((int)img, dir);
        return;
    case 0x8a:
        d->draw_yellow_focus_beam(obj);
        return;
    case 0xb9:
        d->draw_laser_effect((int)img, frame);
        return;
    case 0xba:
        d->draw_boss_skill_laser(obj);
        return;
    case 0xc5:
        d->draw_boss_canon_beam(obj);
        return;
    case 0xca:
        d->draw_boss_marduk_beam(obj);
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
