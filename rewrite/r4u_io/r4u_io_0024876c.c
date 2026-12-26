/* GT PSP EBOOT 0x0024876c - leaf helper */
#include "r4u_io.h"

u32 r4u_io_0024876c(u8 *object)
{
  R4uFrame_0024876c frame;
  r4u_callee_0027f160(frame.f_20, (u64) sceKernelGetSystemTimeWide());
  if (((void *) object) != frame.f_20)
  {
    r4u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r4u_callee_002579ec(frame.f_20);
}
