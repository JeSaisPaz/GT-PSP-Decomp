/* GT PSP EBOOT 0x000c6740 - leaf helper */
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

void r2_rem_000c6740_op(float fvalue, GenObj_rem_arg1_6f220f *value2, GenObj_rem_arg2_a2a5bd *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_000c6740 frame;
  s32 state;
  u32 result;
  u32 state2;
  float fvalue2;
  u64 result2;
  u64 result3;
  u64 result4;
  u64 result5;
  float fvalue3;
  if (value4 == 0)
  {
    result = 8;
    state2 = 7;
    state = GT_LOAD_FN(GenVfn_000c6740_1, GT_LOAD_P(GenVt_000c6740_obj1, ((GenObj_rem_000c6740_obj1 *) GT_LOAD_P(void, value2->f_c))->f_0)->f_18)(GT_LOAD_P(void, value2->f_c), 8, gt_ptr_from_u32(value4_word), fvalue, 0.0f);
    if (state != 0)
      goto label_1;
    result = 1;
    state2 = 0;
    state = GT_LOAD_FN(GenVfn_000c6740_1, GT_LOAD_P(GenVt_000c6740_obj1, ((GenObj_rem_000c6740_obj1 *) GT_LOAD_P(void, value2->f_c))->f_0)->f_18)(GT_LOAD_P(void, value2->f_c), 1, 0, 0.0f, fvalue);
  }
  else
  {
    result = 9;
    state2 = 8;
    state = GT_LOAD_FN(GenVfn_000c6740_1, GT_LOAD_P(GenVt_000c6740_obj1, ((GenObj_rem_000c6740_obj1 *) GT_LOAD_P(void, value2->f_c))->f_0)->f_18)(GT_LOAD_P(void, value2->f_c), 9, gt_ptr_from_u32(value4_word), fvalue, 0.0f);
    if (state != 0)
      goto label_1;
    result = 2;
    state2 = 1;
    state = GT_LOAD_FN(GenVfn_000c6740_1, GT_LOAD_P(GenVt_000c6740_obj1, ((GenObj_rem_000c6740_obj1 *) GT_LOAD_P(void, value2->f_c))->f_0)->f_18)(GT_LOAD_P(void, value2->f_c), 2, 0, 0.0f, fvalue);
  }
  if (state == 0)
  {
    result = 6;
    state2 = 5;
  }
  label_1:
  result2 = gen_callee_3be01c_000c62bc(0.0f, fvalue, value2, result, value2->f_30, gt_fpu_bits(value2->f_34), &frame.f_e0, &frame.f_b0);

  value2->f_30_u64 = result2;
  result3 = gen_callee_71ef33_000c62bc(0.0f, GenAddF(fvalue, 1.0f), value2, result, (s32) result2, (s32) (((u64) result2) >> 0x20), frame.f_d0, 0);
  value2->f_30_u64 = result3;
  result4 = gen_callee_5a2555_000c569c(value2, 0, (u32) result3, (u32) (((u64) result3) >> 32), &frame.f_e0);
  value2->f_30_u64 = result4;
  result5 = gen_callee_5a2555_000c569c(value2, 0, (u32) result4, (u32) (((u64) result4) >> 32), frame.f_d0);
  value2->f_30_u64 = result5;
  frame.f_e8 = frame.f_d8;
  frame.f_f0 = frame.f_e0;
  frame.f_ec = frame.f_dc;
  frame.f_d4 = 0x3f800000;
  frame.f_c4 = 0x3f800000;
  frame.f_a4 = 0;
  frame.f_e4 = 0x3f800000;
  gen_callee_04de04_003468d4(&frame.f_f0, &frame.f_f0, frame.f_d0);
  frame.f_d4 = 0x3f800000;
  frame.f_c0 = frame.f_f0;
  frame.f_bc = frame.f_ec;
  frame.f_b8 = frame.f_e8;
  frame.f_b4 = 0;
  fvalue2 = (float) gen_callee_a7fe58_00346744(&frame.f_c0);
  gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue2)), &frame.f_c0);
  frame.f_a4 = 0;
  fvalue3 = (float) gen_callee_a7fe58_00346744(&frame.f_b0);
  gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue3)), &frame.f_b0);
  gen_callee_a47531_0034682c(&frame.f_90, &frame.f_b0, &frame.f_c0);
  frame.f_70 = frame.f_b0;
  frame.f_6c = frame.f_ac;
  if (state2 < 2)
  {
    value4 = value4 ^ 1;
  }
  frame.f_68 = frame.f_a8;
  frame.f_60 = frame.f_c0;
  frame.f_64 = frame.f_a4;
  frame.f_58 = frame.f_b8;
  frame.f_5c = frame.f_bc;
  frame.f_50 = frame.f_e0;
  frame.f_80 = frame.f_90;
  frame.f_54 = frame.f_b4;
  frame.f_48 = frame.f_d8;
  frame.f_7c = frame.f_8c;
  frame.f_78 = frame.f_88;
  frame.f_4c = frame.f_dc;
  frame.f_a0 = frame.f_90;
  frame.f_9c = frame.f_8c;
  frame.f_98 = frame.f_88;
  frame.f_94 = 0;
  frame.f_74 = 0;
  frame.f_44 = frame.f_d4;
  if (value4 == 0)
  {
    object3->f_0 = 0;
    object3->f_4 = 0x3f800000;
    object3->f_8 = 0;
    object3->f_c = 0x3f800000;
    object3->f_10 = 0xbf800000;
    object3->f_14 = 0x3f800000;
    object3->f_18 = 0;
    object3->f_1c = 0x3f800000;
    object3->f_20 = 0xbf800000;
    object3->f_24 = 0x40000000;
    object3->f_28 = 0;
    object3->f_2c = 0x3f800000;
    object3->f_30 = 0;
    object3->f_34 = 0x40000000;
    object3->f_3c = 0x3f800000;
    object3->f_38 = 0;
  }
  else
  {
    object3->f_0 = 0;
    object3->f_4 = 0x3f800000;
    object3->f_8 = 0;
    object3->f_c = 0x3f800000;
    object3->f_10 = 0x3f800000;
    object3->f_14 = 0x3f800000;
    object3->f_18 = 0;
    object3->f_1c = 0x3f800000;
    object3->f_20 = 0x3f800000;
    object3->f_24 = 0x40000000;
    object3->f_28 = 0;
    object3->f_2c = 0x3f800000;
    object3->f_30 = 0;
    object3->f_34 = 0x40000000;
    object3->f_3c = 0x3f800000;
    object3->f_38 = 0;
  }
  gen_callee_75c719_00346774(object3, &frame.f_80, object3);
  gen_callee_75c719_00346774(&object3->f_10, &frame.f_80, &object3->f_10);
  gen_callee_75c719_00346774(&object3->f_20, &frame.f_80, &object3->f_20);
  gen_callee_75c719_00346774(&object3->f_30, &frame.f_80, &object3->f_30);
  return;
}
