/* GT PSP EBOOT 0x001f8788 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f8788(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c39c0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c3c18);
  FUN_00209d40(object);
  return thunk_FUN_00331254(object, 0x120, 4);
}
