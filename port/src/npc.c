#include "npc.h"

#include <stddef.h>

/* Tabla de triples de spawn (loadMap @0x35b6c, ELF 0xc2f5c / Ghidra
 * 0xd2f5c, .data, 0x101 records; extraida con tools/elfread.py). Records
 * con id < 0x91 o id -1 nunca disparan spawn: la busqueda de loadMap solo
 * corre para celdas capa3 >= 0x91 y descarta 0xffff (-1). Cobertura
 * verificada contra los 278 mapData_*.dat: 60 ids reales usados, todos
 * presentes (los unicos >= 0x91 sin registro son 0xb4/0xb5/0xb6/0xb7). */
static const NpcSpawnRec k_spawn_table[NPC_SPAWN_TABLE_COUNT] = {
    {191, 15, 2}, {192, 16, 2}, {193, 17, 2}, {194, 18, 2},
    {195, 19, 2}, {196, 20, 2}, {197, 21, 2}, {198, 22, 2},
    {199, 23, 2}, {200, 24, 2}, {201, 25, 2}, {202, 26, 2},
    {203, 27, 2}, {204, 28, 2}, {205, 29, 2}, {206, 30, 2},
    {207, 31, 2}, {208, 32, 2}, {209, 33, 2}, {210, 34, 2},
    {211, 35, 2}, {212, 36, 2}, {213, 37, 2}, {214, 38, 2},
    {215, 39, 2}, {216, 40, 2}, {217, 41, 2}, {218, 42, 2},
    {219, 43, 2}, {220, 44, 2}, {221, 45, 2}, {222, 46, 2},
    {223, 47, 2}, {224, 48, 2}, {225, 49, 2}, {226, 50, 2},
    {227, 51, 2}, {228, 52, 2}, {229, 53, 2}, {230, 54, 2},
    {231, 55, 2}, {232, 56, 2}, {233, 57, 2}, {234, 58, 2},
    {235, 59, 2}, {236, 60, 2}, {237, 61, 2}, {238, 62, 2},
    {239, 63, 2}, {240, 64, 2}, {241, 65, 2}, {242, 66, 2},
    {243, 67, 2}, {244, 68, 2}, {245, 69, 2}, {246, 70, 2},
    {247, 71, 2}, {248, 72, 2}, {249, 73, 2}, {250, 74, 2},
    {251, 75, 2}, {252, 76, 2}, {253, 77, 2}, {254, 78, 2},
    {255, 79, 2}, {256, 80, 2}, {257, 81, 2}, {258, 82, 2},
    {259, 83, 2}, {260, 84, 2}, {261, 85, 2}, {262, 86, 2},
    {264, 87, 2}, {-1, 88, 2}, {-1, 89, 2}, {-1, 90, 2},
    {-1, 91, 2}, {-1, 92, 2}, {-1, 93, 2}, {-1, 94, 2},
    {-1, 95, 2}, {-1, 96, 2}, {-1, 97, 2}, {-1, 98, 2},
    {-1, 99, 2}, {-1, 100, 2}, {-1, 101, 2}, {-1, 102, 2},
    {-1, 103, 2}, {-1, 104, 2}, {-1, 121, 1}, {-1, 122, 1},
    {-1, 123, 1}, {188, 117, 1}, {189, 118, 1}, {190, 119, 1},
    {263, 120, 1}, {-1, 124, 1}, {-1, 125, 1}, {-1, 126, 2},
    {-1, 127, 2}, {-1, 128, 2}, {265, 129, 2}, {-1, 130, 2},
    {-1, 131, 1}, {-1, 132, 1}, {-1, 133, 1}, {-1, 134, 1},
    {-1, 135, 1}, {-1, 136, 1}, {-1, 137, 1}, {-1, 138, 1},
    {-1, 139, 1}, {-1, 140, 1}, {-1, 141, 1}, {-1, 142, 1},
    {-1, 143, 1}, {-1, 144, 1}, {-1, 145, 1}, {-1, 146, 1},
    {-1, 147, 1}, {-1, 148, 1}, {-1, 149, 1}, {-1, 150, 1},
    {-1, 151, 1}, {-1, 152, 1}, {-1, 153, 1}, {-1, 154, 1},
    {-1, 155, 1}, {-1, 156, 1}, {-1, 157, 1}, {-1, 158, 1},
    {-1, 159, 1}, {-1, 160, 1}, {-1, 161, 1}, {-1, 162, 1},
    {-1, 163, 1}, {-1, 164, 1}, {-1, 165, 1}, {-1, 166, 1},
    {-1, 167, 1}, {-1, 168, 1}, {-1, 169, 1}, {-1, 170, 1},
    {-1, 171, 1}, {-1, 172, 1}, {-1, 173, 1}, {-1, 174, 1},
    {-1, 175, 1}, {-1, 176, 1}, {-1, 177, 1}, {-1, 178, 1},
    {-1, 179, 1}, {-1, 180, 1}, {-1, 181, 1}, {-1, 182, 1},
    {-1, 183, 1}, {-1, 184, 1}, {-1, 185, 1}, {-1, 186, 1},
    {-1, 187, 1}, {-1, 188, 1}, {-1, 189, 1}, {-1, 190, 1},
    {-1, 191, 1}, {-1, 192, 1}, {-1, 193, 1}, {-1, 194, 1},
    {-1, 195, 1}, {-1, 196, 1}, {-1, 197, 1}, {-1, 198, 1},
    {-1, 199, 1}, {-1, 200, 1}, {-1, 201, 1}, {-1, 202, 1},
    {-1, 203, 1}, {-1, 204, 1}, {-1, 205, 1}, {-1, 206, 1},
    {-1, 207, 1}, {-1, 208, 1}, {-1, 209, 1}, {-1, 210, 1},
    {-1, 211, 1}, {-1, 212, 1}, {-1, 213, 1}, {-1, 214, 1},
    {-1, 215, 1}, {-1, 216, 1}, {-1, 217, 1}, {-1, 218, 1},
    {-1, 219, 1}, {-1, 220, 1}, {-1, 221, 1}, {-1, 222, 1},
    {-1, 223, 1}, {-1, 224, 1}, {-1, 225, 1}, {-1, 226, 1},
    {-1, 227, 1}, {-1, 228, 1}, {-1, 229, 1}, {-1, 230, 1},
    {-1, 231, 1}, {-1, 232, 1}, {-1, 233, 1}, {-1, 234, 1},
    {-1, 235, 1}, {-1, 236, 1}, {-1, 237, 1}, {-1, 238, 1},
    {-1, 239, 1}, {-1, 240, 1}, {-1, 241, 1}, {-1, 242, 1},
    {-1, 243, 1}, {-1, 244, 1}, {-1, 245, 1}, {-1, 246, 1},
    {-1, 247, 1}, {-1, 248, 1}, {-1, 249, 1}, {-1, 250, 1},
    {-1, 251, 1}, {266, 258, 2}, {267, 259, 2}, {-1, 260, 2},
    {-1, 261, 2}, {-1, 262, 2}, {-1, 263, 2}, {-1, 264, 2},
    {-1, 265, 2}, {-1, 266, 2}, {-1, 267, 2}, {-1, 268, 2},
    {-1, 269, 2}, {-1, 270, 2}, {-1, 271, 2}, {-1, 272, 2},
    {-1, 273, 2}, {-1, 274, 2}, {-1, 275, 2}, {-1, 276, 2},
    {-1, 277, 2}, {-1, 278, 2}, {-1, 279, 2}, {-1, 280, 2},
    {-1, 281, 2}, {-1, 282, 2}, {-1, 283, 2}, {-1, 284, 2},
    {-1, 285, 2}, {-1, 286, 2}, {-1, 287, 2}, {-1, 288, 2},
    {-1, 289, 2},};

const NpcSpawnRec *npc_spawn_table(void)
{
    return k_spawn_table;
}

int npc_load_layer3(unsigned short *capa3, int w, int h, int stride,
                    const UnitPoolEnv *pool, int spawn_units,
                    NpcLayer3Result *out)
{
    NpcLayer3Result res;
    res.n_spawn = 0;
    res.n_spawnpoint = 0;

    for (int x = 0; x < w; x++) {
        for (int y = 0; y < h; y++) {
            short v = (short)capa3[x * stride + y];
            if (v == -1)
                continue;
            if (v == 0xb7) {
                /* loadMap: spawnX[cap] = x; spawnY[cap] = y; cap < 0x14 */
                if (res.n_spawnpoint < NPC_SPAWNPOINT_CAP) {
                    res.spawnpoint_x[res.n_spawnpoint] = (short)x;
                    res.spawnpoint_y[res.n_spawnpoint] = (short)y;
                    res.n_spawnpoint++;
                }
                continue;
            }
            if (v < 0x91)
                continue;
            if (!spawn_units)
                continue;
            for (int i = 0; i < NPC_SPAWN_TABLE_COUNT; i++) {
                const NpcSpawnRec *r = &k_spawn_table[i];
                if (r->id != v)
                    continue;
                if (r->char_idx >= 0) {
                    unsigned char *u = unitpool_add_new_unit(pool, r->char_idx,
                                                             r->type);
                    if (u) {
                        /* byte 0 = indice de pool (setAllUnitPosition
                         * @0x574a0 lo lee como idx del occ; misma
                         * convencion que spawn_hero/enemigos del port). */
                        u[0] = (unsigned char)((u - pool->units) / 0x1e0);
                        unitpool_set_unit_obj_position(u, x, y);
                    }
                    res.n_spawn++;
                }
                capa3[x * stride + y] = 0xffff;
                break;
            }
        }
    }
    if (out)
        *out = res;
    return res.n_spawn;
}

/* setAllUnitPosition @0x574a0 (loop 1, lista tipo 2): registra los NPCs
 * en el grid de ocupantes del board con force = 1. Los heroes/enemigos
 * del port ya se registran via dropUnit; esto replica solo el bucle de
 * la lista de NPCs (unitIndex + 0x50, count = unit_counts[2]). */
void npc_register_occ(const UnitPoolEnv *pool)
{
    const unsigned char *counts = pool->unit_counts;
    for (int i = 0; i < counts[2]; i++) {
        unsigned int slot = *(const unsigned int *)
            (pool->unit_index + (2 * 0x28 + i) * 4);
        unsigned char *u = pool->units + (size_t)slot * 0x1e0;
        unitpool_set_unit_map_obj_position(pool,
                                           unitpool_c_pto(*(const short *)(u + 0x92)),
                                           unitpool_c_pto(*(const short *)(u + 0x94)),
                                           u[0], 1);
    }
}
