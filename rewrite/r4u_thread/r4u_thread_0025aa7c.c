/* GT PSP EBOOT 0x0025aa7c - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025aa7c(R4uObj_0025aa7c_value *value, u8 *object2)
{
  R4uFrame_0025aa7c frame;
  r4u_callee_00293a6c(frame.f_20, (value->f_18 == 0) && (value->f_1c == 0));
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}
