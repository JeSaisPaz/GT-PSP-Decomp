/* GT PSP EBOOT 0x00151490 - store the frame rate in car +0x4F0 and update its period fields. */
#include "r3_leaves.h"

void leaf_00151490_store_4f0_and_update(R3CarHolder *self, float value)
{
    GT_LOAD_P(R3CarPhysics, self->car)->value_4F0 = value;
    r3_fn_0015145c(self);
}
