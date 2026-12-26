/* GT PSP EBOOT 0x0026e818 - leaf helper */
#include "r5_up41.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up41_0026e818(s32 value, s32 value2, s32 value3, s32 value4)
{
  void *handle;
  void *handle2;
  handle = gen_callee_583cf8_00257c20(((((value + value2) + value3) + value4) * 4) + 0x20, 4);
  handle2 = 0;
  if (handle != 0)
  {
    gen_callee_f53220_0026e6b0(handle, value, value2, value3, value4);
    handle2 = handle;
  }
  return handle2;
}
