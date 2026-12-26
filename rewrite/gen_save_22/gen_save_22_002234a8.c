/* GT PSP EBOOT 0x002234a8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_002234a8(u8 *object)
{
  GenFrame_002234a8 frame;
  u32 result;
  result = gen_callee_e8b28a_00309790();
  gen_callee_be5e01_00281b1c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
