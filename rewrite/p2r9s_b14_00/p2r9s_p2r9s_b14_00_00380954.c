/* GT PSP EBOOT 0x00380954 - leaf helper */
#include "p2r9s_b14_00.h"
float p2r9s_p2r9s_b14_00_00380954(float fvalue)
{
  float value_f;
  s32 offset;
  float scale_f;
  u32 absbits;
  absbits = gt_fpu_bits(fvalue) & 0x7fffffffU;
  if (((s32) absbits) < 0x42b00f34)
  {
    value_f = GenMulF(GenBitsF32(absbits), gen_fdata_004b223c);
    scale_f = gt_fpu_cvt_s_w(gt_fpu_round_w(value_f));
    offset = gt_fpu_trunc_w(scale_f);
    value_f = GenSubF(value_f, scale_f);
    if (fvalue < 0.0f)
    {
      value_f = GenNegF(value_f);
      offset = -offset;
    }
    value_f = GenDivF(GenAddF(GenAddF(GenMulF(value_f, gen_fdata_004b2240), gen_fdata_004b2244), GenMulF(GenMulF(value_f, gen_fdata_004b2248), value_f)), GenSubF(gen_fdata_004b2244, GenMulF(value_f, gen_fdata_004b224c)));
    value_f = GenMulF(value_f, value_f);
    return GenMulF(GenMulF(value_f, value_f), GenBitsF32(((u32) (offset + 0x7f)) << 23));
  }
  if (((s32) absbits) > 0x7f800000)
  {
    return fvalue;
  }
  if (fvalue < 0.0f)
  {
    return 0.0f;
  }
  return GenBitsF32(0x7f800000U);
}
