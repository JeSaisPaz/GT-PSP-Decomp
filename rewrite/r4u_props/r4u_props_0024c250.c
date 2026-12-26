/* GT PSP EBOOT 0x0024c250 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024c250(u32 value, s32 value2, u32 value3)
{
  u32 word;
  (void) value;
  word = 0x80460008;
  if (value2 != 0)
  {
    r4u_callee_003085c0(value2, 0, value3, 0);
    word = 0;
  }
  return word;
}
