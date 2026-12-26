/* GT PSP EBOOT 0x00148FF8 - race-record entry pointer plus 0x2010. */
#include "r3_leaves.h"

R3CarHolder *leaf_00148ff8_array2100_plus_2010(const R3LeafArray4 *self, u32 index)
{
    return &r3_fn_00148f40(self, index)->field_2010;
}
