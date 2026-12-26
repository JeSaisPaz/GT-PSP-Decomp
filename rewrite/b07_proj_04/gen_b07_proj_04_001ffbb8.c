/* GT PSP EBOOT 0x001ffbb8 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001ffbb8(Arg0Object_6b005c *object, Arg1Object_9d3597 *value2)
{
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7e10);
  FUN_0016018c(((void *) object) + 0x20, value2);
  object->u32_30 = value2->u32_10;
  return;
}
