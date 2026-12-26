/* GT PSP EBOOT 0x001d3110 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d3110(float fvalue, float fvalue2, float fvalue3)
{
  fvalue3 = GenMulF(fvalue3, 0.5f);
  if (!((fvalue) < (0.5f)))
  {
    return FUN_001d3060(GenSubF(GenAddF(fvalue, fvalue), 1.0f), GenAddF(fvalue3, fvalue2), fvalue3);
  }
  return FUN_001d307c(GenAddF(fvalue, fvalue), fvalue2, fvalue3);
}
