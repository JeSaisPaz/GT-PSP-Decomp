/* GT PSP EBOOT 0x002809b0 - leaf helper */
#include "r5_up28.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up28_002809b0(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x18)) == object2)
  {
    return;
  }
  gen_callee_421647_00257ad8(value + 0x18, *object2);
  return;
}
