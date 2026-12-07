#include <stdlib.h>

#include "common.h"

#include "fightstg.h"
#include "definitive.h"

extern int def_on(void);
extern long port_frames;

/* The stages that take the themes: stage 10 (MEFT1010, the Digital Grid arena of the Bug Maze Pit). Its
 * semi-transparent walls, glows and beams used to be cut here (made opaque or hidden) for the GPU renderer's sake; the
 * renderer now blends them in the fixed-function blender at full speed, so the arena keeps all of them. */
static const int theme_stages[] = { 10 };

static const int cyber_hues[10] = { 0, 36, 72, 108, 144, 180, 216, 252, 288, 324 };
static unsigned int cyber_rng;

static int themed(int stage) {
    int i;

    for (i = 0; i < (int)(sizeof(theme_stages) / sizeof(theme_stages[0])); i++) {
        if (theme_stages[i] == stage) {
            return 1;
        }
    }
    return 0;
}

void def_stage_lite_model(int stage, const void *model) {
    const char *env;
    int idx;

    if (!def_on() || !port_mod_cyber_arenas || !themed(stage) || model == NULL) {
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
