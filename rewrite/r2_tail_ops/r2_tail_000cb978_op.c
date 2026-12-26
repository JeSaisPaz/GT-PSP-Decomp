/* GT PSP EBOOT 0x000cb978 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000cb978_op(GenObj_t06_arg0_c0d21f *arg)
{
  float fvalue;
  float fvalue2;
  fvalue = GenBitsF32(((u32)( 0)));
  if (arg->f_64 <= arg->f_c0)
  {
    fvalue = arg->f_b8;
    fvalue2 = (float) r2_fn_000cb8b0(arg);
    fvalue = GenBitsF32(((u32)( gt_fpu_trunc_w(GenMulF((float) fvalue, fvalue2)))));
  }
  return fvalue;
}
