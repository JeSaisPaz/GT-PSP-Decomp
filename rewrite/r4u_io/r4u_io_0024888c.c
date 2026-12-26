/* GT PSP EBOOT 0x0024888c - leaf helper */
#include "r4u_io.h"

u32 r4u_io_0024888c(u8 *object)
{
  R4uFrame_0024888c frame;
  u32 result;
  result = r4u_callee_0033012c();
  r4u_callee_00281b1c(frame.f_20, (~result) >> 0x1f);
  if (((void *) object) != frame.f_20)
  {
    r4u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r4u_callee_002579ec(frame.f_20);
}
