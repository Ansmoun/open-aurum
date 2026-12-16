#!/usr/bin/env python3
# Golden espejo del dispatcher de effect objects (B-M5.5).
# Espejo independiente de fcn.0006776c (ELF 0x6776c, trazado en
# fase0_efectos_particulas.md §36.84). Ejecuta el mismo guion contra el
# driver C tests/effectobj_golden.c y compara TODAS las lineas de log.

import struct
import subprocess
import sys

u32 = lambda v: v & 0xffffffff
s32 = lambda v: struct.unpack('<i', struct.pack('<I', u32(v)))[0]
s8 = lambda v: struct.unpack('<b', struct.pack('<B', v & 0xff))[0]


def cdiv(a, b):
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


class Mirror:
    def __init__(self):
        self.total = [0] * 256
        self.anim = [0] * 0x8000
        self.anim_base = 0
        self.action = [0] * 0x8000
        self.iset = [0] * 0x4000
        self.img = [0] * 64
        self.camx = 0
        self.camy = 0
        self.scrw = 0
        self.scrh = 0
        self.ftab = [0] * 256
        self.obj = bytearray(0x2c)
        self.log = []
        self.dr_ret = 1
        self.laser_y = 0
        self.laser_x = 0
        # B-M5.9: wrappers de capa
        self.fxd1 = bytearray(0x2c)
        self.fxd2 = bytearray(0x2c)
        self.ptd1 = bytearray(0x2c)
        self.ptd0 = bytearray(0x2c)
        self.fx_list = [None] * 8
        self.pt_list = [None] * 8
        self.fx_count = 0
        self.pt_count = 0

    def md(self, dirn):
        self.log.append('MD %d' % dirn)
        if dirn < 0:
            dirn += 8
        return dirn & 7

    def set_alpha(self, a):
        self.log.append('SA %d' % a)

    def set_scale(self, s):
        self.log.append('SS %d' % s)

    def set_flip(self, f):
        self.log.append('SF %d' % f)

    def draw_image(self, img, x, y, p3, a):
        self.log.append('DI %d %d %d %d %d' % (img, x, y, p3, a))

    def draw_sub(self, x, y, w, p3, img, s4, s8, sc, s10):
        self.log.append('DS %d %d %d %d %d %d %d %d %d'
                        % (x, y, w, p3, img, s4, s8, sc, s10))

    def decide(self, n):
        self.log.append('DR %d' % n)
        return self.dr_ret

    def set_color(self, c):
        self.log.append('SC %d' % u32(c))

    def draw_line(self, x1, y1, x2, y2):
        self.log.append('DL %d %d %d %d' % (x1, y1, x2, y2))

    def draw_sub_ex(self, x, y, w, h, img, s4, s8, sc, s10, s14):
        self.log.append('DX2 %d %d %d %d %d %d %d %d %d %d'
                        % (x, y, w, h, img, s4, s8, sc, s10, s14))

    def draw_laser(self, img, x1, y1, x2, y2, color_line, color_seg):
        dxs = s32(u32(x1 - x2))
        dys = s32(u32(y1 - y2))
        adx = s32(u32((dxs + (dxs >> 31)) ^ (dxs >> 31)))
        ady = s32(u32((dys + (dys >> 31)) ^ (dys >> 31)))
        flag = -1 if y1 > y2 else 1
        self.set_color(color_seg)
        if adx > ady:
            thick = self.decide(0x64) != 0
            acc = 0
            for i in range(adx):
                x = s32(u32(x1 + i))
                y = s32(u32(y1 + s32(u32(flag * cdiv(s32(acc), adx)))))
                if thick:
                    self.draw_sub_ex(x, y, 1, 0x10, img, 0, 1, 3, 7, 1)
                else:
                    self.draw_sub(x, y, 1, 0xc, img, 1, 2, 4, 1)
                acc = u32(acc + ady)
        else:
            thick = self.decide(0x64) != 0
            for i in range(ady):
                x = s32(u32(x1 + cdiv(s32(u32(i * adx)), ady)))
                y = s32(u32(y1 + flag * i))
                if thick:
                    self.draw_sub_ex(x, y, 0x10, 1, img, 0, 0, 4, 7, 1)
                else:
                    self.draw_sub(x, y, 0xc, 1, img, 1, 1, 4, 1)
        self.set_alpha(100)
        self.set_color(color_line)
        self.draw_line(x1, y1, x2, y2)

    def draw_laser_effect(self, img, frame):
        color_line = 0xffffff
        color_seg = 0xff0000
        v = self.laser_y
        w = self.laser_x
        if (frame & 0xffffffff) > 3:
            white = 0xffffff
            self.draw_laser(img, 0, 0x3c, 0x32, 0, color_line, white)
            self.draw_laser(img, 0, 0x1e, 0x69, v, color_line, white)
            self.draw_laser(img, 0, 0x10e, w, 0xdc, color_line, white)
            self.draw_laser(img, 0x5a, v, 0xa0, 0, color_line, white)
            self.draw_laser(img, 0, 0x6e, w, 0x122, color_line, white)
            return
        if frame == 0:
            self.draw_laser(img, 0, 0x3c, 0x32, 0, color_line, color_seg)
            self.draw_laser(img, 0, 0x1e, 0x69, v, color_line, color_seg)
        elif frame == 1:
            self.draw_laser(img, 0, 0x3c, 0x32, 0, color_line, color_seg)
            self.draw_laser(img, 0, 0x1e, 0x69, v, color_line, color_seg)
            self.draw_laser(img, 0, 0x10e, w, 0xdc, color_line, color_seg)
            self.draw_laser(img, 0x5a, v, 0xa0, 0, color_line, color_seg)
        elif frame == 2 or frame == 3:
            self.draw_laser(img, 0, 0x3c, 0x32, 0, color_line, color_seg)
            self.draw_laser(img, 0, 0x1e, 0x69, v, color_line, color_seg)
            self.draw_laser(img, 0, 0x10e, w, 0xdc, color_line, color_seg)
            self.draw_laser(img, 0x5a, v, 0xa0, 0, color_line, color_seg)
            self.draw_laser(img, 0, 0x6e, w, 0x122, color_line, color_seg)

    def draw_boss_skill_laser(self, obj, img):
        def rd(off):
            return s32(u32(obj[off]) | (u32(obj[off + 1]) << 8)
                       | (u32(obj[off + 2]) << 16)
                       | (u32(obj[off + 3]) << 24))
        f1c = rd(0x1c)
        f0c = rd(0xc)
        f10 = rd(0x10)
        f20 = rd(0x20)
        a = self.camx
        b = self.camy
        cl = 0xffffff
        cs = 0xffff
        if f1c > f0c:
            self.draw_laser(img, f0c - a, f10 - b, f1c - a - 0xa,
                            f20 - b - 0x7d, cl, cs)
            self.draw_laser(img, f0c - a, f10 - b, f1c - a + 0xa,
                            f20 - b - 0x7d, cl, cs)
        else:
            self.draw_laser(img, f1c - a - 0xa, f20 - b - 0x7d,
                            f0c - a, f10 - b, cl, cs)
            self.draw_laser(img, f1c - a + 0xa, f20 - b - 0x7d,
                            f0c - a, f10 - b, cl, cs)

    def beam_tail(self, img, x, y, a, c4, c7):
        self.set_alpha(a)
        lim = y - c4
        self.draw_image(img, x, y, 7, 1)
        for i in range(lim):
            self.set_alpha(a)
            self.draw_sub(x, lim - 1 - i, c7, 1, img, 0, 0, 1, 1)

    def beam_focus_consts(self, fr):
        if fr == 0:
            return 0xf, 0xff, 0x60, 0x52
        if fr == 1:
            return 6, 0xff, 6, 0x12
        if fr == 2:
            return 0x25, 0xff, 0x5a, 0xca
        if fr == 3:
            return 0x25, 0x7d, 0x5a, 0xca
        return 0, 0, 0, 0

    def draw_ex(self, img, x, y, p3, flip, flag):
        px = s32(u32(self.obj[0x14]) | (u32(self.obj[0x15]) << 8)
                 | (u32(self.obj[0x16]) << 16) | (u32(self.obj[0x17]) << 24))
        py = s32(u32(self.obj[0x18]) | (u32(self.obj[0x19]) << 8)
                 | (u32(self.obj[0x1a]) << 16) | (u32(self.obj[0x1b]) << 24))
        self.log.append('POS %d %d' % (px, py))
        self.log.append('DX %d %d %d %d %d %d' % (img, x, y, p3, flip,
                                                  flag))

    def draw(self):
        o = self.obj
        log = self.log
        tipo = s32(u32(o[0]) | (u32(o[1]) << 8) | (u32(o[2]) << 16)
                   | (u32(o[3]) << 24))
        dir5 = o[5]
        dirn = self.md(s8(dir5))
        if dir5 & 1:
            arg = 0 if s8(dir5) == 7 else s8((dir5 + 1) & 0xff)
            dirn = self.md(arg)
        frame = s32(u32(o[0x24]) | (u32(o[0x25]) << 8)
                    | (u32(o[0x26]) << 16) | (u32(o[0x27]) << 24))
        total = s32(self.total[tipo])
        f = 0 if total == 0 else int(frame - total * int(frame / total))
        action = u32(self.anim[tipo * 0x50 + dirn * 0x14 + f])
        aoff = s32(action) * 0x14 + tipo * 0x1e0
        asw = self.action[aoff // 4:aoff // 4 + 5]
        is_id = s32(asw[0])
        flip_type = s32(asw[1])
        alpha = s32(asw[2])
        scale = s32(asw[3])
        sel = s32(asw[4])
        flag = 1
        if sel == 0:
            flip_arg = 0
        elif sel == 2:
            flag = 0
            flip_arg = 7
        else:
            flag = 0
            flip_arg = 0
        ioff = is_id * 0xc + tipo * 0x120
        iw = self.iset[ioff // 4:ioff // 4 + 3]
        img_id = s32(iw[0])
        x0 = s32(u32(o[0xc]) | (u32(o[0xd]) << 8) | (u32(o[0xe]) << 16)
                 | (u32(o[0xf]) << 24))
        y0 = s32(u32(o[0x10]) | (u32(o[0x11]) << 8) | (u32(o[0x12]) << 16)
                 | (u32(o[0x13]) << 24))
        x = s32(u32(o[0xc]) | (u32(o[0xd]) << 8) | (u32(o[0xe]) << 16)
                | (u32(o[0xf]) << 24)) + s32(iw[1]) - self.camx
        y = s32(u32(o[0x10]) | (u32(o[0x11]) << 8) | (u32(o[0x12]) << 16)
                | (u32(o[0x13]) << 24)) + s32(iw[2]) - self.camy
        struct.pack_into('<i', o, 0x14, x)
        struct.pack_into('<i', o, 0x18, y)
        img = u32(self.img[img_id])
        if img == 0:
            return
        if tipo == 0x62:
            if dirn & 1:
                self.set_flip(3)
            self.draw_ex(img, self.scrw, self.scrh, 4, 7, 1)
            return
        if tipo == 0x8a:
            idx = s8(o[5])
            t0 = s8(self.ftab[idx * 2] & 0xff)
            t1 = s8(self.ftab[idx * 2 + 1] & 0xff)
            bx = x0 + 0x3c * t0 - self.camx
            by = y0 + 0x3c * t1 - self.camy
            dy, a, c4, c7 = self.beam_focus_consts(frame)
            self.beam_tail(img, bx, by + dy, a, c4, c7)
            return
        if tipo == 0xb9:
            self.draw_laser_effect(img, frame)
            return
        if tipo == 0xba:
            self.draw_boss_skill_laser(o, img)
            return
        if tipo == 0xc5:
            bx = x0 - self.camx
            by = y0 - self.camy
            if frame == 0:
                dy, c4, c7 = 0xf, 0x60, 0x52
            elif frame == 1 or frame == 2:
                dy, c4, c7 = 6, 6, 0x12
            else:
                dy, c4, c7 = 0, 0, 0
            self.beam_tail(img, bx, by + dy, 0xff, c4, c7)
            return
        if tipo == 0xca:
            bx = x0 - self.camx
            by = y0 - self.camy
            dy, a, c4, c7 = self.beam_focus_consts(frame)
            self.beam_tail(img, bx, by + dy, a, c4, c7)
            return
        alpha = s32(u32(alpha) * 255)
        alpha = int(alpha / 10)
        self.set_alpha(alpha ^ 0xff)
        if scale > 0xa:
            scale = 0xa - scale
        self.set_scale(scale)
        self.set_flip(flip_type)
        self.draw_ex(img, x, y, 0, flip_arg, flag)

    # B-M5.9: wrappers de capa (drawFrontAllEffect 0x68e64 /
    # drawBackAllEffect 0x68ed8), gates y quirks de flujo 1:1.
    def draw_effect(self, e):
        self.obj = e
        self.draw()

    def frall(self):
        for i in range(self.fx_count):
            e = self.fx_list[i]
            if e is None:
                break
            fr = struct.unpack_from('<i', bytes(e), 0x24)[0]
            if e[4] != 0 and fr >= 0:
                self.draw_effect(e)
        for i in range(self.pt_count):
            p = self.pt_list[i]
            if p is None:
                return
            if p[8] != 0:
                self.log.append('PT %d' % p[8])

    def bkall(self):
        self.log.append('SB')
        for i in range(self.fx_count):
            e = self.fx_list[i]
            if e is None:
                break
            fr = struct.unpack_from('<i', bytes(e), 0x24)[0]
            if e[4] == 0 and fr >= 0:
                self.draw_effect(e)
        for i in range(self.pt_count):
            p = self.pt_list[i]
            if p is None:
                return
            if p[8] == 0:
                self.log.append('PT %d' % p[8])


def run_case(name, script):
    m = Mirror()
    expect = []
    for cmd in script:
        p = cmd.split()
        c = p[0]
        v = [int(x, 0) for x in p[1:]]
        if c == 'total':
            m.total[:len(v)] = [u32(x) for x in v]
        elif c == 'animbase':
            m.anim_base = v[0]
        elif c == 'anim':
            m.anim[:len(v)] = [u32(x) for x in v]
        elif c == 'action':
            m.action[:len(v)] = [u32(x) for x in v]
        elif c == 'iset':
            m.iset[:len(v)] = [u32(x) for x in v]
        elif c == 'img':
            m.img[:len(v)] = [u32(x) for x in v]
        elif c == 'camx':
            m.camx = v[0]
        elif c == 'camy':
            m.camy = v[0]
        elif c == 'scrw':
            m.scrw = v[0]
        elif c == 'scrh':
            m.scrh = v[0]
        elif c == 'ftab':
            m.ftab[:len(v)] = [x & 0xff for x in v]
        elif c == 'obj':
            m.obj = bytearray(0x2c)
            struct.pack_into('<I', m.obj, 0, v[0])
            m.obj[4] = v[1]
            m.obj[5] = v[2]
            struct.pack_into('<i', m.obj, 0xc, v[3])
            struct.pack_into('<i', m.obj, 0x10, v[4])
            struct.pack_into('<i', m.obj, 0x24, v[5])
        elif c == 'draw':
            m.draw()
        elif c == 'drval':
            m.dr_ret = v[0]
        elif c == 'laser':
            m.draw_laser(v[0], v[1], v[2], v[3], v[4], v[5], v[6])
        elif c == 'lvals':
            m.laser_y = v[0]
            m.laser_x = v[1]
        elif c == 'le':
            m.draw_laser_effect(v[0], v[1])
        elif c == 'objf':
            struct.pack_into('<i', m.obj, 0x1c, v[0])
            struct.pack_into('<i', m.obj, 0x20, v[1])
        elif c == 'bsl':
            m.draw_boss_skill_laser(m.obj, v[0])
        elif c == 'wdummies':
            m.fxd1 = bytearray(0x2c)
            m.fxd2 = bytearray(0x2c)
            m.ptd1 = bytearray(0x2c)
            m.ptd0 = bytearray(0x2c)
            m.fxd1[4] = 1
            m.fxd2[4] = 0
            struct.pack_into('<i', m.fxd1, 0x24, -1)
            struct.pack_into('<i', m.fxd2, 0x24, -1)
            m.ptd1[8] = 1
            m.ptd0[8] = 0
        elif c == 'fxset':
            pick = {0: m.obj, 1: m.fxd1, 2: m.fxd2}
            m.fx_list[v[0]] = None if v[1] < 0 else pick[v[1]]
        elif c == 'ptset':
            pick = {0: m.obj, 1: m.ptd1, 2: m.ptd0}
            m.pt_list[v[0]] = None if v[1] < 0 else pick[v[1]]
        elif c == 'fxcnt':
            m.fx_count = v[0]
        elif c == 'ptcnt':
            m.pt_count = v[0]
        elif c == 'frall':
            m.frall()
        elif c == 'bkall':
            m.bkall()
        elif c == 'scr':
            expect.append('POS %d %d' % struct.unpack('<ii',
                                                      bytes(m.obj[0x14:0x1c])))
        elif c == 'log':
            expect.extend(m.log)
        elif c == 'logclr':
            m.log = []
    inp = '\n'.join(script) + '\n'
    r = subprocess.run(['/tmp/eogolden'], input=inp, capture_output=True,
                       text=True, timeout=30)
    got = r.stdout.split()
    exp = []
    for line in expect:
        exp.extend(line.split())
    if got != exp:
        print('FALLO %s' % name)
        print('  script:', script)
        print('  esperado:', exp)
        print('  obtenido:', got)
        if r.stderr:
            print('  stderr:', r.stderr.strip()[:300])
        return False
    print('OK %s' % name)
    return True


def main():
    cc = subprocess.run(['cc', '-O2', '-std=c99', '-Wall', '-Wextra',
                         '-Iport/src', 'tests/effectobj_golden.c',
                         'port/src/effectobj.c', '-o', '/tmp/eogolden'],
                        capture_output=True, text=True)
    if cc.returncode != 0 or cc.stderr.strip():
        print('BUILD FALLO:\n' + cc.stderr)
        return 1
    ok = True

    # E1: default draw completo — math de alpha/scale/flip, posiciones
    ok &= run_case('default_draw', [
        'total 5',
        'anim 0 0 0 0',          # entry 2 = action 1 (con anim[2]=1)
        'animbase 0',
        'action 0 3 5 3 0  1 9 7 1 1',
        'iset 2 10 20  2 10 20  2 10 20',
        'img 0 0 0x5b0002',
        'camx 100', 'camy 50',
        'obj 0 0 0 1000 2000 7',
        'draw', 'log', 'logclr',
        'scr',
    ])

    # E2: dir impar -> re-llamado (arg+1; 7 -> 0; 0xff -> 0); par -> 1 llamada
    ok &= run_case('dir_odd', [
        'total 5',
        'anim 0 0 0',            # entry 0x78=120 -> anim[120]=0
        'action 0 0 0 0 0',
        'iset 0 0 0',
        'img 0x5b0001',
        'obj 0 0 5 0 0 0',
        'draw', 'log',
        'obj 0 0 7 0 0 0', 'draw', 'log',
        'obj 0 0 0xff 0 0 0', 'draw', 'log',
        'obj 0 0 4 0 0 0', 'draw', 'log',
    ])

    # E3: los lasers 0xb9/0xba ya van por su port 1:1 (B-M5.8); con
    # V=W=0 los recorridos caben en el log de 512 entradas
    ok &= run_case('specials', [
        'total 0',
        'anim 0',
        'action 0 0 0 0 0',
        'iset 3 0 0',
        'img 0x5b0003',
        'obj 0xb9 0 0 0 0 0',
        'draw', 'log', 'logclr',
        'obj 0xba 0 0 0 0 0', 'objf 110 200',
        'draw', 'log',
    ])

    # E11: red rush — dir par sin flip, impar SetFlipType(3)
    ok &= run_case('red_rush', [
        'total 0', 'anim 0', 'action 0 0 0 0 0', 'iset 0 0 0',
        'img 0x5b0001',
        'scrw 480', 'scrh 320',
        'obj 0x62 0 2 0 0 0',
        'draw', 'log', 'logclr',
        'obj 0x62 0 3 0 0 0', 'draw', 'log',
    ])

    # E12: yellow focus — tabla 0x79490, frames 0..3 + default, estela
    ok &= run_case('yellow_focus', [
        'total 5', 'anim 0', 'action 0 0 0 0 0',
        'iset 0 0 0', 'img 0x5b0001',
        'ftab 3 -2 1 1 -1 2 0 0',
        'camx 100', 'camy 50',
        'obj 0x8a 0 0 500 400 0',
        'draw', 'log', 'logclr',
        'obj 0x8a 0 0 500 400 1', 'draw', 'log', 'logclr',
        'obj 0x8a 0 0 500 400 2', 'draw', 'log', 'logclr',
        'obj 0x8a 0 0 500 400 3', 'draw', 'log', 'logclr',
        'obj 0x8a 0 0 500 400 9', 'draw', 'log',
    ])

    # E13: boss canon — sin tabla, alpha siempre 0xff, frames 0..3
    ok &= run_case('canon', [
        'total 5', 'anim 0', 'action 0 0 0 0 0',
        'iset 0 0 0', 'img 0x5b0001',
        'ftab 9 9 9 9 9 9 9 9',
        'camx 10', 'camy 20',
        'obj 0xc5 0 0 500 250 0',
        'draw', 'log', 'logclr',
        'obj 0xc5 0 0 500 250 1', 'draw', 'log', 'logclr',
        'obj 0xc5 0 0 500 250 2', 'draw', 'log', 'logclr',
        'obj 0xc5 0 0 500 250 3', 'draw', 'log',
    ])

    # E14: marduk — NO lee la tabla (cambiarla no altera la salida)
    ok &= run_case('marduk', [
        'total 5', 'anim 0', 'action 0 0 0 0 0',
        'iset 0 0 0', 'img 0x5b0001',
        'ftab 7 7 7 7 7 7 7 7',
        'camx 5', 'camy 6',
        'obj 0xca 0 0 500 300 0',
        'draw', 'log', 'logclr',
        'ftab -9 -9 -9 -9 -9 -9 -9 -9',
        'obj 0xca 0 0 500 300 3', 'draw', 'log',
    ])

    # E4: handle 0 -> no dibuja PERO posiciones escritas
    ok &= run_case('img_zero', [
        'total 5',
        'anim 0',
        'action 0 0 0 0 0',
        'iset 0 15 25',
        'img 0',
        'camx 5', 'camy 7',
        'obj 0 0 0 100 200 0',
        'draw', 'log', 'logclr',
        'scr',
    ])

    # E5: selector 0/2/otro -> (flag, flip) = (1,0)/(0,7)/(0,0);
    # SetFlipType SIEMPRE recibe flipType de as+4
    ok &= run_case('selector', [
        'total 5',
        'anim 0',
        'action 0 9 5 3 0  0 9 5 3 2  0 9 5 3 1',
        'iset 0 0 0',
        'img 0x5b0001',
        'obj 0 0 0 0 0 0',
        'draw', 'log', 'logclr',
        'anim 0 1', 'obj 0 0 0 0 0 0', 'draw', 'log', 'logclr',
        'anim 0 2', 'obj 0 0 0 0 0 0', 'draw', 'log',
    ])

    # E6: quirk de escala (>0xa -> 0xa - scale, negativa)
    ok &= run_case('scale_quirk', [
        'total 5',
        'anim 0',
        'action 0 0 5 11 0  0 0 5 10 0  0 0 5 0x7fffffff 0',
        'iset 0 0 0',
        'img 0x5b0001',
        'obj 0 0 0 0 0 0',
        'draw', 'log', 'logclr',
        'anim 0 1', 'draw', 'log', 'logclr',
        'anim 0 2', 'draw', 'log',
    ])

    # E7: math de alpha ((a*255)/10)^0xff con wrap y negativos
    ok &= run_case('alpha_math', [
        'total 5',
        'anim 0',
        'action 0 0 10 3 0  0 0 0 3 0  0 0 0x2000000 3 0'
        ' 0 0 0xfffffffb 3 0',
        'iset 0 0 0',
        'img 0x5b0001',
        'obj 0 0 0 0 0 0',
        'draw', 'log', 'logclr',
        'anim 0 1', 'draw', 'log', 'logclr',
        'anim 0 2', 'draw', 'log', 'logclr',
        'anim 0 3', 'draw', 'log',
    ])

    # E8: frame negativo -> resto idivmod negativo (trunc hacia 0),
    # entry de anim negativo con animbase
    ok &= run_case('frame_neg', [
        'total 5',
        'animbase 4',
        'anim 0 7 0 0 9 0 0 0',
        'action 0 0 5 3 0',
        'iset 0 0 0',
        'img 0x5b0001',
        'obj 0 0 0 0 0 -7',
        'draw', 'log', 'logclr',
        'obj 0 0 0 0 0 -1', 'draw', 'log',
    ])

    # E9: camara negativa y offsets de iset grandes
    ok &= run_case('camera', [
        'total 5',
        'anim 0',
        'action 0 0 5 3 0',
        'iset 0 -300 -450',
        'img 0x5b0001',
        'camx -100', 'camy -200',
        'obj 0 0 0 1000 2000 0',
        'draw', 'log',
    ])

    # E10: dos draws seguidos (estado persistente, log acumulado)
    ok &= run_case('two_draws', [
        'total 5',
        'anim 0',
        'action 0 0 5 3 0',
        'iset 0 1 2',
        'img 0x5b0001',
        'camx 0', 'camy 0',
        'obj 0 0 0 10 20 0',
        'draw',
        'obj 0 0 0 30 40 1',
        'draw', 'log',
    ])

    # L1: laser diagonal adx>ady, trazo grueso (rate 100 -> DR siempre
    # 1 en el binario; aqui el hook es configurable y arranca a 1)
    ok &= run_case('laser_diag_thick', [
        'laser 7 10 10 50 30 0x11223344 0x55667788',
        'log', 'logclr',
        'laser 7 0 0 100 30 -1 0x1234',
        'log',
    ])

    # L2: laser empinado ady>adx (rama 2: y paso 1, x por cociente)
    ok &= run_case('laser_steep', [
        'laser 7 5 0 15 60 2 3',
        'log', 'logclr',
        'laser 7 0 100 10 20 4 5',
        'log',
    ])

    # L3: trazo fino (drval 0 -> GRP_DrawSubImage; camino muerto con
    # rate 100 en el binario, portado 1:1)
    ok &= run_case('laser_thin', [
        'drval 0',
        'laser 7 0 0 40 10 6 7',
        'log', 'logclr',
        'laser 7 0 0 10 40 8 9',
        'log',
    ])

    # L4: horizontal (ady=0, rama 1: y constante) y vertical (adx=0,
    # rama 2: x constante — sin div por cero, la cola pre-chequea)
    ok &= run_case('laser_axes', [
        'laser 7 3 9 43 9 1 2',
        'log', 'logclr',
        'laser 7 8 4 8 44 3 4',
        'log', 'logclr',
        'drval 0',
        'laser 7 2 6 2 26 5 6',
        'log',
    ])

    # L5: degenerado 0x0 (solo SC/DR/SA/SC/DL) y flag por sentido de y
    ok &= run_case('laser_edge', [
        'laser 7 12 34 12 34 0 0xff',
        'log', 'logclr',
        'laser 7 0 100 30 20 7 8',
        'log', 'logclr',
        'laser 7 0 20 30 100 9 10',
        'log',
    ])

    # L6: quirk +x — con x2<x1 el binario sigue avanzando x desde x1
    ok &= run_case('laser_leftward', [
        'laser 7 100 0 40 0 11 12',
        'log', 'logclr',
        'laser 7 50 0 10 30 13 14',
        'log',
    ])

    # L7: drawLaserEffect — frame 0 (2 rayos) y frame 1 (4, con V/W)
    ok &= run_case('le_frames01', [
        'lvals 40 70',
        'le 9 0',
        'log', 'logclr',
        'le 9 1',
        'log',
    ])

    # L8: frames 2 y 3 comparten handler (5 rayos); default >3 blanco;
    # frame negativo cae al default (bhi sin signo)
    ok &= run_case('le_frames23_def', [
        'lvals -30 20',
        'le 9 2',
        'log', 'logclr',
        'le 9 3',
        'log', 'logclr',
        'le 9 7',
        'log', 'logclr',
        'le 9 -1',
        'log',
    ])

    # L9: drawBossSkillLaser — vertical (f1c>f0c, ±0xa en x) y
    # horizontal (f1c<=f0c), con cámara
    ok &= run_case('bsl', [
        'camx 5', 'camy 7',
        'lvals 0 0',
        'objf 110 200',
        'bsl 4',
        'log', 'logclr',
        'objf 90 160',
        'bsl 4',
        'log',
    ])

    # L10: dispatcher 0xba completo — img del pool llega al port y el
    # obj del slot 0 define los extremos
    ok &= run_case('bsl_dispatch', [
        'total 0', 'anim 0', 'action 0 0 0 0 0',
        'iset 0 0 0', 'img 0x5b0002',
        'camx 3', 'camy 4',
        'lvals 0 0',
        'obj 0xba 0 0 200 100 0', 'objf 150 210',
        'draw', 'log',
    ])

    # W1: drawFrontAllEffect 0x68e64 — gates (capa rec[4]!=0,
    # frame rec[0x24]>=0), NULL de efectos corta el loop 1, NULL de
    # partículas termina la función (PT posterior NO aparece)
    ok &= run_case('front_all_gates', [
        'total 1', 'anim 0 0 0 0', 'animbase 0',
        'action 0 0 0 0 0', 'iset 0 0 0', 'img 0x5b0001',
        'camx 0', 'camy 0',
        'wdummies',
        'obj 0 1 0 5 5 0',
        'fxset 0 1', 'fxset 1 0', 'fxset 2 2', 'fxset 3 -1',
        'fxcnt 4',
        'ptset 0 2', 'ptset 1 1', 'ptset 2 -1', 'ptset 3 1',
        'ptcnt 4',
        'frall', 'log',
    ])

    # W2: drawBackAllEffect 0x68ed8 — SB primero, gates invertidos
    # (capa rec[4]==0, clase rec[8]==0), salida normal sin NULL
    ok &= run_case('back_all_gates', [
        'total 1', 'anim 0 0 0 0', 'animbase 0',
        'action 0 0 0 0 0', 'iset 0 0 0', 'img 0x5b0002',
        'camx 7', 'camy 9',
        'wdummies',
        'obj 0 0 0 30 40 2',
        'fxset 0 1', 'fxset 1 0', 'fxset 2 -1',
        'fxcnt 3',
        'ptset 0 0', 'ptset 1 2', 'ptset 2 1',
        'ptcnt 3',
        'bkall', 'log',
    ])

    # W3: NULL en la lista de efectos corta TODO el loop 1 (el objeto
    # dibujable después del NULL NO aparece) y el loop 2 corre
    ok &= run_case('front_all_null_break', [
        'total 1', 'anim 0 0 0 0', 'animbase 0',
        'action 0 0 0 0 0', 'iset 0 0 0', 'img 0x5b0001',
        'wdummies',
        'obj 0 1 0 5 5 0',
        'fxset 0 0', 'fxset 1 -1', 'fxset 2 0',
        'fxcnt 3',
        'ptset 0 1',
        'ptcnt 1',
        'frall', 'log',
    ])

    print('SUITE B-M5.5+5.7+5.8+5.9: %s' % ('OK' if ok else 'FALLOS'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
