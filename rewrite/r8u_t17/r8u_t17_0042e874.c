/* GT PSP EBOOT 0x0042e874 - leaf helper */
#include "r8u_t17.h"

u32 r8u_t17_0042e874(u32 value, u32 value2, u8 *object3)
{
  GenFrame_0042e874 frame;
  (void) value;
  (void) value2;
  gen_callee_00272aa0(frame.f_20);
  if (((void *) object3) != frame.f_20)
  {
    gen_callee2_00257ad8(object3, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
