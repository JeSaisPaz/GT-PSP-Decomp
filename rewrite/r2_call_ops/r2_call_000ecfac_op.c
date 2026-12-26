/* GT PSP EBOOT 0x000ecfac - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000ecfac_op(u32 value, u32 value_b)
{
    return gt_ptr_from_u32(r2_ext_003b4d28(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value)));
}
