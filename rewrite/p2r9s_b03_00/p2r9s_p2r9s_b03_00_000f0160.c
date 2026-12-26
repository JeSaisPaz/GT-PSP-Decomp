/* GT PSP EBOOT 0x000f0160 - leaf helper */
#include "p2r9s_b03_00.h"
void p2r9s_p2r9s_b03_00_000f0160(Arg0Object_910cde *value, Arg1Object_a46e81 *value2, u32 value3)
{
  s16 word;
  u32 state;
  u32 data_word;
  LocalView_p2r9s_b03_00_000f0160_ptr *object_ptr;
  u8 field_value;
  LocalView_p2r9s_b03_00_000f0160_tmp3 *item_ptr;
  LocalView_p2r9s_b03_00_000f0160_tmp4 *node_ptr;
  s32 raw_word;
  u32 status;
  u32 mode;
  u16 bits;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  raw_word = *((s32 *) (((u8 *) gen_arrs32_004863a8) + (value2->s32_4 * 4)));
  node_ptr = ((void *) value) + (raw_word * 0x38);
  if (0.01f <= node_ptr->f32_4c)
  {
    item_ptr = ((void *) value) + (raw_word * 4);
    state = item_ptr->s32_c + 1;
    item_ptr->u32_c = state;
    if (gt_fpu_bits(node_ptr->f32_74) < state)
    {
      item_ptr->u32_c = 0;
    }
    delta_f = value2->f32_2c;
    if (0.001f < delta_f)
    {
      word = value->s16_a;
      state = (u32) word;
      if (((s32) state) < 0)
      {
        state = FUN_000eed38(value);
        node_ptr = (LocalView_p2r9s_b03_00_000f0160_tmp4 *) ((__INTPTR_TYPE__) (state << 6));
      }
      else
      {
        node_ptr = (LocalView_p2r9s_b03_00_000f0160_tmp4 *) ((__INTPTR_TYPE__) (state * 0x40));
        object_ptr = (LocalView_p2r9s_b03_00_000f0160_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f0160_ptr, value->ptr_4)) + (u32) (__UINTPTR_TYPE__) node_ptr)));
        value->s16_a = (s16) (((s32) (object_ptr->u32_0 << 0x13)) >> 0x13);
        object_ptr->u32_0 = (object_ptr->u32_0 & 0xffffe000) | (value->u16_8 & 0x1fff);
        value->u16_8 = word;
      }
      item_ptr = ((void *) value) + 0x198;
      object_ptr = (LocalView_p2r9s_b03_00_000f0160_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f0160_ptr, value->ptr_4)) + (u32) (__UINTPTR_TYPE__) node_ptr)));
      value_f = (float) FUN_003b5130(0.0f, 1.0f, item_ptr);
      node_ptr = (LocalView_p2r9s_b03_00_000f0160_tmp4 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(GenMulF(value_f, 8.0f)));
      field_value = (u8) ((__UINTPTR_TYPE__) node_ptr);
      if (7 < ((s32) (((u32) ((__UINTPTR_TYPE__) node_ptr)))))
      {
        node_ptr = (LocalView_p2r9s_b03_00_000f0160_tmp4 *) ((__INTPTR_TYPE__) 7);
        field_value = 7;
      }
      object_ptr->u8_2 = field_value;
      delta_f = GenMulF(delta_f, *((float *) (((u8 *) gen_arrfloat_00486388) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 4))));
      if ((value2->u16_2 & 1) != 0)
      {
        object_ptr->u8_2 = field_value | 0x20;
      }
      object_ptr->u8_2 = ((u8) ((state & 3) << 6)) | object_ptr->u8_2;
      object_ptr->s8_3 = (s8) raw_word;
      ratio_f = GenMulF(GenAddF(value->f32_34, GenMulF(value2->f32_18, GenSubF(1.0f, value->f32_34))), value->f32_1a0);
      value_f = GenMulF(GenMulF(ratio_f, *((float *) (((u8 *) (((void *) value) + (raw_word * 0x38))) + 0x40))), 255.0f);
      state = (u32) gt_fpu_trunc_w(value_f);
      if (2.1474836e+09f <= value_f)
      {
        state = gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f)) | 0x80000000;
      }
      value_f = GenMulF(GenMulF(ratio_f, *((float *) (((u8 *) (((void *) value) + (raw_word * 0x38))) + 0x44))), 255.0f);
      status = (u32) gt_fpu_trunc_w(value_f);
      if (2.1474836e+09f <= value_f)
      {
        status = gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f)) | 0x80000000;
      }
      value_f = GenMulF(GenMulF(ratio_f, *((float *) (((u8 *) (((void *) value) + (raw_word * 0x38))) + 0x48))), 255.0f);
      mode = (u32) gt_fpu_trunc_w(value_f);
      if (2.1474836e+09f <= value_f)
      {
        mode = gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f)) | 0x80000000;
      }
      data_word = 0xff00;
      if (status < 0x100)
      {
        data_word = status << 8;
      }
      status = 0xff;
      if (state < 0x100)
      {
        status = state;
      }
      state = 0xff0000;
      if (mode < 0x100)
      {
        state = mode << 0x10;
      }
      object_ptr->u32_4 = (state | data_word) | status;
      node_ptr = (LocalView_p2r9s_b03_00_000f0160_tmp4 *) (((u8 *) value) + (raw_word * 0x38));
      value_f = node_ptr->f32_50;
      object_ptr->u32_c = gt_fpu_bits(delta_f);
      object_ptr->u32_8 = gt_fpu_bits(GenMulF(delta_f, value_f));
      value_f = (float) FUN_f465_003b5130(0, item_ptr, 1.0f);
      object_ptr->u32_18 = gt_fpu_bits(GenMulF(GenAddF(GenMulF(GenSubF(value_f, 0.2f), 0.3f), 1.0f), node_ptr->f32_58));
      value_f = (float) FUN_003b5130(0.0f, 1.0f, item_ptr);
      object_ptr->u32_14 = gt_fpu_bits(GenMulF(value_f, 360.0f));
      object_ptr->u32_10 = gt_fpu_bits(GenAddF(delta_f, GenMulF(GenSubF(1.0f, delta_f), node_ptr->f32_70)));
      delta_f = (float) FUN_003b5130(0.0f, 1.0f, item_ptr);
      delta_f = GenAddF(GenMulF(delta_f, GenAddF((float) (u32) gt_fpu_bits(node_ptr->f32_74), 0.2f)), 1.0f);
      if (value->u8_197 != '\0')
      {
        delta_f = GenMulF(delta_f, 2.3f);
      }
      bits = 0xff00;
      if (delta_f < 255.0f)
      {
        bits = (u16) gt_fpu_trunc_w(GenMulF(delta_f, 256.0f));
      }
      object_ptr->u16_1c = bits;
      delta_f = (float) FUN_003b5130(0.0f, 1.0f, item_ptr);
      object_ptr->s8_1f = (s8) gt_fpu_trunc_w(GenMulF(delta_f, 64.0f));
      delta_f = (float) FUN_003b5130(0.0f, 1.0f, item_ptr);
      object_ptr->s8_1e = (s8) gt_fpu_trunc_w(GenMulF(GenAddF(GenMulF(GenSubF(delta_f, 0.5f), 0.2f), 1.0f), 128.0f));
      delta_f = value2->f32_8;
      object_ptr->u32_20 = gt_fpu_bits(delta_f);
      object_ptr->f32_24 = value2->f32_c;
      weight_f = value2->f32_10;
      object_ptr->u32_28 = gt_fpu_bits(weight_f);
      scale_f = value2->f32_1c;
      object_ptr->u32_30 = gt_fpu_bits(scale_f);
      factor_f = value2->f32_20;
      object_ptr->u32_34 = gt_fpu_bits(factor_f);
      value_f = value2->f32_24;
      object_ptr->u32_38 = gt_fpu_bits(value_f);
      ratio_f = value2->f32_28;
      object_ptr->u32_0 = (object_ptr->u32_0 & 0xffff1fff) | ((value3 & 7) << 0xd);
      object_ptr->u32_3c = gt_fpu_bits(ratio_f);
      object_ptr->u32_2c = gt_fpu_bits(GenDivF(GenNegF(GenAddF(GenAddF(GenMulF(scale_f, delta_f), GenMulF(value_f, weight_f)), ratio_f)), factor_f));
    }
  }
  return;
}
