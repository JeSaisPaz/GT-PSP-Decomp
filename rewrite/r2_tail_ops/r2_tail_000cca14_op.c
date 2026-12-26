/* GT PSP EBOOT 0x000cca14 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cca14_op(GenObj_t07_arg0_2c6ec7 *arg, u32 arg_b)
{
  s32 status;
  s32 status_b;
  status_b = arg->f_2c;
  status = r2_fn_000f71b4(arg->f_c, arg_b);
  arg->f_2c = status;
  if (status_b != status)
  {
    arg->f_34 = 1;
    arg->f_30 = status_b;
  }
  return;
}
