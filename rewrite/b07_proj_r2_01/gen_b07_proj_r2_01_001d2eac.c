/* GT PSP EBOOT 0x001d2eac - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2eac(float fvalue, float fvalue2, float fvalue3)
{
  return GenAddF(GenMulF(GenMulF(GenNegF(fvalue3), fvalue), GenSubF(fvalue, 2.0f)), fvalue2);
}
