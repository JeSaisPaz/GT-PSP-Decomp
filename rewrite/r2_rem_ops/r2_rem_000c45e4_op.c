/* GT PSP EBOOT 0x000c45e4 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c45e4_op(float fvalue, GenObj_rem_arg1_0b3ad2 *value2, GenObj_rem_arg2_a2a5bd *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_000c45e4 frame = {0};
  s32 state;
  u32 result;
  u32 state2;
  float fvalue2;
  float fvalue3;
  state = gen_callee_000cec30(GT_LOAD_P(s32, value2->f_4), 6);
  if (state == 0)
  {
    value2->f_8 = 0;
    return;
  }
  if (value4 == 0)
  {
    result = 8;
    state = gen_callee_000cec30(GT_LOAD_P(s32, value2->f_4), 8);
    state2 = 7;
    if (state != 0)
      goto label_1;
    result = 1;
    state = gen_callee_000cec30(GT_LOAD_P(s32, value2->f_4), 1);
    state2 = 0;
  }
  else
  {
    result = 9;
    state = gen_callee_000cec30(GT_LOAD_P(s32, value2->f_4), 9);
    state2 = 8;
    if (state != 0)
      goto label_1;
    result = 2;
    state = gen_callee_000cec30(GT_LOAD_P(s32, value2->f_4), 2);
    state2 = 1;
  }
  if (state == 0)
  {
    result = 6;
    state2 = 5;
  }
  label_1:
  gen_callee_000cf2e0(fvalue, &frame.f_f4, GT_LOAD_P(s32, value2->f_4), result);

  frame.f_d8 = frame.f_f4;
  frame.f_d0 = frame.f_ec;
  frame.f_d4 = frame.f_f0;
  frame.f_cc = 0x3f800000;
  gen_callee2_000cf2e0(fvalue + 1.0f, &frame.f_100, GT_LOAD_P(s32, value2->f_4), result);
  frame.f_e8 = frame.f_d8;
  frame.f_c8 = frame.f_100;
  frame.f_c4 = frame.f_fc;
  frame.f_c0 = frame.f_f8;
  frame.f_f4 = frame.f_100;
  frame.f_f0 = frame.f_fc;
  frame.f_ec = frame.f_f8;
  frame.f_e4 = frame.f_d4;
  frame.f_e0 = frame.f_d0;
  frame.f_a8 = 0;
  frame.f_a4 = 0x3f800000;
  frame.f_a0 = 0;
  frame.f_cc = 0x3f800000;
  frame.f_bc = 0x3f800000;
  frame.f_9c = 0;
  frame.f_dc = 0x3f800000;
  gen_callee2_003468d4(&frame.f_e8, &frame.f_e8, &frame.f_c8);
  frame.f_cc = 0x3f800000;
  frame.f_b8 = frame.f_e8;
  frame.f_b4 = frame.f_e4;
  frame.f_b0 = frame.f_e0;
  frame.f_ac = 0;
  fvalue2 = (float) gen_callee_00346744(&frame.f_b8);
  gen_callee_003466a0(1.0f / GenSqrtF(fvalue2), &frame.f_b8);
  frame.f_9c = 0;
  fvalue3 = (float) gen_callee_00346744(&frame.f_a8);
  gen_callee_003466a0(1.0f / GenSqrtF(fvalue3), &frame.f_a8);
  gen_callee_0034682c(&frame.f_88, &frame.f_a8, &frame.f_b8);
  frame.f_60 = frame.f_a8;
  frame.f_5c = frame.f_a4;
  if (state2 < 2)
  {
    value4 = value4 ^ 1;
  }
  frame.f_58 = frame.f_a0;
  frame.f_50 = frame.f_b8;
  frame.f_54 = frame.f_9c;
  frame.f_48 = frame.f_b0;
  frame.f_4c = frame.f_b4;
  frame.f_40 = frame.f_d8;
  frame.f_70 = frame.f_88;
  frame.f_44 = frame.f_ac;
  frame.f_38 = frame.f_d0;
  frame.f_6c = frame.f_84;
  frame.f_68 = frame.f_80;
  frame.f_3c = frame.f_d4;
  frame.f_98 = frame.f_88;
  frame.f_94 = frame.f_84;
  frame.f_90 = frame.f_80;
  frame.f_8c = 0;
  frame.f_64 = 0;
  frame.f_34 = frame.f_cc;
  if (value4 == 0)
  {
    result = 0xbfc00000;
  }
  else
  {
    result = 0x3fc00000;
  }
  object3->f_10 = result;
  object3->f_0 = 0;
  object3->f_4 = 0x3f800000;
  object3->f_8 = 0;
  object3->f_c = 0x3f800000;
  object3->f_14 = 0x3f800000;
  object3->f_18 = 0;
  object3->f_1c = 0x3f800000;
  object3->f_20 = result;
  object3->f_24 = 0x40200000;
  object3->f_28 = 0;
  object3->f_2c = 0x3f800000;
  object3->f_30 = 0;
  object3->f_34 = 0x40200000;
  object3->f_3c = 0x3f800000;
  object3->f_38 = 0;
  gen_callee_00346774(object3, &frame.f_70, object3);
  gen_callee_00346774(&object3->f_10, &frame.f_70, &object3->f_10);
  gen_callee_00346774(&object3->f_20, &frame.f_70, &object3->f_20);
  gen_callee_00346774(&object3->f_30, &frame.f_70, &object3->f_30);
  return;
}
