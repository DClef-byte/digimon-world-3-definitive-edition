#!/usr/bin/env python3
"""Sprite packs (port/game/sprite_packs.c, docs/definitive-edition/sprite-packs.md): a pack made here from the disc's
own frames (no art in the repository) is given with DW3_SPRITE_PACK, Kaili the hero (DW3_GIRLS=1), and the files
Girls Power writes with DW3_GIRLS_DUMP are checked against what the pack asks:
  - NEW: the ladder file grows by one frame, after its old frames, with the pack's pixels and colours;
  - ENTRY: a script entry shows that frame at the pack's offsets;
  - PAINT: an existing frame takes the pack's pixels and colours;
  - everything else is what the same run without the pack writes.
Also: a malformed pack is logged and ignored; without DW3_SPRITE_PACK the built-in pack (port/sprites/ivy_fiore.dwsp)
is used, the files growing as it says; DW3_SPRITE_PACK=none uses none. Needs the built port (build/port/dw2003) and the
disc (iso/dw2003.cue)."""
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import disc_files  # noqa: E402

BINARY = ROOT / "build/port/dw2003"
DISC = ROOT / "iso/dw2003.cue"
SCRIPT = ROOT / "tests/replay/scripts/first_battle_save.json"
LADDER, TABLE = 0x3CC, 0x17  # P002PLYL and its animation table
CLUT = [0] + [((i * 2) | (31 - i * 2) << 5 | (i * 3 % 32) << 10) for i in range(1, 16)]  # colours no file has


def sub(d, i):
    return struct.unpack_from("<i", d, i * 4)[0]


def anims(d):
    out, p = {}, sub(d, TABLE)
    while True:
        a, *s = struct.unpack_from("<6h", d, p)
        if a == 0:
            return out
        out[a] = s
        p += 12


def entries(d, idx):
    p, out = sub(d, idx), []
    while True:
        t, f, x, y = struct.unpack_from("<4i", d, p)
        out.append((t, f, x, y))
        if t <= 0:
            return out
        p += 16


def tim(d, idx):
    """(clut[16], w, h, the 4-bit indices) of frame `idx`"""
    q = sub(d, idx) + 8
    ln = struct.unpack_from("<I", d, q)[0]
    clut = list(struct.unpack_from("<16H", d, q + 12))
    q += ln
    w, h = struct.unpack_from("<HH", d, q + 8)
    raw = d[q + 12:q + 12 + w * 2 * h]
    return clut, w * 4, h, [(raw[i // 2] >> (4 if i & 1 else 0)) & 15 for i in range(w * 4 * h)]


def record(kind, fid, *fields):
    return struct.pack("<BBH", kind, 0, fid) + b"".join(fields)


def run(env, out):
    e = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy", DW3_GIRLS="1", DW3_GIRLS_DUMP=out, **env)
    return subprocess.run([str(BINARY), "--disc", str(DISC), "--script", str(SCRIPT), "--max-frames", "2500"], env=e,
                          capture_output=True, text=True, timeout=300)


def main():
    if not BINARY.exists() or not DISC.exists():
        print("skip: needs build/port/dw2003 and iso/dw2003.cue")
        return 0
    d = disc_files.read(LADDER)
    n = sub(d, 0) // 4
    script = anims(d)[29][3]  # the ladder's top, the direction it is climbed
    entry = 3
    _, f_old, x_old, y_old = entries(d, script)[entry]
    _, w, h, px = tim(d, f_old)
    new_px = [px[y * w + (w - 1 - x)] for y in range(h) for x in range(w)]  # the frame mirrored: not in the file
    paint_f = entries(d, anims(d)[26][3])[0][1]
    _, pw, ph, _ = tim(d, paint_f)
    paint_px = [(x + y) % 15 + 1 for y in range(ph) for x in range(pw)]
    clut = struct.pack("<16H", *CLUT)
    recs = [record(1, LADDER, struct.pack("<HBB", f_old, w, h), clut, bytes(new_px)),
            record(3, LADDER, struct.pack("<HHHhh", script, entry, n, x_old + 1, y_old + 2)),
            record(2, LADDER, struct.pack("<HBB", paint_f, pw, ph), clut, bytes(paint_px))]
    ok = True
    with tempfile.TemporaryDirectory() as tmp:
        pack = Path(tmp) / "test.dwsp"
        pack.write_bytes(b"DWSP" + struct.pack("<III", 1, 1, len(recs)) + b"".join(recs))
        bare, packed = Path(tmp) / "bare", Path(tmp) / "packed"
        bare.mkdir()
        packed.mkdir()
        r0 = run({"DW3_SPRITE_PACK": "none"}, str(bare))
        r1 = run({"DW3_SPRITE_PACK": str(pack)}, str(packed))
        if r0.returncode != 0 or r1.returncode != 0:
            print(f"FAIL the runs: {r0.returncode}, {r1.returncode}\n{r1.stderr[-2000:]}")
            return 1
        a = (bare / f"{LADDER:03X}.bin").read_bytes()
        b = (packed / f"{LADDER:03X}.bin").read_bytes()
        nb = sub(b, 0) // 4
        good = nb == n + 1
        print(f"{'ok' if good else 'FAIL'} NEW: the file has {nb} sub-files (was {n})")
        ok &= good
        if good:
            c, tw, th, tp = tim(b, n)
            good = (c, tw, th, tp) == (CLUT, w, h, new_px)
            print(f"{'ok' if good else 'FAIL'} NEW: frame {n} has the pack's pixels and colours")
            ok &= good
        got = entries(b, script)[entry][1:]
        good = got == (n, x_old + 1, y_old + 2)
        print(f"{'ok' if good else 'FAIL'} ENTRY: script {script} entry {entry} shows {got}")
        ok &= good
        c, tw, th, tp = tim(b, paint_f)
        good = (c, tp) == (CLUT, paint_px)
        print(f"{'ok' if good else 'FAIL'} PAINT: frame {paint_f} has the pack's pixels and colours")
        ok &= good
        same = all(tim(a, i) == tim(b, i) for i in range(n) if i != paint_f and sub(a, i) and
                   struct.unpack_from("<II", a, sub(a, i)) == (0x10, 8))
        scripts_same = all(entries(a, s) == entries(b, s) for sc in anims(a).values() for s in sc if s != script)
        good = same and scripts_same
        print(f"{'ok' if good else 'FAIL'} the other frames and scripts are the run's without the pack")
        ok &= good
        for f in ("186", "187", "3C9", "3CA", "3CB"):
            good = (bare / f"{f}.bin").read_bytes() == (packed / f"{f}.bin").read_bytes()
            ok &= good
            if not good:
                print(f"FAIL file {f} changed though the pack does not name it")
        bad = Path(tmp) / "bad.dwsp"
        bad.write_bytes(b"DWSP" + struct.pack("<III", 1, 1, 2) + recs[0][:20])
        r2 = run({"DW3_SPRITE_PACK": str(bad)}, str(Path(tmp)))
        good = r2.returncode == 0 and "malformed; ignored" in r2.stderr
        print(f"{'ok' if good else 'FAIL'} a malformed pack is logged and ignored")
        ok &= good
        # The built-in pack: used when nothing else is given, the files it grows read at their new size
        builtin = Path(tmp) / "builtin"
        builtin.mkdir()
        r3 = run({}, str(builtin))
        bp = (ROOT / "port/sprites/ivy_fiore.dwsp").read_bytes()
        news, p = {}, 16
        for _ in range(struct.unpack_from("<I", bp, 12)[0]):
            kind, _, fid = struct.unpack_from("<BBH", bp, p)
            if kind == 1:
                news[fid] = news.get(fid, 0) + 1
            p += 14 if kind == 3 else 40 + bp[p + 6] * bp[p + 7]
        grown = {f: sub((builtin / f"{f:03X}.bin").read_bytes(), 0) // 4 - sub(disc_files.read(f), 0) // 4
                 for f in news}
        good = r3.returncode == 0 and "the built-in pack (Ivy, by Fiore)" in r3.stderr and grown == news
        print(f"{'ok' if good else 'FAIL'} the built-in pack by default: new frames per file {grown} (the pack: {news})")
        ok &= good
        good = "built-in" not in r0.stderr and "built-in" not in r1.stderr
        print(f"{'ok' if good else 'FAIL'} not with DW3_SPRITE_PACK=none, nor with another pack")
        ok &= good
    print("sprite packs:", "pass" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
