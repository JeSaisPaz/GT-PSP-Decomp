/* GT PSP EBOOT 0x001b532c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b532c(Arg0Object_43b08d *object)
{
  FUN_001b7804(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c67c8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6978);
  FUN_001b483c(((void *) object) + 0x64, object);
  return;
}
