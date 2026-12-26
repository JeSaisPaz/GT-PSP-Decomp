/* GT PSP EBOOT 0x000D0EC8 - race_parameter_boost_param1. */
#include "race.h"

u32 race_parameter_boost_param1(const RaceParameterHandle *h, u32 side)
{
    if (side == 1u)
        return GT_LOAD_P(RaceParameter, h->data)->boost_b[1];
    return GT_LOAD_P(RaceParameter, h->data)->boost_a[1];
}
