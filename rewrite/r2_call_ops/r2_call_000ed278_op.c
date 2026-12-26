/* GT PSP EBOOT 0x000ed278 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000ed278_op(s32 value, u32 value_b)
{
    return gt_ptr_from_u32(r2_ext_003b4e40(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value + 0x14)));
}
