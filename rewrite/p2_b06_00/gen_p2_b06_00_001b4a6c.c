/* GT PSP EBOOT 0x001b4a6c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b4a6c(Arg0Object_29c26c *value, Arg1Object_a4c599 *value2, Arg2Object_3d3832 *value3)
{
  LocalView_p2_b06_00_001b4a6c_tmp *object_ptr;
  u32 result;
  Arg2Object_3d3832 *item_ptr;
  LocalView_p2_b06_00_001b4a6c_ptr *node_ptr;
  u32 call_result;
  if ((value2 != 0) || (value3 != 0))
  {
    if (value2 != 0)
    {
      node_ptr = GT_LOAD_P(void, value->voidptr_4);
      object_ptr = (void *) value2;
      while (GT_LOAD_FN(Vcall_001b4a6c_1, GT_LOAD_P(Vtable_001b4a6c_ptr, node_ptr->ptr_0)->ptr_18c)(node_ptr, object_ptr), (((void *) object_ptr) != value3) && ((object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b4a6c_tmp, object_ptr->ptr_54), object_ptr != 0)))
      {
        node_ptr = GT_LOAD_P(void, value->voidptr_4);
      }

    }
    FUN_003304ec(gen_arru8_004f0c2c);
    item_ptr = GT_LOAD_P(void, value2->voidptr_50);
    object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b4a6c_tmp, value3->ptr_54);
    if (item_ptr == 0)
    {
      GT_STORE_P(value->ptr_c , object_ptr);
    }
    else
    {
      GT_STORE_P(item_ptr->ptr_54 , object_ptr);
    }
    if (object_ptr == 0)
    {
      GT_STORE_P(value->ptr_10 , item_ptr);
    }
    else
    {
      GT_STORE_P(object_ptr->ptr_50 , item_ptr);
    }
    object_ptr = (void *) value2;
    do
    {
      FUN_8cdc_001b66cc(object_ptr, 0);
      value->s32_8 = value->s32_8 + (-1);
      if (((void *) value3) == object_ptr)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b4a6c_tmp, object_ptr->ptr_54);
    }
    while (object_ptr != 0);
    FUN_00330584(gen_arru8_004f0c2c);
    do
    {
      value2->u32_50 = 0;
      object_ptr = GT_LOAD_P(void, value2->voidptr_54);
      value2->u32_54 = 0;
      call_result = value->u32_4;
      result = FUN_192f_00277cc0(value2);
      FUN_00279e18(call_result, result);
      FUN_00257970(value2);
      if (((void *) value3) == value2)
      {
        return;
      }
      value2 = (void *) object_ptr;
    }
    while (object_ptr != 0);
  }
  return;
}
