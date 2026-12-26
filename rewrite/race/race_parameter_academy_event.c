/* GT PSP EBOOT 0x000D0FFC - race_parameter_academy_event. */
#include "race.h"

u32 race_parameter_academy_event(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->academy_event != 0;
}
