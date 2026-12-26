/* GT PSP EBOOT 0x000c15fc - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wcast-align"

float r2_tail_000c15fc_op(u32 arg, s32 arg_b)
{
  s32 *ref;
  ref = r2_fn_a_000c141c(arg, 4);
  if (ref != 0)
  {
    arg_b = arg_b + 3;
    if (((((((void *)(((u8 *)(ref)) + (64))))) != 0) && ((-1) < arg_b)) && (arg_b < (*ref)))
    {
      return gt_fpu_from_bits((((s32 *)( ((((u8 *)( ref))) + 0x40))))[(arg_b * 0x10) + 5]);
    }
  }
  return 0.0f;
}
