/* GT PSP EBOOT 0x002c2590 - leaf helper */
#include "r5_up103.h"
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

void r5_up103_002c2590(u32 source, void *input)
{
  (void) source;
  if (input == 0)
  {
    return;
  }
  callee_002c1014(input);
  callee_003304e0(gen_arru8_004fbccc);
  callee_002c253c(input);
  callee_00327800(gen_arru8_004fbcf4, input);
  callee_bdf83c_0033057c(gen_arru8_004fbccc);
  return;
}
