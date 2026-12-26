/* GT PSP EBOOT 0x00264310 - leaf helper */
#include "r5_up18.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up18_00264310(u32 value)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0xc);
  gen_callee_6ac4b5_002642e8(handle, value);
  return handle;
}
