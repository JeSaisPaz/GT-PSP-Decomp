/* GT PSP EBOOT 0x0012cf10 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012cf10_op(u32 value, u32 value_b)
{
    u32 value_c;
    u64 pair;
    pair = r2_ext_0012c170(value);
    if (((s32)pair == -1) && ((s32)((u64)pair >> 0x20) == -1)) {
        pair = r2_ext_0012c110(value);
        if (((s32)pair == -1) && ((s32)((u64)pair >> 0x20) == -1)) {
            return 0;
        }
    }
    value_c = r2_ext_0012c338((s32)pair, (s32)((u64)pair >> 0x20), gt_ptr_from_u32(value_b));
    return value_c;
}
