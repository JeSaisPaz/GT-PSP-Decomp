/* GT PSP EBOOT 0x000ff6ac - leaf helper */
#include "p2_b03_01.h"
u32 gen_p2_b03_01_000ff6ac(float value, float value2, float value3, u32 value4)
{
  u32 word;
  float value_f;
  float scale_f;
  float ratio_f;
  value_f = (float) FUN_d2ce_000ff568(value3, value2, gt_ptr_from_u32(value4), 0);
  scale_f = (float) FUN_fa84_000ff568(value2, value, value4, 0);
  ratio_f = (float) FUN_fa84_000ff568(value3, value, value4, 0);
  if ((((value_f <= 0.0f) || ((word = 1, 0.0f <= scale_f))) || (ratio_f < 0.0f)) && (((0.0f <= value_f) || ((word = 0xffffffff, scale_f <= 0.0f))) || (0.0f < ratio_f)))
  {
    word = 0;
  }
  return word;
}
