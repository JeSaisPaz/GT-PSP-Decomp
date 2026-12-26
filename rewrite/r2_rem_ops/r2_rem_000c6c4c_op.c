/* GT PSP EBOOT 0x000c6c4c - leaf helper */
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

void r2_rem_000c6c4c_op(float fvalue, GenObj_rem_arg1_cf44d9 *value2, s32 value3, s32 value4)
{
  GenFrame_000c6c4c frame;
  s32 offset;
  GenObj_rem_000c6c4c_ptr *entry;
  GenObj_rem_000c6c4c_ptr2 *entry2;
  GenObj_rem_000c6c4c_tmp2 *entry3;
  s32 offset2;
  s32 offset3;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  u64 result;
  s32 offset4;
  frame.f_4c = 9;
  offset = GT_LOAD_FN(GenVfn_000c6c4c_1, GT_LOAD_P(GenVt_000c6c4c_obj1, ((GenObj_rem_000c6c4c_obj1 *) GT_LOAD_P(GenObj_rem_000c6c4c_ptr, value2->f_c))->f_0)->f_18)(((GenObj_rem_000c6c4c_obj1 *) GT_LOAD_P(GenObj_rem_000c6c4c_ptr, value2->f_c)));
  entry = GT_LOAD_P(GenObj_rem_000c6c4c_ptr, value2->f_c);
  if (offset == 0)
  {
    frame.f_4c = 2;
    offset = GT_LOAD_FN(GenVfn_000c6c4c_1, GT_LOAD_P(GenVt_000c6c4c_ptr, entry->f_0)->f_18)(entry);
    if (offset == 0)
    {
      frame.f_4c = 6;
    }
    entry = GT_LOAD_P(GenObj_rem_000c6c4c_ptr, value2->f_c);
  }
  frame.f_50 = 8;
  offset = GT_LOAD_FN(GenVfn_000c6c4c_1, GT_LOAD_P(GenVt_000c6c4c_ptr, entry->f_0)->f_18)(entry);
  if (offset == 0)
  {
    frame.f_50 = 1;
    offset = GT_LOAD_FN(GenVfn_000c6c4c_1, GT_LOAD_P(GenVt_000c6c4c_obj1, ((GenObj_rem_000c6c4c_obj1 *) GT_LOAD_P(GenObj_rem_000c6c4c_ptr, value2->f_c))->f_0)->f_18)(((GenObj_rem_000c6c4c_obj1 *) GT_LOAD_P(GenObj_rem_000c6c4c_ptr, value2->f_c)));
    if (offset == 0)
    {
      frame.f_50 = 6;
    }
  }
  result = gen_callee_7961cc_000c62bc(0.0f, fvalue, value2, frame.f_4c, value2->f_30, value2->f_34, &frame.f_a0, frame.f_80);
  value2->f_30_u64 = result;
  result = gen_callee_104c56_000c62bc(0.0f, fvalue, value2, frame.f_50, (s32) result, (s32) (((u64) result) >> 0x20), &frame.f_90, 0);
  value2->f_30_u64 = result;
  result = gen_callee_f79485_000c62bc(0.0f, GenAddF(fvalue, 1.0f), value2, frame.f_4c, (s32) result, (s32) (((u64) result) >> 0x20), frame.f_b0, 0);
  frame.f_44 = value4 << 9;
  value2->f_30_u64 = result;
  frame.f_48 = value4 << 3;
  frame.f_bc = frame.f_8c;
  frame.f_b8 = frame.f_88;
  frame.f_b4 = frame.f_84;
  offset2 = 0;
  frame.f_c0 = frame.f_90;
  gen_callee_04de04_003468d4(&frame.f_c0, &frame.f_c0, &frame.f_a0);
  frame.f_70 = frame.f_c0;
  offset = 0;
  offset3 = frame.f_44 - frame.f_48;
  frame.f_6c = frame.f_bc;
  frame.f_68 = frame.f_b8;
  frame.f_64 = frame.f_b4;
  fvalue2 = (float) gen_callee_a7fe58_00346744(&frame.f_70);
  fvalue3 = GenDivF(GenSqrtF(fvalue2), 20.0f);
  fvalue2 = (float) gen_callee_a7fe58_00346744(&frame.f_70);
  gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue2)), &frame.f_70);
  do
  {
    frame.f_e0 = frame.f_70;
    frame.f_dc = frame.f_6c;
    frame.f_d8 = frame.f_68;
    frame.f_d4 = frame.f_64;
    gen_callee_35b771_003466a0(fvalue3, &frame.f_e0);
    fvalue2 = gt_fpu_cvt_s_w(offset);
    frame.f_c8 = frame.f_d8;
    offset = offset + 1;
    frame.f_d0 = frame.f_e0;
    frame.f_cc = frame.f_dc;
    frame.f_c4 = frame.f_d4;
    gen_callee_35b771_003466a0(fvalue2, &frame.f_d0);
    frame.f_60 = frame.f_a0;
    frame.f_5c = frame.f_9c;
    frame.f_58 = frame.f_98;
    frame.f_54 = frame.f_94;
    gen_callee_29d606_00346890(&frame.f_60, &frame.f_60, &frame.f_d0);
    result = gen_callee_5a2555_000c569c(value2, 0, value2->f_30, value2->f_34, &frame.f_60);
    entry2 = (void *) ((((u8 *)((((u8 *)((((u8 *)(((void *) value2) + offset2)) + (offset3)))) + ((value3 * 0x3f0))))) + (0xab0)));
    value2->f_30_u64 = result;
    offset2 = offset2 + 0x18;
    entry2->f_8 = frame.f_58;
    entry2->f_0 = frame.f_60;
    entry2->f_4 = GenAddF(frame.f_5c, 0.05f);
  }
  while (offset != 0x15);
  fvalue = GenAddF(fvalue, 0.3f);
  result = gen_callee_7961cc_000c62bc(0.0f, fvalue, value2, frame.f_4c, value2->f_30, value2->f_34, &frame.f_a0, frame.f_80);
  fvalue4 = 1.0f;
  offset = 0;
  value2->f_30_u64 = result;
  result = gen_callee_104c56_000c62bc(0.0f, fvalue, value2, frame.f_50, (s32) result, (s32) (((u64) result) >> 0x20), &frame.f_90, 0);
  offset2 = 0;
  value2->f_30_u64 = result;
  result = gen_callee_f79485_000c62bc(0.0f, GenAddF(fvalue, fvalue4), value2, frame.f_4c, (s32) result, (s32) (((u64) result) >> 0x20), frame.f_b0, 0);
  value2->f_30_u64 = result;
  frame.f_e8 = frame.f_88;
  offset4 = frame.f_44 - frame.f_48;
  frame.f_e4 = frame.f_84;
  frame.f_f0 = frame.f_90;
  frame.f_ec = frame.f_8c;
  gen_callee_04de04_003468d4(&frame.f_f0, &frame.f_f0, &frame.f_a0);
  frame.f_70 = frame.f_f0;
  frame.f_6c = frame.f_ec;
  frame.f_68 = frame.f_e8;
  frame.f_64 = frame.f_e4;
  fvalue2 = (float) gen_callee_a7fe58_00346744(&frame.f_70);
  fvalue3 = (float) gen_callee_a7fe58_00346744(&frame.f_70);
  gen_callee_35b771_003466a0(GenDivF(fvalue4, GenSqrtF(fvalue3)), &frame.f_70);
  do
  {
    frame.f_110 = frame.f_70;
    frame.f_10c = frame.f_6c;
    frame.f_108 = frame.f_68;
    frame.f_104 = frame.f_64;
    gen_callee_35b771_003466a0(GenDivF(GenSqrtF(fvalue2), 20.0f), &frame.f_110);
    fvalue3 = gt_fpu_cvt_s_w(offset);
    frame.f_f8 = frame.f_108;
    offset = offset + 1;
    frame.f_100 = frame.f_110;
    frame.f_fc = frame.f_10c;
    frame.f_f4 = frame.f_104;
    gen_callee_35b771_003466a0(fvalue3, &frame.f_100);
    frame.f_60 = frame.f_a0;
    frame.f_5c = frame.f_9c;
    frame.f_58 = frame.f_98;
    frame.f_54 = frame.f_94;
    gen_callee_29d606_00346890(&frame.f_60, &frame.f_60, &frame.f_100);
    result = gen_callee_5a2555_000c569c(value2, 0, value2->f_30, value2->f_34, &frame.f_60);
    entry3 = ((GenObj_rem_000c6c4c_tmp2 *)(void *)(((u8 *)((((u8 *)((((u8 *)(((void *) value2) + offset2)) + (offset4)))) + ((value3 * 0x3f0))))) + (0xab0)));
    value2->f_30_u64 = result;
    offset2 = offset2 + 0x18;
    entry3->f_c = frame.f_60;
    entry3->f_10 = GenAddF(frame.f_5c, 0.05f);
    entry3->f_14 = frame.f_58;
  }
  while (offset != 0x15);
  return;
}
