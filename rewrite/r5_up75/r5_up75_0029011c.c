/* GT PSP EBOOT 0x0029011c - leaf helper */
#include "r5_up75.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up75_0029011c(void *value, u32 value2)
{
  GenFrame_0029011c frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x28, 4);
  gen_callee_5cf70b_0028fd24(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  gen_callee_f6875c_0026de10(value, frame.f_20);
  return;
}
