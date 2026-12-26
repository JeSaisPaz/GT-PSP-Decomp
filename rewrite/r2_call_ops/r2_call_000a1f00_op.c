/* GT PSP EBOOT 0x000a1f00 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000a1f00_op(u32 value, u32 value_b)
{
    s64 pair;
    s64 pair_b;
    pair = r2_ext_000a1ee0(gt_ptr_from_u32(value));
    pair_b = r2_ext_000a1ee0(gt_ptr_from_u32(value_b));
    return pair == pair_b;
}
