/* GT PSP EBOOT 0x001580C8 - true when any wheel float at +0x90 is non-zero. */
#include "r3_leaves.h"

u32 leaf_001580c8_wheels_nonzero(const R3CarHolder *self)
{
    u32 i;
    for (i = 0u; i < 4u; ++i) {
        R3WheelState *wheel = r3_fn_00151300(self, i);
        if (wheel->value_90 != 0.0f)
            return 1u;
    }
    return 0u;
}
