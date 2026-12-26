/* GT PSP EBOOT 0x00148F58 - race-record entry pointer plus 0x0C. */
#include "r3_leaves.h"

u8 *leaf_00148f58_record_plus_0c(const R3LeafArray4 *self, u32 index)
{
    return r3_fn_00148f40(self, index)->field_0C;
}
