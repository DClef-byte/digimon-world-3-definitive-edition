#include <stdlib.h>

#include "common.h"

#include "cdload.h"
#include "fightstg.h"
#include "definitive.h"

extern int def_on(void);
extern long port_frames;

enum { LITE_KEEP, LITE_OPAQUE, LITE_HIDE };

typedef struct StageLite {
    int stage;
    int parts;
    unsigned char action[16];
} StageLite;

static const StageLite stage_lite[] = {
    /* stage 10 (MEFT1010, Bug Maze Pit): 1-6 circuit walls, 7-8 floor glow, 9 & 11-13 vertical beams, 10 floor */
    { 10, 13, { 0, LITE_OPAQUE, LITE_OPAQUE, LITE_OPAQUE, LITE_OPAQUE, LITE_OPAQUE, LITE_OPAQUE, LITE_HIDE, LITE_HIDE,
                LITE_HIDE, LITE_KEEP, LITE_HIDE, LITE_HIDE, LITE_HIDE } },
};

static const int cyber_hues[10] = { 0, 36, 72, 108, 144, 180, 216, 252, 288, 324 };
static unsigned int cyber_rng;

static const StageLite *find_stage(int stage) {
    int i;

    for (i = 0; i < (int)(sizeof(stage_lite) / sizeof(stage_lite[0])); i++) {
        if (stage_lite[i].stage == stage) {
            return &stage_lite[i];
        }
    }
    return NULL;
}

static void lite_opaque(u8 *s) {
    int quad = 0, textured = 0, lit = 0;

    while (*s != 0xFF) {
        int hi = *s >> 4, lo = *s & 0xF;
        if (hi != 0) {
            if (hi == 8) {
                quad = lo;
            } else if (hi == 9) {
                textured = lo;
            } else if (hi == 0xC) {
                lit = lo;
            } else if (hi == 0xE) {
                *s = 0xE0;
            }
            s++;
        } else if (lo == 1) {
            s += 7;
        } else if (lo >= 2 && lo <= 5) {
            s += 4;
        } else if (lo == 0) {
            do {
                int n = quad + 3;
                s++;
                s += n + (lit ? n : 0) + (textured ? n * 2 : 0);
            } while (*s == 0);
        } else {
            return;
        }
    }
}

void def_stage_lite(int stage, s32 model_file) {
    const StageLite *t;
    s32 *header;
    int i, n;

    if (!def_on() || !port_mod_cyber_arenas) {
        return;
    }
    t = find_stage(stage);
    if (t == NULL) {
        return;
    }
    header = cdload_module.get_subfile_by_id((u32)model_file);
    n = header[1];
    if (n != t->parts) {
        return;
    }
    for (i = 1; i <= n; i++) {
        s32 mesh = header[2 + 3 * (i - 1) + 1];
        u8 *file;
        u8 *faces;

        if (t->action[i] == LITE_KEEP || mesh == 0) {
            continue;
        }
        file = cdload_module.get_subfile_by_id(((u32)model_file & 0xFFFF0000u) | (u32)mesh);
        faces = cdload_module.get_subfile(2, (s32 *)file);
        if (t->action[i] == LITE_HIDE) {
            *faces = 0xFF;
        } else {
            lite_opaque(faces);
        }
    }
}

void def_stage_lite_model(int stage, const void *model) {
    const char *env;
    int idx;

    if (!def_on() || !port_mod_cyber_arenas || find_stage(stage) == NULL || model == NULL) {
        def_recolor_set_stage(NULL, 0);
        return;
    }
    env = getenv("DW3_CYBER_ARENA");
    if (env != NULL && env[0] != '\0') {
        idx = atoi(env) % 10;
        if (idx < 0) {
            idx += 10;
        }
    } else {
        cyber_rng = cyber_rng * 1664525u + 1013904223u + (unsigned int)port_frames;
        idx = (int)((cyber_rng >> 16) % 10u);
    }
    def_recolor_set_stage(model, cyber_hues[idx]);
}
