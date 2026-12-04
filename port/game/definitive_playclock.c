/* The play time a save shows, measured in real time (include/port.h def_playclock_*).
 *
 * gamestate_data.playtime_frames counts vsyncs (gfx_vsync_callback), so it runs as fast as the game does: fast-forward,
 * a slow host or a long load all move it away from the clock on the wall. That counter is left alone (the game's own
 * code and the replay scripts depend on it); this file keeps a second one, a monotonic clock that starts when a save is
 * loaded or a new game begins, and a save takes its h/m/s from it: the copy of the slot that goes to the card is
 * stamped, gamestate_data is not touched.
 *
 *   anchor:  the play time (ms) the session started from
 *   tick:    every vsync, adds the wall time since the last one, at most PLAYCLOCK_STEP_MAX_MS: a gap that long was
 *            the game standing still (the runtime's pause, a backgrounded app), not play
 *   stamp:   anchor + the ticks, written into the slot's playtime_frames / playtime[4]
 *
 * Off under a replay script (def_on is 0): there the frame count is the clock, as on the emulator. */
#include <stdint.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#include "common.h"
#include "gamestate.h"

#define PLAYCLOCK_MAX_MS (((999LL * 60 + 59) * 60 + 59) * 1000 + 999) /* 999:59:59, the game's cap */

/* Longer than any real vsync gap or blocking load step, far shorter than a pause: a pause of hours costs one second. */
#define PLAYCLOCK_STEP_MAX_MS 1000

static int anchored;
static int64_t anchor_play_ms; /* the play time the session started from */
static int64_t played_ms;      /* the ticks since then */
static int64_t last_tick_ms;   /* the wall clock at the last tick */

static int64_t wall_ms(void) {
#ifdef _WIN32
    static LARGE_INTEGER freq;
    LARGE_INTEGER now;

    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    QueryPerformanceCounter(&now);
    return (int64_t)(now.QuadPart / freq.QuadPart * 1000 + now.QuadPart % freq.QuadPart * 1000 / freq.QuadPart);
#else
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
#endif
}

/* gamestate_data's play time in ms: h/m/s and the frames (24.8, 1/60 s) not yet a second. */
static int64_t gamestate_play_ms(void) {
    int64_t s = ((int64_t)gamestate_data.playtime[0] * 60 + gamestate_data.playtime[1]) * 60 + gamestate_data.playtime[2];

    return s * 1000 + ((gamestate_data.playtime_frames >> 8) & 0xFF) * 1000 / 60;
}

void def_playclock_anchor(void) {
    if (!def_on()) {
        return;
    }
    anchor_play_ms = gamestate_play_ms();
    played_ms = 0;
    last_tick_ms = wall_ms();
    anchored = 1;
}

void def_playclock_tick(void) {
    int64_t now, d;

    if (!anchored) {
        return;
    }
    now = wall_ms();
    d = now - last_tick_ms;
    last_tick_ms = now;
    played_ms += d < 0 ? 0 : d > PLAYCLOCK_STEP_MAX_MS ? PLAYCLOCK_STEP_MAX_MS : d;
}

void def_playclock_stamp(s32 *playtime_frames, s16 *playtime) {
    int64_t ms;

    if (!def_on()) {
        return;
    }
    if (!anchored) { /* a slot nobody loaded and no new game began: start from what the game counted */
        def_playclock_anchor();
        return;
    }
    def_playclock_tick(); /* the time since the last vsync */
    ms = anchor_play_ms + played_ms;
    if (ms >= PLAYCLOCK_MAX_MS) {
        ms = PLAYCLOCK_MAX_MS;
        playtime[3] = 1;
    } else {
        playtime[3] = 0;
    }
    ms /= 1000;
    playtime[2] = (s16)(ms % 60);
    playtime[1] = (s16)(ms / 60 % 60);
    playtime[0] = (s16)(ms / 3600);
    *playtime_frames = 0;
}
