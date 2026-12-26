/* GT PSP EBOOT 0x0041bc90 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_insert_aux_0041bc90(Arg0Object_a7e8c4 *object, Arg2Object_5f8e73 *object2, Arg2Object_5f8e73 *object3)
{
  Frame_0041bc90 frame;
  u32 word;
  u32 state;
  void *aux_ptr;
  void *temp_ptr;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 status;
  s32 offset;
  Arg2Object_5f8e73 *object_ptr;
  Arg2Object_5f8e73 *item_ptr;
  u8 *cursor;
  item_ptr = (void *) GT_LOAD_P(Arg2Object_5f8e73, object->ptr_4);
  if (item_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    cursor = 0;
    if (item_ptr != 0)
    {
      item_ptr->u32_8 = ((u32 *) item_ptr)[-1];
      item_ptr->u32_0 = ((u32 *) item_ptr)[-3];
      item_ptr->u32_4 = ((u32 *) item_ptr)[-2];
      cursor = (void *) GT_LOAD_P(Arg2Object_5f8e73, object->ptr_4);
    }
    object_ptr = (void *) (cursor + (-0xc));
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) ((((u8 *) object_ptr) - ((u8 *) object2)) >> 2) * 0xaaaaaaabu))));
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 0xc));
    cursor = 0;
    word = object3->u32_8;
    value = object3->u32_0;
    field_value = object3->u32_4;
    item_ptr = object_ptr;
    if (aux_ptr != 0)
    {
      while (1)
      {
        data_word = ((u32 *) item_ptr)[-2];
        raw_word = ((u32 *) item_ptr)[-1];
        cursor = cursor + 1;
        object_ptr->u32_0 = ((u32 *) item_ptr)[-3];
        object_ptr->u32_4 = data_word;
        object_ptr->u32_8 = raw_word;
        if (aux_ptr == cursor)
          break;
        object_ptr = ((void *) object_ptr) + (-12);
        item_ptr = ((void *) item_ptr) + (-12);
      }

    }
    object2->u32_4 = field_value;
    object2->u32_0 = value;
    object2->u32_8 = word;
    return;
  }
  state = ((s32) ((u32) ((((u8 *) item_ptr) - ((u8 *) GT_LOAD_P(Arg2Object_5f8e73, object->ptr_0))) >> 2) * 0xaaaaaaabu));
  if (state == 0x15555555)
  {
    state = FUN_73c9_00356ddc(gen_str_004ac26c);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    cursor = (u8 *) ((__INTPTR_TYPE__) (-4));
    if (status < state)
      goto label_1;
  }
  cursor = (u8 *) ((__INTPTR_TYPE__) (status * 0xc));
  label_1:
  aux_ptr = (void *) FUN_9d48_00257c20(cursor, 4);

  item_ptr = (void *) FUN_0041bc50(GT_LOAD_P(Arg2Object_5f8e73, object->ptr_0), object2, aux_ptr, frame.slot_2e);
  if (item_ptr != 0)
  {
    word = object3->u32_0;
    value = object3->u32_4;
    item_ptr->u32_8 = object3->u32_8;
    item_ptr->u32_0 = word;
    item_ptr->u32_4 = value;
  }
  temp_ptr = (void *) FUN_0041bc50(object2, GT_LOAD_P(Arg2Object_5f8e73, object->ptr_4), ((void *) item_ptr) + 0xc, &frame.slot_2f);
  FUN_0041bc40(GT_LOAD_P(Arg2Object_5f8e73, object->ptr_0), GT_LOAD_P(Arg2Object_5f8e73, object->ptr_4), &frame.slot_30);
  offset = (s32) ((__INTPTR_TYPE__) GT_LOAD_P(Arg2Object_5f8e73, object->ptr_0));
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((((s32) ((__INTPTR_TYPE__) object->s32_8)) - offset) >> 2) << 2, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) cursor))));
  GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  return;
}
