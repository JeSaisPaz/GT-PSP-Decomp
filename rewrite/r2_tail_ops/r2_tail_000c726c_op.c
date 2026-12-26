/* GT PSP EBOOT 0x000c726c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c726c_op(GenObj_t09_arg0_6d4f96 *arg)
{
  s32 status;
  u32 outcome;
  if ((((arg->f_c == 0) || (arg->f_10 == 0)) || (arg->f_14 == 0)) || (arg->f_8 == '\0'))
  {
    return;
  }
  r2_fn_a_003304e0((((void *)( arg))) + 0x38);
  if ((arg->f_10 != 0) && ((status = r2_fn_000f9a60(arg->f_10), status < 10)))
  {
    outcome = r2_fn_000f9a60(arg->f_10_u32);
    arg->f_28 = outcome;
    r2_fn_000c6b30(arg);
    r2_fn_000c71cc(arg);
    arg->f_8 = 0;
  }
  r2_fn_b_0033057c((((void *)( arg))) + 0x38);
  return;
}
