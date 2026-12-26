/* GT PSP EBOOT 0x00248848 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_00248848(u8 *object)
{
  R4uFrame_00248848 frame;
  r4u_callee_00281b1c(frame.f_20, 0);
  if (((void *) object) != frame.f_20)
  {
    r4u_callee_00257ad8(object, frame.f_20[0]);
  }
  r4u_callee_002579ec(frame.f_20);
  return;
}
