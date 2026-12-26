/* GT PSP EBOOT 0x00260340 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00260340(u32 value, u32 value2, s32 value3, void *value4)
{
  R4uFrame_00260340 frame;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    r4u_callee2_0025dc18(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ac2d0);
    }
    r4u_callee_002601f4(frame.f_20[0], value4, value3 + (-1), value4 + 4);
    r4u_callee_002579ec(frame.f_20);
  }
  return;
}
