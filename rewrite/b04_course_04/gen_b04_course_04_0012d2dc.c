/* GT PSP EBOOT 0x0012d2dc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012d2dc(u32 value1, u32 value2)
{
  Frame_0012d2dc frame;
  u32 result;
  u32 call_result;
  s32 state;
  result = FUN_001323fc();
  result = FUN_00132578(result, ((u64) (u32) (value2) << 32) | (u32) (value1));
  call_result = FUN_001323fc();
  state = FUN_00132544(call_result, result, 0x22, frame.slot_30);
  result = 0;
  if (state != 0)
  {
    result = FUN_0012d2b0(frame.slot_30[0]);
  }
  return result;
}
