/* GT PSP EBOOT 0x001321a8 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_001321a8_op(u32 value, u32 value_b)
{
    u32 value_c = r2_ext_00132184(value, value_b);
    u32 value_d = r2_ext_001323fc();
    u64 pair = r2_ext_001324ac(value_d, value_c, 0x29);
    (void)value;
    if (pair == ~0ULL) {
        return 0;
    }
    value_d = r2_ext_001323fc();
    return (r2_ext_00132584(value_d, ((u64) (u32) ((u32)(pair >> 32)) << 32) | (u32) ((u32)pair), value_b) != 0 ? 1 : 0);
}
