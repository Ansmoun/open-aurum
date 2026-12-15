#!/usr/bin/env python3
"""Golden de getDropItem 0x4e7f8 (u291). Espejo desde el asm (contract
_combate §16.1 corregido u291). 13 escenarios con stubs escenificados
de putItemToInven/getWeaponItemType/checkEquipItem."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/dropget_golden_bin"

checks = 0


def build(scen):
    st = {
        "id": 0, "count": 0, "f10": 0, "f18": 0, "f20": 0,
        "particle": 0, "name": "",
        "my": 100, "blade": 200, "gem": 5,
        "maptype": 0, "cnt": 1,
        "put": [], "wt": [], "put_ret": None, "wt_ret": None,
        "color_hook": True,
        "disp": [], "ssi": 0, "save": 0, "free": [], "sil": [],
        "page0": [0] * (8 * 0x6A), "buf": "",
    }
    if scen == 1:
        st["id"] = -1
    elif scen == 2:
        st.update(id=-2, count=250, particle=7, maptype=1)
    elif scen == 3:
        st.update(id=-2, count=250, particle=7)
    elif scen == 4:
        st.update(id=0x311, particle=7)
    elif scen == 5:
        st.update(id=0x311, particle=7, gem=1000)
    elif scen == 6:
        st.update(id=20, f10=3, f18=0x19, f20=0x1234, particle=7,
                  name="Espada", put_ret=0, wt_ret=-1)
    elif scen == 7:
        st.update(id=20, f10=3, f18=0x19, f20=0x1234, particle=7,
                  name="Espada", cnt=2, put_ret=0, wt_ret=1)
        st["page0"][0x6A + 0x2A] = 0xEE
    elif scen in (8, 9, 10):
        st.update(id=20, f10=3, f20=0x1234, particle=7, name="Espada",
                  put_ret=3)
        st["f18"] = 0xDC if scen == 9 else 0x19
    elif scen == 11:
        st.update(id=20, f10=3, f18=0xDC, f20=0x1234, particle=7,
                  name="Espada", put_ret=4)
    elif scen == 12:
        st.update(id=20, f10=3, f18=0x19, f20=0x1234, particle=-1,
                  name="Espada", wt_ret=-1, color_hook=False)
    return st


def mirror(scen):
    st = build(scen)
    rec = {"id": st["id"], "particle": st["particle"]}
    if scen == 0:
        return "0|0|0|100|200|5||0||0||0,0,0,0|0||" + "00" * 0x6A + "|1"
    if st["id"] == -1:
        ret = 0
    elif st["id"] == -2:
        cant = st["count"] - 0x10000 if st["count"] >= 0x8000 \
            else st["count"]
        if st["maptype"] == 1:
            st["blade"] += cant
        else:
            st["my"] += cant
            st["buf"] = "%d:L" % cant
            st["disp"].append((st["buf"], 0xB3B3C4))
        ret = 1
    elif st["id"] == 0x311:
        if st["gem"] <= 0x3E7:
            st["ssi"] += 1
            st["gem"] += 1
            st["save"] += 1
        ret = 1
    else:
        sub = st["f10"] - 0x100 if st["f10"] >= 0x80 else st["f10"]
        st["put"].append((st["id"], 1, sub))
        ret_code = st["put_ret"]
        if ret_code in (3, 4):
            if scen != 8 and st["f18"] % 0xDC != 0:
                ret = 0
            else:
                st["disp"].append(("MSG_FULL" if ret_code == 3
                                   else "MSG_ERR", 0xFF0000))
                ret = 0
        else:
            color = sub if st["color_hook"] else 0
            if color == 0xBDB6CE:
                color = 0xB3B3C4
            st["disp"].append((st["name"], color))
            if st["wt_ret"] != -1:
                cnt = st["cnt"] - 0x100 if st["cnt"] >= 0x80 \
                    else st["cnt"]
                base = (cnt - 1) * 0x6A
                st["sil"].append((st["id"], sub, st["f20"]))
                for k, ch in enumerate(st["name"].encode()[:0x32]):
                    st["page0"][base + 0x2A + k] = ch
                st["page0"][base + 0x5B] = 0
            ret = 1
    if ret == 1:
        rec["id"] = -1
        if rec["particle"] >= 0:
            st["free"].append(rec["particle"])
            rec["particle"] = -1
    disp = ",".join("%s/%06x" % d for d in st["disp"])
    puts = ",".join("%d/%d/%d" % p for p in st["put"])
    sil = st["sil"][0] if st["sil"] else (0, 0, 0)
    frees = ",".join(str(x) for x in st["free"])
    page = "".join("%02x" % b for b in st["page0"][:0x6A])
    return "%d|%d|%d|%d|%d|%d|%s|%d|%s|%d|%s|%d,%d,%d,%d|%d|%s|%s|%d" % (
        ret, rec["id"], rec["particle"], st["my"], st["blade"],
        st["gem"], st["buf"], len(st["disp"]), disp, len(st["put"]),
        puts, len(st["sil"]), sil[0], sil[1], sil[2], len(st["free"]),
        frees, page, st["cnt"])


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "dropget_golden.c"),
                         os.path.join(ROOT, "tests", "dropget_stubs.c"),
                         os.path.join(SRC, "drop.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for scen in range(13):
        r = subprocess.run([BIN, str(scen)], capture_output=True,
                           text=True)
        assert r.returncode == 0, (scen, r.stderr)
        got = r.stdout.strip()
        want = mirror(scen)
        assert got == want, (scen, got, want)
        checks += 1
    print("OK %d escenarios" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
