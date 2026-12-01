/* questemoti.c — questEmoticonCheck @0x24e74 (ver questemoti.h para el
 * desassembly completo y las desviaciones del pdc). setEmoticionType
 * @0x5aeac esta inlined: escribe (u8)unit[0xc8] = valor. */
#include "questemoti.h"
#include "event.h"

#include <stdint.h>

void event_quest_emoticon(struct EventEnv *ev, const QuestEmoticonEnv *qe)
{
    int i, j;

    /* Reset @0x24e86..0x24eae. */
    {
        int count = (int)(signed char)qe->poolmgr[2];       /* 0x24eaa */
        for (i = 0; i < count; i++) {
            unsigned char *up = qe->unit_ptrs[i];           /* 0x24e92 */
            if (up[0xc8] <= 1)                              /* 0x24e9a */
                up[0xc8] = 0xff;                            /* 0x24ea0 */
        }
    }

    /* Bucle de records @0x24eb8..0x25048. */
    for (i = 0; i < ev->set.count; i++) {                   /* 0x25044 */
        const EventRecord *rec = &ev->set.rec[i];
        int c;

        if (rec->trig[0] != 2)                              /* 0x24ec6 */
            continue;
        if ((uint16_t)(rec->trig[1] - 1) >= 2 && rec->trig[1] != 6)
            continue;                                       /* 0x24ed0..de */
        /* psVar8[6] del asm (short[6] = ncond, negativo -> 0 @0x24ee6..f2)
         * solo alimenta los offsets de limit/instrucciones, que el port
         * toma ya parseados de rec->limit/rec->instr. */

        if (!event_check(ev, i, 0))                         /* 0x24efe */
            continue;

        c = -1;                                             /* r4 @0x24f20 */
        for (j = 0; j < rec->limit; j++) {                  /* 0x25022..2c */
            const EventOp *ins = &rec->instr[j];

            if (ins->b == 3 && ins->d == 0) {               /* 0x24f2e..38 */
                if (ins->f == 2) {                          /* 0x24f3e */
                    c = (c != 0);                           /* 0x24f48..4c */
                } else if (ins->f == 3) {                   /* 0x24f42 */
                    int qid = (int16_t)(ins->c & 0xffff);
                    int qv = (int16_t)(qe->quest_type[qid * 2]
                                       | (qe->quest_type[qid * 2 + 1] << 8));
                    if (qv == 2) {                          /* 0x24f5c */
                        c = 3;                              /* 0x2504e */
                    } else {
                        goto apply_check;                   /* 0x24f60 */
                    }
                } else {
                    goto apply_check;                       /* 0x24f44 */
                }
            } else {
apply_check:
                if (c == -1)                                /* 0x24f60..66 */
                    continue;
            }

            /* LAB_00034f68 @0x24f68: aplicar segun trig[1]. */
            if (rec->trig[1] == 2) {                        /* 0x24fae */
                int occ = (int)(signed char)qe->board[rec->trig[3] * 0x33
                                                     + rec->trig[4]
                                                     + 0x4727 + 4];
                if (occ != -1) {                            /* 0x24fca */
                    unsigned char *u = qe->units + occ * 0x1e0;
                    if ((int8_t)u[0xc8] != 0)               /* 0x2500a */
                        u[0xc8] = (unsigned char)(int8_t)c; /* 0x25016 */
                }
            } else if (rec->trig[1] == 6) {                 /* 0x24fdc */
                int t = event_search_dialog(ev, rec->trig[4],
                                            rec->trig[5], qe->board,
                                            qe->units);
                if (t >= 0) {                               /* 0x24fec */
                    unsigned char *u = qe->units + t * 0x1e0;
                    if ((int16_t)(u[0xa6] | (u[0xa7] << 8)) == 2
                        && (int8_t)u[0xc8] != 0)
                        u[0xc8] = (unsigned char)(int8_t)c;
                }
            } else if (rec->trig[1] == 1) {                 /* 0x24f78 */
                int occ = (int)(signed char)qe->board[rec->trig[3] * 0x33
                                                     + rec->trig[4]
                                                     + 0x4728 + 4];
                if (occ != -1) {                            /* 0x24f94 */
                    unsigned char *u = qe->units + occ * 0x1e0;
                    if ((int16_t)(u[0xa6] | (u[0xa7] << 8)) == 2
                        && (int8_t)u[0xc8] != 0)
                        u[0xc8] = (unsigned char)(int8_t)c;
                }
            }
        }
    }
}
