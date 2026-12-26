/* GT PSP EBOOT 0x000c962c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c962c_op(GenObj_t10_arg0_d211be *arg)
{
  s32 index;
  s32 status;
  if ((-1) < arg->f_2c)
  {
    if (arg->f_635 != '\0')
    {
      r2_fn_a_003304e0(arg);
      r2_fn_000c95dc(arg);
      arg->f_635 = 0;
      r2_fn_b_0033057c(arg);
    }
    r2_fn_a_003304e0(arg);
    arg->f_b54 = arg->f_610;
    arg->f_b50 = arg->f_5dc;
    arg->f_b58 = arg->f_614;
    r2_fn_b_0033057c(arg);
    index = 0;
    do
    {
      status = index + 1;
      r2_fn_000c79b0(arg, index);
      index = status;
    }
    while (status != 0x24);
  }
  return;
}
