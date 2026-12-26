/* GT PSP EBOOT 0x001fa2f8 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fa2f8(Arg0Object_7d8129 *object, u32 value2)
{
  FUN_00257828(object);
  object->u8_11 = 1;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cbd98);
  object->u32_c = value2;
  object->u8_10 = 0;
  return;
}
