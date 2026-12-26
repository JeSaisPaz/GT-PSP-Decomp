/* GT PSP EBOOT 0x001d2ae8 - leaf helper */
#include "g2m_b07.h"
float gen_g2m_b07_001d2ae8(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5)
{
  float value_f;
  float scale_f;
  if (fvalue != 0.0f)
  {
    fvalue = GenAddF(fvalue, fvalue);
    if (fvalue == 2.0f)
    {
      fvalue2 = GenAddF(fvalue2, fvalue3);
    }
    else
    {
      if (fvalue5 == 0.0f)
      {
        fvalue5 = 0.45000002f;
      }
      if ((fvalue4 == 0.0f) || (fvalue4 < GenAbsF(fvalue3)))
      {
        scale_f = GenMulF(fvalue5, 0.25f);
        fvalue4 = fvalue3;
      }
      else
      {
        scale_f = GenDivF(fvalue5, 6.2831855f);
        value_f = (float) fn_str_hbinaryreader_00362e88(GenDivF(fvalue3, fvalue4));
        scale_f = GenMulF(scale_f, value_f);
      }
      if (fvalue < 1.0f)
      {
        value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(GenSubF(fvalue, 1.0f), 10.0f));
        fvalue4 = GenMulF(fvalue4, value_f);
        value_f = (float) FUN_00362524(GenDivF(GenMulF(GenSubF(GenSubF(fvalue, 1.0f), scale_f), 6.2831855f), fvalue5));
        fvalue2 = GenAddF(fvalue2, GenMulF(GenMulF(fvalue4, value_f), -0.5f));
      }
      else
      {
        scale_f = GenSubF(GenSubF(fvalue, 1.0f), scale_f);
        value_f = (float) fn_str_hbinaryreader_00363720(GenBitsF32((u32) 0x40000000), GenMulF(GenSubF(fvalue, 1.0f), -10.0f));
        scale_f = (float) FUN_00362524(GenDivF(GenMulF(scale_f, 6.2831855f), fvalue5));
        fvalue2 = GenAddF(fvalue2, GenAddF(GenMulF(GenMulF(GenMulF(fvalue4, value_f), scale_f), 0.5f), fvalue3));
      }
    }
  }
  return fvalue2;
}
