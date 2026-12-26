/* GT PSP EBOOT 0x00271124 - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up43_00271124(void *value, u32 value2, u32 value3)
{
  GenFrame_00271124 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_829f6f_00270ebc(handle, value2, value3);
  GT_STORE_P(frame.f_30[0] , handle);
  return gen_callee_0000cd_00282cf8(value, frame.f_30);
}
