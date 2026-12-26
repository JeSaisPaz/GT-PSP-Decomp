/* GT PSP EBOOT 0x0023fbc8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_0023fbc8(void *value)
{
  GenFrame_0023fbc8 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x48, 4);
  gen_callee_ab2c84_0023f180(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
