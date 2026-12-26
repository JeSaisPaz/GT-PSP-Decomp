/* GT PSP EBOOT 0x00259ee8 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_00259ee8(void *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  R4uFrame_00259ee8 frame;
  u32 result;
  result = r4u_callee_00257c20(0x20, 4);
  r4u_callee_002597a0(result, ((u64) (u32) (value4) << 32) | (u32) (value3));
  frame.f_30[0] = result;
  r4u_callee2_00257ab8(value, frame.f_30);
  return;
}
