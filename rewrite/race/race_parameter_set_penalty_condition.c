/* GT PSP EBOOT 0x000D0DFC - race_parameter_set_penalty_condition. */
#include "race.h"

void race_parameter_set_penalty_condition(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->penalty_condition = (s8)(value & 0xFFu);
}
