/* GT PSP EBOOT 0x00416254 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00416254(Arg0Object_6b3770 *object, u32 value2)
{
  FUN_0031a2d4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdda0);
  object->u32_14 = 0;
  FUN_0031a1c0(object);
  return;
}
