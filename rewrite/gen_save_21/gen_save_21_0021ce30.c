/* GT PSP EBOOT 0x0021ce30 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021ce30(void *value)
{
  GenFrame_0021ce30 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x20, 4);
  gen_callee_28606a_0021ca68(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
