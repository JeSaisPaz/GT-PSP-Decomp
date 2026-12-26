/* GT PSP EBOOT 0x000c5544 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c5544_op(GenObj_t05_arg0_c437f4 *arg, u32 arg_b, u32 arg_c)
{
  arg->f_4 = arg_b;
  if (arg->f_8 == '\0')
  {
    r2_fn_a_003304e0((((void *)( arg))) + 0x1c);
    r2_fn_000c53c4(arg, arg_c);
    arg->f_8 = 1;
    r2_fn_b_0033057c((((void *)( arg))) + 0x1c);
    return;
  }
  return;
}
