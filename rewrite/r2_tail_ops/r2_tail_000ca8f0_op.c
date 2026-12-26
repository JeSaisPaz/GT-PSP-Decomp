/* GT PSP EBOOT 0x000ca8f0 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

s32 r2_tail_000ca8f0_op(GenObj_t03_arg0_5f5451 *arg)
{
  return r2_fn_000d60bc(gt_ptr_from_u32(arg->f_4));
}
