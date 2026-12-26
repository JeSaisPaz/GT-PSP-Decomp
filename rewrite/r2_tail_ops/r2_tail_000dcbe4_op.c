/* GT PSP EBOOT 0x000dcbe4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000dcbe4_op(GenObj_t06_arg0_b76cda *arg, u32 arg_b)
{
  void *ref;
  if ((arg->f_5d0 == 0) || ((ref = ((void *)( GT_LOAD_P(void, arg->f_5d4_ptr))), ref == 0)))
  {
    r2_fn_b_003304e0((((void *)( arg))) + 0x5e8, arg_b);
    r2_fn_b_0033057c((((void *)( arg))) + 0x5e8);
    ref = ((void *)( GT_LOAD_P(void, arg->f_5d4_ptr)));
  }
  return r2_fn_000f5c80(ref, arg_b);
}
