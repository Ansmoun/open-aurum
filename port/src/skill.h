/* skill.h — sistema de misiles (M2b unidad 3):
 * searchMissileSlot @0x5b4d0, clearMissile @0x5b494, putMissile @0x5b4f8,
 * getTargetDirection @0x70da2, updateMissile @0x63bb8.
 * Record de misil: 10 shorts (0x14 B):
 *   [0]=id (-100 libre, -50 impacto en curso, -1 teledirigido),
 *   [1]=px, [2]=py, [3]=p2 (<<1 si p5), [4]=target idx (-1 = recto),
 *   [5]=shooter idx, [6]=ttl (1000; 0xb4 si id==-1 y p5; u16@0x18 del
 *   shooter si id==-1 y !p5), [7]=0xe (paso por tick), [8]=dir, [9]=cnt.
 * Slots GOT (Ghidra = ELF + 0x10000): array 0x89a38, units 0x8935c,
 * dir_tbl 0x89490, pausa *(0x893a0), map id 0x89324, map data 0x89508.
 */
#ifndef SKILL_H
#define SKILL_H

#define SKILL_MISSILE_SLOTS 15
#define SKILL_MISSILE_STRIDE 10

typedef struct SkillEnv {
    unsigned char *missiles;
    unsigned char *units;
    const unsigned char *dir_tbl;
    const unsigned char *pause_byte;
    const unsigned char *cur_map_id;
    const unsigned char *map_data;

    void *ud;
    void (*set_damage_print)(void *ud, int type, int px, int py, int v);
    void (*set_status)(unsigned char *u, int st);
    void (*delete_unit)(int type, int idx);
    void (*set_game_status_game_playing)(int v);
    void (*set_popup_info)(void *ud, int a, int b, int c, int d, int e,
                           int f);
    void (*play)(void *ud, int id);
    void (*check_defense_mode)(void *ud);
    void (*create_particle)(int px, int py, int a, int type, int flag);
    int (*decide_run)(int rate);
    void (*fly_to_the_moon)(unsigned char *att, unsigned char *tgt,
                            int arg);
    int (*normal_hit_unit)(unsigned char *att, unsigned char *tgt);
} SkillEnv;

int skill_search_missile_slot(const SkillEnv *env);
void skill_clear_missile(const SkillEnv *env);
void skill_put_missile(SkillEnv *env, int id, int p2,
                       const unsigned char *target,
                       const unsigned char *shooter, int p5);
void skill_update_missile(SkillEnv *env);
int skill_get_target_direction(int x1, int y1, int x2, int y2);

#endif
