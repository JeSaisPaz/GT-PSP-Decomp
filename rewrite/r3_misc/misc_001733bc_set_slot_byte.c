/* GT PSP EBOOT 0x001733BC - store byte at self + 2*index + offset + 0x154. */
#include "r3_misc.h"

void misc_001733bc_set_slot_byte(R3UpdateContext *self, u32 index, s32 offset, u32 value)
{
    u32 at = (index << 1) + (u32)offset;
    self->bytes_154[at] = (u8)value;
}
