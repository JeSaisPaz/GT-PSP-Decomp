/* GT PSP EBOOT 0x001d31ac - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d31ac(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  value_f = (float) FUN_00362524(GenMulF(fvalue, 1.5707964f));
  return GenAddF(GenMulF(value_f, fvalue3), fvalue2);
}
