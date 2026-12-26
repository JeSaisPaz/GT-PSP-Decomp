/* GT PSP EBOOT 0x000D0C28 - race_parameter_set_auto_end_session_with_finish. */
#include "race.h"

void race_parameter_set_auto_end_session_with_finish(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->auto_end_session_with_finish = (s8)(value & 0xFFu);
}
