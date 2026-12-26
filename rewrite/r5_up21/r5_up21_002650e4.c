/* GT PSP EBOOT 0x002650e4 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up21_002650e4(void *source, u32 input)
{
  GenFrame_002650e4 frame;
  u32 outcome;
  outcome = callee_00257c20(0x1c, 4);
  callee_00264d48(outcome, input);
  frame.f_20[0] = outcome;
  callee_0026c26c(source, frame.f_20);
  return;
}
