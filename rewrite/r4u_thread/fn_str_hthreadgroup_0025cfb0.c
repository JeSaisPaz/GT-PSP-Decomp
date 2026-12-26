/* GT PSP EBOOT 0x0025cfb0 - leaf helper */
#include "r4u_thread.h"

u32 fn_str_hthreadgroup_0025cfb0(u32 *object, void *object2)
{
  R4uFrame_0025cfb0 frame;
  u32 *handle;
  r4u_callee_0025cd90(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac1d8);
  }
  handle = r4u_callee_0025cbf4(frame.f_20[0]);
  if (handle != object)
  {
    r4u_callee_00257ad8(object, *handle);
  }
  return r4u_callee_002579ec(frame.f_20);
}
