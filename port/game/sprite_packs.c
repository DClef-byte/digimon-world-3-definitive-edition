/* Sprite packs: hand-drawn field sprite frames from outside the game, as a data mod (docs/definitive-edition/
 * sprite-packs.md). A pack is made from an artist's drawings by dw3-sprite-kit (tools/sprite-kit). The game has one
 * built in (port/sprites/ivy_fiore.dwsp: Ivy's own drawings, by Fiore, embedded at configure time); another reaches it
 * as `"sprites": { "pack": "FILE" }` in a data mod's mod.json (the SDL build's --mods-dir, the launcher's Mods
 * screen), or as DW3_SPRITE_PACK=FILE (any build: the tests and the kit's own previews). One pack is used: the first,
 * DW3_SPRITE_PACK before the data mods, the data mods by priority, then the built-in one. DW3_SPRITE_PACK=none: none.
 *
 * The pack ("DWSP", u32 version 1, u32 flags, u32 count, then records {u8 type, u8 0, u16 file, ...}) names the field's
 * actor sprite files (docs/FORMATS.md "Actor sprites") and changes them as cdload reads them:
 *   1 NEW    u16 template, u8 w, u8 h, u16 clut[16], w*h indices: the file's next new frame (its sub-file count n,
 *            then n+1, ...); the template, an existing frame, gives the VRAM fields
 *   2 PAINT  u16 frame, u8 w, u8 h, u16 clut[16], w*h indices: an existing frame (skipped when the size differs)
 *   3 ENTRY  u16 script, u16 entry, u16 frame, s16 x, s16 y: a script entry's frame and offsets
 * Flags: SP_KAILI, only while Kaili is the hero (Girls Power), applied over its repaint and before the skin's.
 *
 * A drawing per step needs more frames than the game has where it slides one frame along (a ladder's top, a jump),
 * so a file with new frames grows: its filetable_sectors entry is raised when the pack is read, before the file is,
 * so cdload's heap buffer (sectors << 11) has room; once read, the offset table gets the new entries (the data after
 * it moves down, every offset with it) and the new TIMs go after the file's old end. Scripts and tables name frames by
 * index, which the old frames keep. A buffer read at the old size (a state saved without the pack) is left alone.
 * The sizes are raised only while the pack applies (a Kaili pack: while she is the hero), so a Junior game, and every
 * replay against the emulator, reads the disc's sizes and keeps the original heap. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

#include "filetable.h"
#include "json.h"
#include "port.h"
#include "port_harness.h"

#define SP_KAILI 1
#define SP_FILES 16
#define SP_REC_NEW 1
#define SP_REC_PAINT 2
#define SP_REC_ENTRY 3

static u8 *sp_pack;
static s32 sp_len, sp_state; /* sp_state: 0 not looked for yet, 1 a pack, -1 none */
static s32 sp_off, sp_builtin_tried; /* sp_off: DW3_SPRITE_PACK=none */
static u32 sp_flags, sp_count;

#include "sprite_packs_builtin.inc" /* sp_builtin_pack: port/sprites/ivy_fiore.dwsp (port/CMakeLists.txt) */
static struct {
    s32 id;
    s32 sectors; /* the file's own size */
    s32 grown;   /* the size asked for, with room for the new frames */
    s32 frames;  /* its new frames */
} sp_files[SP_FILES];
static s32 sp_nfiles;

int port_sprite_packs_load(const char *path);
static int sp_take(const char *name, u8 *data, long len);

static u32 sp_u16(const u8 *p) {
    return (u32)(p[0] | p[1] << 8);
}

static u32 sp_u32(const u8 *p) {
    return (u32)(p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24);
}

/* The size of the record at p, header included; 0 when it is unknown, malformed or runs past the end. */
static s32 sp_size(const u8 *p, const u8 *end) {
    s32 n = 0;

    if (p + 4 > end) {
        return 0;
    }
    if ((p[0] == SP_REC_NEW || p[0] == SP_REC_PAINT) && p + 8 <= end && p[6] > 0 && p[7] > 0 && (p[6] & 3) == 0) {
        n = 40 + p[6] * p[7];
    } else if (p[0] == SP_REC_ENTRY) {
        n = 14;
    }
    return n > 0 && p + n <= end ? n : 0;
}

/* DW3_SPRITE_PACK, once: a pack's path, or "none" (no pack at all: the tests that check the disc's frames). */
static void sp_env(void) {
    if (sp_state == 0) {
        const char *env = getenv("DW3_SPRITE_PACK");

        sp_state = -1;
        if (env != NULL && strcmp(env, "none") == 0) {
            sp_off = 1;
        } else if (env != NULL && env[0] != '\0') {
            port_sprite_packs_load(env);
        }
    }
}

/* Raises the grown files' sizes while the pack applies, the disc's otherwise (again after a state load put the
 * table's old values back, and when the hero changes: port_girls_refresh). Called as files load, so after every data
 * mod had its turn (they start before the game): the built-in pack comes in here when none of them gave one. */
void port_sprite_packs_patch(void) {
    s32 i, on;

    sp_env();
    if (sp_state != 1 && !sp_off && !sp_builtin_tried) {
        u8 *copy = (u8 *)malloc(sizeof(sp_builtin_pack));

        sp_builtin_tried = 1;
        if (copy != NULL) {
            memcpy(copy, sp_builtin_pack, sizeof(sp_builtin_pack));
            sp_take("the built-in pack (Ivy, by Fiore)", copy, (long)sizeof(sp_builtin_pack));
        }
    }
    on = sp_state == 1 && (!(sp_flags & SP_KAILI) || port_girls_on());
    for (i = 0; i < sp_nfiles; i++) {
        filetable_sectors[sp_files[i].id] = (u16)(on ? sp_files[i].grown : sp_files[i].sectors);
    }
}

/* Reads a pack and raises its files' sizes; 1 when it is the pack now used. */
int port_sprite_packs_load(const char *path) {
    FILE *f;
    long len;
    u8 *data = NULL;

    if (sp_state == 1 || sp_off) {
        port_log("sprite packs: %s ignored: %s", path,
                 sp_off ? "DW3_SPRITE_PACK=none" : "one pack at a time, and one was read first");
        return 0;
    }
    if ((f = fopen(path, "rb")) == NULL) {
        port_log("sprite packs: %s: not found", path);
        return 0;
    }
    if (fseek(f, 0, SEEK_END) != 0 || (len = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0 ||
        (data = (u8 *)malloc((size_t)len + 1)) == NULL || fread(data, 1, (size_t)len, f) != (size_t)len) {
        fclose(f);
        free(data);
        port_log("sprite packs: %s: could not be read; ignored", path);
        return 0;
    }
    fclose(f);
    return sp_take(path, data, len);
}

/* A pack's bytes (malloc'd; kept when taken, freed when not): checked, its files' growth worked out. */
static int sp_take(const char *path, u8 *data, long len) {
    const u8 *p, *end;
    u32 r;
    s32 i, bytes[SP_FILES] = { 0 };

    if (len < 16 || memcmp(data, "DWSP", 4) != 0 || sp_u32(data + 4) != 1) {
        free(data);
        port_log("sprite packs: %s: not a DWSP version 1 pack; ignored", path);
        return 0;
    }
    end = data + len;
    for (p = data + 16, r = 0; r < sp_u32(data + 12); r++) {
        s32 n = sp_size(p, end), id = (s32)sp_u16(p + 2);

        if (n == 0 || id >= FILETABLE_COUNT) {
            port_log("sprite packs: %s: record %u is malformed; ignored", path, r);
            free(data);
            sp_nfiles = 0;
            return 0;
        }
        if (p[0] == SP_REC_NEW) {
            for (i = 0; i < sp_nfiles && sp_files[i].id != id; i++) {
            }
            if (i == sp_nfiles) {
                if (sp_nfiles == SP_FILES) {
                    port_log("sprite packs: %s: more than %d files grow; ignored", path, SP_FILES);
                    free(data);
                    sp_nfiles = 0;
                    return 0;
                }
                sp_files[i].id = id;
                sp_files[i].sectors = filetable_sectors[id];
                sp_files[i].frames = 0;
                sp_nfiles++;
            }
            sp_files[i].frames++;
            bytes[i] += 4 + 8 + 44 + 12 + p[6] / 2 * p[7]; /* table entry, TIM header, CLUT and image blocks */
        }
        p += n;
    }
    for (i = 0; i < sp_nfiles; i++) {
        sp_files[i].grown = sp_files[i].sectors + (bytes[i] + 2047) / 2048;
        port_log("sprite packs: file 0x%X grows by %d frames (%d -> %d sectors)", (unsigned)sp_files[i].id,
                 sp_files[i].frames, sp_files[i].sectors, sp_files[i].grown);
    }
    sp_pack = data;
    sp_len = (s32)len;
    sp_flags = sp_u32(data + 8);
    sp_count = sp_u32(data + 12);
    sp_state = 1;
    port_sprite_packs_patch();
    port_log("sprite packs: %s (%u records%s)", path, sp_count, sp_flags & SP_KAILI ? ", while Kaili is the hero" : "");
    return 1;
}

/* game_data_mod's part (game_mods.c): a data mod with "sprites": { "pack": "FILE" }. */
int port_sprite_packs_data_mod(const char *id, const char *dir, const PortJson *manifest) {
    const PortJson *sprites = port_json_get(manifest, "sprites"), *pack;
    char path[1200];

    if (sprites == NULL || sprites->type != PORT_JSON_OBJECT) {
        return 0;
    }
    if ((pack = port_json_get(sprites, "pack")) == NULL || pack->type != PORT_JSON_STRING ||
        strchr(pack->string, '/') != NULL || strchr(pack->string, '\\') != NULL) {
        port_log("sprite packs: %s: \"sprites\" needs \"pack\", a file name in its directory", id);
        return 0;
    }
    sp_env(); /* DW3_SPRITE_PACK first */
    snprintf(path, sizeof(path), "%s/%s", dir, pack->string);
    return port_sprite_packs_load(path);
}

static s32 sp_count_of(const u8 *data) {
    return *(const s32 *)data / 4;
}

static u8 *sp_sub(u8 *data, s32 i) {
    return data + ((const s32 *)data)[i];
}

/* Frame `i`'s 4-bit TIM: its CLUT block and image block (each: u32 length, u16 x, y, w, h, data), 0 when not one. */
static int sp_tim(u8 *data, s32 i, u8 **cb, u8 **ib) {
    u8 *p = sp_sub(data, i);

    if (sp_u32(p) != 0x10 || sp_u32(p + 4) != 8 || sp_u16(p + 16) < 16) {
        return 0;
    }
    *cb = p + 8;
    *ib = *cb + sp_u32(*cb);
    return 1;
}

static void sp_pixels(u8 *dst, const u8 *src, s32 w, s32 h) {
    s32 y, x;

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x += 2) {
            dst[y * (w / 2) + x / 2] = (u8)((src[y * w + x] & 15) | (src[y * w + x + 1] & 15) << 4);
        }
    }
}

/* Appends the file's new frames (see the top); 0 when its buffer has no room for them. */
static int sp_grow(u8 *data, s32 id) {
    const u8 *p = sp_pack + 16, *end = sp_pack + sp_len;
    s32 *off = (s32 *)data;
    s32 i, n, k, pos, cap, j = 0;
    u32 r;

    for (i = 0; i < sp_nfiles && sp_files[i].id != id; i++) {
    }
    if (i == sp_nfiles) {
        return 1;
    }
    if (filetable_sectors[id] != sp_files[i].grown) {
        port_log("sprite packs: file 0x%X was read at its old size; the pack is not applied to it", (unsigned)id);
        return 0;
    }
    n = sp_count_of(data);
    k = sp_files[i].frames;
    cap = sp_files[i].grown << 11;
    pos = (sp_files[i].sectors << 11) + 4 * k;
    memmove(data + 4 * (n + k), data + 4 * n, (size_t)((sp_files[i].sectors << 11) - 4 * n));
    for (i = 0; i < n; i++) {
        off[i] = off[i] != 0 ? off[i] + 4 * k : 0;
    }
    for (r = 0; r < sp_count; r++) {
        s32 size = sp_size(p, end), w = p[6], h = p[7];
        u8 *tcb, *tib, *q;

        if (p[0] == SP_REC_NEW && (s32)sp_u16(p + 2) == id) {
            off[n + j] = pos;
            if (pos + 64 + w / 2 * h > cap || (s32)sp_u16(p + 4) >= n ||
                !sp_tim(data, (s32)sp_u16(p + 4), &tcb, &tib)) {
                port_log("sprite packs: file 0x%X: new frame %d does not fit or has no template", (unsigned)id, j);
                return 0;
            }
            q = data + pos;
            ((u32 *)q)[0] = 0x10;
            ((u32 *)q)[1] = 8;
            *(u32 *)(q + 8) = 12 + 32; /* the CLUT block: length, the template's x and y, 16 x 1, the colours */
            memcpy(q + 12, tcb + 4, 4);
            ((u16 *)(q + 16))[0] = 16;
            ((u16 *)(q + 16))[1] = 1;
            memcpy(q + 20, p + 8, 32);
            *(u32 *)(q + 52) = (u32)(12 + w / 2 * h); /* the image block: length, x, y, width in 16-bit words, h */
            memcpy(q + 56, tib + 4, 4);
            ((u16 *)(q + 60))[0] = (u16)(w / 4);
            ((u16 *)(q + 60))[1] = (u16)h;
            sp_pixels(q + 64, p + 40, w, h);
            pos += 64 + w / 2 * h;
            j++;
        }
        p += size;
    }
    return 1;
}

void port_sprite_packs_apply(s32 id, u8 *data, int kaili) {
    const u8 *p, *end;
    u32 r;
    s32 n;

    port_sprite_packs_patch();
    if (sp_state != 1 || data == NULL || ((sp_flags & SP_KAILI) && !kaili) || !sp_grow(data, id)) {
        return;
    }
    n = sp_count_of(data);
    end = sp_pack + sp_len;
    for (p = sp_pack + 16, r = 0; r < sp_count; r++) {
        s32 size = sp_size(p, end);
        u8 *cb, *ib;

        if ((s32)sp_u16(p + 2) != id) {
            p += size;
            continue;
        }
        if (p[0] == SP_REC_PAINT) {
            s32 f = (s32)sp_u16(p + 4), w = p[6], h = p[7];

            if (f < n && sp_tim(data, f, &cb, &ib) && (s32)sp_u16(ib + 8) * 4 == w && (s32)sp_u16(ib + 10) == h) {
                sp_pixels(ib + 12, p + 40, w, h);
                memcpy(cb + 12, p + 8, 32);
            }
        } else if (p[0] == SP_REC_ENTRY) {
            s32 sc = (s32)sp_u16(p + 4), e = (s32)sp_u16(p + 6), f = (s32)sp_u16(p + 8);

            if (sc < n && e < 256 && f < n && sp_tim(data, f, &cb, &ib)) {
                s32 *s = (s32 *)sp_sub(data, sc) + 4 * e;

                s[1] = f;
                s[2] = (s16)sp_u16(p + 10);
                s[3] = (s16)sp_u16(p + 12);
            }
        }
        p += size;
    }
}
