/* GT PSP EBOOT 0x00262300 - leaf helper */
#include "r5_up11.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up11_00262300(u32 value)
{
  void *handle;
  handle = gen_callee_3cb09e_00257c14(0xc);
  gen_callee_6b03c5_002622d8(handle, value);
  return handle;
}
