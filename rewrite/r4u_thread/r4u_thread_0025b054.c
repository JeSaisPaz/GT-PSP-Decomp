/* GT PSP EBOOT 0x0025b054 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025b054(R4uObj_0025b054_value *value, u8 *object2)
{
  R4uFrame_0025b054 frame;
  r4u_callee2_00259ee8(frame.f_20, object2, ~value->f_18, ~value->f_1c);
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}
