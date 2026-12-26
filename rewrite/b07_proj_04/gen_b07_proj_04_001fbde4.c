/* GT PSP EBOOT 0x001fbde4 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fbde4(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c33a8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c3588);
  FUN_001b4884(((void *) object) + 0x78);
  FUN_0020c1f8(object);
  thunk_FUN_00331254(object, 0x9c, 4);
}
