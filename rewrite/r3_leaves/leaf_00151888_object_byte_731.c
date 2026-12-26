/* GT PSP EBOOT 0x00151888 - byte at +0x731 of the object at +0x8. */
#include "r3_leaves.h"

u32 leaf_00151888_object_byte_731(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_731;
}
