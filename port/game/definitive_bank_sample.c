/* One instrument sample of a disc sound bank, read from the player's disc when the game runs.
 *
 * The Velvet Room's and the Digimon Adventure scores (definitive_velvet_music.c, definitive_adventure_music.c) borrow
 * an instrument from another bank: a piano from BOSS01, a guitar from BOSS02. The scores are built from the committed
 * MIDI arrangements, but the samples are the game's own data, so they are not built into the binary: they are read
 * here from the disc the player brings, the first time the bank is loaded, and kept for the next.
 *
 * A bank is sound_banks[id]: its header file holds the VAB header (sub-file vab_header), whose size table gives each
 * sample's length in units of 8 bytes; its body file holds the samples back to back (sub-file vab_body). Both files are
 * read whole (a few dozen sectors) and freed. */
#include <stdlib.h>
#include <string.h>

#include "common.h"

#include "filetable.h"
#include "port_harness.h"
#include "sound.h"

extern SoundBank *sound_banks[];

static u32 bs_rd16(const u8 *p) {
    return (u32)(p[0] | p[1] << 8);
}

/* File `id` as cdload reads it: its whole sectors; *len the bytes. NULL when the disc cannot be read. */
static u8 *bs_read_file(s32 id, u32 *len) {
    s32 sectors = filetable_get_sectors(id), i;
    u32 lba = filetable_get_lba(id);
    u8 *buf;

    if (sectors <= 0 || (buf = malloc((size_t)sectors * 2048)) == NULL) {
        return NULL;
    }
    for (i = 0; i < sectors; i++) {
        if (!port_disc_read_user(lba + (u32)i, buf + i * 2048)) {
            free(buf);
            return NULL;
        }
    }
    *len = (u32)sectors * 2048;
    return buf;
}

/* Sub-file `sub` of a loaded file (cdload_get_subfile), checked against its length; its offset, or -1. */
static s32 bs_subfile(const u8 *file, u32 len, s32 sub) {
    u32 index = (u32)sub & 0xFFFF, off;

    if (4 * index + 4 > len) {
        return -1;
    }
    off = (u32)(file[4 * index] | file[4 * index + 1] << 8 | file[4 * index + 2] << 16 | (u32)file[4 * index + 3] << 24);
    return off < len ? (s32)off : -1;
}

u8 *dw3_bank_sample(s32 bank, int vag, u32 *size) {
    const SoundBank *b = bank > 0 && bank < 72 ? sound_banks[bank] : NULL;
    u8 *head = NULL, *body = NULL, *out = NULL;
    u32 head_len, body_len, start = 0, n;
    s32 vh, vb;
    int i;

    if (b == NULL || vag <= 0 || vag > 255 || (head = bs_read_file(b->header_file, &head_len)) == NULL) {
        return NULL;
    }
    vh = bs_subfile(head, head_len, b->vab_header);
    if (vh < 0 || (u32)vh + 0x20 + 0x800 > head_len || memcmp(head + vh, "pBAV", 4) != 0) {
        goto done;
    }
    {
        u32 sizes = (u32)vh + 0x20 + 0x800 + 0x200 * bs_rd16(head + vh + 0x12);

        if (sizes + 2 * 256 > head_len) {
            goto done;
        }
        for (i = 0; i < vag; i++) {
            start += bs_rd16(head + sizes + 2 * i) * 8;
        }
        n = bs_rd16(head + sizes + 2 * vag) * 8;
    }
    if (n == 0 || (body = bs_read_file(b->body_file, &body_len)) == NULL) {
        goto done;
    }
    vb = bs_subfile(body, body_len, b->vab_body);
    if (vb < 0 || (u32)vb + start + n > body_len || (out = malloc(n)) == NULL) {
        goto done;
    }
    memcpy(out, body + vb + start, n);
    *size = n;
done:
    free(body);
    free(head);
    return out;
}
