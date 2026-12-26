/* GT PSP EBOOT 0x0025d4a8 - leaf helper */
#include "r4u_thread.h"

void fn_str_hthreadgroup_0025d4a8(u32 value, u32 value2, s32 value3, u32 value4)
{
  R4uFrame_0025d4a8 frame;
  (void) value;
  if (value3 == 1)
  {
    r4u_callee_0025dc18(frame.f_1c, value4);
    r4u_callee2_0025cd90(&frame.f_20, value2);
    if (frame.f_20 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ac1d8);
    }
    r4u_callee_0025d444(frame.f_20, frame.f_1c);
    r4u_callee_002579ec(&frame.f_20);
    r4u_callee2_002579ec(frame.f_1c);
  }
  return;
}
