/* GT PSP EBOOT 0x003661ac - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_003661ac(float fvalue)
{
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue4 = GenAbsF(fvalue);
  if (fvalue4 == 1.0f)
  {
    fvalue4 = 0.0f;
    if (((s32) gt_fpu_bits(fvalue)) < 1)
    {
      fvalue4 = gen_data_004b22c8;
    }
  }
  else
    if ((gt_fpu_bits(fvalue4)) < 0x3f800001)
  {
    if ((gt_fpu_bits(fvalue4)) < 0x3f000000)
    {
      if (0x23000000 < (gt_fpu_bits(fvalue4)))
      {
        fvalue4 = fvalue * fvalue;
        return gen_data_004b2300 - (fvalue - (gen_data_004b22fc - (fvalue * ((fvalue4 * ((fvalue4 * ((fvalue4 * ((fvalue4 * ((fvalue4 * ((fvalue4 * gen_data_004b22d0) + gen_data_004b22d4)) - gen_data_004b22d8)) + gen_data_004b22dc)) - gen_data_004b22e0)) + gen_data_004b22e4)) / ((fvalue4 * ((fvalue4 * ((fvalue4 * ((fvalue4 * gen_data_004b22e8) - gen_data_004b22ec)) + gen_data_004b22f0)) - gen_data_004b22f4)) + gen_data_004b22f8)))));
      }
      fvalue4 = gen_data_004b22cc;
    }
    else
    {
      if ((-1) < ((s32) gt_fpu_bits(fvalue)))
      {
        fvalue5 = (gen_data_004b22f8 - fvalue) * gen_data_004b2304;
        fvalue3 = gen_data_004b22f8;
        fvalue2 = (float) gen_callee_00368020(fvalue5);
        fvalue4 = gt_fpu_from_bits((gt_fpu_bits(fvalue2)) & 0xfffff000);
        fvalue4 = fvalue4 + (((fvalue5 - (fvalue4 * fvalue4)) / (fvalue2 + fvalue4)) + (fvalue2 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b22d0) + gen_data_004b22d4)) - gen_data_004b22d8)) + gen_data_004b22dc)) - gen_data_004b22e0)) + gen_data_004b22e4)) / ((fvalue5 * ((fvalue5 * ((fvalue5 * ((fvalue5 * gen_data_004b22e8) - gen_data_004b22ec)) + gen_data_004b22f0)) - gen_data_004b22f4)) + fvalue3))));
        return fvalue4 + fvalue4;
      }
      fvalue2 = (fvalue + gen_data_004b22f8) * gen_data_004b2304;
      fvalue4 = gen_data_004b22f8;
      fvalue3 = (float) gen_callee_00368020(fvalue2);
      fvalue4 = ((fvalue3 + ((fvalue3 * ((fvalue2 * ((fvalue2 * ((fvalue2 * ((fvalue2 * ((fvalue2 * ((fvalue2 * gen_data_004b22d0) + gen_data_004b22d4)) - gen_data_004b22d8)) + gen_data_004b22dc)) - gen_data_004b22e0)) + gen_data_004b22e4)) / ((fvalue2 * ((fvalue2 * ((fvalue2 * ((fvalue2 * gen_data_004b22e8) - gen_data_004b22ec)) + gen_data_004b22f0)) - gen_data_004b22f4)) + fvalue4))) - gen_data_004b22fc)) * gen_data_004b2308) + gen_data_004b230c;
    }
  }
  else
  {
    fvalue4 = (fvalue - fvalue) / (fvalue - fvalue);
  }
  return fvalue4;
}
