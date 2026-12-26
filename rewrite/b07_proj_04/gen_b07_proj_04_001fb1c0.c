/* GT PSP EBOOT 0x001fb1c0 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fb1c0(Arg0Object_a96e42 *object)
{
  FUN_0020bdd8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c33a8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c3588);
  FUN_001b483c(((void *) object) + 0x78, object);
  object->u32_94 = 1;
  object->u8_98 = 0;
  return;
}
