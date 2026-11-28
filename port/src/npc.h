/* npc.h — spawn de NPCs/enemigos desde capa3 (loadMap @0x35b6c).
 *
 * Contrato: docs/contract_npc.md (addrs Ghidra; ELF = Ghidra - 0x10000).
 *   loadMap @0x35b6c  (loop de capa3: ELF 0x25b6c)
 *   setNpcUnitType @0x69724 (ELF 0x59724) — implementado en unitpool.c
 *   setOurUnitType @0x6975c (ELF 0x5975c)
 *   addNewUnit @0x56df8, setUnitObjPosition @0x68d94 (unitpool.c)
 *   tabla de triples: 0x101 records @Ghidra 0xd2f5c (ELF 0xc2f5c, .data;
 *   puntero via GOT slot ELF 0x7951c, R_ARM_RELATIVE).
 */
#ifndef NPC_H
#define NPC_H

#include "unitpool.h"

#define NPC_SPAWN_TABLE_COUNT 0x101
#define NPC_SPAWNPOINT_CAP 20      /* loadMap: cap 20, contador byte */

typedef struct {
    short id;        /* valor capa3 que dispara el spawn (>= 0x91) */
    short char_idx;  /* indice CHAR_DATA; < 0 = record inactivo */
    short type;      /* 0 = nuestro, 1 = enemigo, 2 = NPC */
} NpcSpawnRec;

typedef struct {
    int n_spawn;                 /* unidades spawneadas */
    int n_spawnpoint;            /* puntos 0xb7 guardados (cap 20) */
    short spawnpoint_x[NPC_SPAWNPOINT_CAP];
    short spawnpoint_y[NPC_SPAWNPOINT_CAP];
} NpcLayer3Result;

const NpcSpawnRec *npc_spawn_table(void);

/* Loop de capa3 de loadMap @0x35b6c (Ghidra 0x35f18/0x35fb4): recorre
 * capa3 column-major (x*stride + y; 0xFFFF = vacio):
 *   v == 0xb7 -> spawn point (x,y) en result (cap 20; la celda NO se toca)
 *   v >= 0x91 -> busca v en la tabla de triples (primera coincidencia);
 *                si char_idx >= 0: addNewUnit(char_idx, type) +
 *                setUnitObjPosition(u, x, y) y la celda pasa a 0xFFFF.
 *                (0xb4/0xb5 los consume map.c en objlist; 0xb6 no esta en
 *                la tabla y la celda se deja tal cual.)
 * stride = celdas por columna (board del motor: 0x33; GameMap denso: h).
 * Con spawn_units = 0 solo recolecta (param_3 == 0 de loadMap). */
int npc_load_layer3(unsigned short *capa3, int w, int h, int stride,
                    const UnitPoolEnv *pool, int spawn_units,
                    NpcLayer3Result *out);

/* setAllUnitPosition @0x574a0 (solo loop tipo 2): registra los NPCs en
 * el grid de ocupantes del board (occ) con force = 1. */
void npc_register_occ(const UnitPoolEnv *pool);

#endif
