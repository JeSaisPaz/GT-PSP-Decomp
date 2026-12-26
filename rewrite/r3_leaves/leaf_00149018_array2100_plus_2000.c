/* GT PSP EBOOT 0x00149018 - race-record entry pointer plus 0x2000. */
#include "r3_leaves.h"

u8 *leaf_00149018_array2100_plus_2000(const R3LeafArray4 *self, u32 index)
{
    return r3_fn_00148f40(self, index)->field_2000;
}
