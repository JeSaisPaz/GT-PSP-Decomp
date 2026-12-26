/* GT PSP EBOOT 0x0036a920 - leaf helper */
#include "p2r9s_b13_01.h"
float fn_str_hbinaryreader_0036a920(float fvalue)
{
  u32 offset;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  value_f = GenAbsF(fvalue);
  offset = (gt_fpu_bits(fvalue)) & 0x80000000;
  if ((gt_fpu_bits(value_f)) < 0x4195b844)
  {
    if ((gt_fpu_bits(value_f)) < 0x3eb17219)
    {
      if ((gt_fpu_bits(value_f)) < 0x33000000)
      {
        return GenSubF(fvalue, GenSubF(GenAddF(fvalue, gen_fdata_004b2590), GenAddF(fvalue, gen_fdata_004b2590)));
      }
      offset = 0;
      goto label_1;
    }
    if ((gt_fpu_bits(value_f)) < 0x3f851592)
    {
      if (offset == 0)
      {
        value_f = GenSubF(fvalue, gen_fdata_004b2574);
        offset = 1;
        fvalue = GenSubF(value_f, gen_fdata_004b2578);
        factor_f = GenSubF(GenSubF(value_f, fvalue), gen_fdata_004b2578);
      }
      else
      {
        value_f = GenAddF(fvalue, gen_fdata_004b2574);
        offset = 0xffffffff;
        fvalue = GenSubF(value_f, gen_fdata_004b257c);
        factor_f = GenSubF(GenSubF(value_f, fvalue), gen_fdata_004b257c);
      }
      goto label_1;
    }
  }
  else
  {
    if (0x7f800000 < (gt_fpu_bits(value_f)))
    {
      return GenAddF(fvalue, fvalue);
    }
    if (value_f == GenBitsF32(0x7f800000u))
    {
      if (offset == 0)
      {
        return fvalue;
      }
      return gen_fdata_004b2568;
    }
    if (offset == 0)
    {
      if (0x42b17217 < (gt_fpu_bits(value_f)))
      {
        return gen_fdata_004b256c;
      }
    }
    else
      if (GenAddF(fvalue, gen_fdata_004b2570) < 0.0f)
    {
      return gen_fdata_004b2568;
    }
  }
  if (offset == 0)
  {
    value_f = gen_fdata_004b2584;
  }
  else
  {
    value_f = gen_data_004b2588;
  }
  offset = (u32) gt_fpu_trunc_w(GenAddF(value_f, GenMulF(fvalue, gen_fdata_004b2580)));
  scale_f = GenMulF(gt_fpu_cvt_s_w((s32) offset), gen_fdata_004b2578);
  value_f = GenAddF(fvalue, GenMulF(gt_fpu_cvt_s_w((s32) offset), gen_fdata_004b258c));
  fvalue = GenSubF(value_f, scale_f);
  factor_f = GenSubF(GenSubF(value_f, fvalue), scale_f);
  label_1:
  ratio_f = GenMulF(GenMulF(fvalue, fvalue), gen_fdata_004b2584);

  value_f = GenAddF(GenMulF(ratio_f, GenSubF(GenMulF(ratio_f, GenAddF(GenMulF(ratio_f, GenSubF(GenMulF(ratio_f, GenAddF(GenMulF(ratio_f, gen_fdata_004b2594), gen_fdata_004b2598)), gen_fdata_004b259c)), gen_fdata_004b25a0)), gen_fdata_004b25a4)), gen_fdata_004b25a8);
  weight_f = GenSubF(gen_fdata_004b25ac, GenMulF(GenMulF(fvalue, gen_fdata_004b2584), value_f));
  value_f = GenMulF(ratio_f, GenDivF(GenSubF(value_f, weight_f), GenSubF(gen_fdata_004b25b0, GenMulF(fvalue, weight_f))));
  if (offset == 0)
  {
    return GenSubF(fvalue, GenSubF(GenMulF(fvalue, value_f), ratio_f));
  }
  delta_f = GenSubF(GenSubF(GenMulF(fvalue, GenSubF(value_f, factor_f)), factor_f), ratio_f);
  if (offset == 0xffffffff)
  {
    return GenSubF(GenMulF(GenSubF(fvalue, delta_f), gen_fdata_004b2584), gen_fdata_004b2584);
  }
  if (offset == 1)
  {
    if (fvalue < gen_fdata_004b25b4)
    {
      return GenMulF(GenSubF(delta_f, GenAddF(fvalue, gen_fdata_004b2584)), gen_fdata_004b25b8);
    }
    return GenAddF(GenAddF(GenSubF(fvalue, delta_f), GenSubF(fvalue, delta_f)), gen_fdata_004b25a8);
  }
  if (0x39 < (offset + 1))
  {
    return GenSubF(GenBitsF32(gt_fpu_bits(GenSubF(gen_fdata_004b25a8, GenSubF(delta_f, fvalue))) + (offset * 0x800000)), gen_fdata_004b25a8);
  }
  if (((s32) offset) < 0x17)
  {
    return GenBitsF32(gt_fpu_bits(GenSubF(GenBitsF32(0x3f800000 - (0x1000000 >> (offset & 0x1f))), GenSubF(delta_f, fvalue))) + (offset * 0x800000));
  }
  return GenBitsF32(gt_fpu_bits(GenAddF(GenSubF(fvalue, GenAddF(delta_f, GenBitsF32((0x7f - offset) * 0x800000))), gen_fdata_004b25a8)) + (offset * 0x800000));
}
