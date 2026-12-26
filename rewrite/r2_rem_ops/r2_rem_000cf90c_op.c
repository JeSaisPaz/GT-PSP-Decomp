/* GT PSP EBOOT 0x000cf90c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000cf90c_op(float fvalue, float fvalue2, u32 *object3, GenObj_rem_arg3_c76783 *object4, GenObj_rem_arg4_c76783 *object5, u32 value6)
{
  GenFrame_000cf90c frame;
  u8 word;
  s32 offset;
  u32 offset2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  offset = 2;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  offset = 1;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  object4->f_0 = 0.0f;
  object4->f_4 = 0.0f;
  object4->f_8 = 0.0f;
  object5->f_0 = GenBitsF32((u32) 0);
  object5->f_4 = GenBitsF32((u32) 0);
  object5->f_8 = GenBitsF32((u32) 0);
  offset = gen_callee_000d75c4(*object3);
  if (offset != 0)
  {
    fvalue3 = gen_callee_000cebc8((fvalue + 2.0f) + fvalue2, object3);
    fvalue6 = 5.0f;
    fvalue4 = gen_callee_000cebc8(fvalue - 2.0f, object3);
    gen_callee_000cf2e0(fvalue3, &frame.f_ec, object3, value6);
    frame.f_b0 = frame.f_ec;
    frame.f_a8 = frame.f_e4;
    frame.f_ac = frame.f_e8;
    gen_callee2_000cf2e0(fvalue4, &frame.f_f8, object3, value6);
    frame.f_fc = frame.f_f0;
    frame.f_9c = frame.f_f0;
    frame.f_104 = frame.f_f8;
    frame.f_100 = frame.f_f4;
    frame.f_a4 = frame.f_f8;
    frame.f_a0 = frame.f_f4;
    gen_callee_00346a68(&frame.f_104, &frame.f_104, &frame.f_b0);
    frame.f_bc = frame.f_104;
    frame.f_b8 = frame.f_100;
    frame.f_b4 = frame.f_fc;
    fvalue5 = (float) gen_callee_00346720(&frame.f_bc);
    gen_callee_003465e8(1.0f / GenSqrtF(fvalue5), &frame.f_bc);
    fvalue3 = gen_callee_00362e88(-frame.f_b8);
    object5->f_0 = fvalue3;
    fvalue3 = gen_callee_00362fbc(gt_fpu_from_bits(frame.f_bc), gt_fpu_from_bits(frame.f_b4));
    object5->f_4 = fvalue3;
    frame.f_d4 = 0.0f;
    frame.f_d0 = GenBitsF32((u32) 0x3f800000);
    frame.f_cc = 0.0f;
    gen_callee_003469d0(&frame.f_e0, &frame.f_d4, &frame.f_bc);
    frame.f_114 = frame.f_d8;
    frame.f_cc = frame.f_d8;
    frame.f_11c = frame.f_e0;
    frame.f_118 = frame.f_dc;
    frame.f_d4 = frame.f_e0;
    frame.f_d0 = GenBitsF32((u32) frame.f_dc);
    gen_callee2_003465e8(1.0f, &frame.f_11c);
    frame.f_110 = frame.f_b0;
    frame.f_10c = frame.f_ac;
    frame.f_108 = frame.f_a8;
    gen_callee2_00346a68(&frame.f_110, &frame.f_110, &frame.f_11c);
    frame.f_98 = frame.f_110;
    frame.f_94 = frame.f_10c + fvalue6;
    frame.f_90 = frame.f_108;
    frame.f_134 = frame.f_d4;
    frame.f_130 = gt_fpu_bits(frame.f_d0);
    frame.f_12c = frame.f_cc;
    gen_callee2_003465e8(1.0f, &frame.f_134);
    frame.f_128 = frame.f_b0;
    frame.f_124 = frame.f_ac;
    frame.f_120 = frame.f_a8;
    gen_callee_00346a34(&frame.f_128, &frame.f_128, &frame.f_134);
    frame.f_88 = frame.f_124 + fvalue6;
    frame.f_8c = frame.f_128;
    frame.f_84 = frame.f_120;
    frame.f_4c = 0xffffffff;
    frame.f_50 = 0;
    offset2 = gen_callee_000d75c4(*object3);
    gen_callee_bf0ede_000f6b84(offset2, &frame.f_80, &frame.f_98);
    frame.f_94 = (float) frame.f_7c;
    frame.f_98 = frame.f_80;
    frame.f_90 = (float) frame.f_78;
    offset2 = gen_callee_000d75c4(*object3);
    gen_callee_bf0ede_000f6b84(offset2, &frame.f_80, &frame.f_8c);
    frame.f_138 = frame.f_78;
    frame.f_84 = (float) frame.f_78;
    frame.f_140 = frame.f_80;
    frame.f_13c = frame.f_7c;
    frame.f_8c = frame.f_80;
    frame.f_88 = (float) frame.f_7c;
    gen_callee2_00346a68(&frame.f_140, &frame.f_140, &frame.f_98);
    frame.f_d4 = frame.f_140;
    frame.f_d0 = frame.f_13c;
    frame.f_cc = (float) frame.f_138;
    fvalue5 = (float) gen_callee2_00346720(&frame.f_d4);
    gen_callee2_003465e8(1.0f / GenSqrtF(fvalue5), &frame.f_d4);
    gen_callee2_003469d0(&frame.f_e0, &frame.f_bc, &frame.f_d4);
    frame.f_c4 = frame.f_dc;
    frame.f_c0 = frame.f_d8;
    frame.f_c8 = frame.f_e0;
    fvalue3 = gen_callee2_00362fbc(GenSqrtF((frame.f_e0 * frame.f_e0) + (frame.f_d8 * frame.f_d8)), gt_fpu_from_bits(frame.f_dc));
    object5->f_8 = fvalue3;
    object4->f_8 = frame.f_a8;
    object4->f_0 = frame.f_b0;
    object4->f_4 = frame.f_ac;
  }
  return;
}
