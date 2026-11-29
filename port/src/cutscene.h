/* cutscene.h — setCutScene @0x3516c (Ghidra) / 0x2516c (ELF).
 *
 * Las cutscenes son ASSETS: sprintf(tmpBuffer, "res/cutsceneData/"
 * "cutsceneData_%d.dat", id) + FILE_GetResourceData + stream de shorts con
 * readDataShort. Formato REAL de los 16 ficheros extraidos, verificado en
 * el asm de setCutScene (ELF 0x2516c): la cabecera pasa por idiv 6
 * (0x351a6 movs r1,#6 + blx 0x7e9b8) y cada step hace malloc(0xc)
 * (0x351d6) con un bucle de 6 readDataShort (0x351e8..0x351f2, r5=0..0xc):
 *
 *   [u8 0x01][u16 LE = 6*n][n x 6 shorts LE]
 *
 * total = hdr/6 steps de 6 shorts (12 bytes) cada uno; el size de los 16
 * ficheros cumple size == 12*n + 3. El agrupamiento a 3 shorts mezclaba
 * args con ops (p.ej. cutsceneData_5 daría op 0,6,0 / 0,13,32 sin sentido;
 * con 6 shorts: op 8 = dialogo 6,7,8,9 + op 11 imagen + op 6 fade + op 0
 * unidad, coherente con runCutScene @0x352c8).
 *
 * Estado que instala setCutScene (globals del motor, aqui en el struct):
 *   cutSceneInit        = 1        (byte @0x106996)
 *   currentCutSceneId   = id       (byte @0x106a34)
 *   cutSceneDataCount   = 0        (byte @0x106a30)
 *   cutSceneEffectCounter = -1     (half @0x10698a)
 *   passCutScene        = 0        (byte @0x106988)
 *   checkFinishScene[i] = 0 para i < total (byte @0x106997; el bucle de init
 *     0x351c0..0x351c8 almacena r2=0 — r6=0 en 0x351b4 —; runCutScene lo
 *     marca a 1 al completar cada step)
 *   cutSceneDataTotalCount = n     (half @0x106a32)
 * y termina con setGameStatusGamePlaying(6).
 *
 * Consumidor: checkRunCutScene @0x35274 (llamado por updateGamePlaying,
 * caso status 6 = cutscene @0x65d9e): cuando cutSceneDataCount >=
 * cutSceneDataTotalCount -> setGameStatusGamePlaying(1) +
 * putEvent(2, 7, 0x13, currentCutSceneId) (los records de trigger
 * [2,7,0,19,id,0] del mapData toman el relevo; asi se encadena 3->4->5).
 *
 * INTERPRETE: runCutScene @0x352c8 (ver contract_events.md 9). Por frame,
 * el caso status 6 hace updateCamera (0x34098) + checkRunCutScene y llama
 * runCutScene(count) si count < total. Dentro (r7 = count):
 *
 *   loop (0x352d2):  step = cutSceneData[r7]; dispatch por step[1] (op),
 *                    tabla case_uhi @0x352ec, ops 0..0xb. Cada handler
 *                    "hard-completa" (checkFinishScene[r7]=1 @0x359e6 +
 *                    count byte++ @0x359ee) o espera (cae al tail sin
 *                    completar -> el step RE-CORRE el frame siguiente,
 *                    porque el count byte no avanza: el fade resta 15 por
 *                    ejecucion, la imagen cuenta pass 0..umbral, el dialogo
 *                    reabre la misma escena y el sistema de dialogo
 *                    continua donde estaba).
 *   tail (0x359f8):  si step[0] != 0 (instantaneo) -> return (1 por frame);
 *                    si gate byte @0x894E8 != 0 -> return (unico writer:
 *                    setCutScene @0x3522e lo pone a 0; en el binario queda
 *                    0 siempre); si no: passCutScene @0x894F4 = 0xff,
 *                    counters 0x894F8/0x894FC = -1, r7++ (@0x35a14) y el
 *                    bl 0x352d2 itera al siguiente step EN EL MISMO frame
 *                    (re-entrada sin push de lr: solo se sale por el pop
 *                    final 0x35a80; el land 0x35a2c solo se alcanza por el
 *                    goto del walk del op 0 sub 2).
 *
 * Ops porteados 1:1 (los que usa la apertura, mapa 1: cutscenes 3,4,5):
 *   0 unidad (0x35304): sub0 status 0, sub1 setUnitDirection @0x68de8,
 *     sub2 mover a tile (s4,s5) con walk 0x35a2c (setUnitStatus(unit,1) +
 *     moveMapP @0x6a12c 3px por frame con la tabla de direccion 0x89490 +
 *     updateCamera) y llegada con scan de checkFinishScene (0x35454),
 *     sub3 status 4, sub4 addNewUnit(s3,2) @0x56df8 + dropUnit @0x338cc,
 *     sub5 deleteGroupUnit(2, s3) @0x59088. Seleccion de unidad: s3==0 ->
 *     primer heroe (isHeroUnit @0x68d48), s3>0 -> unit.id@2 == s3,
 *     fallback lider [0x89318] salvo sub4.
 *   1 camara (0x354c2): sub0 setCamera(map,1,s4,s5) @0x33fe4 +
 *     updateCamera @0x34098 (completa si != 0; con gate != 0 setCamera modo
 *     0 instantaneo y completa), sub1 setCamera(map,2,-1,unit->byte0) con
 *     la misma seleccion de unidad (fallback lider 0x35a78).
 *   6 fade (0x356cc): nivel u16 @0x89488, +-15 por ejecucion; sub0 OUT
 *     (nivel > 15 -> -15 y espera; nivel <= 15 -> 0, completa, flag
 *     @0x89480 = 0), sub1 IN (< 0xf0 -> +15 y espera; si no -> 0xff,
 *     completa; primera ejecucion: flag @0x89480 = 1 + u32 @0x89484 = 0).
 *   8 dialogo (0x3580e): sub0: dialogStore @0x893A4 = s3, hard-completa y
 *     setGameStatusGamePlaying(2) @0x5a8c4 (el sistema de dialogo toma el
 *     control; al cerrar, el caso status 2 @0x65cfe restaura el status de
 *     retorno @0x89378 via nextDialogSetting @0x5a6b8).
 *   11 imagen (0x3591c): sub0 espera mientras pass < 7 (0x359d2) / sub1
 *     mientras pass < 3, sobre el byte (s8) pass @0x894F4: si pass == -1 ->
 *     pass = 0, counters 0x894F8 = 0 / 0x894FC = 0 o 1 (sub),
 *     loadCutSceneImage (bl 0x570c0); al pasar -> pass = -1, 0x894FC = -1,
 *     freeCutSceneImage @0x571d8 y hard-completa. El pass lo avanza
 *     drawCutScene @0x58154 (img_a @0x894F8 ++ por frame; con img_a > 0x1e
 *     -> pass byte++ @0x58196 y img_a = (s16)img_b @0x58192, siempre —
 *     img_b solo elige la variante de dibujado); setCutScene NO toca pass
 *     (0x3519c..0x35230 no escribe 0x894F4): se hereda entre cutscenes
 *     encadenadas (el tail 0x35a16 lo deja a -1, de lo que depende la
 *     imagen de cutsceneData_5).
 * Ops 2 (quest/alerta), 3 (item), 4 (sonido), 5 (shake), 7 (teleport),
 * 9 (efecto) y 10 (espera de frames) no los usa la apertura: el port los
 * reporta por el hook log con su semantica documentada en
 * contract_events.md 9 (minima adaptacion, regla ENV 0.1).
 *
 * Llamada al inicio de la historia: fcn.000267b4 @+0x2de (ELF 0x26a92) llama
 * setCutScene con un byte de datos ([r6] = ldrb r0,[r6]; el id exacto queda
 * abierto — el interprete runCutScene y el cableado al nuevo juego son el
 * siguiente paso; los steps op 1 = dialogo de escena D son ya evidentes en
 * los datos: cutsceneData_5 encadena dialogos 6,7,8,9).
 */
#ifndef CUTSCENE_H
#define CUTSCENE_H

#define CUTSCENE_MAX_STEPS 64   /* maximo real: 42 (cutsceneData_10) */

typedef struct CutScene {
    int id;                     /* currentCutSceneId @0x894DC */
    int total;                  /* cutSceneDataTotalCount @0x894CC */
    int count;                  /* cutSceneDataCount @0x894E0 */
    int effect_counter;         /* cutSceneEffectCounter @0x894E4 */
    int pass;                   /* passCutScene @0x894F4 */
    int init;                   /* cutSceneInit @0x894D8 */
    int img_a;                  /* counter imagen A @0x894F8 (tail: -1) */
    int img_b;                  /* counter imagen B @0x894FC (tail: -1) */
    unsigned char check_finish[CUTSCENE_MAX_STEPS];  /* checkFinishScene @0x894D0 */
    short steps[CUTSCENE_MAX_STEPS][6];
} CutScene;

/* setCutScene @0x3516c: carga res/cutsceneData/cutsceneData_<id>.dat desde
 * assets_root y deja el estado listo. Devuelve 0 OK, -1 sin fichero. */
int cutscene_set(CutScene *cs, const char *assets_root, int id);

/* runCutScene @0x352c8: interprete por frame. El front-end lo llama una vez
 * por frame mientras el status sea cutscene (6) y checkRunCutScene @0x35274
 * de continue; el propio cutscene_run dispara on_end (status 1 +
 * putEvent(2,7,0x13,id)) cuando count >= total. */
typedef struct CutSceneEnv {
    void *ud;
    int gate;                 /* byte 0x894E8; siempre 0 en el binario */
    /* op 0 (unidad @0x35304) */
    int  (*unit_find)(void *ud, int sel);   /* sel 0 = heroe (0x68d48); >0 = id; <0 = nada */
    int  (*leader_unit)(void *ud);          /* lider [0x89318]; -1 si no hay */
    void (*unit_status)(void *ud, int unit, int st);      /* setUnitStatus @0x68df0 */
    void (*unit_dir)(void *ud, int unit, int dir);        /* setUnitDirection @0x68de8 */
    void (*unit_tile)(void *ud, int unit, int *tx, int *ty);  /* cPtO de +0x92/+0x94 @0x70d10 */
    void (*unit_walk)(void *ud, int unit);   /* 0x35a2c: status 1 + moveMapP 3px + updateCamera */
    void (*unit_teleport)(void *ud, int unit, int tx, int ty);  /* 0x353b4, solo gate != 0 */
    void (*unit_drop)(void *ud, int idx, int tx, int ty);   /* sub4: addNewUnit + dropUnit @0x338cc */
    void (*unit_delete)(void *ud, int idx); /* sub5: deleteGroupUnit(2, idx) @0x59088 */
    /* op 1 (camara @0x354c2) */
    void (*camera_tile)(void *ud, int tx, int ty, int mode);  /* setCamera @0x33fe4 modo 1 (con updateCamera) / 0 (instantaneo, gate) */
    void (*camera_unit)(void *ud, int unit); /* setCamera(map,2,-1,unit->byte0); el hook lee byte0 */
    int  (*camera_moved)(void *ud);          /* updateCamera @0x34098 != 0 */
    /* op 6 (fade @0x356cc): dir 0=OUT 1=IN; aplica +-15 al nivel @0x89488;
     * devuelve 1 cuando el nivel llega al tope (0 / 0xff). */
    int  (*fade)(void *ud, int dir, int gate);
    /* op 8 (dialogo @0x3580e): dialogStore = scene + setGameStatusGamePlaying(2) */
    void (*dialog)(void *ud, int scene);
    /* op 11 (imagen @0x3591c): el interprete lee cs->pass (passCutScene
     * @0x894F4) directamente, como el binario; el front-end lo avanza con
     * el bloque de drawCutScene @0x58154 (img_a @0x894F8, umbral 0x1e). */
    void (*image_load)(void *ud, int mode);  /* loadCutSceneImage, bl 0x570c0 */
    void (*image_free)(void *ud);            /* freeCutSceneImage @0x571d8 */
    /* checkRunCutScene @0x35274: setGameStatusGamePlaying(1) + putEvent(2,7,0x13,id) */
    void (*on_end)(void *ud, int id);
    /* ops 2,3,4,5,7,9,10 (no usados por la apertura) + traza de cada step */
    void (*log)(void *ud, int idx, const short *st);
} CutSceneEnv;

void cutscene_run(CutScene *cs, const CutSceneEnv *env);

#endif
