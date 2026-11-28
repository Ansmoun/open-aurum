#!/usr/bin/env python3
"""Golden test del corpus de dialogos en espanol (SDIADATAN.dat).

Verifica, contra EDIADATA (estructura) y port/i18n/dialogs_es.jsonl
(traduccion), generado por tools/pack_sdiadata.py:
  * los 419 archivos existen y parsean estricto (formato 0x5a77c, EOF exacto)
  * entradas 1:1 con EDIADATA; marcadores '이티' byte a byte en su indice
  * entradas reales: UTF-8 valido, texto identico al JSONL, speaker igual al
    EN salvo 82.1 -> 62 (anomalia docs/dialogos.md 8.1)
  * escena 93 sintetizada: [[210, "¡Por la gloria del goblin!"]]
  * ningun texto real contiene el prefijo marcador ni caracteres de control
"""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RES = os.path.join(ROOT, "extracted", "assets", "res")
JSONL = os.path.join(ROOT, "port", "i18n", "dialogs_es.jsonl")
MARK = b"\xc0\xcc\xc6\xbc"          # '이티' en EUC-KR
N_SCENES = 419


def parse_ref(d):
    """Parse de referencia (formato REAL u16 LE). None si es invalido."""
    cnt = d[0]
    i = 1
    ents = []
    for _ in range(cnt):
        if i + 4 > len(d):
            return None
        sp = d[i] | (d[i + 1] << 8)
        ln = d[i + 2] | (d[i + 3] << 8)
        i += 4
        if i + ln > len(d):
            return None
        ents.append((sp, bytes(d[i:i + ln])))
        i += ln
    return ents if i == len(d) else None


def main():
    es = {}
    with open(JSONL, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line:
                o = json.loads(line)
                es[o["scene"]] = o["entries"]

    fails = []
    n_markers = 0
    n_real = 0
    for scene in range(N_SCENES):
        es_path = os.path.join(RES, f"SDIADATA{scene}.dat")
        en_path = os.path.join(RES, f"EDIADATA{scene}.dat")
        if not os.path.exists(es_path):
            fails.append(f"{scene}: falta SDIADATA{scene}.dat")
            continue
        got = parse_ref(open(es_path, "rb").read())
        if got is None:
            fails.append(f"{scene}: SDIADATA no parsea estricto")
            continue

        if scene == 93:
            if got != [(210, "¡Por la gloria del goblin!".encode("utf-8"))]:
                fails.append(f"{scene}: no coincide con la sintetizada 93")
            continue

        en = parse_ref(open(en_path, "rb").read())
        if en is None:
            fails.append(f"{scene}: EDIADATA de referencia no parsea")
            continue
        if len(got) != len(en):
            fails.append(f"{scene}: count {len(got)} != EN {len(en)}")
            continue

        k = 0
        for idx, ((g_spk, g_pay), (e_spk, e_pay)) in enumerate(zip(got, en)):
            if e_pay.startswith(MARK):
                n_markers += 1
                if g_spk != e_spk or g_pay != e_pay:
                    fails.append(f"{scene}.{idx}: marcador alterado")
                continue
            n_real += 1
            if k >= len(es[scene]):
                fails.append(f"{scene}.{idx}: JSONL agotado")
                break
            j_spk, j_txt = es[scene][k]
            k += 1
            if g_pay.startswith(MARK):
                fails.append(f"{scene}.{idx}: entrada real con prefijo marcador")
            try:
                txt = g_pay.decode("utf-8")
            except UnicodeDecodeError:
                fails.append(f"{scene}.{idx}: payload no es UTF-8 valido")
                continue
            if txt != j_txt:
                fails.append(f"{scene}.{idx}: texto != JSONL")
            want_spk = 62 if (scene == 82 and idx == 1) else e_spk
            if g_spk != want_spk:
                fails.append(f"{scene}.{idx}: speaker {g_spk} != {want_spk}")
            if any(c < 0x20 and c not in (9, 10, 13) for c in g_pay):
                fails.append(f"{scene}.{idx}: byte de control en payload")
        if k != len(es[scene]):
            fails.append(f"{scene}: JSONL tiene {len(es[scene])} entradas, "
                         f"se consumieron {k}")

    if n_markers != 46:
        fails.append(f"total de marcadores {n_markers} != 46")
    # las entradas de la escena 93 (sintetizada, sin EDIADATA) no cuentan
    expect_real = sum(len(v) for s, v in es.items() if s != 93)
    if n_real != expect_real:
        fails.append(f"entradas reales {n_real} != JSONL {expect_real}")

    print(f"DIALOGS_ES: escenas={N_SCENES} marcadores={n_markers} "
          f"reales={n_real} fallos={len(fails)}")
    for m in fails[:30]:
        print("  -", m)
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
