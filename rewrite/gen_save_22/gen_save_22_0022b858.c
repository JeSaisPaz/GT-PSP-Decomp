/* GT PSP EBOOT 0x0022b858 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022b858(u8 *object)
{
  GenFrame_0022b858 frame;
  u32 result;
  result = gen_callee_a2c58c_00305818(GT_LOAD_P(void, gen_ptr_004f2648));
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
