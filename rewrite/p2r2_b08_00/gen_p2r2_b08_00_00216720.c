/* GT PSP EBOOT 0x00216720 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00216720(Arg0Object_d0e656 *object)
{
  FUN_00257828(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc678);
  thunk_FUN_b4f1_00165188(((void *) object) + 0xc, gen_arrs32_004f2ed8);
  object->u16_20 = 0;
  object->u32_10 = 0;
  object->u32_20 = (object->u32_20 & 0xffe6ffff) | 0x60000;
  object->u32_14 = 0;
  object->u32_18 = 0;
  object->u32_1c = 0;
  return;
}
