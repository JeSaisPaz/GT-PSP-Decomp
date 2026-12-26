/* GT PSP EBOOT 0x000D19A0 - race_parameter_set_launch_position. */
#include "race.h"

void race_parameter_set_launch_position(RaceParameterHandle *h, u32 index, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->launch_position[index] = be16_store((u16)value);
}
