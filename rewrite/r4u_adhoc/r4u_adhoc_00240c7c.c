/* GT PSP EBOOT 0x00240c7c - leaf helper */
#include "r4u_adhoc.h"

u32 r4u_adhoc_00240c7c(void *value)
{
  R4uFrame_00240c7c frame;
  void *handle;
  handle = r4u_callee_00257c20(0x20, 4);
  r4u_callee_00240460(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return r4u_callee_00257ab8(value, frame.f_20);
}
