/* GT PSP EBOOT 0x000dcc50 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000dcc50_op(GenObj_t04_arg0_994efd *arg)
{
  if ((arg->f_5d0 == 0) || (arg->f_5d4 == 0))
  {
    return;
  }
  r2_fn_a_003304e0((((void *)( arg))) + 0x5e8);
  r2_fn_000f5f00(GT_LOAD_P(void, arg->f_5d4_ptr));
  r2_fn_b_0033057c((((void *)( arg))) + 0x5e8);
  return;
}
