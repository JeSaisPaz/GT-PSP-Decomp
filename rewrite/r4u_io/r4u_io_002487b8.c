/* GT PSP EBOOT 0x002487b8 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_002487b8(u8 *object)
{
  R4uFrame_002487b8 frame;
  u32 result;
  result = sceKernelTotalFreeMemSize();
  r4u_callee_0025ba8c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    r4u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r4u_callee_002579ec(frame.f_20);
}
