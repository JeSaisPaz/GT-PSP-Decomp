/* GT PSP EBOOT 0x000c5088 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000c5088_op(float fvalue, GenObj_rem_arg1_2913ea *value2)
{
  GenFrame_000c5088 frame;
  s32 offset;
  void *handle;
  u32 result;
  u32 *entry;
  u32 result2;
  s32 offset2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  result2 = 9;
  offset = gen_callee_7c3111_000cec30(GT_LOAD_P(s32, value2->f_4), 9);
  handle = GT_LOAD_P(s32, value2->f_4);
  if (offset == 0)
  {
    result2 = 2;
    offset = gen_callee_7c3111_000cec30(handle, 2);
    if (offset == 0)
    {
      result2 = 6;
    }
    handle = GT_LOAD_P(s32, value2->f_4);
  }
  result = 8;
  offset = gen_callee_7c3111_000cec30(handle, 8);
  if (offset == 0)
  {
    result = 1;
    offset = gen_callee_7c3111_000cec30(GT_LOAD_P(s32, value2->f_4), 1);
    if (offset == 0)
    {
      result = 6;
    }
  }
  fvalue5 = GenAddF(fvalue, 1.2f);
  gen_callee_45b3ae_000cf2e0(fvalue, &frame.f_b8, GT_LOAD_P(s32, value2->f_4), result2);
  gen_callee_45b3ae_000cf2e0(fvalue5, &frame.f_ac, GT_LOAD_P(s32, value2->f_4), result2);
  gen_callee_45b3ae_000cf2e0(fvalue, &frame.f_a0, GT_LOAD_P(s32, value2->f_4), result);
  gen_callee_45b3ae_000cf2e0(fvalue5, &frame.f_94, GT_LOAD_P(s32, value2->f_4), result);
  frame.f_88 = frame.f_a0;
  frame.f_84 = frame.f_9c;
  offset2 = 0;
  offset = 0;
  frame.f_80 = frame.f_98;
  gen_callee_f13ed3_00346a68(&frame.f_88, &frame.f_88, &frame.f_b8);
  frame.f_7c = frame.f_94;
  frame.f_78 = frame.f_90;
  frame.f_74 = frame.f_8c;
  gen_callee_f13ed3_00346a68(&frame.f_7c, &frame.f_7c, &frame.f_ac);
  fvalue7 = (float) gen_callee_5996a8_00346720(&frame.f_88);
  fvalue8 = GenSqrtF(fvalue7);
  fvalue2 = (float) gen_callee_5996a8_00346720(&frame.f_7c);
  fvalue9 = GenSqrtF(fvalue2);
  fvalue6 = GenDivF(fvalue9, 20.0f);
  fvalue3 = (float) gen_callee_5996a8_00346720(&frame.f_88);
  gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue3)), &frame.f_88);
  fvalue3 = (float) gen_callee_5996a8_00346720(&frame.f_7c);
  gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue3)), &frame.f_7c);
  entry = (u32 *) (void *) (((u8 *) value2) + 0x8ec);
  do
  {
    fvalue4 = gt_fpu_cvt_s_w(offset);
    offset2 = offset2 + 2;
    fvalue3 = GenMulF(GenDivF(fvalue8, 20.0f), fvalue4);
    offset = offset + 1;
    fvalue4 = GenMulF(fvalue6, fvalue4);
    if (fvalue8 < fvalue3)
    {
      fvalue3 = fvalue8;
    }
    if (fvalue9 < fvalue4)
    {
      fvalue4 = fvalue9;
    }
    frame.f_c0 = frame.f_84;
    frame.f_bc = frame.f_80;
    frame.f_c4 = frame.f_88;
    gen_callee_5bf273_003465e8(fvalue3, &frame.f_c4);
    frame.f_70 = frame.f_b8;
    frame.f_6c = frame.f_b4;
    frame.f_68 = frame.f_b0;
    gen_callee_dd9125_00346a34(&frame.f_70, &frame.f_70, &frame.f_c4);
    frame.f_d0 = frame.f_7c;
    frame.f_cc = frame.f_78;
    frame.f_c8 = frame.f_74;
    gen_callee_5bf273_003465e8(fvalue4, &frame.f_d0);
    frame.f_64 = frame.f_ac;
    frame.f_60 = frame.f_a8;
    frame.f_5c = frame.f_a4;
    gen_callee_dd9125_00346a34(&frame.f_64, &frame.f_64, &frame.f_d0);
    gen_callee_5bd148_000c496c(value2, &frame.f_70);
    gen_callee_5bd148_000c496c(value2, &frame.f_64);
    entry[-2] = frame.f_70;
    entry[-1] = frame.f_6c;
    entry[0] = frame.f_68;
    entry[1] = frame.f_64;
    entry[2] = frame.f_60;
    entry[3] = frame.f_5c;
    entry = (u32 *) (void *) (((u8 *) entry) + 0x18);
  }
  while (offset2 != 0x28);
  return;
}
