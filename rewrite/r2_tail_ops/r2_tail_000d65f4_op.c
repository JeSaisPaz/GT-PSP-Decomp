/* GT PSP EBOOT 0x000d65f4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d65f4_op(GenObj_t06_arg0_a23bfa *arg, s32 arg_b)
{
  s32 status;
  u32 outcome;
  if (((arg_b < 0) || ((status = r2_fn_b_000d5f80(arg), status <= arg_b))) || (arg->f_14c == 0))
  {
    return 0;
  }
  outcome = r2_fn_000f4d58(arg->f_14c, arg_b);
  return outcome;
}
