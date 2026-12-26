/* GT PSP EBOOT 0x000D1A14 - race_parameter_set_start_type. */
#include "race.h"

void race_parameter_set_start_type(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->start_type = be16_store((u16)value);
}
