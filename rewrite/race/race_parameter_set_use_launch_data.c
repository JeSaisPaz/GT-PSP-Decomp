/* GT PSP EBOOT 0x000D0E18 - race_parameter_set_use_launch_data. */
#include "race.h"

void race_parameter_set_use_launch_data(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->use_launch_data = (u8)(value & 0xFFu);
}
