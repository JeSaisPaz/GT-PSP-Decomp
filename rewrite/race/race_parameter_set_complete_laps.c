/* GT PSP EBOOT 0x000D1A34 - race_parameter_set_complete_laps. */
#include "race.h"

void race_parameter_set_complete_laps(RaceParameterHandle *h, u32 value)
{
    RaceParameter *rp = GT_LOAD_P(RaceParameter, h->data);
    rp->race_limit_laps = be16_store((u16)value);
    rp->complete_type = be16_store(value == 0u ? 2u : 0u);
}
