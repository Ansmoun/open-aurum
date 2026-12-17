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

/* ---- u-BM5.71: drawDialog @0x4ac54 ------------------------------------- */

/* Env de raydlg_draw_dialog. Todos los campos de estado son punteros a
 * la memoria del driver (el binario los lee via slots GOT anclados en
 * 0x79eb4; imagen R_ARM_RELATIVE verificada uno a uno):
 *   dialogue_counter  *(0x110938)  GOT 0x799e8  int (guard > 0 -> return)
 *   scrwidth          *(0x1ec190)  GOT 0x791f8  int (GL_SetCurrentBuffer)
 *   dialog_black_flag *(0x110953)  GOT 0x79524  byte (rama A)
 *   current_dialog_num *(0x110870) GOT 0x793ac  int (idx)
 *   dialog_head_number (0x110954) GOT 0x79a00  s16[] (buffer de dialogo)
 *   base_img           0x11c7b4    GOT 0x792bc  u32[] (+0x68 retrato,
 *                                               +0x78 marco; == st_aux
 *                                               del box u-BM5.68)
 *   dialog_spot_flag  *(0x110952)  GOT 0x79528  byte (rama B)
 *   dialog_block_dptr  (0x110874) GOT 0x79a04  u32[] (strings)
 *   temp_dialog_line   (0x1109b8) GOT 0x79a08  u32 (store)
 *   dialog_monologue_end *(0x110950) GOT 0x799f0 byte (store ret 0x624c4)
 *   dialogue_black_counter *(0x110951) GOT 0x799ec byte (s8)
 *   dialog_width      *(0x11093c)  GOT 0x79438  int
 *   cx / cy           *(0x1ec188) / *(0x1ec184) GOT 0x79210/0x79214
 *   scrheight         *(0x1ec18c)  GOT 0x79200  int
 *   cback_buffer       (0x1d64a8)  GOT 0x7947c  int (deref -> arg)
 *   hero_id           *(0x11c5a1)  GOT 0x794a4  byte
 *   dialog_head_img    (0x11085c)  GOT 0x798bc  u32 (handle)
 *   dialog_img_number *(0x7d110)   GOT 0x796b0  byte
 *   cut_scene_effect_gray *(0x106994) GOT 0x794f0 byte (s8, modo 3)
 *   dialog_start_x    *(0x110944)  GOT 0x79430  int
 *   dialog_start_y    *(0x110940)  GOT 0x79434  int
 *   char_name          0x102210    GOT 0x797e0  u8[] (stride 0x39)
 * La caja 0x618ac va REAL via raydlg_draw_game_ui_dialogue_box (box;
 * st_aux = base_img, el mismo slot GOT 0x792bc del binario).
 * Hooks (patron zone/raydlg; NULL = no-op, el golden usa dobles que
 * graban): draw_char_string 0x624c4 (devuelve u8), draw_text_image
 * 0x622cc, get_image_prop 0x6bff2, set_font_type 0x6c278,
 * set_bufop_level 0x692b0, buffer_effect 0x69968, draw_image 0x6964a,
 * draw_image_ex 0x69736, draw_string 0x6c414, set_color 0x69228,
 * fill_box 0x69370. */
typedef struct RayDlgDialogEnv {
    const int *dialogue_counter;
    const int *scrwidth;
    const unsigned char *dialog_black_flag;
    const int *current_dialog_num;
    short *dialog_head_number;   /* el binario hace strh self-write @0x4ada4 */
    const unsigned int *base_img;
    const unsigned char *dialog_spot_flag;
    const unsigned char *const *dialog_block_dptr;
    const unsigned char **temp_dialog_line;
    unsigned char *dialog_monologue_end;
    const signed char *dialogue_black_counter;
    const int *dialog_width;
    const int *cx;
    const int *cy;
    const int *scrheight;
    const int *cback_buffer;
    const unsigned char *hero_id;
    const unsigned int *dialog_head_img;
    const unsigned char *dialog_img_number;
    const signed char *cut_scene_effect_gray;
    const int *dialog_start_x;
    const int *dialog_start_y;
    const unsigned char *char_name;

    void (*set_color)(unsigned int c);
    void (*fill_box)(int x, int y, int w, int h, int align, int mode);
    unsigned char (*draw_char_string)(const unsigned char *s, int x,
                                      int y, int w, int font);
    void (*set_font_type)(int t);
    void (*draw_text_image)(const unsigned char *s, int x, int y,
                            int w, int font);
    void (*set_bufop_level)(int v);
    void (*buffer_effect)(int id, int y, int w, int h, int a5, int buf);
    void (*draw_image)(unsigned int img, int x, int y, int a4, int a5);
    void (*draw_image_ex)(unsigned int img, int x, int y, int a4,
                          int mode, int flag);
    int (*get_image_prop)(unsigned int handle, int prop);
    void (*draw_string)(const unsigned char *s, int x, int y, int font);

    RayDlgBoxEnv box;           /* drawGameUIDialogueBox 0x618ac */
} RayDlgDialogEnv;

/* drawDialog @ELF 0x4ac54..0x4af16 (Thumb, dynsym sz 0x338; trazado
 * insn-a-insn en u-BM5.71, coincide con c05_fase2_retrazado.md §41
 * u317 salvo 2 erratas corregidas alli mismo: 1er arg de
 * drawCharString = dialogBlockDPTR[idx] (no 0xffffff; verificado en el
 * cuerpo 0x624c4: adds r7,r0 + ldrb [r7,r3]) y orden (CX, SCRHEIGHT,
 * SCRWIDTH, 0x64) de la caja confirmado). Estructura:
 *  - guard @0x4ac62-66: *dialogue_counter > 0 -> return.
 *  - rama A (black != 0) @0x4ac90-96: set_color(0) + fill_box(0, 0,
 *    SCRWIDTH, SCRHEIGHT, 0, 0); cae al bloque compartido con B.
 *  - rama B (black == 0, spot != 0) @0x4acaa: set_color(0xffffff).
 *  - compartido @0x4acb0-d66: *temp_dialog_line = DPTR[idx]; head =
 *    (s16)head_number[idx]; head == 0x6a -> *dialog_monologue_end =
 *    (u8)draw_char_string(*temp_dialog_line, CX - (dialog_width >> 1),
 *    CY - 0x32, dialog_width, 0x14) -> tail; head 0x6b/0x6e ->
 *    set_font_type(3), draw_text_image(*temp_dialog_line, CX - 0x6e,
 *    CY - 0x19, 0xdc, 0x1e), set_font_type(1), a = (s8)
 *    dialogue_black_counter: a > 0x23 -> a -= 0x23; a <= 4 -> a = 5-a;
 *    5..0x23 -> sin efecto (tail); set_bufop_level(a);
 *    buffer_effect(0, CY - 0xa, SCRWIDTH, 0x28, 5, *cback_buffer).
 *  - tail A/B @0x4ad5a: draw_image(base_img[0x78/4], SCRWIDTH - 0x3c,
 *    2, 0, 0).
 *  - rama C (ambas flags 0) @0x4ad6c-af02: v = (u16)head_number[idx];
 *    v > 0x121 -> tail; (s16)v <= 0xe -> remap por hero_id (raw == 1
 *    -> 5; (s8) == 2 -> 0xa; (s8) == 0 -> 0; otro sin escritura) strh
 *    self-write; head = (s16) re-leido; x = 0; head > 0xb -> x =
 *    SCRWIDTH - prop(*dialog_head_img, 0) si handle != 0; si
 *    dialog_img_number <= 0x7f y handle != 0: hh = prop(handle, 1) +
 *    (x != 0 ? 0x64 : 0), y = SCRHEIGHT - hh, modo = (s8)
 *    cut_scene_effect_gray: 3 -> draw_image_ex(handle, x, y, 0, 3, 0);
 *    otro -> draw_image(handle, x, y, 0, 0); caja real
 *    raydlg_draw_game_ui_dialogue_box(CX, SCRHEIGHT, SCRWIDTH, 0x64,
 *    7, 0xe, 1); tw = prop(base_img[0x68/4], 0), th = prop(, 1); si
 *    x != 0 -> x = SCRWIDTH - tw; y = SCRHEIGHT - 0x64 - th;
 *    draw_image(base_img[0x68/4], x, y, 0, 1); set_color(0xf9c408);
 *    set_font_type(2); draw_string(char_name + 0x39*head, x + tw/2,
 *    y + th/2, 4); *temp_dialog_line = DPTR[idx]; set_color(0xefdcb0);
 *    draw_text_image(*temp_dialog_line, dialog_start_x,
 *    dialog_start_y - 6, dialog_width, 0x2d); set_font_type(1).
 *  - cola comun C @0x4af06: draw_image(base_img[0x78/4], SCRWIDTH -
 *    0x3c, 2, 0, 0). */
void raydlg_draw_dialog(RayDlgDialogEnv *env);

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
