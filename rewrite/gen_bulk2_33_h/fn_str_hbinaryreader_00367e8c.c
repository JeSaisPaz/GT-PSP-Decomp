/* GT PSP EBOOT 0x00367e8c - leaf helper */
#include "gen_bulk2_33_h.h"

float fn_str_hbinaryreader_00367e8c(float fvalue)
{
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue4 = GenAbsF(fvalue);
  if ((gt_fpu_bits(fvalue4)) < 0x7f800000)
  {
    if (((s32) gt_fpu_bits(fvalue)) < 0)
    {
      fvalue5 = gen_data_004b24b0;
    }
    else
    {
      fvalue5 = gen_data_004b24b4;
    }
    if ((gt_fpu_bits(fvalue4)) < 0x41b00000)
    {
      if (((gt_fpu_bits(fvalue4)) < 0x31800000) && (gen_data_004b24bc < (fvalue + gen_data_004b24b8)))
      {
        return fvalue;
      }
      fvalue2 = gen_callee_003623a4(fvalue);
      fvalue3 = (float) gen_callee_0036a920(fvalue2);
      if ((gt_fpu_bits(fvalue4)) < 0x3f800000)
      {
        fvalue = fvalue5 * ((fvalue3 + fvalue3) - ((fvalue3 * fvalue3) / (fvalue3 + gen_data_004b24bc)));
      }
      else
      {
        fvalue = fvalue5 * (fvalue3 + (fvalue3 / (fvalue3 + gen_data_004b24bc)));
      }
    }
    else
      if ((gt_fpu_bits(fvalue4)) < 0x42b17218)
    {
      fvalue2 = gen_callee_003623a4(fvalue);
      fvalue = (float) gen_callee_00366b30(fvalue2);
      fvalue = fvalue5 * fvalue;
    }
    else
    {
      if (0x42b2d4fc < (gt_fpu_bits(fvalue4)))
      {
        return fvalue * gen_data_004b24b8;
      }
      fvalue4 = (float) gen_callee_003623a4(fvalue);
      fvalue = (float) gen_callee_00366b30(fvalue4 * gen_data_004b24b4);
      fvalue = (fvalue5 * fvalue) * fvalue;
    }
  }
  else
  {
    fvalue = fvalue + fvalue;
  }
  return fvalue;
}
