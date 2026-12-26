/* GT PSP EBOOT 0x00059248 - race_operator_exist_spectator. */
#include "race.h"

u32 race_operator_exist_spectator(RaceOperatorHandle *h)
{
    RaceOperatorData *data = GT_LOAD_P(RaceOperatorData, h->data);
    s32 i;

    for (i = 0; i < data->slot_count; i++) {
        if (GT_LOAD_P(RaceOperatorSlot, data->slots)[i].unk_15 != 0)
            return 1;
    }
    return 0;
}
