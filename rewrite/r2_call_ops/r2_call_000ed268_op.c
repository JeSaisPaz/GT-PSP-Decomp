/* GT PSP EBOOT 0x000ed268 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000ed268_op(s32 value, u32 value_b)
{
    return gt_ptr_from_u32(r2_ext_003b4e14(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value + 0x14)));
}
