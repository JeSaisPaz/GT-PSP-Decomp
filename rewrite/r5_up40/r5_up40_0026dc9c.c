/* GT PSP EBOOT 0x0026dc9c - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up40_0026dc9c(s32 source, s32 input)
{
  if ((source == 1) && (input == 0xffff))
  {
    callee_0028e114(gen_arru32_004fb3a0, gen_str_004aca68, 0x1c, gen_code_0026d9c0, gen_code_0026e4a8, gen_code_0026d9e4);
    return;
  }
  return;
}
