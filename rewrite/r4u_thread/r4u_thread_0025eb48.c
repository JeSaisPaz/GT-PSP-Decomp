/* GT PSP EBOOT 0x0025eb48 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025eb48(void *value)
{
  R4uFrame_0025eb48 frame;
  void *handle;
  handle = r4u_callee2_00257c20(0x5c, 4);
  r4u_callee_0025e9fc(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return r4u_callee_00257ab8(value, frame.f_20);
}
