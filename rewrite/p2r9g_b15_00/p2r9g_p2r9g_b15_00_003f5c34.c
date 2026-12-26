/* GT PSP EBOOT 0x003f5c34 - leaf helper */
#include "p2r9g_b15_00.h"
LocalView_p2r9g_b15_00_003f5c34_ptr *p2r9g_p2r9g_b15_00_003f5c34(s32 *object, s32 *object2, s32 *object3, s32 *object4, s32 *object5)
{
  s32 word;
  LocalView_p2r9g_b15_00_003f5c34_tmp2 *object_ptr;
  LocalView_p2r9g_b15_00_003f5c34_ptr *item_ptr;
  void *aux_ptr;
  s32 *cursor;
  LocalView_p2r9g_b15_00_003f5c34_ptr3 *node_ptr;
  void *temp_ptr;
  u8 *object3_bytes = (u8 *) object3;
  u8 *object_bytes = (u8 *) object;
  item_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr *) (((u8 *) object2) + (-8));
  if (object2 == object)
  {
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object4) - object3_bytes) >> 3));
    if (temp_ptr != 0)
    {
      object_ptr = 0;
      do
      {
        word = object4[-1];
        item_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr *) (((u8 *) object5) + (-8));
        object_ptr = ((void *) object_ptr) + 1;
        item_ptr->s32_0 = object4[-2];
        object5[-1] = word;
        object4 = (s32 *) (((u8 *) object4) + (-8));
        object5 = (void *) item_ptr;
      }
      while (temp_ptr != object_ptr);
      return item_ptr;
    }
  }
  else
  {
    node_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr3 *) (((u8 *) object4) + (-8));
    if (object3 != object4)
    {
      do
      {
        while (1)
        {
          object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
          temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b15_00_003f5c34_tmp2, node_ptr->ptr_0)->voidptr_134);
          if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_134))) <= ((s32) (__INTPTR_TYPE__) (temp_ptr)))
            break;
          temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
          object5[-2] = (s32) ((__INTPTR_TYPE__) object_ptr);
          label_1:
          cursor = (s32 *) (((u8 *) object5) + (-8));

          object5[-1] = (s32) ((__INTPTR_TYPE__) temp_ptr);
          if (((void *) item_ptr) == object)
          {
            temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) (((void *) node_ptr) + 8)) - object3_bytes) >> 3));
            if (((s32) (((u32) ((__UINTPTR_TYPE__) temp_ptr)))) < 1)
            {
              return (void *) cursor;
            }
            object_ptr = 0;
            item_ptr = ((void *) node_ptr) + 8;
            do
            {
              word = ((u32 *) item_ptr)[-1];
              node_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr3 *) (((u8 *) cursor) + (-8));
              object_ptr = ((void *) object_ptr) + 1;
              GT_STORE_P(node_ptr->ptr_0 , (LocalView_p2r9g_b15_00_003f5c34_tmp2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) item_ptr)[-2]));
              cursor[-1] = word;
              item_ptr = ((void *) item_ptr) + (-8);
              cursor = (void *) node_ptr;
            }
            while (temp_ptr != object_ptr);
            return (void *) node_ptr;
          }
          item_ptr = ((void *) item_ptr) + (-8);
          object5 = cursor;
        }

        word = node_ptr->s32_4;
        if (((s32) (__INTPTR_TYPE__) (temp_ptr)) <= ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_134))))
        {
          temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
          if (((s32) (((u32) word))) < ((s32) (((u32) ((__UINTPTR_TYPE__) temp_ptr)))))
          {
            object5[-2] = (s32) ((__INTPTR_TYPE__) object_ptr);
            goto label_1;
          }
        }
        cursor = (s32 *) (((u8 *) object5) + (-8));
        *cursor = (s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b15_00_003f5c34_tmp2, node_ptr->ptr_0));
        object5[-1] = word;
        if (((void *) object3) == node_ptr)
        {
          temp_ptr = (void *) ((__INTPTR_TYPE__) (((((u8 *) item_ptr) + 8) - object_bytes) >> 3));
          if (((s32) (((u32) ((__UINTPTR_TYPE__) temp_ptr)))) < 1)
          {
            return (void *) cursor;
          }
          object_ptr = 0;
          item_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr *) (((u8 *) item_ptr) + 8);
          do
          {
            word = ((u32 *) item_ptr)[-1];
            node_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr3 *) (((u8 *) cursor) + (-8));
            object_ptr = (LocalView_p2r9g_b15_00_003f5c34_tmp2 *) (((u8 *) object_ptr) + 1);
            GT_STORE_P(node_ptr->ptr_0 , (LocalView_p2r9g_b15_00_003f5c34_tmp2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) item_ptr)[-2]));
            cursor[-1] = word;
            item_ptr = (LocalView_p2r9g_b15_00_003f5c34_ptr *) (((u8 *) item_ptr) + (-8));
            cursor = (void *) node_ptr;
          }
          while (object_ptr != temp_ptr);
          return (void *) node_ptr;
        }
        node_ptr = (void *) (((u8 *) node_ptr) + (-8));
        object5 = cursor;
      }
      while (1);
    }
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object2) - object_bytes) >> 3));
    if (temp_ptr != 0)
    {
      object_ptr = 0;
      do
      {
        word = object2[-1];
        item_ptr = (void *) (object5 + (-2));
        object_ptr = ((void *) object_ptr) + 1;
        item_ptr->s32_0 = object2[-2];
        object5[-1] = word;
        object2 = object2 + (-2);
        object5 = (void *) item_ptr;
      }
      while (temp_ptr != object_ptr);
      return item_ptr;
    }
  }
  return (void *) object5;
}
