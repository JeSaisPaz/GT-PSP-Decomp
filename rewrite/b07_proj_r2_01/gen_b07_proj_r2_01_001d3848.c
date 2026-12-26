/* GT PSP EBOOT 0x001d3848 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d3848(float fvalue, float fvalue2, float fvalue3)
{
  return GenAddF(GenMulF(GenSqrtF(GenSubF(1.0f, GenMulF(GenSubF(fvalue, 1.0f), GenSubF(fvalue, 1.0f)))), fvalue3), fvalue2);
}
