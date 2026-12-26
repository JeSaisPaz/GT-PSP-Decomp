/* GT PSP EBOOT 0x001d2ecc - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2ecc(float fvalue, float fvalue2, float fvalue3)
{
  fvalue = GenAddF(fvalue, fvalue);
  if (!((fvalue) < (1.0f)))
  {
    return GenAddF(GenMulF(GenMulF(fvalue3, -0.5f), GenSubF(GenMulF(GenSubF(fvalue, 1.0f), GenSubF(GenSubF(fvalue, 1.0f), 2.0f)), 1.0f)), fvalue2);
  }
  return GenAddF(fvalue2, GenMulF(fvalue, GenMulF(fvalue, GenMulF(fvalue3, 0.5f))));
}
