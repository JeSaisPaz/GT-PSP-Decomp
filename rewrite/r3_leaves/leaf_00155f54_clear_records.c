/* GT PSP EBOOT 0x00155F54 - clear the progress words of every race sub-record when index is -1. */
#include "r3_leaves.h"

void leaf_00155f54_clear_records(R3LeafArray4 *self, u32 index)
{
    s32 count = self->count;
    s32 last;

    if (!((s32)index < count))
        return;
    if ((s32)index < -1)
        return;
    if (index != 0xFFFFFFFFu)
        return;
    last = count - 1;
    if (last < 0)
        return;
    {
        s32 k = 0;

        do {
            R3RaceSubRecord *record = leaf_00155180_subrecord_entry(self, (u32)k);

            ++k;
            record->word_A0 = 0u;
            record->word_A4 = 0u;
            record->word_A8 = 0u;
            record->word_AC = 0u;
            record->word_B0 = 0u;
            record->word_B4 = 0u;
            record->word_B8 = 0u;
            record->word_BC = 0u;
            record->word_C0 = 0u;
            record->word_C4 = 0u;
            record->word_C8 = 0u;
            record->word_CC = 0u;
            record->word_D0 = 0u;
        } while (!(last < k));
    }
}
