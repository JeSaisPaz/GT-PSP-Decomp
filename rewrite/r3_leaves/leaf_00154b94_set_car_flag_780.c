/* GT PSP EBOOT 0x00154B94 - set car flag byte +0x780 when 0x1548F0 holds. */
#include "r3_leaves.h"

void leaf_00154b94_set_car_flag_780(R3CarHolder *self, u32 on)
{
    if (r3_fn_001548f0(self) != 0u) {
        GT_LOAD_P(R3CarPhysics, self->car)->byte_780 = 0;
        if ((on & 0xFFu) != 0u)
            GT_LOAD_P(R3CarPhysics, self->car)->byte_780 = 1;
    }
}
