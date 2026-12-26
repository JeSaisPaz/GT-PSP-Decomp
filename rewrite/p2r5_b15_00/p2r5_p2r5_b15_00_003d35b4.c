/* GT PSP EBOOT 0x003d35b4 - leaf helper */
#include "p2r5_b15_00.h"
Arg0Object_cd63f9 *p2r5_p2r5_b15_00_003d35b4(Arg0Object_cd63f9 *object, Arg1Object_d85e1c *object2, u32 value3, u32 value4)
{
  u32 result;
  LocalView_p2r5_b15_00_003d35b4_ptr *object_ptr;
  s32 *aux_ptr;
  s32 offset;
  LocalView_p2r5_b15_00_003d35b4_ptr3 *item_ptr;
  LocalView_p2r5_b15_00_003d35b4_ptr4 *node_ptr;
  s32 delta;
  if (object2->s32_0 == 0)
  {
    object->u32_0 = 0;
    object->u32_4 = 0;
    return object;
  }
  result = FUN_a30a_0015e5e0(object2->s32_0, value3, value4);
  node_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003d35b4_ptr4, object2->ptr_4);
  delta = object2->s32_0;
  if (node_ptr != 0)
  {
    node_ptr->s32_4 = node_ptr->s32_4 + 1;
  }
  object->u32_0 = result;
  item_ptr = (void *) (&object->u32_4);
  if (node_ptr != 0)
  {
    aux_ptr = &node_ptr->s32_4;
    *aux_ptr = (*aux_ptr) + 1;
    *aux_ptr = (*aux_ptr) + 1;
  }
  object_ptr = FUN_0035e344(0x18);
  object_ptr->u32_4 = 1;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004befa8);
  object_ptr->u32_8 = 1;
  object_ptr->u32_c = result;
  object_ptr->u32_10 = delta;
  GT_STORE_P(object_ptr->ptr_14 , node_ptr);
  if (node_ptr != 0)
  {
    node_ptr->s32_4 = node_ptr->s32_4 + 1;
  }
  GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) object_ptr));
  if (node_ptr != 0)
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      offset = item_ptr->s32_0;
      goto label_1;
    }
    GT_LOAD_FN(Vcall_003d35b4_1, GT_LOAD_P(Vtable_003d35b4_ptr4, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
    offset = node_ptr->s32_8;
    node_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      offset = item_ptr->s32_0;
      goto label_1;
    }
    GT_LOAD_FN(Vcall_003d35b4_1, GT_LOAD_P(Vtable_003d35b4_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
  }
  offset = item_ptr->s32_0;
  label_1:
  if (offset == 0)
  {
    FUN_0ea4_0015e64c(delta, result);
  }

  if ((node_ptr != 0) && ((delta = node_ptr->s32_4, node_ptr->s32_4 = delta + (-1), delta == 1)))
  {
    GT_LOAD_FN(Vcall_003d35b4_1, GT_LOAD_P(Vtable_003d35b4_ptr4, node_ptr->ptr_0)->ptr_8)(node_ptr, result);
    delta = node_ptr->s32_8;
    node_ptr->s32_8 = delta + (-1);
    if (delta == 1)
    {
      GT_LOAD_FN(Vcall_003d35b4_1, GT_LOAD_P(Vtable_003d35b4_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, result);
    }
  }
  FUN_2d65_0038a380(item_ptr, result, result);
  if ((node_ptr != 0) && ((delta = node_ptr->s32_4, node_ptr->s32_4 = delta + (-1), delta == 1)))
  {
    GT_LOAD_FN(Vcall_003d35b4_1, GT_LOAD_P(Vtable_003d35b4_ptr4, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
    delta = node_ptr->s32_8;
    node_ptr->s32_8 = delta + (-1);
    if (delta == 1)
    {
      GT_LOAD_FN(Vcall_003d35b4_1, GT_LOAD_P(Vtable_003d35b4_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
    }
  }
  return object;
}
