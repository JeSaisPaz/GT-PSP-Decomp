/* GT PSP EBOOT 0x000D0DF0 - race_parameter_penalty_condition. */
#include "race.h"

s32 race_parameter_penalty_condition(const RaceParameterHandle *h)
{
    return (s32)GT_LOAD_P(RaceParameter, h->data)->penalty_condition;
}
