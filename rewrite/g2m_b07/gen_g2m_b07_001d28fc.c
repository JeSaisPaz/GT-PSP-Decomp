/* GT PSP EBOOT 0x001d28fc - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d28fc(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  value_f = (float) FUN_001d2804(GenSubF(1.0f, fvalue), 0.0f, fvalue3);
  return GenAddF(GenSubF(fvalue3, value_f), fvalue2);
}
