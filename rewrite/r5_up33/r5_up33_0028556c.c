/* GT PSP EBOOT 0x0028556c - leaf helper */
#include "r5_up33.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up33_0028556c(void *value, u32 value2)
{
  GenFrame_0028556c frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x148, 4);
  gen_callee_383402_00285448(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_f6875c_0026de10(value, frame.f_20);
}
