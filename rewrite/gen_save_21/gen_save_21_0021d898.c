/* GT PSP EBOOT 0x0021d898 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021d898(void *value)
{
  GenFrame_0021d898 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x20, 4);
  gen_callee_3a14ae_0021d550(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
