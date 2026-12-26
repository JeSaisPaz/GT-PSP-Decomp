/* GT PSP EBOOT 0x0027ec24 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up52_0027ec24(GenObj_up52_arg0_f809e4 *source, u32 input, u32 target, u32 payload)
{
  (void) input;
  source->f_18 = target;
  source->f_1c = payload;
  return;
}
