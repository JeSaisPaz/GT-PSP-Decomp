/* GT PSP EBOOT 0x00153154 - recompute owner+0x737 shift-light flag from 0.9 thresholds. */
#include "r3_leaves.h"

u32 leaf_00153154_update_shift_light_flag(R3CarHolder *self)
{
    R3CarPhysics *q = GT_LOAD_P(R3CarPhysics, self->car);
    const float threshold = r3_bits_f32(0x3F666666u);
    u32 flag;
    if (q->coasting_5F9 == 0u) {
        flag = (q->value_5E0 <= threshold || threshold < q->throttle_534) ? 0u : 1u;
    } else {
        flag = (q->throttle_534 <= threshold || q->byte_512 != 11u) ? 0u : 1u;
    }
    q->byte_737 = (u8)flag;
    return flag;
}
