/* GT PSP EBOOT 0x000D0C44 - race_parameter_set_immediate_finish. */
#include "race.h"

void race_parameter_set_immediate_finish(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->immediate_finish = (s8)(value & 0xFFu);
}
