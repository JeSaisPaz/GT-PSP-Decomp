/* GT PSP EBOOT 0x001138d0 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001138d0(Arg0Object_a457db *value)
{
  s32 state;
  FUN_001233f0(value->u32_8);
  state = FUN_00113890(value);
  if (state == 0)
  {
    value->u32_14 = value->u32_10;
  }
  else
  {
    value->u32_14 = 1;
  }
  return;
}
