/* GT PSP EBOOT 0x00057BD8 - race_operator_personal_id. */
#include "race.h"

u64 race_operator_personal_id(RaceOperatorHandle *h)
{
    return ((u64)GT_LOAD_P(RaceOperatorData, h->data)->personal_id_high << 32) | (u64)GT_LOAD_P(RaceOperatorData, h->data)->personal_id_low;
}
