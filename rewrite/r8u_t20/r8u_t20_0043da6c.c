/* GT PSP EBOOT 0x0043da6c - leaf helper */
#include "r8u_t20.h"

void r8u_t20_0043da6c(u32 value, s32 *object2, s32 value3)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  gen_callee_0043d5a4(gt_ptr_from_u32(value), object2);
  offset = *object2;
  if ((offset != 0) && ((offset3 = 0, value3 != 0)))
  {
    offset2 = 0;
    while (1)
    {
      offset3 = offset3 + 1;
      gen_callee_002f5818(offset + offset2, value);
      offset2 = offset2 + 0x30;
      if (value3 == offset3)
        break;
      offset = *object2;
    }

  }
  return;
}
