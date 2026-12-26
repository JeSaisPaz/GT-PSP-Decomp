/* GT PSP EBOOT 0x000D0BFC - race_parameter_auto_start_with_session. */
#include "race.h"

u32 race_parameter_auto_start_with_session(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->auto_start_with_session != 0;
}
