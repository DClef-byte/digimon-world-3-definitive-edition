# Sprite packs

[Technical reference index](README.md) · [Player README](../../README.md)

`port/game/sprite_packs.c`. Hand-drawn field sprite frames: an artist draws or exports the animations,
[dw3-sprite-kit](../../tools/sprite-kit) validates them and builds a **pack** (`.dwsp`), and the game applies it. The
game ships one (below); others come as data mods.

## The built-in pack

`port/sprites/ivy_fiore.dwsp`: **Ivy's own drawings, by Fiore**, for running, stopping, the kick, the ladders, the
jumps, fishing and talking, in place of Girls Power's head swap in those animations. It is part of the game, not an
extra: `port/CMakeLists.txt` embeds it as a C array at configure time (psxstack's `cmake/embed.cmake`, into the
gitignored `port/game/sprite_packs_builtin.inc`), and it applies whenever Kaili is the hero. Fiore, who offered the
drawings in issue #40, agreed to them living in this repository and shipping with the game.

To change it: `dw3-sprite-kit new P --disc iso/dw2003.cue --name Ivy`, `dw3-sprite-kit import-pack P
port/sprites/ivy_fiore.dwsp`, edit (`serve`), `build`, and copy `P/build/<id>/sprites.dwsp` over it.
`tests/port/sprite_packs.py` checks that the game uses it by default; `DW3_SPRITE_PACK=none` runs without it (the
tests that compare Girls Power's repaint with its prototype).

## How a player gets one

A data mod (psxstack `docs/LAUNCHER.md` "Data mods") whose `mod.json` names the pack:

```json
{
  "schema": 1, "id": "ivy_fiore", "name": "Ivy: hand-drawn animations (by Fiore)", "version": "1.0",
  "kind": "data", "requires_port": 1, "description": "...",
  "sprites": { "pack": "ivy.dwsp" }
}
```

It sits in the settings directory's `mods/<id>/` with the pack beside it, and the launcher's Mods screen turns it on
(`mods.<id>.enabled`; off until then). Data mods are the SDL build's only; any build also takes
`DW3_SPRITE_PACK=FILE`, which comes first (the tests, the kit's previews). One pack is used: the first by priority
(`DW3_SPRITE_PACK`, the data mods, the built-in one), the others are logged and ignored.

## Bundled packs

A release can ship a pack as a data mod beside the game (`mods/<id>/`, which the game and the launcher scan as they
scan the settings directory's), off until the player switches it on, without its files ever entering this repository:
`port/bundled_mods.json` lists each by `id`, `url` (a zip with `mod.json` and the pack at its top, hosted outside
this repository) and the zip's `sha256`. The release's builds (`.ci-cd/linux/package_appimage.sh`,
`.ci-cd/windows/build_windows.sh`) configure with `-DDW3_BUNDLED_MODS=ON`: `port/CMakeLists.txt` fetches each zip,
checks its hash (a mismatch stops the build), and unpacks it into the build's `mods/`.
`.ci-cd/common/check_release_contents.py` lets a listed mod's directory hold its files (any other mod's, only its
`mod.json`). To try a pack in a build before it is published: `-DDW3_BUNDLED_MODS_DIR=DIR` (a directory of
`<id>/mod.json`).

Publishing one: build it with the kit (`dw3-sprite-kit build`), zip `build/<id>/` with the artist's credit and terms,
upload the zip, then add its URL and SHA-256 to `port/bundled_mods.json`.

## What a pack does

It names the field's actor sprite files (`docs/FORMATS.md` "Actor sprites": P-files of 4-bit TIM frames, animation
tables, scripts of `{time, frame, x, y}`) and changes them as cdload reads them, with three records:

| Type | Fields | Effect |
|---|---|---|
| 1 NEW | file, template frame, w, h, CLUT[16], w*h indices | a new frame after the file's old ones (sub-file n, n+1, ...) |
| 2 PAINT | file, frame, w, h, CLUT[16], w*h indices | an existing frame's pixels and colours |
| 3 ENTRY | file, script, entry, frame, x, y | a script step shows that frame at those offsets |

Header: `"DWSP"`, u32 version 1, u32 flags, u32 record count; each record starts `{u8 type, u8 0, u16 file}`,
little-endian. Flag 1: only while Kaili is the hero (Girls Power), applied over its repaint and before the skin's.

**Why files grow.** The game often slides one frame along with the script's offsets (a ladder's top: one frame for
ten steps), where an artist draws a pose per step. New frames need room: the pack raises the file's
`filetable_sectors` entry when it is read (before the file is), so cdload's heap buffer is bigger; once read, the
offset table gets the new entries, everything after it moves down by as much (and every offset with it), and the new
TIMs go after the file's old end. Frames keep their indices, so tables and scripts stay right. A file read at its old
size (a state saved without the pack) is left as it is. The sizes are raised only while the pack applies (a pack for
Kaili: while she is the hero; `port_girls_refresh` sets them again when the hero changes), so a game with Junior, and
every replay checked against the emulator, reads the disc's sizes and keeps the original heap.

## Tests

`tests/port/sprite_packs.py` builds a pack from the disc's own frames (a mirrored frame as NEW, an ENTRY to it, a
PAINT) and checks Girls Power's dump (`DW3_GIRLS_DUMP`) against it, and that a malformed pack is ignored.
