/* GT PSP EBOOT 0x000D0CC4 - race_parameter_set_penalty_level. */
#include "race.h"

void race_parameter_set_penalty_level(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->penalty_level = (s8)(value & 0xFFu);
}
