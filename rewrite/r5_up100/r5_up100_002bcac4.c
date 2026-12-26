/* GT PSP EBOOT 0x002bcac4 - leaf helper */
#include "r5_up100.h"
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

void r5_up100_002bcac4(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_9d3408_002bce64(gen_arru32_004fbb80);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_871f2c_002bcea4(gen_arru32_004fbb80);
    return;
  }
  return;
}
