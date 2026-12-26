/* GT PSP EBOOT 0x00057BC8 - race_operator_set_personal_id. */
#include "race.h"

void race_operator_set_personal_id(RaceOperatorHandle *h, u32 unused, u32 low, u32 high)
{
    (void)unused;
    GT_LOAD_P(RaceOperatorData, h->data)->personal_id_low = low;
    GT_LOAD_P(RaceOperatorData, h->data)->personal_id_high = high;
}
