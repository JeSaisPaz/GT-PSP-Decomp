/* GT PSP EBOOT 0x001e938c - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e938c(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c4c48);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c4ea0);
  FUN_0018fecc(object);
  thunk_FUN_00331254(object, 0x150, 4);
  return 0;
}
