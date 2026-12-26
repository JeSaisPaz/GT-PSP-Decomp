/* GT PSP EBOOT 0x000D0CB8 - race_parameter_penalty_level. */
#include "race.h"

s32 race_parameter_penalty_level(const RaceParameterHandle *h)
{
    return (s32)GT_LOAD_P(RaceParameter, h->data)->penalty_level;
}
