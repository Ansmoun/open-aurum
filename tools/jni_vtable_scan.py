#!/usr/bin/env python3
"""Escaneo de la vtable JNI en libGameNDKLIB.so y cruce con el dex decompilado
(docs/jni-dex/com/oddyarts/**, salida jadx de extracted/classes.dex).

Metodo (todo evidencia directa del binario, sin inferencia):
  1. Desensa .text con capstone (Thumb) funcion a funcion (simbolos .dynsym).
  2. Referencias a cadenas: patron ldr rX,[pc,#imm] + add rX,pc (PC-rel con
     offset relativo: la cadena queda en (addr_add+4)+word_del_pool). Cada ref
     se atribuye a la funcion .dynsym que la contiene, con su sitio.
  3. Llamadas JNIEnv: ldr rX,[rY,#off] con off del layout JNINativeInterface
     ARM32 seguido de blx rX en <=6 insns (filtra cargas de structs ajenos).
  4. Pares GetMethodID (nombre, firma) por funcion: firma = cadena que casa
     ^\\(.*\\)\\S ; nombre = cadena no-firma mas proxima por sitio (inferior).
     Cada metodo se cruza contra el dex con grep (debe existir en
     docs/jni-dex/com/oddyarts/**).
  5. Los 14 metodos Java `native` de Natives.java se cruzan con los simbolos
     Java_* exportados del .so (receptor ELF con direccion y tamano).

Salida: evidencia cruda (por defecto docs/jni-dex/cruce_cadenas_so.txt).

Uso: python3 tools/jni_vtable_scan.py [--out docs/jni-dex/cruce_cadenas_so.txt]
"""
import argparse
import os
import re
import struct
import subprocess
import sys

from elfread import Elf

try:
    import capstone
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
except ImportError:
    sys.exit("falta capstone: pip install capstone")

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
DEX_DIR = "docs/jni-dex"

JNI_TABLE = {
    0x18: "FindClass",
    0x54: "NewGlobalRef",
    0x58: "DeleteGlobalRef",
    0x5C: "DeleteLocalRef",
    0x60: "IsSameObject",
    0x7C: "GetObjectClass",
    0x84: "GetMethodID",
    0x88: "CallObjectMethod",
    0x94: "CallBooleanMethod",
    0xA0: "CallByteMethod",
    0xAC: "CallCharMethod",
    0xB8: "CallShortMethod",
    0xC4: "CallIntMethod",
    0xD0: "CallLongMethod",
    0xDC: "CallFloatMethod",
    0xE8: "CallDoubleMethod",
    0xF4: "CallVoidMethod",
    0x178: "GetFieldID",
    0x17C: "GetObjectField",
    0x190: "GetIntField",
    0x1C4: "GetStaticMethodID",
    0x1C8: "CallStaticObjectMethod",
    0x1D4: "CallStaticBooleanMethod",
    0x204: "CallStaticIntMethod",
    0x234: "CallStaticVoidMethod",
    0x240: "GetStaticFieldID",
    0x258: "GetStaticIntField",
    0x28C: "NewString",
    0x290: "GetStringLength",
    0x298: "ReleaseStringChars",
    0x29C: "NewStringUTF",
    0x2A0: "GetStringUTFLength",
    0x2A4: "GetStringUTFChars",
    0x2A8: "ReleaseStringUTFChars",
    0x2AC: "GetArrayLength",
    0x2B0: "NewObjectArray",
    0x2B4: "GetObjectArrayElement",
    0x2B8: "SetObjectArrayElement",
    0x2BC: "NewBooleanArray",
    0x2C0: "NewByteArray",
    0x2E0: "GetByteArrayElements",
    0x300: "ReleaseByteArrayElements",
    0x324: "GetByteArrayRegion",
    0x344: "SetByteArrayRegion",
    0x35C: "RegisterNatives",
    0x36C: "GetJavaVM",
    0x390: "ExceptionCheck",
}

RE_LDR_LIT = re.compile(r"ldr\s+(\w+), \[pc, #(0x[0-9a-f]+|\d+)\]")
RE_ADD_PC = re.compile(r"add\s+(\w+), pc$")
RE_LDR_OFF = re.compile(r"ldr\s+(\w+), \[(\w+), #(0x[0-9a-f]+|\d+)\]")
RE_BLX_REG = re.compile(r"blx\s+(\w+)$")
RE_SIG = re.compile(r"^\([()A-Za-z0-9_$/\[;]*\)(\[*(:?V|B|C|S|I|J|F|Z|D|L[()A-Za-z0-9_$/\[;]*))$")
RE_JIDENT = re.compile(r"^[A-Za-z_$][A-Za-z0-9_$]*$")


def dynsym_funcs(data):
    e_shoff, = struct.unpack_from("<I", data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = [struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = secs[e_shstrndx]
    def sname(n):
        s = data[shstr[4] + n:]
        return s[:s.index(b"\0")].decode()
    named = {sname(s[0]): s for s in secs}
    out = []
    sym = named[".dynsym"]
    strtab = named[".dynstr"]
    for i in range(sym[5] // 16):
        off = sym[4] + i * 16
        st_name, st_value, st_size, st_info = struct.unpack_from("<IIIB", data, off)
        if st_info & 0xF != 2 or not st_value:
            continue
        raw = data[strtab[4] + st_name:]
        nm = raw[:raw.index(b"\0")].decode()
        out.append((st_value & ~1, st_size, nm))
    return sorted(out), secs, sname


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="docs/jni-dex/cruce_cadenas_so.txt")
    args = ap.parse_args()

    e = Elf(SO)
    data = e.data
    funcs, secs, sname = dynsym_funcs(data)
    rodata = [s for s in secs if sname(s[0]) == ".rodata"][0]
    ro_lo, ro_hi = rodata[4], rodata[4] + rodata[5]

    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)

    def read_str(vaddr, maxlen=256):
        if not (ro_lo <= vaddr < ro_hi):
            return None
        try:
            o = e.off(vaddr)
        except ValueError:
            return None
        end = data.find(b"\0", o, o + maxlen)
        if end < 0:
            return None
        raw = data[o:end]
        if len(raw) < 2 or not all(32 <= c < 127 for c in raw):
            return None
        return raw.decode()

    lines = []
    emit = lines.append
    emit("EVIDENCIA CRUDA — cruce vtable JNI: libGameNDKLIB.so <-> classes.dex (jadx)")
    emit("herramienta: tools/jni_vtable_scan.py (capstone %s, Thumb, simbolos .dynsym)" %
         ".".join(map(str, capstone.cs_version())))
    emit("patron cadena: ldr rX,[pc,#imm] + add rX,pc -> cadena en (addr_add+4)+word_pool")
    emit("")

    # ---- 1. escaneo por funcion ----
    refs_by_func = {}
    jni_by_func = {}
    all_insns = {}
    for (fva, fsz, nm) in funcs:
        end = fva + (fsz if fsz else 0x400)
        try:
            code = e.read(fva, end - fva)
        except ValueError:
            continue
        pend = {}
        rconsts = {}
        insns = []
        cur = fva
        while cur < end:
            got = False
            for insn in md.disasm(code[cur - fva:], cur):
                insns.append(insn)
                cur = insn.address + insn.size
                got = True
            if not got:
                cur += 2
        all_insns[fva] = insns
        for insn in insns:
            txt = insn.mnemonic + " " + insn.op_str
            m1 = RE_LDR_LIT.match(txt)
            if m1:
                imm = int(m1.group(2), 0)
                lit = ((insn.address + 4) & ~3) + imm
                try:
                    pend[m1.group(1)] = (e.word(lit), insn.address)
                except ValueError:
                    pass
                continue
            m2 = RE_ADD_PC.match(txt)
            if m2 and m2.group(1) in pend:
                w, site = pend[m2.group(1)]
                addr = insn.address + 4 + w
                s = read_str(addr)
                if s:
                    refs_by_func.setdefault((fva, fsz, nm), []).append((site, addr, s))
                continue
            m3 = RE_LDR_OFF.match(txt)
            if m3:
                off = int(m3.group(3), 0)
                if off in JNI_TABLE:
                    jni_by_func.setdefault((fva, fsz, nm), []).append(
                        (insn.address, off, JNI_TABLE[off], m3.group(1)))
                continue
            m4 = re.match(r"movs?\s+(\w+), #(0x[0-9a-f]+|\d+)$", txt)
            if m4:
                rconsts[m4.group(1)] = int(m4.group(2), 0)
                continue
            m5 = re.match(r"lsls?\s+(\w+), \1, #(\d+)$", txt)
            if m5 and m5.group(1) in rconsts:
                rconsts[m5.group(1)] <<= int(m5.group(2))
                continue
            m6 = re.match(r"ldr\s+(\w+), \[(\w+), (\w+)\]$", txt)
            if m6 and m6.group(3) in rconsts:
                off = rconsts[m6.group(3)]
                if off in JNI_TABLE:
                    jni_by_func.setdefault((fva, fsz, nm), []).append(
                        (insn.address, off, JNI_TABLE[off], m6.group(1)))
                continue

    # filtra offsets JNIEnv sin blx rX posterior (cargas de structs ajenos)
    for key, uses in jni_by_func.items():
        (fva, fsz, nm) = key
        func_insns = all_insns.get(fva, [])
        site_idx = {ins.address: k for k, ins in enumerate(func_insns)}
        keep = []
        for (site, off, name, reg) in jni_by_func[key]:
            i = site_idx.get(site)
            if i is None:
                continue
            for j in range(i + 1, min(i + 7, len(func_insns))):
                mb = RE_BLX_REG.match(func_insns[j].mnemonic + " " + func_insns[j].op_str)
                if mb and mb.group(1) == reg:
                    keep.append((site, off, name))
                    break
        jni_by_func[key] = keep

    emit("== 1. llamadas JNIEnv usadas por funcion (ldr [env,#off] + blx) ==")
    for (fva, fsz, nm) in funcs:
        key = (fva, fsz, nm)
        if key not in jni_by_func or not jni_by_func[key]:
            continue
        offs = {}
        for site, off, name in jni_by_func[key]:
            offs.setdefault(off, []).append(hex(site))
        emit("%s %s:" % (hex(fva | 1), nm))
        for off in sorted(offs):
            emit("    %s %s (sitios: %s)" % (hex(off), JNI_TABLE[off], ", ".join(offs[off])))
    emit("")

    emit("== 2. cadenas .rodata referenciadas pc-rel, por funcion ==")
    for (fva, fsz, nm) in funcs:
        key = (fva, fsz, nm)
        if key not in refs_by_func:
            continue
        emit("%s %s:" % (hex(fva | 1), nm))
        for site, addr, s in sorted(set(refs_by_func[key])):
            emit("    @%s 0x%x %r" % (hex(site), addr, s))
    emit("")

    # ---- 3. pares (metodo, firma) + cruce dex ----
    emit("== 3. pares (metodo, firma) por funcion + cruce dex ==")
    n_pairs = 0
    n_ok = 0
    for (fva, fsz, nm) in funcs:
        key = (fva, fsz, nm)
        rs = sorted(set(refs_by_func.get(key, [])))
        used = set()
        for site, addr, s in rs:
            if not RE_SIG.match(s):
                continue
            best = None
            for site2, addr2, s2 in rs:
                if s2 == s or RE_SIG.match(s2) or s2 in used or not RE_JIDENT.match(s2):
                    continue
                if site2 < site and (best is None or site2 > best[0]):
                    best = (site2, s2)
            if not best or not RE_JIDENT.match(best[1]):
                continue
            used.add(best[1])
            meth, sig = best[1], s
            n_pairs += 1
            r = subprocess.run(
                ["grep", "-rn", "--include=*.java", "-F", " " + meth, DEX_DIR],
                capture_output=True, text=True)
            hits = [l for l in r.stdout.splitlines()
                    if re.search(r"\b%s\s*\(" % re.escape(meth), l)]
            ok = bool(hits)
            n_ok += ok
            emit("%s %s  [%s %s]  dex:%s" % (hex(fva | 1), nm, meth, sig, "OK" if ok else "SIN-MATCH"))
            for h in hits[:3]:
                emit("      " + h)
    emit("")
    emit("RESUMEN pares: %d/%d con receptor en el dex" % (n_ok, n_pairs))
    emit("")

    # ---- 4. metodos Java native <-> simbolos Java_* del .so ----
    emit("== 4. metodos Java `native` (dex) <-> simbolos Java_* exportados (.so) ==")
    java_syms = [(fva, fsz, nm) for (fva, fsz, nm) in funcs if nm.startswith("Java_")]
    nat = []
    for root, _, files in os.walk(DEX_DIR):
        for fn in files:
            if not fn.endswith(".java"):
                continue
            p = os.path.join(root, fn)
            for i, l in enumerate(open(p, encoding="utf-8", errors="replace"), 1):
                m = re.search(r"\bnative\s+[\w.\[\]<>, ]+\s+(\w+)\s*\(", l)
                if m:
                    nat.append((m.group(1), p, i))
    n_ok4 = 0
    for (meth, p, lineno) in nat:
        cand = [f for f in java_syms if f[2].endswith("_" + meth)]
        ok = len(cand) == 1
        n_ok4 += ok
        det = ""
        for (fva, fsz, jnm) in cand:
            det = "%s (%d B)" % (hex(fva | 1), fsz)
        rel = os.path.relpath(p, DEX_DIR)
        emit("%-22s %s:%-4d  ELF:%s  %s" % (meth, rel, lineno, det, "OK" if ok else "REVISAR"))
    emit("")
    emit("RESUMEN native: %d/%d metodos Java `native` con simbolo Java_* unico en .so" % (n_ok4, len(nat)))

    out = args.out
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    with open(out, "w") as f:
        f.write("\n".join(lines) + "\n")
    print("evidencia escrita en", out)
    print("RESUMEN pares: %d/%d | RESUMEN native: %d/%d" % (n_ok, n_pairs, n_ok4, len(nat)))


if __name__ == "__main__":
    main()
