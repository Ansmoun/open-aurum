#!/usr/bin/env python3
"""gen_matriz_asm.py - genera docs/ASM-VERIFICACION.md (Fase 0, metodologia del admin 2026-12-12).

Fuente: ia-read/SUBSISTEMAS.md (inventario 1492 funciones, tabla por
subsistema: ELF | Ghidra | Funcion | Estado | Referencia en port).

Para cada funcion PORTADA construye la fila de la matriz
funcion -> ASM (ELF/Ghidra) -> C (archivo/simbolo citado) -> estado:
  - `1:1+golden`: hay golden que cita la direccion (ELF o Ghidra) o el
    simbolo C en tests/*.py.
  - `1:1`: portada y citada, sin golden directo detectado (auditoria
    pendiente; la evidencia asm 1:1 de la unidad vive en el cuerpo del
    commit y en docs/contract_*.md).

Las OMITIDA (red) se listan cerradas con su justificacion (decision
Ansmoun 2026-12-01). FALTANTE y no aplica se resumen por subsistema
(detalle completo: SUBSISTEMAS.md).

Uso: python3 tools/gen_matriz_asm.py  (desde la raiz del repo)
Sin secretos; solo lee el repo y escribe el doc de salida.
"""
import re
import pathlib
import collections

RAIZ = pathlib.Path(__file__).resolve().parent.parent
FUENTE_CANDIDATAS = (
    RAIZ / "ia-read" / "SUBSISTEMAS.md",
    RAIZ.parent / "github__Ansmoun__Central-" / "ordenes" / "open-aurum" / "legado" / "ia-read" / "SUBSISTEMAS.md",
)
FUENTE = next((p for p in FUENTE_CANDIDATAS if p.exists()), FUENTE_CANDIDATAS[0])
INDEX_TXT = RAIZ / "extracted" / "pdc" / "INDEX.txt"
SALIDA = RAIZ / "docs" / "ASM-VERIFICACION.md"
DIR_TESTS = RAIZ / "tests"
DIR_PORT = RAIZ / "port" / "src"


def cargar_port():
    textos = {}
    for patron in ("*.c", "*.h"):
        for f in sorted(DIR_PORT.glob(patron)):
            textos[f.name] = f.read_text(encoding="utf-8", errors="replace")
    return textos


def cita_resuelta(nombre, elf, ghidra, simbolos, archivos, port_src):
    """True si la cita en port existe: simbolo C definido o direccion
    (ELF/Ghidra) citada, en alguno de los archivos referenciados (o en
    cualquiera si la referencia no lista archivos)."""
    candidatos = archivos or list(port_src)
    agujas = {elf.lower(), ghidra.lower()}
    agujas.update(s.lower() for s in simbolos)
    agujas.add(nombre.lower())
    for a in candidatos:
        texto = port_src.get(a)
        if not texto:
            continue
        tl = texto.lower()
        if any(x in tl for x in agujas):
            return True
    return False

# Alias op->ASM: los drivers CLI de port/src/main.c invocan funciones
# renombradas via ops; los goldens las ejercitan por op, no por nombre.
# ("dir" = la op ejercita la funcion directamente; "ind" = via llamador,
# evidencia de la cita bl en port/src). Fuentes: ops skobj (main.c
# "cnt/pst/cu") y skmove/skeff ("boom"/"met" <-> updateBoomerangPos
# @0x66eb4 / updateMeteorPos @0x67170; makeSkillEffect boom llama
# setBoomerangInitPos @0x56c94 y createSkillObject @0x7b8b8).
ALIAS_OPS = {
    "initSkillObject": [("so_init", "dir")],
    "getSkillObject": [("so_get", "dir")],
    "releaseAllSkillObjects": [("so_rel", "dir")],
    "getCurrentSkillCount": [("so_cnt", "dir")],
    "getPstSkillObject": [("so_pst", "dir")],
    "checkCanUseSkillMap": [("so_cu", "dir")],
    "updateBoomerangPos": [("skm_case(\"boom\"", "dir"), ("skeff_case(\"boom\"", "dir")],
    "updateMeteorPos": [("skm_case(\"met", "dir"), ("skeff_case(\"met", "dir")],
    "setBoomerangInitPos": [("skeff_case(\"boom\"", "ind")],
    "createSkillObject": [("skeff_case(\"boom\"", "ind")],
}

FILA_RE = re.compile(
    r"^\|\s*(0x[0-9a-fA-F]+)\s*\|\s*(0x[0-9a-fA-F]+)\s*\|\s*`?([A-Za-z_][A-Za-z0-9_]*)`?\s*\|"
    r"\s*([^|]+?)\s*\|\s*([^|]+?)\s*\|\s*$"
)
SEC_RE = re.compile(r"^###\s+(.+?)\s+[-\u2014]\s+(\d+)\s+funciones\s*\((.*)\)\s*$")

LIMITE_OMITIDAS_LISTADO = 200


def cargar_index():
    """addr (Ghidra, int) -> nombre; y nombre -> set(addrs), desde INDEX.txt."""
    por_addr = {}
    por_nombre = {}
    for linea in INDEX_TXT.read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"^([0-9a-fA-F]{8})\s+(\S+)\s+(\d+)\s*$", linea)
        if not m:
            continue
        addr = int(m.group(1), 16)
        nombre = m.group(2)
        por_addr[addr] = nombre
        por_nombre.setdefault(nombre, set()).add(addr)
    return por_addr, por_nombre


def validar_index(filas, por_addr, por_nombre):
    """Lista de discrepancias (fila, tipo, detalle) contra INDEX.txt."""
    disc = []
    for f in filas:
        addr = int(f["ghidra"], 16)
        real = por_addr.get(addr)
        if real is None:
            disc.append((f, "ADDR-NO-EN-INDEX", ""))
        elif real != f["nombre"]:
            disc.append((f, "ADDR-OTRO-NOMBRE", real))
        elif addr not in por_nombre.get(f["nombre"], set()):
            disc.append((f, "NOMBRE-EN-OTRA-DIR", ""))
    return disc


def cargar_tests():
    textos = {}
    for patron in ("*.py", "*.c"):
        for t in sorted(DIR_TESTS.glob(patron)):
            textos[t.name] = t.read_text(encoding="utf-8", errors="replace")
    return textos


def golden_de(nombre, elf, ghidra, simbolos, textos):
    """(directos, indirectos): tests que citan la funcion (nombre asm,
    direcciones o simbolo C), mas alias por op de driver (ALIAS_OPS)."""
    hits = []
    agujas = {nombre.lower(), elf.lower(), ghidra.lower()}
    for s in simbolos:
        agujas.add(s.lower())
    for tname, texto in textos.items():
        tl = texto.lower()
        for a in agujas:
            if a in tl:
                hits.append(tname)
                break
    ind = []
    for token, modo in ALIAS_OPS.get(nombre, []):
        if any(token.lower() in texto.lower() for texto in textos.values()):
            (hits if modo == "dir" else ind).append(token)
    return sorted(set(hits)), sorted(set(ind))


def parsear():
    subs = []
    sub_actual = None
    for linea in FUENTE.read_text(encoding="utf-8").splitlines():
        m = SEC_RE.match(linea)
        if m:
            sub_actual = {
                "nombre": m.group(1),
                "total": int(m.group(2)),
                "resumen": m.group(3),
                "filas": [],
            }
            subs.append(sub_actual)
            continue
        if sub_actual is None:
            continue
        m = FILA_RE.match(linea)
        if m:
            sub_actual["filas"].append(
                {
                    "elf": m.group(1),
                    "ghidra": m.group(2),
                    "nombre": m.group(3),
                    "estado": m.group(4).strip(),
                    "ref": m.group(5).strip(),
                }
            )
    return subs


def simbolos_de(ref):
    """Simbolos C entre parentesis en la columna Referencia."""
    return [s.strip() for s in re.findall(r"\(([A-Za-z_][A-Za-z0-9_]*)\)", ref)]


def archivos_de(ref):
    return [a.strip() for a in ref.split(",") if a.strip()]


def main():
    subs = parsear()
    textos = cargar_tests()
    port_src = cargar_port()
    idx_addr, idx_nombre = cargar_index()

    todas = [f for s in subs for f in s["filas"]]
    disc_index = validar_index(todas, idx_addr, idx_nombre)
    subs_con_disc = {(f["ghidra"], f["nombre"]) for f, _, _ in disc_index}
    total_port = total_golden = 0
    omitidas = []
    no_resueltas = []
    lineas = []
    resumen = []

    for sub in subs:
        portadas = [f for f in sub["filas"] if f["estado"].startswith("PORTADA")]
        faltantes = [f for f in sub["filas"] if f["estado"].startswith("FALTANTE")]
        omis = [f for f in sub["filas"] if f["estado"].startswith("OMITIDA")]
        con_g = 0
        filas_md = []
        for f in portadas:
            simb = simbolos_de(f["ref"])
            goldens, goldens_ind = golden_de(
                f["nombre"], f["elf"], f["ghidra"], simb, textos
            )
            resuelta = cita_resuelta(
                f["nombre"], f["elf"], f["ghidra"], simb, archivos_de(f["ref"]), port_src
            )
            if goldens:
                con_g += 1
                estado = "1:1+golden"
            elif goldens_ind:
                con_g += 1
                estado = "1:1+golden-ind"
            elif resuelta:
                estado = "1:1"
            else:
                estado = "REVISAR-CITA"
                no_resueltas.append((sub["nombre"], f))
            total_port += 1
            total_golden += 1 if goldens or goldens_ind else 0
            gtxt = ", ".join(goldens + [x + "*" for x in goldens_ind]) if goldens or goldens_ind else "-"
            filas_md.append(
                f"| {f['elf']} | {f['ghidra']} | `{f['nombre']}` | {f['ref']} | {estado} | {gtxt} |"
            )
        omitidas.extend((sub["nombre"], f) for f in omis)
        resumen.append(
            f"| {sub['nombre']} | {len(portadas)} | {con_g} | {len(portadas) - con_g} | "
            f"{len(faltantes)} | {len(omis)} |"
        )
        if portadas:
            lineas.append(f"\n### {sub['nombre']}\n")
            lineas.append(
                "| ELF | Ghidra | Función | C (referencia en port) | Verificación | Golden(es) |"
            )
            lineas.append("|---|---|---|---|---|---|")
            lineas.extend(filas_md)

    out = []
    out.append("# Matriz de verificación ASM por función — Fase 0\n")
    out.append(
        "Metodología del admin (2026-12-12): comprobar que cada lógica portada\n"
        "corresponde a su contraparte en ASM. Este doc cruza el inventario\n"
        "(`ia-read/SUBSISTEMAS.md`, 1492 funciones) con el port (`port/src/`)\n"
        "y los goldens (`tests/`). Generado por `tools/gen_matriz_asm.py`\n"
        "(no editar a mano: regenerar).\n"
    )
    out.append(
        "\nLeyenda de verificación:\n"
        "- `1:1+golden`: dirección (ELF/Ghidra) o símbolo C citado en tests/\n"
        "  (goldens .py y drivers .c). \n"
        "  (golden espejo). La evidencia asm 1:1 de la unidad vive en el cuerpo\n"
        "  del commit de la unidad y en docs/contract_*.md.\n"
        "- `1:1`: portada y citada en port/src; sin golden directo detectado\n"
        "  (auditoría pendiente, anotada como tal; no es deuda del port).\n"
        "- `FALTANTE` / `OMITIDA (red)` / `no aplica`: sin contraparte portada;\n"
        "  detalle fila a fila en SUBSISTEMAS.md. Lista cerrada de omitidas al final.\n"
    )
    out.append("\n## Resumen por subsistema\n")
    out.append("| Subsistema | Portadas | Con golden | Sin golden | Faltantes | Omitidas (red) |")
    out.append("|---|---:|---:|---:|---:|---:|")
    out.extend(resumen)
    out.append(f"| **TOTAL** | **{total_port}** | **{total_golden}** | **{total_port - total_golden}** | | **{len(omitidas)}** |")
    out.append("\n## Detalle (funciones PORTADA, matriz completa)\n")
    out.extend(lineas)

    if disc_index:
        out.append("\n## Validación contra extracted/pdc/INDEX.txt\n")
        out.append(
            "Cruce del par nombre<->dirección de TODAS las filas del inventario\n"
            "contra el índice de descompilación (fuente de verdad). Tipos:\n"
            "ADDR-OTRO-NOMBRE = la dirección corresponde a otra función;\n"
            "ADDR-NO-EN-INDEX = dirección inexistente en el índice.\n"
        )
        out.append("\n| Subsistema | ELF | Ghidra | Función (inventario) | Tipo | INDEX.txt dice |")
        out.append("|---|---|---|---|---|---|")
        for (f, tipo, real) in disc_index:
            snombre = next(s["nombre"] for s in subs if f in s["filas"])
            out.append(
                f"| {snombre} | {f['elf']} | {f['ghidra']} | `{f['nombre']}` | {tipo} | {real or '-'} |"
            )
    else:
        out.append("\n## Validación contra extracted/pdc/INDEX.txt\n")
        out.append(
            "Cruce nombre<->dirección de las "
            f"{len(todas)} filas del inventario contra INDEX.txt: "
            "0 discrepancias.\n"
        )

    if no_resueltas:
        out.append("\n## Citas a revisar (REVISAR-CITA)\n")
        out.append(
            "La columna de referencia no resuelve en port/src: el simbolo no\n"
            "aparece en los archivos citados y la direccion tampoco. O la\n"
            "referencia esta desactualizada (renombre/movimiento de archivo) o\n"
            "la funcion no esta realmente portada. Revisar fila a fila.\n"
        )
        out.append("\n| Subsistema | ELF | Ghidra | Función | Referencia declarada |")
        out.append("|---|---|---|---|---|")
        for snombre, f in no_resueltas:
            out.append(
                f"| {snombre} | {f['elf']} | {f['ghidra']} | `{f['nombre']}` | {f['ref']} |"
            )

    out.append("\n## Funciones OMITIDAS — lista cerrada\n")
    out.append(
        "Justificación: decisión Ansmoun (2026-12-01) — los servidores se omiten;\n"
        "todo el bloque de red/cash-shop/ranking/gifts/packages no se porteará\n"
        "(ORDENES.md regla 19: network/cash shop fuera de alcance).\n"
    )
    if omitidas:
        out.append("\n| Subsistema | ELF | Ghidra | Función |")
        out.append("|---|---|---|---|")
        for snombre, f in omitidas[:LIMITE_OMITIDAS_LISTADO]:
            out.append(f"| {snombre} | {f['elf']} | {f['ghidra']} | `{f['nombre']}` |")
        if len(omitidas) > LIMITE_OMITIDAS_LISTADO:
            out.append(f"\n(+{len(omitidas) - LIMITE_OMITIDAS_LISTADO} filas más, ver SUBSISTEMAS.md)\n")
        else:
            out.append(f"\nTotal omitidas: {len(omitidas)} (lista cerrada).\n")

    SALIDA.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(
        f"OK: {SALIDA.relative_to(RAIZ)} — {total_port} portadas, "
        f"{total_golden} con golden, {len(no_resueltas)} citas a revisar, "
        f"{len(omitidas)} omitidas"
    )


if __name__ == "__main__":
    main()
