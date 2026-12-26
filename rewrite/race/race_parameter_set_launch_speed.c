/* GT PSP EBOOT 0x000D0E3C - race_parameter_set_launch_speed. */
#include "race.h"

void race_parameter_set_launch_speed(RaceParameterHandle *h, u32 index, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->launch_speed[index] = (u8)(value & 0xFFu);
}
