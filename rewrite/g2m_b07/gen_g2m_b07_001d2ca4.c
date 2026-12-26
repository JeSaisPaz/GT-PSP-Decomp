/* GT PSP EBOOT 0x001d2ca4 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d2ca4(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  if (fvalue != 0.0f)
  {
    value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(GenSubF(fvalue, 1.0f), 10.0f));
    fvalue2 = GenAddF(fvalue2, GenMulF(value_f, fvalue3));
  }
  return fvalue2;
}
