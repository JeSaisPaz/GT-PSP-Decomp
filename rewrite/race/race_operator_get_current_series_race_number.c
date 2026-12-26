/* GT PSP EBOOT 0x00057D24 - race_operator_get_current_series_race_number. */
#include "race.h"

u32 race_operator_get_current_series_race_number(RaceOperatorHandle *h)
{
    return (u32)GT_LOAD_P(RaceOperatorData, h->data)->current_series_race;
}
