#include "cutscene.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* sprintf @setCutScene: "res/cutsceneData/cutsceneData_%d.dat". FILE
 * GetResourceData devuelve el asset completo; el stream de readDataShort
 * recorre el fichero. Asm (ELF 0x2516c): total = cabecera/6 (idiv 6 en
 * 0x351a6..0x351a8) y cada step = malloc(0xc) + 6 readDataShort
 * (0x351d6..0x351f2). checkFinishScene[i] = 0 en la carga (0x351c0..0x351c8
 * almacena r2=0); runCutScene marca 1 al completar. */
int cutscene_set(CutScene *cs, const char *assets_root, int id)
{
    char path[512];
    snprintf(path, sizeof path, "%s/cutsceneData/cutsceneData_%d.dat",
             assets_root, id);
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    unsigned char raw[3 + CUTSCENE_MAX_STEPS * 12];
    size_t size = fread(raw, 1, sizeof raw, f);
    fclose(f);
    if (size < 3)
        return -1;

    unsigned hdr = (unsigned)raw[1] | ((unsigned)raw[2] << 8);
    int total = (int)hdr / 6;      /* idiv 6 de setCutScene @0x351a6 */
    int size_total = (int)(size - 3) / 12;
    if (size_total < total)        /* recorte defensivo si el asset es corto */
        total = size_total;
    if (total > CUTSCENE_MAX_STEPS)
        total = CUTSCENE_MAX_STEPS;

    cs->id = id;
    cs->total = total;
    for (int i = 0; i < total; i++) {
        memcpy(cs->steps[i], raw + 3 + i * 12, 12);
        cs->check_finish[i] = 0;   /* checkFinishScene[i] = 0 (init 0x351c0) */
    }
    cs->count = 0;                 /* cutSceneDataCount = 0 */
    cs->effect_counter = -1;       /* cutSceneEffectCounter = -1 (0x35228) */
    /* passCutScene @0x894F4 NO se toca (0x3519c..0x35230 no la escribe): se
     * hereda entre cutscenes encadenadas; el struct fresco equivale al bss
     * inicial (0) si el caller lo pone a cero. */
    cs->init = 1;                  /* cutSceneInit = 1 (0x35210) */
    return 0;
}

/* runCutScene @0x352c8 (ELF 0x252c8): interprete por frame. r7 = count
 * (0x352ce); dispatcher 0x352d2 (re-entrada del tail 0x35a28: iteracion, no
 * recursion — sin push lr, solo se sale por el pop 0x35a80). Cada step:
 * handler por op (case_uhi 0..0xb, op > 0xb -> tail 0x352e6); los paths
 * completos pasan por checkFinishScene[r7]=1 (0x359e6/0x35a72) + count
 * byte++ (0x359ee..0x359f6); el tail (0x359f8) corta el frame si
 * step[0] != 0 (instantaneo/stop) o gate @0x894E8 != 0 (siempre 0: unico
 * writer setCutScene 0x3522e), y si no deja pass @0x894F4 = -1, counters
 * 0x894F8/0x894FC = -1, r7++ (0x35a14, con extension de signo a byte) y
 * encadena el siguiente step EN EL MISMO frame. Los steps que esperan sin
 * completar (fade a medio ir, imagen con pass < umbral, unidad en camino)
 * re-corrern el frame siguiente porque count no avanza; el flag step[0]
 * evita que un step posterior complete y se los salte. */
void cutscene_run(CutScene *cs, const CutSceneEnv *env)
{
    if (!env || !cs->init)
        return;
    if (cs->count >= cs->total) {          /* checkRunCutScene @0x35274/0x3528e */
        cs->init = 0;                      /* adaptacion port: no re-disparar on_end */
        env->on_end(env->ud, cs->id);      /* status 1 + putEvent(2,7,0x13,id) */
        return;
    }

    int r7 = cs->count;                    /* 0x352ce: adds r7,r0,#0 */
    for (;;) {                             /* 0x352d2 */
        if (r7 < 0 || r7 >= cs->total)     /* defensivo: el binario indexaria fuera */
            return;
        const short *st = cs->steps[r7];   /* 0x352d8: r6 = steps[r7] */
        int op = st[1];                    /* 0x352e0: (s16)st[1]; > 0xb -> tail */
        int sub = st[2];
        int completed = 0;

        switch (op) {
        case 0: {                          /* 0x35304 */
            int unit = env->unit_find(env->ud, st[3]);   /* 0x3530a: s3==0 heroe, >0 id */
            if (unit < 0 && sub != 4)      /* 0x35376: fallback lider salvo sub4 */
                unit = env->leader_unit(env->ud);
            switch (sub) {
            case 0:                        /* 0x35382 */
                env->unit_status(env->ud, unit, 0);
                completed = 1;
                break;
            case 1:                        /* 0x35388 */
                env->unit_dir(env->ud, unit, (signed char)st[4]);
                completed = 1;
                break;
            case 2: {                      /* 0x35396 */
                if (env->gate != 0) {      /* 0x3539e: teleport 0x353b4 + completo */
                    env->unit_teleport(env->ud, unit, st[4], st[5]);
                    completed = 1;
                    break;
                }
                int tx = st[4], ty = st[5];
                env->unit_tile(env->ud, unit, &tx, &ty);   /* cPtO +0x92/+0x94 @0x70d10 */
                if (tx != st[4] || ty != st[5]) {          /* 0x35442: no llego */
                    env->unit_walk(env->ud, unit);          /* 0x35a2c: status 1 + moveMapP 3px + updateCamera -> tail 0x35a70 */
                    break;
                }
                env->unit_status(env->ud, unit, 0);         /* 0x35448 */
                completed = 1;                              /* 0x35a72 */
                for (int i = 0; i < r7; i++) {              /* 0x35454: scan checkFinishScene */
                    if (!cs->check_finish[i]) {
                        completed = 0;      /* 0x35460: tail, espera */
                        break;
                    }
                }
                break;
            }
            case 3:                        /* 0x3546c */
                env->unit_status(env->ud, unit, 4);
                completed = 1;
                break;
            case 4:                        /* 0x35476: addNewUnit(s3,2) @0x56df8 + dropUnit(map,s4,s5,ret,1) @0x338cc */
                env->unit_drop(env->ud, st[3], st[4], st[5]);
                completed = 1;
                break;
            case 5:                        /* 0x354b4: deleteGroupUnit(2, s3) @0x59088 */
                env->unit_delete(env->ud, st[3]);
                completed = 1;
                break;
            default:                       /* -> tail sin completar (pdc default) */
                if (env->log) env->log(env->ud, r7, st);
                break;
            }
            break;
        }
        case 1: {                          /* 0x354c2 */
            if (sub == 0) {                /* 0x354c2..0x3553e */
                if (env->gate == 0) {
                    env->camera_tile(env->ud, st[4], st[5], 1);   /* setCamera(map,1,s4,s5) */
                    completed = env->camera_moved(env->ud) != 0;  /* updateCamera @0x34098 != 0 */
                } else {
                    env->camera_tile(env->ud, st[4], st[5], 0);   /* setCamera(map,0,...) instantaneo */
                    completed = 1;
                }
            } else if (sub == 1) {         /* 0x35544: setCamera(map,2,-1,unit->byte0) */
                int unit = env->unit_find(env->ud, st[3]);
                if (unit < 0)
                    unit = env->leader_unit(env->ud);      /* 0x35a78 */
                env->camera_unit(env->ud, unit);
                completed = 1;
            } else {
                if (env->log) env->log(env->ud, r7, st);
            }
            break;
        }
        case 6:                            /* 0x356cc */
            if (sub == 0)                  /* OUT: nivel @0x89488 -15 por ejecucion */
                completed = env->fade(env->ud, 0, env->gate) != 0;
            else if (sub == 1)             /* IN: +15, tope 0xff */
                completed = env->fade(env->ud, 1, env->gate) != 0;
            else if (sub == 2 || sub == 3) {   /* escribe 1/2 en byte @0x894F0 y completa */
                if (env->log) env->log(env->ud, r7, st);
                completed = 1;
            } else {
                if (env->log) env->log(env->ud, r7, st);
            }
            break;
        case 8:                            /* 0x3580e */
            if (sub == 0) {
                env->dialog(env->ud, st[3]);   /* dialogStore @0x893A4 = s3 + status 2 @0x5a8c4 */
                completed = 1;                 /* 0x35830: checkFinish + count++ */
            } else {
                if (env->log) env->log(env->ud, r7, st);
            }
            break;
        case 0xb: {                        /* 0x3591c */
            if (sub == 0 || sub == 1) {
                if (cs->pass == -1) {      /* init del efecto (0x35926/0x359b0) */
                    cs->pass = 0;
                    cs->img_a = 0;         /* 0x894F8 */
                    cs->img_b = sub;       /* 0x894FC = 0 / 1 */
                    env->image_load(env->ud, sub);   /* loadCutSceneImage bl 0x570c0 */
                }
                if (sub == 0) {            /* espera mientras pass < 7 (0x359d2) */
                    if (env->gate == 0 && cs->pass < 7)
                        break;
                } else if (cs->pass < 3) { /* sub1: pass < 3 (0x359b6) */
                    break;
                }
                cs->pass = -1;             /* 0x359de */
                cs->img_b = -1;            /* 0x359e0 (img_a la resetea el tail) */
                env->image_free(env->ud);  /* freeCutSceneImage @0x571d8 */
                completed = 1;
            } else {
                if (env->log) env->log(env->ud, r7, st);
            }
            break;
        }
        default:                           /* ops 2,3,4,5,7,9,10: no usados por la apertura */
            /* Semantica real documentada en contract_events.md 9; en el
             * binario completan (op10 espera s3 frames con el contador
             * 0x894E4). Minima adaptacion (regla ENV 0.1): log + completo
             * para no bloquear la cadena. */
            if (env->log) env->log(env->ud, r7, st);
            completed = 1;
            break;
        }

        if (completed) {                   /* 0x359e6 + 0x359ee..0x359f6 */
            cs->check_finish[r7] = 1;
            cs->count = cs->count + 1;
        }
        if (st[0] != 0)                    /* 0x359f8: step de stop -> return 0x35a80 */
            return;
        if (env->gate != 0)                /* 0x35a00: gate @0x894E8 (siempre 0) */
            return;
        cs->pass = -1;                     /* 0x35a16 (byte 0xff) */
        cs->img_a = -1;                    /* 0x35a20 */
        cs->img_b = -1;                    /* 0x35a26 */
        r7 = (signed char)(r7 + 1);        /* 0x35a14 + extension 0x35a1a */
    }
}
