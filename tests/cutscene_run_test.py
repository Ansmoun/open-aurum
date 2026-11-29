#!/usr/bin/env python3
"""Golden test de runCutScene @0x352c8 (port/src/cutscene.c, cutscene_run).

Referencia asm (ELF 0x252c8, ghidra 0x352c8): interprete por frame con r7 =
count; los paths completos hacen checkFinishScene[r7]=1 (0x359e6/0x35a72) +
count byte++ (0x359ee); el tail (0x359f8) corta el frame si step[0] != 0 y
si no deja pass @0x894F4 = -1, img_a/img_b = -1 y encadena el siguiente step
en el mismo frame (bl 0x352d2 = iteracion). checkRunCutScene @0x35274:
count >= total -> on_end (status 1 + putEvent(2,7,0x13,id)).

El CLI `cutscene run <id> [frames]` graba los hooks con ritmo real del
binario: fade +-15 por ejecucion (0x356e0/0x35730), imagen con umbral 7/3
(0x359d2/0x359b6) sobre pass avanzado por el bloque de drawCutScene
@0x58174..0x58196 (img_a++ por frame; con img_a > 0x1e: pass byte++ y
img_a = (s16)img_b), llegada de unidad inmediata.

Caso aislado de cs5: la imagen (step 1, tras un dialogo con step[0]=1 que
retorna antes del reset del tail) NO se inicializa porque passCutScene
llega a 0 y no a -1; completa sin IMG cuando el bloque de drawCutScene
sube pass a 3 (~3x31 frames). En el juego real cs5 corre tras cs3/cs4 y el
tail de cs3 deja pass = -1 -> la imagen SI carga. Comportamiento 1:1.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

CS3 = """UDIR 0 4
UDIR 17 4
UDROP 28 12 16
UDIR 28 4
UDROP 50 15 18
UDIR 50 4
UDROP 49 18 17
UDIR 49 4
CAMT 16 12 1
DIALOG 0
UDROP 18 16 6
UDIR 18 0
USTAT 18 0
DIALOG 1
IMG 0
IMGFREE
UDEL 28
UDEL 50
UDEL 49
END 3
FIN count=19 total=19 pass=-1 frames=226"""

CS4 = """DIALOG 3
CAMT 26 13 1
UDROP 15 24 14
DIALOG 4
CAMU 0
USTAT 0 0
CAMT 15 16 1
DIALOG 5
CAMU 0
END 4
FIN count=9 total=9 pass=0 frames=10"""

CS5 = """DIALOG 6
IMGFREE
DIALOG 7
UDIR 0 4
DIALOG 8
DIALOG 9
END 5
FIN count=7 total=7 pass=-1 frames=115"""

fails = 0
for cid, expect in ((3, CS3), (4, CS4), (5, CS5)):
    r = subprocess.run([BIN, ASSETS, "cutscene", "run", str(cid)],
                       capture_output=True, text=True)
    got = r.stdout.strip()
    if got != expect or r.returncode != 0:
        fails += 1
        print("FALLA cutscene run %d (rc=%d)" % (cid, r.returncode))
        print("--- esperado ---\n%s\n--- obtenido ---\n%s" % (expect, got))
    else:
        print("cutscene run %d OK (%d lineas)" % (cid, len(expect.splitlines())))

print("cutscene_run_test:", "OK" if fails == 0 else "%d fallos" % fails)
sys.exit(1 if fails else 0)
