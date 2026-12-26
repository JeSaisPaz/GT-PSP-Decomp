/* GT PSP EBOOT 0x001511BC - return the two words at +0x30/+0x34 of wheel config index as a 64-bit pair. */
#include "r3_batch.h"

u64 leaf_001511bc_load_wheel_pair(const R3CarHolder *self, u32 index)
{
    R3WheelConfig *wheel = r3_fn_00138780(self, index);

    return ((u64)wheel->word_34 << 32) | (u64)wheel->word_30;
}
