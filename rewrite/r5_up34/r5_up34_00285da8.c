/* GT PSP EBOOT 0x00285da8 - leaf helper */
#include "r5_up34.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up34_00285da8(void *value, u32 value2)
{
  GenFrame_00285da8 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_e1975a_00285d64(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  gen_callee_e7f6ce_00272ab4(value, frame.f_20);
  return;
}
