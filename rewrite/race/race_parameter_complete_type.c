/* GT PSP EBOOT 0x000D23D4 - race_parameter_complete_type. */
#include "race.h"

s32 race_parameter_complete_type(const RaceParameterHandle *h)
{
    return (s16)be16_load(GT_LOAD_P(RaceParameter, h->data)->complete_type);
}
