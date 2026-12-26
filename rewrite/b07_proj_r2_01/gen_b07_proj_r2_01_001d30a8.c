/* GT PSP EBOOT 0x001d30a8 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d30a8(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  fvalue = GenAddF(fvalue, fvalue);
  value_f = GenSubF(fvalue, 2.0f);
  if (!((fvalue) < (1.0f)))
  {
    return GenAddF(GenMulF(GenMulF(fvalue3, 0.5f), GenAddF(GenMulF(GenMulF(GenMulF(GenMulF(value_f, value_f), value_f), value_f), value_f), 2.0f)), fvalue2);
  }
  return GenAddF(fvalue2, GenMulF(fvalue, GenMulF(fvalue, GenMulF(fvalue, GenMulF(fvalue, GenMulF(fvalue, GenMulF(fvalue3, 0.5f)))))));
}
