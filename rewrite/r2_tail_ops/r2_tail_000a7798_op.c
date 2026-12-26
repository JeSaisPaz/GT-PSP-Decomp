/* GT PSP EBOOT 0x000a7798 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a7798_op(GenObj_t02_arg0_a3bb72 *arg, GenObj_t02_arg1_f3dcf6 *arg_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  GenFrame_000a7798 frame;
  s32 index;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  arg = (((void *)( arg))) + 0x60;
  r2_fn_00363c24(arg_b->f_10, &frame.f_20, frame.f_1c);
  fvalue3 = arg_b->f_8;
  fvalue4 = arg_b->f_4;
  index = 0;
  do
  {
    fvalue = arg->f_4;
    fvalue2 = arg->f_8;
    if (arg_c == '\0')
    {
      arg->f_20 = GenAddF(fvalue3, GenAddF(GenMulF(fvalue, frame.f_20), GenMulF(fvalue2, frame.f_1c[0])));
      arg->f_1c = GenAddF(fvalue4, GenSubF(GenMulF(fvalue, frame.f_1c[0]), GenMulF(fvalue2, frame.f_20)));
    }
    else
    {
      arg->f_18 = GenAddF(fvalue3, GenAddF(GenMulF(fvalue, frame.f_20), GenMulF(fvalue2, frame.f_1c[0])));
      arg->f_14 = GenAddF(fvalue4, GenSubF(GenMulF(fvalue, frame.f_1c[0]), GenMulF(fvalue2, frame.f_20)));
    }
    index = index + 1;
    arg = (((void *)( arg))) + 0x44;
  }
  while (index != 8);
  return;
}
