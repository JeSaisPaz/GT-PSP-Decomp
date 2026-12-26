/* GT PSP EBOOT 0x00366d94 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_00366d94(float fvalue, float fvalue2)
{
  u32 word;
  float fvalue3;
  u8 word2;
  s32 offset;
  s32 offset2;
  u32 offset3;
  u32 state;
  float fvalue4;
  u32 offset4;
  s32 offset5;
  word = (gt_fpu_bits(fvalue)) & 0x80000000;
  fvalue3 = GenAbsF(fvalue2);
  fvalue4 = GenBitsF32((gt_fpu_bits(fvalue)) ^ word);
  if (((gt_fpu_bits(fvalue3) == 0) || (0x7f7fffff < ((s32) gt_fpu_bits(fvalue4)))) || (0x7f800000 < (gt_fpu_bits(fvalue3))))
  {
    return (fvalue * fvalue2) / (fvalue * fvalue2);
  }
  if (((s32) gt_fpu_bits(fvalue4)) < ((s32) gt_fpu_bits(fvalue3)))
  {
    return fvalue;
  }
  if (gt_fpu_bits(fvalue4) != gt_fpu_bits(fvalue3))
  {
    offset5 = (((s32) gt_fpu_bits(fvalue4)) >> 0x17) + (-0x7f);
    if (((s32) gt_fpu_bits(fvalue4)) < 0x800000)
    {
      offset5 = -0x7e;
      for (offset = ((s32) gt_fpu_bits(fvalue)) << 8; 0 < offset; offset = offset << 1)
      {
        offset5 = offset5 + (-1);
      }

    }
    offset = (((s32) gt_fpu_bits(fvalue3)) >> 0x17) + (-0x7f);
    if ((gt_fpu_bits(fvalue3)) < 0x800000)
    {
      offset = -0x7e;
      for (offset2 = ((s32) gt_fpu_bits(fvalue2)) << 8; (-1) < offset2; offset2 = offset2 << 1)
      {
        offset = offset + (-1);
      }

    }
    if (offset5 < (-0x7e))
    {
      offset4 = ((s32) gt_fpu_bits(fvalue4)) << (((-offset5) - 0x7eU) & 0x1f);
    }
    else
    {
      offset4 = ((gt_fpu_bits(fvalue4)) & 0x7fffff) | 0x800000;
    }
    word2 = offset < (-0x7e);
    if (word2)
    {
      offset3 = ((s32) gt_fpu_bits(fvalue3)) << (((-offset) - 0x7eU) & 0x1f);
    }
    else
    {
      offset3 = ((gt_fpu_bits(fvalue2)) & 0x7fffff) | 0x800000;
    }
    offset2 = 0;
    while (state = offset4 - offset3, (offset5 - offset) != offset2)
    {
      while (1)
      {
        offset2 = offset2 + 1;
        offset4 = offset4 << 1;
        if (((s32) state) < 0)
          break;
        offset4 = state * 2;
        if (state == 0)
        {
          return *((float *) (((void *) gen_arrfloat_00492218) + ((((s32) gt_fpu_bits(fvalue)) >> 0x1f) * (-4))));
        }
        state = offset4 - offset3;
        if ((offset5 - offset) == offset2)
          goto label_1;
      }

    }

    label_1:
    if ((-1) < ((s32) state))
    {
      offset4 = state;
    }

    if (offset4 != 0)
    {
      if (((s32) offset4) < 0x800000)
      {
        do
        {
          offset4 = offset4 << 1;
          offset = offset + (-1);
        }
        while (((s32) offset4) < 0x800000);
        word2 = offset < (-0x7e);
      }
      if (word2)
      {
        return GenBitsF32(word | (((s32) offset4) >> (((-offset) - 0x7eU) & 0x1f)));
      }
      return GenBitsF32((word | (offset4 - 0x800000)) | ((offset + 0x7f) * 0x800000));
    }
  }
  return *((float *) (((void *) gen_arrfloat_00492218) + ((((s32) gt_fpu_bits(fvalue)) >> 0x1f) * (-4))));
}
