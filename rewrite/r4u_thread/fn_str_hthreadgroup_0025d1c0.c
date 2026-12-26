/* GT PSP EBOOT 0x0025d1c0 - leaf helper */
#include "r4u_thread.h"

u32 fn_str_hthreadgroup_0025d1c0(u8 *object, void *object2)
{
  R4uFrame_0025d1c0 frame;
  r4u_callee_0025cd90(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac1d8);
  }
  r4u_callee_0025d018(&frame.f_20, frame.f_1c[0]);
  if (((void *) object) != (&frame.f_20))
  {
    r4u_callee_00257ad8(object, frame.f_20);
  }
  r4u_callee2_002579ec(&frame.f_20);
  return r4u_callee_002579ec(frame.f_1c);
}
