/* GT PSP EBOOT 0x001fa458 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fa458(Arg0Object_43b08d *object, u32 value2)
{
  FUN_00209658(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c44e0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c4738);
  FUN_00213b10(((void *) object) + 0x120, value2);
  return;
}
