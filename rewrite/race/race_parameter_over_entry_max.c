/* GT PSP EBOOT 0x000D1DF8 - race_parameter_over_entry_max. */
#include "race.h"

u32 race_parameter_over_entry_max(const RaceParameterHandle *h)
{
    const RaceParameter *rp = GT_LOAD_P(RaceParameter, h->data);
    u32 over = (u32)be16_load(rp->over_entry_max) + (race_parameter_with_ghost(h) != 0u ? 1u : 0u);
    u32 racers = race_parameter_racers_max(h);
    if (over < racers || race_parameter_online_on(h) == 0u)
        over = racers;
    return over;
}
