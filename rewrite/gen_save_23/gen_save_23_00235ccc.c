/* GT PSP EBOOT 0x00235ccc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00235ccc(void *value)
{
  GenFrame_00235ccc frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x14c, 4);
  gen_callee_58b134_002358f4(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
