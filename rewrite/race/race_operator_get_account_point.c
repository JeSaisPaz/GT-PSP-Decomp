/* GT PSP EBOOT 0x00058110 - race_operator_get_account_point. */
#include "race.h"

u32 race_operator_get_account_point(RaceOperatorHandle *h, s32 slot)
{
    return (u32)GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot].account_point;
}
