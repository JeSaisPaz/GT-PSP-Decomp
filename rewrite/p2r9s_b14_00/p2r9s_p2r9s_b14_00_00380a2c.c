/* GT PSP EBOOT 0x00380a2c - leaf helper */
#include "p2r9s_b14_00.h"
float p2r9s_p2r9s_b14_00_00380a2c(float fvalue, float fvalue2)
{
  float value_f;
  float scale_f;
  if (fvalue2 == 0.0f)
  {
    value_f = gen_fdata_004b2250;
  }
  else
  {
    value_f = 0.0f;
    if (fvalue != 0.0f)
    {
      scale_f = GenAbsF(fvalue);
      if (scale_f != gen_fdata_004b2250)
      {
        value_f = (float) FUN_003806c0(scale_f);
        scale_f = (float) FUN_00380954(GenMulF(fvalue2, value_f));
      }
      value_f = scale_f;
      if ((fvalue < 0.0f) && ((value_f = GenBitsF32(0xff80ffffu), ((s32) gt_fpu_ceil_w(fvalue2)) == ((s32) gt_fpu_floor_w(fvalue2)))))
      {
        if ((gt_fpu_trunc_w(fvalue2) & 1U) != 0)
        {
          scale_f = GenNegF(scale_f);
        }
        value_f = scale_f;
      }
    }
  }
  return value_f;
}
