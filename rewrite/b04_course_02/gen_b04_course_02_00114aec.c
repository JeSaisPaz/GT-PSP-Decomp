/* GT PSP EBOOT 0x00114aec - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00114aec(Arg0Object_9266ff *value)
{
  u32 result;
  if (value->s32_4 == 0)
  {
    return 0;
  }
  result = FUN_e041_00113938(value->s32_4);
  return result;
}
