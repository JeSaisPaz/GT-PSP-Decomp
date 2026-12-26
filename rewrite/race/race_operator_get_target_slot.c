/* GT PSP EBOOT 0x00057BF0 - race_operator_get_target_slot. */
#include "race.h"

s32 race_operator_get_target_slot(RaceOperatorHandle *h, s32 remaining)
{
    RaceOperatorData *data = GT_LOAD_P(RaceOperatorData, h->data);
    s32 i;

    for (i = 0; i < data->slot_count; i++) {
        if (race_operator_slot_active_000594cc(&GT_LOAD_P(RaceOperatorSlot, data->slots)[i]) == 0)
            continue;
        remaining--;
        if (remaining == -1)
            return i;
    }
    return -1;
}
