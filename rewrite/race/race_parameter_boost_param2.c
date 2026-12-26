/* GT PSP EBOOT 0x000D0F2C - race_parameter_boost_param2. */
#include "race.h"

u32 race_parameter_boost_param2(const RaceParameterHandle *h, u32 side)
{
    if (side == 1u)
        return GT_LOAD_P(RaceParameter, h->data)->boost_b[2];
    return GT_LOAD_P(RaceParameter, h->data)->boost_a[2];
}
