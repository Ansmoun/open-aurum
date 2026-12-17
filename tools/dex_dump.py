#!/usr/bin/env python3
"""Volcado deterministico de extracted/classes.dex como insumo de
contract_jni (u-BM5.74, DELTA). jadx no esta disponible en el sandbox
(no hay JVM ni paquete pip); equivalente: androguard (parser DEX +
bytecode). Solo lectura/documentacion: NADA de aqui se porta.

Salidas (docs/dex_dump/):
  README.md            resumen + contrato JNI (14 nativos) + call sites
  classes.txt          373 clases: nombre, super, access, interfaces
  methods.txt          2895 metodos: clase, nombre, descriptor, access
  fields.txt           3676 campos
  native_methods.txt   nativos + quien los llama (xref)
  smali/<clase>.txt    bytecode por clase (57 clases propias de la app)

Regenerar: python3 tools/dex_dump.py (requiere pip install androguard).
"""
import hashlib
import logging
import os

from androguard.core.dex import DEX
from androguard.core.analysis.analysis import Analysis

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEX_PATH = os.path.join(ROOT, "extracted", "classes.dex")
OUT = os.path.join(ROOT, "docs", "dex_dump")
OWN_PREFIX = "Lcom/oddyarts/AurumBladeEXNative/"

NATIVE = 0x100


def flags_str(f):
    out = []
    for bit, name in ((0x1, "public"), (0x2, "private"), (0x4, "protected"),
                      (0x8, "static"), (0x10, "final"), (0x20, "synchronized"),
                      (0x400, "abstract"), (0x800, "native"),
                      (0x1000, "constructor")):
        if f & bit:
            out.append(name)
    return " ".join(out)


def main():
    logging.disable(logging.CRITICAL)
    data = open(DEX_PATH, "rb").read()
    sha = hashlib.sha256(data).hexdigest()
    d = DEX(data)
    an = Analysis()
    an.add(d)
    an.create_xref()

    os.makedirs(OUT, exist_ok=True)
    os.makedirs(os.path.join(OUT, "smali"), exist_ok=True)
    classes = sorted(d.get_classes(), key=lambda c: c.get_name())

    with open(os.path.join(OUT, "classes.txt"), "w") as f:
        for c in classes:
            it = " ".join(i for i in c.get_interfaces())
            f.write("%s | super %s | %s | ifaces %s\n"
                    % (c.get_name(), c.get_superclassname(),
                       flags_str(c.get_access_flags()), it))

    nm = 0
    nf = 0
    with open(os.path.join(OUT, "methods.txt"), "w") as f, \
         open(os.path.join(OUT, "fields.txt"), "w") as ff:
        for c in classes:
            for m in c.get_methods():
                f.write("%s %s%s | %s\n" % (c.get_name(), m.get_name(),
                                            m.get_descriptor(),
                                            flags_str(m.get_access_flags())))
                nm += 1
            for fd in c.get_fields():
                ff.write("%s %s %s | %s\n" % (c.get_name(), fd.get_name(),
                                              fd.get_descriptor(),
                                              flags_str(fd.get_access_flags())))
                nf += 1

    nativos = []
    for c in classes:
        for m in c.get_methods():
            if m.get_access_flags() & NATIVE:
                nativos.append((c.get_name(), m.get_name(),
                                m.get_descriptor()))
    with open(os.path.join(OUT, "native_methods.txt"), "w") as f:
        f.write("# Contrato JNI del binario (libGameNDKLIB.so): metodos\n"
                "# declarados native en el DEX. %d metodos.\n"
                % len(nativos))
        for cn, mn, desc in nativos:
            f.write("NATIVE %s %s%s\n" % (cn, mn, desc))
        f.write("\n# Call sites Java (instrucciones invoke* que referencian\n"
                "# Lcom/oddyarts/AurumBladeEXNative/Natives;):\n")
        for c in classes:
            for m in c.get_methods():
                if m.get_access_flags() & NATIVE:
                    continue
                if m.get_code() is None:
                    continue
                for i in m.get_instructions():
                    if i.get_name().startswith("invoke") \
                            and "Natives;" in i.get_output():
                        f.write("CALL %s %s%s :: %s %s\n"
                                % (c.get_name(), m.get_name(),
                                   m.get_descriptor(), i.get_name(),
                                   i.get_output().strip()))

    n_smali = 0
    for c in classes:
        name = c.get_name()
        if not name.startswith(OWN_PREFIX):
            continue
        short = name[len(OWN_PREFIX):-1].replace("$", "_").replace("/", "_")
        with open(os.path.join(OUT, "smali", short + ".txt"), "w") as f:
            f.write("class %s super %s %s\n"
                    % (name, c.get_superclassname(),
                       flags_str(c.get_access_flags())))
            for fd in c.get_fields():
                f.write("field %s %s %s\n" % (fd.get_name(),
                                              fd.get_descriptor(),
                                              flags_str(fd.get_access_flags())))
            for m in c.get_methods():
                f.write("method %s%s %s\n" % (m.get_name(),
                                              m.get_descriptor(),
                                              flags_str(m.get_access_flags())))
                if m.get_code() is None:
                    f.write("  (sin cuerpo)\n")
                    continue
                for i in m.get_instructions():
                    f.write("  %s %s\n" % (i.get_name(),
                                           str(i.get_output()).strip()))
        n_smali += 1

    with open(os.path.join(OUT, "README.md"), "w") as f:
        f.write("""# Volcado DEX (classes.dex) — insumo contract_jni

Generado por `tools/dex_dump.py` (androguard %s; jadx NO disponible en el
sandbox: sin JVM ni paquete pip; el bytecode es fiel, el DAD de
androguard descarta cuerpos Java). SOLO LECTURA/DOCUMENTACION: nada de
este volcado se porta al C.

- DEX: `extracted/classes.dex`, sha256 `%s`, %d bytes
- %d clases, %d metodos, %d campos
- Clases propias de la app (%s...): %d -> smali en `smali/`
- Contrato JNI: %d metodos native en `native_methods.txt`
  (todos en `Lcom/oddyarts/AurumBladeEXNative/Natives;`)

Regenerar: `pip install androguard && python3 tools/dex_dump.py`.
""" % ("4.1.4", sha, len(data), len(classes), nm, nf, OWN_PREFIX[:-1],
            n_smali, len(nativos)))

    print("dex_dump: %d clases, %d metodos, %d campos, %d nativos, "
          "%d smali" % (len(classes), nm, nf, len(nativos), n_smali))


if __name__ == "__main__":
    main()
