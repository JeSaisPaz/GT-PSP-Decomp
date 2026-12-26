/* GT PSP EBOOT 0x0012de54 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012de54_op(u32 value, u32 value_b)
{
    u32 value_c;
    s32 value_d;
    u64 pair;
    value_c = r2_ext_001323fc();
    pair = r2_ext_001324ac(value_c, value_b, 0x23);
    value_d = (s32)((u64)pair >> 0x20);
    if (((s32)pair != -1) || (value_c = 0, value_d != -1)) {
        value_c = r2_ext_0012dd70(gt_ptr_from_u32(value), 0xffffffff, (s32)pair, value_d);
    }
    return value_c;
}
