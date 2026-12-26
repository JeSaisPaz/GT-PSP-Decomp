/* GT PSP EBOOT 0x00240d1c - leaf helper */
#include "r4u_adhoc.h"

u32 r4u_adhoc_00240d1c(void *value, u32 value2, u32 value3, u8 value4)
{
  R4uFrame_00240d1c frame;
  void *handle;
  handle = r4u_callee_00257c20(0x20, 4);
  r4u_callee_002404fc(handle, value2, value3, value4);
  GT_STORE_P(frame.f_30[0] , handle);
  return r4u_callee_00257ab8(value, frame.f_30);
}
