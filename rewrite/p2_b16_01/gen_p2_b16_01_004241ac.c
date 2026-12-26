/* GT PSP EBOOT 0x004241ac - leaf helper */
#include "p2_b16_01.h"
void gen_p2_b16_01_004241ac(Arg0Object_6b3770 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d0108);
  FUN_003fc860(((void *) object) + 0xc, object->u32_14);
  FUN_002579ec(((void *) object) + 8);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdf30);
  FUN_002579ec(((void *) object) + 4);
  FUN_00360654(object);
  return;
}
