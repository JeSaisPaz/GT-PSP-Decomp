/* GT PSP EBOOT 0x0025de58 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025de58(u32 *object, void *object2)
{
  R4uFrame_0025de58 frame;
  r4u_callee_0025dc18(&frame.f_20, object2);
  if (GT_LOAD_P(R4uObjNest_0025de58_1, frame.f_20) == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2d0);
  }
  r4u_callee_00293a6c(frame.f_1c, GT_LOAD_P(R4uObjNest_0025de58_1, frame.f_20)->f_50 != 0);
  if (object != frame.f_1c)
  {
    r4u_callee_00257ad8(object, frame.f_1c[0]);
  }
  r4u_callee_002579ec(frame.f_1c);
  r4u_callee_002579ec(&frame.f_20);
  return;
}
