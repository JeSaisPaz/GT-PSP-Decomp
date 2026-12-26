/* GT PSP EBOOT 0x000D1AA8 - race_parameter_set_race_limit_minute. */
#include "race.h"

void race_parameter_set_race_limit_minute(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->race_limit_minute = be16_store((u16)value);
}
