/* Barrido de validacion de los 278 mapData (loadMap/loadEvent 1:1):
 * para cada mapa res/mapData/mapData_N.dat (N = 0..277) parsea el fichero
 * (map_load_file), la cola de eventos (event_set_parse @0x34584) y valida
 * consumo exacto a EOF: map_load_file consume hasta el inicio de la cola de
 * eventos (m->consumed) y la cola es [count u8] + count*[n u8][n u16 LE]
 * hasta m->events_len; consumed + events_len debe ser el total del fichero.
 * Imprime una linea por mapa:
 *   MAP <id> <w>x<h> vv=<VV> id2=<id2> ev=<nrecords> bytes=<consumed>/<total> OK
 * El test python valida que haya exactamente 278 lineas y todas OK.
 *
 * Uso: mapsweep <res_root>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "map.h"
#include "event.h"

static long events_consumed(const uint8_t *e, int len)
{
    int pos = 0, count, i;

    if (len < 1)
        return -1;
    count = e[pos++];
    for (i = 0; i < count; i++) {
        int n;
        if (pos >= len)
            return -1;
        n = e[pos++];
        if (pos + n * 2 > len)
            return -1;
        pos += n * 2;
    }
    return pos == len ? pos : -1;
}

/* Cuenta instrucciones teleport (id 11: B == 14; runResult @0x362ec lee
 * id = B - 3) y valida que op (el id de mapa destino) este en [0, 278).
 * Devuelve -1 si hay op fuera de rango. */
static int count_teleports(const EventSet *set)
{
    int n = 0;

    for (int i = 0; i < set->count; i++) {
        const EventRecord *rec = &set->rec[i];
        for (int j = 0; j < rec->limit; j++) {
            if (rec->instr[j].b != 14)
                continue;
            if (rec->instr[j].op < 0 || rec->instr[j].op >= 278)
                return -1;
            n++;
        }
    }
    return n;
}

int main(int argc, char **argv)
{
    const char *root = argc > 1 ? argv[1] : "../extracted/assets/res";
    int bad = 0, n_tp;

    for (int id = 0; id < 278; id++) {
        char path[512];
        GameMap *m;
        EventSet set;
        int ev_ok;
        long evc;

        snprintf(path, sizeof path, "%s/mapData/mapData_%d.dat", root, id);
        m = map_load_file(path, root);
        if (!m) {
            printf("MAP %d ERROR carga\n", id);
            bad = 1;
            continue;
        }
        ev_ok = event_set_parse(&set, m->events, m->events_len) >= 0;
        evc = ev_ok ? events_consumed(m->events, m->events_len) : -1;
        n_tp = ev_ok ? count_teleports(&set) : -1;
        if (!ev_ok || evc < 0 || n_tp < 0 || m->consumed + evc != m->total) {
            printf("MAP %d ERROR eventos (evc=%ld tp=%d total=%ld/%ld)\n",
                   id, evc, n_tp, m->consumed, m->total);
            bad = 1;
            if (ev_ok)
                event_set_free(&set);
            map_free(m);
            continue;
        }
        printf("MAP %d %dx%d vv=%d id2=%d ev=%d tp=%d bytes=%ld/%ld OK\n",
               id, m->w, m->h, m->vv, m->id2, set.count, n_tp,
               m->consumed, m->total);
        event_set_free(&set);
        map_free(m);
    }
    return bad;
}
