/* GT PSP EBOOT 0x001edaec - leaf helper */
#include "p2r5_b07_01.h"
void p2r5_p2r5_b07_01_001edaec(u32 value, Arg1Object_9d9110 *object2, Arg2Object_77cb17 *object3, Arg3Object_dcc0bc *object4)
{
  Frame_001edaec frame;
  u8 word;
  s32 offset;
  LocalView_p2r5_b07_01_001edaec_fval *object_ptr;
  Arg3Object_dcc0bc *item_ptr;
  Arg3Object_dcc0bc *node_ptr;
  Arg3Object_dcc0bc *record_ptr;
  u32 *aux_ptr;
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
  offset = 2;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  frame.slot_11c = object4->f32_4;
  frame.slot_120 = object4->f32_0;
  frame.slot_118 = object4->f32_8;
  frame.slot_10c = object4->f32_c;
  offset = 2;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  frame.slot_114 = frame.slot_11c;
  frame.slot_110 = frame.slot_120;
  frame.slot_108 = frame.slot_118;
  frame.slot_104 = frame.slot_10c;
  if ((object3 == 0) || ((offset = GT_LOAD_FN(Vcall_001edaec_1, GT_LOAD_P(Vtable_001edaec_object3, object3->ptr_0)->ptr_28)(object3, object2, object3, object4), offset == 0)))
  {
    FUN_001a4c24(object2);
    aux_ptr = 0;
  }
  else
  {
    object2->u8_118 = 1;
    aux_ptr = &frame.slot_100;
    GT_STORE_P(object2->ptr_11c , object3);
    frame.slot_ec = object3->f32_1c;
    frame.slot_f8 = object3->f32_18;
    frame.slot_100 = 0;
    frame.slot_fc = 0;
    frame.slot_f4 = 0;
    frame.slot_f0 = 0;
    frame.slot_e8 = frame.slot_f8;
    frame.slot_e4 = frame.slot_ec;
  }
  limit_f = 1.0f;
  frame.slot_e0[3] = 1.0f;
  object_ptr = (void *) frame.slot_e0;
  while (1)
  {
    object_ptr->f32_8 = 1.0f;
    object_ptr->f32_4 = 1.0f;
    object_ptr->f32_0 = 1.0f;
    if ((&frame.slot_a0) == (((void *) object_ptr) + 0x10))
      break;
    object_ptr->f32_1c = 1.0f;
    object_ptr = ((void *) object_ptr) + 0x10;
  }

  offset = FUN_00202ec8(value);
  object_ptr = 0;
  if (offset == 4)
  {
    value_f = (float) FUN_001a4b68(object2);
    scale_f = (float) FUN_001a4b80(object2);
    weight_f = GenDivF(object4->f32_0, value_f);
    rate_f = object4->f32_8;
    time_f = GenDivF(object4->f32_4, scale_f);
    scale_f = GenDivF(object4->f32_c, scale_f);
    object_ptr = FUN_00202e94(value, 0);
    rate_f = GenDivF(rate_f, value_f);
    item_ptr = FUN_00202e94(value, 1);
    node_ptr = FUN_00202e94(value, 3);
    record_ptr = FUN_00202e94(value, 2);
    frame.slot_70 = object_ptr->f32_c;
    frame.slot_7c = node_ptr->f32_c;
    ratio_f = GenSubF(limit_f, weight_f);
    frame.slot_74 = node_ptr->f32_4;
    frame.slot_78 = node_ptr->f32_8;
    frame.slot_60 = GenMulF(weight_f, record_ptr->f32_4);
    frame.slot_8c = GenAddF(GenMulF(ratio_f, node_ptr->f32_0), GenMulF(weight_f, record_ptr->f32_0));
    frame.slot_80 = GenAddF(GenMulF(ratio_f, object_ptr->f32_0), GenMulF(weight_f, item_ptr->f32_0));
    value_f = GenSubF(limit_f, rate_f);
    frame.slot_88 = GenAddF(GenMulF(ratio_f, frame.slot_74), frame.slot_60);
    frame.slot_6c = GenMulF(frame.slot_7c, value_f);
    frame.slot_84 = GenAddF(GenMulF(ratio_f, frame.slot_7c), GenMulF(weight_f, record_ptr->f32_c));
    factor_f = GenAddF(GenMulF(ratio_f, frame.slot_78), GenMulF(weight_f, record_ptr->f32_8));
    delta_f = GenSubF(limit_f, time_f);
    level_f = GenAddF(GenMulF(ratio_f, object_ptr->f32_4), GenMulF(weight_f, item_ptr->f32_4));
    offset_f = GenAddF(GenMulF(ratio_f, object_ptr->f32_8), GenMulF(weight_f, item_ptr->f32_8));
    ratio_f = GenAddF(GenMulF(ratio_f, frame.slot_70), GenMulF(weight_f, item_ptr->f32_c));
    frame.slot_90 = GenAddF(GenMulF(frame.slot_70, value_f), GenMulF(rate_f, item_ptr->f32_c));
    frame.slot_a0 = GenAddF(GenMulF(node_ptr->f32_0, value_f), GenMulF(rate_f, record_ptr->f32_0));
    frame.slot_9c = GenAddF(GenMulF(frame.slot_74, value_f), GenMulF(rate_f, record_ptr->f32_4));
    frame.slot_98 = GenAddF(GenMulF(frame.slot_78, value_f), GenMulF(rate_f, record_ptr->f32_8));
    frame.slot_130 = GenAddF(GenMulF(frame.slot_80, delta_f), GenMulF(time_f, frame.slot_8c));
    frame.slot_94 = GenAddF(frame.slot_6c, GenMulF(rate_f, record_ptr->f32_c));
    frame.slot_12c = GenAddF(GenMulF(level_f, delta_f), GenMulF(time_f, frame.slot_88));
    frame.slot_128 = GenAddF(GenMulF(offset_f, delta_f), GenMulF(time_f, factor_f));
    frame.slot_124 = GenAddF(GenMulF(ratio_f, delta_f), GenMulF(time_f, frame.slot_84));
    weight_f = GenAddF(GenMulF(object_ptr->f32_4, value_f), GenMulF(rate_f, item_ptr->f32_4));
    range_f = GenAddF(GenMulF(object_ptr->f32_8, value_f), GenMulF(rate_f, item_ptr->f32_8));
    value_f = GenAddF(GenMulF(object_ptr->f32_0, value_f), GenMulF(rate_f, item_ptr->f32_0));
    limit_f = GenSubF(limit_f, scale_f);
    factor_f = GenMulF(scale_f, factor_f);
    level_f = GenMulF(level_f, limit_f);
    FUN_001601c4(frame.slot_e0, &frame.slot_130);
    frame.slot_134 = GenAddF(GenMulF(frame.slot_90, delta_f), GenMulF(time_f, frame.slot_94));
    frame.slot_140 = GenAddF(GenMulF(value_f, delta_f), GenMulF(time_f, frame.slot_a0));
    frame.slot_13c = GenAddF(GenMulF(weight_f, delta_f), GenMulF(time_f, frame.slot_9c));
    frame.slot_138 = GenAddF(GenMulF(range_f, delta_f), GenMulF(time_f, frame.slot_98));
    weight_f = GenMulF(weight_f, limit_f);
    FUN_001601c4(frame.slot_d0, &frame.slot_140);
    frame.slot_14c = GenAddF(level_f, GenMulF(scale_f, frame.slot_88));
    frame.slot_144 = GenAddF(GenMulF(ratio_f, limit_f), GenMulF(scale_f, frame.slot_84));
    frame.slot_150 = GenAddF(GenMulF(frame.slot_80, limit_f), GenMulF(scale_f, frame.slot_8c));
    frame.slot_148 = GenAddF(GenMulF(offset_f, limit_f), factor_f);
    FUN_001601c4(frame.slot_c0, &frame.slot_150);
    frame.slot_154 = GenAddF(GenMulF(frame.slot_90, limit_f), GenMulF(scale_f, frame.slot_94));
    frame.slot_160 = GenAddF(GenMulF(value_f, limit_f), GenMulF(scale_f, frame.slot_a0));
    frame.slot_15c = GenAddF(weight_f, GenMulF(scale_f, frame.slot_9c));
    frame.slot_158 = GenAddF(GenMulF(range_f, limit_f), GenMulF(scale_f, frame.slot_98));
    FUN_001601c4(frame.slot_b0, &frame.slot_160);
    object_ptr = (void *) frame.slot_e0;
  }
  GT_LOAD_FN(Vcall_001edaec_2, GT_LOAD_P(Vtable_001edaec_object2, object2->ptr_0)->ptr_10c)(object2, gen_data_00488c14, 4, &frame.slot_120, aux_ptr, object_ptr);
  return;
}
