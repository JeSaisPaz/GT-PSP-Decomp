/* GT PSP EBOOT 0x002baee0 - leaf helper */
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

void r5_up97_002baee0(s32 source)
{
  GenObj_up97_002baee0_tmp *node;
  for (node = callee_002bb868(source + 0x144); node != 0; node = callee_002bb6f0(source + 0x144, node))
  {
    if ((-1) < (node->f_4 << 0x10))
    {
      callee_002d0050(node);
    }
  }

  callee_002bad84(source);
  return;
}
