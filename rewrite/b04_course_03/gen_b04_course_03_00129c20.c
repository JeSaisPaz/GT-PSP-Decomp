/* GT PSP EBOOT 0x00129c20 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00129c20(Arg0Object_570893 *value, Arg1Object_1a50cf *value2, Arg2Object_433fd3 *object3)
{
  s32 offset;
  s32 delta;
  value2->u8_22 = object3->u8_14;
  value2->s8_2a = object3->u8_e + '|';
  value2->s8_2b = object3->u8_10 + '|';
  value2->u16_1a = object3->u16_4;
  value2->u16_20 = object3->u16_6;
  value2->u8_24 = object3->u8_15;
  value2->u8_27 = object3->u8_16;
  value2->u16_10 = object3->u16_0;
  value2->u16_1a = object3->u16_4;
  value2->u16_20 = object3->u16_6;
  value2->u16_3a = object3->u16_6;
  value2->u8_27 = object3->u8_16;
  value2->u16_10 = object3->u16_0;
  value2->u8_2 = object3->u8_17;
  value2->s8_38 = object3->u8_1a + value->u8_15e;
  value2->s8_39 = object3->u8_1b + value->u8_15e;
  offset = FUN_0012ed40(value);
  if ((offset - 6U) < 5)
  {
    value2->u8_1e2 = object3->u8_18;
    value2->u8_1e4 = object3->u8_19;
  }
  delta = FUN_0012eda0(value);
  if ((delta - 6U) < 5)
  {
    value2->u8_1e3 = object3->u8_18;
    value2->u8_1e5 = object3->u8_19;
  }
  return;
}
