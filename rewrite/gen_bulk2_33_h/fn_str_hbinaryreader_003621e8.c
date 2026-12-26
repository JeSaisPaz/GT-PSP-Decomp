/* GT PSP EBOOT 0x003621e8 - leaf helper */
#include "gen_bulk2_33_h.h"

float fn_str_hbinaryreader_003621e8(float fvalue)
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
      if (0.0f < (fvalue + gen_data_004b22ac))
      {
        if (((s32) gt_fpu_bits(fvalue)) < 0)
        {
          fvalue = -0.0f;
        }
        else
          if (gt_fpu_bits(fvalue2) != 0)
        {
          fvalue = 1.0f;
        }
      }
    }
    else
    {
      word2 = 0x7fffff >> (word & 0x1f);
      if ((((gt_fpu_bits(fvalue)) & word2) != 0) && (0.0f < (fvalue + gen_data_004b22ac)))
      {
        if (0 < ((s32) gt_fpu_bits(fvalue)))
        {
          fvalue = GenBitsF32(((s32) gt_fpu_bits(fvalue)) + (0x800000 >> (word & 0x1f)));
        }
        fvalue = GenBitsF32((gt_fpu_bits(fvalue)) & (~word2));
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
