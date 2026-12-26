/* GT PSP EBOOT 0x00366844 - leaf helper */
#include "p2r9s_b13_01.h"
float fn_str_hbinaryreader_00366844(float fvalue, float fvalue2)
{
  float value_f;
  s32 state;
  u32 status;
  float scale_f;
  float ratio_f;
  scale_f = GenAbsF(fvalue2);
  value_f = GenAbsF(fvalue);
  if ((0x7f800000 < (gt_fpu_bits(scale_f))) || (0x7f800000 < (gt_fpu_bits(value_f))))
  {
    return GenAddF(fvalue, fvalue2);
  }
  if (fvalue2 == 1.0f)
  {
    scale_f = (float) fn_str_hbinaryreader_00361f0c(fvalue);
    return scale_f;
  }
  status = ((gt_fpu_bits(fvalue)) >> 0x1f) | (((s32) gt_fpu_bits(fvalue2) >> 0x1e) & 2U);
  if (value_f == 0.0f)
  {
    if (status == 2)
    {
      return gen_fdata_004b2358;
    }
    if (((s32) status) < 3)
    {
      return fvalue;
    }
    if (status == 3)
    {
      return gen_fdata_004b235c;
    }
  }
  if (scale_f != 0.0f)
  {
    if (scale_f == GenBitsF32(0x7f800000u))
    {
      if (value_f == GenBitsF32(0x7f800000u))
      {
        if (status == 1)
        {
          return gen_fdata_004b2374;
        }
        if (((s32) status) < 2)
        {
          if (status == 0)
          {
            return gen_fdata_004b2370;
          }
        }
        else
        {
          if (status == 2)
          {
            return gen_fdata_004b2368;
          }
          if (status == 3)
          {
            return gen_fdata_004b236c;
          }
        }
      }
      else
      {
        if (status == 1)
        {
          return gen_fdata_004b2378;
        }
        if (((s32) status) < 2)
        {
          if (status == 0)
          {
            return 0.0f;
          }
        }
        else
        {
          if (status == 2)
          {
            return gen_fdata_004b2358;
          }
          if (status == 3)
          {
            return gen_fdata_004b235c;
          }
        }
      }
    }
    if (value_f != GenBitsF32(0x7f800000u))
    {
      state = ((s32) gt_fpu_bits(value_f) - (s32) gt_fpu_bits(scale_f)) >> 0x17;
      if (state < 0x3d)
      {
        if (((-1) < (s32) gt_fpu_bits(fvalue2)) || ((scale_f = 0.0f, (-0x3d) < state)))
        {
          ratio_f = FUN_003623a4(GenDivF(fvalue, fvalue2));
          scale_f = (float) fn_str_hbinaryreader_b510_00361f0c(ratio_f);
        }
      }
      else
      {
        scale_f = gen_data_004b237c;
      }
      if (status == 1)
      {
        return GenNegF(scale_f);
      }
      if (status == 2)
      {
        return GenSubF(gen_fdata_004b2358, GenSubF(scale_f, gen_fdata_004b2380));
      }
      if (status != 0)
      {
        scale_f = GenSubF(GenSubF(scale_f, gen_fdata_004b2380), gen_fdata_004b2358);
      }
      return scale_f;
    }
  }
  if ((s32) gt_fpu_bits(fvalue) < 0)
  {
    return gen_fdata_004b2360;
  }
  return gen_fdata_004b2364;
}
