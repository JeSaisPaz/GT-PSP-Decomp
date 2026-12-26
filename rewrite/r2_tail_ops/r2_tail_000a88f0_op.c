/* GT PSP EBOOT 0x000a88f0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a88f0_op(GenObj_t14_arg0_c543c4 *arg)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  arg->f_2c = arg->f_3c;
  fvalue5 = GenMulF(GenSubF(arg->f_18, arg->f_4), arg->f_434);
  arg->f_30 = arg->f_40;
  r2_fn_00346560(fvalue5, &arg->f_2c);
  arg->f_1c = arg->f_8;
  arg->f_34 = GenMulF(fvalue5, arg->f_44);
  arg->f_38 = GenMulF(fvalue5, arg->f_48);
  arg->f_20 = arg->f_c;
  r2_fn_00346c0c(&arg->f_1c, &arg->f_1c, &arg->f_2c);
  arg->f_24 = GenAddF(arg->f_10, arg->f_34);
  arg->f_28 = GenAddF(arg->f_14, arg->f_38);
  fvalue5 = arg->f_20;
  if (arg->f_2c < 0.0f)
  {
    fvalue2 = arg->f_3c4;
    fvalue3 = GenSubF(arg->f_1c, fvalue2);
    fvalue4 = GenAddF(arg->f_8, fvalue2);
  }
  else
  {
    fvalue2 = arg->f_3c4;
    fvalue3 = GenSubF(arg->f_8, fvalue2);
    fvalue4 = GenAddF(arg->f_1c, fvalue2);
  }
  fvalue = arg->f_c;
  if (arg->f_30 < 0.0f)
  {
    fvalue = fvalue5;
    fvalue5 = arg->f_c;
  }
  arg->f_4c = fvalue3;
  arg->f_50 = GenSubF(fvalue, fvalue2);
  arg->f_54 = fvalue4;
  arg->f_58 = GenAddF(fvalue5, fvalue2);
  arg->f_5c = GenSubF(arg->f_54, arg->f_4c);
  arg->f_60 = GenSubF(arg->f_58, arg->f_50);
  r2_fn_000a7798(arg, &arg->f_18, 0);
  arg->f_43b = 0;
  arg->f_439 = 0;
  arg->f_43a = 0;
  return;
}
