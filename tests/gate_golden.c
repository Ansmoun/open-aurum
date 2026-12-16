/* Golden de eventGateCheck @0x24658 (u310, re-trazado). Espejo del asm:
 * camino sub=0 escanea shorts crudos rec[ncond*10-1+10*j] (QUIRK
 * off-by-one: cond[ncond-1].b para j=0, instr[j-1].b para j>=1) con
 * limit = s[7+ncond*10]; match 0xe -> tile puerta 200 en
 * map + 2 + 2*(trig[3]*0x33 + trig[4] + 0x196c), UNA escritura por
 * record. Camino sub=2 -> map[0x4728+4+trig[3]*0x33+trig[4]] = 0x7f. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "event.h"

static int fails;

/* Doble de prueba: unitpool_c_pto (unitpool.c) solo la usa
 * event_check_npc_box, que este golden no ejercita. */
short unitpool_c_pto(int px)
{
    return (short)px;
}

static void check_u16(const unsigned char *map, int byte_off,
                      unsigned want, const char *tag)
{
    unsigned got = map[byte_off] | (map[byte_off + 1] << 8);
    if (got != want) {
        printf("FALLO %s @%x: %x != %x\n", tag, byte_off, got, want);
        fails++;
    }
}

static void check_u8(const unsigned char *map, int off, unsigned want,
                     const char *tag)
{
    if (map[off] != want) {
        printf("FALLO %s @%x: %x != %x\n", tag, off, map[off], want);
        fails++;
    }
}

int main(void)
{
    static unsigned char map[0x8000];
    EventEnv ev;
    EventRecord *r;

    memset(&ev, 0, sizeof ev);
    ev.set.count = 3;
    ev.set.rec = calloc((size_t)ev.set.count, sizeof(EventRecord));
    if (!ev.set.rec)
        return 1;
    memset(map, 0, sizeof map);

    /* rec0: sub 0. trig = {2,0,-,3,4,-}, ncond=1, limit=2.
     * raw: [0..5]=trig, [6]=ncond, [7]=limit, cond [8..18),
     * instr [18..). Scan binario: raw[9] (cond[0].b) y raw[19]
     * (instr[0].b). Primer match en raw[9] -> escribe y para. */
    r = &ev.set.rec[0];
    r->trig[0] = 2; r->trig[1] = 0; r->trig[3] = 3; r->trig[4] = 4;
    r->ncond = 1; r->limit = 2; r->nraw = EVENT_MAX_RECORD_SHORTS;
    r->raw[6] = 1;
    r->raw[7] = 2;
    r->raw[8] = 9; r->raw[9] = 0xe;
    r->raw[18] = 1; r->raw[19] = 7;
    /* tile destino: 2 + 2*(3*0x33 + 4 + 0x196c) */
    event_gate_check(&ev, map, 0x8000);
    check_u16(map, 2 + (3 * 0x33 + 4 + 0x196c) * 2, 200, "rec0-puerta");
    if (map[2 + (3 * 0x33 + 4 + 0x196c) * 2 + 2] != 0) {
        printf("FALLO rec0-un-solo-write\n");
        fails++;
    }

    /* rec1: sub 0 con match SOLO en instr[limit-1].b — el binario NO lo
     * ve (scan se queda en instr[limit-2].b); el port viejo si. */
    memset(map, 0, sizeof map);
    r = &ev.set.rec[1];
    r->trig[0] = 2; r->trig[1] = 0; r->trig[3] = 5; r->trig[4] = 6;
    r->ncond = 1; r->limit = 1; r->nraw = EVENT_MAX_RECORD_SHORTS;
    r->raw[6] = 1;
    r->raw[7] = 1;
    r->raw[8] = 9; r->raw[9] = 3;      /* cond[0].b = 3 (no match) */
    r->raw[18] = 0xe; r->raw[19] = 0xe; /* instr[0].b = 0xe (fuera scan) */
    event_gate_check(&ev, map, 0x8000);
    check_u16(map, 2 + (5 * 0x33 + 6 + 0x196c) * 2, 0, "rec1-sin-write");

    /* rec2: sub 2 -> celda bloqueada. */
    memset(map, 0, sizeof map);
    r = &ev.set.rec[2];
    r->trig[0] = 2; r->trig[1] = 2; r->trig[3] = 1; r->trig[4] = 2;
    r->ncond = 0; r->limit = 0; r->nraw = EVENT_MAX_RECORD_SHORTS;
    event_gate_check(&ev, map, 0x8000);
    check_u8(map, 0x4728 + 4 + 1 * 0x33 + 2, 0x7f, "rec2-bloqueo");

    /* rec tipo != 2: nada. */
    memset(map, 0, sizeof map);
    r->trig[0] = 7;
    event_gate_check(&ev, map, 0x8000);
    check_u8(map, 0x4728 + 4 + 1 * 0x33 + 2, 0, "rec7-nada");

    if (fails) {
        printf("FALLOS: %d\n", fails);
        return 1;
    }
    printf("OK 5 checks\n");
    return 0;
}
