/* dialog.h — subsistema de dialogos.
 *
 * Evidencia binaria: loadDialogBuffer @0x5a77c (Ghidra) + readDataByte/
 * readDataShort/readDataString @0x59a2c/0x59a50/0x59c60.
 *
 * Formato REAL (discrepancia con docs/Aurum.md §7.2 "Esquema B": gana el binario):
 *
 *   struct DialogFile {
 *       uint8_t count;                    // readDataByte
 *       struct {
 *           uint16_t speaker;             // readDataShort, little-endian
 *           uint16_t len;                 // readDataShort, little-endian
 *           uint8_t  text[len];           // readDataString (len B + NUL)
 *       } entries[count];
 *   };
 *
 * Ruta por idioma (sprintf en 0x86f8b/0x86f94/0x76fb1, ELF):
 *   lang==0 -> "res/EDIADATA%d.dat" (ingles), lang==2 -> "res/JDIADATA%d.dat"
 *   (japones), resto -> "res/diaData/diaData_%d.dat" (coreano, EUC-KR).
 *   El port anade lang==1 -> "res/SDIADATA%d.dat" (espanol, UTF-8), generado
 *   por tools/pack_sdiadata.py desde EDIADATA + port/i18n/dialogs_es.jsonl:
 *   las entradas marcador de prueba ('이티', EUC-KR) se re-inyectan byte a
 *   byte y deben saltarse al renderizar, el resto es UTF-8.
 *
 * speaker especial de la entry 0 (loadDialogBuffer 0x5a838-0x5a856):
 *   0x6a/0x6b -> flag multi-pagina = 1; 0x6e -> otra bandera; y fija 0x28 (40).
 */
#ifndef DIALOG_H
#define DIALOG_H

#include <stdint.h>

typedef struct {
    int speaker;    /* u16 LE; 0x6a/0x6b/0x6e = comandos de escena, no hablante */
    int len;
    uint8_t *text;  /* payload + NUL (len+1 bytes); codificacion EUC-KR/Shift-JIS/ASCII */
} DialogEntry;

typedef struct {
    int count;
    DialogEntry *entries;
} Dialog;

/* Parse estricto: falla (NULL) si el archivo no se consume hasta EOF exacto
 * (excepto text==NULL permitido solo si len==0). EDIADATA93.dat es la anomalia
 * conocida (speaker de 1 B): queda documentada y devuelve NULL. */
Dialog *dialog_load(const char *path);
void dialog_free(Dialog *d);

/* readDataString @0x59c60: count bytes de buf por el cursor *pos a dst
 * + NUL en dst[count] (count < 0 -> sin lectura y NUL en dst[0]). */
void dialog_read_data_string(uint8_t *dst, int count,
                             const uint8_t *buf, int *pos);

/* Ruta del archivo de escena N para el idioma dado
 * (0=EN, 1=ES/port, 2=JP, resto=KO). */
void dialog_scene_path(char *buf, int bufsize, const char *assets_root,
                       int lang, int scene);

/* ------------------------------------------------------------------ *
 * Maquina de dialogo (gamePlayingStatus == 2).
 *
 * updateGamePlaying @0x65719 (Ghidra): jumptable u16 @0x65734; la rama
 * del status 2 esta en 0x65cfc y SOLO corre el dialogo (el resto del
 * juego queda congelado). Los globalos del dialogo viven en el espejo
 * interno de la .got (base r4/r5 = 0x89EB4 Ghidra; slot espejo 0x89xxx
 * <-> gemelo .got 0x79xxx, valor = vaddr del global):
 *
 *   0x110870 entry_idx (int)      0x11086C line_idx (int)
 *   0x110868 count (int)          0x110864 stride (int)
 *   0x110860 int sin nombre       0x106978 close_timer2 (int)
 *   0x1109C0 dialog_store (int, id de escena; arg4 de putEvent al cerrar)
 *   0x10695C close_timer (u8)     0x106960 dlg_type (u8)
 *   0x10EAE8 mode2 (u8)           0x10EAE4 mode3 (u8)
 *   0x1109BC entries_total (s8)   0x110F00 saved_status (s8)
 *   0x110F01 cur_status (u8)      0x7D110 head_flag (u8)
 *   0x1109B8 cur_text (char*)     0x10670C int sin nombre
 *   0x11C8E0/0x11C8DC/0x11C8E4 emoticons (int x3)
 *   texts[] (char*) @0x110874, speakers[] (u16) @0x110954: en el port
 *   viven en el Dialog cargado (entries[].text/.speaker); la propiedad
 *   de la memoria es del Dialog (ver dialog_clear_buffer).
 *
 * Funciones originales porteadas 1:1:
 *   clearDialogVariable  @0x5a008   clearDialogBuffer @0x5a71c
 *   nextDialogSetting    @0x5a6b8   dialogKeyPressed  @0x5abac
 *   rama status 2        @0x65cfc   (updateGamePlaying)
 * checkDialogHeadAndEmoticon @0x5a100 (310 lineas: head por speaker,
 * comandos de texto, close_timer2 de emoticons) entra como hook; el
 * caller (rayapp) usa su logica ya portada de wrap+head+marcadores.
 */
typedef struct DialogEnv {
    int entry_idx;
    int line_idx;
    int count;
    int stride;
    int unk_110860;
    int close_timer2;
    int dialog_store;
    int emo_11c8e0;
    int emo_11c8dc;
    int emo_11c8e4;
    int unk_10670c;
    unsigned char close_timer;
    unsigned char dlg_type;
    unsigned char mode2;
    unsigned char mode3;
    unsigned char visible;      /* gate 0x1066F8: dialogo pintado/en pantalla */
    signed char entries_total;
    signed char saved_status;
    unsigned char head_flag;
    const Dialog *dlg;          /* texts/speakers de la escena cargada */

    void *ud;
    /* checkDialogHeadAndEmoticon @0x5a100: aplica la entry (head, count,
     * stride, line_idx=0) y devuelve 1 si hay que SALTARLA (comando),
     * 0 si queda en pantalla. */
    int (*check_head_emoticon)(void *ud, int entry);
    void (*clear_all_emoticon)(void *ud);   /* clearAllDialogEmoticon @0x5a68c */
    void (*free_head_img)(void *ud);        /* freeDialogHeadImg @0x5a09c */
    void (*on_close)(void *ud, int store);  /* putEvent(board,2,6,9,store) @0x345dd */
    void (*set_status)(void *ud, int st);   /* setGameStatusGamePlaying @0x5a8c4 */
} DialogEnv;

void dialog_env_init(DialogEnv *env);
void dialog_clear_variable(DialogEnv *env);
void dialog_clear_buffer(DialogEnv *env);
int  dialog_next_setting(DialogEnv *env);
void dialog_key_pressed(DialogEnv *env, int key);
void dialog_status2_tick(DialogEnv *env);

#endif
