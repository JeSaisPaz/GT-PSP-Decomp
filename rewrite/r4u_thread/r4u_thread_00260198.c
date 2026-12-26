/* GT PSP EBOOT 0x00260198 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_00260198(void *value, void *object2)
{
  R4uFrame_00260198 frame;
  r4u_callee2_0025dc18(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2d0);
  }
  r4u_callee_002600ec(frame.f_20[0], value);
  return r4u_callee_002579ec(frame.f_20);
}
