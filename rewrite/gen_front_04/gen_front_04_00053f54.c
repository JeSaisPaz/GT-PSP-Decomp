/* GT PSP EBOOT 0x00053f54 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00053f54(void *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenFrame_00053f54 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x1c, 4);
  gen_callee_573024_00053e1c(handle, value2, value3);
  GT_STORE_P(frame.f_30[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_30);
}
