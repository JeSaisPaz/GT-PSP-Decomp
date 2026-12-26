/* GT PSP EBOOT 0x0025ba8c - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025ba8c(void *value, u32 value2)
{
  R4uFrame_0025ba8c frame;
  void *handle;
  handle = r4u_callee2_00257c20(0x18, 4);
  r4u_callee_0025b3f8(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  r4u_callee_00257ab8(value, frame.f_20);
  return;
}
