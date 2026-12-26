/* GT PSP EBOOT 0x003623b4 - leaf helper */
#include "gen_bulk2_33_h.h"

float fn_str_hbinaryreader_003623b4(float fvalue)
{
  float fvalue2;
  u32 word;
  u32 word2;
  fvalue2 = GenAbsF(fvalue);
  word = ((gt_fpu_bits(fvalue2)) >> 0x17) - 0x7f;
  if (((s32) word) < 0x17)
  {
    if (((s32) word) < 0)
    {
      if (0.0f < (fvalue + gen_data_004b22b0))
      {
        if (((s32) gt_fpu_bits(fvalue)) < 0)
        {
          if (fvalue2 != 0.0f)
          {
            fvalue = -1.0f;
          }
        }
        else
        {
          fvalue = 0.0f;
        }
      }
    }
    else
    {
      word2 = 0x7fffff >> (word & 0x1f);
      if ((((gt_fpu_bits(fvalue)) & word2) != 0) && (0.0f < (fvalue + gen_data_004b22b0)))
      {
        if (((s32) gt_fpu_bits(fvalue)) < 0)
        {
          fvalue = gt_fpu_from_bits((((s32) gt_fpu_bits(fvalue)) + (0x800000 >> (word & 0x1f))) & (~word2));
        }
        else
        {
          fvalue = gt_fpu_from_bits(gt_fpu_bits(fvalue) & (~word2));
        }
      }
    }
  }
  else
    if (0x7f7fffff < (gt_fpu_bits(fvalue2)))
  {
    return fvalue + fvalue;
  }
  return fvalue;
}
