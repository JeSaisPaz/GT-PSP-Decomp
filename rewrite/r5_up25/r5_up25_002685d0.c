/* GT PSP EBOOT 0x002685d0 - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up25_002685d0(s32 source, s32 input)
{
  callee_002763d4(source, input);
  if (input == 0)
  {
    return;
  }
  callee_003815e0(source + 0x14, input + 0x14);
  return;
}
