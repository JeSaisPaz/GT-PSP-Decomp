/* GT PSP EBOOT 0x001dc768 - leaf helper */
#include "b07_proj_r2_02.h"
void *gen_b07_proj_r2_02_001dc768(float fvalue, float fvalue2, Arg2Object_db5a00 *value3, Arg3Object_c42b6d *object4, Arg4Object_22c0c9 *value5, u32 value6, u32 value7)
{
  Frame_001dc768 frame;
  u8 word;
  s16 value;
  s16 data_word;
  LocalView_b07_proj_r2_02_001dc768_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  LocalView_b07_proj_r2_02_001dc768_tmp5 *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  s32 count;
  frame.slot_70 = value5->f32_18;
  frame.slot_6c = value5->f32_1c;
  count = 3;
  do
  {
    word = count != 0;
    count = count + (-1);
  }
  while (word);
  frame.slot_80 = GenMulF(frame.slot_70, value3->f32_1e8);
  frame.slot_68 = GenMulF(frame.slot_70, value3->f32_200);
  frame.slot_64 = GenMulF(frame.slot_6c, value3->f32_204);
  frame.slot_7c = GenMulF(frame.slot_6c, value3->f32_1ec);
  frame.slot_78 = GenMulF(frame.slot_70, value3->f32_1f0);
  frame.slot_74 = GenMulF(frame.slot_6c, value3->f32_1f4);
  frame.slot_70 = GenMulF(frame.slot_70, value3->f32_1f8);
  frame.slot_6c = GenMulF(frame.slot_6c, value3->f32_1fc);
  value_f = (float) FUN_001a4bf4(object4);
  if ((value3->s32_210 == 0) || (GT_LOAD_P(void, value3->voidptr_210) == value5))
  {
    rate_f = 0.0f;
    time_f = 1.0f;
    factor_f = 1.0f;
    level_f = 0.0f;
  }
  else
  {
    FUN_001a4c0c(GenMulF(value_f, value_f), object4);
    item_ptr = GT_LOAD_P(void, value3->voidptr_210);
    value = value5->s16_12;
    object_ptr = (void *) item_ptr;
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a379c);
      object_ptr = GT_LOAD_P(void, value3->voidptr_210);
    }
    data_word = value5->s16_14;
    level_f = GenMulF((float) (((s32) value) - ((s32) item_ptr->s16_12)), 0.5f);
    item_ptr = (void *) object_ptr;
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a379c);
      item_ptr = GT_LOAD_P(void, value3->voidptr_210);
    }
    factor_f = gt_fpu_cvt_s_w((s32) value5->s16_12);
    rate_f = GenMulF((float) (((s32) data_word) - ((s32) object_ptr->s16_14)), 0.5f);
    object_ptr = (void *) item_ptr;
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a379c);
      object_ptr = GT_LOAD_P(void, value3->voidptr_210);
    }
    value = value5->s16_14;
    factor_f = GenDivF(factor_f, gt_fpu_cvt_s_w((s32) item_ptr->s16_12));
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a379c);
    }
    time_f = GenDivF(gt_fpu_cvt_s_w((s32) value), gt_fpu_cvt_s_w((s32) object_ptr->s16_14));
  }
  scale_f = (float) FUN_001a4b68(object4);
  ratio_f = (float) FUN_001a4b80(object4);
  weight_f = GenSubF(fvalue, level_f);
  delta_f = GenSubF(fvalue2, rate_f);
  if ((1.1920929e-07f <= GenAbsF(weight_f)) || ((word = 0, 1.1920929e-07f <= GenAbsF(delta_f))))
  {
    aux_ptr = FUN_91c7_001a4b20(object4);
    scale_f = GenMulF(scale_f, factor_f);
    ratio_f = GenMulF(ratio_f, time_f);
    word = 1;
    FUN_001bfda8(weight_f, delta_f, aux_ptr);
  }
  GT_LOAD_FN(Vcall_001dc768_1, GT_LOAD_P(Vtable_001dc768_object4, object4->ptr_0)->ptr_110)(object4, value7);
  object4->u8_118 = 1;
  object4->s8_150 = (s8) ((value3->u32_1b0 & 0xff) >> 7);
  object4->u8_151 = ((u8) (((u32) value3->u32_1b0) >> 8)) & 1;
  object4->s8_152 = (s8) ((value3->u32_1b0 & 0x3ff) >> 9);
  FUN_001601c4(((void *) object4) + 0x160, ((void *) value3) + 0x1c0);
  object4->s32_170 = value3->s32_1e0;
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001dc768_tmp, value3->ptr_1e4);
  GT_STORE_P(object4->ptr_11c , value5);
  GT_STORE_P(object4->ptr_174 , object_ptr);
  if ((value3->u32_1a0 & 0x20) == 0)
  {
    FUN_001a5654(scale_f, ratio_f, gt_fpu_from_bits(value3->u32_11c), object4, &frame.slot_80, value6);
  }
  else
  {
    aux_ptr = FUN_00202fa8(value3);
    temp_ptr = FUN_00202fb0(value3);
    call_ptr = FUN_00202fb8(value3);
    FUN_001a8ca0(scale_f, ratio_f, object4, aux_ptr, temp_ptr, call_ptr, &frame.slot_80);
  }
  FUN_001a4c24(object4);
  GT_LOAD_FN(Vcall_001dc768_2, GT_LOAD_P(Vtable_001dc768_object4, object4->ptr_0)->ptr_114)(object4);
  if (word)
  {
    aux_ptr = FUN_5caa_001a4b20(value_f, object4);
    FUN_001bfda8(GenSubF(level_f, fvalue), GenSubF(rate_f, fvalue2), aux_ptr);
  }
  return FUN_001a4c0c(value_f, object4);
}
