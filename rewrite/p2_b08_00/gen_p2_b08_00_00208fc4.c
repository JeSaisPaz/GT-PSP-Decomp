/* GT PSP EBOOT 0x00208fc4 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00208fc4(Arg0Object_9dc208 *object)
{
  FUN_001feb98(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b6830);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b6a88);
  object->u32_110 = object->u32_110 | 1;
  object->u16_118 = 0;
  object->u16_11a = 0;
  object->u16_11c = 0;
  object->u16_11e = 0;
  FUN_e98c_00166824(object, 1);
  return;
}
