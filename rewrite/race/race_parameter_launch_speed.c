/* GT PSP EBOOT 0x000D0E24 - race_parameter_launch_speed. */
#include "race.h"

u32 race_parameter_launch_speed(const RaceParameterHandle *h, u32 index)
{
    return GT_LOAD_P(RaceParameter, h->data)->launch_speed[index];
}
