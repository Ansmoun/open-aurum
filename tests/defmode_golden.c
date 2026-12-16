/* Golden de initDefenseMode @0x53b04 (u285). El test python compara
 * contra un espejo desde el asm (contract_loop §4) con la tabla
 * DEFENSE_WAVE_DATA 0xb94e0 leída del ELF (heroCharSet-like .bss no:
 * la tabla ES dato de fichero). hero[0x93]/[0x95] = 0.
 *
 * Uso:
 *   defmode_golden_bin <map> <hero92> <hero94> <cdn> <preset>
 * preset: 0 = tabla base; 1 = tabla alterada. Salida:
 * "cnt|idx|lvl|map|hx|hy|total".
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

static short wsc, wsi, wl, b4map, b4x, b4y, wst;
static short cfm;
static unsigned char cdn;
static unsigned char hero[0x100];
static unsigned char wave_data[0x1324];

int main(int argc, char **argv)
{
    ZoneDefenseGlobals g;
    int i, preset;

    if (argc != 6)
        return 2;
    cfm = (short)strtol(argv[1], 0, 0);
    memset(hero, 0, sizeof hero);
    hero[0x92] = (unsigned char)strtol(argv[2], 0, 0);
    hero[0x94] = (unsigned char)strtol(argv[3], 0, 0);
    cdn = (unsigned char)strtol(argv[4], 0, 0);
    preset = (int)strtol(argv[5], 0, 0);

    memset(wave_data, 0xff, sizeof wave_data);
    for (i = 0; i < 350; i += 50) {
        int j;

        for (j = 0; j < 50; j++) {
            unsigned char *rec = wave_data + (i + j) * 0xe;

            rec[0] = (unsigned char)(i / 50);
            rec[1] = 0;
            rec[2] = (unsigned char)j;
            rec[3] = 0;
        }
    }
    if (preset) {
        wave_data[3 * 0xe + 2] = 0x30;
        wave_data[7 * 0xe] = 0x02;
        wave_data[7 * 0xe + 2] = 0x11;
    }

    memset(&g, 0, sizeof g);
    g.wave_spawn_count = &wsc;
    g.wave_spawn_index = &wsi;
    g.wave_level = &wl;
    g.b4_map_number = &b4map;
    g.b4_hero_x = &b4x;
    g.b4_hero_y = &b4y;
    g.wave_spawn_total = &wst;
    g.current_field_map = &cfm;
    g.crystal_dungeon_number = &cdn;
    g.hero = hero;

    wsc = 0x55aa;
    wsi = 0x55aa;
    wl = 0x55aa;
    b4map = 0x55aa;
    b4x = 0x55aa;
    b4y = 0x55aa;
    wst = 0x55aa;

    zone_init_defense_mode(wave_data, &g);
    printf("%d|%d|%d|%d|%d|%d|%d\n", wsc, wsi, wl, b4map, b4x, b4y, wst);
    return 0;
}
