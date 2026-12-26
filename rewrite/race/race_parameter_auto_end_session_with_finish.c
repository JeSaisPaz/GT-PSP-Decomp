/* GT PSP EBOOT 0x000D0C18 - race_parameter_auto_end_session_with_finish. */
#include "race.h"

u32 race_parameter_auto_end_session_with_finish(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->auto_end_session_with_finish != 0;
}
