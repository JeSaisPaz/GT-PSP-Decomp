/* GT PSP EBOOT 0x000D1948 - race_parameter_set_time_to_finish. */
#include "race.h"

void race_parameter_set_time_to_finish(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->time_to_finish = be32_store(value);
}
