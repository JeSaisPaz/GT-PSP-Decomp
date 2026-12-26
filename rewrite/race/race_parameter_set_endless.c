/* GT PSP EBOOT 0x000D0C60 - race_parameter_set_endless. */
#include "race.h"

void race_parameter_set_endless(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->endless = (s8)(value & 0xFFu);
}
