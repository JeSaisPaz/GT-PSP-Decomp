/* GT PSP EBOOT 0x002278d8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_002278d8(u8 *object)
{
  GenFrame_002278d8 frame;
  u32 result;
  result = gen_callee_45afa3_0032da64(gen_arru8_00565170);
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
