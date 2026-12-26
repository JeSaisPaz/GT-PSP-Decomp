/* GT PSP EBOOT 0x001241e4 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001241e4(Arg0Object_ac0e1c *value, s32 value2)
{
  u8 word;
  s32 state;
  value->s32_1fb8 = value2;
  if ((value2 == 0) || (value2 == 3))
  {
    state = FUN_73c9_001233b4(value);
    if (state != 0)
    {
      FUN_001234c8(value, ((void *) value) + 0x2184);
      FUN_00123be4(value, ((void *) value) + 0x2184, 1, 0);
      return;
    }
    word = value2 == 0;
    value2 = 3;
    if (word)
    {
      FUN_001234c8(value, ((void *) value) + 0x2194);
      return;
    }
  }
  else
  {
    state = FUN_73c9_001233b4(value);
    if ((state == 0) && (value2 == 5))
    {
      FUN_00123148(value, 3);
      value->u32_1fb8 = 3;
      return;
    }
  }
  FUN_00123148(value, value2);
  return;
}
