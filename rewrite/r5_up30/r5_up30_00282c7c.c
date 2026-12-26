/* GT PSP EBOOT 0x00282c7c - leaf helper */
#include "r5_up30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up30_00282c7c(u32 value, u32 *object2)
{
  GenFrame_00282c7c frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_98592c_00282fa8(handle, value);
  GT_STORE_P(frame.f_20 , handle);
  gen_callee_140334_00283328(frame.f_1c, &frame.f_20);
  if (object2 != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object2, frame.f_1c[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_1c);
}
