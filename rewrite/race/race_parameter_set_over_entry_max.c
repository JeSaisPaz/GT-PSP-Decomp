/* GT PSP EBOOT 0x000D1A8C - race_parameter_set_over_entry_max. */
#include "race.h"

void race_parameter_set_over_entry_max(RaceParameterHandle *h, u32 value)
{
    if (value > 4u) value = 4u;
    GT_LOAD_P(RaceParameter, h->data)->over_entry_max = be16_store((u16)value);
}
