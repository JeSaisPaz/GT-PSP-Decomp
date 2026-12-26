/* GT PSP EBOOT 0x001c97ec - leaf helper */
#include "b07_proj_r2_00.h"
float gen_b07_proj_r2_00_001c97ec(float fvalue, float fvalue2, float fvalue3, float fvalue4, Arg4Object_30b5b8 *value5)
{
  float value_f;
  value_f = GenSubF(fvalue, fvalue2);
  if (((value5->u32_14c & 0x20) == 0) || (GenAbsF(fvalue3) < GenAbsF(value_f)))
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
