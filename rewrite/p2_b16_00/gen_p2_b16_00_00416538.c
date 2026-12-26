/* GT PSP EBOOT 0x00416538 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00416538(Arg0Object_a7eba4 *object, u32 value2, u8 value3)
{
  FUN_004164fc(object, value2, 1);
  object->u8_18 = value3;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdde8);
  return;
}
