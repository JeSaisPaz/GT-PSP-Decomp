/* GT PSP EBOOT 0x00240ccc - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00240ccc(void *value)
{
  R4uFrame_00240ccc frame;
  void *handle;
  handle = r4u_callee_00257c20(0x20, 4);
  r4u_callee_00240460(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  r4u_callee_00257ab8(value, frame.f_20);
  return;
}
