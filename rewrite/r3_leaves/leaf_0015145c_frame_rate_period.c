/* GT PSP EBOOT 0x0015145c - from rate +0x4F0 store rate/59.94 at +0x4F4 and 59.94/rate at +0x4F8. */
#include "r3_leaves.h"

void leaf_0015145c_frame_rate_period(R3LeafOwner *self)
{
    R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->owner);
    const float refresh_rate = r3_bits_f32(0x426FC29Fu);
    const float refresh_period = r3_bits_f32(0x3C88AB7Cu);
    float rate = object->value_4F0;
    object->value_4F4 = r3_mul(rate, refresh_period);
    object->value_4F8 = gt_fpu_div(refresh_rate, rate);
}
