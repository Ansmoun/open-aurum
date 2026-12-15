# Contrato MASCOTAS (PET)

## 1. updateAllPet 0x5ba94 (56 B) + deletePet 0x5bd10 (76 B) — u243 (CERRADOS trazado 1:1, sin port)

dynsym: updateAllPet #1887 (0x5ba95, 56 B), deletePet #1799 (0x5bd11,
76 B).

### 1.1 Globals

| slot | *slot | papel |
|---|---|---|
| 0x796d8 | 0x11c941 | array de pets (bss) — updateAllPet |
| 0x796d0 | (pool) | literal del umbral — ver 1.2 |
| 0x79c70 | 0x11c474 | array de punteros a pets (idx<<2) — deletePet |
| 0x79420 | 0x116508 | fieldMap (único, cf. u204) |

Callees: cPtO 0x60d10 (PORTADA, camera), removeUnitPosition 0x23598
(PORTADA 1:1+golden), freePet 0x46d64 (PORTADA? dynsym; ver callers).

### 1.2 updateAllPet() — 0x5ba94..0x5bac2

```
base = *(0x796d8) = 0x11c941;  limit = base + 0x18;
thr  = pool @0x5bac8 (r4, literal 0x752f?? — ver NOTA);
for (p = base; p != limit; p += 4) {          /* ldm r3!, {r1} @0x5baa4 */
    pet = *p;
    if (pet == 0) continue;
    t = *(u16*)(pet + 0xac) + 1;              /* ldrh/adds/u16 wrap */
    *(u16*)(pet + 0xac) = t;
    if (t > thr) *(u16*)(pet + 0xac) = 0;     /* strh r0 (0) @0x5baba */
}
```

NOTA (a resolver al portear): el segundo pool (`ldr r4,[pc,#0x2c]
@0x5ba98` → palabra @0x5bac8 = 0x0000752f) se usa como umbral de
comparación `cmp r2, r4 / bls` — el literal 0x752f (29999) es un
contador grande plausible, pero coincide con el inicio del string
"KEY_STR_2938" en rodata: HIPÓTESIS de literal-embebido del compilador
(pool-data), no un slot GOT (no hay `add r4, pc`). Anotado como
HIPÓTESIS; el trazado manda.

SIN callers BL (blsweep 0) — patrón vtable/callback como u192/u239.

### 1.3 deletePet(int idx /*r0*/) — 0x5bd10..0x5bd54

```
pet = *(u32*)(*(0x79c70) + idx*4);            /* lsls r6, r0, #2 */
x = cPtO(0x60d10, *(s16*)(pet + 0x92), 0);    /* @0x5bd24 */
y = cPtO(0x60d10, *(s16*)(pet + 0x94), 0);    /* @0x5bd32 */
removeUnitPosition 0x23598(*(0x79420) = fieldMap, x, y, 0);  /* @0x5bd44,
    r3 = (s8)pet[0] via ldrsb */
freePet 0x46d64(pet);                          /* @0x5bd4a */
*(u32*)(*(0x79c70) + idx*4) = 0;               /* @0x5bd50 */
```

Caller ÚNICO (blsweep): updateSkillBuff 0x57dd8 (PORTADA, skill.c)
bl @0x57e1c — tras `cmp *(fieldMap), r3-1` (@0x57e12-18).
