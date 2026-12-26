/* GT PSP EBOOT 0x00152758 - write x to the float at +0x84 of all four wheel states. */
#include "r3_leaves.h"

void leaf_00152758_set_wheel_84(float x, const R3CarHolder *self)
{
    u32 i;
    for (i = 0u; i < 4u; ++i) {
        R3WheelState *wheel = r3_fn_00151300(self, i);
        wheel->value_84 = x;
    }
}
