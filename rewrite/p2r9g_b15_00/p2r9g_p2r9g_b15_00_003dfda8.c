/* GT PSP EBOOT 0x003dfda8 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003dfda8(Arg0Object_35d0db *value, Arg1Object_018ee2 *object2)
{
  void *aux_ptr;
  s32 word;
  LocalView_p2r9g_b15_00_003dfda8_ptr *object_ptr;
  LocalView_p2r9g_b15_00_003dfda8_ptr2 *item_ptr;
  LocalView_p2r9g_b15_00_003dfda8_ptr3 *node_ptr;
  void *temp_ptr;
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_2, object2->ptr_4) == 0)
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_1, object2->ptr_0)->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8));
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_2, object2->ptr_4)->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8));
  }
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr, object2->ptr_c);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8)->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_2, object2->ptr_4));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr, object2->ptr_c);
  }
  GT_STORE_P(object2->ptr_0 , 0);
  temp_ptr = &value->ptr_4;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr3, object2->ptr_10);
  item_ptr = (void *) object_ptr;
  if ((object_ptr != 0) && (GT_LOAD_P(void, object_ptr->voidptr_0) == temp_ptr))
  {
    aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_18);
    GT_STORE_P(object_ptr->ptr_10 , (void *) node_ptr);
    GT_STORE_P(object_ptr->ptr_18 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_18)) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_c , (void *) object_ptr);
    }
    FUN_00360654(object2);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr2, object_ptr->ptr_c);
    object2 = (void *) object_ptr;
  }
  if (node_ptr == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_1, object2->ptr_0);
    node_ptr = (void *) object2;
  }
  else
    if (GT_LOAD_P(void, node_ptr->voidptr_0) == temp_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_18);
    word = object2->s32_14;
    GT_STORE_P(node_ptr->ptr_c , (void *) item_ptr);
    node_ptr->s32_14 = word;
    GT_STORE_P(node_ptr->ptr_18 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, node_ptr->voidptr_18)) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
    if (item_ptr != 0)
    {
      GT_STORE_P(item_ptr->ptr_10 , (void *) node_ptr);
    }
    if (temp_ptr == GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_1, object2->ptr_0))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_2, object2->ptr_4) == 0)
      {
        GT_STORE_P(value->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8));
      }
      else
      {
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_2, object2->ptr_4)->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8));
      }
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8) == 0)
      {
        GT_STORE_P(object2->ptr_0 , 0);
      }
      else
      {
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_3, object2->ptr_8)->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_2, object2->ptr_4));
        GT_STORE_P(object2->ptr_0 , 0);
      }
    }
    FUN_00360654(object2);
    aux_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
  }
  else
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003dfda8_1, object2->ptr_0);
    node_ptr = (void *) object2;
  }
  if (aux_ptr != temp_ptr)
  {
    GT_STORE_P(node_ptr->ptr_0 , (void *) temp_ptr);
    node_ptr->s32_4 = 0;
    GT_STORE_P(node_ptr->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr3, value->ptr_4));
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr3, value->ptr_4) != 0)
    {
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003dfda8_ptr3, value->ptr_4)->ptr_4 , (void *) node_ptr);
    }
    GT_STORE_P(value->ptr_4 , (void *) node_ptr);
  }
  return;
}
