/* GT PSP EBOOT 0x000D0C0C - race_parameter_set_auto_start_with_session. */
#include "race.h"

void race_parameter_set_auto_start_with_session(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->auto_start_with_session = (s8)(value & 0xFFu);
}
