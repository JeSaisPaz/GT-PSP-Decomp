/* GT PSP EBOOT 0x00154904 - true when 0x1548F0 holds and the car flag byte at +0x780 is set. */
#include "r3_leaves.h"

u32 leaf_00154904_available_car_flag(const R3CarHolder *self)
{
    if (r3_fn_001548f0(self) != 0u)
        return GT_LOAD_P(R3CarPhysics, self->car)->byte_780 != 0 ? 1u : 0u;
    return 0u;
}
