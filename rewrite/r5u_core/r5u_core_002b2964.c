/* GT PSP EBOOT 0x002b2964 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b2964(u8 *object)
{
  R5uFrame_002b2964 frame;
  r5u_callee_0027f160(frame.f_20, sceKernelGetSystemTimeWide());
  if (((void *) object) != frame.f_20)
  {
    r5u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
