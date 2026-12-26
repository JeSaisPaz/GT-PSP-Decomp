/* GT PSP EBOOT 0x00229ce0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00229ce0(void *value, u32 value2)
{
  GenFrame_00229ce0 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x1c, 4);
  gen_callee_58bff9_00229c28(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  gen_callee_e7f6ce_00272ab4(value, frame.f_20);
  return;
}
