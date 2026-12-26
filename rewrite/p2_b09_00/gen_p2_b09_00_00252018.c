/* GT PSP EBOOT 0x00252018 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00252018(Arg0Object_3b4754 *object, s32 value2, s32 value3, u32 value4, FnPtr_00252018_object5 object5)
{
  u32 result;
  FUN_00257828(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004ce100);
  object->u32_14 = value4;
  object->u32_c = value2;
  object->u32_10 = value3;
  if ((value2 == 0) && (value3 != 0))
  {
    if (object5 == 0)
    {
      result = fn_str_pdi_ablock_2dd3_00331840(0x10, value3);
      object->u32_c = result;
    }
    else
    {
      result = (*object5)(0x10, value3);
      object->u32_c = result;
    }
    FUN_00332018(GT_LOAD_P(void, object->voidptr_c), 0, value3);
    if (object->u32_14 == 0)
    {
      object->u32_14 = gt_u32_from_ptr((const void *)gen_func_00331254);
    }
  }
  return;
}
