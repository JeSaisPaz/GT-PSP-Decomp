/* GT PSP EBOOT 0x003807a8 - leaf helper */
#include "p2r9s_b14_00.h"
float p2r9s_p2r9s_b14_00_003807a8(float value)
{
  float value_f;
  float factor_f;
  u32 bits;
  u32 mant;
  u32 scale;
  u32 ratio;
  u32 expbits;
  bits = gt_fpu_bits(value);
  if ((s32) bits < 1)
  {
    factor_f = GenBitsF32(0xff80ffffU);
    if ((bits & 0x7fffffffU) == 0)
    {
      factor_f = GenBitsF32(0xff800000U);
    }
    return factor_f;
  }
  mant = bits & 0x7fffffU;
  scale = mant;
  ratio = mant - 0x800000U;
  expbits = bits;
  if (((s32) mant) < 0x3504f4)
  {
    expbits = bits - 0x800000U;
    scale = mant - 0x800000U;
    ratio = mant;
  }
  value_f = GenDivF(gt_fpu_cvt_s_w((s32) ratio), gt_fpu_cvt_s_w((s32) (scale + 0x1800000U)));
  return GenAddF(gt_fpu_cvt_s_w(((s32) expbits >> 0x17) - 0x7e), GenMulF(value_f, GenAddF(GenMulF(GenAddF(GenMulF(GenMulF(value_f, value_f), gen_fdata_004b2220), gen_fdata_004b2224), GenMulF(value_f, value_f)), gen_fdata_004b2228)));
}
