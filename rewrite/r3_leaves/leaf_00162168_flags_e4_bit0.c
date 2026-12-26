/* GT PSP EBOOT 0x00162168 - bit 0 of the flags word at +0xE4. */
#include "r3_leaves.h"

u32 leaf_00162168_flags_e4_bit0(R3SceneNode *self)
{
    return self->flags_e4 & 1u;
}
