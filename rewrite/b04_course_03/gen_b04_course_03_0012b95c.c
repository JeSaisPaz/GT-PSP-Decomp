/* GT PSP EBOOT 0x0012b95c - leaf helper */
#include "b04_course_03.h"
u64 gen_b04_course_03_0012b95c(u32 value, u32 value2, s32 value3)
{
  s32 state;
  u32 status;
  s32 offset;
  u32 result;
  u32 word;
  s32 mode;
  u64 call_result;
  word = 0x1f;
  result = 0;
  if (value2 != 0x1f)
  {
    state = FUN_0012b868(value);
    if (0 < state)
    {
      offset = 0;
      do
      {
        call_result = FUN_0012b878(value, offset);
        result = FUN_001323fc();
        status = FUN_0013256c(result, call_result);
        mode = offset + 1;
        if ((value2 == status) && ((offset = FUN_0012b890(value, offset), offset == value3)))
        {
          return call_result;
        }
      }
      while ((status <= value2) && ((offset = mode, state != mode)));
    }
    result = 0xffffffff;
    word = 0xffffffff;
  }
  return (((u64) word) << 32) | ((u32) result);
}
