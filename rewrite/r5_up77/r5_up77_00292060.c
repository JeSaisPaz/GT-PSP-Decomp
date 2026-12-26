/* GT PSP EBOOT 0x00292060 - leaf helper */
#include "r5_up77.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up77_00292060(void *value, s32 value2_word)
{
  s8 value2 = (s8) value2_word;
  GenFrame_00292060 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_5d8679_00291aac(handle, (s32) value2);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
