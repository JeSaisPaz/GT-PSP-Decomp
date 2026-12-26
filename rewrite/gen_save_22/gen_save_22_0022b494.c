/* GT PSP EBOOT 0x0022b494 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022b494(u8 *object)
{
  GenFrame_0022b494 frame;
  gen_callee_b5d1dd_0027f160(frame.f_20, gen_callee_6de1b3_00306744(gen_data_004f2648));
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
