/* GT PSP EBOOT 0x00155F1C - set entry sub-record stage 3 when the index is in range. */
#include "r3_leaves.h"

void leaf_00155f1c_stage_select(R3LeafArray4 *self, s32 index)
{
    if (index >= 0 && index < self->count) {
        R3RaceSubRecord *sub = r3_fn_00155180(self, (u32)index);
        sub->word_A0 = 3u;
    }
}
