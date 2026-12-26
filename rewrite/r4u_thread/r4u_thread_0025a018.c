/* GT PSP EBOOT 0x0025a018 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025a018(void *value)
{
  R4uFrame_0025a018 frame;
  u32 result;
  result = r4u_callee_00257c20(0x20, 4);
  r4u_callee_002597a0(result, ((u64) (u32) (0) << 32) | (u32) (0));
  frame.f_20[0] = result;
  return r4u_callee_00257ab8(value, frame.f_20);
}
