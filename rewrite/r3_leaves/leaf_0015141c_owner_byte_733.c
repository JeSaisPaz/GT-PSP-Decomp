/* GT PSP EBOOT 0x0015141c - byte at +0x733 of the object at +0x8. */
#include "r3_leaves.h"

u32 leaf_0015141c_owner_byte_733(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_733;
}
