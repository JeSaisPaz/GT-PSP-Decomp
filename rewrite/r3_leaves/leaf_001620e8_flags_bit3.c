/* GT PSP EBOOT 0x001620e8 - bit 3 of the flags word at +0xE0. */
#include "r3_leaves.h"

u32 leaf_001620e8_flags_bit3(R3SceneNode *self)
{
    return (self->flags_e0 >> 3) & 1u;
}
