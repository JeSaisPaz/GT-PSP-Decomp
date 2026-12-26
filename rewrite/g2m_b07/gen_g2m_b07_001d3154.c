/* GT PSP EBOOT 0x001d3154 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d3154(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  float scale_f;
  scale_f = GenNegF(fvalue3);
  value_f = (float) FUN_003622c4(GenMulF(fvalue, 1.5707964f));
  return GenAddF(GenAddF(fvalue3, GenMulF(scale_f, value_f)), fvalue2);
}
