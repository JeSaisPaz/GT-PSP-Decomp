/* GT PSP EBOOT 0x00057BBC - race_operator_window_max. */
#include "race.h"

u32 race_operator_window_max(RaceOperatorHandle *h)
{
    return (u32)GT_LOAD_P(RaceOperatorData, h->data)->window_max;
}
