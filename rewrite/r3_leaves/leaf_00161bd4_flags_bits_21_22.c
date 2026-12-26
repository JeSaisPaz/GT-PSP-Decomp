/* GT PSP EBOOT 0x00161bd4 - bits 21..22 of the flags word at +0xE0. */
#include "r3_leaves.h"

u32 leaf_00161bd4_flags_bits_21_22(R3SceneNode *self)
{
    return (self->flags_e0 >> 21) & 3u;
}
