/* GT PSP EBOOT 0x001556D4 - decrement the sub-record count at +0x78 when non-zero, returning the old count. */
#include "r3_leaves.h"

u32 leaf_001556d4_subrecord_byte78_decrement(R3LeafArray4 *self, u32 index)
{
    R3RaceSubRecord *sub = r3_fn_00155180(self, index);
    u8 count = sub->byte_78;
    if (count != 0u)
        sub->byte_78 = (u8)(count - 1u);
    return (u32)count;
}
