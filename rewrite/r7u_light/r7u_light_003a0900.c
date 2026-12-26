/* GT PSP EBOOT 0x003a0900 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a0900(u32 value, s32 value2, u32 value3, float fvalue4)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_0006be50(value2 + 100, value2, value3, fvalue4);
  r7u_callee2_0006bca4(value2 + 0x50, 0, 0, 0.0f);
  r7u_callee2_0006d04c(value2 + 0x3c, 0, 0, 0.0f);
  r7u_callee2_00080b0c(value2 + 0x28);
  r7u_callee_0006baf8(value2 + 0x14, 0, 0, 0.0f);
  r7u_callee_00081eb0(value2 + 4);
  r7u_callee3_00360654(value2);
  return;
}
