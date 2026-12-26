/* GT PSP EBOOT 0x00151300 - pointer to stride-0x118 entry plus 0x70. */
#include "r3_leaves.h"

R3WheelState *leaf_00151300_entry_at(R3CarHolder *self, u32 index)
{
    return &GT_LOAD_P(R3CarPhysics, self->car)->wheels[index];
}
