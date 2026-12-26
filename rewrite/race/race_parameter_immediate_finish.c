/* GT PSP EBOOT 0x000D0C34 - race_parameter_immediate_finish. */
#include "race.h"

u32 race_parameter_immediate_finish(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->immediate_finish != 0;
}
