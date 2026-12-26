/* GT PSP EBOOT 0x00148f98 - copied input block at record+0x14e0. */
#include "r3_leaves.h"

u8 *leaf_00148f98_array2100_plus_14e0(R3LeafArray4 *self, u32 index)
{
    return r3_fn_00148f40(self, index)->input_copy_14E0;
}
