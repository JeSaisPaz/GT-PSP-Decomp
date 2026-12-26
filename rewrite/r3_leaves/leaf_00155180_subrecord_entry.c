/* GT PSP EBOOT 0x00155180 - sub-record at race record +0x2028 for entry index. */
#include "r3_leaves.h"

R3RaceSubRecord *leaf_00155180_subrecord_entry(R3LeafArray4 *self, u32 index)
{
    return &r3_fn_00148f40(self, index)->sub_2028;
}
