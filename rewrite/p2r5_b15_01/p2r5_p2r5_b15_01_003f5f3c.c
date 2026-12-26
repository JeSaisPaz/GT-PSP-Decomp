/* GT PSP EBOOT 0x003f5f3c - leaf helper */
#include "p2r5_b15_01.h"
Arg4Object_97a100 *p2r5_p2r5_b15_01_003f5f3c(Arg0Object_a8dd4c *object, s32 *object2, Arg0Object_a8dd4c *object3, s32 *object4, Arg4Object_97a100 *object5)
{
  LocalView_p2r5_b15_01_003f5f3c_tmp4 *object_ptr;
  void *cursor;
  void *aux_ptr;
  LocalView_p2r5_b15_01_003f5f3c_tmp4 *item_ptr;
  do
  {
    cursor = (void *) ((((u8 *) object2) - ((u8 *) object)) >> 3);
    if ((((void *) object3) == object4) || (((void *) object) == object2))
    {
      if (cursor != 0)
      {
        item_ptr = 0;
        do
        {
          object_ptr = GT_LOAD_P(void, object->voidptr_4);
          item_ptr = ((void *) item_ptr) + 1;
          object5->s32_0 = object->s32_0;
          object = ((void *) object) + 8;
          GT_STORE_P(object5->ptr_4 , object_ptr);
          object5 = ((void *) object5) + 8;
        }
        while (item_ptr != cursor);
      }
      item_ptr = (LocalView_p2r5_b15_01_003f5f3c_tmp4 *) ((((u8 *) object4) - ((u8 *) object3)) >> 3);
      cursor = 0;
      if (item_ptr != 0)
      {
        do
        {
          object_ptr = GT_LOAD_P(void, object3->voidptr_4);
          cursor = cursor + 1;
          object5->s32_0 = object3->s32_0;
          object3 = ((void *) object3) + 8;
          GT_STORE_P(object5->ptr_4 , object_ptr);
          object5 = ((void *) object5) + 8;
        }
        while (item_ptr != cursor);
      }
      return object5;
    }
    item_ptr = GT_LOAD_P(void, object3->voidptr_0);
    object_ptr = GT_LOAD_P(void, object->voidptr_0);
    cursor = GT_LOAD_P(void, item_ptr->voidptr_134);
    if (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_134)))
    {
      cursor = GT_LOAD_P(void, object3->voidptr_4);
      label_1:
      object3 = ((void *) object3) + 8;

      GT_STORE_P(object5->ptr_0 , (void *) ((void *) item_ptr));
      GT_STORE_P(object5->ptr_4 , cursor);
    }
    else
    {
      aux_ptr = GT_LOAD_P(void, object->voidptr_4);
      if (((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_134)) < ((s32) (__INTPTR_TYPE__) cursor))
      {
        GT_STORE_P(object5->ptr_0 , (void *) ((void *) object_ptr));
      }
      else
      {
        cursor = GT_LOAD_P(void, object3->voidptr_4);
        if (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) aux_ptr))
          goto label_1;
        GT_STORE_P(object5->ptr_0 , (void *) ((void *) object_ptr));
      }
      object = (Arg0Object_a8dd4c *) (((u8 *) object) + 8);
      GT_STORE_P(object5->ptr_4 , aux_ptr);
    }
    object5 = (Arg4Object_97a100 *) (((u8 *) object5) + 8);
  }
  while (1);
}
