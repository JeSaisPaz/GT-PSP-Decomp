/* GT PSP EBOOT 0x004120cc - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_insert_aux_004120cc(Arg0Object_c05106 *object, Arg2Object_918f63 *object2, Arg2Object_918f63 *object3)
{
  Frame_004120cc frame;
  u32 state;
  void *aux_ptr;
  u32 word;
  float value_f;
  s32 offset;
  float scale_f;
  float ratio_f;
  u32 status;
  LocalView_p2r9g_b16_00_004120cc_ptr *object_ptr;
  u8 *cursor;
  LocalView_p2r9g_b16_00_004120cc_ptr2 *item_ptr;
  void *scan_ptr;
  u32 *walk_ptr;
  float factor_f;
  float weight_f;
  float delta_f;
  u32 value;
  float time_f;
  u32 data_word;
  float rate_f;
  float level_f;
  float offset_f;
  float limit_f;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_4);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    cursor = 0;
    if (object_ptr != 0)
    {
      object_ptr->u32_4 = ((u32 *) object_ptr)[-10];
      object_ptr->u32_0 = ((u32 *) object_ptr)[-0xb];
      object_ptr->f32_14 = GenBitsF32((u32) ((u32 *) object_ptr)[-6]);
      object_ptr->f32_c = GenBitsF32((u32) ((u32 *) object_ptr)[-8]);
      object_ptr->f32_10 = GenBitsF32((u32) ((u32 *) object_ptr)[-7]);
      object_ptr->f32_24 = GenBitsF32((u32) ((u32 *) object_ptr)[-2]);
      object_ptr->f32_1c = GenBitsF32((u32) ((u32 *) object_ptr)[-4]);
      object_ptr->f32_20 = GenBitsF32((u32) ((u32 *) object_ptr)[-3]);
      object_ptr->f32_8 = GenBitsF32((u32) ((u32 *) object_ptr)[-9]);
      object_ptr->f32_18 = GenBitsF32((u32) ((u32 *) object_ptr)[-5]);
      object_ptr->u32_28 = ((u32 *) object_ptr)[-1];
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_4);
    }
    object_ptr = (void *) (cursor + (-0x2c));
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) ((((u8 *) object_ptr) - ((u8 *) object2)) >> 2) * 0xba2e8ba3u))));
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 0x2c));
    limit_f = object3->f32_14;
    offset_f = object3->f32_24;
    weight_f = object3->f32_8;
    factor_f = object3->f32_c;
    time_f = object3->f32_10;
    delta_f = object3->f32_18;
    level_f = object3->f32_1c;
    rate_f = object3->f32_20;
    ratio_f = GenBitsF32((u32) object3->u32_28);
    value_f = GenBitsF32((u32) object3->u32_0);
    scale_f = GenBitsF32((u32) object3->u32_4);
    if (aux_ptr != 0)
    {
      item_ptr = (void *) (cursor + (-0x58));
      scan_ptr = 0;
      walk_ptr = (void *) object_ptr;
      do
      {
        word = item_ptr->u32_4;
        object_ptr->u32_0 = item_ptr->u32_0;
        object_ptr->u32_4 = word;
        if (((void *) (cursor + (-0x24))) != ((u32 *) (((u8 *) walk_ptr) + (-36))))
        {
          word = walk_ptr[-9];
          data_word = walk_ptr[-8];
          value = walk_ptr[-7];
          *((u32 *) (cursor + (-0x18))) = walk_ptr[-6];
          *((u32 *) (cursor + (-0x24))) = word;
          *((u32 *) (cursor + (-0x20))) = data_word;
          *((u32 *) (cursor + (-0x1c))) = value;
        }
        if (((void *) (cursor + (-0x14))) == ((u32 *) (((u8 *) walk_ptr) + (-20))))
        {
          word = item_ptr->u32_28;
        }
        else
        {
          value = walk_ptr[-5];
          word = walk_ptr[-4];
          data_word = walk_ptr[-3];
          *((u32 *) (cursor + (-8))) = walk_ptr[-2];
          *((u32 *) (cursor + (-0x14))) = value;
          *((u32 *) (cursor + (-0x10))) = word;
          *((u32 *) (cursor + (-0xc))) = data_word;
          word = item_ptr->u32_28;
        }
        scan_ptr = scan_ptr + 1;
        item_ptr = ((void *) item_ptr) + (-44);
        object_ptr->u32_28 = word;
        object_ptr = ((void *) object_ptr) + (-44);
        cursor = cursor + (-0x2c);
        walk_ptr = (u32 *) (((u8 *) walk_ptr) + (-44));
      }
      while (scan_ptr != aux_ptr);
    }
    object2->u32_0 = gt_fpu_bits(value_f);
    object2->u32_4 = gt_fpu_bits(scale_f);
    if (((void *) (&object2->f32_8)) != frame.slot_44)
    {
      object2->f32_8 = weight_f;
      object2->f32_14 = limit_f;
      object2->f32_c = factor_f;
      object2->f32_10 = time_f;
    }
    if (((void *) (&object2->f32_18)) != frame.slot_34)
    {
      object2->f32_18 = delta_f;
      object2->f32_24 = offset_f;
      object2->f32_1c = level_f;
      object2->f32_20 = rate_f;
    }
    object2->u32_28 = gt_fpu_bits(ratio_f);
    return;
  }
  state = ((s32) ((u32) ((((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_0))) >> 2) * 0xba2e8ba3u));
  if (state == 0x5d1745d)
  {
    state = FUN_73c9_00356ddc(gen_str_004a5b68);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    cursor = (u8 *) ((__INTPTR_TYPE__) (-4));
    if (status < state)
      goto label_1;
  }
  cursor = (u8 *) ((__INTPTR_TYPE__) (status * 0x2c));
  label_1:
  aux_ptr = (void *) FUN_9d48_00257c20(cursor, 4);

  object_ptr = (void *) FUN_00411fe4(GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_0), object2, aux_ptr, frame.slot_4e);
  if (object_ptr != 0)
  {
    value_f = GenBitsF32((u32) object3->u32_4);
    object_ptr->u32_0 = object3->u32_0;
    object_ptr->u32_4 = gt_fpu_bits(value_f);
    scale_f = object3->f32_c;
    value_f = object3->f32_10;
    ratio_f = object3->f32_8;
    object_ptr->f32_14 = object3->f32_14;
    object_ptr->f32_c = scale_f;
    object_ptr->f32_10 = value_f;
    object_ptr->f32_8 = ratio_f;
    ratio_f = object3->f32_18;
    scale_f = object3->f32_1c;
    value_f = object3->f32_20;
    object_ptr->f32_24 = object3->f32_24;
    object_ptr->f32_1c = scale_f;
    object_ptr->f32_20 = value_f;
    object_ptr->f32_18 = ratio_f;
    object_ptr->u32_28 = object3->u32_28;
  }
  scan_ptr = (void *) FUN_00411fe4(object2, GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_4), ((void *) object_ptr) + 0x2c, &frame.slot_4f);
  FUN_b23f_00411e7c(GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_0), GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_4), &frame.slot_50);
  offset = (s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b16_00_004120cc_ptr, object->ptr_0));
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((((s32) ((__INTPTR_TYPE__) object->s32_8)) - offset) >> 2) << 2, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) cursor))));
  GT_STORE_P(object->ptr_4 , (void *) scan_ptr);
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  return;
}
