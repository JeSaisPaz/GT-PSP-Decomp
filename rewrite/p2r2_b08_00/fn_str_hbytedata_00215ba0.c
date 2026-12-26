/* GT PSP EBOOT 0x00215ba0 - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_hbytedata_00215ba0(Arg0Object_c721d4 *value, u32 value2, Arg2Object_8fffa5 *object3)
{
  u32 result;
  LocalView_p2r2_b08_00_00215ba0_ptr *object_ptr;
  LocalView_p2r2_b08_00_00215ba0_tmp2 *item_ptr;
  value->u32_28 = value2;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r2_b08_00_00215ba0_tmp2, object3->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a5dac);
  }
  result = GT_LOAD_FN(Vcall_00215ba0_1, GT_LOAD_P(Vtable_00215ba0_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
  value->u32_2c = result;
  item_ptr = GT_LOAD_P(LocalView_p2r2_b08_00_00215ba0_tmp2, object3->ptr_0);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a5dac);
  }
  value->u32_30 = item_ptr->u32_1c;
  return;
}
