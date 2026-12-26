/* GT PSP EBOOT 0x000a85ac - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a85ac_op(float fvalue, GenObj_t09_arg1_810c9b *arg_b)
{
  float fvalue2;
  float fvalue3;
  fvalue3 = 0.0f;
  fvalue2 = GenSubF(arg_b->f_18, arg_b->f_4);
  if (fvalue2 != 0.0f)
  {
    fvalue3 = GenDivF(GenSubF(fvalue, arg_b->f_4), fvalue2);
  }
  arg_b->f_4 = fvalue;
  r2_fn_a_00346560(fvalue3, (((void *)( arg_b))) + 0x2c);
  arg_b->f_34 = GenMulF(fvalue3, arg_b->f_34);
  arg_b->f_38 = GenMulF(fvalue3, arg_b->f_38);
  r2_fn_c_00346c0c((((void *)( arg_b))) + 8, (((void *)( arg_b))) + 8, (((void *)( arg_b))) + 0x2c);
  arg_b->f_10 = GenAddF(arg_b->f_10, arg_b->f_34);
  arg_b->f_14 = GenAddF(arg_b->f_14, arg_b->f_38);
  r2_fn_000a7798(arg_b, &arg_b->f_4, 1);
  return;
}
