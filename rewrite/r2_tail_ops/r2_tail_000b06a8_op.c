/* GT PSP EBOOT 0x000b06a8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b06a8_op(GenObj_t08_arg0_77f738 *arg)
{
  float *ref;
  void *ref_b;
  r2_fn_000b1534(arg->f_30, (((void *)( arg))) + 8);
  if (GT_LOAD_P(GenObj_t08_GenObjNest_000b06a8_1, arg->f_c)->f_3 == '\x04')
  {
    return;
  }
  ref_b = ((void *)( GT_LOAD_P(void, arg->f_30_ptr)));
  ref = r2_fn_c_000db13c(arg->f_10, arg->f_14);
  r2_fn_000b1670(*ref, ref_b, GT_LOAD_P(void, arg->f_20_ptr));
  r2_fn_000bf7c0((((void *)( arg))) + 4);
  r2_fn_000b1d94(arg->f_2c);
  return;
}
