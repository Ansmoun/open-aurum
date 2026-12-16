/* raydlg.h — port del cajon de dialogos de rayapp (u-BM5.68).
 *
 * NOTA: estas filas de la matriz viven como adaptaciones de COORD en
 * rayapp.c; hasta que COORD autorice moverlas/cablearlas alli, la
 * implementacion 1:1 vive aqui con golden propio (alternativa
 * "driver con dobles" propuesta por buzón el dia 16).
 *
 * Contrato: docs/ASM-VERIFICACION.md fila 0x618ac (Ghidra 0x718ac).
 */
#ifndef RAYDLG_H
#define RAYDLG_H

/* Env de raydlg_draw_game_ui_dialogue_box. st_box = *(GOT 0x79d30) =
 * 0x11c8b4 (struct de estado del box; el port lo posee el driver);
 * st_aux = *(GOT 0x792bc) = 0x11c7b4 (solo se lee +8 bytes =
 * st_aux[2], valor pasado como 5o arg del inner). draw_inner = bl
 * 0x6131c @0x61950 (el dibujador del box; en el golden va como doble
 * que graba los 8 args; NULL = no-op, patron zone.h). inner_args
 * guarda los 8 args de la ultima llamada (r0..r3 + 4 de stack). */
typedef struct RayDlgBoxEnv {
    int *st_box;                /* @0x11c8b4 */
    const int *st_aux;          /* @0x11c7b4 (solo +8) */
    void (*draw_inner)(int x, int y, int w, int h, int aux8,
                       int *st_box, int off, int mode);
    int inner_args[8];
    int inner_n;
} RayDlgBoxEnv;

/* drawGameUIDialogueBox @ELF 0x618ac..0x61956 (Thumb, verificado con
 * capstone en u-BM5.68; matriz fila 0x618ac/0x718ac rayapp.c). Args
 * asm: r0=x, r1=y, r2=w, r3=h, stack: a5 (5o, align), a6 (6o),
 * a7 (7o, modo de offset).
 *  - bl GRP_SetAlign 0x6ccaa @0x618c8 con (&x, &y, w, h, a5): el 5o
 *    arg sale por [sp] (escrito en 0x618ba con a5); x/y quedan
 *    modificados en sitio. REAL via grp_set_align.
 *  - struct st_box: byte +0x20 = 0 (strb [r4+1+0x1f] @0x618d2);
 *    +0x24 = 0xff (str @0x618d6).
 *  - si a6 == 0xe @0x618d8-dc: +8 = 0x14, +0xc = 0x30, +0 = 0, +4 = 0
 *    (r3 = 0), +0x10 = 7, +0x14 = 0x18, +0x18 = 6, +0x28 = 0x2d2e59
 *    (pool @0x6195c; puntero a funcion Thumb 0x2d2e58 en el binario,
 *    se guarda el valor crudo), +0x1c = 0x10, +0x24 = 0xcc (pisa el
 *    0xff).
 *  - offset segun a7 @0x61902-30: a7==1 -> off = (0x1e*w)/0x64 + 0x2a
 *    (__divsi3 0x6e9b8, firma); a7==2 -> off = (0x46*w)/0x64 - 0x2a;
 *    otro -> off = 0. mode = 0x17 si a7 es 1 o 2, si no 0.
 *  - bl 0x6131c @0x61950 con r0=x, r1=y (post-align), r2=w, r3=h y
 *    stack [sp]=st_aux[2] (*(0x11c7bc), leido @0x6193c), [sp+4]=st_box,
 *    [sp+8]=x + off - (mode >> 1) (asrs @0x61944), [sp+0xc]=mode. */
void raydlg_draw_game_ui_dialogue_box(RayDlgBoxEnv *e, int x, int y,
                                      int w, int h, int a5, int a6,
                                      int a7);

/* ---- u-BM5.69: loadCutSceneImage @0x470c0 ----------------------------- */

/* Env de raydlg_load_cutscene_image. mode = *(GOT 0x794fc) (variable
 * de modo de cutscene, leida con ldrsh @0x470cc); imgs = *(GOT
 * 0x79994) = 0x110008 (6 handles u32); create_image = bl 0x60280
 * (createImage, hook con la firma establecida en effectimg.h/
 * particle.h; en el golden va como doble que graba slot y path; NULL =
 * no-op). log registra '0'..'5' (rama A) o '0'..'4' (rama B) en orden
 * de llamada. */
typedef struct RayDlgCutsceneEnv {
    const unsigned short *mode;
    unsigned int *imgs;
    int (*create_image)(unsigned int *slot, const char *path);
    unsigned char log[8];
    int log_n;
} RayDlgCutsceneEnv;

/* loadCutSceneImage @ELF 0x470c0..0x4719c (Thumb, verificado con
 * capstone en u-BM5.69; matriz fila 0x470c0/0x570c0 rayapp.c).
 * mode = (s16)*mode: 0 -> rama A, 1 -> rama B, otro -> return.
 * Rama A @0x470d8-47140: para i en 0..5, si imgs[i] == 0 ->
 * createImage(&imgs[i], path_A[i]) con
 *   path_A = { "res/img/effect/effect_244.png" @0x76d5f,
 *              "res/img/effect/effect_278.png" @0x76d7d,
 *              "res/img/effect/effect_279.png" @0x76d9b,
 *              "res/img/effect/effect_33.png"  @0x76db9,
 *              "res/img/effect/effect_208.png" @0x76dd6,
 *              "res/img/effect/effect_209.png" @0x76df4 }.
 * Rama B @0x47142-47198: i en 0..3 igual con
 *   path_B = { "res/img/effect/effect_191.png" @0x76e12,
 *              "res/img/effect/effect_290.png" @0x76e30,
 *              "res/img/effect/effect_291.png" @0x76e4e,
 *              "res/img/effect/effect_292.png" @0x76e6c };
 * y el 5o (QUIRK del original, fiel): chequea imgs[4] (+0x10)
 * @0x4718a-8e pero llama createImage(&imgs[3], path_B[4])
 * ("res/img/effect/effect_294.png" @0x76e8a) porque r0 = r4+0xc
 * (adds r0,#0xc @0x47194). No corregir: espejo 1:1. */
void raydlg_load_cutscene_image(RayDlgCutsceneEnv *env);

#endif
