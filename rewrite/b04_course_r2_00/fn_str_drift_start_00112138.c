/* GT PSP EBOOT 0x00112138 - leaf helper */
#include "b04_course_r2_00.h"
void fn_str_drift_start_00112138(Arg0Object_7c2083 *object, s32 value2)
{
  s32 result;
  if (value2 != 0)
  {
    object->s32_0 = value2;
    result = FUN_002f2ea8(value2, gen_str_0049da38);
    object->s32_c = result;
  }
  return;
}
