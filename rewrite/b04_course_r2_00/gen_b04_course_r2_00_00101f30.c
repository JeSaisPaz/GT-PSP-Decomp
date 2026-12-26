/* GT PSP EBOOT 0x00101f30 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00101f30(Arg0Object_07eb58 *value, u32 value2)
{
  if ((value == 0) || (value->s32_48 == 0))
  {
    return;
  }
  FUN_002f30c4(value->s32_48, value2);
  return;
}
