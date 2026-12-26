/* GT PSP EBOOT 0x003f5dbc - leaf helper */
#include "p2r9g_b15_00.h"
Arg2Object_8b0a1b *p2r9g_p2r9g_b15_00_003f5dbc(Arg2Object_8b0a1b *object, s32 *object2, Arg2Object_8b0a1b *object3, s32 *object4, Arg2Object_8b0a1b *object5)
{
  LocalView_p2r9g_b15_00_003f5dbc_tmp *object_ptr;
  s32 state;
  s32 status;
  LocalView_p2r9g_b15_00_003f5dbc_tmp *item_ptr;
  u8 *object2_bytes = (u8 *) object2;
  if (((void *) object) == object2)
  {
    object_ptr = (LocalView_p2r9g_b15_00_003f5dbc_tmp *) ((__INTPTR_TYPE__) (object2_bytes - ((u8 *) object)));
  }
  else
  {
    if (((void *) object4) != object3)
    {
      object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
      do
      {
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
        if (object_ptr->s32_134 < item_ptr->s32_134)
        {
          state = object3->s32_4;
          label_1:
          object3 = ((void *) object3) + 8;

          GT_STORE_P(object5->ptr_0 , (void *) ((void *) object_ptr));
          object5->s32_4 = state;
        }
        else
        {
          status = object->s32_4;
          if (item_ptr->s32_134 < object_ptr->s32_134)
          {
            GT_STORE_P(object5->ptr_0 , (void *) ((void *) item_ptr));
          }
          else
          {
            state = object3->s32_4;
            if (state < status)
              goto label_1;
            GT_STORE_P(object5->ptr_0 , (void *) ((void *) item_ptr));
          }
          object = ((void *) object) + 8;
          object5->s32_4 = status;
        }
        object5 = ((void *) object5) + 8;
        if (((void *) object) == object2)
        {
          object_ptr = (LocalView_p2r9g_b15_00_003f5dbc_tmp *) ((__INTPTR_TYPE__) (object2_bytes - ((u8 *) object)));
          goto label_2;
        }
        object_ptr = (LocalView_p2r9g_b15_00_003f5dbc_tmp *) ((__INTPTR_TYPE__) (object2_bytes - ((u8 *) object)));
        if (((void *) object3) == object4)
          goto label_2;
        object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
      }
      while (1);
    }
    object_ptr = (LocalView_p2r9g_b15_00_003f5dbc_tmp *) ((__INTPTR_TYPE__) (object2_bytes - ((u8 *) object)));
  }
  label_2:
  item_ptr = 0;

  if (0 < (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 3))
  {
    do
    {
      status = object->s32_4;
      item_ptr = ((void *) item_ptr) + 1;
      object5->s32_0 = object->s32_0;
      object = ((void *) object) + 8;
      object5->s32_4 = status;
      object5 = ((void *) object5) + 8;
    }
    while (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 3));
  }
  object_ptr = (LocalView_p2r9g_b15_00_003f5dbc_tmp *) ((__INTPTR_TYPE__) ((((u8 *) object4) - ((u8 *) object3)) >> 3));
  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 1)
  {
    return object5;
  }
  item_ptr = 0;
  do
  {
    status = object3->s32_4;
    item_ptr = (LocalView_p2r9g_b15_00_003f5dbc_tmp *) (((u8 *) item_ptr) + 1);
    object5->s32_0 = object3->s32_0;
    object3 = (Arg2Object_8b0a1b *) (((u8 *) object3) + 8);
    object5->s32_4 = status;
    object5 = (Arg2Object_8b0a1b *) (((u8 *) object5) + 8);
  }
  while (object_ptr != item_ptr);
  return object5;
}
