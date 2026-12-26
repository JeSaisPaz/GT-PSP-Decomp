/* GT PSP EBOOT 0x001382C0 - derive two flag bytes from setup bytes or divided destination fields. */
#include "r3_batch.h"

void batch_001382c0_derive_two_flags(const R3CarSetup *source, R3CarSpec *dest)
{
    u32 flag = source->byte_110;
    if (flag != 0u) {
        dest->byte_140C = (u8)flag;
    } else {
        u64 wide = (u64)dest->gear_profile.limit_36 * 0x51EB851Fu;
        dest->byte_140C = (u8)(((u32)(wide >> 32)) >> 5);
    }
    flag = source->byte_111;
    if (flag != 0u) {
        dest->byte_140D = (u8)flag;
    } else {
        s32 v = (s32)dest->value_23C + 0x384;
        s64 product = (s64)v * (s32)0x10624DD3u;
        dest->byte_140D = (u8)(((u32)((u64)product >> 32)) >> 6);
    }
}
