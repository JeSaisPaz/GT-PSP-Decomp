/* GT PSP EBOOT 0x000e332c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e332c_op(GenObj_t05_arg0_c0045c *arg, u32 arg_b)
{
  u32 outcome;
  u32 outcome_b;
  if (arg->f_8 == 0)
  {
    return 0;
  }
  outcome = r2_fn_a_000db13c(arg->f_8, arg->f_4);
  outcome_b = r2_fn_000cc9a8(outcome, arg_b);
  return outcome_b;
}
