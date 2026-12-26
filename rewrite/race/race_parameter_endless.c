/* GT PSP EBOOT 0x000D0C50 - race_parameter_endless. */
#include "race.h"

u32 race_parameter_endless(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->endless != 0;
}
