/* GT PSP EBOOT 0x002862dc - leaf helper */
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

void r5_up34_002862dc(void *value, u32 value2, u32 value3)
{
  GenFrame_002862dc frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x20, 4);
  gen_callee_285040_00286278(handle, value2, value3);
  GT_STORE_P(frame.f_30[0] , handle);
  gen_callee_e53745_00259190(value, frame.f_30);
  return;
}
