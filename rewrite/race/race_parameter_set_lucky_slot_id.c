/* GT PSP EBOOT 0x000D0C90 - race_parameter_set_lucky_slot_id. */
#include "race.h"

void race_parameter_set_lucky_slot_id(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->lucky_slot_id = (s8)(value & 0xFFu);
}
