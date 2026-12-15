# TRAZADO u198 — updateAllParticleObject @0x67d14: los 18 casos (CERRADO)

Trazado ASM 1:1 con capstone (ELF = Ghidra − 0x10000). Región de casos:
0x67d80..0x68c94; limpieza 0x68cd0..0x68d68. Complementa
docs/contract_paperdoll.md §8.7 (versión final, u198). Volcado crudo:
`/tmp` perdido entre jornadas — las direcciones citadas se reproducen con
el trazador (capstone + resolución de pools) contra el .so.

## 0. Estructura real (corrige el despacho de u150)

La función NO es un switch simple: es doble bucle manual (Ghidra fundió
los bucles con el switch):

- Prólogo 0x67d14: r7 = GOT base **0x79eb4** (0x12192+pc @0x67d1e);
  [sp+0x1c] = *(GOT 0x79dc0) = **0x126a44** (contador de objetos);
  [sp+0x18] = índice de objeto, arranca 0.
- 0x68cc0 (condición bucle externo): si idx_obj >= *(0x126a44)
  → limpieza 0x68cd0; si no → 0x67d2a.
- 0x67d2a: r6 = *(0x126a48 + 4*idx_obj) (**array de punteros**,
  1 desreferencia). Si r6==0 → bl 0x68d68 (epílogo como función =
  RETURN total, truco bl→pop pc).
- 0x68c94 (condición bucle interno): [sp+0xc] = idx_sub; si
  idx_sub >= [r6+0x1c] (nsubs) → 0x68ca2 (fin de objeto: si byte
  [r6+0x18] (marca de muerte) != 0 → [r6+0xc] = -1, [r6+0x18] = 0,
  byte *(0x126a40) = 1 (flag "hubo muertes"), idx_obj++ → 0x68cc0).
- 0x67d42 (cuerpo por sub): r5 = r6 + 0x20 + 0x28*idx_sub; r0 = [r6]
  (tipo 0..0x11); si > 0x11 → bl 0x68c90 (siguiente sub); si no →
  bl 0x6e9a4 (__gnu_thumb1_case_uhi) → jumptable 0x67d5c (18 halfwords).
- **Limpieza post-bucle 0x68cd0** (NUEVA, no estaba en u150): si
  *(u8)0x126a40 == 0 → epílogo; si no, flag=0 y
  1) selection sort DESCENDENTE por [rec+0x0c] sobre 0x126a48[0..count)
     (0x68cda..0x68d1a, con swap): vivos (+0xc>=0) primero, muertos (-1)
     al final;
  2) cuenta de vivos: escaneo mientras [rec+0x0c] >= 0
     (0x68d1c..0x68d30) → *(u32)0x126a44 = nº vivos (0x68d38);
  3) selection sort ASCENDENTE por [rec+0x0c] entre vivos
     (0x68d3a..0x68d66).
  QUIRK: los muertos no se liberan; quedan tras `count` para
  reutilización por el spawner.

### Registro de objeto (r6)
- +0x00 u32 tipo (0..0x11) · +0x04 u32 id-tabla (índice ×7 en tablas
  rodata) · +0x0c s32 prioridad/-1 muerto · +0x10 s32 emisor x ·
  +0x14 s32 emisor y · +0x18 u8 marca de muerte · +0x19 u8
  estado-siguiente · +0x1c u32 nº sub-partículas · +0x20.. sub[k]
  (stride 0x28).

### Registro de sub-partícula (r5, 0x28 B) — campos REUTILIZADOS por tipo
- +0x00 u8 estado · +0x04 x · +0x08 y · +0x0c destino_x **o** vel_x ·
  +0x10 destino_y · +0x14 velocidad **o** desplazamiento · +0x18 flag
  (drift) · +0x1c índice de imagen · +0x20 s32 frame · +0x24 s32 alpha.

## 1. CORRECCIÓN de la jornada anterior: los "helpers de matemática"

- **0x6baf4 NO es "mul fija": es rand_n(n)** — PRNG del juego:
  xorshift128 (estado 16 palabras en bss; índice en bss 0x1e9cfc via
  pools 0x17e1fc/0x4bc78+pc), semilla = time(0) + palabra xorshift →
  srand48 (veneer ARM 0x1ada0→GOT 0x79f18=**srand48**), rnd de 26 bits
  combinando 3× lrand48 (0x6bace; veneer 0x1ad88→GOT 0x79f10=
  **lrand48**; 0x1ad94→GOT 0x79f14=**time**), resultado = |rnd % n| vía
  __aeabi_idivmod 0x6ea94; devuelve 0 si n<=0.
- **0x6bbd4(n) = rand_sim(n)**: n==0 → 0; si no ±(1..n), signo negado
  cuando 0x6bb80(0x32) != 0.
- **0x6bb80(p) = rand_pct(p)**: r = rand(10000); p<=0 → 0; p>100 → 1;
  si 100%p != 0 → (r%100) < p; si 100%p == 0 → (r % (100/p)) == 0.
  QUIRK ASM literal: para p que divide 100 (p.ej. 50) la probabilidad
  real es (100/p)/10000, no p% (p=50 → 0.02%). Probable intención 50%.
- **0x6bbf2 = isqrt(x)** (iterativa, x<<14, __aeabi_idiv 0x6e9b8→ARM
  0x6f060).
- 0x6e9b8 = veneer __aeabi_idiv; 0x6ea94 = __aeabi_idivmod;
  0x6e990 = __gnu_thumb1_case_uqi (switch anidado por estado, casos
  9/10); 0x6e9a4 = __gnu_thumb1_case_uhi (switch principal).

## 2. Bloques compartidos

- **0x68c8a** = frame++ (sub+0x20) y cae a 0x68c90 (idx_sub++ →
  siguiente sub). **0x68c86/0x68c88** = [r6+0x18] = 1 (matar objeto) →
  0x68c8a.
- **0x68c60** (fin de objeto desde caso): si idx_sub == nsubs-1:
  si [r6+0x19] != 0 → TODAS las subs estado=2 (bucle strb #2); si == 0
  → matar objeto (0x68c86).
- **0x68bec/0x68bf2** = vel = rand(r0) + c: callers fijan r0 y el
  offset — 0x68932 (r0=5,+5) · 0x68bea (r0=3,+5) · 0x68a44 (r0=2,+3) ·
  0x68b04 (r0=3,+6) · 0x68658/0x68766 (r0=3,+3) · 0x682e2/0x6838e
  (r0=3,+1) · 0x684c0 (r0=0x32,+1).
- **0x6876c** = sub->+0x18 (flag drift) = rand(r0), r0 = estado o 2, o
  idx_sub en el caso 12 (QUIRK).
- **0x68bf4** = sub.estado = 3 → siguiente sub.
- **0x68b08** = estado-3 COMÚN (casos 0/1/16, cola 15): x +=
  (dest_x-x)/vel; y += (dest_y-y)/vel; alpha -= 0xf; gates
  (x_nuevo - x_viejo)+9 <= 0x12 (0x68b3e) Y (y_nuevo - dest_y)+9 <=
  0x12 (0x68b48) — QUIRK: gate X mide el DELTA, gate Y la DISTANCIA al
  destino; si no converge → 0x68c8a; si converge → 0x68b54:
  [r6+0x19]!=0 → sub.estado=2; ==0 → sub.estado=0 +, si última sub,
  matar objeto (0x68b6e→0x68c86).
- **Variantes lineales con gate temporal** `frame > 0x14` (20 frames)
  antes de estado=0: 0x68936 (caso 14), 0x68834 (caso 13), 0x68c0e
  (caso 17).
- **Órbita 0x680c8** (casos 4/5): rotación 10°/frame, matriz Q10
  (1008,-178 / 178,1008)>>10; dest rota igual; x += (dest_rot-x)/vel;
  alpha -= 0xa; convergencia → 0x68b4c.
- Pool GOT usados por los casos (resueltos por R_ARM_RELATIVE):
  0x79dc8→0x7eee0 (imgs, filas de 7 words indexadas por [r6+4]),
  0x79dcc→0x7eec0 (signos %4 {1,1}{1,-1}{-1,1}{-1,-1}),
  0x79dd0→0x7eea8 (signos %3); 0x79468→0x131008 (cam_x),
  0x7946c→0x131004 (cam_y) — MISMA cámara que drawParticleObject (u169);
  0x791f8→0x1ec190 (scrw), 0x79200→0x1ec18c (scrh), 0x79210→0x1ec188,
  0x79214→0x1ec184; 0x79250→0x1ea100 (flag bit31 = inhibe drift x).

## 3. Casos (estado-2 = init; estado-3 = movimiento)

Común a casi todos los state-2: frame=0 (+0x20), alpha=0xff (+0x24),
img = tabla0x7eee0[7*tipo + rand(4)] (salvo 0/1/4/5/13/15/16 sin rand,
6 sin rand). Detalle completo por caso: docs/contract_paperdoll.md
§8.7.5 (versión final u198). Resumen con direcciones:

- **Caso 0** 0x67d80: estado2 → 0x6802a (compartido con 4); estado3 →
  0x68b08; resto → siguiente sub.
- **Caso 1** 0x67d90: dest = em ± (rand(100), rand(100)+30) con signos
  0x7eec0[2*(idx%4)]; vel = rand(5)+5; estado 3 → 0x68b08.
- **Caso 2** 0x67e06: nace en círculo r=60 (isqrt(0xe10-dx²)), dest =
  centro, vel 5 fija; converger → estado 0 + fin de objeto. Implosión.
- **Caso 3** 0x67f1e: nace en centro, dest = círculo r=60, vel 5; fin
  por TIEMPO frame>0xa. Explosión.
- **Caso 4** 0x68020: init compartido 0x6802a (±rand(0x50) en ambos
  ejes, signos %4); dest = emisor; vel = rand(5)+5; estado 3 = órbita
  0x680c8 (alpha -0xa).
- **Caso 5** 0x680b4: estado2 → 0x687b0 (compartido con 13); estado3 →
  órbita 0x680c8.
- **Caso 6** 0x68184: emisor = centro de pantalla (cam+0x1ec188 /
  cam+0x1ec184); dest = (rand(scrw), rand(scrh)); vel = rand(5)+5;
  alpha = 0xff si rand_pct(0x4b) si no 0x7d (parpadeo 75/125); al
  converger → estado 0 + NUEVO destino aleatorio + vel rand(5)+5.
  Retícula que salta por la pantalla.
- **Caso 7** 0x6827c: estados 1/2/3 explícitos; init: x = em +
  rand_sim(0x19)/rand_sim(0x14), y = em - rand(0x32)/em+rand_sim(0xa);
  vel_x = rand_sim(1); dest_y = em-0x32; vel = rand(3)+1; flag =
  rand(2); estado3 0x68392: x += vel_x (si flag==0 y bit31
  0x1ea100==0), y -= vel (sube), alpha -= 0xa; gate dest → 0x68680.
  Brasa ascendente con drift.
- **Caso 8** 0x6832c: init (0x68342): x = em + rand_sim(9), y = em +
  rand_sim(0xa), dest_y = em-0x12, vel = rand(3)+1, flag = rand(2);
  estado3 → 0x68392 (compartido con 7).
- **Caso 9** 0x683ba: switch anidado uqi (tabla 0x683ca: 0→0x684ca,
  1→0x683ce, 2→0x683ec, 3→0x6844c). estado1 (0x683ce): emisor = cam +
  0x1ec188 / cam + (0x1ec184)>>1 (mitad); frame=0; vel = rand(0x32)+1
  (espera 1..50 frames); sub.estado=0. estado0 (0x684ca): frame++;
  frame>vel → estado 2. estado2 (0x683ec): x = em + rand_sim(0x1ec188);
  y = em + rand_sim(0x1ec184); dest_x = rand_sim(1); dest_y = y -
  rand(0xa) - 0x28; vel = rand(3)+2; flag = rand(2); estado 3.
  estado3 (0x6844c): drift x + y -= vel; gate: y-vel >= dest_y → sigue;
  converge → 0x68594: [r6+0x19]==0 → estado 0 (espera) ; si no frame=0,
  estado=1 (re-ancla emisor). Ciclo espera-subida.
- **Caso 10** 0x6847e: mismo uqi (tabla 0x6848e: 0→0x684ca, 1→0x68492,
  2→0x68500, 3→0x68566). estado2 (0x68500): y = em +
  rand_sim((0x1ec184)>>1); dest_y = y + 0x1ec184 + rand(0x1ec184) (bajo
  pantalla); vel = rand(5)+3; estado3 (0x68566): y += vel (baja);
  alpha -= 5; gate: y+vel > dest_y → fin. Nieve/lluvia.
- **Caso 11** 0x685a4: estado1 (0x685ba): x = em + rand_sim(0x1ec188);
  y = em + rand(0x1ec184); dest_y = -0xa (arriba de pantalla); vel =
  rand(3)+3; flag = rand(1)=0. estado2 (0x68608): y = em + rand(0x32);
  flag = rand(2). estado3 (0x68660): drift x; y -= vel; gate
  0x68680: y-vel >= -0xa → sigue; converge → 0x68b54. Sube hasta salir.
- **Caso 12** 0x6868a: estado1 (0x6869e)/estado2 (0x68706): x = em +
  rand_sim(0x1ec188); y = em + rand_sim(0x1ec184); dest_x =
  rand_sim(idx_sub) (QUIRK: amplitud = índice de sub, r4, 0x686e6);
  dest_y = 0x1ec184 + 0xa; vel = rand(3)+3; flag = rand(idx_sub)
  (0x6876a). estado3 (0x68774): y += vel (baja); gate → 0x68b54.
- **Caso 13** 0x6879e: estado2 → 0x687b0 (compartido con 5): ±rand(0x50)
  signos %4, dest = emisor, vel = rand(5)+5; estado3 → 0x68834 (lineal +
  gate temporal).
- **Caso 14** 0x688b8: estado2 (0x688ca): ±rand(0x50) con signos %3
  (0x7eea8); vel = rand(5)+5; estado3 → 0x68936 (lineal + gate
  temporal).
- **Caso 15** 0x689ba: estado2 (0x689cc): img tabla[7t] (sin rand);
  radio = rand(0x1e)+0x14 (20..49), signos %4; vel = rand(2)+3;
  estado3 0x68a48: lineal con alpha -= 0x19 (25, decae rapidísimo,
  0x68a76); convergencia → 0x68b38/0x68b4c.
- **Caso 16** 0x68a7a: estado2 (0x68a8c): img tabla[7t]; radio =
  rand(0x3c)+0x14 (20..79), signos %4; vel = rand(3)+6; estado3 →
  0x68b08 (común).
- **Caso 17** 0x68b70: estado2 (0x68b82): radio = rand(0x32), signos %3
  (0x7eea8); vel = rand(3)+5; estado3 → 0x68c0e (lineal + gate
  temporal). SÍ tiene handler propio (corrige nota u150 "cae al
  default").

## 4. Estado de la unidad: CERRADA (u198)

- Despacho, helpers PRNG (rand_n/rand_sim/rand_pct/isqrt), bloques
  compartidos, 18 casos y limpieza post-bucle: trazados y documentados
  en docs/contract_paperdoll.md §8.7 (final). SUBSISTEMAS.md actualizado
  (FALTANTE → ENTENDIDO).
- Único punto marcado HIPÓTESIS: intención original de rand_pct para p
  que divide 100 (el ASM es literal; §8.7.3 del contract).
