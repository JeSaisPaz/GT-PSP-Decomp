/* GT PSP EBOOT 0x00259e78 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_00259e78(void *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  R4uFrame_00259e78 frame;
  u32 result;
  result = r4u_callee_00257c20(0x20, 4);
  r4u_callee_002597a0(result, ((u64) (u32) (value4) << 32) | (u32) (value3));
  frame.f_30[0] = result;
  return r4u_callee_00257ab8(value, frame.f_30);
}
