/* GT PSP EBOOT 0x001512f4 - first byte of the object at +0x8. */
#include "r3_leaves.h"

u32 leaf_001512f4_owner_byte_0(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_00;
}
