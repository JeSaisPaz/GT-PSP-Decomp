/* GT PSP EBOOT 0x002353ec - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_002353ec(void *value)
{
  GenFrame_002353ec frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0xd8, 4);
  gen_callee_87a793_00234a70(handle);
  GT_STORE_P(frame.f_20[0] , handle);
  return gen_callee_e7f6ce_00272ab4(value, frame.f_20);
}
