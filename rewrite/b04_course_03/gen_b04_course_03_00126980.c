/* GT PSP EBOOT 0x00126980 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00126980(Arg0Object_d8c901 *object, u32 value2, s32 value3)
{
  u8 word;
  s32 state;
  state = FUN_0012692c(value2);
  if ((value3 - 2U) < 2)
  {
    if (state == 0)
    {
      return;
    }
    word = object->u8_0;
  }
  else
  {
    word = object->u8_0;
  }
  object->s16_4 = (s16) state;
  object->u8_1 = (u8) value3;
  object->u8_0 = word | 1;
  return;
}
