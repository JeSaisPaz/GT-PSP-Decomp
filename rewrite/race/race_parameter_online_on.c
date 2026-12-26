/* GT PSP EBOOT 0x000D0C9C - race_parameter_online_on. */
#include "race.h"

u32 race_parameter_online_on(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->online_on != 0;
}
