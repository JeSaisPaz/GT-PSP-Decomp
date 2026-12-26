/* GT PSP EBOOT 0x00415c20 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00415c20(Arg0Object_6b3770 *object, u32 value2)
{
  FUN_0031a2d4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cce18);
  object->u32_14 = 0;
  FUN_0031a1c0(object);
  return;
}
