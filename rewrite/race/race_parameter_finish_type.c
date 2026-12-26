/* GT PSP EBOOT 0x000D2204 - race_parameter_finish_type. */
#include "race.h"

s32 race_parameter_finish_type(const RaceParameterHandle *h)
{
    return (s16)be16_load(GT_LOAD_P(RaceParameter, h->data)->finish_type);
}
