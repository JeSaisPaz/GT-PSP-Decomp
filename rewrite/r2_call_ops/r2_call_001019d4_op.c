/* GT PSP EBOOT 0x001019d4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_001019d4_op(s32 value)
{
    r2_ext_0010199c(gt_ptr_from_u32(value + 0x58));
    r2_ext_0010199c(gt_ptr_from_u32(value + 0x68));
    r2_ext_0010199c(gt_ptr_from_u32(value + 0x78));
    r2_ext_0010199c(gt_ptr_from_u32(value + 0x88));
    r2_ext_0010199c(gt_ptr_from_u32(value + 0x98));
    return;
}
