/* GT PSP EBOOT 0x000D0DD4 - race_parameter_disable_collision. */
#include "race.h"

u32 race_parameter_disable_collision(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->disable_collision != 0;
}
