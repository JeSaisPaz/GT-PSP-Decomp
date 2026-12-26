/* GT PSP EBOOT 0x001e8ae0 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e8ae0(Arg0Object_b96570 *object, Arg1Object_2a7441 *object2)
{
  LocalView_b07_proj_r2_02_001e8ae0_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cba30);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e8ae0_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a3cd0);
  }
  GT_LOAD_FN(Vcall_001e8ae0_1, GT_LOAD_P(Vtable_001e8ae0_ptr, object_ptr->ptr_0)->ptr_108)(((void *) object) + 4, object_ptr);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e8ae0_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a3cd0);
  }
  GT_LOAD_FN(Vcall_001e8ae0_1, GT_LOAD_P(Vtable_001e8ae0_ptr, object_ptr->ptr_0)->ptr_108)(((void *) object) + 8, object_ptr);
  object->u32_c = 1;
  thunk_FUN_1a9a_00257a78(((void *) object) + 0x10, object2);
  object->u32_1c = 0;
  object->u32_18 = 0;
  object->u32_14 = 0;
  object->u8_2c = 0;
  object->u32_20 = 0;
  object->u8_24 = 0;
  object->u32_28 = 0;
  return;
}
