/* The gym guide's checklist, kept per slot (definitive_gym_guide.c): the expansion save's "gym" section
 * (definitive_expansion.h), the topics read, bit n for topic n. Each topic pays its Bits once, when it is ticked.
 *
 *   "gym": {"read": 37}
 */
#include "psxstack/savestate.h"

#include "../third_party/cjson/cJSON.h"
#include "definitive.h"
#include "definitive_expansion.h"

#define GYM_TOPICS_MAX 16 /* the bits a save may hold; the guide has fewer topics */

static unsigned read_mask;

unsigned def_gym_read(void) {
    return read_mask;
}

void def_gym_mark(int topic) {
    if (topic >= 0 && topic < GYM_TOPICS_MAX) {
        read_mask |= 1u << topic;
    }
}

static void reset(void) {
    read_mask = 0;
}

static void load(const cJSON *section) {
    const cJSON *v = cJSON_IsObject(section) ? cJSON_GetObjectItemCaseSensitive(section, "read") : NULL;

    read_mask = cJSON_IsNumber(v) && v->valuedouble > 0 && v->valuedouble < (double)(1u << GYM_TOPICS_MAX)
                    ? (unsigned)v->valuedouble
                    : 0;
}

static void save(cJSON *section) {
    cJSON_AddNumberToObject(section, "read", read_mask);
}

static int any(void) {
    return read_mask != 0;
}

static void savestate(struct PortState *s) {
    PORT_STATE_VAR(s, read_mask);
}

const DefExpansionSection def_gym_section = { "gym", reset, load, save, any, NULL, savestate };
