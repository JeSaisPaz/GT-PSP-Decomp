/* GT PSP EBOOT 0x0005929C - race_operator_set_account_personal_id. */
#include "race.h"

void race_operator_set_account_personal_id(RaceOperatorHandle *h, s32 slot, u32 low, u32 high)
{
    RaceOperatorSlot *s = &GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot];
    s->personal_id_low = low;
    s->personal_id_high = high;
}
