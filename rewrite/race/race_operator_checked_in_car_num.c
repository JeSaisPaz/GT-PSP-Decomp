/* GT PSP EBOOT 0x00059210 - race_operator_checked_in_car_num. */
#include "race.h"

s32 race_operator_checked_in_car_num(RaceOperatorHandle *h)
{
    RaceOperatorData *data = GT_LOAD_P(RaceOperatorData, h->data);
    s32 count = 0;
    s32 i;

    for (i = 0; i < data->slot_count; i++) {
        if (GT_LOAD_P(RaceOperatorSlot, data->slots)[i].unk_15 == 0)
            count++;
    }
    return count;
}
