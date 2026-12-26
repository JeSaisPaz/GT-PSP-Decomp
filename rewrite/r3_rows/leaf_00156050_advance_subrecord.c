/* GT PSP EBOOT 0x00156050 - advance a sub-record and clear its trailing slots. */
#include "r3_rows.h"

void leaf_00156050_advance_subrecord(R3LeafArray4 *self, u32 index)
{
    R3RaceSubRecord *sub = r3_fn_00155180(self, index);
    R3CarHolder *slot = r3_slot_00148ff8(self, index);

    if (GT_LOAD_P(R3CarPhysics, slot->car)->mode_03 == 4 &&
        (sub->byte_76 == 0u || sub->word_00 != 0xFFFFFFFFu)) {
        r3_fn_00156004(self, (s32)index);
    }
    r3_fn_001553b8(sub);
}
