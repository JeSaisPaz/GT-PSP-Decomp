/* GT PSP EBOOT 0x0015134c - byte at +0x5F8 of the object at +0x8. */
#include "r3_leaves.h"

u32 leaf_0015134c_object_byte_5f8(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->gear_5F8;
}
