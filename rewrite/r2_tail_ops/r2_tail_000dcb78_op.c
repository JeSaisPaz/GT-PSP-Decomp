/* GT PSP EBOOT 0x000dcb78 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000dcb78_op(GenObj_t06_arg0_b76cda *arg, u32 arg_b)
{
  void *ref;
  if ((arg->f_5d0 == 0) || ((ref = ((void *)( GT_LOAD_P(void, arg->f_5d4_ptr))), ref == 0)))
  {
    r2_fn_b_003304e0((((void *)( arg))) + 0x5e8, arg_b);
    r2_fn_b_0033057c((((void *)( arg))) + 0x5e8);
    ref = ((void *)( GT_LOAD_P(void, arg->f_5d4_ptr)));
  }
  r2_fn_000f5e38(ref, arg_b);
  return;
}
