/* GT PSP EBOOT 0x001ff944 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001ff944(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004b70a8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b7300);
  FUN_001fe98c(object);
  thunk_FUN_00331254(object, 0x120, 4);
}
