/* event.c — sistema de eventos: loadEvent/putEvent/runEvent/checkEvent/
 * runResult + searchDialogCheck/eventGateCheck/checkNpcBox.
 *
 * Contrato: docs/contract_events.md. Direcciones Ghidra (ELF = Ghidra-0x10000):
 *   loadEvent @0x34584, putEvent @0x345dc, checkHaveEvent @0x34640,
 *   eventGateCheck @0x34658, checkNpcBox @0x3447c, getStatusValue @0x3471c,
 *   checkEvent @0x34890, searchDialogCheck @0x34d40, runEventOneLine @0x375b8,
 *   runResult @0x362ec (jumptable @0x3635c), runEvent @0x376e0.
 *
 * El estado del juego (globals, items, oro, unidades) vive fuera: EventHooks.
 * Hook NULL = el motor con ese global a cero / accion descartada.
 */
#include <stdio.h>
#include "event.h"
#include "unitpool.h"

#include <stdlib.h>
#include <string.h>

static void run_result(struct EventEnv *ev, int idx);

/* getStatusValue @0x3471c: switch con cases 0..0x3a; identidad para 0..0x14
 * y para cualquier indice fuera de la tabla (no hay default: devuelve el
 * parametro tal cual). Los DAT del literal pool (0x3485c..0x3488c) son las
 * constantes 1500..300000. */
int event_get_status_value(int idx)
{
    static const int tab[] = {
        0x19, 0x1e, 0x23, 0x28, 0x2d, 0x32,          /* 0x15..0x1a */
        0x3c, 0x46, 0x4b, 0x50, 0x5a, 100, 200, 0xfa, /* 0x1b..0x22 */
        0x96 << 1, 200 << 1, 0xfa << 1,               /* 0x23..0x25 */
        0x96 << 2, 0xaf << 2, 200 << 2, 0xe1 << 2, 0xfa << 2, /* 0x26..0x2a */
        1500, 2000, 3000, 4000, 5000, 6000, 7000,     /* 0x2b..0x31 */
        8000, 9000, 10000, 15000, 20000, 30000,       /* 0x32..0x37 */
        100000, 150000, 300000                        /* 0x38..0x3a */
    };
    if (idx >= 0x15 && idx <= 0x3a)
        return tab[idx - 0x15];
    return idx;
}

/* putEvent @0x345dc: tail @+0x5370 (wrap: if (0x27 < idx) = 0); slot de
 * 6 shorts en +0x5476, stride 0xc. Slot = [p1, (s16)p2, (s16)(p2>>8),
 * p3, (s16)p4, (s16)(p4>>8)] (desensamblado 0x245fc..0x2461e). */
void event_put(struct EventEnv *ev, int p1, int p2, int p3, int p4)
{
    uint16_t *slot;

    ev->tail = ev->tail + 1;
    if (ev->tail > 0x27)
        ev->tail = 0;
    slot = ev->ring[ev->tail];
    slot[0] = (uint16_t)p1;
    slot[1] = (uint16_t)p2;
    slot[2] = (uint16_t)((uint32_t)p2 >> 8);
    slot[3] = (uint16_t)p3;
    slot[4] = (uint16_t)p4;
    slot[5] = (uint16_t)((uint32_t)p4 >> 8);
}

/* checkHaveEvent @0x34640. */
int event_have(const struct EventEnv *ev)
{
    return ev->head != ev->tail;
}

/* runEvent @0x376e0: drena el ring; head avanza con el mismo wrap 40. */
int event_run(struct EventEnv *ev)
{
    int any = 0;
    while (ev->head != ev->tail) {
        ev->head = ev->head + 1;
        if (ev->head > 0x27)
            ev->head = 0;
        if (event_run_one_line(ev, ev->head) != 0)
            any = 1;
    }
    return any;
}

/* runEventOneLine @0x375b8: matchea los 6 shorts del slot contra trig[k]
 * de cada record + checkEvent(...,1); acumula indices en matches y luego
 * ejecuta runResult por cada match. */
int event_run_one_line(struct EventEnv *ev, int slot)
{
    int i, j;

    ev->match_count = 0;
    for (i = 0; i < ev->set.count; i++) {
        const EventRecord *rec = &ev->set.rec[i];
        int ok = 1;
        for (j = 0; j < EVENT_TRIG_SHORTS; j++) {
            if ((int16_t)ev->ring[slot][j] != (int16_t)rec->trig[j]) {
                ok = 0;
                break;
            }
        }
        if (ok && event_check(ev, i, 1) && ev->match_count < 256)
            ev->matches[ev->match_count++] = (uint16_t)i;
        if (ok && getenv("RAYAPP_EVENT_TRACE"))
            fprintf(stderr, "traza rec %d: trig[%d %d %d %d %d %d] ok=%d check=%d\n",
                    i, rec->trig[0], rec->trig[1], rec->trig[2], rec->trig[3],
                    rec->trig[4], rec->trig[5], ok,
                    event_check(ev, i, 1));
    }
    for (j = 0; j < ev->match_count; j++)
        run_result(ev, ev->matches[j]);
    return ev->match_count;
}

/* Comparacion de condicion (jumptable de bytes @0x34c4a, compartida por
 * los tipos 3/4/6/8/0x12): left OP right, con
 * 0:==, 1:!=, 2:>=, 3:>, 4:<=, 5:<. Ops fuera de rango: pasa. */
static int ev_op(int op, int left, int right)
{
    switch (op) {
    case 0: return left == right;
    case 1: return left != right;
    case 2: return left >= right;
    case 3: return left > right;
    case 4: return left <= right;
    case 5: return left < right;
    default: return 1;
    }
}

/* checkEvent @0x34890: evalua las ncond condiciones del record idx.
 * Devuelve 1 si TODAS pasan. param_3 (with_alerts) solo activa el lado de
 * putNewAlert del tipo 0x1b (runEventOneLine pasa 1, searchDialogCheck 0).
 * Tipos ausentes del switch del motor (0,1,2,5,7,9,10,0x13..0x15,0x17,0x18,
 * 0x1c..0x21): pasan. */
int event_check(struct EventEnv *ev, int idx, int with_alerts)
{
    const EventRecord *rec = &ev->set.rec[idx];
    const EventHooks *h = &ev->hooks;
    int i;

    for (i = 0; i < rec->ncond; i++) {
        const EventOp *c = &rec->cond[i];
        switch (c->type) {
        case 3: {
            int left = h->get_global ? h->get_global(ev, c->b) : 0;
            if (!ev_op(c->op, left, c->a))
                return 0;
            break;
        }
        case 4: {
            int left = h->get_status2 ? h->get_status2(ev, c->b) : 0;
            if (!ev_op(c->op, left, event_get_status_value(c->f)))
                return 0;
            break;
        }
        case 6: {
            int left = h->item_count ? h->item_count(ev, c->b) : 0;
            if (!ev_op(c->op, left, event_get_status_value(c->f)))
                return 0;
            break;
        }
        case 8:
            switch (c->b) {
            case 0: {
                int left = h->get_counter0 ? h->get_counter0(ev) : 0;
                if (c->op < 2 || c->op > 5)
                    break;
                if (!ev_op(c->op, left, event_get_status_value(c->f)))
                    return 0;
                break;
            }
            case 4: {
                int left = h->get_hero_stat90 ? h->get_hero_stat90(ev) : 0;
                if (c->op != 2 && c->op != 5)
                    break;
                if (!ev_op(c->op, left, event_get_status_value(c->f)))
                    return 0;
                break;
            }
            case 10:
                if (c->op == 0) {
                    if ((h->recipe_all ? h->recipe_all(ev) : 0) == 0)
                        return 0;
                } else if (c->op == 1) {
                    if ((h->recipe_all ? h->recipe_all(ev) : 0) != 0)
                        return 0;
                }
                break;
            case 11:
                if (c->op == 0) {
                    if ((h->card_all ? h->card_all(ev) : 0) == 0)
                        return 0;
                } else if (c->op == 1) {
                    if ((h->card_all ? h->card_all(ev) : 0) != 0)
                        return 0;
                }
                break;
            default:
                break;
            }
            break;
        case 0x11: {
            int left = h->get_playtime ? h->get_playtime(ev) : 0;
            if (c->op != 2 && c->op != 4 && c->op != 5)
                break;
            if (!ev_op(c->op, left, event_get_status_value(c->f)))
                return 0;
            break;
        }
        case 0x12: {
            int left = h->get_intvar ? h->get_intvar(ev, c->b) : 0;
            if (!ev_op(c->op, left, event_get_status_value(c->f)))
                return 0;
            break;
        }
        case 0x16:
        case 0x19: {
            int left = h->get_flagbyte
                           ? h->get_flagbyte(ev, c->type == 0x16 ? 0 : 1, c->b)
                           : 0;
            if (c->op != 0)
                break;
            if (left != (event_get_status_value(c->f) == 0))
                return 0;
            break;
        }
        case 0x1a: {
            int left = h->get_byte_global ? h->get_byte_global(ev) : 0;
            if (c->op != 0)
                break;
            if (left != c->b)
                return 0;
            break;
        }
        case 0x1b: {
            int have = 0, used = 0, free_slots, need;
            if (!with_alerts)
                break;
            if (c->b < 0 || c->b > 2)
                break;
            if (h->equip_count)
                h->equip_count(ev, c->b, &have, &used);
            free_slots = have - used;
            need = event_get_status_value(c->f);
            if (c->op == 2) {
                if (free_slots < need) {
                    if (h->on_alert)
                        h->on_alert(ev, need, (c->b == 0) ? 6 : (c->b == 1 ? 0xd : 0xc));
                    return 0;
                }
            } else if (c->op == 5) {
                if (need <= free_slots)
                    return 0;
            }
            break;
        }
        case 0x22: {
            int left;
            if (c->op != 0)
                break;
            left = h->get_byte_global ? h->get_byte_global(ev) : 0;
            if (c->b == 0) {
                if (left != 0)
                    return 0;
            } else if (c->b == 1) {
                if (left == 0)
                    return 0;
            }
            break;
        }
        default:
            break;
        }
    }
    return 1;
}

/* runResult @0x362ec: dispatcher de instrucciones del record idx.
 * id = instr.B - 3; jumptable @0x3635c (u16, target = base + entry*2):
 * handlers reales para ids 0,1,3,5,7,8,11,15,19,22,25,26,27,30; los demas
 * ids (2,4,6,9,10,12..14,16..18,20,21,23,24,28,29) caen en 0x37582
 * (avance puro = no-op). Cada instruccion termina avanzando (r6 += 0x14,
 * counter++, bloque compartido @0x37582/0x37596; el modelo C equivalente
 * es for(counter..limit) con continue). */
static void run_result(struct EventEnv *ev, int idx)
{
    const EventRecord *rec = &ev->set.rec[idx];
    const EventHooks *h = &ev->hooks;
    int counter;

    for (counter = 0; counter < rec->limit; counter++) {
        const EventOp *ins = &rec->instr[counter];
        int id = ins->b - 3;
        int c16 = (int16_t)(ins->c & 0xffff);

        switch (id) {
        case 0:
            /* quest @0x36462: D!=0 -> skip. questState[C] = (s8)F;
             * F==0/2/3 = abandonar/aceptar/completar (putQuestReceiveData,
             * removeQuestReceiveData, getExp, oro capped 2000000000,
             * questEmoticonCheck). La base de quests vive en el juego. */
            if (ins->d != 0)
                continue;
            if (h->on_quest)
                h->on_quest(ev, c16, (int8_t)ins->f);
            break;
        case 1:
            /* flag @0x3656a: globals s16[(s16)C] con op 0 set / 1 add /
             * 2 sub (valor F u16). Quirk no portado: con C en 0x9a..0x9f el
             * motor ademas toca la tabla de flags byte[(s8)(C+0x66)] y avisa
             * con putNewAlert((s8)(C+0x66), 0x11). */
            if (ins->d >= 0 && ins->d <= 2 && h->on_flag)
                h->on_flag(ev, c16, ins->d, ins->f & 0xffff);
            break;
        case 3:
            /* items @0x3704c: D==1 dar (putItemToInven + alertas 3/5),
             * D==2 quitar removeItemFromInven, D==3 tirar en la celda
             * frontal + play(0x1f,0). Cantidad = getStatusValue(F). */
            if (h->on_item)
                h->on_item(ev, ins->d, c16, event_get_status_value(ins->f));
            break;
        case 5:
            /* recompensas @0x36f18: D==1 dar (c<=8: oro capped + alerta 2),
             * D==2 quitar oro (c==0), D==3 tirar item frontal. */
            if (h->on_reward)
                h->on_reward(ev, ins->d, c16, event_get_status_value(ins->f));
            break;
        case 7:
            /* dialogo/UI/cutscene @0x36630: D!=0 -> skip. switch(C)
             * (jumptable u16 inline @0x36650, 33 entradas): C==0 ->
             * dialogo escena F; C==10 (0x36a68) y C==11 (0x36a80)
             * comparten el prefijo globals[143]=(s16)F @0x36a6a; C==11
             * ademas setUnitStatus(leader,0) @0x36a88 + setCutScene(F&0xff)
             * @0x36a92; C==2 tienda F; C==5/15/16/18/4/9/6/12 menus,
             * portal y efectos. */
            if (ins->d != 0)
                continue;
            if ((ins->c & 0xffff) == 0) {
                if (h->on_dialog)
                    h->on_dialog(ev, ins->f & 0xffff);
            } else if ((ins->c & 0xffff) == 10 ||
                       (ins->c & 0xffff) == 11) {
                /* prefijo comun @0x36a6a: globals[143] = (s16)F
                 * (ldrsh r0,[r6] + bl 0x7baf4), tanto en C==10 (0x36a68,
                 * rec 5 del mapa 1) como en C==11 (0x36a80). */
                if (h->on_flag)
                    h->on_flag(ev, 143, 0, ins->f & 0xffff);
                if ((ins->c & 0xffff) == 11 && h->on_cutscene)
                    h->on_cutscene(ev, ins->f & 0xff);
            } else if (h->on_ui) {
                h->on_ui(ev, c16, ins->f & 0xffff);
            }
            break;
        case 8:
            /* grupos @0x3714a: D==1 addNewUnit(entry[2], entry[4]) +
             * dropUnit(spawnX[F], spawnY[F]) + particulas; D==2
             * deleteGroupUnit. La tabla es la de triples de spawn
             * (0x101 records @ELF 0xc2f5c via slot GOT 0x7951c);
             * C se valida contra el conteo (0x101) y indexa directo. */
            if (h->on_group)
                h->on_group(ev, ins->d == 1, c16, ins->f);
            break;
        case 11:
            /* teleport @0x3639a (ELF 0x2639a): C!=0 -> continue (bl 0x37582,
             * cola del loop de runResult). nextFieldMap = op (strh @0x263b6);
             * removeUnitPosition(board, cPtO(px), cPtO(py), lider) @0x263ea;
             * lider.px/py = cOtP(D)/cOtP(A) @0x263f8/0x2640c; mismo mapa ->
             * dropUnit(board, ..., 0) + setGameStatusGamePlaying(1) @0x26454..5a,
             * otro mapa -> setGameStatusGamePlaying(0) (maquina de recarga).
             * Implementacion completa en zone.c (zone_teleport). */
            if (c16 != 0)
                continue;
            if (h->on_teleport)
                h->on_teleport(ev, ins->op, ins->d, ins->a);
            break;
        case 15:
            /* var u32 @0x372b4: var[(s16)C] = getStatusValue(F);
             * extras con globals del motor si C==0 / C>0. */
            if (h->on_var_set)
                h->on_var_set(ev, c16, event_get_status_value(ins->f));
            break;
        case 19:
            /* @0x372e8: D==1 -> flag byte[(s16)C] = 1 + putNewAlert(C,0xf). */
            if (ins->d == 1) {
                if (h->on_flag)
                    h->on_flag(ev, c16, 3, 1);
                if (h->on_alert)
                    h->on_alert(ev, c16, 0xf);
            }
            break;
        case 22:
            /* @0x37306: D==1 -> flag byte[(s16)C] = 1 + putNewAlert(C,0x10). */
            if (ins->d == 1) {
                if (h->on_flag)
                    h->on_flag(ev, c16, 3, 1);
                if (h->on_alert)
                    h->on_alert(ev, c16, 0x10);
            }
            break;
        case 25:
            /* @0x3743c: D==0 -> putNewAlert((s16)C, 0xe). */
            if (ins->d == 0 && h->on_alert)
                h->on_alert(ev, c16, 0xe);
            break;
        case 26:
        case 27:
        case 30:
            /* @0x373ba/0x37454/0x37328: equipo/tiradas; sin portar. */
            if (h->log)
                h->log(ev, id, ins);
            break;
        default:
            break;
        }
    }
}

/* searchDialogCheck @0x34d40 (portado tal cual). */
int event_search_dialog(struct EventEnv *ev, int p2, int p3,
                        const uint8_t *map_raw, const uint8_t *units)
{
    int i, j;

    for (i = 0; i < ev->set.count; i++) {
        const EventRecord *rec = &ev->set.rec[i];
        int sub, ncond, base;
        if (rec->trig[0] != 2)
            continue;
        sub = rec->trig[1];
        if ((uint16_t)(sub - 1) >= 2)
            continue;
        if (!event_check(ev, i, 0))
            continue;
        ncond = rec->ncond < 0 ? 0 : rec->ncond;
        base = ncond * 10;
        for (j = 0; j < rec->limit; j++) {
            /* QUIRK: el binario escanea desde short base+15, no desde
             * base+8 (adds r3, #0xf @0x34da0 Ghidra / 0x24da0 ELF); con
             * el layout real nunca matchea. En el motor se leen shorts
             * pasado el record (basura del buffer de 0x100); aqui raw
             * esta a cero. ncond: el binario CLAMPEA negativo a 0
             * (mvns/asrs #31 @0x34d8a-8c Ghidra), no abs; con el parse
             * actual ncond >= 0 siempre (equivalente). */
            int o = base + 15 + j * 10;
            int occ;
            if (o + 2 >= rec->nraw)
                continue;
            if (rec->raw[o] != 9 || rec->raw[o + 1] != p2 || rec->raw[o + 2] != p3)
                continue;
            if (sub == 1)
                occ = map_raw[0x4728 + 4 + rec->trig[3] * 0x33 + rec->trig[4]];
            else
                occ = map_raw[0x4727 + 4 + rec->trig[3] * 0x33 + rec->trig[4]];
            if (occ != -1)
                return (int8_t)units[occ * 0x1e0];
        }
    }
    return -1;
}

/* eventGateCheck @0x34658. */
void event_gate_check(struct EventEnv *ev, uint8_t *map_raw, int max_idx)
{
    int i, j;

    for (i = 0; i < ev->set.count; i++) {
        const EventRecord *rec = &ev->set.rec[i];
        int sub, idx;
        if (rec->trig[0] != 2)
            continue;
        sub = rec->trig[1];
        idx = rec->trig[3] * 0x33 + rec->trig[4];
        /* Guarda del port: el motor escribe sin comprobar rango; se limita
         * al board/grid documentado para no corromper el struct con datos
         * patologicos (los 278 mapData reales quedan dentro). */
        if (idx < 0 || idx >= max_idx)
            continue;
        if (sub == 0) {
            /* RE-TRAZADO u310 (c05 §34): el scan del binario lee el
             * short crudo rec[ncond*10 - 1 + 10*j] (ldrsh @0x246ae
             * sobre r2 = base + i*0x100 + ncond*0x14, r5 = 0x14*j):
             * para j=0 es cond[ncond-1].b y para j>=1 es instr[j-1].b
             * — NO instr[j].b como portaba el u-anterior (off-by-one).
             * Con ncond==0 el binario lee el short -1 (ultimo short del
             * record anterior, buffer 0x100); aqui fuera de rango ->
             * skip documentado. */
            int ncond = rec->ncond < 0 ? 0 : rec->ncond;
            for (j = 0; j < rec->limit; j++) {
                int o = ncond * 10 - 1 + j * 10;
                if (o < 0 || o >= rec->nraw)
                    continue;
                if (rec->raw[o] == 0xe) {
                    *(uint16_t *)(void *)(map_raw + 2 + (idx + 0x196c) * 2) = 200;
                    break;
                }
            }
        } else if (sub == 2 && rec->trig[3] >= 0 && rec->trig[4] >= 0) {
            map_raw[0x4728 + 4 + idx] = 0x7f;
        }
    }
}

/* checkNpcBox @0x3447c. */
int event_check_npc_box(const uint8_t *map_raw, const uint8_t *units,
                        int px, int py, int dir, const int8_t *dir_table)
{
    int tx = unitpool_c_pto(px + dir_table[dir * 2] * 0x12);
    int ty = unitpool_c_pto(py + dir_table[dir * 2 + 1] * 0x12);
    int w, h, occ;

    if (ty < 0 || tx < 0)
        return 1;
    w = (int8_t)map_raw[0x5155];
    h = (int8_t)map_raw[0x5156];
    if (tx >= w || ty >= h)
        return 1;
    occ = (int8_t)map_raw[0x4728 + 4 + tx * 0x33 + ty];
    if (occ == -1)
        return 0;
    if (occ == 0x7f)
        return 1;
    {
        const uint8_t *u = units + occ * 0x1e0;
        int status = (int16_t)(u[0xa6] | (u[0xa7] << 8));
        if (status == 2)
            return 1;
        return status == 1;
    }
}

/* loadEvent @0x34584: [count u8] -> count x [n u8][n u16 LE].
 * Record (verificado en los 2374 records de los 278 mapData):
 *   trig[6] = s[0..5]; ncond = s[6]; limit = s[7+ncond*10];
 *   condiciones s[8..8+ncond*10) e instrucciones s[8+ncond*10..+limit*10),
 *   10 shorts c/u: type, B, C(u32 = lo|hi<<16), op, D, E, A, F, G. */
int event_set_parse(EventSet *set, const uint8_t *data, int len)
{
    int pos = 0, count, i, j;

    memset(set, 0, sizeof *set);
    if (len < 1)
        return -1;
    if (getenv("RAYAPP_EVENT_DUMP"))
        fprintf(stderr, "event_set_parse: %d records, %d bytes\n", data[0],
                len);
    count = data[pos++];
    set->rec = (EventRecord *)calloc(count > 0 ? count : 1, sizeof(EventRecord));
    if (!set->rec)
        return -1;
    for (i = 0; i < count; i++) {
        EventRecord *rec = &set->rec[set->count];
        int n, ncond, limit;
        int16_t s[EVENT_MAX_RECORD_SHORTS];
        if (pos >= len)
            goto fail;
        n = data[pos++];
        if (n > EVENT_MAX_RECORD_SHORTS || pos + n * 2 > len)
            goto fail;
        for (j = 0; j < n; j++)
            s[j] = (int16_t)(data[pos + j * 2] | (data[pos + j * 2 + 1] << 8));
        if (n < 8)
            goto fail;
        for (j = 0; j < EVENT_TRIG_SHORTS; j++)
            rec->trig[j] = s[j];
        ncond = s[6];
        if (ncond < 0 || ncond > EVENT_MAX_COND)
            goto fail;
        rec->ncond = ncond;
        if (7 + ncond * 10 >= n)
            goto fail;
        limit = s[7 + ncond * 10];
        if (limit < 0 || limit > EVENT_MAX_INSTR)
            goto fail;
        if (8 + (ncond + limit) * 10 > n)
            goto fail;
        rec->limit = limit;
        memcpy(rec->raw, s, (size_t)n * sizeof(int16_t));
        rec->nraw = n;
        for (j = 0; j < ncond; j++) {
            const int16_t *o = &s[8 + j * 10];
            EventOp *op = &rec->cond[j];
            op->type = o[0];
            op->b = o[1];
            op->c = (uint16_t)o[2] | ((uint16_t)o[3] << 16);
            op->op = o[4];
            op->d = o[5];
            op->e = o[6];
            op->a = o[7];
            op->f = o[8];
            op->g = o[9];
        }
        for (j = 0; j < limit; j++) {
            const int16_t *o = &s[8 + ncond * 10 + j * 10];
            EventOp *op = &rec->instr[j];
            op->type = o[0];
            op->b = o[1];
            op->c = (uint16_t)o[2] | ((uint16_t)o[3] << 16);
            op->op = o[4];
            op->d = o[5];
            op->e = o[6];
            op->a = o[7];
            op->f = o[8];
            op->g = o[9];
        }
        if (getenv("RAYAPP_EVENT_DUMP")) {
            fprintf(stderr, "rec %d: trig[%d %d %d %d %d %d] ncond=%d nins=%d\n",
                    set->count, rec->trig[0], rec->trig[1], rec->trig[2],
                    rec->trig[3], rec->trig[4], rec->trig[5], ncond, limit);
            for (int k = 0; k < limit; k++)
                fprintf(stderr, "  ins %d: type=%d B=%d C=%d D=%d E=%d "
                        "A=%d F=%d\n", k, rec->instr[k].type,
                        rec->instr[k].b, rec->instr[k].c, rec->instr[k].d,
                        rec->instr[k].e, rec->instr[k].a, rec->instr[k].f);
        }
        pos += n * 2;
        set->count++;
    }
    return set->count;
fail:
    free(set->rec);
    set->rec = NULL;
    set->count = 0;
    return -1;
}

void event_set_free(EventSet *set)
{
    free(set->rec);
    set->rec = NULL;
    set->count = 0;
}

void event_env_init(EventEnv *ev)
{
    memset(ev, 0, sizeof *ev);
}
