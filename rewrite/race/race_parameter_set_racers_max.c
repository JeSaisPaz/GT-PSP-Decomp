/* GT PSP EBOOT 0x000D1A70 - race_parameter_set_racers_max. */
#include "race.h"

void race_parameter_set_racers_max(RaceParameterHandle *h, u32 value)
{
    if (value > 4u) value = 4u;
    GT_LOAD_P(RaceParameter, h->data)->racers_max = be16_store((u16)value);
}
