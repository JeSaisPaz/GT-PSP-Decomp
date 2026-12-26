/* GT PSP EBOOT 0x0032862c - leaf helper */
#include "p2r9g_b12_00.h"
LocalView_p2r9g_b12_00_0032862c_ptr2 *p2r9g_p2r9g_b12_00_0032862c(Arg0Object_a0421a *value, Arg1Object_b2e365 *object2, s32 value3, s32 value4)
{
  void *aux_ptr;
  LocalView_p2r9g_b12_00_0032862c_ptr *object_ptr;
  LocalView_p2r9g_b12_00_0032862c_tmp2 *item_ptr;
  LocalView_p2r9g_b12_00_0032862c_ptr2 *node_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0032862c_ptr, object2->ptr_4);
  node_ptr = (LocalView_p2r9g_b12_00_0032862c_ptr2 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) object_ptr)) & (-value4)) - value3));
  if (((void *) object2) != node_ptr)
  {
    if ((((u8 *) node_ptr) - ((u8 *) object2)) < value->u32_54)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0032862c_tmp2, object2->ptr_0);
      GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
      if (item_ptr == 0)
      {
        GT_STORE_P(value->ptr_c , (void *) node_ptr);
      }
      else
      {
        GT_STORE_P(item_ptr->ptr_4 , (void *) node_ptr);
      }
      if (GT_LOAD_P(void, value->voidptr_8) <= ((void *) object_ptr))
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0032862c_ptr, node_ptr->ptr_4);
        goto label_1;
      }
      GT_STORE_P(object_ptr->ptr_0 , (void *) node_ptr);
    }
    else
    {
      node_ptr = (void *) FUN_0032842c(value, object2, (s32) (((u8 *) node_ptr) - ((u8 *) object2)));
      FUN_00328504(value, object2);
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0032862c_ptr, node_ptr->ptr_4);
  label_1:
  if (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_54))) <= (((s32) ((__INTPTR_TYPE__) ((void *) item_ptr))) - (((u32) ((__UINTPTR_TYPE__) object_ptr)) & (-value4))))
  {
    aux_ptr = (void *) FUN_8f78_0032842c(value, node_ptr, value3);
    FUN_00328504(value, aux_ptr);
  }

  return node_ptr;
}
