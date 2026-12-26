/* GT PSP EBOOT 0x001d38b0 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d38b0(float fvalue, float fvalue2, float fvalue3)
{
  fvalue = GenAddF(fvalue, fvalue);
  if (!((fvalue) < (1.0f)))
  {
    return GenAddF(GenMulF(GenMulF(fvalue3, 0.5f), GenAddF(GenSqrtF(GenSubF(1.0f, GenMulF(GenSubF(fvalue, 2.0f), GenSubF(fvalue, 2.0f)))), 1.0f)), fvalue2);
  }
  return GenAddF(fvalue2, GenMulF(GenMulF(fvalue3, -0.5f), GenSubF(GenSqrtF(GenSubF(1.0f, GenMulF(fvalue, fvalue))), 1.0f)));
}
