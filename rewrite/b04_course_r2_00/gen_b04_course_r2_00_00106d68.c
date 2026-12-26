/* GT PSP EBOOT 0x00106d68 - leaf helper */
#include "b04_course_r2_00.h"
Arg0Object_5f8e73 *gen_b04_course_r2_00_00106d68(Arg0Object_5f8e73 *object, u32 *object2, u32 value3)
{
  s32 state;
  u32 result;
  *object2 = 0;
  if ((gen_data_004e5f68 == 0) || ((state = FUN_002b3ec4(gen_data_004e5f68, value3), state == 0)))
  {
    object = 0;
  }
  else
  {
    object->u32_0 = 1;
    object->u32_4 = state;
    object->u32_8 = 0x20;
    result = FUN_002b3f5c(gen_data_004e5f68, value3);
    *object2 = result;
  }
  return object;
}
