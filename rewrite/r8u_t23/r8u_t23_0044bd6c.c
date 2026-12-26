/* GT PSP EBOOT 0x0044bd6c - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044bd6c(u32 value, u32 value2, u32 value3, GenFp_0044bd6c_object4 object4, GenObj_t23_arg4_cd63f9 *object5)
{
  u32 offset;
  u32 result;
  u32 offset2;
  u32 offset3;
  u32 state;
  u32 offset4;
  u32 offset5;
  float fvalue;
  offset5 = object5->f_4;
  state = object5->f_0;
  if (state <= value2)
  {
    value2 = value2 - offset5;
  }
  value2 = value2 - 1;
  if (value2 != 0)
  {
    offset3 = value2 + offset5;
    offset4 = 0;
    offset2 = value2;
    do
    {
      result = offset2;
      if (state <= offset2)
      {
        result = offset3;
      }
      fvalue = (float) gen_callee_0031af70(value3);
      offset = offset2 + 1;
      offset4 = offset4 + 1;
      offset3 = offset3 - 1;
      offset2 = offset2 - 1;
      fvalue = gt_fpu_mul(fvalue, (float) offset);
      offset = (u32) gt_fpu_trunc_w(fvalue);
      if (2.1474836e+09f <= fvalue)
      {
        offset = gt_fpu_trunc_w(gt_fpu_sub(fvalue, 2.1474836e+09f)) | 0x80000000;
      }
      if (state <= offset)
      {
        offset = offset + offset5;
      }
      (*object4)(value, result, offset);
    }
    while (value2 != offset4);
  }
  return;
}

