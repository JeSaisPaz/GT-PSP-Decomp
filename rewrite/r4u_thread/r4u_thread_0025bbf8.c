/* GT PSP EBOOT 0x0025bbf8 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025bbf8(void *value)
{
  R4uFrame_0025bbf8 frame;
  void *handle;
  handle = r4u_callee2_00257c20(0x18, 4);
  r4u_callee_0025b3f8(handle, 0);
  GT_STORE_P(frame.f_20[0] , handle);
  r4u_callee_00257ab8(value, frame.f_20);
  return;
}
