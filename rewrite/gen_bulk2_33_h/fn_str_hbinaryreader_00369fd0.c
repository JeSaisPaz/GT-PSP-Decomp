/* GT PSP EBOOT 0x00369fd0 - leaf helper */
#include "gen_bulk2_33_h.h"

float fn_str_hbinaryreader_00369fd0(float fvalue, float fvalue2, s32 value3)
{
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  s32 abs_bits;
  fvalue4 = GenAbsF(fvalue);
  abs_bits = (s32) gt_fpu_bits(fvalue4);
  fvalue3 = fvalue;
  if (abs_bits < 0x31800000)
  {
    if (gt_fpu_trunc_w(fvalue) == 0)
    {
      if ((fvalue4 == 0.0f) && (value3 == (-1)))
      {
        fvalue4 = (float) gen_callee_003623a4(fvalue);
        return gen_data_004b2520 / fvalue4;
      }
      if (value3 == 1)
      {
        return fvalue;
      }
      return gen_data_004b2524 / fvalue;
    }
  }
  else
  {
    if (abs_bits < 0x3f2ca140)
    {
      fvalue6 = fvalue * fvalue;
      goto label_1;
    }
    fvalue6 = fvalue;
    if (((s32) gt_fpu_bits(fvalue)) < 0)
    {
      fvalue6 = -fvalue;
      fvalue2 = -fvalue2;
    }
    fvalue3 = gen_data_004b252c - fvalue2;
    fvalue2 = 0.0f;
    fvalue3 = (gen_data_004b2528 - fvalue6) + fvalue3;
  }
  fvalue6 = fvalue3 * fvalue3;
  label_1:
  fvalue5 = fvalue6 * fvalue6;

  fvalue7 = (fvalue2 + (fvalue6 * (fvalue2 + ((fvalue3 * fvalue6) * (((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b2530) + gen_data_004b2534)) + gen_data_004b2538)) + gen_data_004b253c)) + gen_data_004b2540)) + gen_data_004b2544) + (fvalue6 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b2548) + gen_data_004b254c)) + gen_data_004b2550)) + gen_data_004b2554)) + gen_data_004b2558)) + gen_data_004b255c))))))) + ((fvalue3 * fvalue6) * gen_data_004b2560);
  fvalue6 = fvalue3 + fvalue7;
  if (0x3f2ca13f < abs_bits)
  {
    return ((float) ((s32) (1 - ((gt_fpu_bits(fvalue) >> 0x1e) & 2U)))) * (((float) value3) + ((fvalue3 - (((fvalue6 * fvalue6) / (fvalue6 + ((float) value3))) - fvalue7)) * gen_data_004b2564));
  }
  if (value3 == 1)
  {
    return fvalue6;
  }
  fvalue4 = GenBitsF32(gt_fpu_bits(gen_data_004b2524 / fvalue6) & 0xfffff000);
  fvalue5 = GenBitsF32(gt_fpu_bits(fvalue6) & 0xfffff000);
  return fvalue4 + ((gen_data_004b2524 / fvalue6) * (((fvalue5 * fvalue4) + gen_data_004b2520) + ((fvalue7 - (fvalue5 - fvalue3)) * fvalue4)));
}
