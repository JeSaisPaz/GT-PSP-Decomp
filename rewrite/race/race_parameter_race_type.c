/* GT PSP EBOOT 0x000D22FC - race_parameter_race_type. */
#include "race.h"

s32 race_parameter_race_type(const RaceParameterHandle *h)
{
    return (s16)be16_load(GT_LOAD_P(RaceParameter, h->data)->race_type);
}
