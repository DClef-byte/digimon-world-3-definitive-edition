"""A score's loudness gain, spread over the volumes LIBSND multiplies (tools/gen_velvet_music.py and
gen_adventure_music.py).

LIBSND's voice volume is note velocity x channel volume (CC7) x the VAB's, program's and tone's volumes x the sequence
volume, and the result is squared (psxstack/psyq/libsnd_voice.c): a factor k on any one of them is 40 log10(k) dB. A
part's gain goes first to its CC7 and its velocities (written into the SEP: no disc needed), up to 127 each, and what is
left is a factor on the part's program volume, then its tones' volumes, which the game applies to the bank's header
copy as it loads (the disc's own volumes, so nothing of the bank is built in). Every part gets the same gain, so the
mix tuned by ear stays as it was. Measured offline (the port's own LIBSND and SPU core rendering each piece) against
the disc's own music (61 pieces: RMS median -18 dB, peaks near 0 dB).
"""


def level_cc7(level):
    return max(0, min(127, round(level * 127 / 100)))


def plan(parts, tracks, gain_db):
    """{part name: (cc7, velocity factor, program gain x1000)} for a gain of `gain_db` on every part."""
    f = 10 ** (gain_db / 40)
    out = {}
    for name, _ch, _prog, level, _pan in parts:
        cc0 = level_cc7(level)
        cc7 = min(127, round(cc0 * f)) if cc0 else 0
        rest = f * cc0 / cc7 if cc7 else 1.0
        vmax = max((v for _t, _n, v in tracks.get(name, ()) if v), default=127)
        vel = min(127 / vmax, rest) if rest > 1 else 1.0
        rest /= vel
        out[name] = (cc7, vel, round(rest * 1000))
    return out


def scale_velocity(v, factor):
    return v if v == 0 else max(1, min(127, round(v * factor)))
