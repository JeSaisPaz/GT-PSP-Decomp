/* GT PSP EBOOT 0x00396c68 - leaf helper */
#include "r7u_std.h"

void r7u_std_00396c68(u32 value, s32 value2)
{
  s32 tmp;
  s32 tmp2;
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  if ((value2 != (-0x124)) && ((value2 + 0x124) != (value2 + 0x364)))
  {
    tmp2 = 0x30;
    tmp = value2 + 0x358;
    while (1)
    {
      tmp2 = tmp2 + (-1);
      r7u_callee_002be6b4(tmp + 8);
      if (tmp2 == 0)
        break;
      tmp = tmp + (-0xc);
    }

  }
  if ((value2 != (-4)) && ((value2 + 4) != (value2 + 0x124)))
  {
    tmp2 = 0x18;
    tmp = value2 + 0x118;
    do
    {
      tmp2 = tmp2 + (-1);
      r7u_callee_002be6b4(tmp + 8);
      tmp = tmp + (-0xc);
    }
    while (tmp2 != 0);
  }
  r7u_callee3_00360654(value2);
  return;
}
