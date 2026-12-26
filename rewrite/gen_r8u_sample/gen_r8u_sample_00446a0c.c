/* GT PSP EBOOT 0x00446a0c - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_00446a0c(u32 value, GenObj_r8u_sample_arg1_6c765f *object2)
{
  GenFrame_00446a0c frame;
  s32 result;
  (void) value;
  if (object2 != 0)
  {
    gen_callee_004459b0(object2->f_ec, object2->f_f0, frame.f_16);
    if (object2->f_ec == 0)
    {
      result = object2->f_e0;
    }
    else
    {
      gen_callee_00331254(object2->f_ec);
      result = object2->f_e0;
    }
    gen_callee_004458d4(result, object2->f_e4, &frame.f_17);
    if (object2->f_e0 == 0)
    {
      result = object2->f_d4;
    }
    else
    {
      gen_callee_00331254(object2->f_e0);
      result = object2->f_d4;
    }
    gen_callee_004458c4(result, object2->f_d8, &frame.f_18);
    if (object2->f_d4 == 0)
    {
      result = object2->f_c8;
    }
    else
    {
      gen_callee_00331254(object2->f_d4);
      result = object2->f_c8;
    }
    gen_callee_004458b4(result, object2->f_cc, &frame.f_19);
    if (object2->f_c8 == 0)
    {
      result = object2->f_a8;
    }
    else
    {
      gen_callee_00331254(object2->f_c8);
      result = object2->f_a8;
    }
    gen_callee_003b7838(result, object2->f_ac, &frame.f_1a);
    if (object2->f_a8 != 0)
    {
      gen_callee_00331254(object2->f_a8);
    }
    object2->f_8c = 0;
    object2->f_8a = 0xffff;
    object2->f_88 = 0xffff;
    gen_callee_00445d08(&object2->f_7c, GT_LOAD_P(u16, object2->f_7c), GT_LOAD_P(u16, object2->f_80));
    gen_callee_00445f14(GT_LOAD_P(u16, object2->f_7c), GT_LOAD_P(u16, object2->f_80), &frame.f_1b);
    if (GT_LOAD_P(u16, object2->f_7c) != 0)
    {
      gen_callee_00331254(gt_u32_from_ptr(GT_LOAD_P(u16, object2->f_7c)));
    }
    object2->f_70 = 0;
    object2->f_6e = 0xffff;
    object2->f_6c = 0xffff;
    gen_callee_00445c28(&object2->f_60, GT_LOAD_P(u32, object2->f_60), GT_LOAD_P(u32, object2->f_64));
    gen_callee_00445e40(GT_LOAD_P(u32, object2->f_60), GT_LOAD_P(u32, object2->f_64), &frame.f_1c);
    if (GT_LOAD_P(u32, object2->f_60) != 0)
    {
      gen_callee_00331254(gt_u32_from_ptr(GT_LOAD_P(u32, object2->f_60)));
    }
    object2->f_54 = 0;
    object2->f_52 = 0xffff;
    object2->f_50 = 0xffff;
    gen_callee_00445b00(&object2->f_44, GT_LOAD_P(u16, object2->f_44), GT_LOAD_P(u16, object2->f_48));
    gen_callee_00445eb8(GT_LOAD_P(u16, object2->f_44), GT_LOAD_P(u16, object2->f_48), &frame.f_1d);
    if (GT_LOAD_P(u16, object2->f_44) == 0)
    {
      result = object2->f_38;
    }
    else
    {
      gen_callee_00331254(gt_u32_from_ptr(GT_LOAD_P(u16, object2->f_44)));
      result = object2->f_38;
    }
    gen_callee_004459ec(result, object2->f_3c, &frame.f_1e);
    if (object2->f_38 == 0)
    {
      result = object2->f_2c;
    }
    else
    {
      gen_callee_00331254(object2->f_38);
      result = object2->f_2c;
    }
    gen_callee_004459b0(result, object2->f_30, &frame.f_1f);
    if (object2->f_2c != 0)
    {
      gen_callee_00331254(object2->f_2c);
    }
    object2->f_e = 0xffff;
    object2->f_10 = 0;
    object2->f_c = 0xffff;
    gen_callee_00445a28(object2, GT_LOAD_P(u32, object2->f_0), GT_LOAD_P(u32, object2->f_4));
    gen_callee_00445f64(GT_LOAD_P(u32, object2->f_0), GT_LOAD_P(u32, object2->f_4), &frame.f_20);
    if (GT_LOAD_P(u32, object2->f_0) != 0)
    {
      gen_callee_00331254(gt_u32_from_ptr(GT_LOAD_P(u32, object2->f_0)));
    }
    gen_callee2_00360654(object2);
  }
  return;
}
