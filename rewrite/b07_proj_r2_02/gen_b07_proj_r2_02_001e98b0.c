/* GT PSP EBOOT 0x001e98b0 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e98b0(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c4758);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c49b0);
  FUN_001fa990(object);
  thunk_FUN_00331254(object, 0x140, 4);
  return 0;
}
