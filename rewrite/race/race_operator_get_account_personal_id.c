/* GT PSP EBOOT 0x00058138 - race_operator_get_account_personal_id. */
#include "race.h"

u64 race_operator_get_account_personal_id(RaceOperatorHandle *h, s32 slot)
{
    RaceOperatorSlot *s = &GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot];
    return ((u64)s->personal_id_high << 32) | (u64)s->personal_id_low;
}
