/* GT PSP EBOOT 0x001bac50 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bac50(Arg0Object_cb55a0 *object)
{
  FUN_001de0d0(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6568);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c67a8);
  FUN_00215cc0(((void *) object) + 0x22c);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x264, gen_arrs32_004f2ed8);
  object->u32_2a8 = 0xffffffff;
  object->u8_2ac = 0;
  thunk_FUN_003304b0(((void *) object) + 0x2b0);
  object->u8_268 = 0;
  object->u32_2d8 = 0;
  object->u32_2dc = 0;
  return;
}
