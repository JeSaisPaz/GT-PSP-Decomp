/* GT PSP EBOOT 0x00113ecc - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00113ecc(Arg0Object_1db263 *value, u32 value2, s32 value3)
{
  (void) value2;
  if (value3 < 0)
  {
    FUN_001241e4(value->u32_8, value2);
    return;
  }
  FUN_00123550(value->u32_8, value2, value3);
  return;
}
