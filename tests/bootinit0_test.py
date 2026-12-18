"""
Golden de _INIT_0 @0x22fd4 (Ghidra 0x32fd4, u-D2) sobre el modo CLI
"bootinit0".

Verificado insn a insn contra el ELF:
  - _INIT_0 @0x22fd4..0x22fe4 (.init_array[0] = 0x22fd5, .init_array
    @0x790cc): push {r3,lr}; movs r0,#0x42; bl 0x6baf4 (getRandom);
    ldr r3,[pc,#8] (lit @0x22fe8 = 0x56422) + add r3,pc (pc crudo
    0x22fe2) -> slot GOT 0x79404 -> global u8 0x1066e8; strb r0,[r3];
    pop {r3,pc}.
  - getRandom(0x42) (rng.c 1:1): xorshift de 16 palabras siempre
    avanza; con n > 0 re-siembra srand48(time(NULL) + out) y devuelve
    urand() % 0x42 -> byte en [0, 0x42).

El valor depende de time(NULL) + lrand48 (no determinista entre
segundos), asi que el espejo no puede predecir el byte: verifica las
propiedades 1:1 observables —

  1. El byte esta en [0, 0x42) (el % del asm).
  2. Corridas dentro del MISMO segundo dan el MISMO byte: la semilla es
     srand48(time(NULL) + out) con out determinista (xorshift sobre el
     estado inicial de archivo); el byte solo cambia de segundo en
     segundo (por eso NO es "siempre 0" — el valor varía por
     ejecucion a traves del reloj, correccion u-D2 de la nota previa).

Uso: python3 tests/bootinit0_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    fallos = 0
    vals = []
    for i in range(12):
        r = subprocess.run([BIN, ASSETS, 'bootinit0'],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('bootinit0 #%d: FAIL exit %d (%s)'
                  % (i, r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        got = None
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 2 and p[0] == 'INIT0':
                got = int(p[1])
        if not (0 <= got < 0x42):
            print('bootinit0 #%d: FAIL INIT0 %d fuera de [0, 0x42)'
                  % (i, got))
            fallos += 1
        vals.append(got)
    distintos = len(set(vals))
    print('bootinit0 12 corridas: valores %s' % sorted(set(vals)))
    if len(vals) >= 2 and len(set(vals)) != 1:
        print('bootinit0: FAIL corridas dentro del mismo segundo dan '
              'valores distintos %s (la semilla time+out debe ser '
              'estable por segundo)' % sorted(set(vals)))
        fallos += 1
    else:
        print('bootinit0: byte estable %s dentro del segundo OK '
              '(varía por reloj entre ejecuciones)' % vals[0])
    print('bootinit0: %s' % ('OK' if fallos == 0 else '%d fallos' % fallos))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
