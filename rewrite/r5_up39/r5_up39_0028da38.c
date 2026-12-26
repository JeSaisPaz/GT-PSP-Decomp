/* GT PSP EBOOT 0x0028da38 - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up39_0028da38(void *value, u32 value2, u32 value3)
{
  GenFrame_0028da38 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_e93a1e_0028d9f4(handle, value2, value3);
  GT_STORE_P(frame.f_30[0] , handle);
  gen_callee_1e2834_0025940c(value, frame.f_30);
  return;
}
