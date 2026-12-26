/* GT PSP EBOOT 0x000D0CE8 - race_parameter_accumulation. */
#include "race.h"

u32 race_parameter_accumulation(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->accumulation != 0;
}
