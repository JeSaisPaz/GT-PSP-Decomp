/* GT PSP EBOOT 0x00366f7c - logf helper */
#include "p2r9g_b13_01.h"
float fn_str_hbinaryreader_00366f7c(float fvalue)
{
  u32 bits;
  u32 mantissa;
  u32 carry;
  u32 reduced_bits;
  s32 delta;
  float weight_f;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  bits = gt_fpu_bits(fvalue);
  if ((bits << 1) == 0u)
  {
    return GenDivF(gen_data_004b23b8, 0.0f);
  }
  if ((s32) bits < 0)
  {
    return GenDivF(GenSubF(fvalue, fvalue), 0.0f);
  }
  if (((s32) bits) > 0x7f7fffff)
  {
    return GenAddF(fvalue, fvalue);
  }
  delta = 0;
  if (((s32) bits) < 0x800000)
  {
    delta = -0x19;
    fvalue = GenMulF(fvalue, gen_fdata_004b23bc);
    bits = gt_fpu_bits(fvalue);
  }
  mantissa = bits & 0x7fffffu;
  carry = (mantissa + 0x4afb20u) & 0x800000u;
  reduced_bits = mantissa | (carry != 0u ? (0x800000u ^ 0x3f800000u) : 0x3f800000u);
  delta = (delta + ((s32) bits >> 0x17)) + (-0x7f) + (s32) (carry >> 0x17);
  weight_f = GenSubF(GenBitsF32(reduced_bits), gen_fdata_004b23c0);
  if (((s32) (((mantissa + 0xfu) & 0x7fffffu))) < 0x10)
  {
    value_f = 0.0f;
    if (weight_f != 0.0f)
    {
      value_f = GenMulF(GenMulF(weight_f, weight_f), GenAddF(GenMulF(weight_f, gen_fdata_004b23cc), gen_fdata_004b23d0));
      if (delta == 0)
      {
        return GenSubF(weight_f, value_f);
      }
      return GenSubF(GenMulF(gt_fpu_cvt_s_w(delta), gen_fdata_004b23c4), GenSubF(GenAddF(value_f, GenMulF(gt_fpu_cvt_s_w(delta), gen_fdata_004b23d4)), weight_f));
    }
    if (delta != 0)
    {
      return GenAddF(GenMulF(gt_fpu_cvt_s_w(delta), gen_fdata_004b23c4), GenMulF(gt_fpu_cvt_s_w(delta), gen_fdata_004b23c8));
    }
  }
  else
  {
    factor_f = GenDivF(weight_f, GenAddF(weight_f, gen_fdata_004b23d8));
    ratio_f = gt_fpu_cvt_s_w(delta);
    scale_f = GenMulF(factor_f, factor_f);
    value_f = GenMulF(scale_f, scale_f);
    value_f = GenAddF(GenMulF(value_f, GenAddF(GenMulF(value_f, GenAddF(GenMulF(value_f, gen_fdata_004b23dc), gen_fdata_004b23e0)), gen_fdata_004b23e4)), GenMulF(scale_f, GenAddF(GenMulF(value_f, GenAddF(GenMulF(value_f, GenAddF(GenMulF(value_f, gen_fdata_004b23e8), gen_fdata_004b23ec)), gen_fdata_004b23f0)), gen_fdata_004b23f4)));
    if (0 < ((s32) ((mantissa - 0x30a3d0u) | (0x35c288u - mantissa))))
    {
      scale_f = GenMulF(GenMulF(weight_f, weight_f), gen_fdata_004b23d0);
      if (delta == 0)
      {
        return GenSubF(weight_f, GenSubF(scale_f, GenMulF(factor_f, GenAddF(value_f, scale_f))));
      }
      return GenSubF(GenMulF(ratio_f, gen_fdata_004b23c4), GenSubF(GenSubF(scale_f, GenAddF(GenMulF(factor_f, GenAddF(value_f, scale_f)), GenMulF(ratio_f, gen_fdata_004b23c8))), weight_f));
    }
    if (delta == 0)
    {
      return GenSubF(weight_f, GenMulF(factor_f, GenSubF(weight_f, value_f)));
    }
    value_f = GenSubF(GenMulF(ratio_f, gen_fdata_004b23c4), GenSubF(GenAddF(GenMulF(factor_f, GenSubF(weight_f, value_f)), GenMulF(ratio_f, gen_fdata_004b23d4)), weight_f));
  }
  return value_f;
}
