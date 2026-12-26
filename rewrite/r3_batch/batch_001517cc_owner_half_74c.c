/* GT PSP EBOOT 0x001517CC - read signed half owner+0x74C; store value when it is <= 0. */
#include "r3_batch.h"

s32 batch_001517cc_owner_half_74c(R3CarHolder *self, u32 value)
{
    R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    s16 current = owner->half_74C;
    if (current <= 0)
        owner->half_74C = (s16)(u16)value;
    return (s32)current;
}
