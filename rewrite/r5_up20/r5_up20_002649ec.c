/* GT PSP EBOOT 0x002649ec - leaf helper */
#include "r5_up20.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up20_002649ec(u32 value)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0xc);
  gen_callee_a3bc37_002649c4(handle, value);
  return handle;
}
