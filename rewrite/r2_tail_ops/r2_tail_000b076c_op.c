/* GT PSP EBOOT 0x000b076c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b076c_op(GenObj_t07_arg0_b4f26e *arg, GenObj_t07_arg1_b4f26e *arg_b)
{
  if (GT_LOAD_P(GenObj_t07_GenObjNest_000b076c_1, arg->f_c)->f_3 != '\x04')
  {
    r2_fn_000c0754((((void *)( arg))) + 4, (((void *)( arg_b))) + 4);
    r2_fn_000b422c(GT_LOAD_P(void, arg->f_2c_ptr), arg->f_30, arg_b->f_30);
  }
  if (GT_LOAD_P(GenObj_t07_GenObjNest_000b076c_1, arg_b->f_c)->f_3 == '\x04')
  {
    return;
  }
  r2_fn_000c0754((((void *)( arg_b))) + 4, (((void *)( arg))) + 4);
  r2_fn_000b422c(GT_LOAD_P(void, arg_b->f_2c_ptr), arg_b->f_30, arg->f_30);
  return;
}
