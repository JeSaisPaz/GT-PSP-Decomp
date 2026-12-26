/* GT PSP EBOOT 0x0012e15c - adapted operation */
#include "r2_call_ops.h"

s64 r2_call_0012e15c_op(u32 arg, u32 arg_b, u32 arg_c)
{
  u32 outcome;
  u64 code;
  s32 outcome_b;
  s64 status;
  code = r2_fn_0012e100(arg, arg_b);
  outcome = r2_fn_a_00131640(arg_c, 0, (u32) code, (u32) (code >> 32));
  status = r2_fn_0012e0a4(arg, arg_b);
  outcome_b = (((s32)( status))) - 1;
  if (status == (-1))
  {
    outcome_b = -1;
  }
  r2_fn_0012e748(gt_ptr_from_u32(arg_c), outcome_b);
  return outcome;
}
