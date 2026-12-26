/* GT PSP EBOOT 0x000D1988 - race_parameter_set_event_v. */
#include "race.h"

void race_parameter_set_event_v(RaceParameterHandle *h, u32 index, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->event_v[index] = be16_store((u16)value);
}
