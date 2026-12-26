/* GT PSP EBOOT 0x0041647c - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0041647c(Arg0Object_6b3770 *object, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  FUN_0031a334(object, value2, value3);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdd40);
  object->u32_14 = 0;
  FUN_0031a1c0(object);
  return;
}
