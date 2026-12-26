/* GT PSP EBOOT 0x002c6584 - leaf helper */
#include "r5_up108.h"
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

u32 r5_up108_002c6584(u32 source, void *input)
{
  s32 status;
  u32 outcome;
  (void) source;
  if (input != 0)
  {
    status = callee_002c64bc(input);
    if (status != 0)
    {
      outcome = callee_002c63d4((void *) (((u8 *) input) + 0x22c));
      return outcome;
    }
  }
  return 0x80001000;
}
