/* GT PSP EBOOT 0x000D100C - race_parameter_set_academy_event. */
#include "race.h"

void race_parameter_set_academy_event(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->academy_event = (s8)(value & 0xFFu);
}
