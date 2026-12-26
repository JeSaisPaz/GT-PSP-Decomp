/* GT PSP EBOOT 0x001d31f4 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d31f4(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  value_f = (float) FUN_003622c4(GenMulF(fvalue, 3.1415927f));
  return GenAddF(GenMulF(GenMulF(fvalue3, -0.5f), GenSubF(value_f, 1.0f)), fvalue2);
}
