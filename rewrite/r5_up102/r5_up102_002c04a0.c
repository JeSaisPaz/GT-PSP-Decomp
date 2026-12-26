/* GT PSP EBOOT 0x002c04a0 - leaf helper */
#include "r5_up102.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

s8 *r5_up102_002c04a0(s8 *object, s8 *object2)
{
  s8 state;
  if (object < object2)
  {
    state = *object;
    while (object = (s8 *) (((u8 *) object) + 1), state != '\0')
    {
      if (object2 <= object)
      {
        return 0;
      }
      state = *object;
    }

  }
  else
  {
    object = 0;
  }
  return object;
}
