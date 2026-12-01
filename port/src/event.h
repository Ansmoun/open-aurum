/* event.h — sistema de eventos: loadEvent/putEvent/runEvent/checkEvent/runResult.
 *
 * Contrato: docs/contract_events.md (addrs Ghidra; ELF = Ghidra - 0x10000).
 *   loadEvent @0x34584, putEvent @0x345dc, checkHaveEvent @0x34640,
 *   runEvent @0x376e0, runEventOneLine @0x375b8, runResult @0x362ec,
 *   checkEvent @0x34890, getStatusValue @0x3471c,
 *   searchDialogCheck @0x34d40, eventGateCheck @0x34658, checkNpcBox @0x3447c.
 *
 * Formato del record (0x100 B por slot, verificado en los 2374 records de los
 * 278 mapData, consumo exacto a EOF):
 *   shorts [0..5]  trigger (6 shorts; putEvent encola exactamente estos 6)
 *   short  [6]     ncond
 *   short  [7 + ncond*10]            limit (instrucciones; = campo G de la
 *                                    ultima condicion; con ncond==0 queda en [7])
 *   shorts [8 .. 8+ncond*10)         condiciones, 10 shorts c/u
 *   shorts [8+ncond*10 .. +limit*10) instrucciones, 10 shorts c/u (type=9)
 *   condicion/instruccion: [type@0][B@1][C u32@2..3][op@4][D@5][E@6][A@7][F@8][G@9]
 *
 * El estado del juego (oro, flags, items, unidades, mapa) vive fuera del
 * modulo: se accede via EventHooks (estilo boss.h). Lo que el hook no define
 * se comporta como el binario con globals a cero y acciones logeadas.
 */
#ifndef EVENT_H
#define EVENT_H

#include <stdint.h>

#define EVENT_RING_SLOTS 40   /* putEvent: if (0x27 < idx) idx = 0 */
#define EVENT_TRIG_SHORTS 6
#define EVENT_MAX_COND 12
#define EVENT_MAX_INSTR 16
#define EVENT_MAX_RECORD_SHORTS 128 /* buffer de 0x100 B por record (loadEvent) */

typedef struct {
    int type, b, c, op, d, e, a, f, g;   /* 10 shorts del record */
} EventOp;

typedef struct {
    int trig[EVENT_TRIG_SHORTS];
    int ncond;
    int limit;
    EventOp cond[EVENT_MAX_COND];
    EventOp instr[EVENT_MAX_INSTR];
    int16_t raw[EVENT_MAX_RECORD_SHORTS]; /* shorts crudos (searchDialogCheck) */
    int nraw;
} EventRecord;

typedef struct {
    EventRecord *rec;
    int count;
} EventSet;

/* Estados de unidad usados por las colisiones de evento (unit+0xa6). */
enum {
    EVENT_UNIT_NONE = 0,
    EVENT_UNIT_NPC = 1,    /* interactuable (checkNpcBox devuelve 1) */
    EVENT_UNIT_SOLID = 2   /* bloquea el paso y la interaccion */
};

struct EventEnv;

typedef struct {
    /* --- lecturas de estado (condiciones de checkEvent) --- */
    int (*get_global)(struct EventEnv *ev, int idx);      /* tipo 3: globals s16[B] */
    int (*get_status2)(struct EventEnv *ev, int idx);     /* tipo 4: tabla2 s16[B] */
    int (*item_count)(struct EventEnv *ev, int item);     /* tipo 6 (u16 @found+2) */
    int (*get_counter0)(struct EventEnv *ev);             /* tipo 8 B==0 (s32 global) */
    int (*get_hero_stat90)(struct EventEnv *ev);          /* tipo 8 B==4 (s16 heroe +0x90) */
    int (*recipe_all)(struct EventEnv *ev);               /* tipo 8 B==10 */
    int (*card_all)(struct EventEnv *ev);                 /* tipo 8 B==11 */
    int (*get_playtime)(struct EventEnv *ev);             /* tipo 0x11 (s32 global +0xc) */
    int (*get_intvar)(struct EventEnv *ev, int idx);      /* tipo 0x12 (u32) */
    int (*get_flagbyte)(struct EventEnv *ev, int table, int idx); /* 0x16 table=0 / 0x19 table=1 */
    int (*get_byte_global)(struct EventEnv *ev);          /* 0x1a / 0x22 */
    void (*equip_count)(struct EventEnv *ev, int which, int *have, int *used); /* 0x1b which=0/1/2 */

    /* --- acciones (handlers de runResult; NULL = no-op) --- */
    void (*on_dialog)(struct EventEnv *ev, int scene);    /* id 7 C==0: F = escena de dialogo */
    void (*on_cutscene)(struct EventEnv *ev, int scene);  /* id 7 C==11: setUnitStatus(leader,0) + setCutScene(F&0xff) @0x36a80 */
    void (*on_ui)(struct EventEnv *ev, int c, int f);     /* id 7 C restantes (2=tienda F, menus 0x15..0x20) */
    void (*on_group)(struct EventEnv *ev, int add, int c, int pos_idx); /* id 8: add=1 spawn / 0 delete, grupo C; pos_idx = F (indice en spawnX/spawnY del dropUnit @0x37242) */
    void (*on_teleport)(struct EventEnv *ev, int map_id, int tile_x, int tile_y); /* id 11: map_id = op (id de mapa real), tile = D, A */
    void (*on_quest)(struct EventEnv *ev, int c, int state); /* id 0: state = (s8)F (0/2/3) */
    void (*on_flag)(struct EventEnv *ev, int idx, int op, int val); /* id 1 (op 0=set/1=add/2=sub en globals s16) y 19/22 (op=3: flag byte = 1) */
    void (*on_item)(struct EventEnv *ev, int d, int item, int amount); /* id 3 (d=1 dar, 2 quitar, 3 tirar) */
    void (*on_reward)(struct EventEnv *ev, int d, int c, int amount);  /* id 5 (d=1 dar, 2 quitar oro si c==0, 3 tirar) */
    void (*on_alert)(struct EventEnv *ev, int a, int b);  /* putNewAlert (19/22/25 y avisos) */
    void (*on_var_set)(struct EventEnv *ev, int idx, int value); /* id 15 (u32) */
    void (*log)(struct EventEnv *ev, int id, const EventOp *op); /* ids 26/27/30 (no portados) */
    void *ud;
} EventHooks;

/* getStatusValue @0x3471c: tabla pura indice -> umbral (identidad 0..0x14
 * y fuera de rango; xp/estadisticas 0x15..0x3a). */
int event_get_status_value(int idx);

/* putEvent @0x345dc: encola 4 parametros -> 6 shorts del slot del ring
 * [p1, (s16)p2, (s16)(p2>>8), p3, (s16)p4, (s16)(p4>>8)]. Llamadas reales:
 * event_put(ev, type, subtype, a, b) con type/subtype/a/b los 4 argumentos
 * de putEvent del motor (p.ej. putEvent(2, 1, x, y) al chocar con NPC). */
void event_put(struct EventEnv *ev, int p1, int p2, int p3, int p4);

/* checkHaveEvent @0x34640: head != tail. */
int event_have(const struct EventEnv *ev);

/* runEvent @0x376e0: drena el ring; por slot llama runEventOneLine.
 * Devuelve 1 si algun slot produjo matches. */
int event_run(struct EventEnv *ev);

/* runEventOneLine @0x375b8: matchea los 6 shorts del ring contra el trigger
 * de cada record + checkEvent; los matches van a ev->matches y se ejecutan
 * con runResult. Devuelve el numero de matches. */
int event_run_one_line(struct EventEnv *ev, int slot);

/* checkEvent @0x34890: evalua las ncond condiciones del record idx.
 * param_3 = 1 solo activa el lado "alerta" del tipo 0x1b. */
int event_check(struct EventEnv *ev, int idx, int with_alerts);

/* searchDialogCheck @0x34d40 (portado tal cual: el binario escanea las
 * instrucciones desde short ncond*10+15, no desde 8+ncond*10; con el layout
 * real nunca matchea — quirk del motor original, ver contract_events.md).
 * map_raw = struct del mapa crudo (grids +0x472C/+0x472B, stride 0x33);
 * units = pool crudo (stride 0x1e0). Devuelve unit idx o -1. */
int event_search_dialog(struct EventEnv *ev, int p2, int p3,
                        const uint8_t *map_raw, const uint8_t *units);

/* eventGateCheck @0x34658: al cargar el mapa marca en el struct crudo:
 * record trig[2,0] con instr[j].B==0xe (id 11) -> u16 200 en
 * map+2+(trig3*0x33+trig4+0x196c)*2 (tile puerta/warp); trig[2,2] con
 * trig3,trig4 >= 0 -> grid8 map+0x4728+4+idx = 0x7f (celda bloqueada).
 * max_idx = cota del grid (el motor no comprueba rango; el port si). */
void event_gate_check(struct EventEnv *ev, uint8_t *map_raw, int max_idx);

/* checkNpcBox @0x3447c: estado de la celda frontal de la unidad (px,py en
 * pixeles; dir_table[dir] = delta de celdas, *0x12 px). Devuelve:
 * 1 = fuera de mapa / muro (0x7f) / ocupante solido (status 2);
 * 0 = vacia (0xff); (status == 1) para NPC interactuable.
 * map_raw = struct crudo (w @+0x5155, h @+0x5156, grid +0x4728+4,
 * stride 0x33); units = pool crudo (stride 0x1e0, status s16 @+0xa6). */
int event_check_npc_box(const uint8_t *map_raw, const uint8_t *units,
                        int px, int py, int dir, const int8_t *dir_table);

/* parseo loadEvent @0x34584 desde los bytes crudos del mapData
 * ([count u8] -> count * [n u8][n u16]); m->events en map.h. */
int event_set_parse(EventSet *set, const uint8_t *data, int len);
void event_set_free(EventSet *set);

typedef struct EventEnv {
    EventSet set;
    uint16_t ring[EVENT_RING_SLOTS][EVENT_TRIG_SHORTS];
    int head, tail;          /* +0x536C / +0x5370 (wrap 40) */
    int match_count;         /* +0x5374 */
    uint16_t matches[256];   /* +0x5378 (+2 por match) */
    EventHooks hooks;
} EventEnv;

void event_env_init(EventEnv *ev);

#endif
