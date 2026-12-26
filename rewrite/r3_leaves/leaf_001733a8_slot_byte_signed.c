/* GT PSP EBOOT 0x001733a8 - signed byte at self+2*index+offset+0x154. */
#include "r3_leaves.h"

s32 leaf_001733a8_slot_byte_signed(R3UpdateContext *self, u32 index, s32 offset)
{
    u32 at = (index << 1) + (u32)offset;
    return (s32)(s8)self->bytes_154[at];
}
