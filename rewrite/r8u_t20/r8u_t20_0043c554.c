/* GT PSP EBOOT 0x0043c554 - leaf helper */
#include "r8u_t20.h"

void r8u_t20_0043c554(void *value, s32 *object2, s32 value3)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  gen_callee_0043c2fc(value, object2);
  offset = *object2;
  if ((offset != 0) && ((offset3 = 0, value3 != 0)))
  {
    while (1)
    {
      offset2 = offset3 * 0x20;
      offset3 = offset3 + 1;
      gen_callee_002f3684(offset + offset2, value);
      if (value3 == offset3)
        break;
      offset = *object2;
    }

  }
  return;
}
