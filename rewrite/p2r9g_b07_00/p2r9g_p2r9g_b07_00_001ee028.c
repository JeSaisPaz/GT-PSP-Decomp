/* GT PSP EBOOT 0x001ee028 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001ee028(u32 value, Arg1Object_095c1b *object2, Arg2Object_9496b0 *value3, void *value4, void *value5)
{
  Frame_001ee028 frame;
  u8 word;
  s32 offset;
  LocalView_p2r9g_b07_00_001ee028_fval *object_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval2 *item_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval3 *node_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval3 *record_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval3 *owner_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval2 *target_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval7 *slot_ptr;
  LocalView_p2r9g_b07_00_001ee028_fval2 *entry_ptr;
  u32 state;
  u32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float buffer[32];
  GT_PTR32(float) array[36];
  u8 *buffer_bytes = (u8 *) buffer;
  offset = 6;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  offset = 6;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  GT_STORE_P(array[3], (float *) ((__INTPTR_TYPE__) 0x3f800000));
  object_ptr = (void *) array;
  while (1)
  {
    GT_STORE_P(object_ptr->ptr_8 , (float *) ((__INTPTR_TYPE__) 0x3f800000));
    GT_STORE_P(object_ptr->ptr_4 , (float *) ((__INTPTR_TYPE__) 0x3f800000));
    GT_STORE_P(object_ptr->ptr_0 , (float *) ((__INTPTR_TYPE__) 0x3f800000));
    if ((((void *) object_ptr) + 0x10) == ((GT_PTR32(float) *) (((u8 *) array) + 0x80)))
      break;
    GT_STORE_P(object_ptr->ptr_1c , (float *) ((__INTPTR_TYPE__) 0x3f800000));
    object_ptr = ((void *) object_ptr) + 0x10;
  }

  delta_f = value3->f32_1c;
  time_f = value3->f32_18;
  offset = FUN_00202ec8(value);
  if (offset == 1)
  {
    delta = 0;
    do
    {
      slot_ptr = value5 + ((delta & 1) * 4);
      item_ptr = value4 + ((((s32) delta) / 2) * 4);
      scale_f = slot_ptr->f32_10;
      value_f = item_ptr->f32_10;
      ratio_f = item_ptr->f32_0;
      state = delta + 1;
      buffer[(delta * 2) + 1] = slot_ptr->f32_0;
      buffer[delta * 2] = ratio_f;
      buffer[(delta * 2) + 0x11] = GenMulF(delta_f, scale_f);
      ((float *) (buffer_bytes + 0x40))[delta * 2] = GenMulF(time_f, value_f);
      delta = state;
    }
    while (state != 8);
    GT_LOAD_FN(Vcall_001ee028_1, GT_LOAD_P(Vtable_001ee028_object2, object2->ptr_0)->ptr_10c)(object2, gen_data_00488c14, 8, buffer, (float *) (buffer_bytes + 0x40), 0);
  }
  else
  {
    offset = FUN_00202ec8(value);
    if (offset == 4)
    {
      slot_ptr = (void *) FUN_00202e94(value, 0);
      node_ptr = (void *) FUN_00202e94(value, 1);
      record_ptr = (void *) FUN_00202e94(value, 2);
      owner_ptr = (void *) FUN_00202e94(value, 3);
      delta = 0;
      GT_STORE_P(array[0x20], (void *) buffer);
      GT_STORE_P(array[0x21], (float *) (buffer_bytes + 0x40));
      item_ptr = (LocalView_p2r9g_b07_00_001ee028_fval2 *) array;
      do
      {
        entry_ptr = ((delta & 1) * 4) + value5;
        target_ptr = ((((s32) delta) / 2) * 4) + value4;
        value_f = target_ptr->f32_10;
        factor_f = entry_ptr->f32_10;
        ratio_f = target_ptr->f32_0;
        offset = delta * 2;
        ((float *) (((u8 *) GT_LOAD_P(float, array[0x20])) + ((delta * 2) * 4)))[1] = entry_ptr->f32_0;
        scale_f = GenSubF(1.0f, value_f);
        weight_f = GenSubF(1.0f, factor_f);
        GT_LOAD_P(float, array[0x20])[delta * 2] = ratio_f;
        ((float *) (((u8 *) GT_LOAD_P(float, array[0x21])) + (offset * 4)))[1] = GenMulF(delta_f, factor_f);
        delta = delta + 1;
        GT_LOAD_P(float, array[0x21])[offset] = GenMulF(time_f, value_f);
        frame.slot_160 = GenAddF(GenMulF(GenAddF(GenMulF(scale_f, slot_ptr->f32_0), GenMulF(value_f, node_ptr->f32_0)), weight_f), GenMulF(factor_f, GenAddF(GenMulF(scale_f, owner_ptr->f32_0), GenMulF(value_f, record_ptr->f32_0))));
        frame.slot_15c = GenAddF(GenMulF(GenAddF(GenMulF(scale_f, slot_ptr->f32_4), GenMulF(value_f, node_ptr->f32_4)), weight_f), GenMulF(factor_f, GenAddF(GenMulF(scale_f, owner_ptr->f32_4), GenMulF(value_f, record_ptr->f32_4))));
        frame.slot_154 = GenAddF(GenMulF(GenAddF(GenMulF(scale_f, slot_ptr->f32_c), GenMulF(value_f, node_ptr->f32_c)), weight_f), GenMulF(factor_f, GenAddF(GenMulF(scale_f, owner_ptr->f32_c), GenMulF(value_f, record_ptr->f32_c))));
        frame.slot_158 = GenAddF(GenMulF(GenAddF(GenMulF(scale_f, slot_ptr->f32_8), GenMulF(value_f, node_ptr->f32_8)), weight_f), GenMulF(factor_f, GenAddF(GenMulF(scale_f, owner_ptr->f32_8), GenMulF(value_f, record_ptr->f32_8))));
        FUN_6c6e_001601c4(item_ptr, &frame.slot_160);
        item_ptr = (void *) (&item_ptr->f32_10);
      }
      while (delta != 8);
      GT_LOAD_FN(Vcall_001ee028_1, GT_LOAD_P(Vtable_001ee028_object2, object2->ptr_0)->ptr_10c)(object2, gen_data_00488c14, 8, GT_LOAD_P(float, array[0x20]), GT_LOAD_P(float, array[0x21]), (float *) array);
    }
  }
  return;
}
