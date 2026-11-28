"""
Golden test de la camara (setCamera @0x33fe4 + updateCamera @0x34098 +
setDrawLimit @0x33e78 + cOtP @0x70d04 + initScreenSize @0x2b1f4).

Compara el trace del binario C (modo CLI "camera") contra una referencia
Python independiente que replica el pseudocodigo del binario literalmente:

  - cOtP: (t*18 + 9)                       (0x10000 >> 0x10 = identidad)
  - initScreenSize: aspect 3:2 forzado (480 x h*480/w si w/h <= 1.5f,
    si no w*320/h x 320), letterbox si difiere del tamaño fisico,
    off = render/2
  - updateCamera: modos 0/1/2, acercamiento hasta 18 px (0x12) con snap
    dentro de 18, clamps de bordes, centrado (map - view) >> 1 si el mapa
    es menor que el viewport, shake (flag ELF 0x100a0e, byte 0x100a0f con
    cap 2, dir 0x1da100), flag 0x51a6 de borde
  - setDrawLimit: ventanas de tiles (col0-5 .. col1+18, row0-1 .. row1+18,
    clampeadas a mapTiles-1) y offsets en px -(cam % 18)

Los stores del binario son a int16 y las divisiones son las de C
(trunc hacia 0): se replican con s16() y c_div/c_mod.

Uso: python3 tests/camera_test.py [raiz_repo]
Exit 0 = verde; 1 = diferencias; 2 = error de entorno.
"""
import os, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, '..'))
BIN = os.path.join(ROOT, 'port', 'build', 'paperdoll')

TILE = 18


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def c_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def c_mod(a, b):
    return a - c_div(a, b) * b


def f32(x):
    return struct.unpack('<f', struct.pack('<f', x))[0]


def ctop(t):
    return (t * 0x12 + 9) * 0x10000 >> 0x10


class Ref:
    """Estado espejo del binario C (ScreenSize + Camera + shake_byte)."""

    def screen_size_init(self, w, h, manual):
        self.device_w = w; self.render_w = w
        self.device_h = h; self.render_h = h
        if manual == 0:
            ratio = f32(f32(w) / f32(h))
            if not (ratio > 1.5):
                self.view_w = 0x1e0
                self.view_h = c_div(h * 0x1e0, w)
            else:
                self.view_w = c_div(w * 0x140, h)
                self.view_h = 0x140
            if w != self.view_w or self.device_h != self.view_h:
                self.letterbox = 1
                self.render_w = self.view_w
                self.render_h = self.view_h
        else:
            self.view_w = w
            self.view_h = h
            self.letterbox = 0
        self.off_x = self.render_w >> 1
        self.off_y = self.render_h >> 1

    def camera_init(self, map_w, map_h):
        self.map_w = map_w
        self.map_h = map_h
        mt_w = map_w // 18
        mt_h = map_h // 18
        self.map_w_tiles = mt_w - 256 if mt_w > 127 else mt_w
        self.map_h_tiles = mt_h - 256 if mt_h > 127 else mt_h
        self.mode = 0
        self.target_x = self.target_y = 0
        self.cur_x = self.cur_y = 0
        self.draw_x = self.draw_y = 0
        self.right = self.bottom = 0
        self.flag = 0

    def camera_set(self, mode, a, b, upx, upy):
        if mode == 1:
            if self.mode == 2:
                self.cur_x = upx[self.target_y]
                self.cur_y = upy[self.target_y]
            self.target_x = ctop(a)
            self.target_y = ctop(b)
        elif mode == 2:
            self.target_x = s16(a)
            self.target_y = s16(b)
            self.cur_x = upx[b]
            self.cur_y = upy[b]
        elif mode == 0:
            self.target_x = ctop(a)
            self.target_y = ctop(b)
            self.cur_x = self.target_x
            self.cur_y = self.target_y
        self.mode = mode

    def update(self, env, upx, upy):
        self.flag = 0
        mode = self.mode
        if mode == 0:
            self.cur_x = self.target_x
            self.cur_y = self.target_y
        elif mode == 1:
            tx = self.target_x
            if tx != -1:
                cx = self.cur_x
                if cx < tx:
                    self.cur_x = cx + 0x12 if (tx - cx > 0x11) else tx
                else:
                    self.cur_x = tx if (cx - tx < 0x12) else cx - 0x12
                ty = self.target_y
                cy = self.cur_y
                if cy < ty:
                    self.cur_y = cy + 0x12 if (ty - cy > 0x11) else ty
                else:
                    self.cur_y = ty if (cy - ty < 0x12) else cy - 0x12
            else:
                ux = upx[self.target_y]
                uy = upy[self.target_y]
                cx = self.cur_x
                if cx < ux:
                    self.cur_x = cx + 0x12 if (ux - cx > 0x11) else ux
                else:
                    self.cur_x = ux if (cx - ux < 0x12) else cx - 0x12
                cy = self.cur_y
                if cy < uy:
                    self.cur_y = cy + 0x12 if (uy - cy > 0x11) else uy
                else:
                    self.cur_y = uy if (cy - uy < 0x12) else cy - 0x12
                if self.cur_x == ux and self.cur_y == uy:
                    self.mode = 2
        elif mode == 2:
            self.cur_x = upx[self.target_y]
            self.cur_y = upy[self.target_y]

        off_x, off_y = env['off_x'], env['off_y']
        W, H = env['render_w'], env['render_h']
        camx = s16(self.cur_x - off_x)
        self.draw_x = camx
        camy = s16(self.cur_y - off_y)
        self.draw_y = camy
        right = s16(camx + W)
        self.right = right
        bottom = s16(camy + H)
        self.bottom = bottom
        if camx < 0: self.draw_x = 0
        if camy < 0: self.draw_y = 0
        if self.map_w <= right: self.draw_x = s16(self.map_w - W)
        if self.map_h <= bottom: self.draw_y = s16(self.map_h - H)
        if self.map_w < W: self.draw_x = s16(self.map_w - W >> 1)
        if self.map_h < H: self.draw_y = s16(self.map_h - H >> 1)

        if env['shake_flag'] != 0:
            fx, fy = self.draw_x, self.draw_y
            sb = env['shake_byte'][0]
            if (fx < off_x or right - off_x < fx or
                    fy < off_y or bottom - off_y < fy) and sb > 2:
                env['shake_byte'][0] = 2
                sb = 2
            if env['shake_dir'] < 0:
                self.draw_x = s16(fx - sb)
                self.draw_y = s16(fy - sb)
            else:
                self.draw_x = s16(fx + sb)
                self.draw_y = s16(fy + sb)

        fx, fy = self.draw_x, self.draw_y
        r2 = s16(W + fx)
        self.right = r2
        b2 = s16(H + fy)
        self.bottom = b2
        if self.map_w <= r2 or self.map_h <= b2 or fx < 0 or fy < 0:
            self.flag = 1
        self.draw_limits()

        if self.mode == 1:
            if self.target_x == -1:
                return 1 if (self.cur_x == upx[self.target_y] and
                             self.cur_y == upy[self.target_y]) else 0
            if self.cur_x == self.target_x and self.cur_y == self.target_y:
                self.mode = 0
                return 1
            return 0
        return 1

    def draw_limits(self):
        camx = self.draw_x
        if camx < 0:
            self.px_off_x = -camx
            self.tile_col0 = 0
        else:
            self.px_off_x = -c_mod(camx, 0x12)
            self.tile_col0 = c_div(camx, 0x12)
        col_r = c_div(s16(self.right), 0x12)
        self.tile_col1 = col_r
        if self.map_w_tiles <= col_r:
            self.tile_col1 = self.map_w_tiles - 1

        camy = self.draw_y
        if camy < 0:
            self.px_off_y = -camy
            self.tile_row0 = 0
        else:
            self.px_off_y = -c_mod(camy, 0x12)
            self.tile_row0 = c_div(camy, 0x12)
        row_b = c_div(s16(self.bottom), 0x12)
        self.tile_row1 = row_b
        if self.map_h_tiles <= row_b:
            self.tile_row1 = self.map_h_tiles - 1

        cs = self.tile_col0
        if cs < 5:
            self.draw_col0 = 0
            self.px_off_x += cs * -0x12
        else:
            self.draw_col0 = cs - 5
            self.px_off_x -= 0x5a
        self.px_origin_x = self.px_off_x

        rs = self.tile_row0
        if rs < 1:
            self.draw_row0 = 0
            self.px_off_y += rs * -0x12
        else:
            self.draw_row0 = rs - 1
            self.px_off_y -= 0x12
        self.px_origin_y = self.px_off_y

        ce = self.tile_col1 + 0x12
        self.draw_col1 = ce
        if self.map_w_tiles <= ce:
            self.draw_col1 = self.map_w_tiles - 1
        re = self.tile_row1 + 0x12
        self.draw_row1 = re
        if self.map_h_tiles <= re:
            self.draw_row1 = self.map_h_tiles - 1


# (mapW, mapH, frames, tx, ty, shake, shake_dir, etiqueta)
SCENARIOS = [
    (960, 640, 15, 30, 20, 0,  1, 'paneo largo'),
    (960, 640, 4,  5,  4,  0,  1, 'snap por cercania (<18 px)'),
    (400, 300, 5,  10, 8,  0,  1, 'mapa menor que viewport (centrado)'),
    (1000, 700, 10, 45, 30, 0, 1, 'clamp borde derecho/inferior'),
    (960, 640, 8,  30, 20, 1, -1, 'shake activo, dir negativa'),
    (960, 640, 8,  30, 20, 1,  1, 'shake activo, dir positiva'),
    (720, 480, 10, 0,  0,  0,  1, 'target = origen'),
]

FIELDS = ['mode', 'cur_x', 'cur_y', 'draw_x', 'draw_y', 'right', 'bottom', 'flag',
          'tile_col0', 'tile_col1', 'tile_row0', 'tile_row1',
          'draw_col0', 'draw_col1', 'draw_row0', 'draw_row1',
          'px_off_x', 'px_off_y', 'px_origin_x', 'px_origin_y', 'ret']


def run_c(map_w, map_h, frames, tx, ty, shake, shake_dir):
    out = subprocess.run([BIN, 'x', 'camera', str(map_w), str(map_h), str(frames),
                          str(tx), str(ty), str(shake), str(shake_dir)],
                         capture_output=True, text=True)
    if out.returncode != 0:
        print(out.stderr)
        sys.exit(2)
    lines = out.stdout.strip().splitlines()
    ss = [int(v) for v in lines[0].split()[1:]]
    trace = []
    for ln in lines[1:]:
        trace.append([int(v) for v in ln.split()[1:]])
    return ss, trace


def ref_trace(map_w, map_h, frames, tx, ty, shake, shake_dir):
    r = Ref()
    r.screen_size_init(480, 320, 0)
    r.camera_init(map_w, map_h)
    upx = [ctop(tx)]
    upy = [ctop(ty)]
    shake_cell = [8]
    env = {'off_x': r.off_x, 'off_y': r.off_y, 'render_w': r.render_w,
           'render_h': r.render_h, 'shake_flag': shake,
           'shake_dir': shake_dir, 'shake_byte': shake_cell}
    r.camera_set(1, tx, ty, upx, upy)
    ss = [r.render_w, r.render_h, r.view_w, r.view_h, r.off_x, r.off_y]
    trace = []
    for _ in range(frames):
        ret = r.update(env, upx, upy)
        trace.append([getattr(r, f) for f in FIELDS[:-1]] + [ret])
    return ss, trace


def main():
    if not os.path.exists(BIN):
        print('no existe %s; compilar con: cd port && make' % BIN)
        return 2
    fails = 0
    for (mw, mh, fr, tx, ty, sh, sd, label) in SCENARIOS:
        ss_c, tr_c = run_c(mw, mh, fr, tx, ty, sh, sd)
        ss_r, tr_r = ref_trace(mw, mh, fr, tx, ty, sh, sd)
        if ss_c != ss_r:
            print('FALLO [%s]: ScreenSize C=%s ref=%s' % (label, ss_c, ss_r))
            fails += 1
            continue
        bad = 0
        for i, (a, b) in enumerate(zip(tr_c, tr_r)):
            if a != b:
                bad += 1
                if bad == 1:
                    diffs = ['%s: C=%s ref=%s' % (FIELDS[k], a[k], b[k])
                             for k in range(len(FIELDS)) if a[k] != b[k]]
                    print('FALLO [%s] frame %d: %s' % (label, i, '; '.join(diffs)))
        if bad:
            fails += 1
        else:
            print('ok [%s] %s mapa %dx%d, %d frames: %d frames identicos (21 campos)' %
                  ('VERDE' if not fails else '????', label, mw, mh, fr, len(tr_c)))
    if fails:
        print('ROJO: %d escenarios con diferencias' % fails)
        return 1
    print('VERDE: %d/%d escenarios pixel-identicos C vs referencia Python' %
          (len(SCENARIOS), len(SCENARIOS)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
