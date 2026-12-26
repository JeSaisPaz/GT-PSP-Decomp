/* GT PSP EBOOT 0x002b9f94 - leaf helper */
#include "r5_up97.h"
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

void r5_up97_002b9f94(s32 source, s32 input)
{
  if (source == 1)
  {
    if (input == 0xffff)
    {
      callee_00319dec(gen_arru32_004fbb58, gen_arru8_00564aac, gen_str_004b0630, 0);
      return;
    }
  }
  else
    if ((source == 0) && (input == 0xffff))
  {
    callee_00319e1c(gen_arru8_004fbb58);
    return;
  }
  return;
}
