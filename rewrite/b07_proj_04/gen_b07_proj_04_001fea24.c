/* GT PSP EBOOT 0x001fea24 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fea24(Arg0Object_43df66 *object)
{
  FUN_00167df8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b5a00);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b5c58);
  FUN_001b483c(((void *) object) + 0xe8, object);
  GT_STORE_P(object->ptr_104 , gen_arru8_00570fdc);
  thunk_FUN_00257ab8(((void *) object) + 0x108, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(((void *) object) + 0x10c, gen_arrs32_004f2ed8);
  object->u32_114 = 0;
  object->u32_110 = (object->u32_110 & 0xfffffff6) | 6;
  return;
}
