/* GT PSP EBOOT 0x000D1A24 - race_parameter_set_race_type. */
#include "race.h"

void race_parameter_set_race_type(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->race_type = be16_store((u16)value);
}
