/* GT PSP EBOOT 0x00151428 - setup limit < signed owner half or owner byte +0x579 set. */
#include "r3_batch.h"

u32 batch_00151428_state_compare(R3CarStateSetup *self)
{
    const R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->owner);
    const R3CarSpec *other = GT_LOAD_P(R3CarSpec, self->setup);
    s32 left = (s32)other->gear_profile.limit_36;
    s32 right = (s32)owner->half_58E;
    return (left < right || owner->byte_579 != 0u) ? 1u : 0u;
}
