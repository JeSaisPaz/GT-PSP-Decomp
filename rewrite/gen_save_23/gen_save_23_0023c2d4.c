/* GT PSP EBOOT 0x0023c2d4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_0023c2d4(void *value)
{
  GenFrame_0023c2d4 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x10c, 4);
  gen_callee_4158fd_0023c1ec(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
