/* GT PSP EBOOT 0x003a77e4 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a77e4(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_0008aa68(value2);
  r7u_callee_0008fcc0(value2 + 0x198);
  r7u_callee_00090028(value2 + 400);
  r7u_callee_000d1cf0(value2 + 0x188);
  r7u_callee3_00360654(value2);
  return;
}
