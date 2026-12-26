/* GT PSP EBOOT 0x00263de4 - leaf helper */
#include "r5_up17.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up17_00263de4(u32 value, u32 value2)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0x10);
  gen_callee_99d8aa_00263db8(handle, value, value2);
  return handle;
}
