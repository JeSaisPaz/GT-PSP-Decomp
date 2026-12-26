/* GT PSP EBOOT 0x00099338 - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_00099338(Arg0Object_a31735 *value, s32 value2, u32 value3)
{
  LocalView_p2r9g_b02_00_00099338_tmp *object_ptr;
  LocalView_p2r9g_b02_00_00099338_tmp2 *item_ptr;
  LocalView_p2r9g_b02_00_00099338_ptr *node_ptr;
  u32 offset;
  LocalView_p2r9g_b02_00_00099338_ptr2 *record_ptr;
  LocalView_p2r9g_b02_00_00099338_tmp4 *owner_ptr;
  void *cursor;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_1c);
  if (object_ptr == 0)
  {
    label_1:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_24);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_1c , (void *) (((void *) object_ptr) + value2));
      goto label_1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_24);
  }
  if (object_ptr == 0)
  {
    label_2:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_2c);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_24 , (void *) (((void *) object_ptr) + value2));
      goto label_2;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_2c);
  }
  if (object_ptr == 0)
  {
    label_3:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_34);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_2c , (void *) (((void *) object_ptr) + value2));
      goto label_3;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_34);
  }
  if (object_ptr == 0)
  {
    label_4:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_3c);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_34 , (void *) (((void *) object_ptr) + value2));
      goto label_4;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_3c);
  }
  if (object_ptr == 0)
  {
    label_5:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_44);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_3c , (void *) (((void *) object_ptr) + value2));
      goto label_5;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_44);
  }
  if (object_ptr == 0)
  {
    label_6:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_4c);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_44 , (void *) (((void *) object_ptr) + value2));
      goto label_6;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_4c);
  }
  if (object_ptr == 0)
  {
    label_7:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_50);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_4c , (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2));
      goto label_7;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_50);
  }
  if (object_ptr == 0)
  {
    label_8:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_54);

  }
  else
  {
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < value3)
    {
      offset = object_ptr->u32_ec;
    }
    else
    {
      object_ptr = (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2);
      GT_STORE_P(value->ptr_50 , (void *) object_ptr);
      offset = object_ptr->u32_ec;
    }
    if (offset == 0)
      goto label_8;
    if (offset < value3)
    {
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    else
    {
      object_ptr->u32_ec = value2 + offset;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_50);
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    if (owner_ptr->u32_8 < value3)
    {
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    else
    {
      owner_ptr->u32_8 = value2 + owner_ptr->u32_8;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_50);
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    if (owner_ptr->u32_10 < value3)
    {
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    else
    {
      owner_ptr->u32_10 = value2 + owner_ptr->u32_10;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_50);
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    if (owner_ptr->u32_18 < value3)
    {
      owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_ec);
    }
    else
    {
      owner_ptr->u32_18 = value2 + owner_ptr->u32_18;
      owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_50)->voidptr_ec);
    }
    if (value3 <= owner_ptr->u32_20)
    {
      owner_ptr->u32_20 = value2 + owner_ptr->u32_20;
      goto label_8;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_54);
  }
  if (object_ptr == 0)
  {
    label_9:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_60);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_54 , (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2));
      goto label_9;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_60);
  }
  if (object_ptr == 0)
  {
    label_10:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_9c);

  }
  else
  {
    if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      GT_STORE_P(value->ptr_60 , (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2));
      goto label_10;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_9c);
  }
  if (object_ptr != 0)
  {
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < value3)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_ptr2, value->ptr_a0);
      goto label_11;
    }
    GT_STORE_P(value->ptr_9c , (void *) (((u8 *) object_ptr) + value2));
    if (0 < value->s32_98)
    {
      item_ptr = 0;
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_9c);
      while (1)
      {
        cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) item_ptr)) * 4));
        node_ptr = ((u32) ((__UINTPTR_TYPE__) owner_ptr)) + cursor;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, node_ptr->ptr_0);
        item_ptr = (LocalView_p2r9g_b02_00_00099338_tmp2 *) (((u8 *) item_ptr) + 1);
        if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
        {
          GT_STORE_P(node_ptr->ptr_0 , (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2));
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_9c);
        }
        owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) owner_ptr)) + cursor)));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, owner_ptr->ptr_4);
        if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
        {
          GT_STORE_P(owner_ptr->ptr_4 , (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2));
        }
        if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_98))) <= ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
          break;
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, value->ptr_9c);
      }

    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_ptr2, value->ptr_a0);
  label_11:
  if (object_ptr != 0)
  {
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < value3)
    {
      offset = object_ptr->u32_4;
    }
    else
    {
      object_ptr = (LocalView_p2r9g_b02_00_00099338_tmp *) (((u8 *) object_ptr) + value2);
      GT_STORE_P(value->ptr_a0 , (void *) object_ptr);
      offset = object_ptr->u32_4;
    }
    if (value3 <= offset)
    {
      object_ptr->u32_4 = value2 + offset;
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_ptr2, value->ptr_a0);
      owner_ptr = 0;
      if (0 < record_ptr->s32_0)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp2, record_ptr->ptr_4);
        while (1)
        {
          cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) owner_ptr)) * 4));
          node_ptr = ((u32) ((__UINTPTR_TYPE__) item_ptr)) + cursor;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, node_ptr->ptr_0);
          owner_ptr = ((void *) owner_ptr) + 1;
          if (value3 <= ((u32) ((__UINTPTR_TYPE__) object_ptr)))
          {
            GT_STORE_P(node_ptr->ptr_0 , (void *) (value2 + (u8 *) object_ptr));
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_ptr2, value->ptr_a0);
          }
          item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp2, record_ptr->ptr_4)) + (u32) (__UINTPTR_TYPE__) cursor)))));
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp, item_ptr->ptr_4);
          if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < value3)
          {
            item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          }
          else
          {
            GT_STORE_P(item_ptr->ptr_4 , (void *) (value2 + (u8 *) object_ptr));
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_ptr2, value->ptr_a0);
            item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          }
          if (((s32) (__INTPTR_TYPE__) (((void *) item_ptr))) <= ((s32) (__INTPTR_TYPE__) (((void *) owner_ptr))))
            break;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00099338_tmp2, record_ptr->ptr_4);
        }

      }
    }
  }

  return;
}
