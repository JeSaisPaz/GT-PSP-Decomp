/* GT PSP EBOOT 0x000D0E68 - race_parameter_set_boost_param0. */
#include "race.h"

void race_parameter_set_boost_param0(RaceParameterHandle *h, u32 side, u32 value)
{
    if (side == 1u)
        GT_LOAD_P(RaceParameter, h->data)->boost_b[0] = (u8)(value & 0xFFu);
    else
        GT_LOAD_P(RaceParameter, h->data)->boost_a[0] = (u8)(value & 0xFFu);
}
