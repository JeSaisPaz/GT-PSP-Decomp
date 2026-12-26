/* GT PSP EBOOT 0x00412984 - leaf helper */
#include "p2r9g_b16_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_insert_aux_00412984(Arg0Object_802658 *object, Arg2Object_dcc0bc *object2, Arg2Object_dcc0bc *object3)
{
  Frame_00412984 frame;
  s32 offset;
  u32 state;
  LocalView_p2r9g_b16_00_00412984_ptr *object_ptr;
  u32 *aux_ptr;
  u32 status;
  LocalView_p2r9g_b16_00_00412984_ptr *item_ptr;
  s32 delta;
  s32 result;
  u32 *temp_ptr;
  s32 distance;
  float value_f;
  u32 word;
  float scale_f;
  float ratio_f;
  u32 value;
  float factor_f;
  u32 data_word;
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((void *) object_ptr) != GT_LOAD_P(void, object->voidptr_8))
  {
    aux_ptr = 0;
    if (object_ptr != 0)
    {
      object_ptr->f32_c = GenBitsF32((u32) ((u32 *) object_ptr)[-1]);
      object_ptr->f32_0 = GenBitsF32((u32) ((u32 *) object_ptr)[-4]);
      object_ptr->f32_4 = GenBitsF32((u32) ((u32 *) object_ptr)[-3]);
      object_ptr->f32_8 = GenBitsF32((u32) ((u32 *) object_ptr)[-2]);
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) ((u32 *) (((u8 *) aux_ptr) + 16)));
    object_ptr = (LocalView_p2r9g_b16_00_00412984_ptr *) (((u8 *) aux_ptr) + (-16));
    ratio_f = object3->f32_c;
    scale_f = object3->f32_0;
    value_f = object3->f32_4;
    factor_f = object3->f32_8;
    offset = (((u8 *) object_ptr) - ((u8 *) object2)) >> 4;
    if (0 < offset)
    {
      item_ptr = (LocalView_p2r9g_b16_00_00412984_ptr *) (((u8 *) aux_ptr) + (-32));
      distance = 0;
      temp_ptr = (void *) object_ptr;
      do
      {
        aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-16));
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-16));
        distance = distance + 1;
        if (aux_ptr != temp_ptr)
        {
          word = item_ptr->u32_4;
          data_word = item_ptr->u32_8;
          value = item_ptr->u32_c;
          object_ptr->f32_0 = gt_fpu_from_bits(item_ptr->u32_0);
          object_ptr->f32_4 = GenBitsF32((u32) word);
          object_ptr->f32_8 = GenBitsF32((u32) data_word);
          object_ptr->f32_c = GenBitsF32((u32) value);
        }
        item_ptr = ((void *) item_ptr) + (-16);
        object_ptr = ((void *) object_ptr) + (-16);
      }
      while (offset != distance);
    }
    if (((void *) object2) == frame.slot_3c)
    {
      return;
    }
    object2->f32_0 = scale_f;
    object2->f32_c = ratio_f;
    object2->f32_4 = value_f;
    object2->f32_8 = factor_f;
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) object_ptr)) - object->s32_0) >> 4;
  if (state == 0xfffffff)
  {
    state = FUN_73c9_00356ddc(gen_str_004a5b68);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    offset = -0x10;
    if (status < state)
      goto label_1;
  }
  offset = status << 4;
  label_1:
  distance = FUN_2dd3_00257c20(offset, 4);

  object_ptr = (void *) FUN_fix32c528_00412084(GT_LOAD_P(void, object->voidptr_0), object2, distance, frame.slot_3e);
  if (object_ptr == 0)
  {
    result = object->s32_4;
  }
  else
  {
    scale_f = object3->f32_c;
    value_f = object3->f32_4;
    ratio_f = object3->f32_8;
    object_ptr->f32_0 = object3->f32_0;
    object_ptr->f32_4 = value_f;
    object_ptr->f32_8 = ratio_f;
    object_ptr->f32_c = scale_f;
    result = object->s32_4;
  }
  result = FUN_cdf0_00412084(object2, result, ((void *) object_ptr) + 0x10, &frame.slot_3f);
  FUN_00412074(object->s32_0, object->s32_4, &frame.slot_40);
  delta = object->s32_0;
  if (delta != 0)
  {
    thunk_FUN_00331254(delta, ((object->s32_8 - delta) >> 4) << 4, 4);
  }
  object->s32_8 = distance + offset;
  object->s32_4 = result;
  object->s32_0 = distance;
  return;
}
