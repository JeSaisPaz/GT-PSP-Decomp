/* GT PSP EBOOT 0x004164fc - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_004164fc(Arg0Object_6b3770 *object, u32 value2, u8 value3)
{
  FUN_0031a334(object, value2, value3);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cce18);
  object->u32_14 = 0;
  FUN_0031a1c0(object);
  return;
}
