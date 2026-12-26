/* GT PSP EBOOT 0x002639e4 - leaf helper */
#include "r5_up16.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up16_002639e4(u32 value, u8 value2)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0x10);
  gen_callee_acb2dd_002639b8(handle, value, value2);
  return handle;
}
