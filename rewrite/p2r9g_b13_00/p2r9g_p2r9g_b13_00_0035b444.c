/* GT PSP EBOOT 0x0035b444 - leaf helper */
#include "p2r9g_b13_00.h"
Arg0Object_d2c926 *p2r9g_p2r9g_b13_00_0035b444(Arg0Object_d2c926 *object, u8 *value2)
{
  s32 word;
  LocalView_p2r9g_b13_00_0035b444_ptr *object_ptr;
  s32 value;
  LocalView_p2r9g_b13_00_0035b444_tmp3 *item_ptr;
  LocalView_p2r9g_b13_00_0035b444_ptr2 *node_ptr;
  LocalView_p2r9g_b13_00_0035b444_ptr3 *record_ptr;
  LocalView_p2r9g_b13_00_0035b444_ptr4 *owner_ptr;
  LocalView_p2r9g_b13_00_0035b444_ptr5 *target_ptr;
  LocalView_p2r9g_b13_00_0035b444_ptr6 *slot_ptr;
  LocalView_p2r9g_b13_00_0035b444_ptr7 *entry_ptr;
  slot_ptr = (void *) (value2 + 0xc);
  entry_ptr = (void *) (value2 + 4);
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
  record_ptr = (void *) (value2 + 8);
  if (object_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_tmp3, object->ptr_c);
    owner_ptr = (void *) object;
  }
  else
  {
    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_tmp3, object->ptr_c);
    owner_ptr = (void *) target_ptr;
    if (target_ptr == 0)
    {
      owner_ptr = (void *) object;
      node_ptr = (void *) object_ptr;
    }
    else
    {
      while (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr, owner_ptr->ptr_8)) != 0)
      {
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr, owner_ptr->ptr_8);
      }

      node_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_c);
      if (((void *) object) != owner_ptr)
      {
        GT_STORE_P(owner_ptr->ptr_8 , (void *) object_ptr);
        GT_STORE_P(object_ptr->ptr_4 , (void *) owner_ptr);
        object_ptr = (void *) owner_ptr;
        if (((void *) target_ptr) != owner_ptr)
        {
          object_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
          record_ptr = (void *) object_ptr;
          if (node_ptr != 0)
          {
            GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
            record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
          }
          GT_STORE_P(owner_ptr->ptr_c , (void *) ((void *) target_ptr));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_tmp3, object->ptr_c);
          GT_STORE_P(record_ptr->ptr_8 , (void *) node_ptr);
          GT_STORE_P(item_ptr->ptr_4 , (void *) owner_ptr);
        }
        if (((void *) object) == GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, entry_ptr->ptr_0))
        {
          GT_STORE_P(entry_ptr->ptr_0 , (void *) owner_ptr);
          item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
          if (((void *) object) == GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, item_ptr->ptr_8))
          {
            GT_STORE_P(item_ptr->ptr_8 , (void *) owner_ptr);
          }
          else
          {
            GT_STORE_P(item_ptr->ptr_c , (void *) owner_ptr);
          }
        }
        value = owner_ptr->s32_0;
        word = object->s32_0;
        GT_STORE_P(owner_ptr->ptr_4 , (void *) ((void *) item_ptr));
        owner_ptr->s32_0 = word;
        object->s32_0 = value;
        goto label_1;
      }
    }
  }
  object_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
  if (node_ptr != 0)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
  }
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, entry_ptr->ptr_0)) == ((void *) owner_ptr))
  {
    GT_STORE_P(entry_ptr->ptr_0 , (void *) node_ptr);
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, item_ptr->ptr_8)) == ((void *) owner_ptr))
    {
      GT_STORE_P(item_ptr->ptr_8 , (void *) node_ptr);
    }
    else
    {
      GT_STORE_P(item_ptr->ptr_c , (void *) node_ptr);
    }
  }
  if (GT_LOAD_P(void, record_ptr->voidptr_0) == owner_ptr)
  {
    target_ptr = (void *) node_ptr;
    if (owner_ptr->s32_c == 0)
    {
      record_ptr->s32_0 = owner_ptr->s32_4;
    }
    else
    {
      while (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr5, target_ptr->ptr_8)) != 0)
      {
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr5, target_ptr->ptr_8);
      }

      GT_STORE_P(record_ptr->ptr_0 , (void *) ((void *) target_ptr));
    }
  }
  object = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
  if (((void *) object) == owner_ptr)
  {
    record_ptr = (void *) node_ptr;
    if (object->s32_8 == 0)
    {
      slot_ptr->s32_0 = object->s32_4;
    }
    else
    {
      while (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr6, record_ptr->ptr_c)) != 0)
      {
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr6, record_ptr->ptr_c);
      }

      GT_STORE_P(slot_ptr->ptr_0 , (void *) ((void *) record_ptr));
    }
  }
  else
  {
    object = (void *) owner_ptr;
  }
  label_1:
  if (object->s32_0 == 0)
  {
    return object;
  }

  label_2:
  do
  {
    if (GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, entry_ptr->ptr_0) == node_ptr)
    {
      label_3:
      if (node_ptr == 0)
      {
        return object;
      }

      node_ptr->s32_0 = 1;
      return object;
    }
    if ((node_ptr != 0) && (node_ptr->s32_0 != 1))
    {
      node_ptr->s32_0 = 1;
      return object;
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr3, object_ptr->ptr_8);
    if (((void *) record_ptr) == node_ptr)
    {
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr6, object_ptr->ptr_c);
      if (slot_ptr->s32_0 == 0)
      {
        slot_ptr->s32_0 = 1;
        object_ptr->s32_0 = 0;
        FUN_0035b1f8(object_ptr, entry_ptr);
        slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr6, object_ptr->ptr_c);
      }
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr4, slot_ptr->ptr_8);
      if ((owner_ptr == 0) || (owner_ptr->s32_0 == 1))
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, slot_ptr->ptr_c);
        if ((node_ptr == 0) || ((item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr4, object_ptr->ptr_4);
          slot_ptr->s32_0 = 0;
          node_ptr = (void *) object_ptr;
          object_ptr = (void *) record_ptr;
          goto label_2;
        }
        label_4:
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          goto label_5;

      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, slot_ptr->ptr_c);
        if (node_ptr != 0)
        {
          item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
          goto label_4;
        }
        label_5:
        owner_ptr->s32_0 = 1;

        slot_ptr->s32_0 = 0;
        FUN_0035b258(slot_ptr, entry_ptr);
        slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr6, object_ptr->ptr_c);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, slot_ptr->ptr_c);
      }
      slot_ptr->s32_0 = object_ptr->s32_0;
      object_ptr->s32_0 = 1;
      if (node_ptr != 0)
      {
        node_ptr->s32_0 = 1;
      }
      FUN_0035b1f8(object_ptr, entry_ptr);
      node_ptr = (void *) record_ptr;
      goto label_3;
    }
    if (record_ptr->s32_0 == 0)
    {
      record_ptr->s32_0 = 1;
      object_ptr->s32_0 = 0;
      FUN_0035b258(object_ptr, entry_ptr);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr3, object_ptr->ptr_8);
    }
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr6, record_ptr->ptr_c);
    if ((slot_ptr != 0) && (slot_ptr->s32_0 != 1))
    {
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, record_ptr->ptr_8);
      if (owner_ptr == 0)
      {
        label_6:
        slot_ptr->s32_0 = 1;

        record_ptr->s32_0 = 0;
        FUN_0035b1f8(record_ptr, entry_ptr);
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr3, object_ptr->ptr_8);
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, record_ptr->ptr_8);
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
        label_7:
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          goto label_6;

      }
      record_ptr->s32_0 = object_ptr->s32_0;
      object_ptr->s32_0 = 1;
      if (owner_ptr != 0)
      {
        owner_ptr->s32_0 = 1;
      }
      FUN_0035b258(object_ptr, entry_ptr);
      goto label_3;
    }
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr2, record_ptr->ptr_8);
    if ((owner_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0), item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))))
      goto label_7;
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b444_ptr4, object_ptr->ptr_4);
    record_ptr->s32_0 = 0;
    node_ptr = (void *) object_ptr;
    object_ptr = (void *) slot_ptr;
  }
  while (1);

}
