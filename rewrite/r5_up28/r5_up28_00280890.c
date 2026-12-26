/* GT PSP EBOOT 0x00280890 - leaf helper */
#include "r5_up28.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up28_00280890(void *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00280890 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x20, 4);
  gen_callee_082009_002805c8(handle, value2, value3, value4);
  GT_STORE_P(frame.f_30[0] , handle);
  return gen_callee_e53745_00259190(value, frame.f_30);
}
