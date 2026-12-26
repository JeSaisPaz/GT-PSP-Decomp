/* GT PSP EBOOT 0x0036acc4 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_0036acc4(float fvalue, s32 value2)
{
  float fvalue2;
  float fvalue3;
  s32 offset;
  u32 offset2;
  float fvalue4;
  fvalue3 = gen_data_004b25c4;
  fvalue2 = gen_data_004b25c0;
  fvalue4 = GenAbsF(fvalue);
  offset2 = (gt_fpu_bits(fvalue4)) >> 0x17;
  if (gt_fpu_bits(fvalue4) == 0)
  {
    return fvalue;
  }
  if (0x7f7fffff < (gt_fpu_bits(fvalue4)))
  {
    return fvalue + fvalue;
  }
  if ((gt_fpu_bits(fvalue4)) < 0x800000)
  {
    fvalue = fvalue * gen_data_004b25bc;
    offset2 = (((gt_fpu_bits(fvalue) & 0x7fffffffu)) >> 0x17) - 0x19;
    if (value2 < (-50000))
    {
      return fvalue * gen_data_004b25c0;
    }
  }
  offset = offset2 + value2;
  if (offset < 0xff)
  {
    if (0 < offset)
    {
      return GenBitsF32(((gt_fpu_bits(fvalue)) & 0x807fffff) | (offset * 0x800000));
    }
    if ((-0x17) < offset)
    {
      return (GenBitsF32(((gt_fpu_bits(fvalue)) & 0x807fffff) | ((offset + 0x19) * 0x800000))) * gen_data_004b25c8;
    }
    if (value2 < 0xc351)
    {
      fvalue4 = (float) gen_callee_0036ae30(gen_data_004b25c0, fvalue);
      return fvalue4 * fvalue2;
    }
  }
  fvalue4 = (float) gen_callee_0036ae30(gen_data_004b25c4, fvalue);
  return fvalue4 * fvalue3;
}
