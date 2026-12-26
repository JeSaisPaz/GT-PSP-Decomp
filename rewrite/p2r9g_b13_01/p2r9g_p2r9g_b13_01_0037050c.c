/* GT PSP EBOOT 0x0037050c - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_0037050c(Arg0Object_e1658d *object, Arg1Object_480497 *object2)
{
  Frame_0037050c frame;
  s32 *aux_ptr;
  void *cursor;
  s32 offset;
  void *temp_ptr;
  LocalView_p2r9g_b13_01_0037050c_ptr2 *object_ptr;
  LocalView_p2r9g_b13_01_0037050c_ptr3 *item_ptr;
  LocalView_p2r9g_b13_01_0037050c_ptr4 *node_ptr;
  item_ptr = (void *) object;
  aux_ptr = (void *) frame.slot_518;
  do
  {
    node_ptr = (void *) aux_ptr;
    object_ptr = (void *) item_ptr;
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
    offset = object_ptr->s32_8;
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
    node_ptr->s32_0 = object_ptr->s32_0;
    item_ptr = ((void *) object_ptr) + 0x10;
    GT_STORE_P(node_ptr->ptr_4 , (void *) cursor);
    node_ptr->s32_8 = offset;
    GT_STORE_P(node_ptr->ptr_c , (void *) temp_ptr);
    aux_ptr = (void *) (&node_ptr->voidptr_10);
  }
  while (item_ptr != (((void *) object) + 0x4e0));
  cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
  node_ptr->s32_14 = object_ptr->s32_14;
  GT_STORE_P(node_ptr->ptr_10 , (void *) cursor);
  if (GT_LOAD_P(u8, frame.slot_4a4) == 0)
  {
    if (gen_u8_0056ebd1 != '\x04')
      goto label_1;
    GT_STORE_P(frame.slot_4a4 , (void *) (&frame.slot_520));
    frame.slot_520 = object->s32_4cc;
  }
  cursor = (void *) GT_LOAD_P(void, object2->voidptr_9a8);
  object->s32_74 = 0;
  if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
  {
    cursor = (void *) GT_LOAD_P(void, object2->voidptr_9a0);
    if ((((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < 0x133) && (gen_arru8_0056ebb4[(__UINTPTR_TYPE__) cursor] == '\x04'))
    {
      cursor = ((u8 *) GT_LOAD_P(void, object2->voidptr_99c)) + GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037050c_1, frame.slot_518[(__UINTPTR_TYPE__) cursor])->s32_0;
      goto label_2;
    }
  }
  else
    if (cursor == ((void *) ((__INTPTR_TYPE__) 2)))
  {
    cursor = (void *) FUN_dbe8_0036e7a4(GT_LOAD_P(u8, object2->ptr_9a4), &frame.slot_51c);
    cursor = (void *) FUN_0036fed0(cursor, ((u32) ((__UINTPTR_TYPE__) cursor)) + GT_LOAD_P(void, frame.slot_51c), frame.slot_518, 0);
    label_2:
    offset = 0;

    GT_STORE_P(object->ptr_4cc , (void *) cursor);
    do
    {
      while (temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4), temp_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
      {
        temp_ptr = (void *) GT_LOAD_P(u8, object2->ptr_0);
        offset = offset + 1;
        object2 = ((void *) object2) + 8;
        GT_STORE_P(object->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037050c_1, frame.slot_518[(__UINTPTR_TYPE__) temp_ptr]));
        object = ((void *) object) + 4;
        if (offset == 0x133)
        {
          return;
        }
      }

      if (temp_ptr == ((void *) ((__INTPTR_TYPE__) 3)))
      {
        temp_ptr = (void *) FUN_dbe8_0036e7a4(GT_LOAD_P(u8, object2->ptr_0), &frame.slot_51c);
        temp_ptr = (void *) FUN_e851_0036fed0(temp_ptr, ((u32) ((__UINTPTR_TYPE__) temp_ptr)) + GT_LOAD_P(void, frame.slot_51c), frame.slot_518, cursor);
        GT_STORE_P(object->ptr_0 , (void *) temp_ptr);
      }
      else
        if (temp_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_STORE_P(object->ptr_0 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, object2->ptr_0))))));
      }
      offset = offset + 1;
      object2 = ((void *) object2) + 8;
      object = (Arg0Object_e1658d *) (((u8 *) object) + 4);
    }
    while (offset != 0x133);
    return;
  }
  label_1:
  FUN_00373b04();

}
