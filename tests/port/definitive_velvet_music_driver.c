/* tests/port/definitive_velvet_music.py's driver for port/game/definitive_velvet_music.c: BGM031's header file (argv[1], as
 * the disc has it, in the 40 KB buffer sound_update_loading copies it to) goes through the hooks the way the game calls
 * them. Prints the buffer's SEP and tone edits for the Python side to check, and "ok name" / "FAIL name" lines.
 *
 * The piano is read from the disc by port/game/definitive_bank_sample.c, linked in: the disc image is argv[3] and the
 * file table (one "lba sectors" line per file id) argv[4]. argv[5] gets BOSS02's guitar sample, the Adventure score's. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "common.h"

#include "psyq/libsnd.h"
#include "sound.h"

#include "psxstack/spu.h"

SoundBank bank_33 = { 0x2DF, 0x2DE, 0x2DE0000, 0x2DF0000, { 0x2DE0001, 0 } };
SoundBank bank_35 = { 0x473, 0x471, 0x4710000, 0x4730000, { 0 } }; /* BOSS01 (the Python side checks it) */
SoundBank bank_36 = { 0x560, 0x55F, 0x55F0000, 0x5600000, { 0 } }; /* BOSS02 */
SoundBank bank_5;
SoundBank *sound_banks[72];

/* The disc, as psxstack's runtime reads it: MODE2/2352 sectors, the user data after 24 bytes. */
static FILE *disc;
static u32 ft_lba[4096];
static s32 ft_sectors[4096];
static int disc_reads;
int port_disc_read_user(unsigned lba, void *out) {
    unsigned char sector[2352];

    disc_reads++;
    if (fseek(disc, (long)lba * 2352, SEEK_SET) != 0 || fread(sector, 1, 2352, disc) != 2352) {
        return 0;
    }
    memcpy(out, sector + 24, 2048);
    return 1;
}
u32 filetable_get_lba(s32 id) {
    return id >= 0 && id < 4096 ? ft_lba[id] : 0;
}
s32 filetable_get_sectors(s32 id) {
    return id >= 0 && id < 4096 ? ft_sectors[id] : 0;
}
u8 *dw3_bank_sample(s32 bank, int vag, u32 *size);

static int depth_calls, depth_last = -1;
void SsUtSetReverbDepth(short l, short r) {
    (void)r;
    depth_calls++;
    depth_last = l;
}
void port_log(const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    printf("log: ");
    vprintf(fmt, ap);
    printf("\n");
    va_end(ap);
}

static uint32_t xfer;
static unsigned char spu_ram[SPU_RAM_SIZE];
void spu_write16(uint32_t offset, uint16_t value) {
    if (offset == 0x1A6) {
        xfer = (uint32_t)value * 8;
    }
}
void spu_dma_write(const uint16_t *data, uint32_t halfwords) {
    memcpy(spu_ram + xfer, data, halfwords * 2);
    xfer += halfwords * 2;
}

SoundBank *dw3_velvet_sound_bank(s32 id);
void dw3_velvet_sound_header(s32 id, s32 *buffer);
void dw3_velvet_sound_body(s32 id, s32 *buffer, s32 spu_addr);
void dw3_velvet_sound_music(s32 id);
void dw3_velvet_sound_stopped(s32 id);
void dw3_velvet_sound_silenced(void);
void dw3_velvet_music(s32 *music, s32 *sound);

static int failures;
static void check(const char *name, int ok) {
    if (!ok) {
        failures++;
    }
    printf("%s %s\n", ok ? "ok" : "FAIL", name);
}

static s32 buffer[0xA000 / 4];
static s32 other[0xA000 / 4];

int main(int argc, char **argv) {
    FILE *f;
    size_t n;
    s32 music = 0x3B, sound = 0x60EC0000;
    SoundBank *b;
    s32 spu_addr = 0x49C10;
    int i;

    if (argc < 6 || (disc = fopen(argv[3], "rb")) == NULL || (f = fopen(argv[4], "r")) == NULL) {
        return 2;
    }
    for (i = 0; i < 4096 && fscanf(f, "%u %d", &ft_lba[i], &ft_sectors[i]) == 2; i++) {
    }
    fclose(f);
    sound_banks[33] = &bank_33;
    sound_banks[35] = &bank_35;
    sound_banks[36] = &bank_36;
    sound_banks[5] = &bank_5;
    f = fopen(argv[1], "rb");
    n = fread(buffer, 1, sizeof(buffer), f);
    fclose(f);
    memcpy(other, buffer, n);

    dw3_velvet_music(&music, &sound);
    check("stage music is the room's bank", music == 72 && sound == (0x60000000 | 72 << 18));
    b = dw3_velvet_sound_bank(72);
    check("room bank is BGM031's files", b != &bank_33 && memcmp(b, &bank_33, sizeof(bank_33)) == 0);
    check("other banks are the table's", dw3_velvet_sound_bank(5) == &bank_5);

    dw3_velvet_sound_header(5, other);
    check("other banks' headers are left alone", memcmp(other, buffer, n) == 0);
    {
        s32 saved[2] = { buffer[0], buffer[1] };

        dw3_velvet_sound_header(72, buffer);
        check("sub-file table untouched", buffer[0] == saved[0] && buffer[1] == saved[1]);
        check("VAB magic kept", memcmp((char *)buffer + buffer[0], "pBAV", 4) == 0);
        check("SEP magic", memcmp((char *)buffer + buffer[1], "pQES", 4) == 0);
    }
    /* the VAB header up to the SEP is only edited in the tone records, never past them */
    f = fopen(argv[2], "wb");
    fwrite(buffer, 1, sizeof(buffer), f);
    fclose(f);

    /* the piano goes where the VAB's size table puts vag 14 */
    dw3_velvet_sound_body(5, other, spu_addr);
    check("other banks get no piano", xfer == 0);
    dw3_velvet_sound_body(72, buffer, spu_addr);
    i = disc_reads;
    dw3_velvet_sound_body(72, buffer, spu_addr);
    check("the piano is read from the disc once", i > 0 && disc_reads == i);
    {
        u32 n = 0;
        u8 *guitar = dw3_bank_sample(36, 8, &n);

        check("BOSS02's guitar reads", guitar != NULL && n > 0);
        check("no bank past the table", dw3_bank_sample(72, 8, &n) == NULL && dw3_bank_sample(0, 8, &n) == NULL);
        f = fopen(argv[5], "wb");
        if (guitar != NULL) {
            fwrite(guitar, 1, n, f);
        }
        fclose(f);
    }
    f = fopen(argv[2], "ab");
    fwrite(&xfer, 4, 1, f);
    fwrite(spu_ram, 1, SPU_RAM_SIZE, f);
    fclose(f);

    dw3_velvet_sound_music(72);
    check("room music leaves the depth to its score", depth_calls == 0);
    dw3_velvet_sound_music(33);
    i = depth_calls;
    check("other music puts the reverb depth back", i == 1 && depth_last == 0);
    dw3_velvet_sound_silenced();
    check("silence after that does nothing more", depth_calls == 1);
    dw3_velvet_sound_music(72);
    dw3_velvet_sound_stopped(33);
    check("another bank's stop does not touch it", depth_calls == 1);
    dw3_velvet_sound_stopped(72);
    check("the room's stop puts it back", depth_calls == 2);
    dw3_velvet_sound_music(72);
    dw3_velvet_sound_silenced();
    check("stop-all puts it back", depth_calls == 3);
    return failures ? 1 : 0;
}
