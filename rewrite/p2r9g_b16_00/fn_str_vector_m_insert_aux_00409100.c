/* GT PSP EBOOT 0x00409100 - leaf helper */
#include "p2r9g_b16_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_insert_aux_00409100(Arg0Object_0d25b5 *object, Arg2Object_626013 *value2, Arg2Object_626013 *value3)
{
  Frame_00409100 frame;
  u32 state;
  u32 word;
  u32 status;
  LocalView_p2r9g_b16_00_00409100_ptr *object_ptr;
  u8 *cursor;
  LocalView_p2r9g_b16_00_00409100_tmp5 *item_ptr;
  s32 offset;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  u8 *value2_bytes = (u8 *) value2;
  u8 *value3_bytes = (u8 *) value3;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00409100_tmp5, object->ptr_4);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    cursor = 0;
    if (object_ptr != 0)
    {
      object_ptr->u32_4 = ((u32 *) object_ptr)[-0xf];
      object_ptr->u32_8 = ((u32 *) object_ptr)[-0xe];
      object_ptr->f32_c = GenBitsF32((u32) ((u32 *) object_ptr)[-0xd]);
      object_ptr->f32_10 = GenBitsF32((u32) ((u32 *) object_ptr)[-0xc]);
      object_ptr->f32_14 = GenBitsF32((u32) ((u32 *) object_ptr)[-0xb]);
      object_ptr->f32_18 = GenBitsF32((u32) ((u32 *) object_ptr)[-10]);
      object_ptr->f32_1c = GenBitsF32((u32) ((u32 *) object_ptr)[-9]);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbc90);
      FUN_001f6280(((void *) object_ptr) + 0x20, ((void *) object_ptr) + (-32));
      FUN_001f6280(((void *) object_ptr) + 0x30, ((void *) object_ptr) + (-16));
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00409100_tmp5, object->ptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 0x40));
    frame.slot_78 = value3->u32_4;
    frame.slot_74 = value3->u32_8;
    frame.slot_70 = value3->f32_c;
    frame.slot_6c = value3->f32_10;
    frame.slot_68 = value3->f32_14;
    frame.slot_64 = value3->f32_18;
    frame.slot_60 = value3->f32_1c;
    GT_STORE_P(frame.slot_7c , (void *) gen_tbl_004cbc90);
    FUN_001f6280(frame.slot_5c, ((void *) value3) + 0x20);
    FUN_001f6280(frame.slot_4c, ((void *) value3) + 0x30);
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00409100_tmp5, object->ptr_4);
    delta = ((cursor + (-0x80)) - value2_bytes) >> 6;
    if (0 < delta)
    {
      offset = 0;
      item_ptr = (void *) (cursor + (-0xc0));
      do
      {
        word = item_ptr->u32_8;
        scale_f = GenBitsF32((u32) item_ptr->u32_c);
        value_f = GenBitsF32((u32) item_ptr->u32_10);
        factor_f = GenBitsF32((u32) item_ptr->u32_14);
        ratio_f = GenBitsF32((u32) item_ptr->u32_18);
        weight_f = GenBitsF32((u32) item_ptr->u32_1c);
        *((u32 *) (cursor + (-0x7c))) = item_ptr->u32_4;
        offset = offset + 1;
        *((u32 *) (cursor + (-0x78))) = word;
        *((u32 *) (cursor + (-0x74))) = gt_fpu_bits(scale_f);
        *((u32 *) (cursor + (-0x70))) = gt_fpu_bits(value_f);
        *((u32 *) (cursor + (-0x6c))) = gt_fpu_bits(factor_f);
        *((u32 *) (cursor + (-0x68))) = gt_fpu_bits(ratio_f);
        *((u32 *) (cursor + (-100))) = gt_fpu_bits(weight_f);
        FUN_001f7570(cursor + (-0x60), (LocalView_p2r9g_b16_00_00409100_tmp5 *) (((u8 *) item_ptr) + 0x20));
        FUN_001f7570(cursor + (-0x50), (LocalView_p2r9g_b16_00_00409100_tmp5 *) (((u8 *) item_ptr) + 0x30));
        item_ptr = (LocalView_p2r9g_b16_00_00409100_tmp5 *) (((u8 *) item_ptr) + (-0x40));
        cursor = cursor + (-0x40);
      }
      while (offset != delta);
    }
    value2->f32_c = frame.slot_70;
    value2->u32_4 = frame.slot_78;
    value2->f32_10 = frame.slot_6c;
    value2->f32_14 = frame.slot_68;
    value2->f32_18 = frame.slot_64;
    value2->f32_1c = frame.slot_60;
    value2->u32_8 = frame.slot_74;
    FUN_001f7570((Arg2Object_626013 *) (value2_bytes + 0x20), frame.slot_5c);
    FUN_001f7570((Arg2Object_626013 *) (value2_bytes + 0x30), frame.slot_4c);
    GT_STORE_P(frame.slot_7c , (void *) gen_tbl_004cbc90);
    FUN_001f5b74(frame.slot_4c);
    FUN_001f5b74(frame.slot_5c);
    FUN_001d2684(&frame.slot_7c);
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) object_ptr)) - object->s32_0) >> 6;
  if (state == 0x3ffffff)
  {
    state = FUN_73c9_00356ddc(gen_str_004a45bc);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    cursor = (u8 *) ((__INTPTR_TYPE__) (-0x40));
    if (status < state)
      goto label_1;
  }
  cursor = (u8 *) ((__INTPTR_TYPE__) (status << 6));
  label_1:
  delta = FUN_00257c20(cursor, 4);

  object_ptr = (void *) FUN_003e4588(object->s32_0, value2, delta, frame.slot_7e);
  if (object_ptr != 0)
  {
    word = value3->u32_8;
    scale_f = value3->f32_c;
    value_f = value3->f32_10;
    factor_f = value3->f32_14;
    ratio_f = value3->f32_18;
    weight_f = value3->f32_1c;
    object_ptr->u32_4 = value3->u32_4;
    object_ptr->u32_8 = word;
    object_ptr->f32_c = scale_f;
    object_ptr->f32_10 = value_f;
    object_ptr->f32_14 = factor_f;
    object_ptr->f32_18 = ratio_f;
    object_ptr->f32_1c = weight_f;
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbc90);
    FUN_001f6280((LocalView_p2r9g_b16_00_00409100_ptr *) (((u8 *) object_ptr) + 32), (Arg2Object_626013 *) (value3_bytes + 0x20));
    FUN_001f6280((LocalView_p2r9g_b16_00_00409100_ptr *) (((u8 *) object_ptr) + 48), (Arg2Object_626013 *) (value3_bytes + 0x30));
  }
  item_ptr = (void *) FUN_9ca3_003e4588(value2, GT_LOAD_P(LocalView_p2r9g_b16_00_00409100_tmp5, object->ptr_4), (LocalView_p2r9g_b16_00_00409100_ptr *) (((u8 *) object_ptr) + 64), &frame.slot_7f);
  FUN_6377_fixb64c2a_003e1988(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(LocalView_p2r9g_b16_00_00409100_tmp5, object->ptr_4), &frame.slot_80);
  offset = object->s32_0;
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((((s32) ((__INTPTR_TYPE__) object->s32_8)) - offset) >> 6) << 6, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (delta + cursor));
  GT_STORE_P(object->ptr_4 , (void *) item_ptr);
  object->s32_0 = delta;
  return;
}
