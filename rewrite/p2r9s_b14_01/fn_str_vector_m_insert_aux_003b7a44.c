/* GT PSP EBOOT 0x003b7a44 - leaf helper */
#include "p2r9s_b14_01.h"
void fn_str_vector_m_insert_aux_003b7a44(Arg0Object_d73745 *object, u32 *object2, Arg2Object_80885a *object3)
{
  Frame_003b7a44 frame;
  u16 word;
  u32 value;
  void *aux_ptr;
  u32 state;
  LocalView_p2r9s_b14_01_003b7a44_ptr2 *object_ptr;
  u32 status;
  LocalView_p2r9s_b14_01_003b7a44_ptr2 *item_ptr;
  u8 *cursor;
  void *temp_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b14_01_003b7a44_ptr2, object->ptr_4);
  if (item_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    cursor = 0;
    if (item_ptr != 0)
    {
      item_ptr->u16_2 = ((u16 *) item_ptr)[-1];
      item_ptr->u16_0 = ((u16 *) item_ptr)[-2];
      cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b14_01_003b7a44_ptr2, object->ptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 4));
    object_ptr = (void *) (cursor + (-4));
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) object2)) >> 2));
    value = object3->u16_0 | (((u32) object3->u16_2) << 16);
    cursor = 0;
    item_ptr = object_ptr;
    if (temp_ptr != 0)
    {
      while (1)
      {
        word = ((u16 *) item_ptr)[-1];
        cursor = cursor + 1;
        object_ptr->u16_0 = ((u16 *) item_ptr)[-2];
        object_ptr->u16_2 = word;
        if (temp_ptr == cursor)
          break;
        object_ptr = ((void *) object_ptr) + (-4);
        item_ptr = ((void *) item_ptr) + (-4);
      }

    }
    *object2 = value;
    return;
  }
  state = (((u8 *) item_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))) >> 2;
  if (state == 0x3fffffff)
  {
    FUN_1eba_00356ddc(gen_str_0049cc70);
  }
  status = 1;
  if (state == 0)
  {
    label_1:
    cursor = (u8 *) ((__INTPTR_TYPE__) (status << 2));

  }
  else
  {
    status = state << 1;
    cursor = (u8 *) ((__INTPTR_TYPE__) (-4));
    if (state <= status)
    {
      temp_ptr = 0;
      cursor = 0;
      if (status == 0)
        goto label_2;
      goto label_1;
    }
  }
  temp_ptr = (void *) FUN_00331da0(cursor);
  label_2:
  item_ptr = (void *) FUN_003b7848((void *) GT_LOAD_P(void, object->voidptr_0), (u16 *) object2, (void *) temp_ptr);

  if (item_ptr != 0)
  {
    word = object3->u16_0;
    item_ptr->u16_2 = object3->u16_2;
    item_ptr->u16_0 = word;
  }
  aux_ptr = (void *) FUN_9ca3_003b7848(object2, GT_LOAD_P(LocalView_p2r9s_b14_01_003b7a44_ptr2, object->ptr_4), ((void *) item_ptr) + 4, frame.slot_2f);
  FUN_003b76e8((void *) ((__INTPTR_TYPE__) object->s32_0), GT_LOAD_P(LocalView_p2r9s_b14_01_003b7a44_ptr2, object->ptr_4), &frame.slot_30);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) cursor))));
  GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
  GT_STORE_P(object->ptr_0 , (void *) temp_ptr);
  return;
}
