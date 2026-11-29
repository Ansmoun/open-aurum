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
 * Consumidor: checkRunCutScene @0x35280 (llamado por updateGamePlaying):
 * cuando cutSceneDataCount >= cutSceneDataTotalCount ->
 * setGameStatusGamePlaying(1) + putEvent(2, 7, 0x13, currentCutSceneId)
 * (los records de trigger [2,7,0,19,id,0] del mapData toman el relevo).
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
    int id;                     /* currentCutSceneId */
    int total;                  /* cutSceneDataTotalCount */
    int count;                  /* cutSceneDataCount */
    int effect_counter;         /* cutSceneEffectCounter */
    int pass;                   /* passCutScene */
    int init;                   /* cutSceneInit */
    unsigned char check_finish[CUTSCENE_MAX_STEPS];  /* checkFinishScene */
    short steps[CUTSCENE_MAX_STEPS][6];
} CutScene;

/* setCutScene @0x3516c: carga res/cutsceneData/cutsceneData_<id>.dat desde
 * assets_root y deja el estado listo. Devuelve 0 OK, -1 sin fichero. */
int cutscene_set(CutScene *cs, const char *assets_root, int id);

#endif
