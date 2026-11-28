"""Vuelca el pseudocodigo de TODAS las funciones con nombre del binario.

Uso (desde la raiz del repo, con pyghidra en el PATH y JAVA_HOME puesto):

    . ~/opt/env.sh
    pyghidra extracted/lib/armeabi/libGameNDKLIB.so tools/dump_pdc.py extracted/pdc

Genera extracted/pdc/<nombre>.c (cabecera `// <nombre> @ <entrypoint>`) y
extracted/pdc/INDEX.txt (`<entrypoint> <nombre> <lineas>`).

NOTA de direcciones: el entrypoint del INDEX y las cabeceras son direcciones
de Ghidra (base 0x10000). La direccion ELF/objdump = Ghidra - 0x10000.
Reanuda: los archivos que ya existen no se re-vuelcan (skip).
"""
import os
import sys

from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor


def run(outdir):
    di = DecompInterface()
    di.openProgram(currentProgram)
    fm = currentProgram.getFunctionManager()
    monitor = ConsoleTaskMonitor()
    os.makedirs(outdir, exist_ok=True)
    n_ok = n_fail = n_skip = 0
    index = []
    for f in fm.getFunctions(True):
        name = f.getName()
        if name.startswith('FUN_') or name.startswith('THUNK_'):
            n_skip += 1
            continue
        safe = ''.join(c if c.isalnum() or c == '_' else '_' for c in name)
        path = os.path.join(outdir, safe + '.c')
        if os.path.exists(path):
            n_skip += 1
            continue
        try:
            res = di.decompileFunction(f, 120, monitor)
            with open(path, 'w') as out:
                out.write('// %s @ %s\n' % (name, f.getEntryPoint()))
                if res.decompileCompleted():
                    out.write(res.getDecompiledFunction().getC())
                    n_ok += 1
                else:
                    out.write('// FAILED: %s\n' % res.getErrorMessage())
                    n_fail += 1
            lines = res.getDecompiledFunction().getC().count('\n') if res.decompileCompleted() else -1
            index.append('%s %s %d' % (f.getEntryPoint(), name, lines))
        except Exception as e:
            n_fail += 1
            index.append('%s %s EXC %s' % (f.getEntryPoint(), name, e))
    with open(os.path.join(outdir, 'INDEX.txt'), 'w') as out:
        out.write('\n'.join(index) + '\n')
    print('DUMP done: ok=%d fail=%d skip=%d -> %s' % (n_ok, n_fail, n_skip, outdir))


run(sys.argv[-1] if len(sys.argv) > 1 else 'extracted/pdc')
