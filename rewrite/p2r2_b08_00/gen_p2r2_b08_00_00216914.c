/* GT PSP EBOOT 0x00216914 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00216914(Arg0Object_1da4ce *object)
{
  FUN_002cc23c(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc698);
  object->u32_64 = 0;
  thunk_FUN_003304b0(((void *) object) + 0x68);
  object->u32_90 = 0;
  FUN_002bbf0c(((void *) object) + 0x44, 1);
  FUN_002bbf0c(((void *) object) + 0x30, 1);
  return;
}
