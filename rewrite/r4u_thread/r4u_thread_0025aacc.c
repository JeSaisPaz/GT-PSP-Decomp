/* GT PSP EBOOT 0x0025aacc - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025aacc(R4uObj_0025aacc_value *value, u8 *object2)
{
  R4uFrame_0025aacc frame;
  u32 result;
  result = (u32) ((-value->f_18) != 0);
  r4u_callee3_00259ee8(frame.f_20, result, -value->f_18, (-result) - value->f_1c);
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}
