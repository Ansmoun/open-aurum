"""
Golden de startGameInit @0x32934 / setLocaleType @0x1cdb8 (u96) sobre el
modo CLI "bootinit <lang|->".

Compara el port C contra una referencia Python independiente de la
logica verificada en ASM:

  - setLocaleType @0x1cdb8 (via JNI getPlatformInstance en el original;
    en el port LANG, adaptacion documentada): strcmp exacto contra
    "ko_KR" (ELF 0x74beb) o "ko" (0x74bf1) -> 1; contra "ja_JP"
    (0x74bf4) o "ja" (0x74bfa) -> 2; resto -> 0. Strb al global
    @0x202628 (GOT 0x7921c). Sensible a mayusculas ("KO" -> 0).
  - startGameInit @0x32934 (parte observable del Boot en el port):
    setGameStatusGameMenu(locale == 1 ? 1 : 4) + setGamePlayStatus(1).
    Estado resultante: paso 0, total 0, logoStatus 0, logoAlpha 0.
  - setGameStatusGameMenu(1) @0x39eac: createImage(tmpImg,
    "res/img/open/open_3.png") + setLogoStatus(0) + logoAlpha 0.
    setGameStatusGameMenu(4): "res/img/tmp/logo2.png" + setLogoStatus(0).
    El mirror comprueba las dimensiones del PNG cargado leyendo el
    archivo con PIL (prueba independiente de que el asset correcto).

Uso: python3 tests/bootinit_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, subprocess, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))

BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')
ASSETS = os.path.join(ROOT, 'extracted', 'assets', 'res')

CASES = ['ko_KR', 'ko', 'ja_JP', 'ja', 'es_ES', 'en_US', 'KO', 'ko_kr', '-']


def png_size(rel):
    with Image.open(os.path.join(ASSETS, rel)) as im:
        return im.size


def ref_init(lang):
    # setLocaleType @0x1cdb8: strcmp exacto, strings ELF 0x74beb-0x74bfa
    if lang in ('ko_KR', 'ko'):
        locale = 1
    elif lang in ('ja_JP', 'ja'):
        locale = 2
    else:
        locale = 0
    # startGameInit @0x32934: menu 1 solo con locale ko
    menu = 1 if locale == 1 else 4
    play, paso, total = 1, 0, 0
    status, alpha = 0, 0
    tmp = png_size('img/open/open_3.png') if menu == 1 else png_size('img/tmp/logo2.png')
    return (locale, menu, play, paso, total, tmp[0], tmp[1], status, alpha)


def main():
    if not os.path.exists(BIN):
        print('no existe %s (make all)' % BIN)
        return 2
    fallos = 0
    for lang in CASES:
        r = subprocess.run([BIN, ASSETS, 'bootinit', lang],
                           capture_output=True, text=True)
        if r.returncode != 0:
            print('bootinit %s: FAIL exit %d (%s)'
                  % (lang, r.returncode, r.stderr.strip()))
            fallos += 1
            continue
        got = None
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 10 and p[0] == 'INIT':
                got = tuple(int(x) for x in p[1:])
        exp = ref_init(None if lang == '-' else lang)
        ok = got == exp
        print('bootinit %-6s: INIT%s'
              % (lang, ' OK' if ok else ' FAIL got %s exp %s' % (got, exp)))
        if not ok:
            fallos += 1
    print('bootinit_test: %d/%d OK' % (len(CASES) - fallos, len(CASES)))
    return 1 if fallos else 0


if __name__ == '__main__':
    sys.exit(main())
