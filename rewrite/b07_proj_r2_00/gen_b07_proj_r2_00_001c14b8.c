/* GT PSP EBOOT 0x001c14b8 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c14b8(Arg0Object_74d291 *value)
{
  Frame_001c14b8 frame;
  u32 *aux_ptr;
  LocalView_b07_proj_r2_00_001c14b8_ptr2 *object_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_b07_proj_r2_00_001c14b8_ptr3 *item_ptr;
  LocalView_b07_proj_r2_00_001c14b8_ptr4 *node_ptr;
  u32 *temp_ptr;
  LocalView_b07_proj_r2_00_001c14b8_tmp4 *record_ptr;
  s32 result;
  s32 call_result;
  float value_f;
  float scale_f;
  if (value->s32_25c < 1)
  {
    if (0 < value->f32_18c)
    {
      FUN_002f6c7c(((void *) value) + 0x188);
    }
  }
  else
  {
    record_ptr = ((void *) value) + 0x188;
    object_ptr = FUN_002f6a04();
    call_result = object_ptr->s32_18;
    result = object_ptr->s32_1c;
    FUN_002f6c7c(record_ptr);
    FUN_002f6d8c(record_ptr, call_result, result, object_ptr->s32_c, 0, 0);
    GT_LOAD_FN(Vcall_001c14b8_1, GT_LOAD_P(Vtable_001c14b8_ptr2, object_ptr->ptr_0)->ptr_24)(frame.slot_b0, object_ptr);
    aux_ptr = frame.slot_140;
    temp_ptr = frame.slot_b0;
    do
    {
      node_ptr = (void *) temp_ptr;
      item_ptr = (void *) aux_ptr;
      word = node_ptr->u32_4;
      data_word = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      temp_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_4 = word;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = field_value;
      aux_ptr = &item_ptr->u32_10;
    }
    while (temp_ptr != ((u32 *) (((u8 *) frame.slot_b0) + 128)));
    word = node_ptr->u32_14;
    item_ptr->u32_10 = *temp_ptr;
    item_ptr->u32_14 = word;
    FUN_0034e578(frame.slot_140);
    FUN_00354874(2);
    FUN_00350fb8(0x6d);
    FUN_00356838(1.0f, 1.0f, 1.0f, 1.0f);
    FUN_002f65c0(record_ptr, 0, 0, 0, 0, 0.0f, 0.0f, 0);
    scale_f = gt_fpu_cvt_s_w(call_result);
    value_f = gt_fpu_cvt_s_w(result);
    FUN_001c1394(0, 0.0f, scale_f, value_f, 0, 0.0f, scale_f, value_f);
    FUN_00354874(0x6d);
    FUN_00350fb8(2);
    GT_LOAD_FN(Vcall_001c14b8_2, GT_LOAD_P(Vtable_001c14b8_ptr2, object_ptr->ptr_0)->ptr_18)(object_ptr);
    record_ptr = FUN_002f6a78(record_ptr, 0);
    record_ptr->f32_8 = GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_18c)), 0.001953125f);
    record_ptr->f32_c = GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_190)), 0.001953125f);
  }
  return;
}
