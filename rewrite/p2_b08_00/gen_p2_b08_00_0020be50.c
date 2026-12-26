/* GT PSP EBOOT 0x0020be50 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020be50(Arg0Object_b9c5a9 *object)
{
  FUN_001b7804(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b5110);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b52dc);
  object->u32_60 = (object->u32_60 & 0xf001ffff) | 0x10000;
  FUN_00272aa0(((void *) object) + 0x64);
  FUN_00272aa0(((void *) object) + 0x68);
  FUN_00272aa0(((void *) object) + 0x6c);
  FUN_00272aa0(((void *) object) + 0x70);
  object->u32_74 = 0;
  return;
}
