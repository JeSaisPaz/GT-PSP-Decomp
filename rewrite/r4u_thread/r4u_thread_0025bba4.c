/* GT PSP EBOOT 0x0025bba4 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025bba4(void *value)
{
  R4uFrame_0025bba4 frame;
  void *handle;
  handle = r4u_callee2_00257c20(0x18, 4);
  r4u_callee_0025b3f8(handle, 0);
  GT_STORE_P(frame.f_20[0] , handle);
  return r4u_callee_00257ab8(value, frame.f_20);
}
