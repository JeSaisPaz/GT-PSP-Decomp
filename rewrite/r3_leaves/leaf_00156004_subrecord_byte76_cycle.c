/* GT PSP EBOOT 0x00156004 - advance the sub-record stage byte at +0x76, cycling 1..4. */
#include "r3_leaves.h"

void leaf_00156004_subrecord_byte76_cycle(R3LeafArray4 *self, s32 index)
{
    if (index >= 0 && index < self->count) {
        R3RaceSubRecord *sub = r3_fn_00155180(self, (u32)index);
        u32 next = (u32)sub->byte_76 + 1u;
        sub->byte_76 = ((s32) next) < 5? (u8)next : 1u;
    }
}
