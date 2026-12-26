/* GT PSP EBOOT 0x0011f81c - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011f81c(Arg0Object_914de5 *value, Arg1Object_5a3c89 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  u8 *value_bytes = (u8 *) value;
  Frame_0011f81c frame;
  u32 word;
  LocalView_b04_course_02_0011f81c_ptr *object_ptr;
  float *aux_ptr;
  s32 offset;
  LocalView_b04_course_02_0011f81c_ptr2 *item_ptr;
  float *temp_ptr;
  u8 data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  u32 field_value;
  aux_ptr = frame.slot_150;
  item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_0011f81c_ptr2, value->ptr_c)->voidptr_244);
  object_ptr = (void *) GT_LOAD_FN(Vcall_0011f81c_2, GT_LOAD_P(Vtable_0011f81c_ptr2, item_ptr->ptr_0)->ptr_38)(item_ptr, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), value6, fvalue7);
  frame.slot_114 = object_ptr->u32_0;
  frame.slot_110 = object_ptr->u32_4;
  frame.slot_10c = object_ptr->u32_8;
  frame.slot_108 = object_ptr->u32_c;
  FUN_6769_003468d4(&frame.slot_114, &frame.slot_114, &value->f32_10);
  frame.slot_104 = frame.slot_114;
  frame.slot_100 = frame.slot_110;
  frame.slot_fc = frame.slot_10c;
  frame.slot_f8 = frame.slot_108;
  FUN_c667_003466d4(gen_fdata_004d9d68, &frame.slot_104);
  frame.slot_12c = frame.slot_fc;
  frame.slot_128 = frame.slot_f8;
  frame.slot_ec = frame.slot_fc;
  frame.slot_e8 = frame.slot_f8;
  frame.slot_134 = frame.slot_104;
  frame.slot_130 = frame.slot_100;
  frame.slot_f4 = frame.slot_104;
  frame.slot_f0 = frame.slot_100;
  FUN_6769_003468d4(&frame.slot_134, &frame.slot_134, &value->f32_20);
  frame.slot_124 = GenBitsF32((u32) frame.slot_134);
  frame.slot_120 = frame.slot_130;
  frame.slot_11c = frame.slot_12c;
  frame.slot_118 = frame.slot_128;
  FUN_c667_003466d4(gen_fdata_004d9d68, &frame.slot_124);
  word = frame.slot_118;
  scale_f = GenBitsF32((u32) frame.slot_120);
  frame.slot_150[3] = (float) frame.slot_124;
  frame.slot_140 = frame.slot_120;
  frame.slot_13c = frame.slot_11c;
  frame.slot_138 = frame.slot_118;
  factor_f = frame.slot_124;
  field_value = frame.slot_11c;
  FUN_776c_003468d4((float *) (((u8 *) frame.slot_150) + 12), (float *) (((u8 *) frame.slot_150) + 12), &value->f32_30);
  frame.slot_e4 = frame.slot_150[3];
  frame.slot_e0 = frame.slot_140;
  frame.slot_dc = frame.slot_13c;
  frame.slot_d8 = frame.slot_138;
  if (0 < value->s32_1cc)
  {
    value->s32_1cc = value->s32_1cc + (-1);
    frame.slot_e4 = GenBitsF32((u32) 0);
    frame.slot_e0 = 0;
    frame.slot_dc = 0;
    frame.slot_d8 = 0;
  }
  temp_ptr = frame.slot_d4;
  object_ptr = (void *) GT_LOAD_FN(Vcall_0011f81c_2, GT_LOAD_P(Vtable_0011f81c_ptr2, item_ptr->ptr_0)->ptr_38)(item_ptr, 0, 0, 0, 0, 0, 0.0f);
  value->f32_10 = GenBitsF32((u32) object_ptr->u32_0);
  data_word = 0;
  value->f32_14 = GenBitsF32((u32) object_ptr->u32_4);
  value->f32_18 = GenBitsF32((u32) object_ptr->u32_8);
  value->f32_1c = GenBitsF32((u32) object_ptr->u32_c);
  value->f32_20 = GenBitsF32((u32) frame.slot_f4);
  value->f32_28 = GenBitsF32((u32) frame.slot_ec);
  value->f32_2c = GenBitsF32((u32) frame.slot_e8);
  value->f32_24 = GenBitsF32((u32) frame.slot_f0);
  value->f32_30 = factor_f;
  value->f32_3c = GenBitsF32((u32) word);
  value->f32_34 = scale_f;
  value->f32_38 = GenBitsF32((u32) field_value);
  FUN_1eba_0034a648(frame.slot_c0);
  FUN_650c_0034b47c(gt_fpu_from_bits(value2->u32_58), frame.slot_c0);
  FUN_650c_0034b2e4(GenNegF(value2->f32_50), frame.slot_c0);
  FUN_650c_0034b3b0(GenNegF(value2->f32_54), frame.slot_c0);
  FUN_00346774(temp_ptr, frame.slot_c0, &frame.slot_e4);
  offset = 0;
  ratio_f = GenNegF(gen_data_00486638);
  do
  {
    *aux_ptr = 0.0f;
    offset = offset + 1;
    value_f = *temp_ptr;
    if (200.0f < GenAbsF(value_f))
    {
      data_word = 1;
      if (value_f < ratio_f)
      {
        *temp_ptr = ratio_f;
        value_f = ratio_f;
      }
      if (500.0f < value_f)
      {
        *temp_ptr = 500.0f;
        value_f = 1.0f;
      }
      else
      {
        value_f = GenDivF(value_f, 500.0f);
      }
      *temp_ptr = value_f;
      *aux_ptr = value_f;
    }
    temp_ptr = (float *) (((u8 *) temp_ptr) + 4);
    aux_ptr = (float *) (((u8 *) aux_ptr) + 4);
  }
  while (offset != 3);
  scale_f = FUN_00346744(&frame.slot_f4);
  ratio_f = (float) FUN_00345d7c(scale_f);
  if (GenMulF(ratio_f, 3.6f) < 60.0f)
  {
    ratio_f = GenDivF(GenMulF(ratio_f, 3.6f), 60.0f);
    frame.slot_150[2] = GenMulF(ratio_f, frame.slot_150[2]);
    frame.slot_150[0] = GenMulF(frame.slot_150[0], ratio_f);
    frame.slot_150[1] = GenMulF(ratio_f, frame.slot_150[1]);
  }
  if (data_word)
  {
    if (value->u8_1d0 == '\x01')
    {
      frame.slot_150[0] = 0.0f;
      frame.slot_150[1] = 0.0f;
      frame.slot_150[2] = 0.0f;
      value->u8_1d0 = 0;
    }
    else
    {
      value->u8_1d0 = 1;
    }
  }
  else
  {
    value->u8_1d0 = 0;
  }
  item_ptr = FUN_001220ec(GT_LOAD_P(LocalView_b04_course_02_0011f81c_ptr2, value->ptr_c));
  offset = GT_LOAD_FN(Vcall_0011f81c_3, GT_LOAD_P(Vtable_0011f81c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, 2);
  if ((offset == 0) && ((offset = GT_LOAD_FN(Vcall_0011f81c_3, GT_LOAD_P(Vtable_0011f81c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, 4), ratio_f = frame.slot_150[0], offset == 0)))
  {
    if (value->s32_8 == 1)
    {
      value_f = GenMulF(frame.slot_150[2], -1.0471976f);
      frame.slot_48 = 0x3d75c28f;
      frame.slot_4c = 0xbe19999a;
      frame.slot_80 = 0x3f800000;
      frame.slot_70 = 0;
      frame.slot_60 = 0;
      frame.slot_50 = 0;
      frame.slot_7c = 0;
      frame.slot_6c = 0x3f800000;
      frame.slot_5c = 0;
      frame.slot_78 = 0;
      frame.slot_68 = 0;
      frame.slot_58 = 0x3f800000;
      frame.slot_74 = 0;
      frame.slot_64 = 0;
      frame.slot_54 = 0;
      frame.slot_44 = 0x3f800000;
      FUN_0034a9d4(value2, &frame.slot_80);
      scale_f = GT_LOAD_FN(Vcall_0011f81c_1, GT_LOAD_P(Vtable_0011f81c_obj1, ((LocalView_b04_course_02_0011f81c_obj1 *) (((void *) value) + 0x148))->ptr_0)->ptr_14)(value_f, ((void *) value) + 0x148);
      FUN_c667_0034b2e4(scale_f, value2);
      scale_f = GT_LOAD_FN(Vcall_0011f81c_1, GT_LOAD_P(Vtable_0011f81c_obj2, ((LocalView_b04_course_02_0011f81c_obj2 *) (((void *) value) + 0x1a0))->ptr_0)->ptr_14)(GenMulF(ratio_f, 1.3962634f), (Arg0Object_914de5 *) (value_bytes + 0x1a0));
      FUN_c667_0034b47c(scale_f, value2);
      scale_f = GT_LOAD_FN(Vcall_0011f81c_1, GT_LOAD_P(Vtable_0011f81c_obj3, ((LocalView_b04_course_02_0011f81c_obj3 *) (value_bytes + 0x174))->ptr_0)->ptr_14)(GenMulF(ratio_f, 0.87266463f), (Arg0Object_914de5 *) (value_bytes + 0x174));
      FUN_c667_0034b3b0(scale_f, value2);
      frame.slot_4c = 0x3e19999a;
      frame.slot_48 = 0xbd75c28f;
      frame.slot_44 = 0x3f800000;
      frame.slot_80 = 0x3f800000;
      frame.slot_70 = 0;
      frame.slot_60 = 0;
      frame.slot_50 = 0;
      frame.slot_7c = 0;
      frame.slot_6c = 0x3f800000;
      frame.slot_5c = 0;
      frame.slot_78 = 0;
      frame.slot_68 = 0;
      frame.slot_58 = 0x3f800000;
      frame.slot_74 = 0;
      frame.slot_64 = 0;
      frame.slot_54 = 0;
      FUN_0034a9d4(value2, &frame.slot_80);
    }
    else
    {
      ratio_f = 0.0f;
      if (GenAbsF(frame.slot_150[2]) < 0.5f)
      {
        ratio_f = GenMulF(frame.slot_150[0], 2.0943952f);
      }
      scale_f = GT_LOAD_FN(Vcall_0011f81c_1, GT_LOAD_P(Vtable_0011f81c_obj4, ((LocalView_b04_course_02_0011f81c_obj4 *) (value_bytes + 0x40))->ptr_0)->ptr_14)(GenMulF(frame.slot_150[2], -2.0943952f), (Arg0Object_914de5 *) (value_bytes + 0x40));
      FUN_c667_0034b2e4(scale_f, value2);
      scale_f = GT_LOAD_FN(Vcall_0011f81c_1, GT_LOAD_P(Vtable_0011f81c_obj5, ((LocalView_b04_course_02_0011f81c_obj5 *) (value_bytes + 0x98))->ptr_0)->ptr_14)(ratio_f, (Arg0Object_914de5 *) (value_bytes + 0x98));
      FUN_c667_0034b47c(scale_f, value2);
    }
  }
  return;
}
