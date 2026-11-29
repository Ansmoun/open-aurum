#!/usr/bin/env python3
"""Extrae el pool de strings de resources.arsc (ofuscado) -> strtable_data.h.

getLocalizedString @0x2cc74 (Ghidra 0x3cc74) resuelve claves via JNI
(getResources().getString(name)): las tablas del juego (CHAR_NAME, MAP_NAME,
nombres de quest) guardan la clave ("261" / "KEY_STR_192") y el texto real
vive en resources.arsc.

Ofuscacion del arsc (hallazgo de la sesion 13):
  - el Table header (tipo 0x0002) trae typeStringsOffset/keyStringsOffset = 0;
  - los chunks TYPE y KEYSTRING swappeados: @0x507ec hay un string pool corto
    (tipos) y @0x50854 el key pool (2661 entradas, nombres "KEY_STR_n");
  - el TYPE chunk REAL de 'string' esta @0x5f5b8 (header 68 bytes,
    entryCount 2656, entriesStart 10692, offsets u32 x entryCount desde +68);
    cada entry: esize u16, flags u16, keyIdx u32, valor {vsize u16, res0 u8,
    vtype u8, vdata u32}; vtype 3 (STRING) -> indice en el string pool global
    (el que sigue al header de tabla, al inicio del archivo).

Uso: python3 tools/extract_strings.py \
        [extracted/resources.arsc] [port/src/strtable_data.h]
"""
import re
import struct
import sys

DEFAULT_ARSC = "extracted/resources.arsc"
DEFAULT_OUT = "port/src/strtable_data.h"

STRING_TYPE_CHUNK = 0x5F5B8   # ELF vaddr == file offset (asset plano)


def read_string_pool(data, off):
    """ResStringPool en off -> lista de strings (UTF-8 o UTF-16)."""
    chunk_type, hdr_size = struct.unpack_from("<HH", data, off)
    assert chunk_type == 0x0001, "no es un string pool: 0x%04x" % chunk_type
    string_count, = struct.unpack_from("<I", data, off + 8)
    flags, strings_start = struct.unpack_from("<II", data, off + 16)
    utf8 = bool(flags & 0x100)
    offsets = struct.unpack_from("<%dI" % string_count, data, off + 28)
    base = off + strings_start
    out = []
    for o in offsets:
        p = base + o
        if utf8:
            u16len = data[p]
            p += 1
            if u16len & 0x80:
                u16len = ((u16len & 0x7F) << 8) | data[p]
                p += 1
            n = data[p]
            p += 1
            if n & 0x80:
                n = ((n & 0x7F) << 8) | data[p]
                p += 1
            out.append(data[p:p + n].decode("utf-8", "replace"))
        else:
            n, = struct.unpack_from("<H", data, p)
            p += 2
            if n & 0x8000:
                n2, = struct.unpack_from("<H", data, p)
                p += 2
                n = ((n & 0x7FFF) << 16) | n2
            out.append(data[p:p + n * 2].decode("utf-16-le", "replace"))
    return out


def key_number(key_name):
    """'KEY_STR_261' -> 261; '261' -> 261; 'HERO_0' -> -1 (tabla
    HERO_FEATURE_STRING @ELF 0xf0241 del binario, resuelta por
    getLocalizedString); otro -> None."""
    m = re.match(r"KEY_STR_(\d+)$", key_name or "")
    if m:
        return int(m.group(1))
    m = re.match(r"HERO_(\d+)$", key_name or "")
    if m:
        return -(int(m.group(1)) + 1)
    if key_name and key_name.isdigit():
        return int(key_name)
    return None


def extract(arsc_path):
    """Devuelve {locale: {num: texto}} con TODOS los chunks TYPE de 'string'
    del arsc. El original trae 3 locales (descubrimiento de esta sesion):
    default (EN) @0x5f5b8, 'ja' @0x6c57c y 'ko' @0x79540 (chunks contiguos
    de 53188 bytes; el language del ResTable_config va en cfg+8 del header
    de 68). NO existe locale 'es': como SDIADATA (dialogos, docs/dialogos.md
    9.2), el espanol de los menus del port vive en strtable_es_data.h."""
    data = open(arsc_path, "rb").read()
    # El header de tabla (tipo 0x0002) esta recortado a 12 bytes (ofuscacion;
    # el estandar son 28): el string pool global empieza justo detras.
    table_hdr_size, = struct.unpack_from("<H", data, 2)
    pool = read_string_pool(data, table_hdr_size)
    key_pool = read_string_pool(data, 0x50854)  # nombres de recurso (chunk swappeado)

    locales = {}
    off = STRING_TYPE_CHUNK
    while off + 80 <= len(data):
        chunk_type, hdr_size = struct.unpack_from("<HH", data, off)
        if chunk_type != 0x0201 or hdr_size != 68:
            break
        size, = struct.unpack_from("<I", data, off + 4)
        lang2 = data[off + 28:off + 30]
        locale = lang2.decode("ascii", "replace") if lang2.isalpha() else ""
        locales[locale] = extract_chunk(data, off, pool, key_pool)
        off += size
    return locales


def extract_chunk(data, off, pool, key_pool):
    chunk_type, hdr_size = struct.unpack_from("<HH", data, off)
    assert chunk_type == 0x0201, "TYPE chunk invalido en 0x5f5b8: 0x%04x" % chunk_type
    # Ofuscacion: el header estandar de ResTable_type trae un dword extra
    # inyectado en +8; entryCount real en +12 y entriesStart en +16
    # (68 + entryCount*4 == entriesStart; entriesStart + entries == size).
    entry_count, entries_start = struct.unpack_from("<II", data, off + 12)
    offsets = struct.unpack_from("<%dI" % entry_count, data, off + hdr_size)

    entries = {}
    for idx, rel in enumerate(offsets):
        if rel == 0xFFFFFFFF:
            continue
        ep = off + entries_start + rel
        esize, eflags = struct.unpack_from("<HH", data, ep)
        key_idx, = struct.unpack_from("<I", data, ep + 4)
        if eflags & 1:            # COMPLEX: sin valor simple
            continue
        vsize, vtype = struct.unpack_from("<HxB", data, ep + 8)
        if vtype != 3:            # STRING
            continue
        vdata, = struct.unpack_from("<I", data, ep + 12)
        if vdata >= len(pool):
            continue
        # Solo claves KEY_STR_n (o digitos puros): el juego pide por estas
        # claves (CHAR_NAME/MAP_NAME/prompts). Otras (QUEST_*, app_name...)
        # se excluyen para no pisar numeros de KEY_STR con su idx de entry.
        num = key_number(key_pool[key_idx]) if key_idx < len(key_pool) else None
        if num is None:
            continue
        entries[num] = pool[vdata]
    return entries


def emit_c(locales, out_path):
    names = [("", "STRTABLE"), ("ja", "STRTABLE_JA"), ("ko", "STRTABLE_KO")]
    total = 0
    with open(out_path, "w") as f:
        f.write("/* strtable_data.h - GENERADO por tools/extract_strings.py.\n")
        f.write(" * Fuente: extracted/resources.arsc (pool 'string', chunks TYPE\n")
        f.write(" * @0x5f5b8 (default EN), @0x6c57c (ja) y @0x79540 (ko); arsc\n")
        f.write(" * ofuscado con chunks TYPE/KEYSTRING swappeados: ver la cabecera\n")
        f.write(" * de tools/extract_strings.py). getLocalizedString @0x2cc74 resuelve\n")
        f.write(" * estas claves via JNI en el juego original. NO editar a mano.\n")
        f.write(" * El locale ES no existe en el arsc (el original solo trae EN/JP/KO):\n")
        f.write(" * el espanol de menus vive en strtable_es_data.h (traduccion del\n")
        f.write(" * port, mismo criterio que SDIADATA). */\n")
        f.write("#ifndef STRTABLE_DATA_H\n#define STRTABLE_DATA_H\n\n")
        f.write("typedef struct { int num; const char *text; } StrEntry;\n\n")
        for locale, sym in names:
            entries = locales.get(locale, {})
            nums = sorted(entries)
            f.write("#define %s_N %d\n" % (sym, len(nums)))
            f.write("static const StrEntry %s[] = {\n" % sym)
            for n in nums:
                t = entries[n].replace("\\", "\\\\").replace('"', '\\"')
                t = t.replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
                f.write('    {%d, "%s"},\n' % (n, t))
            f.write("};\n\n")
            total += len(nums)
        f.write("#endif\n")
    return total


def main():
    arsc = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_ARSC
    out = sys.argv[2] if len(sys.argv) > 2 else DEFAULT_OUT
    locales = extract(arsc)
    n = emit_c(locales, out)
    print("strtable: %d strings en %d locales (%s) -> %s" %
          (n, len(locales), ",".join(sorted(locales)), out))


if __name__ == "__main__":
    main()
