/* GT PSP EBOOT 0x001d36dc - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d36dc(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5)
{
  float value_f;
  float scale_f;
  /* easing table entry: (t, f13, f14, f15, f16); this curve ignores f13/f14 */
  (void) fvalue2;
  (void) fvalue3;
  value_f = 0.0f;
  if ((fvalue4 == 0.0f) && (fvalue5 == 0.0f))
  {
    return fvalue;
  }
  if (fvalue4 < 0.0f)
  {
    fvalue4 = GenNegF(fvalue4);
    if (fvalue < fvalue5)
    {
      if (0.0f < fvalue5)
      {
        value_f = GenSubF(GenDivF(fvalue, fvalue5), 1.0f);
        value_f = GenMulF(fvalue5, GenAddF(GenMulF(GenMulF(value_f, value_f), value_f), 1.0f));
      }
      goto label_1;
    }
    value_f = GenSubF(1.0f, fvalue5);
    scale_f = 0.0f;
    if (0.0f < value_f)
    {
      scale_f = GenDivF(GenSubF(fvalue, fvalue5), value_f);
      scale_f = GenMulF(value_f, GenMulF(scale_f, GenMulF(scale_f, scale_f)));
    }
  }
  else
  {
    if (fvalue4 <= 0.0f)
    {
      return fvalue;
    }
    scale_f = 0.0f;
    if (fvalue < fvalue5)
    {
      if (0.0f < fvalue5)
      {
        value_f = GenDivF(fvalue, fvalue5);
        value_f = GenMulF(fvalue5, GenMulF(value_f, GenMulF(value_f, value_f)));
      }
      goto label_1;
    }
    value_f = GenSubF(1.0f, fvalue5);
    if (0.0f < value_f)
    {
      scale_f = GenSubF(GenDivF(GenSubF(fvalue, fvalue5), value_f), 1.0f);
      scale_f = GenMulF(value_f, GenAddF(GenMulF(GenMulF(scale_f, scale_f), scale_f), 1.0f));
    }
  }
  value_f = GenAddF(scale_f, fvalue5);
  label_1:
  return GenAddF(GenMulF(value_f, fvalue4), GenMulF(fvalue, GenSubF(1.0f, fvalue4)));

}
