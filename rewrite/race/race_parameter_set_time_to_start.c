/* GT PSP EBOOT 0x000D1958 - race_parameter_set_time_to_start. */
#include "race.h"

void race_parameter_set_time_to_start(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->time_to_start = be32_store(value);
}
