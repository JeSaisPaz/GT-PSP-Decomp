/* GT PSP EBOOT 0x00148fd8 - state block at record+0x1f50. */
#include "r3_leaves.h"

u8 *leaf_00148fd8_array2100_plus_1f50(R3LeafArray4 *self, u32 index)
{
    return r3_fn_00148f40(self, index)->state_1F50;
}
