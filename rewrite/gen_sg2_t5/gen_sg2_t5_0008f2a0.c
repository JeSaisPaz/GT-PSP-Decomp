/* GT PSP EBOOT 0x0008f2a0 - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void gen_sg2_t5_0008f2a0(GenObj_sg2_t5_arg0_f283f4 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0008f2a0 frame;
  s32 state;
  float fvalue;
  float fvalue2;
  (void) value2;
  state = gen_callee_a50277_0036ae4c(value3, value4, 0, 0);
  if (state < 1)
  {
    fvalue = (float) gen_callee_faa939_0036af68(((value3 & 1) | (value4 << 0x1f)) | (value3 >> 1), value4 >> 1);
    fvalue = GenAddF(fvalue, fvalue);
  }
  else
  {
    fvalue = (float) gen_callee_faa939_0036af68(value3, value4);
  }
  fvalue = GenMulF(fvalue, 0.001f);
  if (value->f_8454 == 0.0f)
  {
    value->f_8458 = fvalue;
  }
  else
  {
    value->f_8450 = GenSubF(fvalue, value->f_8458);
  }
  value->f_8454 = fvalue;
  if ((GT_LOAD_FN(GenVfn_0008f2a0_1, value->f_30) != 0) && (value->f_8448 != '\0'))
  {
    if (value->f_8460 != 0)
    {
      fvalue2 = GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f_8460)), 0.001f);
      state = gt_fpu_trunc_w(GenSubF(value->f_844c, fvalue2));
      if (((state != gt_fpu_trunc_w(GenSubF(GenSubF(value->f_845c, fvalue), fvalue2))) && (state < 4)) && (0 < state))
      {
        frame.f_150[0] = 8;
        frame.f_148 = state;
        GT_LOAD_FN(GenVfn_0008f2a0_1, value->f_30)(value->f_34, frame.f_150);
      }
    }
    fvalue = GenSubF(value->f_845c, fvalue);
    frame.f_b0 = gt_fpu_trunc_w(value->f_844c);
    if (((frame.f_b0 != gt_fpu_trunc_w(fvalue)) && (frame.f_b0 < 4)) && (0 < frame.f_b0))
    {
      frame.f_b8[0] = 7;
      GT_LOAD_FN(GenVfn_0008f2a0_1, value->f_30)(value->f_34, frame.f_b8);
    }
    value->f_844c = fvalue;
    if (fvalue <= 0.0f)
    {
      value->f_844c = GenBitsF32((u32) 0);
      value->f_8448_u8 = 0;
    }
  }
  return;
}
