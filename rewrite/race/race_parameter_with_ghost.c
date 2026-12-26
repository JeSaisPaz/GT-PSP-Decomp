/* GT PSP EBOOT 0x000D0D9C - race_parameter_with_ghost. */
#include "race.h"

u32 race_parameter_with_ghost(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->with_ghost != 0;
}
