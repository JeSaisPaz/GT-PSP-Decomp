/* GT PSP EBOOT 0x0030683c - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_0030683c(Arg0Object_eb65e4 *object, s32 value2)
{
  LocalView_p2r9g_b12_00_0030683c_tmp *object_ptr;
  LocalView_p2r9g_b12_00_0030683c_ptr *item_ptr;
  u32 result;
  FUN_003304e0(gen_arru8_005433e8);
  if (value2 == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0030683c_tmp, object->ptr_0);
    value2 = gen_data_004dca24;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0030683c_tmp, object->ptr_0);
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0030683c_ptr, object_ptr->ptr_110);
  if (item_ptr == 0)
  {
    result = 0;
  }
  else
    if (value2 == 2)
  {
    result = 1;
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0030683c_1, GT_LOAD_P(Vtable_0030683c_ptr, item_ptr->ptr_0)->ptr_9c)(item_ptr));
    if (object_ptr == 0)
    {
      result = 0;
    }
  }
  else
    if (value2 == 5)
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0030683c_1, GT_LOAD_P(Vtable_0030683c_ptr, item_ptr->ptr_0)->ptr_18)(item_ptr));
    if (object_ptr == ((void *) ((__INTPTR_TYPE__) 5)))
    {
      result = GT_LOAD_FN(Vcall_0030683c_1, GT_LOAD_P(Vtable_0030683c_ptr, item_ptr->ptr_0)->ptr_9c)(item_ptr);
    }
    else
    {
      result = 0;
    }
  }
  else
  {
    result = 0;
  }
  FUN_0033057c(gen_arru8_005433e8);
  return result;
}
