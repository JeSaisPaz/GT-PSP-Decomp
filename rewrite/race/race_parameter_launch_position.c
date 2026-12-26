/* GT PSP EBOOT 0x000D21C4 - race_parameter_launch_position. */
#include "race.h"

s32 race_parameter_launch_position(const RaceParameterHandle *h, u32 index)
{
    return (s16)be16_load(GT_LOAD_P(RaceParameter, h->data)->launch_position[index]);
}
