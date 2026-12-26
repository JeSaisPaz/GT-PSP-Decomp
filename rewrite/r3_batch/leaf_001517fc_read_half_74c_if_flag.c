/* GT PSP EBOOT 0x001517FC - signed halfword car +0x74C when owner bit 1 is set, else 0 in v0/v1. */
#include "r3_batch.h"

u64 leaf_001517fc_read_half_74c_if_flag(R3CarHolder *self)
{
    R3CarPhysics *inner = GT_LOAD_P(R3CarPhysics, self->car);
    u32 value = 0u;

    if (r3_fn_001517ac(self) != 0u)
        value = (u32)(s32)inner->half_74C;
    return ((u64)value << 32) | (u64)value;
}
