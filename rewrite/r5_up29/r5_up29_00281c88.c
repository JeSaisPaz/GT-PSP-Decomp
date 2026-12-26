/* GT PSP EBOOT 0x00281c88 - leaf helper */
#include "r5_up29.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up29_00281c88(void *value)
{
  GenFrame_00281c88 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_9faf0b_002814cc(handle, 0);
  GT_STORE_P(frame.f_20[0] , handle);
  gen_callee_e7f6ce_00272ab4(value, frame.f_20);
  return;
}
