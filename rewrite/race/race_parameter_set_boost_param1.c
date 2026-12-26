/* GT PSP EBOOT 0x000D0EE4 - race_parameter_set_boost_param1. */
#include "race.h"

void race_parameter_set_boost_param1(RaceParameterHandle *h, u32 side, u32 value)
{
    if (side == 1u)
        GT_LOAD_P(RaceParameter, h->data)->boost_b[1] = (u8)(value & 0xFFu);
    else
        GT_LOAD_P(RaceParameter, h->data)->boost_a[1] = (u8)(value & 0xFFu);
}
