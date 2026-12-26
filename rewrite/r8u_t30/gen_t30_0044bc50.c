/* GT PSP EBOOT 0x0044bc50 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0044bc50(u32 value, s32 value2, u32 value3, GenFp_0044bc50_object4 object4)
{
  s32 offset;
  s32 offset2;
  float fvalue;
  u32 result;
  value2 = value2 + (-1);
  if (value2 != 0)
  {
    offset2 = 0;
    offset = value2;
    do
    {
      fvalue = (float) gen_callee_0031af70(value3);
      offset2 = offset2 + 1;
      fvalue = gt_fpu_mul(fvalue, (float) (offset + 1));
      result = (u32) gt_fpu_trunc_w(fvalue);
      if (2.1474836e+09f <= fvalue)
      {
        result = gt_fpu_trunc_w(gt_fpu_sub(fvalue, 2.1474836e+09f)) | 0x80000000;
      }
      (*object4)(value, offset, result);
      offset = offset + (-1);
    }
    while (value2 != offset2);
  }
  return;
}

