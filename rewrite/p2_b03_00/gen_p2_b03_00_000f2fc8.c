/* GT PSP EBOOT 0x000f2fc8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f2fc8(Arg0Object_c39e47 *object, void *value2)
{
  Frame_000f2fc8 frame;
  LocalView_p2_b03_00_000f2fc8_tmp *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  float limit_f;
  float range_f;
  float amount_f;
  float gain_f;
  float output_f;
  u64 result;
  object_ptr = FUN_002ee834(value2);
  FUN_5ca4_00352a00(1);
  FUN_003527f4(object);
  FUN_5ca4_00352a00(0);
  FUN_003527f4(&object->f32_40);
  FUN_003529a0();
  FUN_003523c0();
  FUN_003527f4(((void *) object) + 0x80);
  FUN_00352940();
  frame.slot_24 = gen_data_0048642c;
  frame.slot_28 = gen_data_00486428;
  frame.slot_2c = gen_data_00486424;
  frame.slot_30 = gen_data_00486420;
  object->f32_c0 = object->f32_0;
  object->f32_c4 = object->f32_10;
  object->f32_c8 = object->f32_20;
  object->f32_cc = object->f32_30;
  object->f32_d0 = object->f32_4;
  object->f32_d4 = object->f32_14;
  object->f32_d8 = object->f32_24;
  object->f32_dc = object->f32_34;
  FUN_003529a0();
  FUN_003523c0();
  FUN_003567a8(&frame.slot_40, &frame.slot_30);
  FUN_00352940();
  rate_f = GenSubF(object->f32_28, 1.0f);
  object->f32_f8 = object->f32_44;
  object->f32_ec = object->f32_40;
  object->f32_f0 = object->f32_50;
  object->f32_f4 = object->f32_60;
  object->f32_fc = object->f32_54;
  object->f32_100 = object->f32_64;
  object->f32_104 = object->f32_48;
  object->f32_108 = object->f32_58;
  object->f32_10c = object->f32_68;
  object->f32_130 = 0.01f;
  object->f32_134 = 1000.0f;
  if (rate_f != 0.0f)
  {
    object->f32_130 = GenDivF(object->f32_38, rate_f);
  }
  rate_f = GenAddF(object->f32_28, 1.0f);
  if (rate_f == 0.0f)
  {
    rate_f = object_ptr->f32_4;
  }
  else
  {
    object->f32_134 = GenDivF(object->f32_38, rate_f);
    rate_f = object_ptr->f32_4;
  }
  value_f = object_ptr->f32_8;
  scale_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(rate_f));
  if ((s32) gt_fpu_bits(rate_f) < 1)
  {
    scale_f = 1.0f;
    rate_f = 1.4013e-45f;
  }
  amount_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(value_f));
  if ((s32) gt_fpu_bits(value_f) < 1)
  {
    value_f = 1.4013e-45f;
    amount_f = 1.0f;
  }
  gain_f = object->f32_0;
  if (gain_f == 0.0f)
  {
    range_f = 0.0f;
    offset_f = -1.0f;
    level_f = 1.0f;
    time_f = 2.0f;
    delta_f = object->f32_130;
  }
  else
  {
    delta_f = object->f32_130;
    level_f = GenDivF(GenMulF(delta_f, GenAddF(object->f32_20, 1.0f)), gain_f);
    offset_f = GenDivF(GenMulF(GenSubF(object->f32_20, 1.0f), delta_f), gain_f);
    time_f = GenSubF(level_f, offset_f);
    range_f = GenAddF(offset_f, level_f);
  }
  output_f = object->f32_14;
  if (output_f == 0.0f)
  {
    weight_f = -1.0f;
    factor_f = 1.0f;
    ratio_f = 2.0f;
    limit_f = 0.0f;
  }
  else
  {
    factor_f = GenDivF(GenMulF(delta_f, GenAddF(object->f32_24, 1.0f)), output_f);
    weight_f = GenDivF(GenMulF(GenSubF(object->f32_24, 1.0f), delta_f), output_f);
    ratio_f = GenSubF(factor_f, weight_f);
    limit_f = GenAddF(weight_f, factor_f);
  }
  object->f32_e4 = frame.slot_3c;
  object->f32_e0 = frame.slot_40;
  object->f32_e8 = frame.slot_38;
  object->f32_148 = rate_f;
  object->f32_14c = value_f;
  object->f32_114 = range_f;
  object->f32_11c = limit_f;
  object->f32_110 = time_f;
  object->f32_118 = ratio_f;
  object->f32_120 = 1.0f;
  if (GenMulF(delta_f, scale_f) != 0.0f)
  {
    object->f32_120 = GenDivF(time_f, GenMulF(delta_f, scale_f));
  }
  object->f32_124 = 1.0f;
  if (GenMulF(delta_f, amount_f) != 0.0f)
  {
    object->f32_124 = GenDivF(ratio_f, GenMulF(delta_f, amount_f));
  }
  object->f32_138 = offset_f;
  object->f32_13c = level_f;
  object->f32_140 = weight_f;
  object->f32_144 = factor_f;
  object->f32_128 = 90.0f;
  object->f32_12c = 1.0f;
  if (output_f != 0.0f)
  {
    rate_f = (float) fn_str_hbinaryreader_00361f0c(GenDivF(1.0f, output_f));
    result = FUN_0036cf28(GenMulF(GenAddF(rate_f, rate_f), 180.0f));
    result = FUN_0036d720((s32) result, (s32) (((u64) result) >> 0x20), 0x54442d18, 0x400921fb);
    rate_f = (float) FUN_9332_0036dec8((s32) result, (s32) (((u64) result) >> 0x20));
    object->f32_128 = rate_f;
    object->f32_12c = GenDivF(gain_f, output_f);
  }
  return;
}
