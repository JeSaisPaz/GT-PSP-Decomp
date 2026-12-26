/* GT PSP EBOOT 0x000D2358 - race_parameter_start_type. */
#include "race.h"

s32 race_parameter_start_type(const RaceParameterHandle *h)
{
    return (s16)be16_load(GT_LOAD_P(RaceParameter, h->data)->start_type);
}
