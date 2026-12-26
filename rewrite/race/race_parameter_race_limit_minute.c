/* GT PSP EBOOT 0x000D1D88 - race_parameter_race_limit_minute. */
#include "race.h"

u32 race_parameter_race_limit_minute(const RaceParameterHandle *h)
{
    return be16_load(GT_LOAD_P(RaceParameter, h->data)->race_limit_minute);
}
