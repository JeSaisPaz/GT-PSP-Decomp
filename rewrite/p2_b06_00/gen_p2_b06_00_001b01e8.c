/* GT PSP EBOOT 0x001b01e8 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b01e8(Arg0Object_6f4bea *object)
{
  FUN_001feb98(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7320);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b7578);
  GT_STORE_P(object->ptr_118 , gen_arru8_00570fdc);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x11c, gen_arrs32_004f2ed8);
  FUN_003447ac(((void *) object) + 0x120);
  object->u32_60 = object->u32_60 | 8;
  return;
}
