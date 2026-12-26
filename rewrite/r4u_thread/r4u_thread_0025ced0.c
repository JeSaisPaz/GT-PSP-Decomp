/* GT PSP EBOOT 0x0025ced0 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025ced0(void *value)
{
  R4uFrame_0025ced0 frame;
  void *handle;
  handle = r4u_callee2_00257c20(0x20, 4);
  r4u_callee_0025ce10(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return r4u_callee_00257ab8(value, frame.f_20);
}
