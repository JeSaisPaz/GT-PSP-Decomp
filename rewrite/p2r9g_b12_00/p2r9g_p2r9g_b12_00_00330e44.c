/* GT PSP EBOOT 0x00330e44 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00330e44(Arg0Object_129496 *object, s32 value2, Arg2Object_e9c55a *object3)
{
  LocalView_p2r9g_b12_00_00330e44_ptr *object_ptr;
  LocalView_p2r9g_b12_00_00330e44_ptr2 *item_ptr;
  LocalView_p2r9g_b12_00_00330e44_tmp *node_ptr;
  LocalView_p2r9g_b12_00_00330e44_tmp2 *record_ptr;
  LocalView_p2r9g_b12_00_00330e44_ptr3 *owner_ptr;
  u8 *gen_arrs32_00565410_bytes = (u8 *) gen_arrs32_00565410;
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr3, object3->ptr_0);
  if (value2 < 0x2b)
  {
    *((s32 *) (gen_arrs32_00565410_bytes + (value2 * 4))) = (*((s32 *) (gen_arrs32_00565410_bytes + (value2 * 4)))) + (-1);
  }
  SysMemUserForUser_0x50f61d8a_00476938(object3->u32_c);
  record_ptr = (void *) GT_LOAD_P(void, object3->voidptr_4);
  object3->u32_c = 0;
  object3->u32_10 = 0;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_tmp, object3->ptr_8);
  if (record_ptr == 0)
  {
    GT_STORE_P(((GT_PTR32(void) *) object)[value2 + 2], (void *) ((void *) node_ptr));
  }
  else
  {
    GT_STORE_P(record_ptr->ptr_8 , (void *) node_ptr);
  }
  if (node_ptr != 0)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) record_ptr);
  }
  node_ptr = (void *) GT_LOAD_P(Arg2Object_e9c55a, owner_ptr->ptr_8);
  GT_STORE_P(owner_ptr->ptr_8 , (void *) object3);
  object3->u32_4 = 0;
  GT_STORE_P(object3->ptr_8 , (void *) node_ptr);
  if (node_ptr != 0)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) object3);
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_tmp2, owner_ptr->ptr_10);
  record_ptr = ((void *) node_ptr) + 1;
  GT_STORE_P(owner_ptr->ptr_10 , (void *) record_ptr);
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr2, owner_ptr->ptr_0);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr, owner_ptr->ptr_4);
    if (node_ptr == 0)
    {
      GT_STORE_P(object->ptr_4 , (void *) object_ptr);
    }
    else
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
    }
    if (object_ptr != 0)
    {
      GT_STORE_P(object_ptr->ptr_0 , (void *) node_ptr);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr, object->ptr_0);
    if ((object_ptr == 0) || ((item_ptr = (void *) object_ptr, ((void *) object_ptr) < ((void *) owner_ptr))))
    {
      item_ptr = 0;
      GT_STORE_P(object->ptr_0 , (void *) owner_ptr);
    }
    else
    {
      while (1)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr3, item_ptr->ptr_4);
        if (object_ptr == 0)
          break;
        if (((void *) object_ptr) < ((void *) owner_ptr))
        {
          GT_STORE_P(item_ptr->ptr_4 , (void *) owner_ptr);
          goto label_1;
        }
        item_ptr = (void *) object_ptr;
      }

      GT_STORE_P(item_ptr->ptr_4 , (void *) owner_ptr);
    }
    label_1:
    GT_STORE_P(owner_ptr->ptr_0 , (void *) item_ptr);

    GT_STORE_P(owner_ptr->ptr_4 , (void *) object_ptr);
    if (object_ptr != 0)
    {
      GT_STORE_P(object_ptr->ptr_0 , (void *) owner_ptr);
    }
  }
  else
    if (record_ptr == ((void *) ((__INTPTR_TYPE__) 0x91)))
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr2, owner_ptr->ptr_0);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00330e44_ptr, owner_ptr->ptr_4);
    if (node_ptr == 0)
    {
      GT_STORE_P(object->ptr_0 , (void *) object_ptr);
    }
    else
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
    }
    if (object_ptr != 0)
    {
      GT_STORE_P(object_ptr->ptr_0 , (void *) node_ptr);
    }
    SysMemUserForUser_0x50f61d8a_00476938(owner_ptr->s32_c);
    return;
  }
  return;
}
