# TRAZADO u198 — updateAllParticleObject @0x67d14: los 18 casos (WIP)

Trazado ASM 1:1 con capstone (ELF = Ghidra − 0x10000). Región de casos:
0x67d80..0x68c94. Complementa docs/contract_paperdoll.md §8.7 (despacho
ya cerrado en u150); esta unidad cierra los CUERPOS.

## 0. Estructura real (corrige el despacho de u150)

La función NO es un switch simple: es doble bucle manual (Ghidra fundió
los bucles con el switch):

- Prólogo 0x67d14: r7 = GOT base **0x79eb4** (0x12192+pc @0x67d1e);
  [sp+0x1c] = *(GOT 0x79dc0) = **0x126a44** (contador de objetos);
  [sp+0x18] = índice de objeto, arranca 0.
- 0x68cc0 (bloque condición bucle externo): si idx_obj >= *(0x126a44)
  → epílogo 0x68cd0; si no → 0x67d2a.
- 0x67d2a: r6 = *(GOT 0x79dbc + 4*idx_obj) = **array de punteros a
  registros en 0x126a48** (desreferencia directa, 1 nivel). Si r6==0
  → bl 0x68d68 (epílogo como función = RETURN total, truco bl→pop pc).
- bl 0x68c94 (condición bucle interno): [sp+0xc] = idx_sub; si
  idx_sub >= [r6+0x1c] (nº de sub-partículas) → 0x68ca2 (fin de objeto:
  si byte [r6+0x18] (marca de muerte) != 0 → [r6+0xc] = -1,
  [r6+0x18] = 0, byte **[GOT 0x79da4→(bss)]** = 1 (flag "cambió"), y
  idx_obj++ → 0x68cc0).
- 0x67d42 (cuerpo por sub): r5 = r6 + 0x20 + 0x28*idx_sub (sub-partícula);
  r0 = [r6] (tipo 0..0x11); si > 0x11 → bl 0x68c90 (idx_sub++); si no →
  bl 0x6e9a4 (__gnu_thumb1_case_uhi) → jumptable 0x67d5c (18 casos).

### Registro de objeto (r6)
- +0x00 u32 tipo (0..0x11) · +0x04 u32 id-tabla (índice ×7 en tablas
  rodata) · +0x0c s32 (-1 al morir) · +0x10 s32 emisor x · +0x14 s32
  emisor y · +0x18 u8 marca de muerte · +0x19 u8 estado-siguiente ·
  +0x1c u32 nº sub-partículas · +0x20.. sub[k] (stride 0x28).

### Registro de sub-partícula (r5, 0x28 B) — campos REUTILIZADOS por tipo
- +0x00 u8 estado (máquina por tipo) · +0x04 x · +0x08 y · +0x0c
  destino_x o vel_x · +0x10 destino_y · +0x14 velocidad o vel_y ·
  +0x18 flag (tipo 7/9) · +0x1c índice de imagen · +0x20 s32 frame ·
  +0x24 s32 alpha.

## 1. CORRECCIÓN de la jornada anterior: los "helpers de matemática"

- **0x6baf4 NO es "mul fija": es rand_n(n)** — PRNG del juego:
  xorshift128 (estado 16 palabras en bss via GOT 0x79dc4→0x126a40;
  índice en bss 0x1e9cfc via pools 0x17e1fc/0x4bc78+pc), semilla =
  time(0) + palabra xorshift → srand48 (veneer ARM 0x1ada0→GOT
  0x79f18=**srand48**), rnd de 26 bits combinando 3× lrand48 (0x6bace;
  veneer 0x1ad88→GOT 0x79f10=**lrand48**; 0x1ad94→GOT 0x79f14=**time**),
  resultado = |rnd % n| vía __aeabi_idivmod 0x6ea94; devuelve 0 si n<=0.
- **0x6bbd4(n) = rand_simétrico**: n==0 → 0; si no ±(1..n) con signo al
  50% (vía 0x6bb80(0x32)).
- **0x6bb80(x, %) = rand_porcentual**: idivmod con 0x2710... (helpers de
  probabilidad; detalle en §3).
- **0x6bbf2 = raíz entera** (iterativa, x<<14, __aeabi_idiv 0x6e9b8).
- 0x6e9b8 = veneer __aeabi_idiv (ARM 0x6f060); 0x6ea94 = __aeabi_idivmod.
- 0x6e990 = __gnu_thumb1_case_uqi (switch anidado por estado, casos 9/10).
- 0x6e9a4 = __gnu_thumb1_case_uhi (switch principal).

## 2. Bloques compartidos

- **0x68c8a** = frame++ (sub+0x20) y cae a 0x68c90 (idx_sub++ → siguiente
  sub). 47 b + 12 bl. **0x68c86/0x68c88** = [r6+0x18] = 1 (matar objeto)
  y cae a 0x68c8a.
- **0x68c60** (fin de objeto desde caso): si idx_sub == nºsubs-1:
  si [r6+0x19] != 0 → TODAS las subs estado=2 (bucle r6+0x20+0x28*k,
  strb #2); si == 0 → matar objeto (0x68c86).
- **0x68b08** = estado-3 COMÚN (casos 0/1): x += (dest_x - x)/vel;
  y += (dest_y - y)/vel; alpha -= 0xf; gates de convergencia +9 vs 0x12
  en ambos ejes (si no converge → frame++/siguiente); si converge →
  0x68b48/0x68b4c: [r6+0x19]!=0 → sub.estado=2, ==0 → sub.estado=
  [r6+0x19] (0) y chequeo fin de objeto.
- **0x68a84** = mini-despachador de estado usado en el prólogo de casos
  0/1: estado==3 → 0x68b08; si no → siguiente sub.
- **0x68bf4** = sub.estado = 3; siguiente sub (transición).
- **0x68932** = vel(r0)=5 → 0x68bec (asigna [r5+0x14] = r0? verify) ;
  **0x68936 / 0x68c0e** = variantes estado-3 lineal (idem 0x68b08 pero
  con gate extra frame > 0x14 (20) antes de estado=0).
- Pool GOT usados por los casos (resueltos por R_ARM_RELATIVE):
  0x79dc8→0x7eee0, 0x79dcc→0x7eec0, 0x79dd0→0x7eea8 (tablas rodata,
  filas de 7 palabras indexadas por [r6+4]); 0x79468→0x131008 (cam_x),
  0x7946c→0x131004 (cam_y) — MISMA cámara que drawParticleObject (u169);
  0x791f8→0x1ec190 (scrwidth), 0x79200→0x1ec18c (scrheight),
  0x79210→0x1ec188, 0x79214→0x1ec184; 0x79250→0x1ea100 (flag bit31).

## 3. Casos (estado-2 = init; estado-3 = movimiento; otros estados)

- **Caso 0** 0x67d80 (7 insns): estado2 → 0x6802a (bloque init compartido
  con caso 4); estado3 → 0x68b08 (común); resto → siguiente sub.
- **Caso 1** 0x67d90 (54): estado2 → 0x67d9e: frame=0; img = tabla
  0x7eee0[7*tipo]; alpha=0xff; x = emisor_x + rand(4)*tabla
  0x7eec0[2*(idx_sub%4)]; dy = |emisor_x - x|; y = emisor_y +
  tabla0x7eec0[2*(idx_sub%4)+1] * sqrt(0xe10 - dy*dy) (0x6bbf2);
  dest = (emisor_x, emisor_y); bl 0x68810 (cola: r4 += [sp+4] → 0x68928).
  estado3 → común 0x68b08.
- **Caso 2** 0x67e06 (129): estado2 → 0x67e1a: como caso 1 pero
  dest_x = emisor_x + rand(4)*spread (en +0x0c como VELOCIDAD? no:
  str [r5+0xc] = emisor_x + rand*spread → dest_x), luego sqrt para y →
  [r5+0x10]?? (verify: 0x67fac str [r5+0x10]) — dest_y; luego vel=5
  ([r5+0x14]=5 @0x67fae) y bl 0x68bf4 (estado=3). estado3 → 0x67e98:
  lineal hacia destino con vel; alpha-=0xf; al converger → estado=0 y
  fin-de-objeto (última sub: matar o todas→2). QUIRK: estado 0 = "hecha".
- **Caso 3** 0x67f1e (118): estado2 → 0x67f32: como caso 2 (spread
  distinto: r0=0x3c... img tabla[7*t]); vel=5 @0x67fae; bl 0x68bf4.
  estado3 → 0x67fb6: lineal; alpha-=0xf; si frame<=0xa → frame++/sig;
  si no → estado=0 + fin de objeto.
- **Caso 4** 0x68020 (60): estado2 → **0x6802a compartido**: frame=0;
  img = tabla0x7eee0[7*t] (rand(4) sin sumar aquí: r0=0x50→alpha? no:
  alpha=0xff); x = emisor_x + rand(0x50)*tabla0x7eec0[2*(idx%4)]; y =
  emisor_y + tabla[+1] * rand(0x50); dest=(emisor); bl 0x68932 (vel=5).
  estado3 → 0x680c8: **ÓRBITA**: dx,dy respecto al emisor; rotación
  10°/frame con matriz (1008,-178 / 178,1008)>>10 (cos/sin de 10° en
  Q10); dest también rota; x += (dest_rot-x)/vel; alpha -= **0xa** (no
  0xf); convergencia +9/0x12 → 0x68b4c (fin). QUIRK: alfa distinta.
- **Caso 5** 0x680b4 (99): estado2 → **0x687b0 (compartido con caso 13,
  verify)**; estado3 → 0x680c8 (misma órbita del caso 4).
- **Caso 6** 0x68184 (110): estado2 → 0x68198: emisor = cam+screen
  ([0x131008]+[0x1ec188], [0x131004]+[0x1ec184]) = CENTRO DE PANTALLA;
  frame=0; img tabla[7*t]; alpha=0xff; x,y = emisor; dest_x =
  rand(scrwidth), dest_y = rand(scrheight); bl 0x68930 (str dest_y; vel=5).
  estado3 → 0x681f8: lineal; **alpha = 0x7d/0xff por rand_porcentual
  0x6bb80(0x4b)** (parpadeo); al converger: [r6+0x19]==0 → bl 0x68b60
  (estado=[r6+0x19]=0); NUEVO dest aleatorio (rand(scrwidth/scrheight)),
  vel = rand(5)+5; frame++.
- **Caso 7** 0x6827c (78): estados 1/2/3 con branches explícitos:
  estado1 → 0x68296 (INIT: frame=0; img = tabla[7*t + rand(4)]; x =
  emisor_x + rand_sim(0x19); y = emisor_y - rand(0x32); vel_x =
  rand_sim(estado==1 → ±1)?? (r0=[sp+4]=(s8)estado → rand_sim(1));
  dest_y = emisor_y - 0x32; rand(3)+1 → b 0x68700 (comparte con 13).
  estado2 → 0x682e6 (variantes: img tabla[7t+rand(4)], rand_sim(0x19),
  rand_sim(0xa), rand_sim(1), dest_y = emisor_y-0x32...). estado3 →
  0x68392: si [r5+0x18]==0 y bit31 [0x1ea100]==0 → x += [r5+0xc]
  (VEL_X); y = y - [r5+0x14]?? (r3 = y - vel... verify signo);
  alpha -= 0xa; b 0x68680 (cola caso 12). CAMPOS REUTILIZADOS: +0x0c
  como vel_x, +0x18 flag, +0x14 como desplazamiento vertical.
- **Caso 8** 0x6832c (65): estado2 → 0x68342 (como 7 estado-2 con
  dest_y = emisor_y - 0x12 y rand_sim(0xa)); estado3 → 0x68392 (compartido
  con 7).
- **Caso 9** 0x683ba (89): estado (s8)>3 → siguiente; si no **switch
  anidado uqi 0x6e990** con tabla en 0x683ca: estado0→0x684ca,
  estado1→0x683ce, estado2→0x683ec, estado3→0x6844c. estado1 pone
  emisor = cam+screen (como caso 6) y b 0x684b0; estado2 → 0x683ec:
  frame=**0 fijo** (movs r3,#0; str [r5+0x20] — no rand(4) aquí? verify
  0x683ee: rand(4) con r0=4 antes); img tabla[7t]; alpha=0xff; x =
  emisor_x + rand_sim(scrheight?? pool 0xfffff35c→0x79210→0x1ec188)...
  (verify amplitudes); dest_x = rand_sim(1); dest_y = y - rand(0xa) -
  0x28; vel = rand(3)+2; b 0x68700. estado3 → 0x6844c: como 0x68392 +
  gate [r5+0x10] (dest_y): si y-vel >= dest_y → frame++/sig; si no →
  b 0x68594.
- **Caso 10** 0x6847e (48): igual estructura que 9 (ldrsb + uqi 0x6848a,
  tabla en 0x6848e). (cuerpos en 0x6848e..0x685a4, verify)
- **Casos 11-16** 0x685a4 / 0x6868a / 0x6879e / 0x688b8 / 0x689ba /
  0x68a7a: (WIP — trazado en curso)
- **Caso 17** = default: target 0x68b70 == fin de tabla → cae en la cola
  común (verify exacto).

## 4. Estado de la unidad

- u198 WIP: despacho + helpers + casos 0-10 trazados; faltan cuerpos
  11-16 y verificaciones puntuales marcadas "verify".
- Próximo: completar casos 11-16, colas compartidas (0x68700, 0x6865a,
  0x68680, 0x6868a+0x14, 0x687b0, 0x68928, 0x68bec, 0x68b48, 0x68b60),
  escribir §8.7 final en contract_paperdoll.md, corregir la fila de
  SUBSISTEMAS.md, cerrar ESTADO-ALFA.
