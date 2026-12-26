/* GT PSP EBOOT 0x00114298 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114298(Arg0Object_99ae58 *value, u32 value2_word, u32 value3_word, u32 value4_word)
{
  u8 value2 = (u8) value2_word;
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  s32 state;
  FUN_00124920(value->u32_8, value2, value3, value4);
  state = FUN_00113840(value);
  if (state < 2)
  {
    FUN_cab6_00123350(value->u32_8, 0, gen_arru8_004d9ad0);
    value->u8_18 = value2;
  }
  else
  {
    FUN_cab6_00123350(value->u32_8, 0, gen_arru8_004d9aa8);
    value->u8_18 = value2;
  }
  value->u8_19 = value3;
  value->u8_1a = value4;
  FUN_001138a0(value);
  return;
}
