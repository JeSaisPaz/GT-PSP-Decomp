/* GT PSP EBOOT 0x000d6458 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000d6458_op(s32 value)
{
    return r2_ext_000d20b4(gt_ptr_from_u32(value + 4));
}
