/* GT PSP EBOOT 0x0022eb24 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022eb24(void *value)
{
  GenFrame_0022eb24 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x430, 4);
  gen_callee_5512da_0022ea40(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
