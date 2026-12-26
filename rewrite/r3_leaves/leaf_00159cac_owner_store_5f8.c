/* GT PSP EBOOT 0x00159cac - store the low byte of the value into owner+0x5F8. */
#include "r3_leaves.h"

void leaf_00159cac_owner_store_5f8(R3CarHolder *self, u32 value)
{
    GT_LOAD_P(R3CarPhysics, self->car)->gear_5F8 = (u8)value;
}
