/* GT PSP EBOOT 0x003806c0 - leaf helper */
#include "p2r9s_b14_00.h"
float p2r9s_p2r9s_b14_00_003806c0(float value)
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
  factor_f = gt_fpu_cvt_s_w((s32) ((u32) ((s32) expbits >> 0x17) * 0xb17218U + 0xa8a9d830U));
  return GenAddF(GenMulF(factor_f, gen_fdata_004b2210), GenMulF(value_f, GenAddF(GenMulF(GenAddF(GenMulF(GenMulF(value_f, value_f), gen_fdata_004b2214), gen_fdata_004b2218), GenMulF(value_f, value_f)), gen_fdata_004b221c)));
}
