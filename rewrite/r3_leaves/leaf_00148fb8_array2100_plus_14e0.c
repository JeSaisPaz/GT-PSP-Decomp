/* GT PSP EBOOT 0x00148FB8 - race-record entry pointer plus 0x14E0. */
#include "r3_leaves.h"

u8 *leaf_00148fb8_array2100_plus_14e0(const R3LeafArray4 *self, u32 index)
{
    return r3_fn_00148f40(self, index)->input_copy_14E0;
}
