/* GT PSP EBOOT 0x00369564 - leaf helper */
#include "gen_bulk2_33_h.h"

float fn_str_hbinaryreader_00369564(float fvalue, float fvalue2)
{
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue3 = GenAbsF(fvalue);
  if ((gt_fpu_bits(fvalue3) < 0x32000000) && (((s32) fvalue) == 0))
  {
    return gen_data_004b24c0;
  }
  fvalue5 = fvalue * fvalue;
  fvalue4 = fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b24c4) + gen_data_004b24c8)) - gen_data_004b24cc)) + gen_data_004b24d0)) - gen_data_004b24d4)) + gen_data_004b24d8);
  if (gt_fpu_bits(fvalue3) < 0x3e99999a)
  {
    return gen_data_004b24c0 - ((fvalue5 * gen_data_004b24dc) - ((fvalue5 * fvalue4) - (fvalue * fvalue2)));
  }
  if (gt_fpu_bits(fvalue3) < 0x3f480001)
  {
    return (gen_data_004b24c0 - GenBitsF32(gt_fpu_bits(fvalue3) - 0x1000000U)) - (((fvalue5 * gen_data_004b24dc) - GenBitsF32(gt_fpu_bits(fvalue3) - 0x1000000U)) - ((fvalue5 * fvalue4) - (fvalue * fvalue2)));
  }
  return gen_data_004b24e4 - (((fvalue5 * gen_data_004b24dc) - gen_data_004b24e0) - ((fvalue5 * fvalue4) - (fvalue * fvalue2)));
}
