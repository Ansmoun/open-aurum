#!/usr/bin/env python3
"""Genera el set de dialogos en espanol SDIADATA%d.dat a partir de
EDIADATA%d.dat (fuente de estructura) + port/i18n/dialogs_es.jsonl
(fuente de traduccion).

Formato binario (el REAL del motor, ver port/src/dialog.h):
    [count u8] + count x [speaker u16 LE][len u16 LE][payload len B]
    consumo exacto a EOF.

Reglas de generacion:
  * Entrada a entrada 1:1 con EDIADATA. Las 46 entradas marcador de prueba
    (payload EUC-KR que empieza por '이티' = C0 CC C6 BC) se re-inyectan
    byte a byte tal cual (docs/dialogos.md 9.4: no deben mostrarse).
  * Entradas reales: payload UTF-8, speaker del JSONL (identico al EN salvo
    82.1 -> 62, fix de la anomalia docs/dialogos.md 8.1).
  * EDIADATA93.dat es la anomalia conocida (no parsea); la escena 93 se
    sintetiza desde KO/JP: [[210, "¡Por la gloria del goblin!"]].
"""
import json
import os
import sys

RES = "extracted/assets/res"
JSONL = "port/i18n/dialogs_es.jsonl"
MARK = b"\xc0\xcc\xc6\xbc"          # '이티' en EUC-KR
SCENE_SPECIAL_93 = (210, "¡Por la gloria del goblin!")
N_SCENES = 419


def parse_en(d):
    """Parse estricto del formato del motor. Devuelve [(speaker, payload)] o None."""
    cnt = d[0]
    i = 1
    out = []
    for _ in range(cnt):
        if i + 4 > len(d):
            return None
        spk = d[i] | (d[i + 1] << 8)
        ln = d[i + 2] | (d[i + 3] << 8)
        i += 4
        if i + ln > len(d):
            return None
        out.append((spk, d[i:i + ln]))
        i += ln
    return out if i == len(d) else None


def pack(entries):
    out = bytearray([len(entries)])
    for spk, payload in entries:
        if not (0 <= spk <= 0xFFFF) or len(payload) > 0xFFFF:
            raise ValueError("speaker/len fuera de rango u16")
        out += bytes([spk & 0xFF, (spk >> 8) & 0xFF,
                      len(payload) & 0xFF, (len(payload) >> 8) & 0xFF])
        out += payload
    return bytes(out)


def main():
    es = {}
    with open(JSONL, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            o = json.loads(line)
            if o["scene"] in es:
                raise ValueError(f"escena duplicada en JSONL: {o['scene']}")
            es[o["scene"]] = o["entries"]

    missing = [s for s in range(N_SCENES) if s not in es]
    if missing:
        raise ValueError(f"escenas faltantes en JSONL: {missing}")

    n_markers = 0
    for scene in range(N_SCENES):
        en_path = os.path.join(RES, f"EDIADATA{scene}.dat")
        if scene == 93:
            entries = [(SCENE_SPECIAL_93[0],
                        SCENE_SPECIAL_93[1].encode("utf-8"))]
        else:
            en = parse_en(open(en_path, "rb").read())
            if en is None:
                raise ValueError(f"{en_path}: EDIADATA no parsea (inesperado)")
            real_es = es[scene]
            entries = []
            k = 0
            for spk, payload in en:
                if payload.startswith(MARK):
                    entries.append((spk, payload))   # marcador: byte a byte
                    n_markers += 1
                else:
                    if k >= len(real_es):
                        raise ValueError(f"escena {scene}: JSONL sin entradas "
                                         f"suficientes para EDIADATA")
                    es_spk, es_txt = real_es[k]
                    entries.append((es_spk, es_txt.encode("utf-8")))
                    k += 1
            if k != len(real_es):
                raise ValueError(f"escena {scene}: JSONL tiene {len(real_es)} "
                                 f"entradas, EDIADATA consume {k}")
        data = pack(entries)
        with open(os.path.join(RES, f"SDIADATA{scene}.dat"), "wb") as f:
            f.write(data)

    print(f"OK: {N_SCENES} SDIADATAN.dat generados; {n_markers} marcadores "
          f"re-inyectados; {sum(len(v) for v in es.values())} entradas ES")


if __name__ == "__main__":
    sys.exit(main())
