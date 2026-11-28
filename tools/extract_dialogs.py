#!/usr/bin/env python3
"""Extractor de diálogos AurumBladeEX con triple fallback de formato.

Esquema principal (B, confirmado 409/419):
    [count:u8] [ (speaker:u8, flag:u8, len:u8, sep:u8, payload:len) * ]

Fallback A (compatible con la mayoría de archivos con flag=0):
    [count:u8] [ (speaker:u8, len:u16 BE, sep:u8, payload:len) * ]

Fallback 3B (para EDIADATA93 y casos degenerados):
    [count:u8] [ (speaker:u8, len:u8, sep:u8, payload:len) * ]

Codificación por conjunto:
    diaData  -> euc-kr
    JDIADATA -> shift-jis
    EDIADATA -> euc-kr  (texto ASCII, A1xx = puntuación tipográfica)
"""
import json
import os
import struct
import sys

BASE = "extracted/assets/res"
OUT  = "assets-extracted/dialogs"

SOURCES = [
    ("diaData", "diaData_",  "euc-kr",    "coreano"),
    ("",        "JDIADATA",  "shift-jis", "japones"),
    ("",        "EDIADATA",  "euc-kr",    "ingles"),
]

def parse_B(buf):
    if not buf: return None
    count = buf[0]; pos = 1; out = []
    for _ in range(count):
        if pos + 4 > len(buf): return None
        spk, flg, ln, sep = buf[pos], buf[pos+1], buf[pos+2], buf[pos+3]
        if sep != 0: return None
        end = pos + 4 + ln
        if end > len(buf): return None
        out.append((spk, flg, buf[pos+4:end])); pos = end
    return (out, pos) if pos == len(buf) else None

def parse_A(buf):
    if not buf: return None
    count = buf[0]; pos = 1; out = []
    for _ in range(count):
        if pos + 4 > len(buf): return None
        spk = buf[pos]; ln = struct.unpack(">H", buf[pos+1:pos+3])[0]; sep = buf[pos+3]
        if sep != 0: return None
        end = pos + 4 + ln
        if end > len(buf): return None
        out.append((spk, 0, buf[pos+4:end])); pos = end
    return (out, pos) if pos == len(buf) else None

def parse_3B(buf):
    if not buf: return None
    count = buf[0]; pos = 1; out = []
    for _ in range(count):
        if pos + 3 > len(buf): return None
        spk, ln, sep = buf[pos], buf[pos+1], buf[pos+2]
        end = pos + 3 + ln
        if end > len(buf): return None
        out.append((spk, 0, buf[pos+3:end])); pos = end
    return (out, pos) if pos == len(buf) else None

PARSERS = [("B", parse_B), ("A", parse_A), ("3B", parse_3B)]

def parse_any(buf):
    for name, fn in PARSERS:
        try:
            r = fn(buf)
        except Exception:
            r = None
        if r is not None:
            return name, r
    return None, None

def scan(directory, prefix):
    full = os.path.join(BASE, directory) if directory else BASE
    if not os.path.isdir(full): return {}
    files = {}
    for name in os.listdir(full):
        if not name.endswith(".dat"): continue
        stem = name[:-4]
        if not stem.startswith(prefix): continue
        num = stem[len(prefix):]
        if not num.isdigit(): continue
        files[int(num)] = os.path.join(full, name)
    return files

def main():
    os.makedirs(OUT, exist_ok=True)
    scenes = {}
    for folder, prefix, enc, key in SOURCES:
        files = scan(folder, prefix)
        for n, path in files.items():
            scenes.setdefault(n, []).append((key, path, enc))

    stats = {"B": 0, "A": 0, "3B": 0, "ERROR": 0}
    per_scene_errors = []

    for n in sorted(scenes):
        record = {"scene": n}
        for key, path, enc in scenes[n]:
            try:
                with open(path, "rb") as f:
                    buf = f.read()
                fmt, r = parse_any(buf)
                if r is None:
                    record[key] = "ERROR: ningún esquema consumió el archivo"
                    stats["ERROR"] += 1
                    per_scene_errors.append(f"{n}:{key} -> sin esquema")
                    continue
                entries, pos = r
                record[key] = {
                    "format": fmt,
                    "entries": [
                        {"speaker": spk, "text": p.decode(enc, errors="replace")}
                        for spk, flg, p in entries
                    ],
                }
                stats[fmt] += 1
            except Exception as e:
                record[key] = f"ERROR: {e}"
                stats["ERROR"] += 1
                per_scene_errors.append(f"{n}:{key}: {e}")
        with open(os.path.join(OUT, f"scene_{n:04d}.json"), "w", encoding="utf-8") as f:
            json.dump(record, f, ensure_ascii=False, indent=2)

    print("=== RESUMEN ===")
    print(f"Escenas:           {len(scenes)}")
    print(f"  por esquema B:   {stats['B']}")
    print(f"  por esquema A:   {stats['A']}")
    print(f"  por esquema 3B:  {stats['3B']}")
    print(f"  errores:         {stats['ERROR']}")
    if per_scene_errors:
        print("\nErrores:")
        for e in per_scene_errors[:20]:
            print(f"  {e}")
    return stats

if __name__ == "__main__":
    main()
