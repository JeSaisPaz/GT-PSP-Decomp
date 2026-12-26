/* GT PSP EBOOT 0x002628c8 - leaf helper */
#include "r5_up13.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up13_002628c8(u32 value)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0xc);
  gen_callee_34e3bb_002628a0(handle, value);
  return handle;
}
