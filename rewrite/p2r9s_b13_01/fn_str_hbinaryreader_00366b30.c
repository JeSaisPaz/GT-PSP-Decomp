/* GT PSP EBOOT 0x00366b30 - leaf helper */
#include "p2r9s_b13_01.h"
float fn_str_hbinaryreader_00366b30(float fvalue)
{
  u32 bits;
  u32 abs_bits;
  u32 sign;
  s32 exponent;
  float scale_f;
  float ratio_f;
  float factor_f;
  float step_f;
  bits = gt_fpu_bits(fvalue);
  abs_bits = bits & 0x7fffffff;
  sign = bits >> 0x1f;
  exponent = 0;
  ratio_f = 0.0f;
  factor_f = 0.0f;
  if (0x7f800000 < abs_bits)
  {
    return GenAddF(fvalue, fvalue);
  }
  if (abs_bits == 0x7f800000)
  {
    if (sign != 0)
    {
      return 0.0f;
    }
    return fvalue;
  }
  if (0x42b17217 < ((s32) bits))
  {
    return gen_fdata_004b2384;
  }
  if ((sign != 0) && (0x42cff1b5 < abs_bits))
  {
    return 0.0f;
  }
  if (abs_bits < 0x3eb17219)
  {
    if ((abs_bits < 0x31800000) && (gen_fdata_004b2398 < GenAddF(fvalue, gen_fdata_004b2394)))
    {
      return GenAddF(fvalue, gen_fdata_004b2398);
    }
  }
  else
  {
    if (abs_bits < 0x3f851592)
    {
      ratio_f = GenSubF(fvalue, gen_arrfloat_00492210[sign]);
      factor_f = gen_arrfloat_00492208[sign];
      exponent = 1 - ((s32) (sign * 2));
    }
    else
    {
      exponent = gt_fpu_trunc_w(GenAddF(GenMulF(fvalue, gen_fdata_004b2388), gen_arrfloat_00492200[sign]));
      step_f = gt_fpu_cvt_s_w(exponent);
      ratio_f = GenSubF(fvalue, GenMulF(step_f, gen_fdata_004b238c));
      factor_f = GenMulF(step_f, gen_fdata_004b2390);
    }
    fvalue = GenSubF(ratio_f, factor_f);
  }
  scale_f = GenMulF(fvalue, fvalue);
  scale_f = GenSubF(fvalue, GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenSubF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenSubF(GenMulF(scale_f, gen_fdata_004b239c), gen_fdata_004b23a0)), gen_fdata_004b23a4)), gen_fdata_004b23a8)), gen_fdata_004b23ac)));
  if (exponent == 0)
  {
    return GenSubF(gen_fdata_004b2398, GenSubF(GenDivF(GenMulF(fvalue, scale_f), GenSubF(scale_f, gen_fdata_004b23b0)), fvalue));
  }
  scale_f = GenSubF(gen_fdata_004b2398, GenSubF(GenSubF(factor_f, GenDivF(GenMulF(fvalue, scale_f), GenSubF(gen_fdata_004b23b0, scale_f))), ratio_f));
  bits = gt_fpu_bits(scale_f);
  if (exponent < (-0x7d))
  {
    return GenMulF(GenBitsF32(bits + (((u32) (exponent + 100)) << 0x17)), gen_fdata_004b23b4);
  }
  return GenBitsF32(bits + (((u32) exponent) << 0x17));
}
