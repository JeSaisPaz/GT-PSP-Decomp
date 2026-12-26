/* GT PSP EBOOT 0x0025c520 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025c520(R4uObj_0025c520_value *value, u8 *object2)
{
  R4uFrame_0025c520 frame;
  s32 result;
  result = value->f_14 + (-1);
  value->f_14 = result;
  r4u_callee_0025ba8c(frame.f_20, result);
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}
