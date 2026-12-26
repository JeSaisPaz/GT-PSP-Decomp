/* GT PSP EBOOT 0x000D19F4 - race_parameter_set_finish_type. */
#include "race.h"

void race_parameter_set_finish_type(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->finish_type = be16_store((u16)value);
}
