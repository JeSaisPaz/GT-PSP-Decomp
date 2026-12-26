/* GT PSP EBOOT 0x001527B4 - store x to car physics +0x538 and propagate it to the wheels. */
#include "r3_leaves.h"

void leaf_001527b4_set_owner_538(float x, R3CarHolder *self)
{
    GT_LOAD_P(R3CarPhysics, self->car)->field_538 = x;
    r3_fn_00152758(x, self);
}
