/* The gyms' guide: the trainer's question, and a short guide to the Definitive Edition's combat.
 *
 * A gym's trainer ends its talk by setting flag 0x94xx, which sends the game to STGTRAIN (gamestate_set_flag). With the
 * definitive edition on, def_gym_ask takes that flag instead and the field's next idle frame asks first: Train (the
 * training the flag would have opened, the same trainer's), Guide or Leave. One hook serves the fourteen trainers.
 *
 * The guide opens on its list of topics, a checklist: a topic is ticked once every one of its pages has been on the
 * screen, and ticking it pays DEF_GYM_TOPIC_BITS, once per save (the expansion save's "gym" section). A topic is read
 * on its own: left/right (or the confirm button) turn its pages, the back button returns to the list, and nothing jumps
 * to another topic, so the tick means the topic was read (owner, 2026-11-30). The pages are written for a player who
 * never played the game: one idea a page, the game's own words (Strength, Spirit,
 * Poisoned!, Frozen!), the pictures the game draws for them inline (the class and element glyphs, 01 23..01 36), and
 * no small numbers.
 *
 * The screen is a field overlay drawn as the Guide's (definitive_quest_screen.c): polygon panels in the game's window
 * blue, the 14-pixel font in message windows only this file runs, fieldstg_stage.event_running held while it is up.
 * Off in a replay script (def_on). DW3_GYM_CHECK logs every page wider than its panel. The checklist is saved by
 * definitive_gym_save.c. */
#include <stdlib.h>

#include "common.h"

#include "fieldstg.h"
#include "gamestate.h"
#include "gfx.h"
#include "heap.h"
#include "message.h"
#include "pad.h"
#include "psyq/libgpu.h"
#include "sound.h"

#include "psxstack/savestate.h"

#include "definitive.h"
#include "port_runtime.h"

extern const unsigned char def_str_GymAsk[], def_str_GymTrain[], def_str_GymGuide[], def_str_GymBye[],
    def_str_GymTitle[], def_str_GymKeys[], def_str_GymKeysList[], def_str_GymSlash[], def_str_GymListHint[],
    def_str_GymRead[], def_str_GymReward[], def_str_GymPaid[];
extern const unsigned char def_str_GymT0[], def_str_GymT0P0[], def_str_GymT0P1[], def_str_GymT0P2[];
extern const unsigned char def_str_GymT1[], def_str_GymT1P0[], def_str_GymT1P1[];
extern const unsigned char def_str_GymT2[], def_str_GymT2P0[], def_str_GymT2P1[];
extern const unsigned char def_str_GymT3[], def_str_GymT3P0[], def_str_GymT3P1[];
extern const unsigned char def_str_GymT4[], def_str_GymT4P0[], def_str_GymT4P1[];
extern const unsigned char def_str_GymT5[], def_str_GymT5P0[], def_str_GymT5P1[], def_str_GymT5P2[], def_str_GymT5P3[];
extern const unsigned char def_str_GymT6[], def_str_GymT6P0[], def_str_GymT6P1[];
extern const unsigned char def_str_GymT7[], def_str_GymT7P0[];
extern const unsigned char def_str_GymT8[], def_str_GymT8P0[], def_str_GymT8P1[];

#define GG_PAGES 4
typedef struct GymTopic {
    const unsigned char *title;
    const unsigned char *pages[GG_PAGES]; /* NULL past the last */
} GymTopic;

/* The order the owner asked for (2026-11-30): the systems first (weakness, One More), then the two kinds of damage,
 * affinity, Speed, Wisdom; the special enemies and the buffs close it. A topic's index is its bit in the save: append,
 * never reorder. */
static const GymTopic gg_topics[] = {
    { def_str_GymT0, { def_str_GymT0P0, def_str_GymT0P1, def_str_GymT0P2, NULL } },              /* weakness, ONE MORE! */
    { def_str_GymT1, { def_str_GymT1P0, def_str_GymT1P1, NULL, NULL } },                         /* physical damage */
    { def_str_GymT2, { def_str_GymT2P0, def_str_GymT2P1, NULL, NULL } },                         /* magic damage */
    { def_str_GymT3, { def_str_GymT3P0, def_str_GymT3P1, NULL, NULL } },                         /* affinity (the old "tolerance": owner, 2026-11-30) */
    { def_str_GymT4, { def_str_GymT4P0, def_str_GymT4P1, NULL, NULL } },                         /* Speed */
    { def_str_GymT5, { def_str_GymT5P0, def_str_GymT5P1, def_str_GymT5P2, def_str_GymT5P3 } }, /* Wisdom, status */
    { def_str_GymT6, { def_str_GymT6P0, def_str_GymT6P1, NULL, NULL } },                         /* special enemies */
    { def_str_GymT7, { def_str_GymT7P0, NULL, NULL, NULL } },                                    /* buffs, debuffs */
    { def_str_GymT8, { def_str_GymT8P0, def_str_GymT8P1, NULL, NULL } },                         /* tempered by fire */
};
#define GG_TOPICS ((s32)(sizeof(gg_topics) / sizeof(gg_topics[0])))

/* The layout (320x240): the title bar, then the list (its rows, the checklist's rule) or the topic (its band, the
 * page), the keys; the question is one panel over the field. */
#define GG_LAYER 0x1002 /* the field's window layer (the field menu's) */
#define GG_LINE 14      /* the 14-pixel font's pitch */
#define GG_TITLE_H 23
#define GG_TEXT_X 12
#define GG_ROW_X 24     /* a list row's name, clear of the cursor */
#define GG_W 316        /* the panels' width, at x 2 */
#define GG_RIGHT_X 306  /* a right-aligned text's right end */
#define GG_LIST_Y 25
#define GG_LIST_H 136
#define GG_INFO_Y 163
#define GG_INFO_H 43
#define GG_TOPIC_Y 25
#define GG_TOPIC_H 22
#define GG_PAGE_Y 49
#define GG_PAGE_H 157
#define GG_PAGE_LINES 9
#define GG_HINT_Y 208
#define GG_ASK_Y 148    /* the question's panel */
#define GG_ASK_H 88
#define GG_ASK_ROW (GG_ASK_Y + 26)
#define GG_ASK_X 34
#define GG_ASKS 3

#define GG_PAL_TEXT 0
#define GG_PAL_HOT 3  /* the row under the cursor, a reward still to earn (the bestiary's orange) */
#define GG_PAL_GOOD 4 /* a topic read, the reward paid (its green) */

#define GG_SND_MOVE 0x8004513E
#define GG_SND_OK 0x8004503C
#define GG_SND_BACK 0x800450BD
#define GG_MONEY_MAX 9999999 /* gamestate_data.money's ceiling (gamestate_change_money) */

/* gamestate_data.progress at which fieldstg_start_battle sends every battle elsewhere (the DRI screen's rule): the
 * trainers' flag is left to the game then. */
#define GG_PROGRESS_SPECIAL 0x2B

enum { GG_ASK, GG_LIST, GG_READ };
enum { GG_ASK_TRAIN, GG_ASK_GUIDE, GG_ASK_BYE };
enum { GG_IDLE, GG_CLOSE, GG_TRAINING };

int def_gym_debug = -1; /* tests: a trainer's index (0..13) opens its question from the idle field */

static struct {
    s32 request; /* a trainer's flag was taken: the field's next idle frame opens the question */
    s32 open;
    s32 fresh;   /* the opening frame: the pad is not read (the press that ended the talk) */
    s32 trainer; /* the flag's index: STGTRAIN's menu entry */
    s32 mode;
    s32 ask;
    s32 sel;     /* the list's row */
    s32 page;
    u32 seen;    /* the open topic's pages already on the screen (bit n, page n) */
    s32 paid;    /* the open topic was ticked while open: its band says so */
    s32 action;
    MessageWindow *title, *progress, *rows[GG_TOPICS], *marks[GG_TOPICS], *info;
    MessageWindow *topic_name, *count, *text, *hint;
    MessageWindow *q, *answers[GG_ASKS];
    MessageCursor *cursor;
} gg;

static s32 gg_pages(s32 topic) {
    s32 n = 0;

    while (n < GG_PAGES && gg_topics[topic].pages[n] != NULL) {
        n++;
    }
    return n;
}

static MessageWindow *gg_window(s32 x, s32 y) {
    MessageWindow *w = message_create_window(GG_LAYER, 1, x, y);

    w->set_ot_depth(w, 1);
    return w;
}

/* An opaque rectangle; the layer draws what is added last first, so frames go before fills. */
static void gg_rect(s32 x, s32 y, s32 w, s32 h, u8 r, u8 g, u8 b) {
    GfxLayer *layer = gfx_module.funcs.get_layer(GG_LAYER);
    POLY_F4 *poly = gfx_module.funcs.get_packet();

    setPolyF4(poly);
    setRGB0(poly, r, g, b);
    poly->x0 = poly->x2 = x;
    poly->x1 = poly->x3 = x + w;
    poly->y0 = poly->y1 = y;
    poly->y2 = poly->y3 = y + h;
    addPrim(layer->get_ot_entry(layer, 2), poly);
    gfx_module.funcs.set_packet(poly + 1);
}

/* A panel in the game's window blue (owner, 2026-11-30: the Sepikmon's board, but blue): a light frame, the fill, and
 * a brighter band for a heading. */
static void gg_panel(s32 x, s32 y, s32 w, s32 h, s32 band) {
    if (band) {
        gg_rect(x + 2, y + 2, w - 4, h - 4, 24, 64, 150);
    }
    gg_rect(x + 1, y + 1, w - 2, h - 2, 10, 30, 92);
    gg_rect(x, y, w, h, 120, 160, 232);
}

/* "a/b" in the font's digits (glyph 4 is 0; a and b under 100) into `out`, placed by its right end at (x, y). */
static void gg_fraction(MessageWindow *w, u8 *out, s32 a, s32 b, s32 x, s32 y) {
    s32 n = 0, i;

    if (a >= 10) {
        out[n++] = 4 + a / 10;
    }
    out[n++] = 4 + a % 10;
    for (i = 0; def_str_GymSlash[i] != 0 && n < 6; i++) {
        out[n++] = def_str_GymSlash[i];
    }
    if (b >= 10) {
        out[n++] = 4 + b / 10;
    }
    out[n++] = 4 + b % 10;
    out[n] = 0;
    w->set_text(w, out, -1);
    w->set_pos(w, x, y);
    w->measure(w, 1);
}

static s32 gg_count_read(void) {
    s32 n = 0, t;

    for (t = 0; t < GG_TOPICS; t++) {
        n += (def_gym_read() >> t) & 1;
    }
    return n;
}

static void gg_fill(void) {
    static u8 progress[12], count[12]; /* the windows keep the pointers */
    s32 ask = gg.mode == GG_ASK, list = gg.mode == GG_LIST, read = gg.mode == GG_READ, i;

    gg.title->set_visible(gg.title, !ask);
    gg.hint->set_visible(gg.hint, !ask);
    gg.progress->set_visible(gg.progress, list);
    gg.info->set_visible(gg.info, list);
    for (i = 0; i < GG_TOPICS; i++) {
        gg.rows[i]->set_visible(gg.rows[i], list);
        gg.marks[i]->set_visible(gg.marks[i], list);
    }
    gg.topic_name->set_visible(gg.topic_name, read);
    gg.count->set_visible(gg.count, read);
    gg.text->set_visible(gg.text, read);
    gg.q->set_visible(gg.q, ask);
    for (i = 0; i < GG_ASKS; i++) {
        gg.answers[i]->set_visible(gg.answers[i], ask);
        gg.answers[i]->set_palette(gg.answers[i], i == gg.ask ? GG_PAL_HOT : GG_PAL_TEXT);
    }
    gg.cursor->show(gg.cursor, !read);
    if (ask) {
        gg.cursor->set_pos(gg.cursor, GG_ASK_X - 12, GG_ASK_ROW + gg.ask * GG_LINE);
        return;
    }
    if (list) {
        for (i = 0; i < GG_TOPICS; i++) {
            s32 done = (def_gym_read() >> i) & 1;

            gg.rows[i]->set_palette(gg.rows[i], i == gg.sel ? GG_PAL_HOT : GG_PAL_TEXT);
            gg.marks[i]->set_text(gg.marks[i], (u8 *)(done ? def_str_GymRead : def_str_GymReward), -1);
            gg.marks[i]->set_palette(gg.marks[i], done ? GG_PAL_GOOD : GG_PAL_HOT);
            gg.marks[i]->set_pos(gg.marks[i], GG_RIGHT_X, GG_LIST_Y + 5 + i * GG_LINE);
            gg.marks[i]->measure(gg.marks[i], 1);
        }
        gg_fraction(gg.progress, progress, gg_count_read(), GG_TOPICS, GG_RIGHT_X + 6, 5);
        gg.hint->set_text(gg.hint, (u8 *)def_str_GymKeysList, -1);
        gg.cursor->set_pos(gg.cursor, GG_ROW_X - 12, GG_LIST_Y + 5 + gg.sel * GG_LINE);
        return;
    }
    gg.topic_name->set_text(gg.topic_name, (u8 *)(gg.paid ? def_str_GymPaid : gg_topics[gg.sel].title), -1);
    gg.topic_name->set_palette(gg.topic_name, gg.paid ? GG_PAL_GOOD : GG_PAL_HOT);
    gg.text->set_text(gg.text, (u8 *)gg_topics[gg.sel].pages[gg.page], -1);
    gg.hint->set_text(gg.hint, (u8 *)def_str_GymKeys, -1);
    gg_fraction(gg.count, count, gg.page + 1, gg_pages(gg.sel), GG_RIGHT_X, GG_TOPIC_Y + 4);
}

/* The page on the screen is seen; once all of the topic's are, the topic is ticked and its Bits paid, once a save. */
static void gg_see_page(void) {
    s32 all = (1 << gg_pages(gg.sel)) - 1;

    gg.seen |= 1u << gg.page;
    if ((gg.seen & all) != (u32)all || (def_gym_read() >> gg.sel) & 1) {
        return;
    }
    def_gym_mark(gg.sel);
    gg.paid = 1;
    gamestate_data.money = gamestate_data.money + DEF_GYM_TOPIC_BITS > GG_MONEY_MAX ? GG_MONEY_MAX
                                                                                    : gamestate_data.money + DEF_GYM_TOPIC_BITS;
    sound_module.play(GG_SND_OK);
    port_log("gym: topic %d read: +%d Bits (%d of %d read)", (int)gg.sel, DEF_GYM_TOPIC_BITS, (int)gg_count_read(),
             (int)GG_TOPICS);
}

/* DW3_GYM_CHECK: every page measured in the screen's own window, a line logged for one wider than the panel (the
 * pages are broken by hand in tools/text_override). */
static void gg_check(void) {
    s32 room = GG_W - 2 * (GG_TEXT_X - 2);
    s32 wide = 0, pages = 0, t, p;

    for (t = 0; t < GG_TOPICS; t++) {
        for (p = 0; p < gg_pages(t); p++, pages++) {
            gg.text->set_text(gg.text, (u8 *)gg_topics[t].pages[p], -1);
            gg.text->measure(gg.text, 0);
            if (gg.text->measured_width > room) {
                wide++;
                port_log("gym: topic %d page %d is %d pixels wide, the panel holds %d", (int)t, (int)p,
                         (int)gg.text->measured_width, (int)room);
            }
        }
    }
    port_log("gym: %d pages measured, %d too wide", (int)pages, (int)wide);
}

static void gg_open(void) {
    s32 i;

    gg.title = gg_window(8, 5);
    gg.title->set_text(gg.title, (u8 *)def_str_GymTitle, -1);
    gg.progress = gg_window(GG_RIGHT_X, 5);
    for (i = 0; i < GG_TOPICS; i++) {
        gg.rows[i] = gg_window(GG_ROW_X, GG_LIST_Y + 5 + i * GG_LINE);
        gg.rows[i]->set_text(gg.rows[i], (u8 *)gg_topics[i].title, -1);
        gg.marks[i] = gg_window(GG_RIGHT_X, GG_LIST_Y + 5 + i * GG_LINE);
    }
    gg.info = gg_window(GG_TEXT_X, GG_INFO_Y + 6);
    gg.info->set_page_lines(gg.info, 3);
    gg.info->set_text(gg.info, (u8 *)def_str_GymListHint, -1);
    gg.topic_name = gg_window(GG_TEXT_X, GG_TOPIC_Y + 4);
    gg.count = gg_window(GG_RIGHT_X, GG_TOPIC_Y + 4);
    gg.text = gg_window(GG_TEXT_X, GG_PAGE_Y + 6);
    gg.text->set_page_lines(gg.text, GG_PAGE_LINES);
    gg.hint = gg_window(8, GG_HINT_Y + 2);
    gg.hint->set_page_lines(gg.hint, 2);
    gg.q = gg_window(GG_TEXT_X, GG_ASK_Y + 6);
    gg.q->set_text(gg.q, (u8 *)def_str_GymAsk, -1);
    for (i = 0; i < GG_ASKS; i++) {
        gg.answers[i] = gg_window(GG_ASK_X, GG_ASK_ROW + i * GG_LINE);
    }
    gg.answers[GG_ASK_TRAIN]->set_text(gg.answers[GG_ASK_TRAIN], (u8 *)def_str_GymTrain, -1);
    gg.answers[GG_ASK_GUIDE]->set_text(gg.answers[GG_ASK_GUIDE], (u8 *)def_str_GymGuide, -1);
    gg.answers[GG_ASK_BYE]->set_text(gg.answers[GG_ASK_BYE], (u8 *)def_str_GymBye, -1);
    gg.cursor = message_create_cursor(GG_LAYER, 1, 0, 0);
    gg.open = 1;
    gg.fresh = 1;
    gg.request = 0;
    gg.mode = GG_ASK;
    gg.ask = GG_ASK_TRAIN;
    gg.sel = 0;
    if (getenv("DW3_GYM_CHECK") != NULL) {
        gg_check();
    }
    gg_fill();
    port_log("gym: frame %ld: trainer %d's question on map 0x%X (%d of %d topics read)", port_frames, (int)gg.trainer,
             gamestate_data.funcs.get_map(), (int)gg_count_read(), (int)GG_TOPICS);
}

/* Every window of the screen, for the loops that run and stop them. */
static s32 gg_windows(MessageWindow ***all) {
    s32 n = 0, i;

    all[n++] = &gg.title;
    all[n++] = &gg.progress;
    for (i = 0; i < GG_TOPICS; i++) {
        all[n++] = &gg.rows[i];
        all[n++] = &gg.marks[i];
    }
    all[n++] = &gg.info;
    all[n++] = &gg.topic_name;
    all[n++] = &gg.count;
    all[n++] = &gg.text;
    all[n++] = &gg.hint;
    all[n++] = &gg.q;
    for (i = 0; i < GG_ASKS; i++) {
        all[n++] = &gg.answers[i];
    }
    return n;
}
#define GG_WINDOWS (8 + 2 * GG_TOPICS + GG_ASKS)

static void gg_close(void) {
    MessageWindow **all[GG_WINDOWS];
    s32 n = gg_windows(all), i;

    for (i = 0; i < n; i++) {
        heap_objects.stop((Object *)*all[i]);
        *all[i] = NULL;
    }
    heap_objects.stop((Object *)gg.cursor);
    gg.cursor = NULL;
    gg.open = 0;
    gg.request = 0;
}

/* The windows belong to no object's data block, so nothing runs them but this (as on the Guide's screen). */
static void gg_run_windows(void) {
    MessageWindow **all[GG_WINDOWS];
    s32 n = gg_windows(all), i;

    for (i = 0; i < n; i++) {
        heap_objects.try_run((Object *)*all[i]);
    }
    heap_objects.try_run((Object *)gg.cursor);
}

static void gg_draw(void) {
    if (gg.mode == GG_ASK) {
        gg_panel(2, GG_ASK_Y, GG_W, GG_ASK_H, 0);
        return;
    }
    gg_panel(0, 0, 320, GG_TITLE_H, 0);
    if (gg.mode == GG_LIST) {
        gg_panel(2, GG_LIST_Y, GG_W, GG_LIST_H, 0);
        gg_panel(2, GG_INFO_Y, GG_W, GG_INFO_H, 0);
    } else {
        gg_panel(2, GG_TOPIC_Y, GG_W, GG_TOPIC_H, 1);
        gg_panel(2, GG_PAGE_Y, GG_W, GG_PAGE_H, 0);
    }
    gg_panel(0, GG_HINT_Y, 320, 240 - GG_HINT_Y, 0);
}

static void gg_ask_input(void) {
    s32 ask = gg.ask;

    if (PAD_PRESSED(4) || PAD_REPEAT(4)) {
        ask = (ask + GG_ASKS - 1) % GG_ASKS;
    } else if (PAD_PRESSED(6) || PAD_REPEAT(6)) {
        ask = (ask + 1) % GG_ASKS;
    } else if (PAD_PRESSED(13)) {
        sound_module.play(GG_SND_OK);
        if (gg.ask == GG_ASK_TRAIN) {
            gg.action = GG_TRAINING;
        } else if (gg.ask == GG_ASK_GUIDE) {
            gg.mode = GG_LIST;
            gg_fill();
        } else {
            gg.action = GG_CLOSE;
        }
        return;
    } else if (PAD_PRESSED(12) || PAD_PRESSED(14)) {
        sound_module.play(GG_SND_BACK);
        gg.action = GG_CLOSE;
        return;
    }
    if (ask != gg.ask) {
        gg.ask = ask;
        sound_module.play(GG_SND_MOVE);
        gg_fill();
    }
}

static void gg_list_input(void) {
    s32 sel = gg.sel;

    if (PAD_PRESSED(4) || PAD_REPEAT(4)) {
        sel = (sel + GG_TOPICS - 1) % GG_TOPICS;
    } else if (PAD_PRESSED(6) || PAD_REPEAT(6)) {
        sel = (sel + 1) % GG_TOPICS;
    } else if (PAD_PRESSED(13)) {
        sound_module.play(GG_SND_OK);
        gg.mode = GG_READ;
        gg.page = 0;
        gg.seen = 0;
        gg.paid = 0;
        gg_see_page();
        gg_fill();
        return;
    } else if (PAD_PRESSED(12) || PAD_PRESSED(14)) {
        sound_module.play(GG_SND_BACK);
        gg.mode = GG_ASK; /* the question again: the player may still train */
        gg_fill();
        return;
    }
    if (sel != gg.sel) {
        gg.sel = sel;
        sound_module.play(GG_SND_MOVE);
        gg_fill();
    }
}

static void gg_read_input(void) {
    s32 page = gg.page;

    if (PAD_PRESSED(7) || PAD_REPEAT(7)) {
        if (page > 0) {
            page--;
        }
    } else if (PAD_PRESSED(5) || PAD_REPEAT(5)) {
        if (page + 1 < gg_pages(gg.sel)) {
            page++;
        }
    } else if (PAD_PRESSED(13)) {
        if (page + 1 < gg_pages(gg.sel)) {
            page++;
        } else { /* the last page: back to the list, its tick there */
            sound_module.play(GG_SND_OK);
            gg.mode = GG_LIST;
            gg_fill();
            return;
        }
    } else if (PAD_PRESSED(12) || PAD_PRESSED(14)) {
        sound_module.play(GG_SND_BACK);
        gg.mode = GG_LIST;
        gg_fill();
        return;
    }
    if (page != gg.page) {
        gg.page = page;
        sound_module.play(GG_SND_MOVE);
        gg_see_page();
        gg_fill();
    }
}

int def_gym_ask(s32 trainer) {
    if (!def_on() || gg.open || gg.request || gamestate_data.progress == GG_PROGRESS_SPECIAL) {
        return 0;
    }
    gg.trainer = trainer;
    gg.request = 1;
    fieldstg_stage.event_running = 1; /* frozen from this frame on, as the screen will hold it */
    port_log("gym: trainer %d's flag taken: the question first", (int)trainer);
    return 1;
}

int def_gym_frame(void) {
    s32 action;

    if (!def_on()) {
        return 0;
    }
    if (!gg.open) {
        if (def_gym_debug >= 0 && !fieldstg_stage.event_running && !fieldstg_stage.menu_open &&
            !fieldstg_stage.battle_starting) {
            s32 trainer = def_gym_debug;

            def_gym_debug = -1;
            def_gym_ask(trainer);
        }
        if (!gg.request) {
            return 0;
        }
        gg_open();
    }
    fieldstg_stage.event_running = 1;
    gg.action = GG_IDLE;
    if (gg.fresh) {
        gg.fresh = 0;
    } else if (gg.mode == GG_ASK) {
        gg_ask_input();
    } else if (gg.mode == GG_LIST) {
        gg_list_input();
    } else {
        gg_read_input();
    }
    if (gg.action == GG_IDLE) {
        gg_run_windows();
        gg_draw();
        return 1;
    }
    action = gg.action;
    gg.action = GG_IDLE;
    gg_close();
    fieldstg_stage.event_running = 0;
    if (action == GG_TRAINING) {
        port_log("gym: frame %ld: trainer %d's training", port_frames, (int)gg.trainer);
        fieldstg_goto_map(0xA00, gg.trainer, 0, 0, 0); /* what the flag does in gamestate_set_flag: STGTRAIN */
    }
    return 1;
}

void def_gym_savestate(struct PortState *s) {
    PORT_STATE_VAR(s, gg);
    PORT_STATE_VAR(s, def_gym_debug);
}
