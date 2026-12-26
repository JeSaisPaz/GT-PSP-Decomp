/* GT PSP EBOOT 0x001d3920 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d3920(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5)
{
  float value_f;
  float scale_f;
  if (fvalue != 0.0f)
  {
    if (fvalue == 1.0f)
    {
      fvalue2 = GenAddF(fvalue2, fvalue3);
    }
    else
    {
      if (fvalue5 == 0.0f)
      {
        fvalue5 = 0.3f;
      }
      if ((fvalue4 == 0.0f) || (fvalue4 < GenAbsF(fvalue3)))
      {
        scale_f = GenMulF(fvalue5, 0.25f);
        fvalue4 = fvalue3;
      }
      else
      {
        scale_f = (float) fn_str_hbinaryreader_00362e88(GenDivF(fvalue3, fvalue4));
        scale_f = GenMulF(GenDivF(fvalue5, 6.2831855f), scale_f);
      }
      value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(GenSubF(fvalue, 1.0f), 10.0f));
      fvalue4 = GenMulF(fvalue4, value_f);
      scale_f = (float) FUN_00362524(GenDivF(GenMulF(GenSubF(GenSubF(fvalue, 1.0f), scale_f), -6.2831855f), fvalue5));
      fvalue2 = GenAddF(fvalue2, GenMulF(fvalue4, scale_f));
    }
  }
  return fvalue2;
}
