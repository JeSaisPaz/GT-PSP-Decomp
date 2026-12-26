/* GT PSP EBOOT 0x001b0a84 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b0a84(Arg0Object_47bfdd *object)
{
  FUN_001de0d0(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c7198);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c73d4);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x22c, gen_arrs32_004f2ed8);
  object->u32_234 = 0;
  object->u8_230 = 0;
  return;
}
