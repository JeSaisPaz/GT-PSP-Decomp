/* GT PSP EBOOT 0x001f95ac - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f95ac(Arg0Object_fb8562 *object, Arg1Object_52f866 *object2)
{
  LocalView_b07_proj_03_001f95ac_tmp *object_ptr;
  LocalView_b07_proj_03_001f95ac_tmp2 *item_ptr;
  u32 state;
  LocalView_b07_proj_03_001f95ac_ptr *node_ptr;
  node_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_ptr, object->ptr_0);
  if (((void *) node_ptr) == object)
  {
    label_1:
    FUN_0040ad84(object, node_ptr, object2);

    return;
  }
  item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp2, object2->ptr_0);
  do
  {
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a479c);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp, node_ptr->ptr_8);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp, node_ptr->ptr_8);
    }
    item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp2, item_ptr->ptr_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a479c);
    }
    if (((s32) (__INTPTR_TYPE__) (((void *) item_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))))
    {
      node_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_ptr, node_ptr->ptr_0);
    }
    else
    {
      item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp2, object2->ptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a479c);
        object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp, node_ptr->ptr_8);
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp, node_ptr->ptr_8);
      }
      item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp2, item_ptr->ptr_18);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a479c);
      }
      if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))) < ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
        goto label_1;
      item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp2, object2->ptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a479c);
        object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp, node_ptr->ptr_8);
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp, node_ptr->ptr_8);
      }
      state = item_ptr->u32_14;
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a479c);
      }
      if (object_ptr->u32_14 <= state)
        goto label_1;
      node_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_ptr, node_ptr->ptr_0);
    }
    if (((void *) object) == node_ptr)
      goto label_1;
    item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f95ac_tmp2, object2->ptr_0);
  }
  while (1);
}
