/* GT PSP EBOOT 0x000D1910 - race_parameter_complete_laps. */
#include "race.h"

u32 race_parameter_complete_laps(const RaceParameterHandle *h)
{
    const RaceParameter *rp = GT_LOAD_P(RaceParameter, h->data);
    if ((s16)be16_load(rp->complete_type) != 0)
        return 0;
    return be16_load(rp->race_limit_laps);
}
