#!/usr/bin/env python3
"""Test de settings.c: version del layout + validacion de teclas.

Regresion del fallo del usuario (menu principal: Enter muerto, SPACE=back,
UP muerto): ficheros de layouts anteriores del struct dejaban keys[]
desalineado. Ahora: version != SETTINGS_VERSION -> defaults; tecla fuera
de rango raylib -> default de la accion; round-trip respeta remapeos.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/settings_fix_test_bin"

cc = subprocess.run(["cc", "-O2", "-std=gnu99", "-Wall", "-Wextra",
                     "-I" + SRC, os.path.join(ROOT, "tests",
                                              "settings_fix_test.c"),
                     os.path.join(SRC, "settings.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
r = subprocess.run([BIN], capture_output=True, text=True)
print(r.stdout, end="")
sys.exit(r.returncode)
