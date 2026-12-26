/* GT PSP EBOOT 0x00136e44 - clear owner->+0x740 unless owner->+0x748 == 2; return state byte in a0. */
#include "r3_leaves.h"

u32 leaf_00136e44_state_clear_740(R3CarHolder *self)
{
    R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    if (owner->level_kind_748 != 2)
        owner->value_740 = 0.0f;
    return 2u;
}
