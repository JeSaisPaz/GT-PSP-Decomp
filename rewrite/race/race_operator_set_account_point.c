/* GT PSP EBOOT 0x000580E8 - race_operator_set_account_point. */
#include "race.h"

void race_operator_set_account_point(RaceOperatorHandle *h, s32 slot, u32 value)
{
    GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot].account_point = (s32)value;
}
