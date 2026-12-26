/* GT PSP EBOOT 0x0012b8a4 - leaf helper */
#include "b04_course_03.h"
s32 gen_b04_course_03_0012b8a4(u32 value, u32 value2)
{
  s32 state;
  u32 result;
  u32 status;
  u64 code;
  s32 offset;
  s32 delta;
  delta = 0;
  state = FUN_0012b868(value);
  if (0 < state)
  {
    offset = 0;
    do
    {
      code = FUN_0012b878(value, offset);
      result = FUN_001323fc();
      status = FUN_0013256c(result, code);
      if (status == value2)
      {
        delta = delta + 1;
      }
      else
        if (value2 < status)
      {
        return delta;
      }
      offset = offset + 1;
    }
    while (state != offset);
  }
  return delta;
}
