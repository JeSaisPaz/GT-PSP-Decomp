/* GT PSP EBOOT 0x0012cf8c - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012cf8c(u32 value, u32 value2)
{
  s32 state;
  u32 result;
  s64 status;
  (void) value;
  status = FUN_0012d900(value);
  if (status == (-1))
  {
    result = 0;
  }
  else
  {
    result = FUN_001323fc();
    result = FUN_00132578(result, status);
    state = FUN_9fb9_00134cb4(gen_data_004ee980, result, value2);
    result = 1;
    if (state == 0)
    {
      result = 0;
    }
  }
  return result;
}
