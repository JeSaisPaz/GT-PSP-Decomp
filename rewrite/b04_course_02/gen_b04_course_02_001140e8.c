/* GT PSP EBOOT 0x001140e8 - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_001140e8(u32 value)
{
  s32 state;
  s32 offset;
  offset = 0;
  do
  {
    state = FUN_00113938(value);
    if (state <= offset)
    {
      return 1;
    }
    state = FUN_00114068(value, offset);
    offset = offset + 1;
  }
  while (state != 0);
  return 0;
}
