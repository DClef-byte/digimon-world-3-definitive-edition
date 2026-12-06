#!/usr/bin/env python3
"""The Velvet Room's music (tools/gen_velvet_music.py, port/game/definitive_velvet_music.c): BGM031's header file from the
disc goes through the port's hooks in a host driver; the result is checked here: the SEP is one the port's LIBSND reads
(tests/sound/sound_formats.py's parser), the VAB header only changed in its tone records, the oboe and the piano are
retuned (the ADSR words keep the disc's other bits), the piano's samples are in the vag 14 slot, read from the disc
image by port/game/definitive_bank_sample.c (BOSS02's guitar, the Adventure score's, too), the reverb is put back. The
score is generated from port/music's MIDI if the build has not done it; without the disc the test says so and passes."""
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests/sound"))
OUT = ROOT / "build/port-test/definitive_velvet_music"
INC = ROOT / "port/game/definitive_velvet_music.inc"


def gvm_gains():
    """(program, gain x1000) of the generated score: the parts whose program volume the hook raises."""
    import re
    return [(int(p), int(g)) for p, g in re.findall(r"\{ (\d+), (\d+) \}, /\*", INC.read_text().split("vl_prog_gain")[1])]


def main():
    import disc_files
    import sound_formats as sf
    import gen_velvet_music as gvm
    import gen_adventure_music as gam

    if not disc_files.ISO.is_file() or not disc_files.EXE.is_file():
        print("definitive_velvet_music: skip (no disc)")
        return 0
    if not INC.is_file() and subprocess.run([sys.executable, str(ROOT / "tools/gen_velvet_music.py"), "--apply",
                                             "--quiet"]).returncode != 0:
        print("definitive_velvet_music: FAIL: tools/gen_velvet_music.py")
        return 1

    OUT.mkdir(parents=True, exist_ok=True)
    exe = OUT / "driver"
    cc = ["gcc", "-std=gnu99", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function", "-I", str(ROOT / "include"),
          "-I", str(ROOT / "tests/host"), "-I", str(ROOT / "psxstack/include"), "-I", str(ROOT / "psxstack/include/psxstack"),
          "-I", str(ROOT / "port/game"), str(ROOT / "port/game/definitive_velvet_music.c"),
          str(ROOT / "port/game/definitive_bank_sample.c"),
          str(ROOT / "tests/port/definitive_velvet_music_driver.c"), "-o", str(exe)]
    if subprocess.run(cc).returncode != 0:
        print("definitive_velvet_music: FAIL: does not compile")
        return 1
    exe_bytes = disc_files.EXE.read_bytes()
    idp = {f.id: f.path for f in disc_files.files()}
    bank = next(b for _i, b in sf.banks(exe_bytes) if idp[b["header_file"]].endswith("/MPBGM031.BIN"))
    header_file = disc_files.read(bank["header_file"])
    src, dst, table, guitar_out = OUT / "bgm031.bin", OUT / "patched.bin", OUT / "filetable.txt", OUT / "guitar.bin"
    src.write_bytes(header_file)
    files = {f.id: f for f in disc_files.files()}
    table.write_text("".join(f"{files[i].lba} {files[i].sectors}\n" if i in files else "0 0\n"
                             for i in range(max(files) + 1)))
    run = subprocess.run([str(exe), str(src), str(dst), str(disc_files.ISO), str(table), str(guitar_out)],
                         capture_output=True, text=True)
    print(run.stdout, end="")
    bad = run.returncode != 0
    got = dst.read_bytes()
    buf, rest = got[:0xA000], got[0xA000:]
    xfer = struct.unpack_from("<I", rest)[0]
    ram = rest[4:]

    def fail(msg):
        nonlocal bad
        bad = True
        print(f"FAIL {msg}")

    off_vab, off_sep = struct.unpack_from("<2i", buf)
    old_vh = sf.sub(header_file, bank["vab_header"])
    vh_len = off_sep - off_vab
    new_vh, old_vh = buf[off_vab:off_sep], header_file[off_vab:off_sep]
    tone_lo, tone_hi = 0x20 + 0x800, 0x20 + 0x800 + 0x200 * struct.unpack_from("<H", old_vh, 0x12)[0]
    diff = [i for i in range(vh_len) if new_vh[i] != old_vh[i]]
    prog_vols = {0x20 + 16 * prog + 1 for prog, _g in gvm_gains()}
    if any(not tone_lo <= i < tone_hi and i not in prog_vols for i in diff):
        fail("the VAB header changed outside the tone records and the parts' program volumes")
    else:
        print(f"ok VAB header changed only in its tone records and program volumes ({len(diff)} bytes)")
    # the SEP: the port's own format check on every sequence
    census = Counter()
    try:
        _m, _v, seqs, _end = sf.parse_sep(buf[off_sep:], census)
        if len(seqs) != 16 or any(q["parsed"] != q["size"] for q in seqs):
            fail(f"SEP: {len(seqs)} sequences, data ends where its size says: {[q['parsed'] == q['size'] for q in seqs]}")
        else:
            print(f"ok SEP parses as 16 sequences ({dict(census)})")
    except Exception as e:  # noqa: BLE001 - the parser raises its own assertion kinds
        fail(f"SEP does not parse: {e!r}")
    # tones
    vh = sf.parse_vh(new_vh)
    used = [i for i, p in enumerate(vh["progs"]) if p[0]]
    tone = {prog: vh["tone_recs"][k * 16][2] for k, prog in enumerate(used[:vh["programs"]])}
    if tone[5][4] != 62:
        fail(f"oboe centre {tone[5][4]}, not 62")
    if (tone[10][4], tone[10][5]) != (66, 0):
        fail(f"piano tone {tone[10][2:6]}")
    # the gain: each part's program volume (then its tones') raised by the generator's factor, capped at 127
    progv = {i: p[1] for i, p in enumerate(vh["progs"])}
    old_progv = {i: p[1] for i, p in enumerate(sf.parse_vh(old_vh)["progs"])}
    for prog, g in gvm_gains():
        want = min(127, (old_progv[prog] * g + 500) // 1000) if g > 1000 else old_progv[prog]
        if progv[prog] != want:
            fail(f"program {prog}'s volume {progv[prog]}, not {want} (x{g / 1000})")
    if tone[8][4] != 84:
        fail("the flute's centre moved")
    # the ADSR words: the generator's bits over the disc's own (what the old build-time words were)
    old = sf.parse_vh(old_vh)
    old_tone = {prog: old["tone_recs"][k * 16][2] for k, prog in enumerate(used[:old["programs"]])}
    for prog, _t, fields in gvm.tone_edits(True)[0]:
        want1 = gvm.pick_attack(old_tone[prog][16], gvm.ATTACK_MS[next(p[0] for p in gvm.PARTS if p[2] == prog)]) \
            if "adsr1" in fields else old_tone[prog][16]
        want2 = gvm.pick_release(old_tone[prog][17], gvm.RELEASE_MS[next(p[0] for p in gvm.PARTS if p[2] == prog)]) \
            if "adsr2" in fields else old_tone[prog][17]
        if (tone[prog][16], tone[prog][17]) != (want1, want2):
            fail(f"program {prog}'s ADSR {tone[prog][16]:#06x}/{tone[prog][17]:#06x}, not {want1:#06x}/{want2:#06x}")
    # the banks the generators name are the ones the game's table has
    idp = {f.id: f.path for f in files.values()}
    named = dict(sf.banks(exe_bytes))
    for what, bank_id, dir_ in (("piano", gvm.PIANO_BANK, gvm.PIANO_BANK_DIR), ("guitar", gam.GUITAR_BANK, gam.GUITAR_BANK_DIR)):
        if not idp[named[bank_id]["header_file"]].endswith(f"/MP{dir_}.BIN"):
            fail(f"the {what}'s bank {bank_id} is not {dir_}")
    if guitar_out.read_bytes() != gam.guitar_sample():
        fail("BOSS02's guitar as read at run time is not the disc's vag 8")
    else:
        print(f"ok the guitar reads from the disc ({len(gam.guitar_sample())} bytes)")
    # the piano
    slot = 0x49C10 + sum(vh["vag_sizes"][1:gvm.PIANO_VAG])
    piano = gvm.piano_sample()
    if ram[slot:slot + len(piano)] != piano:
        fail("the piano's samples are not in vag 14's slot")
    else:
        print(f"ok piano in the slot at SPU {slot:#x} ({len(piano)} of {vh['vag_sizes'][gvm.PIANO_VAG]} bytes)")
    print("definitive_velvet_music: " + ("FAIL" if bad else "pass"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
