/* cutscene.h — setCutScene @0x3516c (Ghidra) / 0x2516c (ELF).
 *
 * Las cutscenes son ASSETS: sprintf(tmpBuffer, "res/cutsceneData/"
 * "cutsceneData_%d.dat", id) + FILE_GetResourceData + stream de shorts con
 * readDataShort. Formato REAL de los 16 ficheros extraidos (verificado
 * empiricamente, todos cumplen size == 6*n + 3):
 *
 *   [u8 0x01][u16 LE = 3*n][n x 3 shorts LE]
 *
 * el u16 de cabecera es 3*n (3 shorts por step; el idiv por 6 del pdc es la
 * otra cara: (size-3)/6 == n == hdr/3 para los 16 ficheros).
 *
 * Estado que instala setCutScene (globals del motor, aqui en el struct):
 *   cutSceneInit        = 1        (byte @0x106996)
 *   currentCutSceneId   = id       (byte @0x106a34)
 *   cutSceneDataCount   = 0        (byte @0x106a30)
 *   cutSceneEffectCounter = -1     (half @0x10698a)
 *   passCutScene        = 0        (byte @0x106988)
 *   checkFinishScene[i] = 1 para i < total (byte @0x106997)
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
    short steps[CUTSCENE_MAX_STEPS][3];
} CutScene;

/* setCutScene @0x3516c: carga res/cutsceneData/cutsceneData_<id>.dat desde
 * assets_root y deja el estado listo. Devuelve 0 OK, -1 sin fichero. */
int cutscene_set(CutScene *cs, const char *assets_root, int id);

#endif
