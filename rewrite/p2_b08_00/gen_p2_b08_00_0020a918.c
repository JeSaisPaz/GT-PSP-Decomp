/* GT PSP EBOOT 0x0020a918 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020a918(float fvalue, float fvalue2, float fvalue3, float fvalue4, Arg4Object_88a08f *value5)
{
  float value_f;
  float scale_f;
  if (((fvalue3 <= 0.0f) || (fvalue2 <= 0.0f)) || (fvalue3 <= fvalue2))
  {
    value5->f32_18 = GenBitsF32((u32) 0x3f800000);
    value5->u8_1d = 0;
    value5->f32_14 = GenBitsF32((u32) 0);
    value5->u8_1c = 0;
  }
  else
  {
    value5->u8_1c = 1;
    scale_f = GenAddF(GenDivF(GenMulF(fvalue4, 0.5f), fvalue3), 1.1920929e-07f);
    value5->f32_14 = GenDivF(fvalue, fvalue3);
    value5->f32_18 = GenDivF(fvalue2, fvalue3);
    if (GenDivF(fvalue, fvalue3) <= scale_f)
    {
      value5->f32_14 = GenBitsF32((u32) 0);
      value5->u8_1c = 0;
    }
    value_f = GenSubF(1.0f, value5->f32_18);
    value5->u8_1d = 1;
    if (GenSubF(value_f, scale_f) <= value5->f32_14)
    {
      value5->f32_14 = value_f;
      value5->u8_1d = 0;
      return;
    }
  }
  return;
}
