/* GT PSP EBOOT 0x000D1A04 - race_parameter_set_complete_type. */
#include "race.h"

void race_parameter_set_complete_type(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->complete_type = be16_store((u16)value);
}
