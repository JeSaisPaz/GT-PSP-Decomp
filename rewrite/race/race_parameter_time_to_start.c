/* GT PSP EBOOT 0x000D1E70 - race_parameter_time_to_start. */
#include "race.h"

u32 race_parameter_time_to_start(const RaceParameterHandle *h)
{
    return be32_load(GT_LOAD_P(RaceParameter, h->data)->time_to_start);
}
