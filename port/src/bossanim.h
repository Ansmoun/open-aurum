/* Subsistema BOSS/SKILL — resolucion de animaciones y datos por fase.
 *
 * Origenes (Ghidra = ELF + 0x10000):
 *   setBossDifficultiy            @Ghidra 0x6c078 (ELF 0x5c078)
 *   getBossDataValue              @Ghidra 0x6becc (ELF 0x5becc)
 *   getBossSkillReadyMotionAnim.. @Ghidra 0x6c0bc (ELF 0x5c0bc)
 *   getBossSkillMotionAnimNumber  @Ghidra 0x6c184 (ELF 0x5c184)
 *   getHeroSkillMotionAnimNumber  @Ghidra 0x68d68 (ELF 0x58d68)
 *   useBossSkill                  @Ghidra 0x6cd00 (ELF 0x5cd00)
 *   setBossNextPattern            @Ghidra 0x6cb88 (ELF 0x5cb88)
 */
#ifndef BOSSANIM_H
#define BOSSANIM_H

#define BOSS_ID_BASE 0x6f   /* ids de boss: 0x6f..0x74 en unit->id (u16 @+2) */
#define BOSS_N_PATTERN 4

/* fase 0/1/2 segun HP (setBossDifficultiy): hp <= 30% max -> 2,
 * hp <= 70% max -> 1, si no 0. Devuelve la fase. */
int boss_phase_of(int hp, int hp_max);

/* getBossDataValue: boss_data[boss-0x6f][fase*19 + idx] (s8);
 * -1 si idx < 0 o boss id fuera de 0x6f..0x74. */
int boss_data_value(int boss_id, int phase, int idx);

/* getHeroSkillMotionAnimNumber: hero_skill_anim[unit[0x98]][skill_idx];
 * -1 si unit[0x98] >= 0x3f o skill_idx >= 0x23. */
int hero_skill_motion_anim_number(int unit98, int skill_idx);

/* getBossSkillMotionAnimNumber / getBossSkillReadyMotionAnimNumber:
 * row = boss_data[boss][fase*19 + atk_pattern*3 + 9 (motion) / +8 (ready)];
 * cnt = cntT[row]; q = frame / cnt; r = frame % cnt;
 * anim = animT[stride*q + r] (boss 0x71: stride 4*q).
 * -1 si boss invalido, cnt <= 0 (en el original seria division por 0)
 * o el byte leido es negativo. */
int boss_skill_motion_anim_number(int boss_id, int phase, int atk_pattern,
                                  int frame);
int boss_skill_ready_motion_anim_number(int boss_id, int phase, int atk_pattern,
                                        int frame);

/* useBossSkill: duracion (i16) del anim-set; el id 0x78 es el caso
 * especial spawnBossMonster con duracion fija 10. */
int skill_desc_duration(int skill_set);

/* setBossNextPattern: avanza los dos contadores de patron y devuelve el
 * skill-set del patron de ataque. move_pat se avanza una vez (flag idx5);
 * atk_pat se avanza en bucle (flag idx6) hasta que
 * skill = boss_data[boss][fase*19 + atk_pat*3 + 7] >= 0.
 * Los globals del motor son 0x11c44c (movimiento) y 0x11c444 (ataque;
 * este ultimo es el que leen las funciones de anim con idx 8/9).
 * rng es inyectable para test (en el motor: getRandom). */
int boss_next_pattern_and_skill(int boss_id, int phase, int (*rng)(int n),
                                int *move_pat_out, int *atk_pat_inout);

#endif
