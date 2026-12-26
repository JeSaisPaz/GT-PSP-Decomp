/* GT PSP EBOOT 0x001d2f88 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2f88(float fvalue, float fvalue2, float fvalue3)
{
  fvalue = GenSubF(fvalue, 1.0f);
  return GenSubF(fvalue2, GenMulF(fvalue3, GenSubF(GenMulF(GenMulF(GenMulF(fvalue, fvalue), fvalue), fvalue), 1.0f)));
}
