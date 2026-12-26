/* GT PSP EBOOT 0x003cf650 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003cf650(Arg0Object_32d363 *object, u32 value2, u32 value3_word, u32 value4, u32 value5, u32 value6)
{
  u8 value3 = (u8) value3_word;
  (void) value4;
  object->u8_14 = value3;
  object->u8_15 = 0;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c14a8);
  object->u32_4 = value2;
  object->u32_c = value5;
  object->u32_10 = value6;
  object->u32_14 = (object->u32_14 & 0xfffdffff) | 0x10000;
  object->u32_18 = 0;
  return;
}
