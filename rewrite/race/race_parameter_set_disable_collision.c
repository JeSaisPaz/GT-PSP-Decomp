/* GT PSP EBOOT 0x000D0DE4 - race_parameter_set_disable_collision. */
#include "race.h"

void race_parameter_set_disable_collision(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->disable_collision = (s8)(value & 0xFFu);
}
