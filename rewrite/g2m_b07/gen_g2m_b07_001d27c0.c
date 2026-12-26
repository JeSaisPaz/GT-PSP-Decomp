/* GT PSP EBOOT 0x001d27c0 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d27c0(float fvalue, float fvalue2, float fvalue3, float fvalue4)
{
  fvalue3 = GenMulF(fvalue3, 0.5f);
  if (!((fvalue) < (0.5f)))
  {
    return FUN_001d26d8(GenSubF(GenAddF(fvalue, fvalue), 1.0f), GenAddF(fvalue3, fvalue2), fvalue3, fvalue4);
  }
  return FUN_001d2700(GenAddF(fvalue, fvalue), fvalue2, fvalue3, fvalue4);
}
