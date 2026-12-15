/* effectstate.h — accessors y estado de efectos (unidad u84, carril
 * B2 BRAVO, matriz EFECTOS/PARTICULAS docs/
 * fase0_efectos_particulas.md).
 *
 * Port 1:1 de 7 funciones FALTANTE (ASM Thumb verificado insn a insn
 * con capstone; Ghidra = ELF + 0x10000):
 *
 *   getEffectTotalFrame       @0x66b58 (0x10 B, 8 insns)
 *   getMapParticleIndex       @0x23b2c (0x10 B, 8 insns)
 *   setMapParticleIndex       @0x23b1c (0x10 B, 8 insns)
 *   getWeaponEffectDataIndex  @0x66d60 (0x10 B, 8 insns)
 *   setWeaponEffectDataIndex  @0x66d50 (0x10 B, 8 insns)
 *   resetCutSceneAlphaEffect  @0x466a4 (0x1c B, 14 insns)
 *   skipMakeEffect            @0x56a9c (0x3c B, 30 insns)
 *
 * Globals (anclas GOT resueltas del pool; el port las modela como
 * campos del struct):
 *   indice de particula de mapa  u32 (GOT 0x79464)
 *   indice de datos de efecto de arma u32 (GOT 0x79da0)
 *   tabla de frames totales por efecto  u32[] (GOT 0x79d88; el getter
 *   lee [idx*4] SIN chequeo de rango)
 *   tabla de efectos en curso (GOT 0x79bd0): 4 entradas de 8 bytes,
 *   shorts: [0]=id (s16), [1]=(s16, sin uso aqui), [2]=(s16),
 *   [3]=(s16)
 *   alpha de efectos de cutscene: 2 BYTES (GOT 0x794f0 / 0x79480)
 *
 * get/setMapParticleIndex y get/setWeaponEffectDataIndex: pares
 * getter/setter puros sobre su u32 (sin limites).
 *
 * resetCutSceneAlphaEffect: strb 0 en los 2 bytes de alpha.
 *
 * skipMakeEffect(id, frame) ASM 0x56a9c: barrido de las 4 entradas
 * (r4 = 0,8,0x10,0x18; salida por r4 == 0x20); r0 = 0 inicial
 * (0x56aa8, SOLO la primera iteracion — el salto del loop vuelve a
 * 0x56aaa); en cada entrada con id == entry[0] (ldrsh s16):
 *   - frame == (s16)entry[3] (ldrsh @+6) -> r0 = 0;
 *   - si no -> r0 = ((frame - (s16)entry[2]) != 0), calculado con el
 *     idioma subs/sbcs (0x56ac0-c8): d = frame - (s16)entry[2];
 *     subs r5, d, #1 deja C=0 solo si d == 0, y sbcs devuelve 1 - !C,
 *     es decir d != 0.
 *   La ULTIMA entrada que matchea gana; sin match -> 0.
 *   NOTA: el pdc (extracted/pdc/skipMakeEffect.c) coincide en el
 *   igual/no-igual; el binario manda y ambos dan d != 0.
 */
#ifndef EFFECTSTATE_H
#define EFFECTSTATE_H

#define EFFECTSTATE_SKIP_ENTRIES 4

typedef struct EffectState EffectState;

struct EffectState {
    int map_particle_idx;   /* u32 (GOT 0x79464) */
    int weapon_effect_idx;  /* u32 (GOT 0x79da0) */
    unsigned char cutscene_alpha_a; /* byte (GOT 0x794f0) */
    unsigned char cutscene_alpha_b; /* byte (GOT 0x79480) */
    const unsigned *g_total_frame_tab; /* u32[] (GOT 0x79d88) */
    const short *g_skip_tab;           /* 4 x 8 B (GOT 0x79bd0) */
};

unsigned effectstate_total_frame(const EffectState *m, int idx);
int effectstate_map_particle_index(const EffectState *m);
void effectstate_set_map_particle_index(EffectState *m, int v);
int effectstate_weapon_effect_data_index(const EffectState *m);
void effectstate_set_weapon_effect_data_index(EffectState *m, int v);
void effectstate_reset_cutscene_alpha(EffectState *m);
int effectstate_skip_make_effect(const EffectState *m, int id, int frame);

#endif
