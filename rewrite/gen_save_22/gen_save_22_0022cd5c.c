/* GT PSP EBOOT 0x0022cd5c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022cd5c(u8 *object)
{
  GenFrame_0022cd5c frame;
  u32 result;
  result = gen_callee_7bac7c_0032dab4(gen_arrs32_00565170);
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
