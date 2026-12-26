/* GT PSP EBOOT 0x0015187c - byte at +0x730 of the object at +0x8. */
#include "r3_leaves.h"

u32 leaf_0015187c_object_byte_730(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_730;
}
