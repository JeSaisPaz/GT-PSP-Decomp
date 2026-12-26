/* GT PSP EBOOT 0x003891c8 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_insert_aux_003891c8(Arg0Object_4eb4b4 *object, Arg2Object_1cc627 *object2, Arg2Object_1cc627 *object3)
{
  Frame_003891c8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u8 value;
  void *aux_ptr;
  u32 state;
  u32 data_word;
  Arg2Object_1cc627 *object_ptr;
  u32 status;
  Arg2Object_1cc627 *item_ptr;
  u8 *cursor;
  void *temp_ptr;
  item_ptr = (void *) GT_LOAD_P(Arg2Object_1cc627, object->ptr_4);
  if (item_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    cursor = 0;
    if (item_ptr != 0)
    {
      item_ptr->u8_0 = ((u8 *) item_ptr)[-2];
      item_ptr->u8_1 = ((u8 *) item_ptr)[-1];
      cursor = (void *) GT_LOAD_P(Arg2Object_1cc627, object->ptr_4);
    }
    object_ptr = (void *) (cursor + (-2));
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 2));
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) object2)) >> 1));
    word = object3->u8_0;
    value = object3->u8_1;
    cursor = 0;
    item_ptr = object_ptr;
    if (((u32) ((__UINTPTR_TYPE__) temp_ptr)) < 1)
    {
      object2->u8_0 = word;
    }
    else
    {
      while (1)
      {
        cursor = cursor + 1;
        object_ptr->u8_0 = ((u8 *) item_ptr)[-2];
        object_ptr->u8_1 = ((u8 *) item_ptr)[-1];
        if (temp_ptr == cursor)
          break;
        object_ptr = ((void *) object_ptr) + (-2);
        item_ptr = ((void *) item_ptr) + (-2);
      }

      object2->u8_0 = word;
    }
    object2->u8_1 = value;
    return;
  }
  state = (((u8 *) item_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))) >> 1;
  if (state == 0x7fffffff)
  {
    FUN_1eba_00356ddc(gen_str_00497a58);
    state = 0x7fffffff;
  }
  status = 1;
  if (state == 0)
  {
    label_1:
    cursor = (u8 *) ((__INTPTR_TYPE__) (status << 1));

  }
  else
  {
    status = state << 1;
    cursor = (u8 *) ((__INTPTR_TYPE__) (-2));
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
  item_ptr = (void *) FUN_00388fa8((u8 *) GT_LOAD_P(void, object->voidptr_0), (u8 *) object2, (u8 *) temp_ptr);

  if (item_ptr != 0)
  {
    item_ptr->u8_0 = object3->u8_0;
    item_ptr->u8_1 = object3->u8_1;
  }
  aux_ptr = (void *) FUN_9ca3_00388fa8(object2, GT_LOAD_P(Arg2Object_1cc627, object->ptr_4), ((void *) item_ptr) + 2, frame.slot_2f);
  FUN_00388f98((void *) ((__INTPTR_TYPE__) object->s32_0), GT_LOAD_P(Arg2Object_1cc627, object->ptr_4), &frame.slot_30);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) cursor))));
  GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
  GT_STORE_P(object->ptr_0 , (void *) temp_ptr);
  return;
}
