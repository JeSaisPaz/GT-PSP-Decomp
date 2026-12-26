/* GT PSP EBOOT 0x001552BC - report sub-record progress when the +0xa4 word is non-zero. */
#include "r3_leaves.h"

u32 leaf_001552bc_subrecord_progress(R3LeafArray4 *self, u32 index, s32 *outA, s32 *outB, s32 *outC)
{
    R3RaceSubRecord *sub = r3_fn_00155180(self, index);
    if (sub->word_A4 != 0u) {
        *outA = ((s32)sub->word_38 - (s32)sub->word_00) / 3;
        *outB = (s32)sub->word_A4;
        *outC = (s32)sub->word_A8;
        return 1u;
    }
    return 0u;
}
