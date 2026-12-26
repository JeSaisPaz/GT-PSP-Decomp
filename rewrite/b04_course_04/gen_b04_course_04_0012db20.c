/* GT PSP EBOOT 0x0012db20 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_0012db20(Arg0Object_39804e *value)
{
  if (value->s32_18 != 0)
  {
    thunk_FUN_00331254(value->s32_18);
    value->u32_18 = 0;
  }
  return;
}
