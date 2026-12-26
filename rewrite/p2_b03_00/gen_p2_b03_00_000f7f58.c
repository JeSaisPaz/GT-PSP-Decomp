/* GT PSP EBOOT 0x000f7f58 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7f58(Arg0Object_f6f8fc *value, Arg1Object_9d3597 *value2, void *value3)
{
  LocalView_p2_b03_00_000f7f58_tmp *object_ptr;
  LocalView_p2_b03_00_000f7f58_ptr *item_ptr;
  s32 offset;
  LocalView_p2_b03_00_000f7f58_ptr2 *node_ptr;
  LocalView_p2_b03_00_000f7f58_ptr3 *record_ptr;
  LocalView_p2_b03_00_000f7f58_ptr4 *owner_ptr;
  s32 result;
  result = FUN_00317e48(value2->u32_10);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2_b03_00_000f7f58_ptr3, value->ptr_28);
  record_ptr = (void *) (((u8 *) (((void *) value) + 0x10)) + (result * 8));
  record_ptr->u32_0 = item_ptr->u32_0;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f7f58_tmp, item_ptr->ptr_4);
  owner_ptr = (void *) (&record_ptr->ptr_4);
  if (((void *) object_ptr) == GT_LOAD_P(LocalView_p2_b03_00_000f7f58_ptr4, record_ptr->ptr_4))
    goto label_1;
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2_b03_00_000f7f58_tmp, owner_ptr->ptr_0);
  if (node_ptr != 0)
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(owner_ptr->ptr_0 , object_ptr);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_000f7f58_1, GT_LOAD_P(Vtable_000f7f58_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
    offset = node_ptr->s32_8;
    node_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(owner_ptr->ptr_0 , object_ptr);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_000f7f58_1, GT_LOAD_P(Vtable_000f7f58_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
  }
  GT_STORE_P(owner_ptr->ptr_0 , object_ptr);
  label_1:
  GT_STORE_P(value->ptr_28 , record_ptr);

  FUN_000f7c98(value, value2, value3, 0, 0, 0, 0.0f, 0.0f);
  return;
}
