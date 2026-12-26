/* GT PSP EBOOT 0x000D0E4C - race_parameter_boost_param0. */
#include "race.h"

u32 race_parameter_boost_param0(const RaceParameterHandle *h, u32 side)
{
    if (side == 1u)
        return GT_LOAD_P(RaceParameter, h->data)->boost_b[0];
    return GT_LOAD_P(RaceParameter, h->data)->boost_a[0];
}
