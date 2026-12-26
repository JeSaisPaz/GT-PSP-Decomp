/* GT PSP EBOOT 0x000D1DA8 - race_parameter_racers_max. */
#include "race.h"

u32 race_parameter_racers_max(const RaceParameterHandle *h)
{
    const RaceParameter *rp = GT_LOAD_P(RaceParameter, h->data);
    u32 racers = (u32)be16_load(rp->racers_max) + (race_parameter_with_ghost(h) != 0u ? 1u : 0u);
    u32 cap = (u32)be16_load(rp->racers_cap);
    return cap < racers ? cap : racers;
}
