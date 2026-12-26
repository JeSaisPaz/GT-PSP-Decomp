/* GT PSP EBOOT 0x00161DF8 - set/clear low/high nibble pairs (bits 4 and 8) of flags +0xE0. */
#include "r3_batch.h"

u32 batch_00161df8_flags_nibbles_update(R3BatchFlagObj *object, u32 mask, s32 mode)
{
    u32 flags, low, high, low_bits, high_bits;
    if (mode < 0 || mode > 3)
        return mode < 0 ? 1u : 3u;
    flags = object->flags_e0;
    low = (flags >> 4) & 0xFu;
    high = (flags >> 8) & 0xFu;
    low_bits = (mode == 1 || mode == 3) ? (low | mask) : (low & ~mask);
    flags = (flags & ~(0xFu << 4)) | ((low_bits & 0xFu) << 4);
    high_bits = (mode == 2 || mode == 3) ? (high | mask) : (high & ~mask);
    flags = (flags & ~(0xFu << 8)) | ((high_bits & 0xFu) << 8);
    object->flags_e0 = flags;
    return flags;
}
