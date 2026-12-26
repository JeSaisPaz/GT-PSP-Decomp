/* GT PSP EBOOT 0x002b234c - leaf helper */
#include "r5_up90.h"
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

void r5_up90_002b234c(void *source, u32 input)
{
  GenFrame_002b234c frame;
  u32 outcome;
  outcome = callee_5637a3_00257c20(0x28, 4);
  callee_002b1ec8(outcome, input);
  frame.f_20[0] = outcome;
  callee_0026cec8(source, frame.f_20);
  return;
}
