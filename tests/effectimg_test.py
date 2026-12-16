#!/usr/bin/env python3
# Golden espejo del sistema de imagenes de efectos (B-M5.4).
# Espejo independiente de la semantica del asm trazado insn a insn
# (fase0_efectos_particulas.md §36.83): init 0x66b80, makeEffect
# 0x66c64 + loader 0x66be0, precarga 0x66ce8, set/get current
# 0x66d50/0x66d60, release por tipo 0x66d70 (con los quirks de marcas),
# freeAll 0x66e84. Ejecuta el mismo guion contra el driver C
# tests/effectimg_golden.c y compara TODAS las respuestas.

import struct
import subprocess
import sys

POOL = 0x20
REC = 0x2C
HANDLES = 0x18E
IDS_N = 8


def s32(v):
    return struct.unpack('<i', struct.pack('<I', v & 0xffffffff))[0]


def s16(v):
    return struct.unpack('<h', struct.pack('<H', v & 0xffff))[0]


class Pool:
    def __init__(self):
        self.recs = [bytearray(REC) for _ in range(POOL)]
        for r in self.recs:
            struct.pack_into('<i', r, 8, -1)
        self.lst = [None] * (POOL + 1)   # None = NULL; ('p', i) = &recs[i];
        self.count = 0                   # ('o', v) = offset (init maestro)
        self.cur = 0
        self.flag = 0
        self.S = [0] * 6
        self.pcalls = 0
        self.handles = [0] * HANDLES
        self.ids = [-1] * (64 * IDS_N)
        self.currow = [-1] * 41
        self.fm = 0x1234abcd
        self.gwidx = None
        self.dlog = []

    def ld(self, buf, off):
        return struct.unpack_from('<I', buf, off)[0]

    def st(self, buf, off, v):
        struct.pack_into('<I', buf, off, v & 0xffffffff)

    def create_image(self, idx):
        self.handles[idx] = 0x5b0000 + idx
        self.dlog.append('CI %d' % idx)

    def destroy(self, h):
        self.dlog.append('DT %u' % h)

    def init(self):                                 # 0x66b80
        for r in self.recs:
            self.st(r, 8, 0xffffffff)
        self.lst = [0] * (POOL + 1)
        self.count = 0

    def load_for_tipo(self, rec):                   # 0x66be0
        tipo = s32(self.ld(rec, 0))
        for k in range(IDS_N):
            i = self.ids[tipo * IDS_N + k]
            if i < 0:
                break
            if self.handles[i] == 0:
                self.create_image(i)

    def make(self, x, y, capa, dirn, tipo, a6):     # 0x66c64
        idx = -1
        for i in range(POOL):
            if s32(self.ld(self.recs[i], 8)) < 0:
                idx = i
                break
        if idx < 0:
            return -1
        self.st(self.recs[idx], 8, idx)
        cnt = self.count
        if cnt < 0:
            return -1
        if 0 <= cnt < len(self.lst):
            self.lst[cnt] = ('p', idx)
        cnt += 1
        self.count = cnt
        if cnt > POOL:
            return -1
        r = self.recs[idx]
        self.st(r, 0, tipo)
        r[4] = capa & 0xff
        r[5] = dirn & 0xff
        self.st(r, 0xc, x)
        self.st(r, 0x10, y)
        self.st(r, 0x24, 0xffffffff)
        self.st(r, 0x28, a6)
        self.load_for_tipo(r)
        return s32(self.ld(r, 8))

    def preload(self):                              # 0x66ce8
        for i in range(HANDLES):
            if self.handles[i] == 0:
                self.create_image(i)

    def release(self, rec):                         # 0x66d70
        cur = self.cur
        tipo = s32(self.ld(rec, 0))
        if cur >= 0:
            base = cur * 41
            if base + 41 <= len(self.currow):
                for i in range(41):
                    v = s16(self.currow[base + i])
                    if v < 0:
                        continue
                    if v == tipo:
                        return
        marks = [self.ids[tipo * IDS_N + k] for k in range(IDS_N)]
        for i in range(self.count):
            if i >= len(self.lst) or self.lst[i] is None:
                continue
            r = self.recs[self.lst[i][1]]
            rtipo = s32(self.ld(r, 0))
            ridx = s32(self.ld(r, 8))
            if ridx == s32(self.ld(rec, 8)):
                continue
            if rtipo == tipo:
                return
            for k in range(IDS_N):
                oid = self.ids[rtipo * IDS_N + k]
                for j in range(IDS_N):
                    if marks[j] < 0:
                        break
                    if oid == marks[j]:
                        marks[k] = -1
        for k in range(IDS_N):
            i = marks[k]
            if i >= 0 and self.handles[i] != 0:
                self.destroy(self.handles[i])
                self.handles[i] = 0
        self.fm = 0

    def free_all(self):                             # 0x66e84
        for i in range(HANDLES):
            if self.handles[i] != 0:
                self.destroy(self.handles[i])
                self.handles[i] = 0
        self.fm = 0

    def _row_tipo(self, wi, k):
        if wi * 41 + k >= len(self.currow):
            return None
        return s16(self.currow[wi * 41 + k])

    def load_for_weapon(self):                      # 0x66ebc
        if self.gwidx is None:
            return
        wi = self.gwidx
        if wi < 0:
            return
        for k in range(41):                         # 0x66ef0-f38
            tipo = self._row_tipo(wi, k)
            if tipo is None:
                return
            if tipo < 0:
                return                              # 0x66ef6: CORTA
            for j in range(8):                      # 0x66f06-f32
                v = self.ids[tipo * IDS_N + j]
                if v < 0:
                    break                           # 0x66f0c
                if self.handles[v] == 0:
                    self.create_image(v)

    def release_weapon_tipo(self, tipo):            # 0x66f60
        if self.ids is None:
            return
        marks = [self.ids[tipo * IDS_N + j] for j in range(IDS_N)]
        for i in range(self.count):                 # 0x66fe8-fec
            if i >= len(self.lst) or self.lst[i] is None:
                continue
            r = self.recs[self.lst[i][1]]
            rtipo = s32(self.ld(r, 0))
            if rtipo == tipo:
                return      # 0x66fa8: SIN destroy NI fm = 0
            for a in range(IDS_N):              # 0x66fd8/fe0 (A-V18)
                for b in range(IDS_N):          # 0x66fb2-fd6
                    vb = self.ids[tipo * IDS_N + b]
                    va = self.ids[rtipo * IDS_N + a]
                    if vb < 0:
                        break       # 0x66fb6 blt: aborta scan b, sig a
                    if va == vb:
                        marks[a] = -1   # 0x66fc6-d0
        for j in range(IDS_N):                      # 0x66ff4-12
            v = marks[j]
            if v < 0:
                continue
            if self.handles[v] != 0:
                self.destroy(self.handles[v])
                self.handles[v] = 0
        self.fm = 0

    def free_for_weapon(self, wi):                  # 0x67038
        for k in range(41):
            tipo = self._row_tipo(wi, k)
            if tipo is None:
                return
            if tipo < 0:
                return                              # 0x6704c: CORTA
            self.release_weapon_tipo(tipo)

    def init_master(self):                          # 0x67ad0
        for r in self.recs:
            r[:] = bytes(REC)                       # memset 0x67ae8-f6
            struct.pack_into('<i', r, 8, -1)  # str r7,[r1,#8] (A-V15)
        self.lst = [None] * POOL + [self.lst[POOL]]  # stm r2!,{r6}; r6=0
        self.count = 0
        self.flag = 0
        self.handles = [0] * HANDLES
        self.S = [0] * 6
        self.pcalls += 1

    def tick(self):                                 # 0x67060
        i = 0
        while i < self.count:
            e = self.lst[i]
            if e is None or e[0] != 'p':
                return                              # quirk 0x6707a: aborta
            r = self.recs[e[1]]
            fr = s32(self.ld(r, 0x24)) + 1
            dur = s32(self.ld(r, 0x28))
            self.st(r, 0x24, fr)
            if fr >= dur:
                self.release(r)                     # 0x66d70
                self.st(r, 8, 0xffffffff)
                self.flag = 1
            i += 1
        if not self.flag:                           # 0x670ac
            return
        self.flag = 0                               # 0x670b2-b4
        for a in range(self.count):                 # pasada 1: desc por [8]
            for b in range(a + 1, self.count):
                ra = self.recs[self.lst[a][1]]
                rb = self.recs[self.lst[b][1]]
                if s32(self.ld(ra, 8)) < s32(self.ld(rb, 8)):
                    self.lst[a], self.lst[b] = self.lst[b], self.lst[a]
        n = 0                                       # reconto lideres >= 0
        while n < self.count and \
                s32(self.ld(self.recs[self.lst[n][1]], 8)) >= 0:
            n += 1
        self.count = n
        for a in range(self.count):                 # pasada 2: asc prefijo
            for b in range(a + 1, self.count):
                ra = self.recs[self.lst[a][1]]
                rb = self.recs[self.lst[b][1]]
                if s32(self.ld(ra, 8)) > s32(self.ld(rb, 8)):
                    self.lst[a], self.lst[b] = self.lst[b], self.lst[a]


class Golden:
    def __init__(self):
        self.m = Pool()

    def run(self, script):
        out = []
        for cmd in script:
            out.extend(self.do(cmd))
        return out

    def do(self, cmd):
        m = self.m
        p = cmd.split()
        c = p[0]
        v = [int(x, 0) for x in p[1:]]
        if c == 'init':
            self.m = Pool()
        elif c == 'ids':
            t = v[0]
            m.ids[t * IDS_N:t * IDS_N + IDS_N] = v[1:9]
        elif c == 'currow':
            m.currow = [x & 0xffff for x in v[:41]]
            while len(m.currow) < 41:
                m.currow.append(0xffff)
        elif c == 'setcur':
            m.cur = v[0]
        elif c == 'getcur':
            return ['GC %d' % m.cur]
        elif c == 'fm':
            m.fm = v[0]
        elif c == 'make':
            r = m.make(*v[:6])
            return ['MK %d' % r]
        elif c == 'preload':
            m.preload()
            return ['PL']
        elif c == 'rel':
            m.release(m.recs[v[0]])
            return ['RL']
        elif c == 'freeall':
            m.free_all()
            return ['FA']
        elif c == 'initm':
            m.S = [0x2a2a2a2a] * 6                  # pre-llenado del driver
            m.init_master()
            return ['IM %d %u %u' % (m.pcalls, m.S[0] & 0xffffffff,
                                     m.S[5] & 0xffffffff)]
        elif c == 'tick':
            m.tick()
            return ['TK']
        elif c == 'lsthack':
            m.lst[v[0]] = None if v[1] == 0 else ('p', v[1])
            return []
        elif c == 'lstd':
            return ['LS %d %d' % (i, 0 if m.lst[i] is None else m.lst[i][1])
                    for i in range(POOL)]
        elif c == 'flag':
            return ['FG %d' % m.flag]
        elif c == 'gwidx':
            m.gwidx = v[0]
            return []
        elif c == 'loadw':
            m.load_for_weapon()
            return ['LW']
        elif c == 'relwt':
            m.release_weapon_tipo(v[0])
            return ['RW']
        elif c == 'freew':
            m.free_for_weapon(v[0])
            return ['FW']
        elif c == 'cnt':
            return ['CN %d' % m.count]
        elif c == 'fmv':
            return ['FM %d' % m.fm]
        elif c == 'recd':
            r = m.recs[v[0]]
            return ['RD %d %d %d %d %d %d %u %u' % (
                s32(m.ld(r, 0)), r[4], r[5], s32(m.ld(r, 8)),
                s32(m.ld(r, 0xc)), s32(m.ld(r, 0x10)),
                m.ld(r, 0x24), m.ld(r, 0x28))]
        elif c == 'hdz':
            return ['HZ %d %u' % (i, h) for i, h in enumerate(m.handles)
                    if h]
        elif c == 'dlogclr':
            m.dlog = []
        elif c == 'dlog':
            return list(m.dlog)
        return []


def run_case(name, script):
    g = Golden()
    expect = g.run(script)
    inp = '\n'.join(script) + '\n'
    r = subprocess.run(['/tmp/eigolden'], input=inp, capture_output=True,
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
                         '-Iport/src', 'tests/effectimg_golden.c',
                         'port/src/effectimg.c', '-o', '/tmp/eigolden'],
                        capture_output=True, text=True)
    if cc.returncode != 0 or cc.stderr.strip():
        print('BUILD FALLO:\n' + cc.stderr)
        return 1
    ok = True

    # E1: init + make — alta, fields, list, count, loader con ids
    ok &= run_case('init_make', [
        'init', 'ids 3 10 11 -1 13 14 15 16 17',
        'make 100 200 1 2 3 55',
        'recd 0', 'cnt', 'fmv',
        'dlog', 'hdz',
        'make 150 250 0 1 3 66',
        'recd 1', 'cnt', 'dlog',
    ])

    # E2: loader — id < 0 corta; handle existente no recrea
    ok &= run_case('loader_break', [
        'init', 'ids 1 5 -1 7 8 9 10 11 12',
        'preload', 'dlogclr',
        'make 0 0 0 0 1 0',
        'dlog', 'hdz',
        'ids 1 5 6 -1 8 9 10 11 12',
        'make 1 1 0 0 1 0',
        'dlog', 'hdz', 'cnt',
    ])

    # E3: precarga idempotente (398 handles, segunda pasada sin altas)
    ok &= run_case('preload', [
        'init', 'preload', 'cnt', 'fmv',
        'dlogclr', 'preload', 'dlog', 'hdz',
    ])

    # E4: release — tipo en fila current: no libera
    ok &= run_case('rel_current', [
        'init', 'ids 3 10 11 12 13 14 15 16 17',
        'currow 3 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1'
        ' -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1'
        ' -1 -1 -1 -1 -1',
        'make 0 0 0 0 3 0',
        'dlogclr', 'setcur 0', 'rel 0',
        'dlog', 'hdz', 'fmv',
    ])

    # E5: release — otro rec del mismo tipo activo: no libera
    ok &= run_case('rel_same_tipo', [
        'init', 'ids 3 10 11 12 13 14 15 16 17',
        'make 0 0 0 0 3 0',
        'make 1 1 0 0 3 0',
        'dlogclr', 'rel 0',
        'dlog', 'hdz', 'fmv',
    ])

    # E6: release — libera con sharing (quirk de marcas por posicion k)
    ok &= run_case('rel_sharing', [
        'init',
        'ids 3 10 11 12 13 14 15 16 17',
        'ids 4 12 20 21 22 23 24 25 26',
        'make 0 0 0 0 3 0',
        'make 1 1 0 0 4 0',
        'dlogclr', 'rel 0',
        'dlog', 'hdz', 'fmv', 'cnt',
    ])

    # E7: release — id del arg < 0 corta el barrido j (quirk)
    ok &= run_case('rel_negcut', [
        'init',
        'ids 3 10 11 -1 13 14 15 16 17',
        'ids 4 11 20 21 22 23 24 25 26',
        'ids 5 12 30 31 32 33 34 35 36',
        'make 0 0 0 0 3 0',
        'make 1 1 0 0 4 0',
        'make 2 2 0 0 5 0',
        'dlogclr', 'rel 0',
        'dlog', 'hdz', 'fmv',
    ])

    # E8: cuota DESPUES del alta — 33 makes con pool lleno
    ok &= run_case('quota', [
        'init', 'ids 1 5 6 7 8 9 10 11 12',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'make 0 0 0 0 1 0', 'make 0 0 0 0 1 0',
        'cnt', 'hdz', 'fmv',
    ])

    # E9: freeall — destruye todos y fm = 0
    ok &= run_case('freeall', [
        'init', 'preload', 'dlogclr', 'fm 777',
        'freeall', 'dlog', 'hdz', 'fmv',
    ])

    # E10: set/get current + cur < 0 salta el check de fila
    ok &= run_case('current', [
        'init', 'setcur 5', 'getcur', 'setcur -3', 'getcur',
        'ids 3 10 11 12 13 14 15 16 17',
        'make 0 0 0 0 3 0',
        'dlogclr', 'rel 0',
        'dlog', 'hdz', 'fmv',
    ])

    # E11 (B-M5.12, A-V15): initm 0x67ad0 — handles a 0, pool memset con
    # rec[8] = -1, lista = 0 ×32, count/flag 0, S zeroeada, hook
    # particulas 1 llamada
    ok &= run_case('initm', [
        'init', 'preload', 'initm',
        'lstd', 'cnt', 'flag', 'hdz', 'tick', 'cnt', 'flag',
    ])

    # E12 (B-M5.12): tick 0x67060 — expiracion, flag, sort desc, reconto,
    # sort asc del prefijo activo
    ok &= run_case('tick_expiry', [
        'init',
        'ids 3 10 11 12 13 14 15 16 17',
        'ids 4 20 21 22 23 24 25 26 27',
        'ids 5 30 31 32 33 34 35 36 37',
        'make 0 0 0 0 3 1', 'make 1 1 0 0 4 2', 'make 2 2 0 0 5 3',
        'dlogclr',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 1', 'recd 2',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 1', 'recd 2',
        'dlog', 'hdz', 'fmv',
        'tick', 'cnt', 'flag', 'recd 1', 'recd 2',
        'dlog', 'hdz', 'fmv',
    ])

    # E13 (B-M5.12): quirk NULL — list[i] == 0 aborta el bucle entero
    ok &= run_case('tick_null', [
        'init', 'ids 1 5 6 7 8 9 10 11 12',
        'make 0 0 0 0 1 5', 'make 1 1 0 0 1 5', 'make 2 2 0 0 1 5',
        'lsthack 1 0',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 2',
        'lsthack 0 0',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 1', 'recd 2',
    ])

    # E14 (B-M5.12): tick sin expiraciones — flag 0, sin sort, count intacto
    ok &= run_case('tick_noop', [
        'init', 'ids 1 5 6 7 8 9 10 11 12',
        'make 0 0 0 0 1 5', 'make 1 1 0 0 1 5',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 1',
    ])

    # E15 (B-M5.12, A-V15): tras initm rec[8] = -1 y list = 0 ×32:
    # make SÍ encuentra slot (devuelve 0), lista queda con puntero en [0]
    # (lstd antes del make: 0s crudos en ambos lados)
    ok &= run_case('initm_make_ok', [
        'initm', 'lstd', 'ids 1 5 6 7 8 9 10 11 12',
        'make 0 0 0 0 1 5', 'cnt', 'tick', 'cnt',
    ])

    # E16 (B-M5.12): expiracion seguida de NULL — flag queda a 1 SIN
    # sort ni reconto (el return del quirk salta la fase final)
    ok &= run_case('tick_null_after_expire', [
        'init', 'ids 1 5 6 7 8 9 10 11 12',
        'make 0 0 0 0 1 0', 'make 1 1 0 0 1 9',
        'dlogclr', 'lsthack 1 0',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 1', 'dlog',
        'tick', 'cnt', 'flag', 'recd 0', 'recd 1', 'dlog',
    ])

    # W1 (B-M5.13): loadw 0x66ebc — crea solo las capas no cargadas del
    # arma activa; tipo < 0 corta el barrido de la fila
    ok &= run_case('loadw', [
        'init',
        'currow 3 4 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1'
        ' -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1'
        ' -1 -1 -1 -1 -1',
        'gwidx 0', 'ids 3 10 11 -1 13 14 15 16 17',
        'ids 4 20 21 22 23 24 25 26 27',
        'dlogclr', 'fm 555',
        'loadw', 'dlog', 'hdz', 'fmv',
        'dlogclr', 'loadw', 'dlog',
    ])

    # W2 (B-M5.13): loadw con wi < 0 — no hace nada
    ok &= run_case('loadw_neg', [
        'init', 'gwidx -3', 'dlogclr', 'loadw', 'dlog', 'hdz', 'fmv',
    ])

    # W3 (B-M5.13): relwt 0x66f60 — rec activo del MISMO tipo: return sin
    # destruir y SIN fm = 0
    ok &= run_case('relwt_active', [
        'init', 'ids 3 10 11 12 13 14 15 16 17',
        'make 0 0 0 0 3 0',
        'dlogclr', 'fm 555', 'relwt 3',
        'dlog', 'hdz', 'fmv',
    ])

    # W4 (B-M5.13): relwt — sharing índice a índice con tipo activo
    # distinto; destruye el resto y fm = 0
    ok &= run_case('relwt_sharing', [
        'init',
        'ids 3 10 11 12 13 14 15 16 17',
        'ids 4 99 11 99 13 99 99 99 99',
        'make 0 0 0 0 4 0',
        'dlogclr', 'fm 555', 'relwt 3',
        'dlog', 'hdz', 'fmv',
    ])

    # W6 (A-V18): relwt PRODUCTO CRUZADO no alineado — contraejemplo de
    # ALFA: ids 3={10..17}, rec tipo 4 ids={17,99,...}: el binario marca
    # marks[0] (ids4[0]=17 == ids3[7]=17 via b=7) -> la posicion 0
    # (valor 10) queda protegida: CONSERVA 10 y destruye 11..17; el
    # mismo-indice no marcaria nada (A-V20: verificado a mano por ALFA)
    ok &= run_case('relwt_cross', [
        'init',
        'ids 3 10 11 12 13 14 15 16 17',
        'ids 4 17 99 99 99 99 99 99 99',
        'make 0 0 0 0 4 0',
        'preload', 'dlogclr', 'fm 555', 'relwt 3',
        'dlog', 'hdz', 'fmv',
    ])

    # W5 (B-M5.13): freew 0x67038 — recorre la fila del arma llamando a
    # relwt por tipo; tipo < 0 corta
    ok &= run_case('freew', [
        'init',
        'currow 4 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1'
        ' -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1'
        ' -1 -1 -1 -1 -1',
        'ids 4 20 21 22 23 24 25 26 27',
        'ids 5 30 31 32 33 34 35 36 37',
        'preload', 'dlogclr', 'fm 555',
        'freew 0', 'dlog', 'hdz', 'fmv',
    ])

    print('SUITE B-M5.4: %s' % ('OK' if ok else 'FALLOS'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
