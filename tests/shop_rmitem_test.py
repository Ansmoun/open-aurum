#!/usr/bin/env python3
"""Golden de removeShopItem @ELF 0x62840..0x62917 (Ghidra 0x72840,
u105).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_remove_shop_item). Cada caso compara ret= (r0: iteraciones del
loop), off= (r1: idx*0x6a), cnt3=/cnt4= (bounds g_11d9ef/g_11ccad
finales) e ids3=/ids4= (u16 id de cada record tras el
memmove/strh -1) contra el binario (CLI 'shop rmitem').

Fuente: desensamblado capstone (port/src/shop.c u105).
- GOT base r4 = 0x79eb4 (W 0x17668 @0x62918 + pc 0x6284c); pool
  0x62918..0x6292c.
- kind = (s8)*(u8*)*(GOT 0x79554) -> 0x11c918 @0x6284a-c (selector
  tab2): ==3 -> records = *(int*)*(GOT 0x79754) -> 0x11d9f0, count =
  *(u8*)*(GOT 0x79750) -> 0x11d9ef; ==4 -> *(GOT 0x7975c) -> 0x11ccae,
  *(GOT 0x79758) -> 0x11ccad; otro -> pop sin tocar @0x62916 (ret 0 en
  el port; el caller handleShopPopup @0x37c7c ignora el retorno).
- Loop (records stride 0x6a): for (i = 0; (s8)(u8)(idx+i) < (s8)count;
  i++): dst = records + idx*0x6a + i*0x6a; si (idx+i) < (s8)count-1:
  memcpy(dst, dst+0x6a, 0x6a) blx 0x1ad04 @0x62882/@0x628de; si no:
  *(u16*)dst = 0xffff (strh @0x62872/@0x628ce). Tail: count =
  (u8)(count-1) @0x62912-4.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xFF


def mirror_rmitem(kind, idx, cnt3, cnt4, ids3, ids4):
    if s8(u8(kind)) == 3:
        cnt, ids_in = cnt3, list(ids3)
    elif s8(u8(kind)) == 4:
        cnt, ids_in = cnt4, list(ids4)
    else:
        return {"ret": 0, "off": (idx * 0x6A) & 0xFFFFFFFF,
                "cnt3": cnt3, "cnt4": cnt4,
                "ids3": list(ids3), "ids4": list(ids4)}
                                            # array real de records:
                                            # memset 0 en el CLI; ids no
                                            # suministrados = record con
                                            # id 0 implicito
    n_in = len(ids_in)
    recs = ids_in + [0] * (max(n_in, cnt) - n_in)
    i = 0
    while s8(u8(idx + i)) < s8(u8(cnt)):
        dst = idx + i
        if dst < s8(u8(cnt)) - 1:
            recs[dst] = recs[dst + 1]
        else:
            recs[dst] = 0xFFFF
        i += 1
    cnt = u8(cnt - 1)
    ids_out = recs[:n_in]                   # el CLI imprime solo los ids
                                            # suministrados
    out = {"ret": i, "off": (idx * 0x6A) & 0xFFFFFFFF}
    if s8(u8(kind)) == 3:
        out["cnt3"], out["cnt4"] = cnt, cnt4
        out["ids3"], out["ids4"] = ids_out, list(ids4)
    else:
        out["cnt3"], out["cnt4"] = cnt3, cnt
        out["ids3"], out["ids4"] = list(ids3), ids_out
    return out


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "rmitem"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            if k in ("ret", "off", "cnt3", "cnt4"):
                got[k] = int(v)
            elif k in ("ids3", "ids4"):
                got[k] = [int(x) for x in v.split(",")] if v else []
    return got


CASES = []


def case(name, **kw):
    kw.setdefault("kind", 3)
    kw.setdefault("idx", 0)
    kw.setdefault("cnt3", 0)
    kw.setdefault("cnt4", 0)
    kw.setdefault("ids3", [])
    kw.setdefault("ids4", [])
    CASES.append((name, kw))


def main():
    case("k3_mid", kind=3, idx=1, cnt3=4, ids3=[10, 20, 30, 40])
    case("k3_first", kind=3, idx=0, cnt3=3, ids3=[7, 8, 9])
    case("k3_last", kind=3, idx=2, cnt3=3, ids3=[7, 8, 9])
    case("k3_single", kind=3, idx=0, cnt3=1, ids3=[5])
    case("k4_mid", kind=4, idx=1, cnt4=4, ids4=[1, 2, 3, 4])
    case("k4_first", kind=4, idx=0, cnt4=3, ids4=[7, 8, 9])
    case("k4_last", kind=4, idx=2, cnt4=5,
         ids4=[11, 12, 13, 14, 15])
    case("k_other", kind=9, idx=2, cnt3=5, ids3=[1, 2, 3, 4, 5])
    case("k_zero", kind=0, idx=1, cnt3=4, ids3=[10, 20, 30, 40])
    case("k_neg", kind=0x100 + 3, idx=1, cnt3=4,
         ids3=[10, 20, 30, 40])
                                            # (s8)0x103 == 3
    case("k4_neg", kind=0x100 + 4, idx=0, cnt4=2, ids4=[3, 4])
    case("k3_empty", kind=3, idx=0, cnt3=0, ids3=[])
    case("k3_idx_eq_cnt", kind=3, idx=3, cnt3=3, ids3=[1, 2, 3])
    case("k3_idx_wrap", kind=3, idx=0x80, cnt3=0x82,
         ids3=[1, 2])
                                            # (s8)(0x80+i) wrap negativo
    case("k3_big", kind=3, idx=4, cnt3=9,
         ids3=[1, 2, 3, 4, 5, 6, 7, 8, 9])
    case("k3_ids_short", kind=3, idx=0, cnt3=3, ids3=[42])
                                            # records con id 0 implicito
    case("k3_off", kind=3, idx=5, cnt3=8,
         ids3=[9, 8, 7, 6, 5, 4, 3, 2])

    fails = 0
    for name, kw in CASES:
        exp = mirror_rmitem(**kw)
        args = ["kind=%d" % kw["kind"], "idx=%d" % kw["idx"],
                "cnt3=%d" % kw["cnt3"], "cnt4=%d" % kw["cnt4"]]
        if kw["ids3"]:
            args.append("ids3=" + ",".join(str(v) for v in kw["ids3"]))
        if kw["ids4"]:
            args.append("ids4=" + ",".join(str(v) for v in kw["ids4"]))
        got = run_c(args)
        bad = [k for k in ("ret", "off", "cnt3", "cnt4", "ids3",
                           "ids4") if got.get(k) != exp[k]]
        if bad:
            fails += 1
            print("FALLA %s: %s" % (name, ",".join(bad)))
            for k in bad:
                print("  exp %s=%r got %s=%r" % (k, exp[k], k,
                                                 got.get(k)))
        else:
            print("ok %s" % name)
    if fails:
        print("FALLAN %d/%d" % (fails, len(CASES)))
        return 1
    print("RMITEM: %d/%d casos verdes" % (len(CASES) - fails,
                                          len(CASES)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
