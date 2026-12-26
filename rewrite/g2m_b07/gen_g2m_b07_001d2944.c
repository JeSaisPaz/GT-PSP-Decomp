/* GT PSP EBOOT 0x001d2944 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d2944(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  float scale_f;
  scale_f = 0.5f;
  if (fvalue < 0.5f)
  {
    value_f = (float) FUN_001d28fc(GenAddF(fvalue, fvalue), 0.0f, fvalue3);
    value_f = GenMulF(value_f, scale_f);
  }
  else
  {
    value_f = (float) FUN_8982_001d2804(GenSubF(GenAddF(fvalue, fvalue), 1.0f), 0.0f, fvalue3);
    value_f = GenAddF(GenMulF(value_f, scale_f), GenMulF(fvalue3, scale_f));
  }
  return GenAddF(value_f, fvalue2);
}
