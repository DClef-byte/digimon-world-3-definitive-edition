/* What definitive.c calls outside the units tests/port/definitive_buffs.py links: the gym's and the map banner's save
 * state hooks (definitive_gym_guide.c, definitive_map_banner.c) and STFGTREP's knocked-out flag (port side). The buffs
 * test reaches none of them. */
#include "definitive.h"

void def_gym_savestate(struct PortState *s) {
    (void)s;
}

void def_map_banner_savestate(struct PortState *s) {
    (void)s;
}

void port_party_xp_knocked_out(int slot, int knocked_out) {
    (void)slot;
    (void)knocked_out;
}
