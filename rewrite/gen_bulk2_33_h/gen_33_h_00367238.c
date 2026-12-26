/* GT PSP EBOOT 0x00367238 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_00367238(float fvalue)
{
  s32 offset;
  s32 offset2;
  float fvalue2;
  float fvalue3;
  if (GenAbsF(fvalue) == 0.0f)
  {
    return gen_data_004b23f8 / 0.0f;
  }
  if (((s32) gt_fpu_bits(fvalue)) < 0)
  {
    return (fvalue - fvalue) / 0.0f;
  }
  if (0x7f7fffff < ((s32) gt_fpu_bits(fvalue)))
  {
    return fvalue + fvalue;
  }
  offset2 = 0;
  if (((s32) gt_fpu_bits(fvalue)) < 0x800000)
  {
    offset2 = -0x19;
    fvalue = fvalue * gen_data_004b23fc;
  }
  offset = (offset2 + (((s32) gt_fpu_bits(fvalue)) >> 0x17)) + (-0x7f);
  offset2 = offset >> 0x1f;
  fvalue3 = (float) (offset - offset2);
  fvalue2 = (float) gen_callee2_00366f7c(gt_fpu_from_bits((gt_fpu_bits(fvalue) & 0x7fffff) | ((u32) (offset2 + 0x7f) << 23)));
  return ((fvalue3 * gen_data_004b2400) + (fvalue2 * gen_data_004b2404)) + (fvalue3 * gen_data_004b2408);
}
