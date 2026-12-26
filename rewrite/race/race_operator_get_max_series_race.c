/* GT PSP EBOOT 0x00057D30 - race_operator_get_max_series_race. */
#include "race.h"

u32 race_operator_get_max_series_race(RaceOperatorHandle *h)
{
    return (u32)GT_LOAD_P(RaceOperatorData, h->data)->max_series_race;
}
