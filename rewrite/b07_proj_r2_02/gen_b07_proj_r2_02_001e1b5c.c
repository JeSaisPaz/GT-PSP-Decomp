/* GT PSP EBOOT 0x001e1b5c - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e1b5c(float fvalue, float fvalue2, float fvalue3, float fvalue4, Arg4Object_326c15 *value5)
{
  float value_f;
  value_f = GenSubF(fvalue, fvalue2);
  if (((value5->u32_150 & 0x10) == 0) || (GenAbsF(fvalue3) < GenAbsF(value_f)))
  {
    if (!(GenAbsF(GenMulF(value_f, fvalue4)) < 0.01f))
    {
      fvalue = GenAddF(fvalue2, GenMulF(value_f, fvalue4));
    }
  }
  else
  {
    fvalue4 = GenMulF(GenAbsF(fvalue3), fvalue4);
    if (0.0f < value_f)
    {
      fvalue2 = GenAddF(fvalue2, fvalue4);
    }
    else
    {
      fvalue2 = GenSubF(fvalue2, fvalue4);
    }
    if (!(GenAbsF(GenSubF(fvalue, fvalue2)) <= fvalue4))
    {
      return fvalue2;
    }
  }
  return fvalue;
}
