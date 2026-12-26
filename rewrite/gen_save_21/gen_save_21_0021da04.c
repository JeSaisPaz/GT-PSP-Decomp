/* GT PSP EBOOT 0x0021da04 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021da04(u8 *object)
{
  GenFrame_0021da04 frame;
  gen_callee_722fc2_002943d8(frame.f_20, gen_arrs32_004f2ed8);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
