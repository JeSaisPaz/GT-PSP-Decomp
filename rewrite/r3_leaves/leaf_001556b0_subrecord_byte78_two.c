/* GT PSP EBOOT 0x001556B0 - set the sub-record byte at +0x78 to 2. */
#include "r3_leaves.h"

void leaf_001556b0_subrecord_byte78_two(R3LeafArray4 *self, u32 index)
{
    R3RaceSubRecord *sub = r3_fn_00155180(self, index);
    sub->byte_78 = 2;
}
