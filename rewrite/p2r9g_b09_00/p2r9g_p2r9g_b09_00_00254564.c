/* GT PSP EBOOT 0x00254564 - leaf helper */
#include "p2r9g_b09_00.h"
void *p2r9g_p2r9g_b09_00_00254564(Arg0Object_4ad347 *value, void *value2)
{
  LocalView_p2r9g_b09_00_00254564_tmp *object_ptr;
  u32 result;
  LocalView_p2r9g_b09_00_00254564_ptr *item_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254564_tmp, value->ptr_1c);
  if (object_ptr == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254564_tmp, value->ptr_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab7a0);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254564_tmp, object_ptr->ptr_c);
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254564_ptr, value->ptr_14);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
  }
  result = GT_LOAD_FN(Vcall_00254564_1, GT_LOAD_P(Vtable_00254564_ptr, item_ptr->ptr_0)->ptr_120)(item_ptr);
  FUN_8369_00375a88(value2, object_ptr, result);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00254564_ptr, value->ptr_14);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00254564_1, GT_LOAD_P(Vtable_00254564_ptr, item_ptr->ptr_0)->ptr_120)(item_ptr));
  return gt_ptr_from_u32(gt_u32_from_ptr((u8 *) value2) + (((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + 0xf))) & 0xfffffff0));
}
