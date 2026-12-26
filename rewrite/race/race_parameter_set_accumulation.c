/* GT PSP EBOOT 0x000D0CF8 - race_parameter_set_accumulation. */
#include "race.h"

void race_parameter_set_accumulation(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->accumulation = (s8)(value & 0xFFu);
}
