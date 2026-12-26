/* GT PSP EBOOT 0x000D1AB8 - race_parameter_set_race_limit_laps. */
#include "race.h"

void race_parameter_set_race_limit_laps(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->race_limit_laps = be16_store((u16)value);
}
