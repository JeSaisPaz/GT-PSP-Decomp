/* GT PSP EBOOT 0x001d3824 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d3824(float fvalue, float fvalue2, float fvalue3)
{
  return GenSubF(fvalue2, GenMulF(fvalue3, GenSubF(GenSqrtF(GenSubF(1.0f, GenMulF(fvalue, fvalue))), 1.0f)));
}
