/* GT PSP EBOOT 0x00144184 - clear the car's active flag byte +0x77D when the holder is active. */
#include "r3_leaves.h"

void leaf_00144184_clear_active_flag(R3CarHolder *self)
{
    if (r3_fn_00144170(self) != 0u)
        GT_LOAD_P(R3CarPhysics, self->car)->byte_77D = 0;
}
