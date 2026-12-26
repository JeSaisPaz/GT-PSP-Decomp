/* GT PSP EBOOT 0x00057BB0 - race_operator_set_window_max. */
#include "race.h"

void race_operator_set_window_max(RaceOperatorHandle *h, u32 value)
{
    GT_LOAD_P(RaceOperatorData, h->data)->window_max = (s32)value;
}
