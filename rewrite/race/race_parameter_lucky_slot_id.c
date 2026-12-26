/* GT PSP EBOOT 0x000D0C84 - race_parameter_lucky_slot_id. */
#include "race.h"

s32 race_parameter_lucky_slot_id(const RaceParameterHandle *h)
{
    return (s32)GT_LOAD_P(RaceParameter, h->data)->lucky_slot_id;
}
