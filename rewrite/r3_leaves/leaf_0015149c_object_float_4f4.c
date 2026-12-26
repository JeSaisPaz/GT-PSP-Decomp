/* GT PSP EBOOT 0x0015149c - float at +0x4F4 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_0015149c_object_float_4f4(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_4F4;
}
