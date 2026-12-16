#!/usr/bin/env python3
"""u446 / contract_jni §24: ciclo Java, clases w (renderer GL + input) e
y (multitouch).

Verifica sobre extracted/classes.dex:

- Clase w = GLSurfaceView.Renderer y dispatcher de entrada: campos
  a:Lcom/.../Natives;, b:Landroid/content/Context;, c/d:J (timers);
  métodos direct <init> VLII, a ZL, a ZLL; virtuales a VI/a VIII/
  b VI/b VIII/c VI/c VIII, onDrawFrame VL, onSurfaceChanged VLII,
  onSurfaceCreated VLL. Mapa de llamadas: <init> → Natives.<init>
  @0x42C54; a(VI) → ndkKeyPress @0x42D2C; a(VIII) → ndkTouchPress
  @0x42D48; b(VI) → ndkKeyRelease @0x42D64; b(VIII) →
  ndkTouchRelease @0x42D80; c(VI) → ndkKeyRepeat @0x42D9C; c(VIII) →
  ndkTouchDrag @0x42DB8; onDrawFrame → ndkOpenGLDraw @0x42DE4;
  onSurfaceChanged → ndkSurfaceChanged @0x42E70; onSurfaceCreated →
  w.a(ZL) @0x42EAA + ndkOpenGLInit(VLZ) @0x42EB2; a(ZL) → a(ZLL)
  @0x42C74. Strings: "GL_OES_framebuffer_object" (glGetString,
  chequeo FBO), " ", "com.oddyarts.AurumBladeEXNative" (y
  PackageManager.getApplicationInfo + ApplicationInfo.sourceDir +
  indexOf en <init>: verificación de ruta del APK; HIPÓTESIS:
  anti-tamper).
- Clase y = OnTouchListener multitouch: onTouch ZLL con
  MotionEvent.getAction/getActionIndex/getPointerCount/getPointerId/
  getX/getY; delega en Activity.h(Z) @0x42FBA y en w.a/b/c(VIII)
  @0x43010/0x4304A/0x43096/0x430E0/0x43128 (pulsar/soltar/arrastrar
  por dedo vía x: x.a = w, x.b = Activity, x.c = I).
- Activity: pauseGame ×1, resumeGame ×2 (única entrada Java externa
  al ciclo; el resto de Natives solo lo llama el nativo §13)."""
import struct
import sys

sys.path.insert(0, "tools")
import dexread as dx

N = 0
fails = []


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(name)
        print(f"FALLA: {name}: got {got} want {want}")


W = "Lcom/oddyarts/AurumBladeEXNative/w;"
Y = "Lcom/oddyarts/AurumBladeEXNative/y;"
X = "Lcom/oddyarts/AurumBladeEXNative/x;"
ACT = "Lcom/oddyarts/AurumBladeEXNative/AurumBladeEXNativeActivity;"
NAT = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
INVOKE = (0x6E, 0x6F, 0x70, 0x71, 0x72)
FIELD_OPS = set(range(0x52, 0x5E))


def methods_of(cls):
    return {(m[1], m[2], m[5], m[4]) for m in dx.class_methods(cls)}


def scan(cls):
    """[(metodo, shorty, clase_objetivo, nombre, site)] de invokes válidos."""
    out = []
    for (mi, nm, shorty, acc, co, kind) in dx.class_methods(cls):
        if not co:
            continue
        _, ins = dx.code_of(co)
        j = 0
        while j + 1 < len(ins):
            op = ins[j]
            if op in INVOKE:
                mid = struct.unpack_from("<H", ins, j + 2)[0]
                if mid < dx.N_METH:
                    try:
                        mcls, mnm, msh = dx.get_meth(mid)
                    except Exception:
                        j += 6
                        continue
                    out.append((nm, shorty, mcls, mnm, msh, co + j))
                j += 6
                continue
            j += 2
    return out


def scan_str(cls):
    out = set()
    for (mi, nm, shorty, acc, co, kind) in dx.class_methods(cls):
        if not co:
            continue
        _, ins = dx.code_of(co)
        j = 0
        while j + 1 < len(ins):
            if ins[j] == 0x1A:
                sid = struct.unpack_from("<H", ins, j + 2)[0]
                if sid < dx.N_STR:
                    try:
                        out.add(dx.get_str(sid))
                    except Exception:
                        pass
                j += 4
                continue
            j += 2
    return out


def scan_fields(cls):
    out = set()
    for (mi, nm, shorty, acc, co, kind) in dx.class_methods(cls):
        if not co:
            continue
        _, ins = dx.code_of(co)
        j = 0
        while j + 1 < len(ins):
            if ins[j] in FIELD_OPS:
                fid = struct.unpack_from("<H", ins, j + 2)[0]
                if fid < dx.N_FIELD:
                    try:
                        out.add(dx.get_field(fid))
                    except Exception:
                        pass
                j += 4
                continue
            j += 2
    return out


# --- 1. inventario de w ---
w = methods_of(W)
check("w <init> VLII direct", ("<init>", "VLII", "direct") in
      {t[:3] for t in w}, True)
for nm, sh in (("a", "ZL"), ("a", "ZLL")):
    check(f"w {nm} {sh} direct", (nm, sh, "direct") in {t[:3] for t in w}, True)
for nm, sh in (("a", "VI"), ("a", "VIII"), ("b", "VI"), ("b", "VIII"),
               ("c", "VI"), ("c", "VIII"), ("onDrawFrame", "VL"),
               ("onSurfaceChanged", "VLII"), ("onSurfaceCreated", "VLL")):
    check(f"w {nm} {sh} virtual", (nm, sh, "virtual") in {t[:3] for t in w}, True)

# --- 2. mapa de llamadas de w ---
ws = scan(W)


def site(meth, sh, tcls, tnm, tsh, addr, lst):
    hits = [x for x in lst
            if x[0] == meth and x[1] == sh and x[2] == tcls
            and x[3] == tnm and x[4] == tsh and x[5] == addr]
    return len(hits)


check("w <init> -> Natives.<init> @0x42c54",
      site("<init>", "VLII", NAT, "<init>", "VLII", 0x42C54, ws), 1)
check("w.a(ZL) -> w.a(ZLL) @0x42c74",
      site("a", "ZL", W, "a", "ZLL", 0x42C74, ws), 1)
check("w.a(VI) -> ndkKeyPress @0x42d2c",
      site("a", "VI", NAT, "ndkKeyPress", "VI", 0x42D2C, ws), 1)
check("w.a(VIII) -> ndkTouchPress @0x42d48",
      site("a", "VIII", NAT, "ndkTouchPress", "VIII", 0x42D48, ws), 1)
check("w.b(VI) -> ndkKeyRelease @0x42d64",
      site("b", "VI", NAT, "ndkKeyRelease", "VI", 0x42D64, ws), 1)
check("w.b(VIII) -> ndkTouchRelease @0x42d80",
      site("b", "VIII", NAT, "ndkTouchRelease", "VIII", 0x42D80, ws), 1)
check("w.c(VI) -> ndkKeyRepeat @0x42d9c",
      site("c", "VI", NAT, "ndkKeyRepeat", "VI", 0x42D9C, ws), 1)
check("w.c(VIII) -> ndkTouchDrag @0x42db8",
      site("c", "VIII", NAT, "ndkTouchDrag", "VIII", 0x42DB8, ws), 1)
check("w.onDrawFrame -> ndkOpenGLDraw @0x42de4",
      site("onDrawFrame", "VL", NAT, "ndkOpenGLDraw", "V", 0x42DE4, ws), 1)
check("w.onSurfaceChanged -> ndkSurfaceChanged @0x42e70",
      site("onSurfaceChanged", "VLII", NAT, "ndkSurfaceChanged", "VII",
           0x42E70, ws), 1)
check("w.onSurfaceCreated -> w.a(ZL) @0x42eaa",
      site("onSurfaceCreated", "VLL", W, "a", "ZL", 0x42EAA, ws), 1)
check("w.onSurfaceCreated -> ndkOpenGLInit(VLZ) @0x42eb2",
      site("onSurfaceCreated", "VLL", NAT, "ndkOpenGLInit", "VLZ",
           0x42EB2, ws), 1)
check("w sin otras llamadas a Natives",
      {x[3] for x in ws if x[2] == NAT},
      {"<init>", "ndkKeyPress", "ndkTouchPress", "ndkKeyRelease",
       "ndkTouchRelease", "ndkKeyRepeat", "ndkTouchDrag",
       "ndkOpenGLDraw", "ndkSurfaceChanged", "ndkOpenGLInit"})

# --- 3. strings y fields de w ---
wst = scan_str(W)
check("w string FBO", "GL_OES_framebuffer_object" in wst, True)
check("w string paquete", "com.oddyarts.AurumBladeEXNative" in wst, True)
wf = scan_fields(W)
check("w usa w.a (Natives)", (W, "a", NAT) in wf, True)
check("w usa w.b (Context)",
      (W, "b", "Landroid/content/Context;") in wf, True)
check("w usa w.c/d (J timers)", (W, "c", "J") in wf and (W, "d", "J") in wf,
      True)
check("w lee ApplicationInfo.sourceDir",
      ("Landroid/content/pm/ApplicationInfo;", "sourceDir",
       "Ljava/lang/String;") in wf, True)

# --- 4. clase y (multitouch) ---
ym = {t[:3] for t in methods_of(Y)}
check("y onTouch ZLL virtual", ("onTouch", "ZLL", "virtual") in ym, True)
ys = scan(Y)
for tcls, tnm, tsh, addr, nm in (
        (ACT, "h", "Z", 0x42FBA, "onTouch"),
        (W, "a", "VIII", 0x43010, "onTouch"),
        (W, "b", "VIII", 0x4304A, "onTouch"),
        (W, "c", "VIII", 0x43096, "onTouch"),
        (W, "a", "VIII", 0x430E0, "onTouch"),
        (W, "b", "VIII", 0x43128, "onTouch")):
    check(f"y.onTouch -> {tnm}{tsh} @0x{addr:x}",
          site("onTouch", "ZLL", tcls, tnm, tsh, addr, ys), 1)
ymv = {x[3] for x in ys if x[2] == "Landroid/view/MotionEvent;"}
check("y usa MotionEvent", ymv,
      {"getAction", "getActionIndex", "getPointerCount", "getPointerId",
       "getX", "getY"})
yf = scan_fields(Y)
check("y campo a = x", (Y, "a", X) in yf, True)
xf = scan_fields(X)
check("x.a = w", (X, "a", W) in xf, True)
check("x.b = Activity", (X, "b", ACT) in xf, True)
check("x.c = I", (X, "c", "I") in xf, True)

# --- 5. Activity: única entrada externa al ciclo ---
natives_meths = {i: dx.get_meth(i)[1] for i in range(dx.N_METH)
                 if dx.get_meth(i)[0] == NAT}
acts = {}
for (mi, nm, shorty, acc, co, kind) in dx.class_methods(ACT):
    if not co:
        continue
    _, ins = dx.code_of(co)
    for j in range(0, len(ins) - 3, 2):
        if ins[j] in (0x71, 0x78):
            mid = struct.unpack_from("<H", ins, j + 2)[0]
            if mid in natives_meths:
                acts[natives_meths[mid]] = acts.get(natives_meths[mid], 0) + 1
check("Activity pauseGame x1", acts.get("pauseGame"), 1)
check("Activity resumeGame x2", acts.get("resumeGame"), 2)

# --- resumen ---
print(f"u446: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
