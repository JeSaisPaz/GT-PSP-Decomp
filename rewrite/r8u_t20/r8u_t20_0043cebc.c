/* GT PSP EBOOT 0x0043cebc - leaf helper */
#include "r8u_t20.h"

void r8u_t20_0043cebc(void *value, s32 *object2, s32 value3)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  gen_callee_0043ce54(value, object2);
  offset = *object2;
  if ((offset != 0) && ((offset3 = 0, value3 != 0)))
  {
    while (1)
    {
      offset2 = offset3 * 4;
      offset3 = offset3 + 1;
      gen_callee_0043cdec(value, offset + offset2);
      if (value3 == offset3)
        break;
      offset = *object2;
    }

  }
  return;
}
