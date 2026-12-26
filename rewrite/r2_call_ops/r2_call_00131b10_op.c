/* GT PSP EBOOT 0x00131b10 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_00131b10_op(void *arg, u32 arg_b, u32 arg_c, u32 arg_d)
{
  u32 outcome;
  s32 status;
  outcome = r2_fn_b_001323fc();
  status = r2_fn_0013256c(outcome, ((u64) (u32) (arg_d) << 32) | (u32) (arg_c));
  if (status == 0x26)
  {
    return r2_fn_b_00131640(arg, 0, arg_c, arg_d);
  }
  else
  {
    return r2_fn_00131098(arg, arg_b, arg_c, arg_d);
  }
}
