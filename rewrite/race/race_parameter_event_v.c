/* GT PSP EBOOT 0x000D2218 - race_parameter_event_v. */
#include "race.h"

s32 race_parameter_event_v(const RaceParameterHandle *h, u32 index)
{
    return (s16)be16_load(GT_LOAD_P(RaceParameter, h->data)->event_v[index]);
}
