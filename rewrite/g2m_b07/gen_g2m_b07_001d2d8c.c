/* GT PSP EBOOT 0x001d2d8c - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d2d8c(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  if (fvalue != 0.0f)
  {
    if (fvalue == 1.0f)
    {
      fvalue2 = GenAddF(fvalue2, fvalue3);
    }
    else
    {
      value_f = GenSubF(GenAddF(fvalue, fvalue), 1.0f);
      if (GenAddF(fvalue, fvalue) < 1.0f)
      {
        value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(value_f, 10.0f));
        fvalue2 = GenAddF(fvalue2, GenMulF(GenMulF(fvalue3, 0.5f), value_f));
      }
      else
      {
        value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(value_f, -10.0f));
        fvalue2 = GenAddF(fvalue2, GenMulF(GenMulF(fvalue3, 0.5f), GenSubF(2.0f, value_f)));
      }
    }
  }
  return fvalue2;
}
