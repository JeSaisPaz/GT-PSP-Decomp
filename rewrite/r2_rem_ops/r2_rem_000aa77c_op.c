/* GT PSP EBOOT 0x000aa77c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000aa77c_op(GenObj_rem_arg0_f106d2 *value)
{
  GenFrame_000aa77c frame;
  GenObj_rem_000aa77c_tmp *entry;
  s32 index;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  gen_callee_1f0468_00363c24(value->f_14, &frame.f_150, &frame.f_14c);
  frame.f_fc = GenNegF(frame.f_150);
  frame.f_f0 = frame.f_150;
  frame.f_e8 = frame.f_14c;
  frame.f_104 = frame.f_14c;
  frame.f_100 = frame.f_150;
  frame.f_f8 = frame.f_14c;
  frame.f_f4 = frame.f_14c;
  frame.f_ec = frame.f_fc;
  gen_callee_48050a_003490c8(&frame.f_f4);
  gen_callee_3c8052_000a7868(&frame.f_120, &frame.f_104, ((void *) (((void *) value) + (value->f_3e8 * 0x28))) + 0x284);
  frame.f_140 = frame.f_120;
  frame.f_13c = frame.f_11c;
  gen_callee_fbcaa0_00346560(value->f_48, &frame.f_140);
  frame.f_138 = value->f_3c;
  frame.f_134 = value->f_40;
  gen_callee_d696bb_00346c30(&frame.f_138, &frame.f_138, &frame.f_140);
  frame.f_128 = frame.f_138;
  frame.f_124 = frame.f_134;
  gen_callee_142fb0_000a94c4(value, &frame.f_130, &frame.f_104, &frame.f_128);
  gen_callee_757adb_000a8a78(value, &frame.f_130, &frame.f_128, &frame.f_110);
  gen_callee_227e9c_00346d90(frame.f_118, &frame.f_f4, &frame.f_130);
  frame.f_12c = GenAddF(frame.f_12c, frame.f_10c);
  frame.f_130 = GenAddF(frame.f_130, frame.f_110);
  gen_callee_14b1f3_000a9340(value);
  entry = ((void *) value) + (value->f_3e8 * 0x44);
  entry->f_84 = entry->f_84 | 1;
  entry = ((void *) value) + (value->f_3e8 * 0x44);
  if (entry->f_98 == 0)
  {
    entry->f_98_u32 = value->f_3ec;
    entry = ((void *) (((void *) value) + (value->f_3e8 * 0x44))) + 0x80;
    entry->f_10 = value->f_3e0;
    entry->f_14 = value->f_3e4;
    fvalue4 = value->f_42c;
  }
  else
  {
    fvalue4 = value->f_42c;
  }
  frame.f_148 = frame.f_130;
  frame.f_144 = frame.f_12c;
  gen_callee_8d6dfe_00346560(GenDivF(1.0f, fvalue4), &frame.f_148);
  gen_callee_3171eb_00346c0c(&value->f_3c, &value->f_3c, &frame.f_148);
  fvalue4 = value->f_44;
  fvalue = GenAddF(fvalue4, GenMulF(frame.f_108, GenDivF(1.0f, value->f_42c)));
  value->f_44 = fvalue;
  if (fvalue4 < 0.0f)
  {
    if (fvalue <= 0.0f)
    {
      index = value->f_3e8;
      goto label_1;
    }
    value->f_44 = GenBitsF32((u32) 0);
  }
  else
  {
    if (0.0f <= fvalue)
    {
      index = value->f_3e8;
      goto label_1;
    }
    value->f_44 = GenBitsF32((u32) 0);
  }
  index = value->f_3e8;
  label_1:
  entry = ((void *) value) + (index * 0x44) + 0x60;

  frame.f_e0 = 0.0f;
  frame.f_e4 = GenNegF(entry->f_34);
  frame.f_dc = GenNegF(entry->f_30);
  frame.f_d8 = 0;
  gen_callee_ca6122_0034a648(frame.f_80);
  fvalue2 = gen_callee_6bd306_00152408(0, value->f_3fc_u32);
  gen_callee_fb2a33_0034b3b0(fvalue2, frame.f_80);
  fvalue2 = gen_callee_689f85_00152338(0, value->f_3fc_u32);
  gen_callee_493d73_0034b2e4(fvalue2, frame.f_80);
  fvalue4 = (float) gen_callee_a84e9b_001523a0(0, value->f_3fc_u32);
  gen_callee_67d054_0034b47c(GenNegF(fvalue4), frame.f_80);
  gen_callee_375448_0034a724(frame.f_80, frame.f_80);
  frame.f_d4 = frame.f_7c;
  frame.f_d0 = frame.f_6c;
  frame.f_cc = frame.f_5c;
  frame.f_c8 = frame.f_4c;
  gen_callee_74b29b_0034682c(&frame.f_94, &frame.f_e4, &frame.f_d4);
  frame.f_c4 = frame.f_94;
  frame.f_c0 = frame.f_90;
  frame.f_bc = frame.f_8c;
  gen_callee_a47531_0034682c(&frame.f_94, &frame.f_d4, &frame.f_c4);
  value->f_40c = GenBitsF32((u32) frame.f_94);
  value->f_414 = GenBitsF32((u32) frame.f_8c);
  value->f_410 = GenBitsF32((u32) frame.f_90);
  frame.f_ac = frame.f_8c;
  frame.f_b0 = frame.f_90;
  frame.f_b4 = frame.f_94;
  frame.f_a8 = 0;
  fvalue2 = gen_callee_863a8b_00346bcc(&frame.f_130, &frame.f_130);
  frame.f_a0 = value->f_44;
  value->f_418 = fvalue2;
  frame.f_a4 = 0;
  frame.f_9c = 0;
  frame.f_98 = 0;
  fvalue = (float) gen_callee_f611e3_003467ec(&frame.f_b4, &frame.f_a4);
  fvalue4 = value->f_44;
  if (0.0f < fvalue4)
  {
    if (fvalue < 0.0f)
    {
      value->f_44 = GenAddF(fvalue4, GenMulF(fvalue, fvalue4));
      index = value->f_3e8;
    }
    else
    {
      index = value->f_3e8;
    }
  }
  else
  {
    index = value->f_3e8;
  }
  fvalue = value->f_48;
  fvalue4 = (float) gen_callee_fbeb3b_00346bec(((void *) value) + (index * 0x28) + 0x284, frame.f_118);
  value->f_48 = GenAddF(fvalue, GenMulF(fvalue4, GenDivF(1.0f, value->f_430)));
  if (value->f_3fc != 0)
  {
    entry = ((void *) (((void *) value) + (value->f_3e8 * 0x44))) + 0x60;
    frame.f_e4 = entry->f_4;
    frame.f_e0 = 0.0f;
    frame.f_dc = GenNegF(entry->f_8);
    fvalue2 = gen_callee_b27d8f_00152200(0.0f, gt_ptr_from_u32(value->f_3fc_u32));
    fvalue3 = gen_callee_d3279e_001522d0(0, value->f_3fc_u32);
    fvalue4 = (float) gen_callee_6329a8_00152268(0, value->f_3fc_u32);
    gen_callee_fb1fdb_00348bdc(fvalue2, fvalue3, GenNegF(fvalue4), &frame.f_94);
    gen_callee_ceaacf_00347aa8(&frame.f_94, &frame.f_e4);
    fvalue = GenAddF(frame.f_e0, value->f_24);
    value->f_400 = GenAddF(frame.f_e4, value->f_1c);
    fvalue4 = (float) gen_callee_a13b4b_001512e8(value->f_3fc_u32);
    value->f_404 = GenAddF(fvalue, GenMulF(fvalue4, 0.3f));
    value->f_408 = GenSubF(frame.f_dc, value->f_20);
    value->f_43f = 1;
  }
  fvalue4 = (float) gen_callee_762690_00346708(&frame.f_130);
  return GenSqrtF(fvalue4);
}
