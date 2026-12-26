/* GT PSP EBOOT 0x0014e5d4 - store the low byte of the second argument into owner+5. */
#include "r3_leaves.h"

void leaf_0014e5d4_owner_store_byte_5(R3CarHolder *self, u32 value)
{
    GT_LOAD_P(R3CarPhysics, self->car)->byte_05 = (u8)value;
}
