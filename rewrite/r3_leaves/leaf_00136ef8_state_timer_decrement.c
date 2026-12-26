/* GT PSP EBOOT 0x00136ef8 - decrement owner->+0x74A when set; clear owner->+0x744 on reaching zero. */
#include "r3_leaves.h"

u32 leaf_00136ef8_state_timer_decrement(R3CarHolder *self)
{
    R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    u32 count = owner->timer_74A;
    u32 next = (count - 1u) & 0xFFu;
    if (count != 0u) {
        owner->timer_74A = (u8)next;
        if (next == 0u)
            owner->field_744 = 0u;
    }
    return next;
}
