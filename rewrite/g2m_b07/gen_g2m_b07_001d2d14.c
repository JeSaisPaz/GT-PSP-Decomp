/* GT PSP EBOOT 0x001d2d14 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d2d14(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  if (fvalue == 1.0f)
  {
    fvalue2 = GenAddF(fvalue3, fvalue2);
  }
  else
  {
    value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(fvalue, -10.0f));
    fvalue2 = GenAddF(GenMulF(GenSubF(1.0f, value_f), fvalue3), fvalue2);
  }
  return fvalue2;
}
