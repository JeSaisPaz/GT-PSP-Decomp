/* GT PSP EBOOT 0x000f3a88 - leaf helper */
#include "p2r9g_b03_00.h"
float p2r9g_p2r9g_b03_00_000f3a88(float fvalue, float fvalue2)
{
  u32 word;
  float value_f;
  float scale_f;
  float ratio_f;
  value_f = GenAbsF(fvalue);
  scale_f = GenAbsF(fvalue2);
  if (value_f < scale_f)
  {
    word = 4;
    if (scale_f == 0.0f)
    {
      return 0.0f;
    }
    scale_f = GenDivF(value_f, scale_f);
  }
  else
  {
    word = 0;
    if (value_f == 0.0f)
    {
      return 0.0f;
    }
    scale_f = GenDivF(scale_f, value_f);
  }
  if (fvalue < 0.0f)
  {
    word = word | 1;
  }
  if (fvalue2 < 0.0f)
  {
    word = word | 2;
  }
  ratio_f = fn_str_hbinaryreader_00361f0c(scale_f);
  return GenAddF(gen_arrfloat_004d97c4[word], GenMulF(ratio_f, gen_arrfloat_004d97a4[word]));
}
