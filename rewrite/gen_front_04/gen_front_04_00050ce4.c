/* GT PSP EBOOT 0x00050ce4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00050ce4(void *value)
{
  GenFrame_00050ce4 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x1c, 4);
  gen_callee_1644f0_00050c74(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
