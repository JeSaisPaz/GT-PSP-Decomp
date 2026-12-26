/* GT PSP EBOOT 0x00361f0c - leaf helper */
#include "p2r9g_b13_00.h"
float fn_str_hbinaryreader_00361f0c(float fvalue)
{
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  value_f = GenAbsF(fvalue);
  if (gt_fpu_bits(value_f) < 0x50800000)
  {
    if (gt_fpu_bits(value_f) < 0x3ee00000)
    {
      if ((gt_fpu_bits(value_f) < 0x31000000) && (gen_fdata_004b2270 < GenAddF(fvalue, gen_fdata_004b226c)))
      {
        return fvalue;
      }
      state = -1;
      ratio_f = fvalue;
    }
    else
    {
      ratio_f = (float) FUN_003623a4(fvalue);
      if (gt_fpu_bits(value_f) < 0x3f980000)
      {
        if (gt_fpu_bits(value_f) < 0x3f300000)
        {
          state = 0;
          ratio_f = GenDivF(GenSubF(GenAddF(ratio_f, ratio_f), gen_fdata_004b2270), GenAddF(ratio_f, gen_fdata_004b2274));
        }
        else
        {
          state = 1;
          ratio_f = GenDivF(GenSubF(ratio_f, gen_fdata_004b2270), GenAddF(ratio_f, gen_fdata_004b2270));
        }
      }
      else
        if (gt_fpu_bits(value_f) < 0x401c0000)
      {
        state = 2;
        ratio_f = GenDivF(GenSubF(ratio_f, gen_fdata_004b2278), GenAddF(GenMulF(ratio_f, gen_fdata_004b2278), gen_fdata_004b2270));
      }
      else
      {
        state = 3;
        ratio_f = GenDivF(gen_fdata_004b227c, ratio_f);
      }
    }
    factor_f = GenMulF(ratio_f, ratio_f);
    scale_f = GenMulF(factor_f, factor_f);
    value_f = GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, gen_fdata_004b2298), gen_fdata_004b229c)), gen_fdata_004b22a0)), gen_fdata_004b22a4)), gen_fdata_004b22a8));
    factor_f = GenMulF(factor_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, GenAddF(GenMulF(scale_f, gen_fdata_004b2280), gen_fdata_004b2284)), gen_fdata_004b2288)), gen_fdata_004b228c)), gen_fdata_004b2290)), gen_fdata_004b2294));
    if (state < 0)
    {
      ratio_f = GenSubF(ratio_f, GenMulF(ratio_f, GenAddF(factor_f, value_f)));
    }
    else
    {
      ratio_f = GenSubF(*((float *) (((u8 *) gen_arrfloat_00492034) + (state * 4))), GenSubF(GenSubF(GenMulF(ratio_f, GenAddF(factor_f, value_f)), gen_arrfloat_00492024[state]), ratio_f));
      if (((s32) gt_fpu_bits(fvalue)) < 0)
      {
        return GenNegF(ratio_f);
      }
    }
  }
  else
    if (gt_fpu_bits(value_f) < 0x7f800001)
  {
    if (0 < ((s32) gt_fpu_bits(fvalue)))
    {
      return GenAddF(gen_fdata_004b2264, gen_fdata_004b2268);
    }
    ratio_f = GenSubF(GenNegF(gen_fdata_004b2264), gen_fdata_004b2268);
  }
  else
  {
    ratio_f = GenAddF(fvalue, fvalue);
  }
  return ratio_f;
}
