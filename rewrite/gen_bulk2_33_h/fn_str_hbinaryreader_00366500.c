/* GT PSP EBOOT 0x00366500 - leaf helper */
#include "gen_bulk2_33_h.h"

float fn_str_hbinaryreader_00366500(float fvalue)
{
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue3 = GenAbsF(fvalue);
  if (fvalue3 == 1.0f)
  {
    return (fvalue * gen_data_004b2310) + (fvalue * gen_data_004b2314);
  }
  if ((gt_fpu_bits(fvalue3)) < 0x3f800001)
  {
    if ((gt_fpu_bits(fvalue3)) < 0x3f000000)
    {
      if (0x31ffffff < (gt_fpu_bits(fvalue3)))
      {
        fvalue3 = fvalue * fvalue;
        return fvalue + (fvalue * ((fvalue3 * ((fvalue3 * ((fvalue3 * ((fvalue3 * ((fvalue3 * ((fvalue3 * gen_data_004b2320) + gen_data_004b2324)) - gen_data_004b2328)) + gen_data_004b232c)) - gen_data_004b2330)) + gen_data_004b2334)) / ((fvalue3 * ((fvalue3 * ((fvalue3 * ((fvalue3 * gen_data_004b2338) - gen_data_004b233c)) + gen_data_004b2340)) - gen_data_004b2344)) + gen_data_004b231c)));
      }
      if (gen_data_004b231c < (fvalue + gen_data_004b2318))
      {
        return fvalue;
      }
    }
    fvalue2 = (float) gen_callee_003623a4(fvalue);
    fvalue5 = (gen_data_004b231c - fvalue2) * gen_data_004b2348;
    fvalue6 = (fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b2338) - gen_data_004b233c)) + gen_data_004b2340)) - gen_data_004b2344)) + gen_data_004b231c;
    fvalue4 = fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b2320) + gen_data_004b2324)) - gen_data_004b2328)) + gen_data_004b232c)) - gen_data_004b2330)) + gen_data_004b2334);
    fvalue2 = (float) gen_callee_00368020(fvalue5);
    if ((gt_fpu_bits(fvalue3)) < 0x3f79999a)
    {
      fvalue3 = gt_fpu_from_bits((gt_fpu_bits(fvalue2)) & 0xfffff000);
      fvalue3 = gen_data_004b2354 - ((((fvalue4 / fvalue6) * (fvalue2 + fvalue2)) - ((((fvalue5 - (fvalue3 * fvalue3)) / (fvalue2 + fvalue3)) * gen_data_004b2350) - gen_data_004b234c)) - ((fvalue3 * gen_data_004b2350) + gen_data_004b2354));
    }
    else
    {
      fvalue2 = fvalue2 + (fvalue2 * (fvalue4 / fvalue6));
      fvalue3 = gen_data_004b2310 - ((fvalue2 + fvalue2) + gen_data_004b234c);
    }
    if (((s32) gt_fpu_bits(fvalue)) < 1)
    {
      fvalue3 = -fvalue3;
    }
  }
  else
  {
    fvalue3 = (fvalue - fvalue) / (fvalue - fvalue);
  }
  return fvalue3;
}
