/* GT PSP EBOOT 0x001fbda0 - leaf helper */
#include "b07_proj_04.h"
u32 gen_b07_proj_04_001fbda0(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c33a8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c3588);
  FUN_001b4884(((void *) object) + 0x78);
  return FUN_0020c1f8(object);
}
