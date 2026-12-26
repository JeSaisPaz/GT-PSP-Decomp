/* GT PSP EBOOT 0x001b594c - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b594c(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c67c8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6978);
  FUN_001b4884(((void *) object) + 0x64);
  return FUN_001b7ac8(object);
}
