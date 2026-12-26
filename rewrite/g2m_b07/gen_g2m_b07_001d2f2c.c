/* GT PSP EBOOT 0x001d2f2c - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d2f2c(float fvalue, float fvalue2, float fvalue3)
{
  fvalue3 = GenMulF(fvalue3, 0.5f);
  if (!((fvalue) < (0.5f)))
  {
    return FUN_001d2e9c(GenSubF(GenAddF(fvalue, fvalue), 1.0f), GenAddF(fvalue3, fvalue2), fvalue3);
  }
  return FUN_001d2eac(GenAddF(fvalue, fvalue), fvalue2, fvalue3);
}
