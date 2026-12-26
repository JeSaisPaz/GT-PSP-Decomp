/* GT PSP EBOOT 0x0043c3cc - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_0043c3cc(void *value, s32 *object2, s32 value3)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  gen_callee_0043c364(value, object2);
  offset = *object2;
  if ((offset != 0) && ((offset3 = 0, value3 != 0)))
  {
    offset2 = 0;
    while (1)
    {
      offset3 = offset3 + 1;
      gen_callee_002f3460(offset + offset2, value);
      offset2 = offset2 + 0x98;
      if (value3 == offset3)
        break;
      offset = *object2;
    }

  }
  return;
}
