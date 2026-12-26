/* GT PSP EBOOT 0x002390a4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_002390a4(u32 *object)
{
  GenFrame_002390a4 frame;
  void *handle;
  handle = gen_callee_583cf8_00257c20(0x40, 4);
  gen_callee_5a2cd0_00238b7c(handle);
  GT_STORE_P(frame.f_20 , handle);
  gen_callee_062420_00272ab4(frame.f_1c, &frame.f_20);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_1c);
}
