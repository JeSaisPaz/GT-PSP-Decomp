/* GT PSP EBOOT 0x0010cb8c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010cb8c(Arg0Object_a31530 *object, s32 value2, s32 value3)
{
  if (((value2 != 0) && (value3 != 0)) && (object->u8_0 == '\0'))
  {
    FUN_00111dec(value2);
    FUN_00112098(value2, value3);
    object->u8_0 = '\x01';
    object->s32_8 = value2;
    object->s8_4 = -1;
    object->s8_5 = -1;
    object->s8_6 = -1;
    object->s8_7 = -1;
  }
  return;
}
