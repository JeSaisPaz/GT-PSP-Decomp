/* GT PSP EBOOT 0x000D0CAC - race_parameter_set_online_on. */
#include "race.h"

void race_parameter_set_online_on(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->online_on = (s8)(value & 0xFFu);
}
