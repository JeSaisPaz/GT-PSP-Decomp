/* GT PSP EBOOT 0x000ff5b4 - leaf helper */
#include "p2_b03_01.h"
float gen_p2_b03_01_000ff5b4(float value, float value2, float value3, u32 value4)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  value_f = (float) FUN_d2ce_000ff568(value3, value2, gt_ptr_from_u32(value4), 0);
  scale_f = (float) FUN_fa84_000ff568(value2, value, value4, 0);
  ratio_f = (float) FUN_fa84_000ff568(value3, value, value4, 0);
  factor_f = 0.0f;
  if (((value_f <= 0.0f) || (0.0f <= scale_f)) || (ratio_f < 0.0f))
  {
    if (((value_f < 0.0f) && (0.0f < scale_f)) && (ratio_f <= 0.0f))
    {
      factor_f = GenDivF(scale_f, value_f);
    }
  }
  else
  {
    factor_f = GenDivF(GenNegF(scale_f), value_f);
  }
  return factor_f;
}
